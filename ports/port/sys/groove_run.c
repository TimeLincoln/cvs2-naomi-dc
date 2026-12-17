/*
 * groove_run.c  Groove Endless's cards: see groove_run.h. Plain C with no game types. Written for this port.
 *
 * Multipliers are thousandths in 32 bits that saturate (a run has no cap on picks); the effect functions work in 64 bits
 * and clamp to what the game's field holds (a 16-bit vitality, an 8-bit guard).
 */

#include "groove_run.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

const int gr_value_pct[GR_VALUES] = { 1, 3, 5, 7, 10, 13, 15, 17, 20 };

void (*gr_log)(const char* fmt, ...);

#define MULT_ONE 1000u
#define MULT_MAX 2000000000u        /* the saturation: two million times */
#define MULT_MIN 1u                 /* a reduction's factor never reaches zero */

/* the percentage cards' weights: 1 divided by the value, so a card's chance falls as its benefit rises (the first is
   worth 10000, the last 500) */
static int value_weight(int i) {
    return 10000 / gr_value_pct[i];
}

/* a family's total weight; the "next round" and "front member" cards weigh one family, the "every round" card a fifth */
static int family_weight(void) {
    int i, n = 0;
    for (i = 0; i < GR_VALUES; i++) {
        n += value_weight(i);
    }
    return n;
}

static struct run_state {
    int active;
    uint32_t rng;
    uint32_t mult[GR_FAMILIES];
    int sys[3], sub[3], gauge[3], gauge_new[3];     /* per team member; -1 the groove's own */
    int gauge_next, gauge_every;
    int fighter, target;
} runs[2];
static int cur, versus, pair_attacker, pair_defender;
#define run runs[cur]

static struct {
    GR_CARD card[GR_VS_POOL];
    int taken[GR_VS_POOL];
    int n, pick, picks, loser;
} table;

static uint32_t rnd(void) {         /* xorshift32 */
    uint32_t x = run.rng;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    run.rng = x != 0 ? x : 0x9e3779b9u;
    return run.rng;
}

static uint32_t rnd_below(uint32_t n) {
    return n != 0 ? rnd() % n : 0;
}

void gr_run_start(uint32_t seed, int gauge_type, unsigned ability_mask) {
    int i;
    memset(runs, 0, sizeof runs);
    memset(&table, 0, sizeof table);
    cur = versus = 0;
    run.active = 1;
    run.rng = seed != 0 ? seed : 0x2545f491u;
    for (i = 0; i < GR_FAMILIES; i++) {
        run.mult[i] = MULT_ONE;
    }
    for (cur = 0; cur < 2; cur++) {
        for (i = 0; i < 3; i++) {
            run.sys[i] = ability_mask & 0x3fu ? (int)(ability_mask & 0x3fu) : -1;
            run.sub[i] = ability_mask & 0xffc0u ? (int)(ability_mask & 0xffc0u) : -1;
            run.gauge[i] = gauge_type;
        }
        run.target = -1;
    }
    cur = 0;
}

void gr_fighter(int slot) {
    run.fighter = slot >= 0 && slot < 3 ? slot : 0;
}

void gr_target(int slot) {
    run.target = slot >= 0 && slot < 3 ? slot : -1;
}

int gr_groups(void) {
    return run.active ? (run.sys[run.fighter] >= 0) | (run.sub[run.fighter] >= 0) << 1 : 0;
}

unsigned gr_card_mask(const GR_CARD* c) {
    if (c->kind == GRK_SYSTEM) {
        return (uint8_t)c->a & 0x3fu;
    }
    if (c->kind == GRK_SUB) {
        return ((unsigned)(uint8_t)c->a | (unsigned)(uint8_t)c->b << 8) << 6 & 0xffc0u;
    }
    return 0;
}

void gr_run_end(void) {
    memset(runs, 0, sizeof runs);
    memset(&table, 0, sizeof table);
    cur = versus = 0;
}

int gr_active(void) {
    return run.active;
}

uint32_t gr_mult(int family) {
    return family >= 0 && family < GR_FAMILIES ? run.mult[family] : MULT_ONE;
}

unsigned gr_ability_mask(void) {
    const int f = run.fighter;
    return (run.sys[f] >= 0 ? (unsigned)run.sys[f] : 0) | (run.sub[f] >= 0 ? (unsigned)run.sub[f] : 0);
}

int gr_gauge(void) {
    return run.gauge[run.fighter];
}

int gr_gauge_every(void) {
    return run.gauge_every;
}

int gr_gauge_next(void) {
    return run.gauge_next;
}

/* ---- eligibility and picks ---- */

static int is_reduction(int family) {
    return family == GR_REDUCTION || family == GR_CHIP_RED;
}

