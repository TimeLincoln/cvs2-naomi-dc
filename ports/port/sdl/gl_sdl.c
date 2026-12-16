/*
 * gl_sdl.c  The PC's OpenGL renderer (SDL3), for a GPU with no Vulkan or Direct3D 12: the frame's lists drawn by
 * OpenGL's fixed function (rd_gl1, as on the MiSTer) in the context of SDL's OpenGL renderer, into a framebuffer object
 * that SDL then shows as a texture, so that the scaling, the borders and the overlays are SDL's as with the others
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "gl_sdl.h"
#include "rd.h"
#include "rd_gl1.h"
#include "rd_retro.h"
#include "rd_retro_shaders.h"

#define GL_TEXTURE_2D 0x0DE1
#define GL_VENDOR 0x1F00

#if defined(_WIN32) && !defined(_WIN64)
#define GLCALL __stdcall
#else
#define GLCALL
#endif

static SDL_GLContext context;
static SDL_Window* win;
static SDL_Texture* shown;          /* the framebuffer object's texture, as SDL's */
static unsigned shown_name;
static int shown_w, shown_h;
static char name[160];

/* ---- the retro filters (render/rd_retro_body.glsl): the frame through a GLSL 1.20 program into a texture of its own ---- */

typedef unsigned GLenum;
typedef unsigned GLuint;
typedef int GLint;
typedef int GLsizei;
typedef float GLfloat;
#define GL_TRIANGLES 0x0004
#define GL_TEXTURE_2D_ 0x0DE1
#define GL_TEXTURE_MAG_FILTER 0x2800
#define GL_TEXTURE_MIN_FILTER 0x2801
#define GL_TEXTURE_WRAP_S 0x2802
#define GL_TEXTURE_WRAP_T 0x2803
#define GL_NEAREST 0x2600
#define GL_CLAMP_TO_EDGE 0x812F
#define GL_RGBA 0x1908
#define GL_RGBA8 0x8058
#define GL_UNSIGNED_BYTE 0x1401
#define GL_TEXTURE0 0x84C0
#define GL_FRAMEBUFFER 0x8D40
#define GL_COLOR_ATTACHMENT0 0x8CE0
#define GL_FRAMEBUFFER_COMPLETE 0x8CD5
#define GL_FRAGMENT_SHADER 0x8B30
#define GL_VERTEX_SHADER 0x8B31
#define GL_COMPILE_STATUS 0x8B81
#define GL_LINK_STATUS 0x8B82
#define GL_BLEND 0x0BE2
#define GL_DEPTH_TEST 0x0B71
#define GL_SCISSOR_TEST 0x0C11
#define GL_CULL_FACE 0x0B44
#define GL_STENCIL_TEST 0x0B90
#define GL_ALPHA_TEST 0x0BC0

#define RETRO_FUNCS(X) \
    X(GLuint, CreateShader, (GLenum)) \
    X(void, ShaderSource, (GLuint, GLsizei, const char* const*, const GLint*)) \
    X(void, CompileShader, (GLuint)) \
    X(void, GetShaderiv, (GLuint, GLenum, GLint*)) \
    X(void, GetShaderInfoLog, (GLuint, GLsizei, GLsizei*, char*)) \
    X(void, DeleteShader, (GLuint)) \
    X(GLuint, CreateProgram, (void)) \
    X(void, AttachShader, (GLuint, GLuint)) \
    X(void, LinkProgram, (GLuint)) \
    X(void, GetProgramiv, (GLuint, GLenum, GLint*)) \
    X(void, GetProgramInfoLog, (GLuint, GLsizei, GLsizei*, char*)) \
    X(void, UseProgram, (GLuint)) \
    X(void, DeleteProgram, (GLuint)) \
    X(GLint, GetUniformLocation, (GLuint, const char*)) \
    X(void, Uniform1i, (GLint, GLint)) \
    X(void, Uniform4f, (GLint, GLfloat, GLfloat, GLfloat, GLfloat)) \
    X(void, ActiveTexture, (GLenum)) \
    X(void, BindTexture, (GLenum, GLuint)) \
    X(void, GenTextures, (GLsizei, GLuint*)) \
    X(void, DeleteTextures, (GLsizei, const GLuint*)) \
    X(void, TexParameteri, (GLenum, GLenum, GLint)) \
    X(void, TexImage2D, (GLenum, GLint, GLint, GLsizei, GLsizei, GLint, GLenum, GLenum, const void*)) \
    X(void, Viewport, (GLint, GLint, GLsizei, GLsizei)) \
    X(void, Enable, (GLenum)) \
    X(void, Disable, (GLenum)) \
    X(void, Begin, (GLenum)) \
    X(void, End, (void)) \
    X(void, Vertex2f, (GLfloat, GLfloat)) \
    X(void, ReadPixels, (GLint, GLint, GLsizei, GLsizei, GLenum, GLenum, void*)) \
    X(void, GenFramebuffers, (GLsizei, GLuint*)) \
    X(void, DeleteFramebuffers, (GLsizei, const GLuint*)) \
    X(void, BindFramebuffer, (GLenum, GLuint)) \
    X(void, FramebufferTexture2D, (GLenum, GLenum, GLenum, GLuint, GLint)) \
    X(GLenum, CheckFramebufferStatus, (GLenum))

