/*
 * ctr_options.c  The bottom screen while the game runs: the options' buttons, drawn when something changes, and the
 * screens they open (the version chooser, the controls); the arcade's test and service buttons and its free play
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <3ds.h>

#include "naomi_host.h"
#include "naomi_input.h"
#include "ctr_front.h"
#include "ctr_render.h"
#include "ctr_audio.h"
#ifdef CVS2_NETPLAY
#include "net_play.h"
#endif

volatile int ctr_bottom_lost;

enum { BUTTON_W = 116, BUTTON_H = 29, LEFT_X = 28, RIGHT_X = 176 };
enum { B_SCALE, B_VERSION, B_WIDE, B_CONTROLS, B_TEST, B_SERVICE, B_FREEPLAY, B_NET, BUTTONS };

static int shown;           /* the screen is ours: drawn once, and again only when it changes */
static int pressed = -1;    /* the button under a touch held */
static int stretch;
static int wide;            /* -1: not on this model */
static int apt_hooked;
static aptHookCookie apt_cookie;

static void apt_event(APT_HookType type, void* param) {
    (void)param;
    if (type == APTHOOK_ONRESTORE || type == APTHOOK_ONWAKEUP) {
        ctr_bottom_lost = 1;
    }
}

static int arcade(void) {
    return strstr(game_title(), "Dreamcast") == NULL;
}

static int netplay(void) {
#ifdef CVS2_NETPLAY
    return net_on();
#else
    return 0;
#endif
}

static int net_built(void) {
#ifdef CVS2_NETPLAY
    return 1;
#else
    return 0;
#endif
}

/* in netplay only the picture's buttons and LEAVE: the others would stop this side's game */
static int visible(int b) {
    if (netplay() && b != B_SCALE && b != B_WIDE && b != B_NET) {
        return 0;
    }
    if (b == B_NET) {
        return net_built();
    }
    return b == B_WIDE ? wide >= 0 : (b != B_CONTROLS && b != B_TEST && b != B_SERVICE && b != B_FREEPLAY) || arcade();
}

/* netplay: the session's line, in a band of its own */
enum { NET_Y = 124, NET_H = 22 };
static char net_text[96];

static void draw_net(u16* fb) {
    ctr_art_fill(fb, 28, NET_Y, 264, NET_H, 0x000000);
    ctr_art_label(fb, 28, NET_Y + (NET_H - 12) / 2, 264, 12, net_text, 0xFFD810, 12);
}

/* the shown buttons in order, two to a row, closer with four rows; in netplay LEAVE below the session's band */
static int place(int b, int* y) {
    int i, n = 0, all = 0;
    for (i = 0; i < BUTTONS; i++) {
        n += i < b && visible(i);
        all += visible(i);
    }
    if (netplay() && n >= 2) {
        n += 2;
    }
    *y = all > 6 ? 66 + n / 2 * 35 : 72 + n / 2 * 48;
    return n % 2 ? RIGHT_X : LEFT_X;
}

static int at_button(int x, int y) {
    int b, bx, by;
    for (b = 0; b < BUTTONS; b++) {
        bx = place(b, &by);
        if (visible(b) && x >= bx && x < bx + BUTTON_W && y >= by && y < by + BUTTON_H) {
            return b;
        }
    }
    return -1;
}

static int button_at(const void* ctx, int x, int y) {
    (void)ctx;
    return at_button(x, y);
}

/* the keys that closed a screen let go before the game sees them */
static void wait_release(void) {
    do {
        gspWaitForVBlank();
        ctr_render_alive();
        hidScanInput();
    } while (aptMainLoop() && (hidKeysHeld() & (0xFFFF | KEY_TOUCH)) != 0);     /* not the circle pads */
}

/* the ground, the logo, and the version beside it */
static void draw_back(u16* fb) {
    ctr_art_font();
    ctr_art_ground(fb);
    ctr_art_logo(fb, 14, 6, 56);
    ctr_art_text(fb, 110, 18, arcade() ? "NAOMI" : "DREAMCAST", 0xFFD810, 16);
    ctr_art_text(fb, 110, 40, arcade() ? "the arcade" : "Japanese disc", 0xC0C8D8, 10);
}