int gr_effective(const GR_CARD* c, const GR_CONTEXT* ctx) {
    switch (c->kind) {
    case GRK_PENALTY:   /* always costs something, but for a gauge that doesn't gain */
        return c->a != GR_GAUGE_GAIN || ctx->gauge_type == 0 || ctx->gauge_type == 1 || ctx->gauge_type == 2
               || ctx->gauge_type == 4;
    case GRK_PERCENT:
        if (c->a == GR_VITALITY) {
            return ctx->vit_max < GR_VIT_CEILING;
        }
        if (c->a == GR_GUARD) {
            return ctx->guard_max < GR_GUARD_CEILING;
        }
        if (c->a == GR_GAUGE_GAIN) {      /* the S and K gauges fill otherwise, and no gauge has none to gain */
            return ctx->gauge_type == 0 || ctx->gauge_type == 1 || ctx->gauge_type == 2 || ctx->gauge_type == 4;
        }
        return 1;
    case GRK_GAUGE_NEXT:
        return !run.gauge_next && !run.gauge_every && ctx->gauge_type >= 0;
    case GRK_GAUGE_EVERY:
        return !run.gauge_every && ctx->gauge_type >= 0;
    case GRK_REVIVE:
        return ctx->mode == GRM_RATIO && ctx->fallen > 0;
    case GRK_HEAL_FRONT:
        return ctx->front_hurt != 0;
    case GRK_SYSTEM:
        return (gr_abilities_with(ctx->owned) & 0x3fu) != gr_card_mask(c);
    case GRK_SUB:
        return (gr_abilities_with(ctx->owned) & 0xffc0u) != gr_card_mask(c);
    case GRK_GAUGE:
        return c->a >= 0 && c->a < GR_GAUGES && c->a != (run.gauge[run.fighter] >= 0 ? run.gauge[run.fighter] : ctx->gauge_type);
    case GRK_GROOVE:
        return c->a >= 0 && c->a < GR_GROOVES && (ctx->grooves >> c->a & 1u) && c->a != ctx->groove;
    }
    return 0;
}

/* a percentage or penalty card's factor in thousandths */
static uint32_t card_factor(const GR_CARD* c) {
    const int pct = gr_value_pct[c->b];
    const int down = is_reduction(c->a) != (c->kind == GRK_PENALTY);
    return (uint32_t)(10 * (down ? 100 - pct : 100 + pct));
}

/* 20% pays 5000 GP (a stored 5,000,000), the rest in proportion */
int gr_card_pay(const GR_CARD* c) {
    return c->kind == GRK_PENALTY && c->b >= 0 && c->b < GR_VALUES ? gr_value_pct[c->b] * 250000 : 0;
}

static uint32_t mult_by(uint32_t m, uint32_t thousandths) {
    uint64_t v = (uint64_t)m * thousandths / MULT_ONE;
    if (v > MULT_MAX) {
        v = MULT_MAX;
    }
    if (v < MULT_MIN) {
        v = MULT_MIN;
    }
    return (uint32_t)v;
}

int gr_pick(const GR_CARD* c, const GR_CONTEXT* ctx) {
    int i;
    if (run.target >= 0) {
        run.fighter = run.target;
    }
    if (!run.active || !gr_effective(c, ctx)) {
        return 0;
    }
    switch (c->kind) {
    case GRK_PERCENT:
    case GRK_PENALTY:
        run.mult[c->a] = mult_by(run.mult[c->a], card_factor(c));
        break;
    case GRK_GAUGE_NEXT:
        run.gauge_next = 1;
        break;
    case GRK_GAUGE_EVERY:
        run.gauge_every = 1;
        break;
    case GRK_SYSTEM:
    case GRK_SUB:
    case GRK_GAUGE:
    case GRK_GROOVE:        /* the game's side changes the groove */
        for (i = 0; i < 3; i++) {
            if (run.target >= 0 && i != run.target) {
                continue;
            }
            if (c->kind == GRK_SYSTEM) {
                run.sys[i] = (int)gr_card_mask(c);
            } else if (c->kind == GRK_SUB) {
                run.sub[i] = (int)gr_card_mask(c);
            } else if (c->kind == GRK_GAUGE) {
                run.gauge[i] = c->a;
                run.gauge_new[i] = run.target < 0;      /* one fighter's: the team's meter carries over instead */
            } else {
                run.sys[i] = run.sub[i] = run.gauge[i] = -1;    /* the new groove has its own */
            }
        }
        break;
    case GRK_REVIVE:
    case GRK_HEAL_FRONT:
        break;      /* the game's side does these: the team and the vitality are its */
    }
    return 1;
}

/* ---- offers ---- */

static int same_card(const GR_CARD* a, const GR_CARD* b) {
    return a->kind == b->kind && a->a == b->a && a->b == b->b;
}

static int in_offer(const GR_OFFER* o, int n, const GR_CARD* c) {
    int i;
    for (i = 0; i < n; i++) {
        if (same_card(&o->card[i], c)) {
            return 1;
        }
    }
    return 0;
}

