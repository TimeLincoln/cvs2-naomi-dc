/*
 * test_groove_run.c  Checks Groove Endless's card engine (groove_run.c) alone: the odds of the offers, which cards are
 * dealt greyed out, what a pick multiplies, the reroll, the clamps to the game's field sizes, and that the same seed gives
 * the same offers. Exits 1 on a failed check. From port/:
 *
 *   gcc -O2 -Wall -Iinclude sys/groove_run.c sys/test_groove_run.c -o test_groove_run && ./test_groove_run
 *
 * or the CMake target test_groove_run.
 */

#include <math.h>
#include <stdio.h>
#include <string.h>

#include <assert.h>
#include "groove_run.h"

static int failed;

#define CHECK(cond, ...) \
    do { \
        if (!(cond)) { \
            printf("FAIL line %d: ", __LINE__); \
            printf(__VA_ARGS__); \
            printf("\n"); \
            failed++; \
        } \
    } while (0)

static GR_CONTEXT ctx(int mode, int gauge) {
    GR_CONTEXT c = { mode, gauge, 14400, 48, 1, 1, 1, 0, 0, 0, 0 };
    return c;
}

static GR_CARD pct(int family, int pct_value) {
    GR_CARD c = { GRK_PERCENT, (int8_t)family, 0 };
    int i;
    for (i = 0; i < GR_VALUES; i++) {
        if (gr_value_pct[i] == pct_value) {
            c.b = (int8_t)i;
        }
    }
    return c;
}

static void odds(void) {
    const int N = 200000;
    int ability_offers = 0, revive_offers = 0, i, k, dup_offers = 0;
    int value_count[GR_VALUES] = { 0 };
    int percent_cards = 0;
    GR_CONTEXT c = ctx(GRM_RATIO, 0);
    gr_run_start(12345, 0, 0);
    for (i = 0; i < N; i++) {
        GR_OFFER o;
        int has_ab = 0, has_rev = 0;
        gr_offer(&o, &c);
        for (k = 0; k < GR_OFFER_SIZE; k++) {
            int j;
            has_ab |= o.card[k].kind == GRK_SYSTEM || o.card[k].kind == GRK_SUB || o.card[k].kind == GRK_GAUGE;
            has_rev |= o.card[k].kind == GRK_REVIVE;
            if (o.card[k].kind == GRK_PERCENT) {
                value_count[(int)o.card[k].b]++;
                percent_cards++;
            }
            for (j = 0; j < k; j++) {
                if (memcmp(&o.card[j], &o.card[k], sizeof o.card[0]) == 0) {
                    dup_offers++;
                    j = k;
                }
            }
        }
        ability_offers += has_ab;
        revive_offers += has_rev;
    }
    printf("ability or gauge in %.2f%% of offers, revive in %.2f%% (ratio), duplicates in %d offers\n",
           100.0 * ability_offers / N, 100.0 * revive_offers / N, dup_offers);
    CHECK(fabs(100.0 * ability_offers / N - 10.0) < 1.0, "ability odds %.2f", 100.0 * ability_offers / N);
    CHECK(fabs(100.0 * revive_offers / N - 20.0) < 1.0, "revive odds %.2f", 100.0 * revive_offers / N);
    CHECK(dup_offers == 0, "duplicate cards in an offer");
    /* the first value against the last: 20 times as likely (weights 10000 and 500) */
    printf("value counts:");
    for (i = 0; i < GR_VALUES; i++) {
        printf(" +%d:%d", gr_value_pct[i], value_count[i]);
    }
    printf("\n");
    CHECK(value_count[0] > value_count[1] && value_count[1] > value_count[2] && value_count[7] > value_count[8],
          "weights don't fall with the value");
    CHECK(fabs((double)value_count[0] / value_count[8] - 20.0) < 2.5, "first over last is %.2f, not about 20",
          (double)value_count[0] / value_count[8]);
    (void)percent_cards;
    /* not a ratio team: no revive */
    {
        GR_CONTEXT e = ctx(GRM_ENDLESS, 0);
        int r = 0;
        for (i = 0; i < 20000; i++) {
            GR_OFFER o;
            gr_offer(&o, &e);
            for (k = 0; k < GR_OFFER_SIZE; k++) {
                r += o.card[k].kind == GRK_REVIVE;
            }
        }
        CHECK(r == 0, "revive dealt in a run without a team (%d)", r);
    }
}

