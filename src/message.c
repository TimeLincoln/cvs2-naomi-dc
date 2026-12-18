/* Lines of text: in the library's system font, or in the polygon font, whose letters come from a
   texture of 16 by 16 and whose codes from 0x90 on are marks, with words in the sprite font
   between 0xfe or 0xff and the next of them. */
#include "system.h"
#include "scr.h"
#include "font.h"
#include "work.h"

extern unsigned long strlen( const char *s ) ;

/* the polygon font: the colours of its four corners (from mes_col_tbl), its size, the step of a
   letter, and the letters' half of the texture */
typedef struct MES_FONT {
	Sint8	col[4];
	Float	size;
	Float	step;
	Sint32	low;	/* 1: the letters of the texture's lower half */
} MES_FONT;

static const MES_FONT mes_font_tbl[33] = {
	{ { 0, 0, 0, 0 }, 12.0f, 9.0f, 0 },
	{ { 0, 0, 0, 0 }, 16.0f, 12.0f, 0 },
	{ { 1, 1, 1, 1 }, 16.0f, 12.0f, 0 },
	{ { 2, 2, 2, 2 }, 16.0f, 12.0f, 0 },
	{ { 3, 3, 3, 3 }, 16.0f, 12.0f, 0 },
	{ { 4, 4, 4, 4 }, 16.0f, 12.0f, 0 },
	{ { 5, 5, 5, 5 }, 16.0f, 12.0f, 0 },
	{ { 6, 6, 6, 6 }, 16.0f, 12.0f, 0 },
	{ { 0, 0, 0, 0 }, 16.0f, 14.0f, 0 },
	{ { 4, 4, 4, 4 }, 16.0f, 14.0f, 0 },
	{ { 8, 9, 8, 9 }, 16.0f, 14.0f, 0 },
	{ { 8, 9, 8, 9 }, 16.0f, 14.0f, 0 },
	{ { 8, 9, 8, 9 }, 16.0f, 14.0f, 0 },
	{ { 0, 0, 0, 0 }, 24.0f, 14.0f, 0 },
	{ { 0, 0, 0, 0 }, 32.0f, 14.0f, 0 },
	{ { 0, 0, 0, 0 }, 32.0f, 14.0f, 0 },
	{ { 0, 0, 0, 0 }, 16.0f, 14.0f, 1 },
	{ { 4, 4, 4, 4 }, 16.0f, 14.0f, 1 },
	{ { 8, 9, 8, 9 }, 16.0f, 14.0f, 1 },
	{ { 10, 10, 10, 10 }, 16.0f, 14.0f, 1 },
	{ { 18, 18, 18, 18 }, 16.0f, 14.0f, 1 },
	{ { 8, 9, 8, 9 }, 16.0f, 14.0f, 1 },
	{ { 8, 9, 8, 9 }, 16.0f, 14.0f, 1 },
	{ { 8, 9, 8, 9 }, 16.0f, 14.0f, 1 },
	{ { 12, 12, 12, 12 }, 16.0f, 14.0f, 0 },
	{ { 13, 13, 13, 13 }, 16.0f, 14.0f, 0 },
	{ { 14, 14, 14, 14 }, 16.0f, 14.0f, 0 },
	{ { 15, 15, 15, 15 }, 16.0f, 14.0f, 0 },
	{ { 16, 16, 16, 16 }, 16.0f, 14.0f, 0 },
	{ { 17, 17, 17, 17 }, 16.0f, 14.0f, 0 },
	{ { 11, 11, 11, 11 }, 16.0f, 14.0f, 0 },
	{ { 0, 0, 0, 0 }, 9.0f, 8.0f, 1 },	/* 31: the name font's (16) at 9 dots, its step 8: 8 letters take 64 (at 10 the H reads like an R; 9 and 11 are clear): the waiting teammates' names (disp.c) */
	{ { 20, 20, 20, 20 }, 16.0f, 14.0f, 1 },	/* 32: the name font (16) in black: the ratio boxes' numbers on the versus screen (s_play.c) */
} ;