/* one card from the main weights: the nine families by their values, the two common special cards, the rare one */
static GR_CARD main_card(void) {
    const int fw = family_weight();
    const int total = GR_FAMILIES * fw + 2 * fw + fw / 5;
    int r = (int)rnd_below((uint32_t)total), i, f;
    GR_CARD c = { GRK_PERCENT, 0, 0 };
    for (f = 0; f < GR_FAMILIES; f++) {
        if (r < fw) {
            for (i = 0; i < GR_VALUES; i++) {
                if (r < value_weight(i)) {
                    c.a = (int8_t)f;
                    c.b = (int8_t)i;
                    return c;
                }
                r -= value_weight(i);
            }
        }
        r -= fw;
    }
    c.a = c.b = 0;
    if (r < fw) {
        c.kind = GRK_GAUGE_NEXT;
    } else if (r < 2 * fw) {
        c.kind = GRK_HEAL_FRONT;
    } else {
        c.kind = GRK_GAUGE_EVERY;
    }
    return c;
}

/* a whole set, of any size from one to the group's most: the system's six, or the sub system's eight places, of which
   step and run are one, and roll and dodge one */
static unsigned roll_set(int sub_system) {
    const int places = sub_system ? 8 : 6;
    int size = 1 + (int)rnd_below((uint32_t)places), left = places, i;
    unsigned m = 0;
    for (i = 0; i < places; i++, left--) {
        if ((int)rnd_below((uint32_t)left) >= size) {
            continue;
        }
        size--;
        if (!sub_system) {
            m |= 1u << i;
        } else if (i < 2) {
            m |= 1u << (6 + i * 2 + (int)rnd_below(2));
        } else {
            m |= 1u << (8 + i);
        }
    }
    return m;
}

/* a system or sub system set, a gauge, or a groove of the mask's (even one held: it is dealt greyed out) */
static GR_CARD ability_card(unsigned grooves) {
    int count = 0, i, n;
    GR_CARD c = { GRK_SYSTEM, 0, 0 };
    for (i = 0; i < GR_GROOVES; i++) {
        count += grooves >> i & 1u;
    }
    n = (int)rnd_below(16 + GR_GAUGES + count);
    if (n < 8) {
        c.a = (int8_t)roll_set(0);
    } else if (n < 16) {
        const unsigned m = roll_set(1) >> 6;
        c.kind = GRK_SUB;
        c.a = (int8_t)(m & 0xff);
        c.b = (int8_t)(m >> 8);
    } else if (n < 16 + GR_GAUGES) {
        c.kind = GRK_GAUGE;
        c.a = (int8_t)(n - 16);
    } else {
        c.kind = GRK_GROOVE;
        n -= 16 + GR_GAUGES;
        for (i = 0; i < GR_GROOVES; i++) {
            if ((grooves >> i & 1u) && n-- == 0) {
                c.a = (int8_t)i;
                break;
            }
        }
    }
    return c;
}

void gr_offer(GR_OFFER* out, const GR_CONTEXT* ctx) {
    int fixed[GR_OFFER_SIZE] = { 0, 0, 0 };
    int i, slot, tries;
    memset(out, 0, sizeof *out);
    if (!run.active) {
        return;
    }
    /* an offer has an ability or a gauge in one slot about one time in ten, and (a ratio team's) a revive two in ten */
    if (ctx->abilities && (ctx->ability_due || rnd_below(100) < 10)) {
        slot = (int)rnd_below(GR_OFFER_SIZE);
        out->card[slot] = ability_card(ctx->grooves);
        /* a due one can be taken */
        for (tries = 0; ctx->ability_due && tries < 64 && !gr_effective(&out->card[slot], ctx); tries++) {
            out->card[slot] = ability_card(ctx->grooves);
        }
        fixed[slot] = 1;
    }
    if (ctx->mode == GRM_RATIO && rnd_below(100) < 20) {
        for (tries = 0; tries < 8; tries++) {
            slot = (int)rnd_below(GR_OFFER_SIZE);
            if (!fixed[slot]) {
                out->card[slot].kind = GRK_REVIVE;
                fixed[slot] = 1;
                break;
            }
        }
    }
    for (i = 0; i < GR_OFFER_SIZE; i++) {
        if (fixed[i]) {
            continue;
        }
        for (tries = 0; tries < 64; tries++) {
            GR_CARD c = main_card();
            int j, dup = 0;
            /* one percentage card in seven is a penalty; rolled before the look for a twin */
            if (c.kind == GRK_PERCENT && rnd_below(100) < 15) {
                c.kind = GRK_PENALTY;
            }
            for (j = 0; j < GR_OFFER_SIZE; j++) {
                if (fixed[j] && same_card(&out->card[j], &c)) {
                    dup = 1;
                }
            }
            for (j = 0; j < i; j++) {
                if (!fixed[j] && same_card(&out->card[j], &c)) {
                    dup = 1;
                }
            }
            /* a card the run has no use for at all is not dealt */
            if ((ctx->no_front_heal && c.kind == GRK_HEAL_FRONT)
                || (ctx->no_round_heal && c.kind == GRK_PERCENT && c.a == GR_HEAL)) {
                dup = 1;
            }
            if (!dup) {
                out->card[i] = c;
                break;
            }
        }
    }
    (void)in_offer;
}

