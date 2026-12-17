/*
 * menu_sdl.c  The F1 menu over the paused game, on tabs: CONTROLS (each player's keys and buttons), SETTINGS (the
 * sound's limiter, output, mode and volume, the arcade's free play, unlock all, the arcade's region, the Dreamcast's
 * language, the arcade disc (in a build with the US disc's game), the test menu, a restart, the update reminder and
 * exit), DISPLAY (the picture and the pacing) and NETPLAY (netmenu_sdl.c). A newer release shows at the top on every
 * tab, where UPDATE NOW puts it in; its box is also the note at the start. Drawn in menu_look.c's look; the keys, a
 * controller or the mouse work it
 */

#include <stdio.h>
#include <string.h>

#include "sdl_front.h"

#include "aica.h"
#include "naomi_host.h"
#include "rd.h"
#include "input_sdl.h"
#include "menu_sdl.h"
#include "savestate.h"
#include "menu_font.h"
#include "menu_look.h"
#include "snd.h"
#include "update_check.h"
#ifdef CVS2_NETPLAY
#include "netplay.h"
#include "netmenu_sdl.h"
#include "net_play.h"
#endif

enum { SCALE = 2, CW = 6 * SCALE, CH = 18, LEFT = 32, TOP = 16 };     /* lines of up to 18, closer when more */

static uint32_t* dst;
static int dst_w, dst_h, line_h = CH;
static int scroll, scroll_page = -1;      /* a tab taller than the screen: the lines scrolled off its top */

static int testing;         /* CONTROLS' BUTTON TEST is up */
static int nudge(int line);

static void draw_text(int col, int line, const char* s, uint32_t color) {
    int x = LEFT + col * CW;
    for (; *s != 0 && x + CW <= dst_w - LEFT / 2; s++, x += CW) {
        char c[2] = { *s, 0 };
        menu_text(dst, dst_w, dst_h, x, TOP + line * line_h + nudge(line), c, color, SCALE);
    }
}

static const char* const labels[ACTIONS] = {
    "UP", "DOWN", "LEFT", "RIGHT", "LIGHT PUNCH", "MEDIUM PUNCH", "HEAVY PUNCH",
    "LIGHT KICK", "MEDIUM KICK", "HEAVY KICK", "START", "COIN",
};

/* CONTROLS has the keys and ROW_DEFAULTS, DISPLAY the picture's rows and the pacing's, SETTINGS the rest; NETPLAY is
   netmenu_sdl.c's */
enum {
    PAGE_CONTROLS, PAGE_SETTINGS, PAGE_DISPLAY,
#ifdef CVS2_NETPLAY
    PAGE_NETPLAY,
#endif
    PAGE_STATES,
    PAGES
};
/* the controls' first rows, over the actions': the player, and the player's controller */
#define ROW_PLAYER (-2)
#define ROW_PAD (-1)
/* the cheats are SETTINGS' rows: each a bit of host_cheats (s_play.c's cheat_apply) and its key in cvs2.cfg */
enum { CHEATS = 5 };
enum {
    ROW_BUTTONS = ACTIONS, ROW_DEFAULTS, ROW_RENDERER, ROW_PICTURE, ROW_SPRITES, ROW_HUD, ROW_SCALE, ROW_FULL, ROW_RATE, ROW_VSYNC,
    ROW_VRR, ROW_EARLY, ROW_SCALER, ROW_SCANLINES, ROW_SCANSIZE, ROW_MASK, ROW_CURVE, ROW_HITBOXES, ROW_FRAMEDATA,
    ROW_INPUTS, ROW_SOUND, ROW_OUTPUT, ROW_MODE, ROW_VOLUME, ROW_FREEPLAY, ROW_UNLOCK, ROW_GAME,
#ifdef CVS2_ARCADE
    ROW_REGION,
#endif
#ifdef CVS2_DC
    ROW_LANGUAGE,
#endif
#ifdef CVS2_US
    ROW_DISC,
#endif
    ROW_TEST, ROW_RESTART, ROW_CHEAT_FIRST,
    ROW_UPDATE = ROW_CHEAT_FIRST + CHEATS, ROW_DONE, ROW_EXIT, ROWS
};
static const struct {
    const char* name;
    int bit;
    const char* key;
} cheats[CHEATS] = {
    { "VITALITY P1", HOST_CHEAT_VITAL_P1, "cheat_vitality_p1" },
    { "VITALITY P2", HOST_CHEAT_VITAL_P2, "cheat_vitality_p2" },
    { "GAUGE P1", HOST_CHEAT_GAUGE_P1, "cheat_gauge_p1" },
    { "GAUGE P2", HOST_CHEAT_GAUGE_P2, "cheat_gauge_p2" },
    { "TIME", HOST_CHEAT_TIME, "cheat_time" },
};

/* the scaling (main_sdl.c's) and the borders round a picture smaller than the window */
static const struct {
    const char* name;
    int mode, pillars;
} scales[] = {
    { "integer, pillars", 1, 1 }, { "integer, black", 1, 0 }, { "fit, pillars", 0, 1 }, { "fit, black", 0, 0 },
    { "stretch", 2, 1 },
};
enum { SCALES = sizeof scales / sizeof scales[0] };

static int scale_now(void) {
    const char* p = config_get("pillars");
    int pillars = p == NULL || strcmp(p, "off") != 0, i;
    for (i = 0; i < SCALES; i++) {
        if (scales[i].mode == scale_mode() && (scales[i].mode == 2 || scales[i].pillars == pillars)) {
            return i;
        }
    }
    return 0;
}

static void change_scale(int way) {
    int now = (scale_now() + way + SCALES) % SCALES;
    if (scales[now].mode != 2) {
        config_set("pillars", scales[now].pillars ? "on" : "off");
    }
    scale_set(scales[now].mode);
}

/* a row left out: the sound's mode but on Windows; the Dreamcast's language with no English patch there */
static int row_hidden(int a) {
#ifdef CVS2_DC
    return (a == ROW_MODE && sdl_audio_mode() < 0) || (a == ROW_LANGUAGE && !host_english_found) ||
           (a == ROW_GAME && !game_choice());
#else
    return (a == ROW_MODE && sdl_audio_mode() < 0) || (a == ROW_GAME && !game_choice());
#endif
}

/* the arcade's free play and test menu: greyed out in the Dreamcast version */
static int arcade(void) {
    return strstr(game_title(), "Arcade") != NULL;
}

/* the rows with a value to turn, between its arrows: the rest are done, not set */
static int has_value(int a) {
    return a != ROW_TEST && a != ROW_RESTART && a != ROW_DONE && a != ROW_EXIT;
}

/* each tab's rows: from its first to the next tab's first */
static int page_first(int p) {
    return p == PAGE_CONTROLS ? ROW_PLAYER : p == PAGE_DISPLAY ? ROW_RENDERER : ROW_SOUND;
}

static int page_end(int p) {
    return p == PAGE_CONTROLS ? ROW_DEFAULTS + 1 : p == PAGE_DISPLAY ? ROW_SOUND : ROWS;
}

/* the rate: netplay's own while it plays */
static int netting(void) {
#ifdef CVS2_NETPLAY
    return net_on();
#else
    return 0;
#endif
}

static int row_off(int a) {
    if (a == ROW_RATE) {
        return netting();
    }
    if (a == ROW_EARLY) {     /* a frame waits for its refresh with vsync, and netplay's frames keep their times */
        return netting() || vsync_now() == 1;
    }
#ifdef CVS2_ARCADE
    if (a == ROW_REGION) {
        return !arcade();
    }
#endif
    return (a == ROW_FREEPLAY || a == ROW_TEST) && !arcade();
}

/* DISPLAY's and SETTINGS' groups: the name over each group's first row ("" for a gap alone), or NULL */
static const char* group(int a) {
    return a == ROW_RENDERER       ? "SCREEN"
           : a == ROW_RATE         ? "TIMING"
           : a == ROW_SCALER       ? "RETRO FILTERS"
           : a == ROW_HITBOXES     ? "OVERLAY"
           : a == ROW_SOUND        ? "SOUND"
           : a == ROW_FREEPLAY     ? "GAME"
           : a == ROW_CHEAT_FIRST  ? "CHEATS (OFF IN NETPLAY)"
           : a == ROW_UPDATE       ? "UPDATES"
           : a == ROW_DONE         ? ""
                                   : NULL;
}

/* CONTROLS' boxes, from the controller's down to the keys', sit a little lower: a gap under PLAYER like the one
   between two boxes */
enum { GAP = 8 };

/* the line each row is on: CONTROLS' keys, then DEFAULT CONTROLS; DISPLAY's and SETTINGS' rows in groups, each after a
   gap and its name. A hidden row takes no line. ROWS: the gap after SETTINGS' last */
static int row_line(int a) {
    int i, line = 1;
    if (a < 0) {
        return a == ROW_PLAYER ? 2 : 4;
    }
    if (a < ACTIONS) {
        return 7 + a;
    }
    if (a == ROW_BUTTONS) {
        return 8 + ACTIONS;
    }
    if (a == ROW_DEFAULTS) {
        return 9 + ACTIONS;
    }
    for (i = a >= ROW_SOUND ? ROW_SOUND : ROW_RENDERER; i <= a && i < ROWS; i++) {
        line += group(i) == NULL ? 0 : group(i)[0] != 0 ? 2 : 1;
        line += i < a && !row_hidden(i);
    }
    return line;
}

static const char* const pictures[] = { "exact", "fast", "lite+fast", "fast+half" };
enum { PICTURES = sizeof pictures / sizeof pictures[0] };

static const char* picture(void) {
    return config_get("render") != NULL ? config_get("render") : "exact";
}

/* the GPU's: its resolution and aa */
static const struct {
    const char *name, *resolution, *aa;
} gpu_pictures[] = {
    { "auto", "auto", "1" }, { "auto, aa 2x", "auto", "2" }, { "auto, aa 3x", "auto", "3" }, { "auto, aa 4x", "auto", "4" },
    { "1x, the arcade's", "1", "1" },
};
enum { GPU_PICTURES = sizeof gpu_pictures / sizeof gpu_pictures[0] };

static int gpu_picture(void) {
    const char* r = config_get("resolution") != NULL ? config_get("resolution") : "auto";
    const char* a = config_get("aa") != NULL ? config_get("aa") : "1";
    int i;
    for (i = 0; i < GPU_PICTURES; i++) {
        if (strcmp(r, gpu_pictures[i].resolution) == 0 && strcmp(a, gpu_pictures[i].aa) == 0) {
            return i;
        }
    }
    return -1;
}

static const char* const sprite_modes[] = { "sharp", "smooth", "pixel", "arcade" };
enum { SPRITE_MODES = sizeof sprite_modes / sizeof sprite_modes[0] };

