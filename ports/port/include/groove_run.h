/*
 * groove_run.h  Groove Endless's cards (port/sys/groove_run.c): the cards of a run, the offers between fights, what a
 * pick does, and the multipliers the game's fight code asks for (src/hit.c, pl_sub.c, pl_main.c, s_play.c, each under
 * HOST_PORT). Plain C with no game types, so port/sys/test_groove_run.c checks it alone. Written for this port.
 *
 * A run is started (gr_run_start, or from the environment by gr_env_start for tests); until then every function that
 * the fight code calls returns its input unchanged. Picks multiply and have no cap; the integers saturate instead.
 */

#ifndef GROOVE_RUN_H
#define GROOVE_RUN_H

#include <stdint.h>

/* the percentage families, nine cards each */
enum {
    GR_DAMAGE,          /* the player's hits do more */
    GR_VITALITY,        /* a larger vitality maximum (the bar shows the same size) */
    GR_REDUCTION,       /* the hits the player takes do less */
    GR_GAUGE_GAIN,      /* the gauge an attack gives, in the C, A, P and N gauges */
    GR_GUARD,           /* the guard's maximum */
    GR_CHIP,            /* the chip damage the player deals */
    GR_CHIP_RED,        /* the chip damage the player takes, less */
    GR_COMBO,           /* each hit of a combo, from the second, does more */
    GR_HEAL,            /* the healing at the end of a round is larger */
    GR_FAMILIES
};
#define GR_VALUES 9
extern const int gr_value_pct[GR_VALUES];   /* 1, 3, 5, 7, 10, 13, 15, 17, 20 percent */

/* card kinds */
enum {
    GRK_PERCENT,        /* a = family, b = index into gr_value_pct */
    GRK_GAUGE_NEXT,     /* the next round starts with a full gauge (once) */
    GRK_GAUGE_EVERY,    /* every round starts with a full gauge (the rest of the run) */
    GRK_REVIVE,         /* the fallen return and everyone is at full vitality (a ratio team) */
    GRK_HEAL_FRONT,     /* the front member is at full vitality */
    GRK_SYSTEM,         /* a = a whole system set (ed_ability bits 0 to 5): replaces the fighter's */
    GRK_SUB,            /* a, b = a whole sub system set (bits 6 to 15, shifted down; low byte, high): replaces it */
    GRK_GAUGE,          /* a = the gauge, 0 to 5 (C, A, P, S, N, K): replaces the held one */
    GRK_PENALTY,        /* a = family, b = value: the family made worse by it, for score (gr_card_pay) */
    GRK_GROOVE,         /* a = the groove: 0 to 5 (C, A, P, S, N, K), 6 to 13 EX1 to EX8; replaces the whole groove */
    GRK_KINDS
};
typedef struct {
    int8_t kind, a, b;
} GR_CARD;

/* survival's three kinds of run */
enum { GRM_ALL, GRM_ENDLESS, GRM_RATIO };

/* what the offer and the eligibility look at, filled by the game's side at each draft */
typedef struct {
    int mode;           /* GRM_* */
    int gauge_type;     /* the player's held gauge, 0 to 5, -1 none */
    int vit_max;        /* its vitality maximum now (with the cards) */
    int guard_max;      /* and its guard's */
    int fallen;         /* members fallen (a ratio team) */
    int front_hurt;     /* 1 when the front member isn't at full vitality */
    int abilities;      /* 1 when the game side applies the ability and gauge cards; 0, and they are not dealt */
    unsigned owned;     /* the abilities the groove itself has, a bit each (ed_ability's order) */
    int ability_due;    /* 1: one slot is surely an ability or a gauge that can be taken */
    int no_front_heal;  /* 1: every fight starts at full vitality, so the front member's heal is not dealt */
    int no_round_heal;  /* 1: nothing is healed between rounds, so the healing cards are not dealt */
    unsigned grooves;   /* the grooves a card may change to, a bit each (GRK_GROOVE's a); 0: none are dealt */
    int groove;         /* the one held now */
} GR_CONTEXT;

#define GR_OFFER_SIZE 3
#define GR_REROLL_COST 500000       /* the stored score a reroll costs, and the least it must be: the game shows its GP in
                                       thousands (854.633), so this is the 500 GP of the design */
#define GR_VIT_CEILING 32767        /* the game's 16-bit vitality */
#define GR_GUARD_CEILING 127        /* the game's 8-bit guard */
#define GR_ABILITIES 16
#define GR_GAUGES 6
#define GR_GROOVES 14       /* the six and the eight EX */

typedef struct {
    GR_CARD card[GR_OFFER_SIZE];
} GR_OFFER;

/* ---- the run ---- */
void gr_run_start(uint32_t seed, int gauge_type, unsigned ability_mask);
void gr_run_end(void);
int gr_active(void);
/* a run from the environment, for tests: CVS2_GROOVE_CARDS=damage:20,vitality:10,gauge_every,... (families damage,
   vitality, reduction, gain, guard, chip, chipred, combo, heal; each :value one of 1 3 5 7 10 13 15 17 20; and
   gauge_next, gauge_every, ability:BIT, gauge:N); CVS2_GROOVE_SEED. Returns 1 when a run was started. */
int gr_env_start(void);
extern void (*gr_log)(const char* fmt, ...);    /* set by the front end to its log; NULL for none */