int gr_reroll(GR_OFFER* out, const GR_CONTEXT* ctx, int* score) {
    if (!run.active || *score < GR_REROLL_COST) {
        return 0;
    }
    *score -= GR_REROLL_COST;
    gr_offer(out, ctx);
    return 1;
}

void gr_card_text(const GR_CARD* c, char* out, int size) {
    static const char* const family[GR_FAMILIES] = {
        "DAMAGE", "VITALITY", "DAMAGE TAKEN", "GAUGE GAIN", "GUARD", "CHIP DAMAGE", "CHIP TAKEN", "COMBO HITS", "ROUND HEAL",
    };
    static const char* const gauge[GR_GAUGES] = { "C", "A", "P", "S", "N", "K" };
    switch (c->kind) {
    case GRK_PERCENT:
        snprintf(out, (size_t)size, "%s %s%d%%", family[c->a], c->a == GR_REDUCTION || c->a == GR_CHIP_RED ? "-" : "+",
                 gr_value_pct[c->b]);
        break;
    case GRK_PENALTY:
        snprintf(out, (size_t)size, "%s %s%d%%", family[c->a], c->a == GR_REDUCTION || c->a == GR_CHIP_RED ? "+" : "-",
                 gr_value_pct[c->b]);
        break;
    case GRK_GAUGE_NEXT:
        snprintf(out, (size_t)size, "FULL GAUGE NEXT ROUND");
        break;
    case GRK_GAUGE_EVERY:
        snprintf(out, (size_t)size, "FULL GAUGE EVERY ROUND");
        break;
    case GRK_REVIVE:
        snprintf(out, (size_t)size, "REVIVE TEAM");
        break;
    case GRK_HEAL_FRONT:
        snprintf(out, (size_t)size, "HEAL FRONT MEMBER");
        break;
    case GRK_SYSTEM:
    case GRK_SUB:
        snprintf(out, (size_t)size, "%s SET %u", c->kind == GRK_SYSTEM ? "SYSTEM" : "SUB SYSTEM",
                 c->kind == GRK_SYSTEM ? gr_card_mask(c) : gr_card_mask(c) >> 6);
        break;
    case GRK_GROOVE:
        if (c->a >= 0 && c->a < GR_GAUGES) {
            snprintf(out, (size_t)size, "%s GROOVE", gauge[c->a]);
        } else {
            snprintf(out, (size_t)size, "EX%d GROOVE", c->a - GR_GAUGES + 1);
        }
        break;
    case GRK_GAUGE:
        snprintf(out, (size_t)size, "%s GAUGE", c->a >= 0 && c->a < GR_GAUGES ? gauge[c->a] : "?");
        break;
    default:
        snprintf(out, (size_t)size, "?");
        break;
    }
}


const char* gr_ability_name(int bit) {
    static const char* const ability[GR_ABILITIES] = {
        "BLOCKING", "JUST DEFEND", "CHAIN COMBO", "AIR CHAIN", "SUPER CANCEL", "CANCEL ANY MOVE", "DASH", "RUN", "ROLL",
        "DODGE", "COUNTER ATTACK", "COUNTER MOVE", "AIR GUARD", "SMALL JUMP", "LATE GET UP", "TACTICAL RECOVERY",
    };
    return bit >= 0 && bit < GR_ABILITIES ? ability[bit] : "?";
}

/* ---- a card's face for the draft screen ---- */