static int sprites(void) {
    const char* s = config_get("sprites") != NULL ? config_get("sprites") : "sharp";
    int i;
    for (i = 0; i < SPRITE_MODES; i++) {
        if (strcmp(s, sprite_modes[i]) == 0) {
            return i;
        }
    }
    return 0;
}

static void change_sprites(int way) {
    config_set("sprites", sprite_modes[(sprites() + way + SPRITE_MODES) % SPRITE_MODES]);
#ifdef CVS2_SDL3
    view_settings();
#endif
}

static const char* const hud_modes[] = { "arcade", "smooth", "sharp" };
enum { HUD_MODES = sizeof hud_modes / sizeof hud_modes[0] };

static const char* hud(void) {
    return config_get("hud") != NULL ? config_get("hud") : "arcade";
}

static void change_hud(int way) {
    int i, now = 0;
    for (i = 0; i < HUD_MODES; i++) {
        if (strcmp(hud(), hud_modes[i]) == 0) {
            now = i;
        }
    }
    config_set("hud", hud_modes[(now + way + HUD_MODES) % HUD_MODES]);
#ifdef CVS2_SDL3
    view_settings();
#endif
}

static void change_picture(int way) {
    int i, now = -1;
#ifdef CVS2_SDL3
    if (renderer_kind() != RENDERER_SOFT) {
        now = gpu_picture();
        now = now < 0 ? 0 : (now + way + GPU_PICTURES) % GPU_PICTURES;
        /* with a filter on, the picture is 1280 by 960 at least: the arcade's 1x is no choice */
        for (i = 0; i < GPU_PICTURES && pf_active(filter_get()) && strcmp(gpu_pictures[now].resolution, "1") == 0; i++) {
            now = (now + way + GPU_PICTURES) % GPU_PICTURES;
        }
        config_set("resolution", gpu_pictures[now].resolution);
        config_set("aa", gpu_pictures[now].aa);
        view_settings();
        return;
    }
#endif
    for (i = 0; i < PICTURES; i++) {
        if (strcmp(picture(), pictures[i]) == 0) {
            now = i;
        }
    }
    now = now < 0 ? 0 : (now + way + PICTURES) % PICTURES;
    config_set("render", pictures[now]);
    rd_quality(pictures[now]);
}

/* free play, the arcade's, at once; unlock all, from the next game on (each game takes it as it starts); both kept
   in cvs2.cfg */
static void change_freeplay(void) {
    host_set_freeplay(!host_freeplay);
    config_set("freeplay", host_freeplay ? "on" : "off");
}

/* the version for the next restart (start.c's game_next), kept as cvs2.cfg's mode: the arcade or the Dreamcast */
static void change_game(void) {
    game_next_set(game_next() == 0 ? 1 : 0);
}

static void change_unlock(void) {
    host_unlock = !host_unlock;
    config_set("unlock", host_unlock ? "all" : "off");
}

/* the cheats (s_play.c's cheat_apply), at once, both sides, each kept in cvs2.cfg: cheat_vitality, cheat_gauge and
   cheat_time */
static void change_cheat(int bit, const char* key) {
#ifdef CVS2_NETPLAY
    if (net_on()) {
        host_cheats = 0;    /* none in a netplay session */
        return;
    }
#endif
    host_cheats ^= bit;
    config_set(key, host_cheats & bit ? "on" : "off");
}

/* the retro filters, at once, kept in cvs2.cfg as filter (off, sharp, 2xsai, xbr), and scanlines, mask and curve: how much,
   0 (off) to 100 in tens */
static void change_video(int a, int way) {
    static const char* const names[PF_SCALERS] = { "off", "sharp", "2xsai", "xbr" };
    char value[16];
    if (a == ROW_SCALER) {
        config_set("filter", names[(filter_get()->scaler + way + PF_SCALERS) % PF_SCALERS]);
    } else if (a == ROW_SCANSIZE) {
        snprintf(value, sizeof value, "%d", (filter_get()->size - 1 + way + 3) % 3 + 1);
        config_set("scanline_size", value);
    } else if (a == ROW_HITBOXES) {
        host_hitboxes = !host_hitboxes;
        config_set("hitboxes", host_hitboxes ? "on" : "off");
        return;
    } else if (a == ROW_FRAMEDATA) {
        host_framedata = !host_framedata;
        config_set("framedata", host_framedata ? "on" : "off");
        return;
    } else if (a == ROW_INPUTS) {
        host_inputs = !host_inputs;
        config_set("inputs", host_inputs ? "on" : "off");
        return;
    } else {
        int v = a == ROW_SCANLINES ? filter_get()->scanlines : a == ROW_MASK ? filter_get()->mask : filter_get()->curve;
        v = (v / 10 * 10 + way * 10 + 110) % 110;       /* 0, 10 ... 100, round */
        snprintf(value, sizeof value, "%d", v);
        config_set(a == ROW_SCANLINES ? "scanlines" : a == ROW_MASK ? "mask" : "curve", value);
    }
    filter_load();
#ifdef CVS2_SDL3
    /* a filter doubles the picture at least: the picture was 1x, it is auto now (the arcade's 1x isn't a choice with one on) */
    if (pf_active(filter_get()) && renderer_kind() != RENDERER_SOFT && gpu_picture() >= 0 &&
        strcmp(gpu_pictures[gpu_picture()].resolution, "1") == 0) {
        config_set("resolution", "auto");
        config_set("aa", "1");
        view_settings();
    }
#endif
}

/* the sound's limiter (aica.c), at once, kept in cvs2.cfg as sound_limit; on by default, off the board's mix exactly */
static void change_sound(void) {
    aica_set_limit(!aica_limit());
    config_set("sound_limit", aica_limit() ? "on" : "off");
}

/* the sound's output (sdl_audio.c), at once, kept in cvs2.cfg as audio_device: the default, then each output SDL
   lists, by its name */
static const char* output(void) {
    const char* name = config_get("audio_device");
    return name != NULL && name[0] != 0 ? name : "default";
}

static void change_output(int way) {
    int n = sdl_audio_outputs(), i, now = -1;
    for (i = 0; i < n; i++) {
        if (strcmp(output(), sdl_audio_output(i)) == 0) {
            now = i;
        }
    }
    now = (now + 1 + way + n + 1) % (n + 1) - 1;    /* -1, the default */
    config_set("audio_device", sdl_audio_output(now));
    sdl_audio_use(output());
}

/* the sound's mode (sdl_audio.c), at once, kept in cvs2.cfg as audio_exclusive: exclusive (on) or shared (off,
   the default) */
static void change_mode(void) {
    config_set("audio_exclusive", sdl_audio_mode() == AUDIO_SHARED ? "on" : "off");
    sdl_audio_mode_changed();
}

/* the sound's volume, at once, kept in cvs2.cfg as volume: 0 to 100 in steps of 5 */
static void change_volume(int way) {
    snd_save_volume((snd_volume() + 2) / 5 * 5 + way * 5);
}

#ifdef CVS2_US
/* the arcade disc, cvs2.cfg's version, from the arcade's next start: auto (the one found, GDL-0007A when both are),
   GDL-0007A or the US disc's GDL-0008 */
static const char* const discs[] = { "auto", "0007a", "0008" };

static int disc(void) {
    int v = naomi_version_parse(config_get("version"));
    return v < 0 ? NAOMI_AUTO : v;
}

static void change_disc(int way) {
    config_set("version", discs[(disc() + way + 3) % 3]);
}

/* the arcade playing, and the setting another disc for its next start */
static int disc_waiting(void) {
    return arcade() && naomi_rom_version() != NAOMI_AUTO && disc() != NAOMI_AUTO && disc() != naomi_rom_version();
}
#endif

#ifdef CVS2_ARCADE
/* the arcade board's country, cvs2.cfg's country, from the arcade's next start */
static void change_region(int way) {
    config_set("country", host_country_names[(config_country() + way + HOST_COUNTRIES) % HOST_COUNTRIES]);
}

/* the arcade playing, and the setting another country for its next start */
static int region_waiting(void) {
    return arcade() && config_country() != host_arcade.country;
}
#endif

#ifdef CVS2_DC
/* the Dreamcast's language, cvs2.cfg's language, from its next start: ja, or en with Derek Pascarella's English patch
   (port/dc/dc_eng.c: installed then from a .dcp beside the disc or the program) */
static int english_set(void) {
    const char* l = config_get("language");
    return l == NULL || strcmp(l, "en") == 0;      /* none set: English (start.c) */
}

static void change_language(void) {
    config_set("language", english_set() ? "ja" : "en");
}

/* the Dreamcast playing, and the setting the other language for its next start */
static int language_waiting(void) {
    return host_english_found && !arcade() && english_set() != host_english;
}
#endif

/* a row whose change waits for a restart: its "*", and "(NEW)" while the change waits */
static int row_star(int a) {
    if (a == ROW_GAME) {
        return 1;
    }
#ifdef CVS2_ARCADE
    if (a == ROW_REGION) {
        return 1;
    }
#endif
#ifdef CVS2_DC
    if (a == ROW_LANGUAGE) {
        return 1;
    }
#endif
#ifdef CVS2_US
    if (a == ROW_DISC) {
        return 1;
    }
#endif
    (void)a;
    return 0;
}

static int row_new(int a) {
    if (a == ROW_GAME) {
        return game_next_waits();
    }
#ifdef CVS2_ARCADE
    if (a == ROW_REGION) {
        return region_waiting();
    }
#endif
#ifdef CVS2_DC
    if (a == ROW_LANGUAGE) {
        return language_waiting();
    }
#endif
#ifdef CVS2_US
    if (a == ROW_DISC) {
        return disc_waiting();
    }
#endif
    (void)a;
    return 0;
}

static int changes_waiting(void) {
    int a;
    for (a = ROW_RENDERER; a < ROWS; a++) {
        if (!row_hidden(a) && row_new(a)) {
            return 1;
        }
    }
    return 0;
}

static const char* renderer_note;

/* GPU, GL and SOFT in turn (dir 1 or -1); the GPU falls to OpenGL and OpenGL to SOFT where they can't start */
static void change_renderer(int dir) {
#ifdef CVS2_SDL3
    int want = (renderer_kind() + (dir < 0 ? 1 : 2)) % 3;
    int now = renderer_set(want);
    config_set("renderer", now == RENDERER_SOFT ? "soft" : want == RENDERER_GL ? "gl" : "gpu");
    renderer_note = now == want           ? NULL
                    : now == RENDERER_GL  ? "NO VULKAN OR D3D12"
                    : want == RENDERER_GL ? "NO OPENGL"
                                          : "NO GPU OR OPENGL";
#else
    (void)dir;
    renderer_note = "THE SDL3 BUILD'S";
#endif
}