static void eligibility(void) {
    GR_CONTEXT c = ctx(GRM_RATIO, 0);
    GR_CARD ab = { GRK_SYSTEM, 4, 0 }, gg = { GRK_GAUGE, 0, 0 }, gg2 = { GRK_GAUGE, 4, 0 };
    GR_CARD next = { GRK_GAUGE_NEXT, 0, 0 }, every = { GRK_GAUGE_EVERY, 0, 0 };
    GR_CARD revive = { GRK_REVIVE, 0, 0 }, heal = { GRK_HEAL_FRONT, 0, 0 };
    gr_run_start(1, 0, 0);
    CHECK(gr_effective(&ab, &c), "a new ability is effective");
    CHECK(gr_pick(&ab, &c) == 1 && (gr_ability_mask() & 4), "the pick set the bit");
    CHECK(!gr_effective(&ab, &c) && gr_pick(&ab, &c) == 0, "an owned ability is dealt greyed out and can't be picked");
    CHECK(!gr_effective(&gg, &c), "the held gauge's card is greyed out");
    CHECK(gr_effective(&gg2, &c) && gr_pick(&gg2, &c) && gr_gauge() == 4, "another gauge replaces the held one");
    c.gauge_type = gr_gauge();
    /* gauge gain: C, A, P, N only */
    {
        int g, expect[7] = { 1, 1, 1, 0, 1, 0, 0 };
        GR_CARD gain = pct(GR_GAUGE_GAIN, 5);
        for (g = 0; g < 7; g++) {
            GR_CONTEXT x = c;
            x.gauge_type = g == 6 ? -1 : g;
            CHECK(gr_effective(&gain, &x) == expect[g], "gauge gain for gauge %d", g == 6 ? -1 : g);
        }
    }
    /* vitality at the ceiling, guard at its */
    {
        GR_CARD vit = pct(GR_VITALITY, 5), grd = pct(GR_GUARD, 5);
        GR_CONTEXT x = c;
        x.vit_max = GR_VIT_CEILING;
        x.guard_max = GR_GUARD_CEILING;
        CHECK(!gr_effective(&vit, &x) && !gr_effective(&grd, &x), "vitality and guard at their ceilings");
        x.vit_max = 32000;
        x.guard_max = 100;
        CHECK(gr_effective(&vit, &x) && gr_effective(&grd, &x), "below the ceilings");
    }
    /* revive and heal */
    c.fallen = 0;
    c.front_hurt = 0;
    CHECK(!gr_effective(&revive, &c) && !gr_effective(&heal, &c), "revive with nobody fallen, heal at full vitality");
    c.fallen = 1;
    c.front_hurt = 1;
    CHECK(gr_effective(&revive, &c) && gr_effective(&heal, &c), "revive and heal when they matter");
    {
        GR_CONTEXT e = c;
        e.mode = GRM_ENDLESS;
        CHECK(!gr_effective(&revive, &e), "revive in a run with no team");
    }
    /* the full gauge cards */
    CHECK(gr_effective(&next, &c) && gr_effective(&every, &c), "the full gauge cards are effective at first");
    gr_pick(&next, &c);
    CHECK(!gr_effective(&next, &c) && gr_effective(&every, &c), "the next-round card queued");
    CHECK(gr_gauge_fill_now() == 1 && gr_gauge_fill_now() == 0, "the next-round card fills one round");
    CHECK(gr_effective(&next, &c), "and can be dealt again once used");
    gr_pick(&every, &c);
    CHECK(!gr_effective(&next, &c) && !gr_effective(&every, &c), "nothing to add once every round is held");
    CHECK(gr_gauge_fill_now() == 1 && gr_gauge_fill_now() == 1, "every round fills every round");
}