void gr_card_face(const GR_CARD* c, char* title, char* value, char* line1, char* line2) {
    static const char* const family[GR_FAMILIES] = {
        "DAMAGE", "VITALITY", "DEFENSE", "GAUGE GAIN", "GUARD", "CHIP DAMAGE", "CHIP DEFENSE", "COMBO", "HEALING",
    };
    static const char* const fam1[GR_FAMILIES] = {
        "YOUR HITS DEAL", "BIGGER VITALITY", "YOU TAKE LESS", "HITS FILL THE", "BIGGER GUARD", "YOUR CHIP DAMAGE", "CHIP DAMAGE YOU",
        "COMBO HITS", "HEALING AFTER",
    };
    static const char* const fam2[GR_FAMILIES] = {
        "MORE DAMAGE", "MAXIMUM", "DAMAGE", "GAUGE FASTER", "MAXIMUM", "IS LARGER", "TAKE IS LESS", "DEAL MORE DAMAGE", "A ROUND IS LARGER",
    };
    static const char* const gauge[GR_GAUGES] = { "C", "A", "P", "S", "N", "K" };
    title[0] = value[0] = line1[0] = line2[0] = 0;
    switch (c->kind) {
    case GRK_PERCENT:
        snprintf(title, GR_FACE_LEN, "%s", family[c->a]);
        snprintf(value, GR_FACE_LEN, "%s%d%%", c->a == GR_REDUCTION || c->a == GR_CHIP_RED ? "-" : "+", gr_value_pct[c->b]);
        snprintf(line1, GR_FACE_LEN, "%s", fam1[c->a]);
        snprintf(line2, GR_FACE_LEN, "%s", fam2[c->a]);
        break;
    case GRK_GAUGE_NEXT:
        snprintf(title, GR_FACE_LEN, "FULL GAUGE");
        snprintf(line1, GR_FACE_LEN, "NEXT ROUND STARTS");
        snprintf(line2, GR_FACE_LEN, "WITH A FULL GAUGE");
        break;
    case GRK_GAUGE_EVERY:
        snprintf(title, GR_FACE_LEN, "FULL GAUGE");
        snprintf(line1, GR_FACE_LEN, "EVERY ROUND STARTS");
        snprintf(line2, GR_FACE_LEN, "WITH A FULL GAUGE");
        break;
    case GRK_REVIVE:
        snprintf(title, GR_FACE_LEN, "REVIVE TEAM");
        snprintf(line1, GR_FACE_LEN, "THE FALLEN RETURN");
        snprintf(line2, GR_FACE_LEN, "AT FULL VITALITY");
        break;
    case GRK_HEAL_FRONT:
        snprintf(title, GR_FACE_LEN, "HEAL");
        snprintf(line1, GR_FACE_LEN, "THE FRONT MEMBER");
        snprintf(line2, GR_FACE_LEN, "AT FULL VITALITY");
        break;
    case GRK_SYSTEM:
        snprintf(title, GR_FACE_LEN, "SYSTEM");
        break;
    case GRK_SUB:
        snprintf(title, GR_FACE_LEN, "SUB SYSTEM");
        break;
    case GRK_GAUGE:
        snprintf(title, GR_FACE_LEN, "GAUGE");
        snprintf(line1, GR_FACE_LEN, "%s GAUGE", c->a >= 0 && c->a < GR_GAUGES ? gauge[c->a] : "?");
        snprintf(line2, GR_FACE_LEN, "REPLACES YOUR OWN");
        break;
    case GRK_GROOVE:
        snprintf(title, GR_FACE_LEN, "GROOVE");
        if (c->a >= 0 && c->a < GR_GAUGES) {
            snprintf(line1, GR_FACE_LEN, "%s-GROOVE", gauge[c->a]);
        } else {
            snprintf(line1, GR_FACE_LEN, "EX%d-GROOVE", c->a - GR_GAUGES + 1);
        }
        snprintf(line2, GR_FACE_LEN, "REPLACES YOUR OWN");
        break;
    case GRK_PENALTY: {
        static const char* const worse[GR_FAMILIES] = {
            "YOU HIT SOFTER", "LESS VITALITY", "YOU TAKE MORE", "GAUGE FILLS LESS", "SMALLER GUARD", "LESS CHIP DAMAGE",
            "YOU TAKE MORE CHIP", "COMBOS HIT SOFTER", "LESS HEALING",
        };
        snprintf(title, GR_FACE_LEN, "%s", family[c->a]);
        snprintf(value, GR_FACE_LEN, "%s%d%%", c->a == GR_REDUCTION || c->a == GR_CHIP_RED ? "+" : "-", gr_value_pct[c->b]);
        snprintf(line1, GR_FACE_LEN, "%s", worse[c->a]);
        snprintf(line2, GR_FACE_LEN, "PAYS %d GP", gr_card_pay(c) / 1000);
        break;
    }
    default:
        snprintf(title, GR_FACE_LEN, "?");
        break;
    }
}

static int seen_vit[4], seen_guard[4];      /* by team slot; [3] is the last of any */
static unsigned seen_owned;
static int seen_gauge = -1;

unsigned gr_abilities_with(unsigned owned) {
    if (run.active && run.sys[run.fighter] >= 0) {
        owned = (owned & ~0x3fu) | (unsigned)run.sys[run.fighter];
    }
    if (run.active && run.sub[run.fighter] >= 0) {
        owned = (owned & ~0xffc0u) | (unsigned)run.sub[run.fighter];
    }
    return owned;
}

void gr_note_groove(unsigned owned, int gauge_type) {
    seen_owned = owned;
    seen_gauge = gauge_type;
}

unsigned gr_seen_owned(void) {
    return seen_owned;
}

int gr_seen_gauge(void) {
    return seen_gauge;
}

int gr_gauge_changed(void) {
    const int changed = run.gauge_new[run.fighter];
    run.gauge_new[run.fighter] = 0;
    return changed;
}

void gr_note_vit(int slot, int vit_max) {
    seen_vit[3] = vit_max;
    if (slot >= 0 && slot < 3) {
        seen_vit[slot] = vit_max;
    }
}

void gr_note_guard(int slot, int guard_max) {
    seen_guard[3] = guard_max;
    if (slot >= 0 && slot < 3) {
        seen_guard[slot] = guard_max;
    }
}

int gr_seen_vit(int slot) {
    return slot >= 0 && slot < 3 && seen_vit[slot] > 0 ? seen_vit[slot] : seen_vit[3];
}

int gr_seen_guard(int slot) {
    return slot >= 0 && slot < 3 && seen_guard[slot] > 0 ? seen_guard[slot] : seen_guard[3];
}