/* a setting of a few words in cvs2.cfg: the one set, the first (the default) when it's none of them */
static const char* const three[] = { "auto", "on", "off" };
static const char* const rates[] = { "dc", "arcade", "arcade15" };

static const char* word(const char* key, const char* const* words, int n) {
    const char* v = config_get(key);
    int i;
    for (i = 0; i < n; i++) {
        if (v != NULL && strcmp(v, words[i]) == 0) {
            return words[i];
        }
    }
    return words[0];
}

/* the next word (way 1) or the one before, kept in cvs2.cfg; from one not in the list, the first */
static void turn_word(const char* key, const char* const* words, int n, int way) {
    const char* v = config_get(key);
    int i;
    for (i = 0; i < n && (v == NULL || strcmp(v, words[i]) != 0); i++) {
    }
    config_set(key, words[v == NULL ? (n + way) % n : i == n ? 0 : (i + n + way) % n]);
}

/* the rate's name and its frames a second; a number of cvs2.cfg's own as it is */
static const char* rate_name(void) {
    static char text[32];
    const char* v = config_get("rate");
    const char* w = word("rate", rates, 3);
    if (v != NULL && strcmp(v, w) != 0 && config_rate() != 27000000.0 / (858.0 * 525.0)) {
        snprintf(text, sizeof text, "%.2f", config_rate());
    } else {
        snprintf(text, sizeof text, "%s %.2f", w, config_rate());
    }
    return text;
}

static const char* setting(int a, char* buf, size_t size) {
    size_t i;
    if (a == ROW_RENDERER) {
        static const char* const kinds[] = { "SOFT", "GL", "GPU" };
        snprintf(buf, size, "%s%s%s", kinds[renderer_kind()], renderer_note != NULL ? "  " : "",
                 renderer_note != NULL ? renderer_note : "");
    } else if (a == ROW_SPRITES) {
        snprintf(buf, size, "%s%s", sprite_modes[sprites()], renderer_gpu() ? "" : "  (GPU ONLY)");
    } else if (a == ROW_HUD) {
        snprintf(buf, size, "%s%s", hud(), renderer_gpu() ? "" : "  (GPU ONLY)");
    } else if (a == ROW_SCALE) {
        snprintf(buf, size, "%s", scales[scale_now()].name);
    } else if (a == ROW_FULL) {
        static const char* const kinds[] = { "OFF", "DESKTOP", "EXCLUSIVE" };
        snprintf(buf, size, "%s", kinds[fullscreen_kind()]);
    } else if (a == ROW_RATE) {
        snprintf(buf, size, "%s", rate_name());
    } else if (a == ROW_VSYNC) {
        /* auto: as it went */
        snprintf(buf, size, "%s%s", word("vsync", three, 3), word("vsync", three, 3) != three[0] ? ""
                                  : vsync_now() == 1 ? " (ON)" : vsync_now() == 0 ? " (OFF)" : "");
    } else if (a == ROW_VRR) {
        /* auto: as the pacing found it; only exclusive full screen's */
        snprintf(buf, size, "%s%s%s", word("vrr", three, 3), word("vrr", three, 3) != three[0] ? ""
                 : vrr_now() == 1 ? " (ON)" : vrr_now() == 0 ? " (OFF)" : "",
                 fullscreen_kind() == FULL_EXCLUSIVE ? "" : "  (EXCLUSIVE ONLY)");
    } else if (a == ROW_EARLY) {
        snprintf(buf, size, "%s", config_on("early") == 1 ? "ON" : "OFF");
    } else if (a == ROW_FREEPLAY) {
        snprintf(buf, size, "%s", host_freeplay ? "ON" : "OFF");
    } else if (a == ROW_GAME) {
        snprintf(buf, size, "%s", game_next() == 0 ? "ARCADE" : "DREAMCAST");
    } else if (a == ROW_UNLOCK) {
        snprintf(buf, size, "%s", host_unlock ? "ON" : "OFF");
    } else if (a == ROW_SCALER) {
        static const char* const names[PF_SCALERS] = { "OFF", "SHARP BILINEAR", "2XSAI", "XBR" };
        snprintf(buf, size, "%s", names[filter_get()->scaler]);
    } else if (a == ROW_SCANSIZE) {
        snprintf(buf, size, "%dX", filter_get()->size);
    } else if (a == ROW_SCANLINES || a == ROW_MASK || a == ROW_CURVE) {
        int v = a == ROW_SCANLINES ? filter_get()->scanlines : a == ROW_MASK ? filter_get()->mask : filter_get()->curve;
        if (v > 0) {
            snprintf(buf, size, "%d%%", v);
        } else {
            snprintf(buf, size, "OFF");
        }
    } else if (a == ROW_HITBOXES) {
        snprintf(buf, size, "%s", host_hitboxes ? "ON" : "OFF");
    } else if (a == ROW_FRAMEDATA) {
        snprintf(buf, size, "%s", host_framedata ? "ON" : "OFF");
    } else if (a == ROW_INPUTS) {
        snprintf(buf, size, "%s", host_inputs ? "ON" : "OFF");
    } else if (a >= ROW_CHEAT_FIRST && a < ROW_UPDATE) {
        snprintf(buf, size, "%s", host_cheats & cheats[a - ROW_CHEAT_FIRST].bit ? "ON" : "OFF");
    } else if (a == ROW_UPDATE) {
        snprintf(buf, size, "%s", update_remind() ? "ON" : "OFF");
    } else if (a == ROW_SOUND) {
        snprintf(buf, size, "%s", aica_limit() ? "ON" : "OFF");
    } else if (a == ROW_OUTPUT) {
        /* N/A: not there or didn't open, the default playing; cut to the screen's width */
        size_t fit = (size_t)((dst_w - LEFT - LEFT / 2) / CW - 14 - 4);
        snprintf(buf, size, "%s%s", sdl_audio_on_default() ? "N/A: " : "", output());
        if (fit >= 3 && fit < size && strlen(buf) > fit) {
            strcpy(buf + fit - 2, "..");
        }
    } else if (a == ROW_MODE) {
        static const char* const modes[] = { "SHARED", "EXCLUSIVE", "SHARED (exclusive refused)" };
        snprintf(buf, size, "%s", modes[sdl_audio_mode()]);
    } else if (a == ROW_VOLUME) {
        snprintf(buf, size, "%3d", snd_volume());     /* three wide, so the meter after it stays put */
#ifdef CVS2_ARCADE
    } else if (a == ROW_REGION && config_country() == HOST_COUNTRY_AUTO && arcade()) {
        /* auto: the disc's, GDL-0008 the USA's, GDL-0007A Japan's */
        snprintf(buf, size, "auto (%s)", naomi_rom_version() == NAOMI_0008 ? "usa" : "japan");
    } else if (a == ROW_REGION) {
        snprintf(buf, size, "%s", host_country_names[config_country()]);
#endif
#ifdef CVS2_DC
    } else if (a == ROW_LANGUAGE) {
        snprintf(buf, size, "%s", english_set() ? "ENGLISH" : "JAPANESE");
#endif
#ifdef CVS2_US
    } else if (a == ROW_DISC) {
        snprintf(buf, size, "%s", disc() == NAOMI_AUTO ? "AUTO" : naomi_version_name(disc()));
#endif
    } else if (renderer_kind() != RENDERER_SOFT) {
        /* OpenGL: the resolution, not the aa */
        int i = gpu_picture(), w = 0, h = 0;
        int aa_off = renderer_kind() == RENDERER_GL && i >= 0 && strcmp(gpu_pictures[i].aa, "1") != 0;
#ifdef CVS2_SDL3
        view_drawn(&w, &h);
#endif
        /* 1x is 640 by 480; a filter doubles the picture at least, so it isn't a choice then */
        if (i >= 0 && strcmp(gpu_pictures[i].resolution, "1") == 0) {
            w = RD_WIDTH, h = RD_HEIGHT;
        }
        snprintf(buf, size, "%s: %d by %d%s", i >= 0 ? gpu_pictures[i].name : "cvs2.cfg's", w, h,
                 aa_off ? "  (AA GPU ONLY)" : "");
    } else {
        snprintf(buf, size, "%s", picture());
    }
    for (i = 0; buf[i] != 0; i++) {
        buf[i] = buf[i] >= 'a' && buf[i] <= 'z' ? buf[i] - 'a' + 'A' : buf[i];
    }
    return buf;
}

static int open_, page, player, row, waiting;   /* waiting: each control set in turn, from row down */
static int axis_held = -1;  /* a stick or trigger just set: the next waits for it to come back */
/* a pad's button is set as it's let go. Start or Back held a moment turns the row into FINISH or SKIP,
   which happens as it's let go */
enum { HOLD_MS = 500 };
static int held = -1;       /* the button down, not yet set */
static Uint64 held_at;
static int news_on;         /* the newer release at the top chosen, above the tab's rows */
enum { BOX_NONE, BOX_ASK, BOX_GET };
static int box, box_pick, box_f1;   /* the update's box over the menu; its chosen button; opened from F1, back to it */
static int ask;             /* MENU_ASK_*, for main_sdl.c */
static int nav_axis[2];     /* so a push moves once */

int menu_active(void) {
    return open_;
}

#ifdef CVS2_NETPLAY
void menu_open_join(const char* code) {
    open_ = 1, page = PAGE_NETPLAY, player = 0, row = 0, waiting = 0, news_on = 0;
    netmenu_open_code(code);
}
#endif

void menu_open_states(void) {
    open_ = 1, page = PAGE_STATES, player = 0, row = 0, waiting = 0, news_on = 0;
}

/* a controller's buttons by their usual letters */
static const char* shown(const BINDING* b, char* buf, size_t size) {
    static const char* const buttons[SDL_GAMEPAD_BUTTON_COUNT] = {
        "A", "B", "X", "Y", "BACK", "GUIDE", "START", "L STICK", "R STICK", "LB", "RB",
        "D-UP", "D-DOWN", "D-LEFT", "D-RIGHT",
    };
    static const char* const axes[SDL_GAMEPAD_AXIS_COUNT][2] = {
        { "STICK LEFT", "STICK RIGHT" }, { "STICK UP", "STICK DOWN" },
        { "R STICK LEFT", "R STICK RIGHT" }, { "R STICK UP", "R STICK DOWN" }, { "LT", "LT" }, { "RT", "RT" },
    };
    if (b->type == BIND_KEY) {
        snprintf(buf, size, "%s", SDL_GetScancodeName(b->code));
    } else if (b->type == BIND_BUTTON && b->code < SDL_GAMEPAD_BUTTON_COUNT && buttons[b->code] != NULL) {
        snprintf(buf, size, "PAD %s", buttons[b->code]);
    } else if (b->type == BIND_AXIS && b->code < SDL_GAMEPAD_AXIS_COUNT) {
        snprintf(buf, size, "PAD %s", axes[b->code][b->dir > 0]);
    } else {
        binding_name(b, buf, size);
    }
    return buf;
}