static void picks(void) {
    GR_CONTEXT c = ctx(GRM_RATIO, 0);
    int i;
    gr_run_start(7, 0, 0);
    gr_pick(&(GR_CARD){ GRK_PERCENT, GR_DAMAGE, 4 }, &c);   /* +10 */
    gr_pick(&(GR_CARD){ GRK_PERCENT, GR_DAMAGE, 8 }, &c);   /* +20 */
    CHECK(gr_mult(GR_DAMAGE) == 1320, "10 then 20 percent multiply to 1.32 (got %u)", gr_mult(GR_DAMAGE));
    gr_pick(&(GR_CARD){ GRK_PERCENT, GR_REDUCTION, 4 }, &c);
    gr_pick(&(GR_CARD){ GRK_PERCENT, GR_REDUCTION, 8 }, &c);
    CHECK(gr_mult(GR_REDUCTION) == 720, "reductions multiply the remaining damage to 0.72 (got %u)", gr_mult(GR_REDUCTION));
    /* no cap: 200 picks of +20 saturate instead of wrapping */
    for (i = 0; i < 200; i++) {
        gr_pick(&(GR_CARD){ GRK_PERCENT, GR_HEAL, 8 }, &c);
    }
    CHECK(gr_mult(GR_HEAL) >= 1000000000u, "heal multiplier saturated high, got %u", gr_mult(GR_HEAL));
    for (i = 0; i < 200; i++) {
        gr_pick(&(GR_CARD){ GRK_PERCENT, GR_CHIP_RED, 8 }, &c);
    }
    CHECK(gr_mult(GR_CHIP_RED) >= 1, "a reduction never reaches zero");
    /* the clamps on what the game stores */
    for (i = 0; i < 100; i++) {
        gr_pick(&(GR_CARD){ GRK_PERCENT, GR_VITALITY, 8 }, &c);
        gr_pick(&(GR_CARD){ GRK_PERCENT, GR_GUARD, 8 }, &c);
    }
    CHECK(gr_vitality(14400) == GR_VIT_CEILING, "vitality clamps at 32767 (%d)", gr_vitality(14400));
    CHECK(gr_guard(48) == GR_GUARD_CEILING, "guard clamps at 127 (%d)", gr_guard(48));
    CHECK(gr_heal(5000, 14400) == 14400, "the heal clamps at the vitality maximum (%d)", gr_heal(5000, 14400));
}