/* a multiplier in thousandths as the bonus compounded so far: 1000 is "0%", 1210 is "+21%", 810 is "-19%" */
static void pct_text(char* out, uint32_t mult) {
    const unsigned d = mult >= 1000 ? mult - 1000 : 1000 - mult;
    const char* sign = mult > 1000 ? "+" : mult < 1000 ? "-" : "";
    if (d % 10) {
        snprintf(out, 16, "%s%u.%u%%", sign, d / 10, d % 10);
    } else {
        snprintf(out, 16, "%s%u%%", sign, d / 10);
    }
}

int gr_card_change(const GR_CARD* c, const GR_CONTEXT* ctx, char* now, char* then) {
    char a[16], b[16];
    (void)ctx;
    now[0] = then[0] = 0;
    if ((c->kind != GRK_PERCENT && c->kind != GRK_PENALTY) || c->a < 0 || c->a >= GR_FAMILIES || c->b < 0 || c->b >= GR_VALUES) {
        return 0;
    }
    pct_text(a, run.mult[c->a]);
    pct_text(b, mult_by(run.mult[c->a], card_factor(c)));
    snprintf(now, GR_FACE_LEN, "NOW %s", a);
    snprintf(then, GR_FACE_LEN, "NEW %s", b);
    return 1;
}

uint32_t gr_card_colour(const GR_CARD* c) {
    static const uint32_t family[GR_FAMILIES] = {
        0xe03030,   /* damage: red */
        0x30b040,   /* vitality: green */
        0x3070e0,   /* defense: blue */
        0xe0c020,   /* gauge gain: yellow */
        0xe08020,   /* guard: orange */
        0xa040d0,   /* chip damage: purple */
        0x20c0c0,   /* chip defense: cyan */
        0xe060a0,   /* combo: pink */
        0x90d030,   /* healing: lime */
    };
    switch (c->kind) {
    case GRK_PENALTY:
    case GRK_PERCENT: return family[c->a >= 0 && c->a < GR_FAMILIES ? c->a : 0];
    case GRK_GAUGE_NEXT: return 0xd0a040;
    case GRK_GAUGE_EVERY: return 0xf0d060;
    case GRK_REVIVE: return 0xf0f0f0;
    case GRK_HEAL_FRONT: return 0x40d0a0;
    case GRK_SYSTEM: return 0xc040c0;
    case GRK_SUB: return 0x9050e0;
    case GRK_GAUGE: return 0x8060a0;
    case GRK_GROOVE: return 0x3090b0;
    default: return 0x808080;
    }
}


/* ---- what the fight code asks ---- */

static int clamp_int(int64_t v, int lo, int hi) {
    return v < lo ? lo : v > hi ? hi : (int)v;
}

static int scaled(int v, uint32_t mult, int hi) {
    return clamp_int((int64_t)v * mult / MULT_ONE, 0, hi);
}

static void note(const char* what, int from, int to) {
    /* a few lines for each kind of effect, for the log */
    static const char* seen[16];
    static int count[16];
    int k;
    if (gr_log == NULL || from == to) {
        return;
    }
    for (k = 0; k < 15 && seen[k] != NULL && seen[k] != what; k++) {
    }
    if (seen[k] == NULL) {
        seen[k] = what;
    }
    if (count[k] < 6) {
        count[k]++;
        gr_log("groove run: %s %d -> %d", what, from, to);
    }
}

#define INT_TOP 0x7fffffff

int gr_hit_damage(int dm, int attacker_player, int defender_player, int combo_hit) {
    int out = dm;
    if (!run.active || dm <= 0) {
        return dm;
    }
    {   /* the first hits of a run, with the game's combo count as the hook sees it, to settle whether the second hit reads 2 */
        static int shown;
        if (gr_log != NULL && shown < 30) {
            shown++;
            gr_log("groove run: a hit of %d, combo count %d, %s attacking", dm, combo_hit,
                   attacker_player ? "the player" : defender_player ? "the enemy" : "nobody's side");
        }
    }
    if (attacker_player) {
        const struct run_state* a = &runs[versus ? pair_attacker : cur];
        out = scaled(out, a->mult[GR_DAMAGE], INT_TOP);
        if (combo_hit >= 2) {
            out = scaled(out, a->mult[GR_COMBO], INT_TOP);
        }
    }
    if (defender_player) {
        out = scaled(out, runs[versus ? pair_defender : cur].mult[GR_REDUCTION], INT_TOP);
    }
    note("hit damage", dm, out);
    return out;
}

int gr_chip(int dm, int attacker_player, int defender_player) {
    int out = dm;
    if (!run.active || dm <= 0) {
        return dm;
    }
    if (attacker_player) {
        out = scaled(out, runs[versus ? pair_attacker : cur].mult[GR_CHIP], INT_TOP);
    }
    if (defender_player) {
        out = scaled(out, runs[versus ? pair_defender : cur].mult[GR_CHIP_RED], INT_TOP);
    }
    if (out < 100) {
        out = 100;      /* the game's own floor for a chip hit */
    }
    note("chip damage", dm, out);
    return out;
}

