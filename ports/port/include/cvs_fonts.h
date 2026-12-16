/*
 * cvs_fonts.h  Text in the game's own lettering, one for each style found in its screens' textures. A style's
 * letters are cut into a texture of their own from the screens' files: call host_style_load as a screen opens (it
 * reads the disc the first time), then draw.
 */
#ifndef CVS_FONTS_H
#define CVS_FONTS_H

enum {
    CVS_FONT_SERIF,     /* the option screen's headings */
    CVS_FONT_OPTION,    /* the option screens' labels */
    CVS_FONT_TITLE,     /* the slanted titles: PLAYER SELECT, the stages' names */
    CVS_FONT_NAME,      /* the character name plates: black, slanted */
    CVS_FONT_MESSAGE,   /* the fight's messages */
    CVS_FONT_NET,       /* the network screen's set, both cases */
    CVS_FONT_HUD,       /* the fight's large digits */
    CVS_FONT_HUDSMALL,  /* and its small ones */
    CVS_FONT_HOLLOW,    /* outlined digits */
    CVS_FONT_GOLD,      /* "Groove Point Ranking" */
    CVS_FONT_COUNT
};

void host_style_load(int style);    /* home_menu.c: host_style_build with the game's reader of a screen's texture */
void host_style_build(int style, void (*read)(int scene, int texture, int slot));
/* str's capitals height pixels high, their tops at y, from x. argb tints (0xffffffff: as on the disc). A style
   without a letter takes the other case's, else leaves a space. z: the smaller the nearer. Returns the width. */
float host_style_text(int style, float x, float y, float z, const char* str, float height, unsigned argb);
float host_style_width(int style, const char* str, float height);

#endif