#define RETRO_PTR(ret, fn, args) static ret(GLCALL* rgl##fn) args;
RETRO_FUNCS(RETRO_PTR)

static GLuint retro_prog, retro_fbo, retro_name;
static GLint retro_src, retro_u0, retro_u1, retro_u2;
static SDL_Texture* retro_sdl;      /* retro_name as SDL's */
static int retro_w, retro_h;
static void retro_free(void);

static void* proc(const char* fn) {
    return (void*)SDL_GL_GetProcAddress(fn);
}

static void current(SDL_Renderer* renderer) {
    SDL_FlushRenderer(renderer);    /* SDL's draws so far made, and what it knows of the GL's state forgotten */
    if (SDL_GL_GetCurrentContext() != context) {
        SDL_GL_MakeCurrent(win, context);
    }
}

/* the framebuffer object made w by h if it isn't, and SDL's texture of it with it: SDL sends the texture's level
   again as it wraps it, so before the frame is drawn into it. Bound, as rd_gl1_offscreen leaves it; 0 when not made */
static unsigned target(SDL_Renderer* renderer, int w, int h) {
    unsigned tex = rd_gl1_offscreen(w, h);
    if (tex != 0 && (shown == NULL || tex != shown_name || w != shown_w || h != shown_h)) {
        SDL_PropertiesID props = SDL_CreateProperties();
        rd_gl1_release();
        if (shown != NULL) {
            SDL_DestroyTexture(shown);
        }
        SDL_SetNumberProperty(props, SDL_PROP_TEXTURE_CREATE_FORMAT_NUMBER, SDL_PIXELFORMAT_ABGR8888);
        SDL_SetNumberProperty(props, SDL_PROP_TEXTURE_CREATE_ACCESS_NUMBER, SDL_TEXTUREACCESS_STATIC);
        SDL_SetNumberProperty(props, SDL_PROP_TEXTURE_CREATE_WIDTH_NUMBER, w);
        SDL_SetNumberProperty(props, SDL_PROP_TEXTURE_CREATE_HEIGHT_NUMBER, h);
        SDL_SetNumberProperty(props, SDL_PROP_TEXTURE_CREATE_OPENGL_TEXTURE_NUMBER, tex);
        shown = SDL_CreateTextureWithProperties(renderer, props);
        SDL_DestroyProperties(props);
        /* a 2D texture, as rd_gl1's is: SDL takes a rectangle one where the GL has no other of any size */
        if (shown != NULL && SDL_GetNumberProperty(SDL_GetTextureProperties(shown),
                                                   SDL_PROP_TEXTURE_OPENGL_TEXTURE_TARGET_NUMBER, 0) != GL_TEXTURE_2D) {
            SDL_DestroyTexture(shown);
            shown = NULL;
        }
        if (shown == NULL) {
            return 0;
        }
        SDL_SetTextureBlendMode(shown, SDL_BLENDMODE_NONE);    /* the frame's alpha isn't shown */
        shown_name = tex, shown_w = w, shown_h = h;
        current(renderer);
        tex = rd_gl1_offscreen(w, h);
    }
    return tex;
}