static void draw_button(u16* fb, int b, int down) {
    static const char* const label[BUTTONS] = { NULL, "SWITCH", NULL, "CONTROLS", "TEST", "SERVICE", NULL, NULL };
    const char* s = b == B_SCALE ? (stretch ? "STRETCH" : "NATIVE") : b == B_WIDE ? (wide ? "HI RES" : "LO RES")
                    : b == B_FREEPLAY ? (host_freeplay ? "FREE PLAY" : "COINS")
                    : b == B_NET ? (netplay() ? "LEAVE" : "NETPLAY") : label[b];
    int y, x = place(b, &y);
    /* player 1's red diamond on the left, player 2's blue on the right */
    ctr_art_button(fb, x, y, BUTTON_W, BUTTON_H, s, x == LEFT_X ? 0xE01820 : 0x2050E0, down);
}

static void draw(void) {
    u16* fb = ctr_art_bottom();
    int b;
    draw_back(fb);
    for (b = 0; b < BUTTONS; b++) {
        if (visible(b)) {
            draw_button(fb, b, b == pressed);
        }
    }
    if (netplay()) {
        draw_net(fb);
        ctr_art_label(fb, 0, 224, 320, 12, "SELECT coin   SELECT+B quit", 0xC0C8D8, 10);
    } else {
        ctr_art_label(fb, 0, 210, 320, 12, "SELECT coin   SELECT+START switch", 0xC0C8D8, 10);
        ctr_art_label(fb, 0, 224, 320, 12, "SELECT+B quit", 0xC0C8D8, 10);
    }
    ctr_art_flush();
    shown = 1;
}

/* the button touched lit and the one let go of not, those two alone: a button covers its box */
static void redraw_pressed(int now) {
    u16* fb = ctr_art_bottom();
    if (pressed >= 0 && visible(pressed)) {
        draw_button(fb, pressed, 0);
    }
    if (now >= 0 && visible(now)) {
        draw_button(fb, now, 1);
    }
    ctr_art_flush();
}

/* the controls: each of the six buttons on one of the 3DS's, kept in cvs2.cfg (keys = Y,X,L,B,A,R) */
static const struct {
    const char* name;
    uint32_t bit;
} actions[] = { { "LIGHT PUNCH", JVS_B1 }, { "MEDIUM PUNCH", JVS_B2 }, { "HEAVY PUNCH", JVS_B3 },
                { "LIGHT KICK", JVS_B4 }, { "MEDIUM KICK", JVS_B5 }, { "HEAVY KICK", JVS_B6 } };
enum { ACTIONS = sizeof actions / sizeof actions[0] };
static const struct {
    const char* name;
    u32 key;
} pad[] = { { "A", KEY_A }, { "B", KEY_B }, { "X", KEY_X }, { "Y", KEY_Y },
            { "L", KEY_L }, { "R", KEY_R }, { "ZL", KEY_ZL }, { "ZR", KEY_ZR } };
enum { PAD = sizeof pad / sizeof pad[0] };
static const int default_keys[ACTIONS] = { 3, 2, 4, 1, 0, 5 };     /* Y X L B A R */
static int keys[ACTIONS];
static int custom = -1;     /* -1: not read yet */

static void read_keys(void) {
    const char* v = config_get("keys");
    int i, k;
    memcpy(keys, default_keys, sizeof keys);
    for (i = 0; v != NULL && i < ACTIONS; i++) {
        size_t n = strcspn(v, ",");
        for (k = 0; k < PAD; k++) {
            if (strlen(pad[k].name) == n && strncmp(v, pad[k].name, n) == 0) {
                keys[i] = k;
            }
        }
        v = v[n] == ',' ? v + n + 1 : NULL;
    }
    custom = memcmp(keys, default_keys, sizeof keys) != 0;     /* the first ones saved keep ZL and ZR */
}

static void save_keys(void) {
    char v[64];
    int i, n = 0;
    for (i = 0; i < ACTIONS; i++) {
        n += snprintf(v + n, sizeof v - n, "%s%s", i ? "," : "", pad[keys[i]].name);
    }
    config_set("keys", v);
    custom = memcmp(keys, default_keys, sizeof keys) != 0;
}

/* the arcade's test and service buttons, held while touched */
static int test_held, service_held;