/* the letters' colours; marks 0x99 and 0x9a take the colour four on */
static Uint32 mes_col_tbl[21] = {
	0xffffffff, 0xffff0000, 0xff00ff00, 0xffff9900, 0xffffff00, 0xff0000ff, 0xffff00ff, 0xffffa000,
	0xffb000ff, 0xff00ffff, 0xffa0a0a0, 0xffb2b2b2, 0xff26ff00, 0xff00d2ff, 0xff00ffbf, 0xffc36dff,
	0xfffaff19, 0xffff0c0c, 0xff808080, 0xffffffff, 0xff000000,
} ;

/****************************************************************/
/*			A line in the system font							*/
/****************************************************************/
void mes_puts( const MES_WORK *mw )
{
	nlPrintColor( -1 ) ;
	nlSetFontSize( 8, 8 ) ;
	nlLocate( mw->x / 8, mw->y / 8 ) ;
	nlPuts( mw->str ) ;
}

/****************************************************************/
/*			Before the frame's lines; nothing					*/
/****************************************************************/
void mes_font_start( void )
{
}

/****************************************************************/
/*			After them, the system font back to white and 8		*/
/*			dots												*/
/****************************************************************/
void mes_font_end( void )
{
	nlPrintColor( -1 ) ;
	nlSetFontSize( 8, 8 ) ;
}