static void effects(void) {
    GR_CONTEXT c = ctx(GRM_ENDLESS, 0);
    gr_run_start(9, 0, 0);
    /* no run: everything unchanged */
    gr_run_end();
    CHECK(gr_hit_damage(500, 1, 0, 3) == 500 && gr_chip(100, 1, 0) == 100 && gr_vitality(14400) == 14400 &&
          gr_guard(48) == 48 && gr_gauge_gain(10, 1, 0) == 10 && gr_heal(100, 14400) == 100 && gr_gauge_fill_now() == 0,
          "no run, no change");
    gr_run_start(9, 0, 0);
    gr_pick(&(GR_CARD){ GRK_PERCENT, GR_DAMAGE, 4 }, &c);       /* +10 */
    gr_pick(&(GR_CARD){ GRK_PERCENT, GR_COMBO, 8 }, &c);        /* +20 */
    gr_pick(&(GR_CARD){ GRK_PERCENT, GR_REDUCTION, 8 }, &c);    /* -20 */
    gr_pick(&(GR_CARD){ GRK_PERCENT, GR_CHIP, 4 }, &c);         /* +10 */
    gr_pick(&(GR_CARD){ GRK_PERCENT, GR_CHIP_RED, 8 }, &c);     /* -20 */
    gr_pick(&(GR_CARD){ GRK_PERCENT, GR_GAUGE_GAIN, 8 }, &c);   /* +20 */
    CHECK(gr_hit_damage(1000, 1, 0, 1) == 1100, "first hit of a combo: damage only (%d)", gr_hit_damage(1000, 1, 0, 1));
    CHECK(gr_hit_damage(1000, 1, 0, 2) == 1320, "second hit: damage and combo (%d)", gr_hit_damage(1000, 1, 0, 2));
    CHECK(gr_hit_damage(1000, 0, 1, 5) == 800, "a hit the player takes is reduced, no player bonus (%d)",
          gr_hit_damage(1000, 0, 1, 5));
    CHECK(gr_hit_damage(1000, 0, 0, 5) == 1000, "neither side the player's: unchanged");
    CHECK(gr_chip(800, 1, 0) == 880, "chip dealt (%d)", gr_chip(800, 1, 0));
    CHECK(gr_chip(800, 0, 1) == 640, "chip taken (%d)", gr_chip(800, 0, 1));
    CHECK(gr_chip(0, 1, 0) == 0, "a blocked hit without chip stays 0");
    CHECK(gr_chip(100, 0, 1) == 100, "chip keeps the game's floor of 100 (%d)", gr_chip(100, 0, 1));
    CHECK(gr_gauge_gain(10, 1, 0) == 12 && gr_gauge_gain(10, 1, 3) == 10 && gr_gauge_gain(10, 0, 0) == 10,
          "gauge gain for the player's C gauge only");
}

static void reroll_and_determinism(void) {
    GR_CONTEXT c = ctx(GRM_RATIO, 0);
    GR_OFFER a, b, o;
    int score = 499999, i;
    gr_run_start(77, 0, 0);
    CHECK(gr_reroll(&o, &c, &score) == 0 && score == 499999, "a score of 499999 can't reroll");
    score = 500000;
    CHECK(gr_reroll(&o, &c, &score) == 1 && score == 0, "500000 buys a reroll, leaving 0");
    score = 1250000;
    gr_reroll(&o, &c, &score);
    gr_reroll(&o, &c, &score);
    CHECK(score == 250000, "two rerolls from 1250000 leave 250000 (%d)", score);
    gr_run_start(31337, 0, 0);
    gr_offer(&a, &c);
    gr_run_start(31337, 0, 0);
    gr_offer(&b, &c);
    CHECK(memcmp(&a, &b, sizeof a) == 0, "the same seed gives the same offer");
    /* the text fits the game's font: uppercase ASCII and a few marks */
    for (i = 0; i < 2000; i++) {
        char t[40];
        int k;
        gr_offer(&o, &c);
        for (k = 0; k < GR_OFFER_SIZE; k++) {
            const char* p;
            gr_card_text(&o.card[k], t, sizeof t);
            for (p = t; *p; p++) {
                CHECK((*p >= 'A' && *p <= 'Z') || (*p >= '0' && *p <= '9') || *p == ' ' || *p == '+' || *p == '-' ||
                          *p == '%',
                      "'%c' in the text \"%s\"", *p, t);
            }
        }
    }
}

static void changes(void) {
    GR_CONTEXT c = ctx(GRM_ENDLESS, 0);
    GR_CARD dmg = { GRK_PERCENT, GR_DAMAGE, 4 }, red = { GRK_PERCENT, GR_REDUCTION, 4 }, vit = { GRK_PERCENT, GR_VITALITY, 4 };
    GR_CARD heal = { GRK_REVIVE, 0, 0 };
    char now[GR_FACE_LEN], then[GR_FACE_LEN];
    gr_run_start(7, 0, 0);
    CHECK(gr_card_change(&dmg, &c, now, then) == 1 && strcmp(now, "NOW 0%") == 0 && strcmp(then, "NEW +10%") == 0,
          "damage +10 from none: %s, %s", now, then);
    CHECK(gr_card_change(&red, &c, now, then) == 1 && strcmp(then, "NEW -10%") == 0, "reduction -10: %s", then);
    CHECK(gr_card_change(&vit, &c, now, then) == 1 && strcmp(now, "NOW 0%") == 0 && strcmp(then, "NEW +10%") == 0,
          "vitality +10: %s, %s", now, then);
    CHECK(gr_card_change(&heal, &c, now, then) == 0 && now[0] == 0, "the other kinds have no change");
    gr_pick(&dmg, &c);
    gr_card_change(&dmg, &c, now, then);
    CHECK(strcmp(now, "NOW +10%") == 0 && strcmp(then, "NEW +21%") == 0, "damage again: %s, %s", now, then);
    gr_run_end();
}