static const char* row_name(int a) {
    if (a >= ROW_CHEAT_FIRST && a < ROW_UPDATE) {
        return cheats[a - ROW_CHEAT_FIRST].name;
    }
    switch (a) {
    case ROW_SCALER: return "SCALER";
    case ROW_SCANLINES: return "SCANLINES";
    case ROW_SCANSIZE: return "SCANLINE SIZE";
    case ROW_MASK: return "PHOSPHOR MASK";
    case ROW_CURVE: return "CURVED SCREEN";
    case ROW_HITBOXES: return "SHOW HITBOXES";
    case ROW_FRAMEDATA: return "SHOW FRAME DATA";
    case ROW_INPUTS: return "SHOW INPUTS";
    default: break;
    }
    switch (a) {
    case ROW_RENDERER: return "RENDERER";
    case ROW_PICTURE: return "PICTURE";
    case ROW_SPRITES: return "SPRITES";
    case ROW_HUD: return "HUD";
    case ROW_SCALE: return "SCALE";
    case ROW_FULL: return "FULL SCREEN";
    case ROW_RATE: return "RATE";
    case ROW_VSYNC: return "VSYNC";
    case ROW_VRR: return "VRR";
    case ROW_EARLY: return "EARLY FRAME";
    case ROW_SOUND: return "LIMIT";
    case ROW_OUTPUT: return "OUTPUT";
    case ROW_MODE: return "MODE";
    case ROW_VOLUME: return "VOLUME";
    case ROW_FREEPLAY: return "FREE PLAY";
    case ROW_UNLOCK: return "UNLOCK ALL";
    case ROW_GAME: return "VERSION*";
#ifdef CVS2_ARCADE
    case ROW_REGION: return "REGION*";
#endif
#ifdef CVS2_DC
    case ROW_LANGUAGE: return "DC LANGUAGE*";
#endif
#ifdef CVS2_US
    case ROW_DISC: return "ARCADE DISC*";
#endif
    case ROW_TEST: return "TEST MENU";
    case ROW_RESTART: return changes_waiting() ? "RESTART TO TAKE THE CHANGES" : "RESTART THE GAME";
    case ROW_UPDATE: return "REMIND ME";
    case ROW_DONE: return "DONE";
    default: return "EXIT THE GAME";
    }
}

/* ---- the drawing: each group in a box of its colour, its name in the box's top line; the gap line before a group
   holds the box above's bottom line. The mouse finds the rows by the same lines ---- */

enum { BOX_LEFT = LEFT - 10 };
#define VALUE (page == PAGE_DISPLAY ? 17 : 14)      /* the values' column: DISPLAY's names run longer */

static const char* const page_names[PAGES] = {
    "CONTROLS", "SETTINGS", "DISPLAY",
#ifdef CVS2_NETPLAY
    "NETPLAY",
#endif
    "STATES",
};
static const uint32_t page_accents[PAGES] = {
    LOOK_CONTROLS, LOOK_SOUND, LOOK_SCREEN,
#ifdef CVS2_NETPLAY
    LOOK_NETPLAY,
#endif
    LOOK_STATES,
};
static int tab_left[PAGES], tab_right[PAGES];     /* where each tab was drawn, for the mouse */
static int tab_first;                             /* the leftmost shown, when they don't all fit */
static int tabs_next;                             /* the arrow after them where drawn, else 0 */
static int news_left = -1, news_right;            /* the news of a release, at the right of line 1, when drawn */

static int nudge(int line) {
    return page == PAGE_CONTROLS && line >= 3 && line <= ACTIONS + 11 ? GAP : 0;
}

static int line_y(int line) {
    return TOP + line * line_h + nudge(line);
}

/* a box's top or bottom line, in the middle of line */
static int line_mid(int line) {
    return line_y(line) + line_h / 2 - 4;
}

static int box_right(void) {
    return dst_w - 10;
}

static uint32_t group_accent(int a) {
    return a < ROW_RENDERER      ? LOOK_CONTROLS
           : a < ROW_RATE        ? LOOK_SCREEN
           : a < ROW_SCALER      ? LOOK_TIMING
           : a < ROW_HITBOXES    ? LOOK_SCREEN
           : a < ROW_SOUND       ? LOOK_NETPLAY
           : a < ROW_FREEPLAY    ? LOOK_SOUND
           : a < ROW_CHEAT_FIRST ? LOOK_GAME
           : a < ROW_UPDATE      ? LOOK_STATES
                                 : LOOK_UPDATE;
}

/* the STATES tab: ten slots in two rows of five, each the picture it was saved at (or EMPTY) and when, the chosen one
   edged in yellow */
static void states_draw(int n) {
    int i, c, r, x, y;
    char line[64];
    if (!ss_available()) {
        draw_text(0, 2, "NO SAVE STATES DURING NETPLAY", LOOK_WORD);
    }
    for (i = 0; i < SS_SLOTS; i++) {
        const uint32_t* t = ss_thumb(i);
        int sel = i == ss_current();
        c = i % 5, r = i / 5;
        x = LEFT + c * (SS_THUMB_W + 4);
        y = TOP + 2 * line_h + r * (SS_THUMB_H + line_h + 8);
        for (int yy = -2; yy < SS_THUMB_H + 2; yy++) {
            for (int xx = -2; xx < SS_THUMB_W + 2; xx++) {
                int px = x + xx, py = y + yy;
                int inside = xx >= 0 && xx < SS_THUMB_W && yy >= 0 && yy < SS_THUMB_H;
                if (px < 0 || py < 0 || px >= dst_w || py >= dst_h) {
                    continue;
                }
                if (inside) {
                    dst[py * dst_w + px] = t != NULL ? t[yy * SS_THUMB_W + xx] : 0xFF202428u;
                } else if (sel) {
                    dst[py * dst_w + px] = LOOK_PICK;
                }
            }
        }
        if (t == NULL) {
            menu_text(dst, dst_w, dst_h, x + (SS_THUMB_W - 5 * CW) / 2, y + (SS_THUMB_H - 16) / 2, "EMPTY", LOOK_WORD, SCALE);
        }
        if (t != NULL) {
            unsigned s = ss_frame(i) / 60;
            snprintf(line, sizeof line, "%d %u:%02u", i + 1, s / 60, s % 60);
        } else {
            snprintf(line, sizeof line, "%d", i + 1);
        }
        menu_text(dst, dst_w, dst_h, x, y + SS_THUMB_H + 4, line, sel ? LOOK_PICK : LOOK_VALUE, SCALE);
    }
    if (ss_message()[0] != 0) {
        draw_text(0, n - 2, ss_message(), LOOK_PICK);
    }
    look_hint(dst, dst_w, dst_h, LEFT, line_y(n - 1), "ARROWS CHOOSE   ENTER/A LOAD   S/X SAVE", SCALE);
    look_hint(dst, dst_w, dst_h, LEFT, line_y(n), "DEL/Y CLEAR   TAB/LB/RB PAGE   ESC/B DONE", SCALE);
}


/* the chosen row's bar, across its box */
static void row_bar(int line, uint32_t accent) {
    int top = line_y(line) - (line_h - 14) / 2, bottom = top + line_h - 1;
    look_fill(dst, dst_w, dst_h, BOX_LEFT + 4, top, box_right() - 4, bottom, accent & 0xFFFFFFu, 96);
    look_fill(dst, dst_w, dst_h, BOX_LEFT + 4, top, BOX_LEFT + 6, bottom, accent & 0xFFFFFFu, 255);
}

/* a value between its arrows, the chosen row's in LOOK_PICK; the column past it */
static int draw_value(int line, const char* v, int chosen) {
    int col = VALUE + 3 + (int)strlen(v);
    draw_text(VALUE, line, "<", LOOK_ARROW);
    draw_text(VALUE + 2, line, v, chosen ? LOOK_PICK : LOOK_VALUE);
    draw_text(col, line, ">", LOOK_ARROW);
    return col + 1;
}

/* a newer release, not in netplay */
static int news_shown(void) {
    return update_newer() != NULL && !netting();
}

/* this build's version, small and dim at the top right; a newer release's under it with UPDATE NOW, in a pill that
   up from a tab's top row (or the mouse) chooses, white when chosen */
static void draw_news(void) {
    char text[40];
    const char* mine = update_this();
    int left, top = line_y(1) - 2, bottom = line_y(1) + 15;
    menu_text(dst, dst_w, dst_h, dst_w - 12 - (int)strlen(mine) * 6, TOP + 4, mine, LOOK_ARROW, 1);
    news_left = -1;
    if (!news_shown()) {
        news_on = 0;
        return;
    }
    snprintf(text, sizeof text, "%s: UPDATE NOW", update_newer());
    left = dst_w - 16 - (int)strlen(text) * CW;
    news_left = left - 6, news_right = dst_w - 10;
    look_fill(dst, dst_w, dst_h, news_left, top, news_right, bottom, (news_on ? LOOK_VALUE : LOOK_PICK) & 0xFFFFFFu, 255);
    menu_text(dst, dst_w, dst_h, left, line_y(1), text, LOOK_TINT, SCALE);
}

int menu_news_chosen(void) {
    return news_on;
}

int menu_news_take(void) {
    news_on = news_shown();
    return news_on;
}

/* ---- the update's box: the note at the start (UPDATE NOW, LATER, DON'T REMIND ME), then the download, or why it
   can't be installed here ---- */

enum { BOX_X0 = 60, BOX_Y0 = 156, BOX_Y1 = 328, MOST_BUTTONS = 3 };
static int buttons, button_left[MOST_BUTTONS], button_right[MOST_BUTTONS], button_y;

static void upper(char* s) {
    for (; *s != 0; s++) {
        *s = *s >= 'a' && *s <= 'z' ? *s - 'a' + 'A' : *s;
    }
}

/* text wrapped at spaces to the box's width from line y on; the line after it */
static int box_text(int y, const char* s, uint32_t color) {
    char one[64];
    int most = (dst_w - 2 * BOX_X0 - 40) / CW, n;
    while (*s != 0) {
        n = (int)strlen(s);
        if (n > most) {
            for (n = most; n > 0 && s[n] != ' '; n--) {
            }
            n = n > 0 ? n : most;
        }
        snprintf(one, sizeof one, "%.*s", n, s);
        menu_text(dst, dst_w, dst_h, BOX_X0 + 20, y, one, color, SCALE);
        s += n;
        s += *s == ' ';
        y += 22;
    }
    return y;
}