/****************************************************************/
/*			A line in the polygon font at depth pz; type 0 is	*/
/*			the system font's									*/
/****************************************************************/
void FontPut( const MES_WORK *tbl, Float pz )
{
	NLVERTEX03 vt[4] ;
	NLVERTEX03 *vp ;
	Float tu[2], tv[2] ;
	Uint8 buf[48] ;
	const MES_FONT *mf ;
	const Uint32 *color ;
	const char *ptr ;
	Uint8 *p ;
	Uint8 ch ;
	Uint8 n ;
	int sx, sy ;
	int dx, dy ;
	int w ;
	Float x, y, z, u, v, step ;

	if( !tbl->type ){
		mes_puts( tbl ) ;
		return ;
	}
	nlDispStripCoordMode( 0 ) ;
	ptr = tbl->str ;
	mf = &mes_font_tbl[tbl->type] ;
	color = mes_col_tbl ;
	vp = vt ;
	x = tbl->x ;
	y = tbl->y ;
	z = pz ;
#ifdef TARGET_DC
	x = CS_Adjust_X + x ;
	y = CS_Adjust_Y + y ;
#endif
	vp[0].x = x ;
	vp[2].x = x ;
	x += mf->size ;
	vp[1].x = x ;
	vp[3].x = x ;
	vp[1].y = vp[0].y = y ;
	y += mf->size ;
	vp[3].y = vp[2].y = y ;
	vp[3].z = vp[2].z = vp[1].z = vp[0].z = z ;
	vp[0].col = color[mf->col[0]] ;
	vp[1].col = color[mf->col[1]] ;
	vp[2].col = color[mf->col[2]] ;
	vp[3].col = color[mf->col[3]] ;
	while( ch = *ptr ){
		if( ch == '^' ){
			ptr ++ ;
			ch = *ptr + 60 ;
			if( *ptr == 'Z' ) ch = 92 ;
			if( *ptr == 'Y' ) ch = 94 ;
		}
		if( ch < 0x90 ){
			/***** a letter *****/
			ch -= 32 ;
			u = ( ch & 15 ) / 16.0f ;
			vp[0].u = u ;
			vp[2].u = u ;
			u += 1.0f / 16.0f ;
			vp[1].u = u ;
			vp[3].u = u ;
			v = 1.0f - ( ch >> 4 ) / 16.0f ;
			if( mf->low == 1 ) v += -0.4375f ;
			vp[0].v = v ;
			vp[1].v = v ;
			v += -1.0f / 16.0f ;
			vp[2].v = v ;
			vp[3].v = v ;
			nlDispStripTexTrnsl( 4, vp, 0 ) ;
			step = mf->step ;
			vp[0].x = vp[0].x + step ;
			vp[1].x = vp[1].x + step ;
			vp[2].x = vp[2].x + step ;
			vp[3].x = vp[3].x + step ;
		}
		else if( ch >= 0xfe ){
			/***** words in the sprite font, 0xfe'ptr smaller *****/
			ptr ++ ;
			p = buf ;
			while( 1 ){
				*p = *ptr ;
				if( *p == 0 || *p >= 0xfe ) break ;
				p ++ ;
				ptr ++ ;
			}
			*p = 0 ;
			if( ch == 0xff ){
				dx = 4 ;
				dy = -3 ;
				w = ( int )strlen( ( char * )buf ) * 20 / 2 + 4 ;
			}
			else {
				font_zoom_set( 0.8f, 0.8f ) ;
				dx = 1 ;
				dy = 1 ;
				w = ( int )strlen( ( char * )buf ) * 10 / 2 + 4 ;
			}
#ifdef TARGET_DC
			/* font_print moves the words by the screen'ptr place again */
			sx = vp[0].x - CS_Adjust_X + dx ;
			sy = vp[0].y - CS_Adjust_Y + dy ;
#else
			sx = vp[0].x + dx ;
			sy = vp[0].y + dy ;
#endif
			font_print( sx, sy, 0.9f, ( char * )buf ) ;
			if( ch == 0xfe ) font_zoom_set( 1.0f, 1.0f ) ;
			vp[0].x = vp[0].x + w ;
			vp[1].x = vp[1].x + w ;
			vp[2].x = vp[2].x + w ;
			vp[3].x = vp[3].x + w ;
		}
		else {
			/***** a mark of 24 dots, 0x20 and 0x40 its flips *****/
			n = ch & 15 ;
			tu[0] = n % 6 * 24 / 256.0f ;
			tu[1] = tu[0] + 24 / 256.0f ;
			tv[0] = 1.0f - ( n / 6 * 24 + 208 ) / 256.0f ;
			tv[1] = tv[0] - 24 / 256.0f ;
			if( ch & 0x20 ){
				vp[0].u = vp[2].u = tu[1] ;
				vp[1].u = vp[3].u = tu[0] ;
			}
			else {
				vp[0].u = vp[2].u = tu[0] ;
				vp[1].u = vp[3].u = tu[1] ;
			}
			if( ch & 0x40 ){
				vp[0].v = vp[1].v = tv[1] ;
				vp[2].v = vp[3].v = tv[0] ;
			}
			else {
				vp[0].v = vp[1].v = tv[0] ;
				vp[2].v = vp[3].v = tv[1] ;
			}
			vp[1].x = vp[3].x = vp[0].x + 32.0f ;
			vp[0].y = vp[1].y = vp[0].y - 8.0f ;
			vp[2].y = vp[3].y = vp[0].y + 32.0f ;
			if( ch == 0x99 || ch == 0x9a ){
				vp[0].col = color[mf->col[0] + 4] ;
				vp[1].col = color[mf->col[1] + 4] ;
				vp[2].col = color[mf->col[2] + 4] ;
				vp[3].col = color[mf->col[3] + 4] ;
			}
			nlSetFilterMode( 1 ) ;
			nlDispStripTexTrnsl( 4, vp, 0 ) ;
			nlSetFilterMode( 0 ) ;
			vp[0].x = vp[2].x = vp[2].x + 32.0f ;
			vp[1].x = vp[3].x = vp[0].x + mf->size ;
			vp[0].y = vp[1].y = vp[0].y + 8.0f ;
			vp[2].y = vp[3].y = vp[0].y + mf->size ;
			vp[0].col = color[mf->col[0]] ;
			vp[1].col = color[mf->col[1]] ;
			vp[2].col = color[mf->col[2]] ;
			vp[3].col = color[mf->col[3]] ;
		}
		ptr ++ ;
	}
}

/*==============================================================*/
/*	End of File.												*/
/*==============================================================*/
/* "message.c" End of File	*/
