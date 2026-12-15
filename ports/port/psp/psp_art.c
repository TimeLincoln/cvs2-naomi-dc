/*
 * psp_art.c  The PSP's own pictures in CvS2's look (port/sdl/front_art.c): the pillars beside the game's 4:3 picture
 * (the ground's yellow diamonds, port/sdl/front_ground.c, with player 1's red diamond at the left and player 2's blue
 * at the right), and the options' panel in the game's font, read from the disc.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>

#include <pspkernel.h>
#include <pspdisplay.h>

#include "naomi_host.h"
#include "front_art.h"
#include "psp_front.h"

long dc_gd_read_file(const char* name, void* buf, long max);

int psp_art_wanted(void) {
    const char* v = config_get("pillars");
    return v == NULL || strcmp(v, "off") != 0;
}

/* the pillars' texture: 128 by 512, ABGR; the left bar in columns 0 to 58, the right in 64 to 122 */
enum { TEX_W = 128, TEX_H = 512, BAR = 59, SCR_W = 480, SCR_H = 272 };

typedef struct {
    uint32_t* tex;
    int x0, to;         /* the bar's first column on the screen, and in the texture */
} PILLAR;

static void pillar_plot(void* to, int x, int y, uint32_t rgb, int alpha) {
    PILLAR* p = to;
    uint32_t* t;
    if (x < p->x0 || x >= p->x0 + BAR || y < 0 || y >= SCR_H) {
        return;
    }
    t = &p->tex[y * TEX_W + p->to + x - p->x0];
    if (alpha < 255) {
        uint32_t was = *t, out = 0;
        int k;
        for (k = 0; k < 24; k += 8) {
            int a = (int)(was >> (16 - k) & 255), b = (int)(rgb >> k & 255);
            out |= (uint32_t)(a + (b - a) * alpha / 255) << (16 - k);
        }
        *t = 0xFF000000u | out;
        return;
    }
    *t = 0xFF000000u | (rgb & 255) << 16 | (rgb & 0xFF00) | rgb >> 16;
}

const uint32_t* psp_art_pillars(void) {
    static uint32_t* tex;
    PILLAR left = { NULL, 0, 0 }, right = { NULL, SCR_W - BAR, 64 };
    if (tex != NULL || (tex = memalign(16, TEX_W * TEX_H * 4)) == NULL) {
        return tex;
    }
    memset(tex, 0, TEX_W * TEX_H * 4);
    left.tex = right.tex = tex;
    front_background(pillar_plot, &left, 0, 0, BAR, SCR_H, 0, 0);
    front_diamond(pillar_plot, &left, 30, 186, 26, FRONT_RED);
    front_background(pillar_plot, &right, SCR_W - BAR, 0, BAR, SCR_H, SCR_W - BAR, 0);
    front_diamond(pillar_plot, &right, SCR_W - 30, 86, 26, FRONT_BLUE);
    sceKernelDcacheWritebackRange(tex, TEX_W * TEX_H * 4);
    return tex;
}

/* the font: from the disc's files, or through the disc's image when it is read in place */
int psp_art_font(void) {
    static int tried;
    uint8_t* buf;
    if (front_font_ready() || tried) {
        return front_font_ready();
    }
    tried = 1;
    if (front_font_load()) {
        return 1;
    }
    if ((buf = malloc(FRONT_FONT_BYTES)) != NULL) {
        if (dc_gd_read_file("FONT.BIN", buf, FRONT_FONT_BYTES) == FRONT_FONT_BYTES) {
            front_font_from(buf, "the disc's FONT.BIN");
        }
        free(buf);
    }
    return front_font_ready();
}

/* the options' panel in both colour buffers: the ground in an orange frame, its text on a dark panel over it, the
   first line its title, the chosen one's '>' a red diamond. Made in memory and copied to the screen whole: made in
   place, each redraw's frame, ground and shade were seen one after the other, a flicker */
typedef struct {
    uint8_t* buf;
    int bits16, stride;
    int x0, y0, w, h;   /* the screen's part buf holds */
} SCREEN;