int gr_vitality(int vit_max) {
    int out;
    if (!run.active) {
        return vit_max;
    }
    out = scaled(vit_max, run.mult[GR_VITALITY], GR_VIT_CEILING);
    note("vitality maximum", vit_max, out);
    return out;
}

int gr_guard(int guard_max) {
    int out;
    if (!run.active) {
        return guard_max;
    }
    out = scaled(guard_max, run.mult[GR_GUARD], GR_GUARD_CEILING);
    note("guard maximum", guard_max, out);
    return out;
}

int gr_gauge_gain(int gain, int attacker_player, int gauge_type) {
    int out;
    if (!run.active || !attacker_player || gain <= 0) {
        return gain;
    }
    if (gauge_type != 0 && gauge_type != 1 && gauge_type != 2 && gauge_type != 4) {
        return gain;
    }
    out = scaled(gain, run.mult[GR_GAUGE_GAIN], 32767);
    note("gauge gain", gain, out);
    return out;
}

int gr_heal(int heal, int damage_max) {
    int out;
    if (!run.active || heal <= 0) {
        return heal;
    }
    out = scaled(heal, run.mult[GR_HEAL], damage_max);
    if (run.mult[GR_HEAL] >= MULT_ONE && out < heal) {
        out = heal < damage_max ? heal : damage_max;
    }
    note("round heal", heal, out);
    return out;
}

int gr_gauge_fill_now(void) {
    if (!run.active) {
        return 0;
    }
    if (run.gauge_every) {
        note("full gauge at the round's start (every round)", 0, 1);
        return 1;
    }
    if (run.gauge_next) {
        run.gauge_next = 0;
        note("full gauge at the round's start (next round)", 0, 1);
        return 1;
    }
    return 0;
}

/* ---- EX VERSUS ---- */

/* what the game's frames change here, for rollback to keep */
void gr_state(void (*add)(void* p, size_t n, const char* name)) {
    add(runs, sizeof runs, "groove cards");
    add(&cur, sizeof cur, "groove cards' side");
    add(&versus, sizeof versus, "groove cards' versus");
    add(&pair_attacker, sizeof pair_attacker, "groove cards' attacker");
    add(&pair_defender, sizeof pair_defender, "groove cards' defender");
    add(&table, sizeof table, "groove cards' table");
    add(seen_vit, sizeof seen_vit, "groove cards' vitality");
    add(seen_guard, sizeof seen_guard, "groove cards' guard");
    add(&seen_owned, sizeof seen_owned, "groove cards' abilities");
    add(&seen_gauge, sizeof seen_gauge, "groove cards' gauge");
}

void gr_vs_start(uint32_t seed) {
    gr_run_start(seed, -1, 0);
    runs[1] = runs[0];
    runs[1].rng = runs[0].rng ^ 0x5bd1e995u;
    versus = 1;
}

int gr_versus(void) {
    return versus;
}

void gr_side(int side) {
    cur = versus ? side & 1 : 0;
}

void gr_pair(int attacker, int defender) {
    pair_attacker = attacker & 1;
    pair_defender = defender & 1;
}

/* a side's state, for what may still be taken: a fight's maximums aren't known yet, and no gauge is chosen */
static GR_CONTEXT vs_context(void) {
    GR_CONTEXT c = { GRM_ALL, 0, 0, 0, 0, 0, 1, 0, 0, 1, 0 };
    c.gauge_type = run.gauge[0] >= 0 ? run.gauge[0] : 0;
    return c;
}

int gr_vs_turn(void) {
    static const int order[GR_VS_PICKS] = { 0, 1, 1, 0, 0, 1 };
    if (!versus || table.pick >= table.picks) {
        return -1;
    }
    return table.loser >= 0 ? table.loser : order[table.pick];
}

void gr_vs_deal(int loser) {
    int i, j, tries;
    if (!versus) {
        return;
    }
    memset(&table, 0, sizeof table);
    table.loser = loser;
    table.n = loser < 0 ? GR_VS_POOL : GR_OFFER_SIZE;
    table.picks = loser < 0 ? GR_VS_PICKS : 1;
    cur = 0;
    for (i = 0; i < table.n; i++) {
        /* the draft's table has two abilities or gauges; a loser's choice has one a time in four */
        const int special = loser < 0 ? i == 2 || i == 5 : i == 1 && rnd_below(4) == 0;
        for (tries = 0; tries < 200; tries++) {
            const GR_CARD c = special ? ability_card(0) : main_card();
            int dup = c.kind == GRK_HEAL_FRONT;
            for (j = 0; j < i; j++) {
                /* one card a family on the table, so it offers a spread */
                dup |= same_card(&table.card[j], &c) || (c.kind == GRK_PERCENT && table.card[j].kind == GRK_PERCENT && table.card[j].a == c.a);
            }
            table.card[i] = c;
            if (!dup) {
                break;
            }
        }
    }
}

int gr_vs_count(void) {
    return table.n;
}