uint32_t ctr_options_keys(uint32_t held) {
    const int* k;
    uint32_t bits = 0;
    int i;
    if (custom < 0) {
        read_keys();
    }
    /* the arcade's own controls, if set; else the first ones, with ZL and ZR the heavy punch and kick as well */
    k = custom && arcade() ? keys : default_keys;
    for (i = 0; i < ACTIONS; i++) {
        if (held & pad[k[i]].key) {
            bits |= actions[i].bit;
        }
    }
    if (k == default_keys) {
        bits |= (held & KEY_ZL ? JVS_B3 : 0) | (held & KEY_ZR ? JVS_B6 : 0);
    }
    return bits | (service_held ? JVS_SERVICE : 0);
}

int ctr_options_test(void) {
    return test_held;
}

enum { ROW_Y = 64, ROW_H = 18, ROWS_X = 40, ROWS_W = 240 };

static void draw_controls(int chosen) {
    u16* fb = ctr_art_bottom();
    int i;
    draw_back(fb);
    ctr_art_fill(fb, ROWS_X - 8, ROW_Y - 6, ROWS_W + 16, ACTIONS * ROW_H + 10, 0x000000);
    ctr_art_fill(fb, ROWS_X - 8, ROW_Y + chosen * ROW_H - 5, ROWS_W + 16, 18, 0x6040A0);
    for (i = 0; i < ACTIONS; i++) {
        u32 c = i == chosen ? 0xFFFFFF : 0xFFD810;
        ctr_art_text(fb, ROWS_X, ROW_Y + i * ROW_H - 2, actions[i].name, c, 12);
        ctr_art_label(fb, ROWS_X + ROWS_W - 40, ROW_Y + i * ROW_H - 2, 40, 12, pad[keys[i]].name, c, 12);
    }
    ctr_art_label(fb, 0, 186, 320, 12, "Choose a row, then press a button", 0xFFFFFF, 10);
    ctr_art_label(fb, 0, 202, 320, 12, "START done   SELECT the first ones", 0xFFFFFF, 10);
    ctr_art_flush();
}

static int row_at(const void* ctx, int x, int y) {
    (void)ctx, (void)x;
    return y >= ROW_Y - 5 && y < ROW_Y + ACTIONS * ROW_H - 5 ? (y - ROW_Y + 5) / ROW_H : -1;
}

static void controls(void) {
    CTR_TOUCH touch = { 0 };
    int chosen = 0, drawn = -1, i, k, row, let_go;
    if (custom < 0) {
        read_keys();
    }
    while (aptMainLoop()) {
        u32 down;
        hidScanInput();
        down = hidKeysDown();
        if (down & KEY_START) {
            break;
        }
        if (down & KEY_SELECT) {
            memcpy(keys, default_keys, sizeof keys);
            drawn = -1;
        }
        if (down & (KEY_UP | KEY_DOWN)) {
            chosen = (chosen + (down & KEY_UP ? ACTIONS - 1 : 1)) % ACTIONS;
        }
        row = ctr_touch(&touch, row_at, NULL, &let_go);
        if (row >= 0 || let_go >= 0) {
            chosen = row >= 0 ? row : let_go;
        }
        for (k = 0; k < PAD; k++) {
            if (down & pad[k].key) {
                for (i = 0; i < ACTIONS; i++) {
                    if (keys[i] == k) {
                        keys[i] = keys[chosen];     /* the two swap */
                    }
                }
                keys[chosen] = k;
                chosen = (chosen + 1) % ACTIONS;
                drawn = -1;
                break;
            }
        }
        if (chosen != drawn || ctr_bottom_lost) {
            ctr_bottom_lost = 0;
            draw_controls(chosen);
            drawn = chosen;
        }
        gspWaitForVBlank();
        ctr_render_alive();
    }
    save_keys();
}

/* the arcade's test program's text (nlPrintf), on this screen at half the game's size while there is some, drawn
   again when it changes; it is worked with the stick and the punches, as on the arcade */
enum { PRINT_MOST = 1024 };
static struct {
    int16_t x, y;
    char c;
    uint32_t color;
} print_now[PRINT_MOST], print_shown[PRINT_MOST];
static int print_n, print_shown_n = -1;     /* -1: this screen is the options' */

static void print_take(int x, int y, int w, int h, char c, uint32_t color) {
    (void)w, (void)h;
    if (print_n < PRINT_MOST) {
        print_now[print_n].x = (int16_t)(x / 2);
        print_now[print_n].y = (int16_t)(y / 2);
        print_now[print_n].c = c;
        print_now[print_n].color = color & 0xFFFFFF;
        print_n++;
    }
}