static void box_buttons(int n, const char* const* names) {
    int i, x, width = 0;
    for (i = 0; i < n; i++) {
        width += (int)strlen(names[i]) * CW + 12 + (i > 0 ? 16 : 0);
    }
    buttons = n;
    button_y = BOX_Y1 - 40;
    box_pick = box_pick < n ? box_pick : 0;
    for (i = 0, x = (dst_w - width) / 2; i < n; i++) {
        int right = x + (int)strlen(names[i]) * CW + 12;
        if (i == box_pick) {
            look_fill(dst, dst_w, dst_h, x, button_y - 4, right, button_y + 17, LOOK_UPDATE & 0xFFFFFFu, 255);
        } else {
            look_fill(dst, dst_w, dst_h, x, button_y - 4, right, button_y + 17, LOOK_UPDATE & 0xFFFFFFu, 48);
        }
        menu_text(dst, dst_w, dst_h, x + 6, button_y, names[i], i == box_pick ? LOOK_TINT : LOOK_LABEL, SCALE);
        button_left[i] = x, button_right[i] = right;
        x = right + 16;
    }
}

static void draw_box(void) {
    static const char* const ask[] = { "UPDATE NOW", "LATER", "DON'T REMIND ME" };
    static const char* const failed[] = { "OPEN THE PAGE", "CLOSE" };
    static const char* const getting[] = { "STOP" };
    char text[200];
    const char* why;
    const char* v = update_newer() != NULL ? update_newer() : "";
    int pct, st = update_status(&pct, &why), y = BOX_Y0 + 26, x1 = dst_w - BOX_X0;
    look_fill(dst, dst_w, dst_h, BOX_X0, BOX_Y0, x1, BOX_Y1, LOOK_TINT & 0xFFFFFFu, 255);
    look_box(dst, dst_w, dst_h, BOX_X0, BOX_Y0, x1, BOX_Y1, LOOK_UPDATE, "UPDATE");
    if (box == BOX_ASK) {
        snprintf(text, sizeof text, "%s IS OUT. YOU HAVE %s.", v, update_this());
        y = box_text(y, text, LOOK_VALUE) + 8;
        box_text(y, update_can_install() ? "UPDATE NOW DOWNLOADS AND INSTALLS IT, THEN RESTARTS THE GAME."
                                         : "UPDATE NOW OPENS THE DOWNLOAD PAGE.", LOOK_WORD);
        box_buttons(3, ask);
    } else if (!update_can_install()) {
        snprintf(text, sizeof text, "THIS COPY CAN'T UPDATE ITSELF: %s.", update_cannot());
        upper(text);
        y = box_text(y, text, LOOK_VALUE) + 8;
        box_text(y, "GET IT FROM THE RELEASES PAGE.", LOOK_WORD);
        box_buttons(2, failed);
    } else if (st == UPDATE_FAILED) {
        snprintf(text, sizeof text, "%s WASN'T INSTALLED: %s.", v, why);
        upper(text);
        y = box_text(y, text, LOOK_WARN) + 8;
        box_text(y, "NOTHING WAS CHANGED.", LOOK_WORD);
        box_buttons(2, failed);
    } else if (st == UPDATE_READY) {
        snprintf(text, sizeof text, "%s IS INSTALLED. RESTARTING...", v);
        box_text(y, text, LOOK_VALUE);
        buttons = 0;
    } else {
        int bar0 = BOX_X0 + 20, bar1 = x1 - 20, by = y + 26;
        snprintf(text, sizeof text, "DOWNLOADING %s", v);
        box_text(y, text, LOOK_VALUE);
        look_fill(dst, dst_w, dst_h, bar0, by, bar1, by + 18, LOOK_UPDATE & 0xFFFFFFu, 48);
        look_fill(dst, dst_w, dst_h, bar0, by, bar0 + (bar1 - bar0) * pct / 100, by + 18, LOOK_UPDATE & 0xFFFFFFu, 255);
        snprintf(text, sizeof text, "%d OF 100", pct);
        menu_text(dst, dst_w, dst_h, (dst_w - (int)strlen(text) * CW) / 2, by + 30, text, LOOK_LABEL, SCALE);
        box_buttons(1, getting);
    }
}

static void close_menu(void);

static void box_close(void) {
    box = BOX_NONE;
    if (!box_f1) {
        close_menu();
    }
}

/* UPDATE NOW: the download, or the box that says why not */
static void update_now(int from_f1) {
    box = BOX_GET, box_pick = 0, box_f1 = from_f1, news_on = 0;
    if (update_can_install()) {
        update_install();
    }
}

static void box_act(int way, int enter, int back) {
    int st = update_status(NULL, NULL);
    if (way != 0 && buttons > 0) {
        box_pick = (box_pick + way + buttons) % buttons;
    } else if (box == BOX_ASK && (enter || back)) {
        int pick = back ? 1 : box_pick;
        if (pick == 0) {
            update_now(0);
        } else {
            if (pick == 2) {
                update_remind_set(0);
            }
            box_close();
        }
    } else if (st == UPDATE_GETTING && (enter || back)) {
        update_stop();
        box_close();
    } else if (st != UPDATE_READY && (enter || back)) {
        if (enter && box_pick == 0) {
            update_open();
        }
        update_stop();
        box_close();
    }
}

void menu_open_update(int now) {
    open_ = 1, page = PAGE_CONTROLS, player = 0, row = 0, waiting = 0, news_on = 0;
    box = BOX_ASK, box_pick = 0, box_f1 = 0;
    if (now) {
        update_now(0);
    }
}

/* the line a row is drawn on: its own, less what a tall tab has scrolled off */
static int screen_line(int a) {
    return page == PAGE_SETTINGS || page == PAGE_DISPLAY ? row_line(a) - scroll : row_line(a);
}

/* the last line a row can be on, of n: the box's bottom and the footnote are under it */
static int last_shown(int n) {
    return n - 4;
}

/* a group's box, from its name's line to the gap after its last row, cut to the lines in view */
static void group_box(int first, int last_line, int n) {
    if (first >= 0 && last_line >= 0 && group(first)[0] != 0) {
        int top = screen_line(first) - 1, bottom = last_line + 1;
        if (bottom < 3 || top >= last_shown(n)) {
            return;
        }
        top = top < 2 ? 2 : top;
        bottom = bottom > n - 3 ? n - 3 : bottom;
        look_box(dst, dst_w, dst_h, BOX_LEFT, line_mid(top), box_right(), line_mid(bottom), group_accent(first),
                 group(first));
    }
}

static void draw_settings(int n) {
    char one[60];
    int a, star = 0, first = -1, last = -1;
    int most = row_line(page_end(page) - 1) - last_shown(n), mid = row_line(row);
    if (scroll_page != page) {
        scroll = 0;
        scroll_page = page;
    }
    if (!news_on) {     /* the chosen row in view */
        scroll = mid < 3 + scroll ? mid - 3 : scroll;
        scroll = mid > last_shown(n) + scroll ? mid - last_shown(n) : scroll;
    }
    scroll = scroll > most ? most : scroll;
    scroll = scroll < 0 ? 0 : scroll;
    for (a = page_first(page); a < page_end(page); a++) {
        if (group(a) != NULL) {
            group_box(first, last, n);
            first = a, last = -1;
        }
        if (row_hidden(a)) {
            continue;
        }
        star |= row_star(a);
        last = screen_line(a);
        if (last < 3 || last > last_shown(n)) {
            continue;
        }
        if (a == row && !news_on) {
            row_bar(last, group(first)[0] != 0 ? group_accent(first) : LOOK_PICK);
        }
        draw_text(1, last, row_name(a), row_off(a) ? LOOK_OFF : a == row && !news_on ? LOOK_VALUE : LOOK_LABEL);
        if (a == ROW_TEST) {
            draw_text(VALUE, last, row_off(a) ? "F2  (ARCADE ONLY)" : "F2", row_off(a) ? LOOK_OFF : LOOK_ARROW);
        } else if (row_off(a)) {     /* free play and the region; the rate in netplay */
            draw_text(VALUE, last, a == ROW_RATE || (a == ROW_EARLY && netting()) ? "NETPLAY'S"
                                   : a == ROW_EARLY ? "OFF WITH VSYNC" : "ARCADE ONLY", LOOK_OFF);
        } else if (has_value(a)) {
            int col = draw_value(last, setting(a, one, sizeof one), a == row && !news_on);
            if (row_new(a)) {
                draw_text(col + 1, last, "(NEW)", LOOK_PICK);
            }
            if (a == ROW_VOLUME) {
                look_meter(dst, dst_w, dst_h, LEFT + (col + 1) * CW, line_y(last) + 1, 20, snd_volume());
                if (snd_volume() == 0) {
                    draw_text(col + 14, last, "OFF", LOOK_WORD);
                }
            }
            if (a == ROW_UPDATE) {
                draw_text(col + 1, last, "WHEN THERE'S A NEW VERSION", LOOK_WORD);
            }
        }
    }
    group_box(first, last, n);
    /* more above or below: an angle at the right edge of the first and the last line */
    if (scroll > 0) {
        draw_text((dst_w - LEFT - LEFT / 2) / CW - 1, 3, "^", LOOK_VALUE);
    }
    if (scroll < most) {
        draw_text((dst_w - LEFT - LEFT / 2) / CW - 1, last_shown(n), "~", LOOK_VALUE);
    }
    if (star) {
        draw_text(0, n - 2, "* NEEDS A RESTART", LOOK_WORD);
    }
    look_hint(dst, dst_w, dst_h, LEFT, line_y(n - 1), "UP/DOWN CHOOSE  LEFT/RIGHT CHANGE  TAB/LB/RB PAGE", SCALE);
    look_hint(dst, dst_w, dst_h, LEFT, line_y(n), "ENTER/A SELECT   ESC/B DONE", SCALE);
}