/* ---- the draft ---- */
void gr_offer(GR_OFFER* out, const GR_CONTEXT* ctx);
int gr_effective(const GR_CARD* c, const GR_CONTEXT* ctx);   /* 0: dealt, but greyed out */
int gr_pick(const GR_CARD* c, const GR_CONTEXT* ctx);        /* applies a card; 0 and nothing done when ineffective */
int gr_reroll(GR_OFFER* out, const GR_CONTEXT* ctx, int* score);   /* 0 when the score is below the cost; else the cost is taken */
void gr_card_text(const GR_CARD* c, char* out, int size);    /* e.g. "DAMAGE +10%" */
/* a card's face for the draft screen: a title ("DAMAGE"), a big value ("+10%", empty for the other kinds), two lines of
   what it does (each at most 17 characters, the second may be empty), and its colour as 0xRRGGBB. Uppercase ASCII. */
#define GR_FACE_LEN 24
void gr_card_face(const GR_CARD* c, char* title, char* value, char* line1, char* line2);
uint32_t gr_card_colour(const GR_CARD* c);
/* the fight tells the draft each fighter's maximums (the fighter is cleared by the time the draft opens): by team slot, -1 for none.
   gr_seen_vit and gr_seen_guard give the slot's last, or the last of any fighter if the slot has none; 0 if never seen. */
void gr_note_vit(int slot, int vit_max);
void gr_note_guard(int slot, int guard_max);
int gr_seen_vit(int slot);
int gr_seen_guard(int slot);

/* a percentage card's change for the foot of its face: the run's compounded bonus now ("NOW 0%") and then ("NEW +10%").
   Returns 0 and writes nothing for the other kinds. Changes nothing. */
/* a team's cards are kept per member (0 to 2). gr_fighter chooses whose the calls read and gr_effective judges;
   gr_target whom a system, sub system, gauge or groove card goes to, -1 (the default) the whole team */
void gr_fighter(int slot);
void gr_target(int slot);
int gr_groups(void);                /* bit 0: the fighter's system is a card's; bit 1: its sub system */
unsigned gr_card_mask(const GR_CARD* c);        /* a set card's abilities, in ed_ability's bits */
const char* gr_ability_name(int bit);
/* the abilities the fighter has with a run's cards: the groove's own with those taken, a taken step, run, roll or dodge
   replacing its partner */
unsigned gr_abilities_with(unsigned owned);
/* the fight tells the draft the groove's own abilities and gauge (-1 none), as each fighter is set up */
void gr_note_groove(unsigned owned, int gauge_type);
unsigned gr_seen_owned(void);
int gr_seen_gauge(void);
/* 1 once after the held gauge card changed since it was last asked: the gauge kept from the last round is the old one's */
int gr_gauge_changed(void);

/* the score a card pays on being taken: 0 for all but a penalty */
int gr_card_pay(const GR_CARD* c);
int gr_card_change(const GR_CARD* c, const GR_CONTEXT* ctx, char* now, char* then);


/* ---- the run's state ---- */
uint32_t gr_mult(int family);       /* a family's multiplier in thousandths (1000 = none) */
unsigned gr_ability_mask(void);     /* the abilities taken, a bit each (the game's ed_ability order) */
int gr_gauge(void);                 /* the gauge the run holds, 0 to 5, -1 none */
int gr_gauge_every(void);
int gr_gauge_next(void);

/* ---- what the fight code asks (each returns its input when no run is active) ---- */
int gr_hit_damage(int dm, int attacker_player, int defender_player, int combo_hit);   /* before the damage's floor */
int gr_chip(int dm, int attacker_player, int defender_player);      /* after the game's chip calculation; 0 stays 0 */
int gr_vitality(int vit_max);       /* the player's maximum, at most GR_VIT_CEILING */
int gr_guard(int guard_max);        /* at most GR_GUARD_CEILING */
int gr_gauge_gain(int gain, int attacker_player, int gauge_type);
int gr_heal(int heal, int damage_max);     /* at most damage_max */
int gr_gauge_fill_now(void);        /* 1 when this round's start gets a full gauge (takes the "next round" card's turn) */

/* ---- EX VERSUS: a run a side ---- */
/* In a versus run each side has its own cards. gr_side chooses whose the calls above read (nothing outside versus);
   the damage and chip calls take both, told by gr_pair before them. */
void gr_vs_start(uint32_t seed);
int gr_versus(void);
void gr_side(int side);
void gr_pair(int attacker, int defender);
#define GR_VS_POOL 8        /* the snake draft's table: sides 0 1 1 0 0 1 */
#define GR_VS_PICKS 6
void gr_vs_deal(int loser);         /* loser < 0: the snake draft's table; else GR_OFFER_SIZE cards for that side */
int gr_vs_turn(void);               /* the side to pick, -1 when nothing is being picked */
int gr_vs_count(void);              /* cards on the table */
const GR_CARD* gr_vs_card(int i);
int gr_vs_taken(int i);             /* the side + 1 that has it, 0 on the table */
int gr_vs_ok(int i);                /* the side to pick may take it */
int gr_vs_take(int i);              /* 0 when it may not */
int gr_vs_change(int i, char* now, char* then);   /* gr_card_change for the side to pick */

#endif