const GR_CARD* gr_vs_card(int i) {
    return &table.card[i >= 0 && i < table.n ? i : 0];
}

int gr_vs_taken(int i) {
    return i >= 0 && i < table.n ? table.taken[i] : 0;
}

int gr_vs_ok(int i) {
    const int side = gr_vs_turn();
    GR_CONTEXT c;
    if (side < 0 || i < 0 || i >= table.n || table.taken[i]) {
        return 0;
    }
    cur = side;
    c = vs_context();
    return gr_effective(&table.card[i], &c);
}

int gr_vs_change(int i, char* now, char* then) {
    const int side = gr_vs_turn();
    GR_CONTEXT c;
    now[0] = then[0] = 0;
    if (side < 0 || i < 0 || i >= table.n || table.taken[i]) {
        return 0;
    }
    cur = side;
    c = vs_context();
    return gr_card_change(&table.card[i], &c, now, then);
}

int gr_vs_take(int i) {
    const int side = gr_vs_turn();
    GR_CONTEXT c;
    if (!gr_vs_ok(i)) {
        return 0;
    }
    cur = side;
    c = vs_context();
    gr_pick(&table.card[i], &c);
    table.taken[i] = side + 1;
    table.pick++;
    return 1;
}

/* ---- a run from the environment ---- */

int gr_env_start(void) {
    static const char* const family_name[GR_FAMILIES] = {
        "damage", "vitality", "reduction", "gain", "guard", "chip", "chipred", "combo", "heal",
    };
    const char* cards = getenv("CVS2_GROOVE_CARDS");
    const char* seed = getenv("CVS2_GROOVE_SEED");
    GR_CONTEXT ctx = { GRM_RATIO, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0 };
    const char* p;
    if (cards == NULL) {
        return 0;
    }
    gr_run_start(seed != NULL ? (uint32_t)strtoul(seed, NULL, 10) : 1u, -1, 0);
    for (p = cards; *p != 0;) {
        char name[24];
        int value = 0;
        size_t len = strcspn(p, ",");
        GR_CARD c = { GRK_PERCENT, 0, 0 };
        int f, i, ok = 0;
        snprintf(name, sizeof name, "%.*s", (int)(len < sizeof name ? len : sizeof name - 1), p);
        {
            char* colon = strchr(name, ':');
            if (colon != NULL) {
                value = atoi(colon + 1);
                *colon = 0;
            }
        }
        for (f = 0; f < GR_FAMILIES; f++) {
            if (strcmp(name, family_name[f]) == 0) {
                for (i = 0; i < GR_VALUES; i++) {
                    if (gr_value_pct[i] == value) {
                        c.a = (int8_t)f;
                        c.b = (int8_t)i;
                        ok = 1;
                    }
                }
            }
        }
        if (strcmp(name, "gauge_next") == 0) {
            c.kind = GRK_GAUGE_NEXT;
            ok = 1;
        } else if (strcmp(name, "gauge_every") == 0) {
            c.kind = GRK_GAUGE_EVERY;
            ok = 1;
        } else if (strcmp(name, "system") == 0 && value >= 0 && value < 64) {
            c.kind = GRK_SYSTEM;
            c.a = (int8_t)value;
            ok = 1;
        } else if (strcmp(name, "sub") == 0 && value >= 0 && value < 1024) {
            c.kind = GRK_SUB;
            c.a = (int8_t)(value & 0xff);
            c.b = (int8_t)(value >> 8);
            ok = 1;
        } else if (strcmp(name, "gauge") == 0 && value >= 0 && value < GR_GAUGES) {
            c.kind = GRK_GAUGE;
            c.a = (int8_t)value;
            ok = 1;
        }
        if (ok) {
            /* the context lets every card through: a test picks what it names */
            ctx.gauge_type = run.gauge[0] >= 0 ? run.gauge[0] : 0;
            ctx.vit_max = 0;
            ctx.guard_max = 0;
            gr_pick(&c, &ctx);
            if (c.kind == GRK_GAUGE) {
                ctx.gauge_type = run.gauge[0];
            }
        } else if (gr_log != NULL) {
            gr_log("groove run: CVS2_GROOVE_CARDS: '%s' is not a card", name);
        }
        p += len;
        if (*p == ',') {
            p++;
        }
    }
    return 1;
}

/* a block of memory for the game's own code to borrow for a while (the game's malloc is a stub that gives nothing) */
#include <stdlib.h>
void* host_temp_alloc(size_t size) { return malloc(size); }
void host_temp_free(void* p) { free(p); }

/* a place in the program for data the game keeps a pointer to: the same one for key each time, so that a frame run
   again finds it where it was, and the same in both netplay sides' programs, whose checksums leave such a pointer a
   mark (an allocated block's address would differ) */
void* host_kept(const void* key) {
    static const void* keys[2];
    static unsigned char kept[2][0x100000] __attribute__((aligned(32)));
    int i;
    for (i = 0; i < 2; i++) {
        if (keys[i] == key || keys[i] == NULL) {
            keys[i] = key;
            return kept[i];
        }
    }
    return NULL;
}