static void draw_controls(int n) {
    char line[200], one[60];
    SDL_Gamepad* pad = input_pad(player);
    int i, a, k;
    snprintf(line, sizeof line, "PLAYER %d", player + 1);
    if (row == ROW_PLAYER && !news_on) {
        row_bar(2, LOOK_CONTROLS);
    }
    draw_text(0, 2, "<", LOOK_ARROW);
    draw_text(2, 2, line, LOOK_VALUE);
    draw_text(11, 2, ">", LOOK_ARROW);
    look_box(dst, dst_w, dst_h, BOX_LEFT, line_mid(3), box_right(), line_mid(5), LOOK_TIMING, "CONTROLLER");
    if (row == ROW_PAD && !news_on) {
        row_bar(4, LOOK_TIMING);
    }
    draw_text(1, 4, "PAD", row == ROW_PAD && !news_on ? LOOK_VALUE : LOOK_LABEL);
    draw_text(VALUE, 4, "<", LOOK_ARROW);
    snprintf(line, sizeof line, "%.34s", pad != NULL ? SDL_GetGamepadName(pad) : "NO CONTROLLER");
    draw_text(VALUE + 2, 4, line, row == ROW_PAD && !news_on ? LOOK_PICK : LOOK_VALUE);
    draw_text(VALUE + 3 + (int)strlen(line), 4, ">", LOOK_ARROW);
    look_box(dst, dst_w, dst_h, BOX_LEFT, line_mid(row_line(0) - 1), box_right(), line_mid(row_line(ROW_DEFAULTS) + 1),
             LOOK_CONTROLS, "KEYS AND BUTTONS");
    for (a = 0; a <= ROW_DEFAULTS; a++) {
        int l = row_line(a);
        if (a == row && !news_on) {
            row_bar(l, LOOK_CONTROLS);
        }
        if (a == ROW_DEFAULTS) {
            draw_text(1, l, "DEFAULT CONTROLS", a == row && !news_on ? LOOK_PICK : LOOK_LABEL);
            continue;
        }
        if (a == ROW_BUTTONS) {
            draw_text(1, l, "BUTTON TEST", a == row && !news_on ? LOOK_PICK : LOOK_LABEL);
            continue;
        }
        draw_text(1, l, labels[a], a == row && !news_on ? LOOK_VALUE : LOOK_LABEL);
        if (waiting && a == row) {
            int holding = held >= 0 && SDL_GetTicks() - held_at >= HOLD_MS;
            draw_text(VALUE, l, holding && held == SDL_GAMEPAD_BUTTON_START  ? "FINISH"
                                : holding && held == SDL_GAMEPAD_BUTTON_BACK ? "SKIP"
                                                                             : "PRESS A KEY OR BUTTON", LOOK_PICK);
            continue;
        }
        k = 0;
        line[0] = 0;
        for (i = 0; i < MAX_BINDINGS && bindings[player][a][i].type != BIND_NONE; i++) {
            k += snprintf(line + k, sizeof line - k, "%s%s", i > 0 ? ", " : "",
                          shown(&bindings[player][a][i], one, sizeof one));
        }
        draw_text(VALUE, l, k > 0 ? line : "-", a == row && !news_on ? LOOK_PICK : LOOK_VALUE);
    }
    if (waiting) {
        look_hint(dst, dst_w, dst_h, LEFT, line_y(n - 1), "EACH CONTROL IN TURN, DOWN TO COIN", SCALE);
        look_hint(dst, dst_w, dst_h, LEFT, line_y(n), "SKIP F2/HOLD BACK   FINISH ESC/HOLD START", SCALE);
        return;
    }
    look_hint(dst, dst_w, dst_h, LEFT, line_y(n - 1), "UP/DOWN CHOOSE  LEFT/RIGHT PLAYER  TAB/LB/RB PAGE", SCALE);
    look_hint(dst, dst_w, dst_h, LEFT, line_y(n), "ENTER/A SET FROM HERE   DEL/X DEFAULT   ESC/B DONE", SCALE);
}

/* ---- BUTTON TEST: a stick with its eight ways and the buttons, lit by what the player holds; START and COIN (select)
   together close it, and so does Escape ---- */

static int action_held(int a) {
    int i;
    for (i = 0; i < MAX_BINDINGS && bindings[player][a][i].type != BIND_NONE; i++) {
        if (input_held(player, &bindings[player][a][i])) {
            return 1;
        }
    }
    return 0;
}

static void disc_fill(int cx, int cy, int r, uint32_t rgb) {
    int y, x;
    for (y = -r; y <= r; y++) {
        for (x = 0; (x + 1) * (x + 1) + y * y <= r * r; x++) {
        }
        look_fill(dst, dst_w, dst_h, cx - x, cy + y, cx + x, cy + y, rgb, 255);
    }
}

/* an arrow head pointing away from cx, cy, its tip `far` out */
static void arrow_fill(int cx, int cy, float dx, float dy, int far, uint32_t rgb) {
    float tx = cx + dx * far, ty = cy + dy * far;
    int x, y;
    for (y = (int)ty - 30; y <= (int)ty + 30; y++) {
        for (x = (int)tx - 30; x <= (int)tx + 30; x++) {
            float back = (tx - x) * dx + (ty - y) * dy;        /* from the tip towards the middle */
            float side = (x - tx) * -dy + (y - ty) * dx;
            if (back >= 0 && back <= 24 && side <= back * 0.6f && side >= back * -0.6f) {
                look_fill(dst, dst_w, dst_h, x, y, x, y, rgb, 255);
            }
        }
    }
}

static void centred_text(int cx, int y, const char* s, uint32_t color, int scale) {
    menu_text(dst, dst_w, dst_h, cx - (int)strlen(s) * 3 * scale, y, s, color, scale);
}

static void draw_test(void) {
    enum { DARK = 0x303848, LIT = 0xFFD840, BUTTON = 0x505868 };
    static const float way[8][2] = {
        { 0, -1 }, { 0.7071f, -0.7071f }, { 1, 0 }, { 0.7071f, 0.7071f },
        { 0, 1 }, { -0.7071f, 0.7071f }, { -1, 0 }, { -0.7071f, -0.7071f },
    };
    char title[40];
    int dx = action_held(3) - action_held(2), dy = action_held(1) - action_held(0);
    int sx = 160, sy = 236, i;
    snprintf(title, sizeof title, "BUTTON TEST - PLAYER %d", player + 1);
    centred_text(dst_w / 2, 28, title, LOOK_VALUE, SCALE);
    look_box(dst, dst_w, dst_h, 16, 76, 304, 400, LOOK_CONTROLS, "STICK");
    look_box(dst, dst_w, dst_h, 320, 76, dst_w - 16, 400, LOOK_CONTROLS, "BUTTONS");
    for (i = 0; i < 8; i++) {
        int on = (dx || dy) && dx == (way[i][0] > 0.1f) - (way[i][0] < -0.1f) &&
                 dy == (way[i][1] > 0.1f) - (way[i][1] < -0.1f);
        arrow_fill(sx, sy, way[i][0], way[i][1], 112, on ? LIT : DARK);
    }
    disc_fill(sx, sy, 46, DARK);
    for (i = 0; i < 8; i++) {
        int a = 4 + i, on = action_held(a);
        int small = i >= 6;                                     /* START and COIN under the six */
        int cx = small ? 424 + (i - 6) * 112 : 376 + i % 3 * 96;
        int cy = small ? 336 : 148 + i / 3 * 92, r = small ? 20 : 30;
        disc_fill(cx, cy, r + 3, on ? 0xFFFFFF : 0x202830);
        disc_fill(cx, cy, r, on ? LIT : BUTTON);
        centred_text(cx, cy + r + 10, labels[a], on ? LOOK_PICK : LOOK_LABEL, 1);
    }
    centred_text(dst_w / 2, 424, "START + SELECT (COIN) TO CLOSE", LOOK_WORD, SCALE);
}

/* a tab's room: its name, its ground and the gap after it */
static int tab_room(int p) {
    return (int)strlen(page_names[p]) * 12 + 22;
}

/* the tabs, up to the version. When they don't all fit, the row scrolls to keep the page's in view, with an arrow on
   each side that has more */
static void draw_tabs(uint32_t* frame, int w, int h) {
    int p, x = LEFT, limit = w - 12 - (int)strlen(update_this()) * 6 - 6, total = -18, scroll;
    for (p = 0; p < PAGES; p++) {
        total += tab_room(p);
        tab_left[p] = 0, tab_right[p] = -1;     /* off screen: no click */
    }
    scroll = LEFT + total > limit;
    if (scroll) {
        int used;
        x = LEFT + 8;
        limit -= CW + 8;        /* the arrow after */
        if (page < tab_first) {
            tab_first = page;
        }
        for (;;) {
            for (p = tab_first, used = -18; p <= page; p++) {
                used += tab_room(p);
            }
            if (x + used <= limit || tab_first >= page) {
                break;
            }
            tab_first++;
        }
    } else {
        tab_first = 0;
    }
    for (p = tab_first; p < PAGES && (!scroll || p == tab_first || x + tab_room(p) - 18 <= limit); p++) {
        tab_left[p] = x - 6;
        tab_right[p] = look_tab(frame, w, h, x, TOP, page_names[p], page_accents[p], p == page);
        x = tab_right[p] + 18;
    }
    if (tab_first > 0) {
        menu_text(frame, w, h, LEFT - CW - 10, TOP, "<", LOOK_PICK, SCALE);
    }
    tabs_next = p < PAGES ? x - 8 : 0;
    if (tabs_next != 0) {
        menu_text(frame, w, h, tabs_next, TOP, ">", LOOK_PICK, SCALE);
    }
}

void menu_draw(uint32_t* frame, int w, int h) {
    int n, fit;
    dst = frame, dst_w = w, dst_h = h;
    /* the last line, the help's second: the same on every tab. A tab with more rows than fit scrolls */
    n = row_line(ROWS) > row_line(ROW_SOUND - 1) ? row_line(ROWS) + 3 : row_line(ROW_SOUND - 1) + 3;
    fit = (h - TOP - 7 * SCALE) / CH;
    fit = fit > ACTIONS + 12 ? fit : ACTIONS + 12;      /* CONTROLS doesn't scroll: the lines close up instead */
    n = n < fit ? n : fit;
    line_h = (h - TOP - 7 * SCALE) / n < CH ? (h - TOP - 7 * SCALE) / n : CH;
    look_back(frame, w, h);     /* so the menu reads over anything */
    if (testing) {
        draw_test();
        return;
    }
    if (box != BOX_NONE) {
        draw_box();
        return;
    }
    draw_tabs(frame, w, h);
    draw_news();
#ifdef CVS2_NETPLAY
    if (page == PAGE_NETPLAY) {
        netmenu_draw(frame, w, h, line_h, n);
        return;
    }
#endif
    if (page == PAGE_STATES) {
        states_draw(n);
        return;
    }
    if (page == PAGE_SETTINGS || page == PAGE_DISPLAY) {
        draw_settings(n);
    } else {
        draw_controls(n);
    }
}

static void close_menu(void) {
    open_ = 0;
    input_save(0);
    input_save(1);
}

/* a control set, or skipped: on to the next one down, till the last */
static void wait_next(void) {
    if (row + 1 < ACTIONS) {
        row++;
    } else {
        waiting = 0;
    }
}

static void take(const BINDING* b) {
    input_set(player, row, b);
    wait_next();
}

/* Start or Back held long enough: finished, or this one skipped */
/* a button let go: set, or (Start or Back held a moment) finished or skipped */
static void button_up(int button) {
    BINDING b = { BIND_BUTTON, 0, 0 };
    int long_ = SDL_GetTicks() - held_at >= HOLD_MS;
    if (button != held) {
        return;
    }
    held = -1;
    if (long_ && button == SDL_GAMEPAD_BUTTON_START) {
        waiting = 0;
    } else if (long_ && button == SDL_GAMEPAD_BUTTON_BACK) {
        wait_next();
    } else {
        b.code = button;
        take(&b);
    }
}

