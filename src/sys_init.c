/* The system's set-up at power on: the settings into Sys, the palettes and the system textures
   loaded, and the vertical blank's routine and the wait for it. */
#include "system.h"
#include "work.h"
#include "scr.h"

#define VSYNC_WAIT	167000	/* the longest wait for the vertical blank, in microseconds */

/****************************************************************/
/*			The system's set-up, once at power on				*/
/****************************************************************/
#ifndef TARGET_DC
void CS_System_Init( void )
{
	System_Init() ;
	nlSysSetAutoSortMode( 1 ) ;
	Sys->country_flag = sys_flag->Country ;
	Sys->monitor_type = 0 ;
	if( sys_flag->DisplayMode == NLA_DISPLAY_31K ) Sys->monitor_31k = 1 ;
	CS_ConfigSet() ;
	vib_init() ;
	Palette_Init() ;
	Texture_Init() ;
}
#else
/* The home version: the options and buttons from their defaults, Japan's country, and the screen
   from the video cable. */
void CS_System_Init( void )
{
	System_Init() ;
	nlSysSetAutoSortMode( 1 ) ;
	option_init() ;
	CS_TrainInit() ;
	Sys->country_flag = 0 ;
	Sys->next_demo_no = 6 ;
	switch( syCblCheck() ){
	case SYE_CBL_VGA :
		Sys->monitor_31k = 1 ;
		Sys->monitor_type = 0 ;
		break ;
	case SYE_CBL_NTSC :
		Sys->monitor_type = 1 ;
		break ;
	case SYE_CBL_PAL :
		Sys->monitor_type = 2 ;
		break ;
	}
	CS_ConfigSet() ;
	vib_init() ;
	Palette_Init() ;
	Texture_Init() ;
	CS_Network_init() ;
	nwInit_WorkReset() ;
}
#endif

/****************************************************************/
/*			Free the palettes, and give each of ColorRam's		*/
/*			lines its own										*/
/****************************************************************/
void Palette_Init( void )
{
	int i ;

	nlFreePaletteAll() ;
	for( i = 0 ; i < COL_LINES ; i ++ ){
		ColorRam[i].pal_no = i ;
		ColorRam[i].cnt = 16 ;
		ColorRam[i].trans_flag = 0 ;
		ColorRam[i].unk_09 = 0 ;
		ColorRam[i].unk_0a = 0 ;
	}
}

/****************************************************************/
/*			Load the system's textures and forget the scenes'	*/
/*			models; in a game, scenes 9 and 21 load again		*/
/****************************************************************/
void Texture_Init( void )
{
	nlFreeCommonTextureAll() ;
	nlSetCommonTextureOffset( 0 ) ;
	nlDispStripLoadTexture( 0, sys_font_thd ) ;
	nlSetCommonTextureOffset( 1 ) ;
	nlSpriteLoadTexture( sys_spr_thd, 0 ) ;
	nlSetCommonTextureOffset( 0 ) ;
	nlSetCommonTextureOffset( 0 ) ;
	stage_head = NULL ;
	effect_head = NULL ;
	scene_head = NULL ;
	common_head = NULL ;
	join_head = NULL ;
	cont_head = NULL ;
	fade_head = NULL ;
	unk_0C224AA0 = NULL ;
	unk_0C224AA4 = NULL ;
	unk_0C224AA8 = NULL ;
	FontON = 0 ;
	if( Sys->game_status == PLAY_GAME ){
		scene_load( SCENE_FADE ) ;
		scene_load( SCENE_JOIN ) ;
	}
}

/****************************************************************/
/*			The vertical blank									*/
/****************************************************************/
Sint32 vblank_func( void )
{
	vsync_flag = 1 ;
	nlLoadCorePaletteData() ;
	tex_req_send() ;
	return 0 ;
}

/****************************************************************/
/*			Wait for the vertical blank, or give up after		*/
/*			VSYNC_WAIT											*/
/****************************************************************/
void vsync_wait( void )
{
	Uint32 start ;
	Uint32 us ;

	start = syTmrGetCount() ;
	while( !vsync_flag ){
		us = syTmrDiffCount( start, syTmrGetCount() ) ;
		us = syTmrCountToMicro( us ) ;
		if( us > VSYNC_WAIT ) break ;
	}
}

/****************************************************************/
/*			Does nothing; never called							*/
/****************************************************************/
void sys_dummy( void )
{
}

/*==============================================================*/
/*	End of File.												*/
/*==============================================================*/
/* "sys_init.c" End of File	*/