static GLuint retro_compile(GLenum type, const char* source) {
    GLuint sh = rglCreateShader(type);
    GLint ok = 0;
    rglShaderSource(sh, 1, &source, NULL);
    rglCompileShader(sh);
    rglGetShaderiv(sh, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        char log[400] = "";
        rglGetShaderInfoLog(sh, sizeof log, NULL, log);
        SDL_Log("gl retro: a shader didn't compile: %s", log);
        rglDeleteShader(sh);
        return 0;
    }
    return sh;
}

/* the GL's calls (by their 2.0 and 3.0 names, or the framebuffer extension's) and the program; no filters from the GPU where
   one is missing */
static void retro_open(void) {
    GLuint vs, fs;
    GLint ok = 0;
    int bad = 0;
#define RETRO_LOAD(ret, fn, args) \
    if ((rgl##fn = (ret(GLCALL*) args)proc("gl" #fn)) == NULL) { \
        char ext[64]; \
        snprintf(ext, sizeof ext, "gl%sEXT", #fn); \
        if ((rgl##fn = (ret(GLCALL*) args)proc(ext)) == NULL) { \
            bad = 1; \
        } \
    }
    RETRO_FUNCS(RETRO_LOAD)
#undef RETRO_LOAD
    if (bad) {
        SDL_Log("gl retro: the GL lacks a call (shaders or framebuffer objects): the filters stay on the CPU");
        return;
    }
    vs = retro_compile(GL_VERTEX_SHADER, rd_retro_gl_vs);
    fs = retro_compile(GL_FRAGMENT_SHADER, rd_retro_gl_ps);
    if (vs == 0 || fs == 0) {
        return;
    }
    retro_prog = rglCreateProgram();
    rglAttachShader(retro_prog, vs);
    rglAttachShader(retro_prog, fs);
    rglLinkProgram(retro_prog);
    rglGetProgramiv(retro_prog, GL_LINK_STATUS, &ok);
    rglDeleteShader(vs);
    rglDeleteShader(fs);
    if (!ok) {
        char log[400] = "";
        rglGetProgramInfoLog(retro_prog, sizeof log, NULL, log);
        SDL_Log("gl retro: the program didn't link: %s", log);
        rglDeleteProgram(retro_prog);
        retro_prog = 0;
        return;
    }
    retro_src = rglGetUniformLocation(retro_prog, "src");
    retro_u0 = rglGetUniformLocation(retro_prog, "u0");
    retro_u1 = rglGetUniformLocation(retro_prog, "u1");
    retro_u2 = rglGetUniformLocation(retro_prog, "u2");
}

SDL_Renderer* gl_open(SDL_Window* window) {
    const char* words = getenv("CVS2_GL1");
    SDL_Renderer* renderer = SDL_CreateRenderer(window, "opengl");
    const unsigned char*(GLCALL * get_string)(unsigned);
    if (renderer == NULL) {
        return NULL;
    }
    win = window;
    context = SDL_GL_GetCurrentContext();
    get_string = (const unsigned char*(GLCALL*)(unsigned))proc("glGetString");
    if (context != NULL && get_string != NULL) {
        snprintf(name, sizeof name, "%s, %s, %s", (const char*)get_string(GL_VENDOR),
                 (const char*)get_string(GL_VENDOR + 1), (const char*)get_string(GL_VENDOR + 2));
    }
    /* drawn upward, as SDL takes a texture's rows; less: the opaque lists nearest first, so the GPU skips what they
       hide; pool: the small textures drawn again and again (the font's cells) kept; tex16: 16-bit textures sent as
       they are */
    rd_gl1_options(words != NULL ? words : "up less pool tex16");
    if (context == NULL || !rd_gl1_init(proc)) {
        SDL_DestroyRenderer(renderer);
        SDL_SetError("rd_gl1 could not start on %s (the GL's calls or texture units fall short)", name);
        return NULL;
    }
    if (target(renderer, RD_WIDTH, RD_HEIGHT) == 0) {
        rd_gl1_quit();
        SDL_DestroyRenderer(renderer);
        SDL_SetError("no framebuffer object or texture of 640 by 480 on %s", name);
        return NULL;
    }
    rd_gl1_release();
    retro_open();
    return renderer;
}

SDL_Texture* gl_frame(SDL_Renderer* renderer, int w, int h) {
    unsigned tex;
    current(renderer);
    tex = target(renderer, w, h);
    if (tex == 0 && (w != RD_WIDTH || h != RD_HEIGHT)) {
        tex = target(renderer, RD_WIDTH, RD_HEIGHT);
    }
    if (tex != 0) {
        rd_gl1_end_frame();
    }
    rd_gl1_release();
    return tex != 0 ? shown : NULL;
}

bool gl_retro_ok(void) {
    return retro_prog != 0;
}

/* the picture's texture w by h, SDL's wrap of it, and a framebuffer object drawing into it; 0 when not made */
static int retro_target(SDL_Renderer* renderer, int w, int h) {
    SDL_PropertiesID props;
    retro_free();
    rglGenTextures(1, &retro_name);
    rglBindTexture(GL_TEXTURE_2D_, retro_name);
    rglTexParameteri(GL_TEXTURE_2D_, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    rglTexParameteri(GL_TEXTURE_2D_, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    rglTexParameteri(GL_TEXTURE_2D_, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    rglTexParameteri(GL_TEXTURE_2D_, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    rglTexImage2D(GL_TEXTURE_2D_, 0, GL_RGBA8, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, NULL);
    rglBindTexture(GL_TEXTURE_2D_, 0);
    props = SDL_CreateProperties();
    SDL_SetNumberProperty(props, SDL_PROP_TEXTURE_CREATE_FORMAT_NUMBER, SDL_PIXELFORMAT_ABGR8888);
    SDL_SetNumberProperty(props, SDL_PROP_TEXTURE_CREATE_ACCESS_NUMBER, SDL_TEXTUREACCESS_STATIC);
    SDL_SetNumberProperty(props, SDL_PROP_TEXTURE_CREATE_WIDTH_NUMBER, w);
    SDL_SetNumberProperty(props, SDL_PROP_TEXTURE_CREATE_HEIGHT_NUMBER, h);
    SDL_SetNumberProperty(props, SDL_PROP_TEXTURE_CREATE_OPENGL_TEXTURE_NUMBER, retro_name);
    retro_sdl = SDL_CreateTextureWithProperties(renderer, props);
    SDL_DestroyProperties(props);
    current(renderer);      /* SDL sends the texture's level again as it wraps it: before the filter draws into it */
    if (retro_sdl != NULL && SDL_GetNumberProperty(SDL_GetTextureProperties(retro_sdl),
                                                   SDL_PROP_TEXTURE_OPENGL_TEXTURE_TARGET_NUMBER, 0) != GL_TEXTURE_2D_) {
        retro_free();
        return 0;
    }
    if (retro_sdl == NULL) {
        retro_free();
        return 0;
    }
    SDL_SetTextureBlendMode(retro_sdl, SDL_BLENDMODE_NONE);
    rglGenFramebuffers(1, &retro_fbo);
    rglBindFramebuffer(GL_FRAMEBUFFER, retro_fbo);
    rglFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D_, retro_name, 0);
    if (rglCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
        rglBindFramebuffer(GL_FRAMEBUFFER, 0);
        retro_free();
        return 0;
    }
    rglBindFramebuffer(GL_FRAMEBUFFER, 0);
    retro_w = w, retro_h = h;
    return 1;
}

SDL_Texture* gl_retro(SDL_Renderer* renderer, const RD_RETRO* r) {
    int w = r->w > 0 ? r->w : 2 * RD_WIDTH, h = r->h > 0 ? r->h : 2 * RD_HEIGHT;
    float dark, moff;
    if (retro_prog == 0 || shown == NULL || !r->on) {
        return NULL;
    }
    /* the scalers read the game's own pixels: the frame has to be drawn at 640 by 480 for them */
    if ((r->scaler == 2 || r->scaler == 3) && (shown_w != RD_WIDTH || shown_h != RD_HEIGHT)) {
        return NULL;
    }
    current(renderer);
    if (retro_sdl == NULL || w != retro_w || h != retro_h) {
        if (!retro_target(renderer, w, h)) {
            return NULL;
        }
    }
    SDL_SetTextureScaleMode(shown, SDL_SCALEMODE_NEAREST);     /* the filter reads texels, not mixes of them */
    current(renderer);
    /* post_filter.c's arithmetic: the dark line's and the mask's brightnesses, of 256 */
    dark = (float)(256 - 256 * r->scanlines / 100) / 256.0f;
    moff = (float)(256 - 256 * 65 * r->mask / 10000) / 256.0f;
    rglBindFramebuffer(GL_FRAMEBUFFER, retro_fbo);
    rglViewport(0, 0, w, h);
    rglDisable(GL_BLEND), rglDisable(GL_DEPTH_TEST), rglDisable(GL_SCISSOR_TEST), rglDisable(GL_CULL_FACE);
    rglDisable(GL_STENCIL_TEST), rglDisable(GL_ALPHA_TEST);
    rglUseProgram(retro_prog);
    rglActiveTexture(GL_TEXTURE0);
    rglBindTexture(GL_TEXTURE_2D_, shown_name);
    rglUniform1i(retro_src, 0);
    rglUniform4f(retro_u0, (float)r->scaler, dark, (float)(r->size < 1 ? 1 : r->size), moff);
    rglUniform4f(retro_u1, (float)w, (float)h, 0.28f * (float)r->curve / 100.0f,
                 (float)((r->scanlines > 0 ? 1 : 0) + (r->mask > 0 ? 2 : 0)));
    rglUniform4f(retro_u2, (float)shown_w, (float)shown_h, 0.0f, 0.0f);
    rglBegin(GL_TRIANGLES);
    rglVertex2f(-1.0f, -1.0f);
    rglVertex2f(3.0f, -1.0f);
    rglVertex2f(-1.0f, 3.0f);
    rglEnd();
    rglUseProgram(0);
    rglBindTexture(GL_TEXTURE_2D_, 0);
    rglBindFramebuffer(GL_FRAMEBUFFER, 0);
    current(renderer);
    return retro_sdl;
}

bool gl_retro_read(SDL_Renderer* renderer, uint32_t* argb) {
    static uint8_t* px;
    static size_t px_size;
    size_t n = (size_t)retro_w * retro_h, i;
    if (retro_sdl == NULL || n == 0) {
        return false;
    }
    if (px_size < n * 4) {
        free(px);
        px = malloc(n * 4);
        px_size = px != NULL ? n * 4 : 0;
    }
    if (px == NULL) {
        return false;
    }
    current(renderer);
    rglBindFramebuffer(GL_FRAMEBUFFER, retro_fbo);
    rglReadPixels(0, 0, retro_w, retro_h, GL_RGBA, GL_UNSIGNED_BYTE, px);     /* row 0 is the picture's top */
    rglBindFramebuffer(GL_FRAMEBUFFER, 0);
    for (i = 0; i < n; i++) {
        argb[i] = 0xFF000000u | (uint32_t)px[4 * i] << 16 | (uint32_t)px[4 * i + 1] << 8 | px[4 * i + 2];
    }
    return true;
}

void gl_retro_size(int* w, int* h) {
    *w = retro_w, *h = retro_h;
}

void gl_read(SDL_Renderer* renderer, uint32_t* argb) {
    current(renderer);
    rd_gl1_read(argb);
}

static void retro_free(void) {
    if (retro_sdl != NULL) {
        SDL_DestroyTexture(retro_sdl);
        retro_sdl = NULL;
    }
    if (retro_fbo != 0) {
        rglDeleteFramebuffers(1, &retro_fbo);
        retro_fbo = 0;
    }
    if (retro_name != 0) {
        rglDeleteTextures(1, &retro_name);
        retro_name = 0;
    }
    retro_w = retro_h = 0;
}

void gl_close(SDL_Renderer* renderer) {
    current(renderer);
    if (retro_prog != 0) {
        retro_free();
        rglDeleteProgram(retro_prog);
        retro_prog = 0;
    }
    if (shown != NULL) {
        SDL_DestroyTexture(shown);
        shown = NULL;
    }
    rd_gl1_quit();
    context = NULL;
}

const char* gl_name(void) {
    return name;
}
