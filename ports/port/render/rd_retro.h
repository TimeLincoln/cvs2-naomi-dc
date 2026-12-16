/*
 * rd_retro.h  The retro filters' settings for the GPU's (rd_retro_body.glsl): the SDL GPU renderer's pass (rd_gpu.c) and the
 * OpenGL one (sdl/gl_sdl.c). post_filter.h's PF_SETTINGS, with the size of the picture they make
 */

#ifndef RD_RETRO_H
#define RD_RETRO_H

typedef struct {
    int on;             /* 0: the frame as it is */
    int scaler;         /* 2 2xSaI, 3 xBR, else the pixels as they are (post_filter.h's PF_SCALER_*) */
    int scanlines, size, mask, curve;   /* post_filter.h's PF_SETTINGS */
    int w, h;           /* the filtered texture's size */
} RD_RETRO;

#endif