static void grooves(void) {
    GR_CONTEXT c;
    GR_OFFER o;
    GR_CARD to_k = { GRK_GROOVE, 5, 0 }, to_ex = { GRK_GROOVE, 13, 0 };
    int i, k, seen = 0, ex = 0, off = 0, none = 0;
    memset(&c, 0, sizeof c);
    c.abilities = 1, c.groove = 0, c.grooves = 0x3f | 1u << 13;
    gr_run_start(7, -1, 0);
    CHECK(gr_effective(&to_k, &c) && gr_effective(&to_ex, &c), "a change to another groove is taken");
    c.groove = 5;
    CHECK(!gr_effective(&to_k, &c), "not to the one held");
    c.groove = 0;
    for (i = 0; i < 20000; i++) {
        gr_offer(&o, &c);
        for (k = 0; k < GR_OFFER_SIZE; k++) {
            if (o.card[k].kind == GRK_GROOVE) {
                seen++;
                ex += o.card[k].a == 13;
                off += !(c.grooves >> o.card[k].a & 1u);
            }
        }
    }
    CHECK(seen > 0 && ex > 0 && off == 0, "groove cards dealt, only of the grooves given");
    c.grooves = 0;
    for (i = 0; i < 5000; i++) {
        gr_offer(&o, &c);
        for (k = 0; k < GR_OFFER_SIZE; k++) {
            none += o.card[k].kind == GRK_GROOVE;
        }
    }
    CHECK(none == 0, "none without a mask");
    gr_run_end();
}

static void abilities(void) {
    GR_CONTEXT c;
    GR_OFFER o;
    GR_CARD sys = { GRK_SYSTEM, 3, 0 }, sub2 = { GRK_SUB, 2, 1 }, gg = { GRK_GAUGE, 4, 0 };
    int i, k, bad = 0, sizes[2] = { 0, 0 };
    memset(&c, 0, sizeof c);
    c.abilities = 1;
    c.owned = 0x0004u | 0x0040u | 0x0100u;
    gr_run_start(3, -1, 0);
    CHECK(gr_pick(&sys, &c) == 1 && gr_abilities_with(c.owned) == (3u | 0x40u | 0x100u), "a system set replaces the system only");
    CHECK(gr_pick(&sub2, &c) == 1 && gr_abilities_with(c.owned) == (3u | gr_card_mask(&sub2)), "a sub system set replaces the sub system only");
    CHECK(!gr_effective(&sys, &c), "the set held has no effect");
    gr_run_start(3, -1, 0);
    gr_target(1);
    CHECK(gr_pick(&sys, &c) == 1 && gr_pick(&gg, &c) == 1, "cards to one member");
    gr_fighter(0);
    CHECK(gr_abilities_with(c.owned) == c.owned && gr_gauge() == -1 && gr_groups() == 0, "the others are as they were");
    gr_fighter(1);
    CHECK(gr_gauge() == 4 && gr_groups() == 1 && !gr_gauge_changed(), "that member's own, the meter kept");
    gr_target(-1);
    for (i = 0; i < 40000; i++) {
        gr_offer(&o, &c);
        for (k = 0; k < GR_OFFER_SIZE; k++) {
            const unsigned m = gr_card_mask(&o.card[k]);
            int n = 0, bit;
            if (o.card[k].kind != GRK_SYSTEM && o.card[k].kind != GRK_SUB) {
                continue;
            }
            for (bit = 0; bit < 16; bit++) {
                n += m >> bit & 1u;
            }
            sizes[o.card[k].kind == GRK_SUB] |= 1 << n;
            bad += (m >> 6 & 3u) == 3u || (m >> 8 & 3u) == 3u || n == 0;
        }
    }
    CHECK(bad == 0 && sizes[0] == 0x7e && sizes[1] == 0x1fe, "rolls of every size, never empty or with both of a pair");
    gr_run_end();
}