/* the next tab (way 1) or the one before (-1), at its first row */
static void turn_page(int way) {
    page = (page + way + PAGES) % PAGES;
    news_on = 0;
    row = page == PAGE_SETTINGS || page == PAGE_DISPLAY ? page_first(page) : 0;
#ifdef CVS2_NETPLAY
    if (page == PAGE_NETPLAY) {
        netmenu_open();
    }
#endif
}

/* Tab or the right shoulder button, or Shift+Tab or the left one back */
static int page_way(const SDL_Event* e) {
    if (e->type == SDL_EVENT_KEY_DOWN && key_scancode(e) == SDL_SCANCODE_TAB && !e->key.repeat) {
        return key_shift(e) ? -1 : 1;
    }
    if (e->type == SDL_EVENT_GAMEPAD_BUTTON_DOWN) {
        return e->gbutton.button == SDL_GAMEPAD_BUTTON_LEFT_SHOULDER    ? -1
               : e->gbutton.button == SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER ? 1
                                                                        : 0;
    }
    return 0;
}

#ifdef CVS2_NETPLAY
/* Escape, F1 or B: the menu closes */
static int closing(const SDL_Event* e) {
    if (e->type == SDL_EVENT_KEY_DOWN) {
        return (key_scancode(e) == SDL_SCANCODE_ESCAPE || key_scancode(e) == SDL_SCANCODE_F1) && !e->key.repeat;
    }
    return e->type == SDL_EVENT_GAMEPAD_BUTTON_DOWN && e->gbutton.button == SDL_GAMEPAD_BUTTON_EAST;
}
#endif

/* the STATES tab's keys: 1 when it took the event (the page keys it leaves alone) */
static void states_act(int up, int down, int left, int right, int load, int save, int clear, int back) {
    if (back) {
        close_menu();
    } else if (up || down) {
        ss_select(ss_current() + 5);
    } else if (left) {
        ss_select(ss_current() - 1);
    } else if (right) {
        ss_select(ss_current() + 1);
    } else if (load) {
        ss_request_load(ss_current());
        if (ss_used(ss_current())) {
            close_menu();       /* back to the game, as it was */
        }
    } else if (save) {
        ss_request_save(ss_current());
    } else if (clear) {
        ss_request_clear(ss_current());
    }
}

/* up or down a row on this page, round, past the rows that are hidden or off */
static void move(int way) {
    int first = page_first(page), count = page_end(page) - first, was = row;
    do {
        row = first + (row - first + way + count) % count;
    } while (row_hidden(row) || row_off(row));
    if (way < 0 && row > was && menu_news_take()) {
        row = was;      /* up from the top row: the news */
    }
}

/* from the news down: the tab's top row */
static void news_down(void) {
    news_on = 0;
#ifdef CVS2_NETPLAY
    if (page == PAGE_NETPLAY) {
        netmenu_top();
        return;
    }
#endif
    for (row = page_first(page); row_hidden(row) || row_off(row); row++) {
    }
}

int menu_take_ask(void) {
    int a = ask;
    ask = MENU_ASK_NONE;
    return a;
}

static void act(int up, int down, int left, int right, int enter, int reset, int back) {
    int a;
    if (box != BOX_NONE) {
        box_act(left || up ? -1 : right || down ? 1 : 0, enter, back);
        return;
    }
    if (news_on) {
        if (down) {
            news_down();
        } else if (enter) {
            update_now(1);
        } else if (back) {
            close_menu();
        }
        return;
    }
    if (up || down) {
        move(up ? -1 : 1);
    } else if (back) {
        close_menu();
    } else if (page == PAGE_CONTROLS) {
        if ((left || right) && row == ROW_PAD) {
            input_pad_cycle(player, left ? -1 : 1);
        } else if (left || right) {
            player ^= 1;
        } else if (enter && row == ROW_DEFAULTS) {
            for (a = 0; a < ACTIONS; a++) {
                input_defaults(player, a);
            }
        } else if (enter && row == ROW_BUTTONS) {
            testing = 1;
        } else if (enter && row == ROW_PLAYER) {
            player ^= 1;
        } else if (enter && row == ROW_PAD) {
            input_pad_cycle(player, 1);
        } else if (enter) {
            waiting = 1, held = -1, axis_held = -1;
        } else if (reset && row >= 0 && row < ACTIONS) {
            input_defaults(player, row);
        }
    } else if ((left || right || enter) && row == ROW_GAME && !row_off(row)) {
        change_game();
    } else if ((left || right || enter) && row == ROW_UNLOCK) {
        change_unlock();
    } else if ((left || right || enter) && row >= ROW_SCALER && row <= ROW_INPUTS) {
        change_video(row, left ? -1 : 1);
    } else if ((left || right || enter) && row >= ROW_CHEAT_FIRST && row < ROW_UPDATE) {
        change_cheat(cheats[row - ROW_CHEAT_FIRST].bit, cheats[row - ROW_CHEAT_FIRST].key);
    } else if (enter && row == ROW_TEST) {
        close_menu();
        ask = MENU_ASK_TEST;
    } else if (enter && row == ROW_RESTART) {
        close_menu();
        ask = MENU_ASK_RESTART;
    } else if ((left || right) && row == ROW_PICTURE) {
        change_picture(right ? 1 : -1);
    } else if ((left || right || enter) && row == ROW_SPRITES) {
        change_sprites(left ? -1 : 1);
    } else if ((left || right || enter) && row == ROW_HUD) {
        change_hud(left ? -1 : 1);
    } else if ((left || right || enter) && row == ROW_SCALE) {
        change_scale(left ? -1 : 1);
    } else if ((left || right || enter) && row == ROW_FULL) {
        fullscreen_set((fullscreen_kind() + (left ? 2 : 1)) % 3);     /* off, desktop, exclusive */
    } else if ((left || right || enter) && row == ROW_RATE && !row_off(row)) {
        turn_word("rate", rates, 3, left ? -1 : 1);
        pacing_changed();
    } else if ((left || right || enter) && (row == ROW_VSYNC || row == ROW_VRR)) {
        turn_word(row == ROW_VSYNC ? "vsync" : "vrr", three, 3, left ? -1 : 1);
        pacing_changed();
    } else if ((left || right || enter) && row == ROW_EARLY && !row_off(row)) {
        config_set("early", config_on("early") == 1 ? "off" : "on");
    } else if ((left || right || enter) && row == ROW_FREEPLAY) {
        change_freeplay();
    } else if ((left || right || enter) && row == ROW_SOUND) {
        change_sound();
    } else if ((left || right || enter) && row == ROW_OUTPUT) {
        change_output(left ? -1 : 1);
    } else if ((left || right || enter) && row == ROW_MODE) {
        change_mode();
    } else if ((left || right || reset) && row == ROW_VOLUME) {
        if (reset) {
            snd_save_volume(100);
        } else {
            change_volume(left ? -1 : 1);
        }
#ifdef CVS2_ARCADE
    } else if ((left || right || enter) && row == ROW_REGION && !row_off(row)) {
        change_region(left ? -1 : 1);
#endif
#ifdef CVS2_DC
    } else if ((left || right || enter) && row == ROW_LANGUAGE) {
        change_language();
#endif
#ifdef CVS2_US
    } else if ((left || right || enter) && row == ROW_DISC) {
        change_disc(left ? -1 : 1);
#endif
    } else if ((left || right || enter) && row == ROW_RENDERER) {
        change_renderer(left ? -1 : 1);
    } else if (enter && row == ROW_PICTURE) {
        change_picture(1);
    } else if ((left || right || enter) && row == ROW_UPDATE) {
        update_remind_set(!update_remind());
    } else if (enter && row == ROW_DONE) {
        close_menu();
    } else if (enter && row == ROW_EXIT) {
        SDL_Event quit = { SDL_EVENT_QUIT };
        close_menu();
        SDL_PushEvent(&quit);
    }
}

/* ---- the mouse: the row under it chosen; a click on a tab opens it, on a row's "<" turns it back, elsewhere on the
   row turns it on or does it; the right button turns it back (on CONTROLS, puts the default back); the wheel turns
   the chosen row. A click while a key is awaited stops the wait ---- */

/* the row on line, on this page, that can be chosen: -1 none */
static int row_at(int line) {
    int a;
    if (page == PAGE_CONTROLS) {
        for (a = ROW_PLAYER; a <= ROW_DEFAULTS; a++) {
            if (row_line(a) == line) {
                return a;
            }
        }
        return -1;
    }
    for (a = page_first(page); a < page_end(page); a++) {
        if (!row_hidden(a) && line >= 3 && screen_line(a) == line) {
            return row_off(a) ? -1 : a;
        }
    }
    return -1;
}

/* a row with a value between arrows; the column past its ">" */
static int value_end(int a) {
    char one[60];
    if (page == PAGE_CONTROLS || !has_value(a)) {
        return -1;
    }
    return VALUE + 3 + (int)strlen(setting(a, one, sizeof one)) + 1;
}