void ctr_options_print(void) {
    int i;
    print_n = 0;
    nl_print_each(print_take);
    if (print_n == 0) {
        if (print_shown_n >= 0) {
            print_shown_n = -1;
            draw();
        }
        return;
    }
    if (print_n == print_shown_n && !ctr_bottom_lost && memcmp(print_now, print_shown, print_n * sizeof *print_now) == 0) {
        return;
    }
    {
        u16* fb = ctr_art_bottom();
        ctr_bottom_lost = 0;
        ctr_art_fill(fb, 0, 0, 320, 240, 0);
        for (i = 0; i < print_n; i++) {
            ctr_art_cell(fb, print_now[i].x, print_now[i].y, print_now[i].c, print_now[i].color, 8);
        }
        ctr_art_flush();
    }
    memcpy(print_shown, print_now, print_n * sizeof *print_now);
    print_shown_n = print_n;
    test_held = service_held = 0;
    pressed = -1;
}

/* drawn now when it changed, unless the test program's text is there */
void ctr_options_net(const char* text) {
    if (strcmp(text, net_text) == 0) {
        return;
    }
    snprintf(net_text, sizeof net_text, "%s", text);
    if (shown && print_shown_n < 0) {
        draw_net(ctr_art_bottom());
        ctr_art_flush();
    }
}

void ctr_options_show(void) {
    if (!apt_hooked) {
        aptHook(&apt_cookie, apt_event, NULL);
        apt_hooked = 1;
        stretch = config_get("scale") != NULL && strcmp(config_get("scale"), "stretch") == 0;
        if (getenv("CVS2_STRETCH") != NULL) {
            stretch = strcmp(getenv("CVS2_STRETCH"), "0") != 0;
        }
        wide = ctr_render_wide();
    }
    pressed = -1;
    test_held = service_held = 0;
    print_shown_n = -1;
    if (!netplay()) {
        net_text[0] = 0;
    }
    draw();
}

/* a button acts when the touch on it is let go there, but for test and service, held while touched; the screens a
   button opens hold the game until they close */
int ctr_options_input(void) {
    static CTR_TOUCH touch;
    int act = OPT_NONE, b, touched;
    if (print_shown_n >= 0) {
        memset(&touch, 0, sizeof touch);    /* the test program's text instead of the buttons */
        return OPT_NONE;
    }
    b = ctr_touch(&touch, button_at, NULL, &touched);
    test_held = b == B_TEST;
    service_held = b == B_SERVICE;
    if (b != pressed && shown && !ctr_bottom_lost && touched < 0) {
        redraw_pressed(b);
    }
    pressed = b;
    if (touched >= 0) {
        switch (touched) {
        case B_SCALE:
            stretch = !stretch;
            config_set("scale", stretch ? "stretch" : "aspect");
            ctr_render_set_stretch(stretch);
            break;
        case B_WIDE:
            wide = !wide;
            config_set("wide", wide ? "on" : "off");
            ctr_render_set_wide(wide);
            break;
        case B_VERSION: {
            int now = arcade() ? 0 : 1, want;
            ctr_audio_idle();
            want = ctr_ask_bottom(now);
            wait_release();
#ifdef CVS2_US
            /* both arcade discs here: which one, kept in cvs2.cfg's version; the game starts again on another */
            if (want == 0 && game_discs() == 3) {
                int playing = now == 0 && naomi_rom_version() == NAOMI_0008,
                    disc = ctr_ask_disc(now == 0 ? playing : naomi_version_parse(config_get("version")) == NAOMI_0008);
                wait_release();
                if (disc < 0) {
                    break;
                }
                config_set("version", disc ? "0008" : "0007a");
                if (now == 0 && disc != playing) {
                    act = OPT_RESTART;
                }
            }
#endif
            if (want >= 0 && want != now) {
                config_set("mode", want ? "dc" : "arcade");
                act = OPT_SWITCH;
            }
            break;
        }
        case B_CONTROLS:
            ctr_audio_idle();
            controls();
            wait_release();
            break;
        case B_FREEPLAY:    /* at once, as F1's on the PC */
            host_set_freeplay(!host_freeplay);
            config_set("freeplay", host_freeplay ? "on" : "off");
            break;
        case B_NET:
            act = netplay() ? OPT_LEAVE : OPT_NET;
            break;
        }
    }
    if (touched >= 0 || ctr_bottom_lost) {
        ctr_bottom_lost = 0;
        if (shown) {
            draw();
        }
    }
    return act;
}