static void vs(void) {
    static const int order[GR_VS_PICKS] = { 0, 1, 1, 0, 0, 1 };
    GR_CARD dmg = { GRK_PERCENT, GR_DAMAGE, 8 };
    GR_CONTEXT c = ctx(GRM_ALL, 0);
    int i, k, held;
    for (k = 1; k < 200; k++) {
        gr_vs_start((uint32_t)k);
        gr_vs_deal(-1);
        CHECK(gr_vs_count() == GR_VS_POOL, "the table");
        for (i = 0; i < GR_VS_PICKS; i++) {
            CHECK(gr_vs_turn() == order[i], "snake order at %d", i);
            for (held = 0; held < GR_VS_POOL && !gr_vs_take(held); held++) {
            }
            CHECK(held < GR_VS_POOL, "a card to take at %d, seed %d", i, k);
        }
        CHECK(gr_vs_turn() == -1, "drafted");
        gr_vs_deal(1);
        CHECK(gr_vs_count() == GR_OFFER_SIZE && gr_vs_turn() == 1, "the loser's choice");
        gr_run_end();
    }
    gr_vs_start(7);
    gr_side(0);
    gr_pick(&dmg, &c);
    gr_pair(0, 1);
    CHECK(gr_hit_damage(1000, 1, 1, 0) == 1200, "side 0 hits harder");
    gr_pair(1, 0);
    CHECK(gr_hit_damage(1000, 1, 1, 0) == 1000, "side 1 doesn't");
    gr_run_end();
    CHECK(!gr_versus() && gr_hit_damage(1000, 1, 1, 0) == 1000, "ended");
}

int main(void) {
    vs();
    odds();
    eligibility();
    picks();
    effects();
    reroll_and_determinism();
    changes();
    abilities();
    grooves();
    if (failed) {
        printf("%d checks failed\n", failed);
        return 1;
    }
    /* penalties: a run's offers hold some, each pays in proportion, worsens its family and shows the change */
    {
        GR_CONTEXT c = { GRM_ALL, 0, 15000, 48, 0, 0, 1, 0, 0, 0, 0 };
        GR_OFFER o;
        GR_CARD p = { GRK_PENALTY, GR_DAMAGE, GR_VALUES - 1 };
        char now[GR_FACE_LEN], then[GR_FACE_LEN];
        int k, j, seen = 0;
        gr_run_start(7, 0, 0);
        for (k = 0; k < 200; k++) {
            gr_offer(&o, &c);
            for (j = 0; j < GR_OFFER_SIZE; j++) {
                seen += o.card[j].kind == GRK_PENALTY;
                assert((gr_card_pay(&o.card[j]) > 0) == (o.card[j].kind == GRK_PENALTY));
            }
        }
        assert(seen > 30);
        assert(gr_card_pay(&p) == 5000000);
        assert(gr_card_change(&p, &c, now, then) && strcmp(then, "NEW -20%") == 0);
        assert(gr_pick(&p, &c) && gr_mult(GR_DAMAGE) == 800);
        p.a = GR_REDUCTION;
        assert(gr_pick(&p, &c) && gr_mult(GR_REDUCTION) == 1200);
        gr_run_end();
    }
    printf("all checks passed\n");
    return 0;
}