static void screen_plot(void* to, int x, int y, uint32_t rgb, int alpha) {
    SCREEN* s = to;
    if (x < s->x0 || x >= s->x0 + s->w || y < s->y0 || y >= s->y0 + s->h) {
        return;
    }
    x -= s->x0;
    y -= s->y0;
    {
        uint32_t c = rgb;
        if (s->bits16) {
            volatile uint16_t* p = (volatile uint16_t*)s->buf + y * s->stride + x;
            if (alpha < 255) {
                uint32_t was = *p, r = (was & 31) * 255 / 31, g = (was >> 5 & 63) * 255 / 63, bl = (was >> 11) * 255 / 31;
                r += ((int)(rgb >> 16 & 255) - (int)r) * alpha / 255;
                g += ((int)(rgb >> 8 & 255) - (int)g) * alpha / 255;
                bl += ((int)(rgb & 255) - (int)bl) * alpha / 255;
                c = r << 16 | g << 8 | bl;
            }
            *p = (uint16_t)((c >> 19 & 31) | (c >> 10 & 63) << 5 | (c >> 3 & 31) << 11);
        } else {
            volatile uint32_t* p = (volatile uint32_t*)s->buf + y * s->stride + x;
            if (alpha < 255) {
                uint32_t was = *p, out = 0;
                int k;
                for (k = 0; k < 24; k += 8) {
                    int a = (int)(was >> (16 - k) & 255), n = (int)(rgb >> k & 255);
                    out |= (uint32_t)(a + (n - a) * alpha / 255) << k;
                }
                c = out;
            }
            *p = 0xFF000000u | (c & 255) << 16 | (c & 0xFF00) | c >> 16;
        }
    }
}

static void panel_draw(SCREEN* s, int x, int y, int w, int h, const char* const* lines, int n, int chosen);

void psp_art_panel(uint8_t* buf0, uint8_t* buf1, int bits16, int stride, int x, int y, int w, int h,
                   const char* const* lines, int n, int chosen) {
    int px = bits16 ? 2 : 4, j;
    uint8_t* mem = x >= 0 && y >= 0 && x + w <= SCR_W && y + h <= SCR_H ? malloc((size_t)(w * h * px)) : NULL;
    if (mem == NULL) {
        /* no room: made in place after all, a buffer at a time */
        SCREEN s0 = { buf0, bits16, stride, 0, 0, SCR_W, SCR_H }, s1 = { buf1, bits16, stride, 0, 0, SCR_W, SCR_H };
        panel_draw(&s0, x, y, w, h, lines, n, chosen);
        panel_draw(&s1, x, y, w, h, lines, n, chosen);
        return;
    }
    {
        SCREEN s = { mem, bits16, w, x, y, w, h };
        panel_draw(&s, x, y, w, h, lines, n, chosen);
    }
    sceDisplayWaitVblankStart();    /* copied ahead of the screen's scan, so never part drawn */
    for (j = 0; j < h; j++) {
        memcpy(buf0 + ((y + j) * stride + x) * px, mem + j * w * px, (size_t)(w * px));
        memcpy(buf1 + ((y + j) * stride + x) * px, mem + j * w * px, (size_t)(w * px));
    }
    free(mem);
}

static void panel_draw(SCREEN* sp, int x, int y, int w, int h, const char* const* lines, int n, int chosen) {
    SCREEN s = *sp;
    int i;
    front_box(screen_plot, &s, x, y, w, h, FRONT_ORANGE, FRONT_ORANGE, 2);
    front_background(screen_plot, &s, x + 2, y + 2, w - 4, h - 4, x + 2, y + 2);
    front_shade(screen_plot, &s, x + 6, y + 4, w - 12, h - 8);
    for (i = 0; i < n; i++) {
        const char* t = lines[i];
        int ty = y + 6 + 12 * i;
        if (i == 0) {
            front_text(screen_plot, &s, x + 10, ty, t, FRONT_YELLOW, 12, 1);
            continue;
        }
        if (t[0] == '>') {
            front_diamond(screen_plot, &s, x + 13, ty + 5, 5, FRONT_RED);
        }
        t += t[0] == '>' || t[0] == ' ';
        {
            /* a setting's name, and its "< value >" in a column of its own */
            const char* v = strchr(t, '<');
            char name[48];
            uint32_t c = i == chosen ? FRONT_YELLOW : 0xFFFFFF;
            size_t k = v != NULL ? (size_t)(v - t) : strlen(t);
            k = k < sizeof name - 1 ? k : sizeof name - 1;
            memcpy(name, t, k);
            name[k] = 0;
            front_text(screen_plot, &s, x + 24, ty, name, c, 10, 0);
            if (v != NULL) {
                front_text(screen_plot, &s, x + 150, ty, v, c, 10, 0);
            }
        }
    }
}