static void mouse(SDL_Event* e) {
    static int moved_x = -1, moved_y = -1;  /* where the pointer last moved to */
    int x, y, line, a, p, col, end, click;
    menu_mouse_event(e);
    if (e->type == SDL_EVENT_MOUSE_WHEEL) {
        if ((page == PAGE_SETTINGS || page == PAGE_DISPLAY) && e->wheel.y != 0 && row_at(screen_line(row)) == row &&
            box == BOX_NONE && !news_on) {
            act(0, 0, e->wheel.y < 0, e->wheel.y > 0, 0, 0, 0);
        }
        return;
    }
    click = e->type == SDL_EVENT_MOUSE_BUTTON_DOWN ? e->button.button : 0;
    x = click ? (int)e->button.x : (int)e->motion.x;
    y = click ? (int)e->button.y : (int)e->motion.y;
    if (!click) {
        if (x == moved_x && y == moved_y) {
            return;     /* SDL sends motion where the pointer stays: it mustn't take back a key's choice */
        }
        moved_x = x, moved_y = y;
    }
    line = y >= TOP - 2 ? (y - TOP + 2) / line_h : -1;
    if (nudge(3) != 0 && line >= 3) {
        line = (y - TOP + 2 - GAP) / line_h;
    }
    if (waiting) {
        waiting = click ? 0 : waiting;
        return;
    }
    if (box != BOX_NONE) {      /* its buttons: the one under the mouse chosen, a click presses it */
        for (p = 0; p < buttons; p++) {
            if (x >= button_left[p] && x <= button_right[p] && y >= button_y - 6 && y <= button_y + 19) {
                box_pick = p;
                if (click == SDL_BUTTON_LEFT) {
                    box_act(0, 1, 0);
                }
            }
        }
        return;
    }
    if (news_left >= 0 && x >= news_left && x <= news_right && line == 1) {
        news_on = 1;
        if (click == SDL_BUTTON_LEFT) {
            update_now(1);
        }
        return;
    }
    if (click == SDL_BUTTON_LEFT && line == 0 &&
        ((tab_first > 0 && x < LEFT - 4) || (tabs_next != 0 && x >= tabs_next - 6 && x < tabs_next + CW + 4))) {
        turn_page(x < LEFT - 4 ? -1 : 1);
        return;
    }
    for (p = 0; p < PAGES; p++) {
        if (click == SDL_BUTTON_LEFT && line == 0 && x >= tab_left[p] && x <= tab_right[p]) {
            turn_page(p - page);
            return;
        }
    }
#ifdef CVS2_NETPLAY
    if (page == PAGE_NETPLAY) {
        if (line > 1) {
            news_on = 0;
        }
        netmenu_mouse(click, line, x < LEFT ? -1 : (x - LEFT) / CW);
        return;
    }
#endif
    if (page == PAGE_STATES) {      /* a slot: under the mouse chosen, a click loads it */
        for (p = 0; p < SS_SLOTS; p++) {
            int sx = LEFT + p % 5 * (SS_THUMB_W + 4), sy = TOP + 2 * line_h + p / 5 * (SS_THUMB_H + line_h + 8);
            if (x >= sx && x < sx + SS_THUMB_W && y >= sy && y < sy + SS_THUMB_H) {
                news_on = 0;
                ss_select(p);
                if (click == SDL_BUTTON_LEFT) {
                    states_act(0, 0, 0, 0, 1, 0, 0, 0);
                }
            }
        }
        return;
    }
    if (page == PAGE_CONTROLS && line == 2) {
        if (click != 0) {
            row = ROW_PLAYER;
            act(0, 0, 0, 1, 0, 0, 0);     /* the other player */
        }
        return;
    }
    if ((a = row_at(line)) < 0 || x < BOX_LEFT || x > box_right()) {
        return;
    }
    row = a, news_on = 0;
    col = x < LEFT ? -1 : (x - LEFT) / CW;
    end = value_end(a);
    if (click == SDL_BUTTON_RIGHT) {
        act(0, 0, page != PAGE_CONTROLS, 0, 0, page == PAGE_CONTROLS && a < ACTIONS, 0);
    } else if (click == SDL_BUTTON_LEFT) {
        if (end > 0 && col >= VALUE && col <= VALUE + 1) {
            act(0, 0, 1, 0, 0, 0, 0);
        } else if (end > 0) {
            act(0, 0, 0, 1, 0, 0, 0);
        } else {
            act(0, 0, 0, 0, 1, 0, 0);
        }
    }
}

static int mouse_event(const SDL_Event* e) {
    return e->type == SDL_EVENT_MOUSE_MOTION || e->type == SDL_EVENT_MOUSE_BUTTON_DOWN || e->type == SDL_EVENT_MOUSE_WHEEL;
}

/* 1 when it took the event */
int menu_event(const SDL_Event* e) {
    if (!open_) {
        int pl;
        if (e->type == SDL_EVENT_KEY_DOWN && key_scancode(e) == SDL_SCANCODE_F1 && !e->key.repeat) {
            open_ = 1, page = PAGE_CONTROLS, player = 0, row = 0, waiting = 0, news_on = 0;
            return 1;
        }
        if (e->type == SDL_EVENT_GAMEPAD_BUTTON_DOWN && (pl = input_pad_player(e->gbutton.which)) >= 0 &&
            input_menu_combo(pl)) {
            open_ = 1, page = PAGE_CONTROLS, player = pl, row = 0, waiting = 0, news_on = 0;
            return 1;
        }
        return 0;
    }
    if (testing) {
        if ((action_held(10) && action_held(11)) ||
            (e->type == SDL_EVENT_KEY_DOWN && key_scancode(e) == SDL_SCANCODE_ESCAPE)) {
            testing = 0;
        }
        return 1;
    }
    if (mouse_event(e)) {
        SDL_Event m = *e;
        mouse(&m);
        return 1;
    }
#ifdef CVS2_NETPLAY
    /* the tab takes all but the page keys and the close, and those too while a code is put together on a pad */
    if (page == PAGE_NETPLAY && box == BOX_NONE && !news_on &&
        (netmenu_editing() || (page_way(e) == 0 && !closing(e)))) {
        return netmenu_event(e);
    }
#endif
    if (waiting) {
        BINDING b = { BIND_NONE, 0, 0 };
        if (e->type == SDL_EVENT_KEY_DOWN && !e->key.repeat) {
            SDL_Scancode k = key_scancode(e);
            if (k == SDL_SCANCODE_ESCAPE || k == SDL_SCANCODE_F1) {
                waiting = 0;    /* finished: what's set stays */
                return 1;
            }
            if (k == SDL_SCANCODE_F2) {
                wait_next();    /* skipped: this one as it was */
                return 1;
            }
            b.type = BIND_KEY, b.code = k;
        } else if (e->type == SDL_EVENT_GAMEPAD_BUTTON_DOWN) {
            if (held >= 0) {
                button_up(held);    /* two at once: the first as if let go */
            }
            if (waiting) {
                held = e->gbutton.button, held_at = SDL_GetTicks();
            }
            return 1;
        } else if (e->type == SDL_EVENT_GAMEPAD_BUTTON_UP) {
            button_up(e->gbutton.button);
            return 1;
        } else if (e->type == SDL_EVENT_GAMEPAD_AXIS_MOTION && e->gaxis.axis == axis_held) {
            if (e->gaxis.value < 8000 && e->gaxis.value > -8000) {
                axis_held = -1;
            }
        } else if (e->type == SDL_EVENT_GAMEPAD_AXIS_MOTION && (e->gaxis.value > 24000 || e->gaxis.value < -24000)) {
            b.type = BIND_AXIS, b.code = e->gaxis.axis, b.dir = e->gaxis.value < 0 ? -1 : 1;
            axis_held = e->gaxis.axis;
        }
        if (b.type != BIND_NONE) {
            take(&b);
        }
        return e->type != SDL_EVENT_QUIT;
    }
    if (page_way(e) != 0 && box == BOX_NONE) {
        turn_page(page_way(e));
    } else if (page == PAGE_STATES && box == BOX_NONE && !news_on) {
        if (e->type == SDL_EVENT_KEY_DOWN) {
            SDL_Scancode k = key_scancode(e);
            states_act(k == SDL_SCANCODE_UP, k == SDL_SCANCODE_DOWN, k == SDL_SCANCODE_LEFT, k == SDL_SCANCODE_RIGHT,
                       (k == SDL_SCANCODE_RETURN || k == SDL_SCANCODE_KP_ENTER) && !e->key.repeat,
                       k == SDL_SCANCODE_S && !e->key.repeat,
                       (k == SDL_SCANCODE_DELETE || k == SDL_SCANCODE_BACKSPACE) && !e->key.repeat,
                       (k == SDL_SCANCODE_ESCAPE || k == SDL_SCANCODE_F1) && !e->key.repeat);
        } else if (e->type == SDL_EVENT_GAMEPAD_BUTTON_DOWN) {
            int b = e->gbutton.button;
            states_act(b == SDL_GAMEPAD_BUTTON_DPAD_UP, b == SDL_GAMEPAD_BUTTON_DPAD_DOWN,
                       b == SDL_GAMEPAD_BUTTON_DPAD_LEFT, b == SDL_GAMEPAD_BUTTON_DPAD_RIGHT,
                       b == SDL_GAMEPAD_BUTTON_SOUTH, b == SDL_GAMEPAD_BUTTON_WEST, b == SDL_GAMEPAD_BUTTON_NORTH,
                       b == SDL_GAMEPAD_BUTTON_EAST);
        } else if (e->type == SDL_EVENT_GAMEPAD_AXIS_MOTION &&
                   (e->gaxis.axis == SDL_GAMEPAD_AXIS_LEFTX || e->gaxis.axis == SDL_GAMEPAD_AXIS_LEFTY)) {
            int way = e->gaxis.value > 24000 ? 1 : e->gaxis.value < -24000 ? -1 : 0;
            int* last = &nav_axis[e->gaxis.axis == SDL_GAMEPAD_AXIS_LEFTY];
            if (way != *last && way != 0) {
                int y = e->gaxis.axis == SDL_GAMEPAD_AXIS_LEFTY;
                states_act(y && way < 0, y && way > 0, !y && way < 0, !y && way > 0, 0, 0, 0, 0);
            }
            *last = way;
        }
    } else if (e->type == SDL_EVENT_KEY_DOWN) {
        SDL_Scancode k = key_scancode(e);
        act(k == SDL_SCANCODE_UP, k == SDL_SCANCODE_DOWN, k == SDL_SCANCODE_LEFT, k == SDL_SCANCODE_RIGHT,
            (k == SDL_SCANCODE_RETURN || k == SDL_SCANCODE_KP_ENTER) && !e->key.repeat,
            k == SDL_SCANCODE_DELETE || k == SDL_SCANCODE_BACKSPACE,
            (k == SDL_SCANCODE_ESCAPE || k == SDL_SCANCODE_F1) && !e->key.repeat);
    } else if (e->type == SDL_EVENT_GAMEPAD_BUTTON_DOWN) {
        int b = e->gbutton.button;
        act(b == SDL_GAMEPAD_BUTTON_DPAD_UP, b == SDL_GAMEPAD_BUTTON_DPAD_DOWN,
            b == SDL_GAMEPAD_BUTTON_DPAD_LEFT, b == SDL_GAMEPAD_BUTTON_DPAD_RIGHT, b == SDL_GAMEPAD_BUTTON_SOUTH,
            b == SDL_GAMEPAD_BUTTON_WEST, b == SDL_GAMEPAD_BUTTON_EAST);
    } else if (e->type == SDL_EVENT_GAMEPAD_AXIS_MOTION &&
               (e->gaxis.axis == SDL_GAMEPAD_AXIS_LEFTX || e->gaxis.axis == SDL_GAMEPAD_AXIS_LEFTY)) {
        int way = e->gaxis.value > 24000 ? 1 : e->gaxis.value < -24000 ? -1 : 0;
        int* last = &nav_axis[e->gaxis.axis == SDL_GAMEPAD_AXIS_LEFTY];
        if (way != *last && way != 0) {
            int y = e->gaxis.axis == SDL_GAMEPAD_AXIS_LEFTY;
            act(y && way < 0, y && way > 0, !y && way < 0, !y && way > 0, 0, 0, 0);
        }
        *last = way;
    }
    return e->type != SDL_EVENT_QUIT;
}
