/*
 * restart.c  Starting a program again, or the other one: each layer's .data (between span_begin.c and
 * span_end.c) is copied before it first runs and put back, and its .bss cleared (a program's also before it first
 * runs: on the 3DS the programs' .bss share their memory, port/ctr/programs_bss.ld)
 */

#include <stdlib.h>
#include <string.h>

#include "naomi_host.h"

extern char host_span_data_begin[], host_span_data_end[], host_span_bss_begin[], host_span_bss_end[];

HOST_ARCADE host_arcade;
/* the front end's settings, here so that the switch to the test program and back keeps them */
int host_freeplay;
int host_framedata;  /* the frame data readout, from cvs2.cfg and F1's VIDEO */
int host_inputs;     /* the input history, from cvs2.cfg and F1's VIDEO */
int host_hitboxes;  /* the hitbox overlay, from cvs2.cfg and F1's VIDEO */
void state_add_kept(void* p, size_t n, const char* name);     /* naomi_state.h */
void gr_state(void (*add)(void* p, size_t n, const char* name));  /* groove_run.c */

static unsigned char tag_ram[4][0x180000] __attribute__((aligned(32)));

/* a fighter bank past the sides' own two (game_file.c) */
void* host_tag_bank(int i) {
    return tag_ram[i & 3];
}

int host_tag;       /* the match is a tag one, chosen in the mode menu (or a replay's) */
int host_red;       /* red health on, from the setup screen's RED HEALTH row (or a replay's) */
int host_red_cap[2]; /* each side's fighter's red health ceiling: the most it can heal back to, in vitality */
int host_dmg = 4;   /* the match's damage, in quarters (4 is as the game has it), chosen on the setup screen (or a replay's) */
unsigned int host_seed_salt;   /* the clock at the start, for the game's own draws; 0 in netplay, both sides alike */
int host_netplay;   /* a netplay match: both sides alike, so none of this player's own files */
int host_cheats;    /* HOST_CHEAT_* bits, from cvs2.cfg and F1's CHEATS; never in netplay or a test run */
int host_unlock;    /* the Dreamcast's bosses and hidden stages open for each game (o_sub1.c), never saved */
uint32_t host_tex_serials;
/* the log's file and the crumb hook, set before the host is kept: here, a restart doesn't clear them */
FILE* host_log_file;    /* a copy of the log, written as it goes (the PC's cvs2.log) */
void (*host_crumb)(const char* what);

static const HOST_SPAN host_span = { host_span_data_begin, host_span_data_end, host_span_bss_begin, host_span_bss_end };

static struct {
    const HOST_SPAN* span;
    char* data;
} kept[5];          /* the host, the arcade's two games and test program, and the Dreamcast's */
static int nkept;

/* 0 if s was kept already */
static int keep(const HOST_SPAN* s) {
    size_t n = (size_t)(s->data_end - s->data);
    char* p;
    int i;
    for (i = 0; i < nkept; i++) {
        if (kept[i].span == s) {
            return 0;
        }
    }
    p = host_try_malloc(n);
    if (p == NULL || nkept == sizeof kept / sizeof kept[0]) {
        host_log("could not keep a program's data: it cannot be restarted");
        free(p);
        return 1;
    }
    memcpy(p, s->data, n);
    kept[nkept].span = s;
    kept[nkept].data = p;
    nkept++;
    return 1;
}

void host_keep_start(void) {
    (void)keep(&host_span);
}

void host_keep_program(const HOST_PROGRAM* program) {
    const HOST_SPAN* s = &program->span;
    if (keep(s)) {
        memset(s->bss, 0, (size_t)(s->bss_end - s->bss));
    }
}

/* a block that outlives the restarts, so that the same program's next start finds its memory whole: the one held if
   it is that size, else a new one */
void* host_keep_block(size_t size) {
    static void* block;
    static size_t held;
    if (block == NULL || held != size) {
        free(block);
        block = malloc(size);
        held = block != NULL ? size : 0;
    }
    return block;
}

void (*host_restart_hook)(int after);
void (*host_stop_hook)(void);

/* the switch between the game and its test program keeps what the board's backup memory holds: the
   credits and the coin book-keeping */
void host_restart(void) {
    static char board[4096];
    size_t size;
    void* backup = host_board_backup(&size);
    int i;
    if (size > sizeof board) {
        host_log("the board's backup memory is larger than restart.c keeps");
        size = 0;
    }
    memcpy(board, backup, size);
    if (host_stop_hook != NULL) {
        host_stop_hook();
    }
    board_stop();
    if (host_restart_hook != NULL) {
        host_restart_hook(0);
    }
    for (i = 0; i < nkept; i++) {
        const HOST_SPAN* s = kept[i].span;
        memcpy(s->data, kept[i].data, (size_t)(s->data_end - s->data));
        memset(s->bss, 0, (size_t)(s->bss_end - s->bss));
    }
    memcpy(host_board_backup(&size), board, size);
    if (host_restart_hook != NULL) {
        host_restart_hook(1);
    }
}

/* the port's memory the game's frames change, for rollback to keep: tag's, and Groove Endless's cards */
void host_game_state(void (*add)(void* p, size_t n, const char* name)) {
    state_add_kept(tag_ram, sizeof tag_ram, "tag fighters");
    add(&host_tag, sizeof host_tag, "tag match");
    add(&host_dmg, sizeof host_dmg, "damage");
    add(&host_red, sizeof host_red, "red health");
    add(host_red_cap, sizeof host_red_cap, "red health ceiling");
    gr_state(add);
}
