/* The home game's character select: its steps, the fighters set up for it, and each side's cursor
   started on a character it may choose. */
#include "dc.h"
#include "scr.h"
#include "player.h"

extern Sint32 cursor_point[2][2] ;	/* select.c: each side's cursor's place, x then y */

extern void scene_file_set( int no ) ;
extern void ex_sound_load( void ) ;
extern void load_player_face( int no ) ;
extern void sel_item00_set( void ) ;
extern void esel_work_set( void ) ;
extern void load_req_player_face( int side ) ;	/* the fighters' files queued, by their sides' bits */
extern void trading_data_set( void ) ;
extern Sint8 Pl_color_set( int side, int no ) ;	/* a member's colour */
extern void next_stage_set( PLAYER_WORK *w ) ;
extern void bgm_load( Uint8 no ) ;
extern void scene_file_req( int no ) ;


void esel_gr( PLAYER_WORK *w ) ;
void esel_char( PLAYER_WORK *w ) ;
void esel_ratio( PLAYER_WORK *w ) ;
void esel_tr_ratio( PLAYER_WORK *w ) ;
void esel_stg( PLAYER_WORK *w ) ;
void esel_netstg( PLAYER_WORK *w ) ;
void esel_handi( PLAYER_WORK *w ) ;
void esel_cng( PLAYER_WORK *w ) ;
void esel_end( PLAYER_WORK *w ) ;

int EasySelectMainMove( void ) ;
static void esel_sub_main( void ) ;
static void esel_init( void ) ;
static void esel_wait( void ) ;
static void esel_main( void ) ;
static void esel_exit( void ) ;
static void esel_ewait( void ) ;
static void esel_init_sub( void ) ;
static void esel_sanka_ini( PLAYER_WORK *w, int side ) ;
static void esel_crsini_set( Sint32 side ) ;
int esel_crs_seek( Sint8 side, Sint8 no ) ;
static int esel_crsini_sub( int side, Sint8 dy, Sint8 dx ) ;
static void esel_pl_main( PLAYER_WORK *w ) ;
#ifdef HOST_PORT
extern int host_tag ;
#endif

/* the select's type, by Sys->cs_mode_flag */
static Sint8 sel_type_tbl[12] = { 0, 2, 1, 3, 0, 5, 4, 0 } ;

/* each side's steps, by the select's type */
static void ( *esel_type00_jmp[] )( PLAYER_WORK *w ) = {
	esel_gr, esel_char, esel_ratio, esel_end } ;
static void ( *esel_type01_jmp[] )( PLAYER_WORK *w ) = {
	esel_stg, esel_gr, esel_char, esel_ratio, esel_handi, esel_end } ;
static void ( *esel_type02_jmp[] )( PLAYER_WORK *w ) = {
	esel_gr, esel_char, esel_end } ;
static void ( *esel_type03_jmp[] )( PLAYER_WORK *w ) = {
	esel_stg, esel_gr, esel_char, esel_tr_ratio, esel_cng, esel_end } ;
static void ( *esel_type04_jmp[] )( PLAYER_WORK *w ) = {
	esel_char, esel_end } ;
static void ( *esel_type05_jmp[] )( PLAYER_WORK *w ) = {
	esel_netstg, esel_gr, esel_char, esel_ratio, esel_end } ;
static void ( **esel_type_jmp[] )( PLAYER_WORK *w ) = {
	esel_type00_jmp, esel_type01_jmp, esel_type02_jmp, esel_type03_jmp, esel_type04_jmp, esel_type05_jmp } ;

static void ( *select_tbl[] )( void ) = { esel_init, esel_wait, esel_main, esel_exit, esel_ewait } ;

const Sint8 sel_grid[12][12] = {
	{ 52, 52, 52, 52, 52, 52, 52, 52, 52, 52, 52, 52 },
	{ 52, 52, 52, 52,  0, 49, 52, 52, 52, 52, 52, 52 },
	{ 52, 52, 52,  2,  1, 11,  5, 52, 52, 52, 52, 52 },
	{ 52, 52, 10, 32, 12, 35,  7,  6, 52, 52, 52, 52 },
	{ 52, 45, 13,  8,  4, 44,  3, 47, 39, 52, 52, 52 },
	{ 52, 52, 15, 33, 36,  9, 43, 18, 40, 21, 52, 52 },
	{ 52, 52, 52, 14, 37, 48, 19, 38, 29, 28, 50, 52 },
	{ 52, 52, 52, 52, 52, 41, 42, 24, 26, 17, 16, 52 },
	{ 52, 52, 52, 52, 52, 30, 34, 27, 23, 20, 52, 52 },
	{ 52, 52, 52, 52, 52, 52, 31, 25, 22, 52, 52, 52 },
	{ 52, 52, 52, 52, 52, 52, 52, 46, 52, 52, 52, 52 },
	{ 52, 52, 52, 52, 52, 52, 52, 52, 52, 52, 52, 52 },
} ;

/*==============================================================*/
/*	The select, a step of its scene: 1 once it is over			*/
/*==============================================================*/
int EasySelectMainMove( void )
{
	switch( Sys->r_no_3 ){
	case 0 :
		Sys->r_no_3 ++ ;
		Sys->demo_init_load = 0 ;
		SelectWork.r_no[0] = SelectWork.r_no[1] = SelectWork.r_no[2] = SelectWork.r_no[3] = 0 ;
		SelectWork.pl_r_no[0] = SelectWork.pl_r_no[1] = 0 ;
		Sys->use_player[0] &= 0xffffffff ;	/* the characters masked to the first 48, a word at a time */
		Sys->use_player[1] &= 0xffff ;
		SelectWork.freeDT = surv_team ? sel_type_tbl[HOME_ARCADE] : sel_type_tbl[Sys->cs_mode_flag] ;	/* a ratio run: survival's quick select, with the arcade's ratio match steps */
		return 0 ;
	case 1 :
		esel_sub_main() ;
		return 0 ;
	}
	if( Sys->r_no_2 == 1 ) Sys->r_no_2 = 2 ;
	Sys->r_no_3 = 0 ;
	if( SelectWork.freeDT != 4 ){
		if( !Sys->back_load_flag ) load_player_face( 3 ) ;
	}
#ifdef HOST_PORT	/* mixed grooves from the arcade's list: its select's flag back, now this one is over */
	{ extern void mix_select_end( void ) ; mix_select_end() ; }
#endif
	return 1 ;
}

static void esel_sub_main( void )
{
	select_tbl[SelectWork.r_no[0]]() ;
}

/* the scene set up, and the fighters */
static void esel_init( void )
{
	SelectWork.r_no[0] ++ ;
	Sys->no_attend_flag = 1 ;
	Work_init_all() ;
	Palette_Init() ;
	Texture_Init() ;
	load_init() ;
	camera_init( 0 ) ;
	bg_set( 0 ) ;
	fog_init( 0 ) ;
	light_set( 0 ) ;
	scene_file_set( SCENE_DC_SELECT ) ;
	scene_load( SCENE_COMMON ) ;
	if( SelectWork.freeDT != 4 ){
		sdStreamStopN() ;
		ex_sound_load() ;
		CpSnd_na_vo_Req( 123, 8 ) ;
	}
	esel_init_sub() ;
}

/* once its files are in, the fade in, the music and the next scene's files */
static void esel_wait( void )
{
	if( LoadBusyCheck() ) return ;
	SelectWork.r_no[0] ++ ;
	if( SelectWork.freeDT == 0 ) Sys->no_attend_flag = 0 ;
	sel_item00_set() ;
	esel_work_set() ;
	Sys->cnt_4 = 30 ;
	screen_fade_set( -1, Sys->cnt_4, SCREEN_FADE_IN ) ;
	if( SelectWork.freeDT != 4 ){
		if( Sys->game_timer & 1 ) bgm_load( BGM_SEL1 ) ;
		else bgm_load( BGM_SEL2 ) ;
	}
	if( Sys->back_load_flag ){
		load_init() ;
		if( Sys->cs_mode_flag == HOME_SURVIVAL && !surv_team ) scene_file_req( SCENE_SURVIVAL ) ;
		else scene_file_req( SCENE_VS ) ;
		scene_file_req( SCENE_EFFECT ) ;
		scene_file_req( SCENE_FIGHT_1 ) ;
		scene_file_req( SCENE_FIGHT_2 ) ;
		load_req_player_face( 3 ) ;
		if( !Sys->cs_mode_flag || surv_team ) scene_file_req( SCENE_STAGE ) ;
	}
	if( Sys->cs_mode_flag == HOME_NETWORK ) com_load_set( 0 ) ;
	Work_move( 5 ) ;
	GameTransSet( scene_disp_e ) ;
}

/* each side choosing; a side that comes in joins */
static void esel_main( void )
{
	if( Sys->cs_mode_flag == HOME_NETWORK ){
		switch( match_IO_read() ){
		case 1 :
			match_IO_get() ;
			break ;
		case 0 :
			GameTransSet( scene_disp_e ) ;
			return ;
		case -1 :
			ret_lobby_init( 0 ) ;
			return ;
		}
	}
	Sys->game_timer ++ ;
	if( SelectWork.sel_timer > 0 && SelectWork.freeDT == 5 ) SelectWork.sel_timer -- ;
	if( SelectWork.keep_sanka_flag & 1 ) esel_pl_main( &player_work[0] ) ;
	if( SelectWork.keep_sanka_flag & 2 ) esel_pl_main( &player_work[1] ) ;
#ifdef HOST_PORT
	{ extern void mix_select_badges( void ) ; mix_select_badges() ; }
#endif
	if( SelectWork.freeDT == 0 && SelectWork.keep_sanka_flag != Sys->sanka_flag ){
		if( SelectWork.keep_sanka_flag & 1 ){
			esel_sanka_ini( &player_work[1], 1 ) ;
			cs_snd_ok2( 1 ) ;
		} else if( SelectWork.keep_sanka_flag & 2 ){
			esel_sanka_ini( &player_work[0], 0 ) ;
			cs_snd_ok2( 0 ) ;
		}
		SelectWork.keep_sanka_flag |= Sys->sanka_flag ;
	}
	Work_move( 5 ) ;
	GameTransSet( scene_disp_e ) ;
}

/* the teams set from the choices, and the fade out */
static void esel_exit( void )
{
	PLAYER_WORK *w ;
	Sint16 i ;
	Sint16 j ;

	SelectWork.r_no[0] ++ ;
	CS_Train_Work.key_cng_flag = 0 ;
	for( i = 0 ; i < 2 ; i ++ ){
		w = &player_work[i] ;
		if( SelectWork.keep_sanka_flag & w->pl_flag ){
#ifdef HOST_PORT
		{ extern void groove_mix_apply( PLAYER_WORK *w ) ; groove_mix_apply( w ) ; }
#endif
		w->load_pl_type = w->pl_type = w->team_pl_type[0] ;
		w->load_color = w->pl_color = w->team_color[0] ;
		if( Sys->fix_mode == 1 && Sys->round_mode > 1 ){
			for( j = 1 ; j < Sys->round_mode ; j ++ ){
				w->team_pl_type[j] = w->team_pl_type[0] ;
				w->team_ratio[j] = w->team_ratio[0] ;
				w->team_color[j] = w->team_color[0] ;
			}
			w->team_pl_type[j] = -1 ;
			w->team_order[j] = -1 ;
		}
		}
	}
	trading_data_set() ;
	Sys->cnt_4 = 40 ;
	if( SelectWork.freeDT == 4 ) screen_fade_set( -1, Sys->cnt_4, SCREEN_FADE_OUT ) ;
	else screen_fade_set( -1, Sys->cnt_4, SCREEN_WIPE_OUT_A ) ;
	Work_move( 5 ) ;
	GameTransSet( scene_disp_e ) ;
}

/* once the fade is over, the fighters made ready for the fight */
static void esel_ewait( void )
{
	PLAYER_WORK *w ;
	Sint16 side ;
	Sint16 i ;
	Sint16 j ;

	if( SelectWork.freeDT != 4 && -- Sys->cnt_4 == 0 ){
		Sys->cnt_4 = 0 ;
		sdStreamStopN() ;
	}
	if( screen_fade_ck() ){
		Work_move( 5 ) ;
		GameTransSet( scene_disp_e ) ;
		return ;
	}
	Sys->r_no_3 ++ ;
	SelectWork.r_no[0] = 0 ;
	SelectWork.keep_sanka_flag = 0 ;
	Sys->entry_flag |= Sys->sanka_flag ;
	Sys->sanka_flag = 0 ;
	if( Sys->entry_flag != 3 && Sys->cs_mode_flag != HOME_TRAINING ){
		side = ( Sys->entry_flag & 1 ) ? 1 : 0 ;
		for( i = 0 ; i < 3 ; i ++ ) player_work[side].team_color[i] = Pl_color_set( side, i ) ;
	}
	for( j = 0 ; j < 2 ; j ++ ){
		w = &player_work[j] ;
		w->routine_0 = w->routine_1 = w->routine_2 = w->routine_3 = 0 ;
		w->rate_gy = w->rate_gx = w->rate_y = 0 ;
		for( i = 0 ; i < 3 ; i ++ ) w->team_order[i] = i ;
		w->team_order[i] = -1 ;
		w->team_no = 0 ;
		SelectWork.ratio_ratio[w->pl_id] = 0 ;
	}
	Work_chain_init( 5 ) ;
}

/* the select's work, the sides that choose and their fighters */
static void esel_init_sub( void )
{
	SEL_WORK *sw = &SelectWork ;
	int side ;
	PLAYER_WORK *w ;

	sw->end_ratio = Sys->fix_mode ;
	sw->keep_sanka_flag = 0 ;
	CS_Train_Work.key_cng_flag = 0 ;
	if( sw->freeDT == 1 || sw->freeDT == 5 ){
		Sys->sanka_flag = 3 ;
	} else if( sw->freeDT == 4 || sw->freeDT == 3 || sw->freeDT == 2 ){
		Sys->sanka_flag = Sys->cs_player_flag ;
		sw->end_ratio = 1 ;
#ifdef HOST_PORT
		if( sw->freeDT == 3 && host_tag ) sw->end_ratio = Sys->fix_mode ;	/* training with tag: whole teams */
#endif
	}
	sw->keep_sanka_flag |= Sys->sanka_flag ;
	stage_type = 0 ;
	player_work[0].vs_player = &player_work[1] ;
	player_work[1].vs_player = &player_work[0] ;
	player_work[0].pl_flag = 1 ;
	player_work[1].pl_flag = 2 ;
	player_work[0].pl_id = 0 ;
	player_work[1].pl_id = 1 ;
	if( SelectWork.freeDT == 4 ){
		player_work[0].sys_sw_buff = &Psw[0] ;
		player_work[1].sys_sw_buff = &Psw[1] ;
	}
	sw->sel_timer = 0xffff ;
	if( SelectWork.freeDT == 5 ) sw->sel_timer = 600 ;
	for( side = 0 ; side < 2 ; side ++ ){
		w = &player_work[side] ;
		if( ( Sys->sanka_flag & w->pl_flag ) || sw->freeDT == 3 ){
			esel_sanka_ini( w, side ) ;
			if( ( sw->keep_sanka_flag | Sys->entry_flag ) != 3 && sw->freeDT != 3 ) next_stage_set( &player_work[side] ) ;
		}
	}
	if( sw->freeDT == 0 && Sys->entry_flag ){
		if( Sys->entry_flag & 1 ) side = 0 ;
		else side = 1 ;
		player_work[side].rate_y = 6 ;
		player_work[side].routine_0 = 0 ;
		sw->pl_r_no[side] = 3 ;
		stage_type = Rnd() % 7 ;
	}
}

/* a side's fighter and cursor, before it chooses */
static void esel_sanka_ini( PLAYER_WORK *w, int side )
{
	SEL_WORK *sw = &SelectWork ;
	Sint16 i ;

	esel_crsini_set( side ) ;
	sw->rnd_pl_type[side] = 0 ;
	sw->ratio_ratio[side] = 0 ;
	sw->free_timer1[side] = 4 ;
	sw->sel_wait_flag[side] = 0 ;
	Sys->handicap[side] = 8 ;
	cursor_point[side][1] = 24 ;
	cursor_point[side][0] = 24 ;
	w->pl_id = side ;
	w->pl_flag = 1 << side ;
	w->routine_0 = w->routine_1 = w->routine_2 = w->routine_3 = 0 ;
	w->groove = 0 ;
	w->mode_tbl_type = 0 ;
	w->team_cnt = 0 ;
	w->snk_groove = 0 ;
	w->rate_gx = 0 ;
	w->rate_gy = 0 ;
	w->rate_y = 7 ;
	for( i = 0 ; i < 3 ; i ++ ){
		w->team_pl_type[i] = -1 ;
		w->team_ratio[i] = 3 ;
		w->team_ratio[i] = 1 ;
		w->team_color[i] = -1 ;
		w->team_order[i] = i ;
	}
	w->team_pl_type[i] = -1 ;
	w->team_order[i] = -1 ;
	w->pl_type = w->team_pl_type[0] = sw->now_sel_no[side] ;
	Sys->here_busy_flag = 0 ;
	Sys->slow_busy_flag = 0 ;
}

/* a side's cursor, on its character if it has one, else on its start or the nearest it may
   choose */
static void esel_crsini_set( Sint32 side )
{
	Uint32 mask[2] ;
	Sint8 pos[4] = { 1, 4, 7, 10 } ;
	Sint8 no ;
	Sint8 y, x ;
	Sint8 dy, dx ;
	int i ;

	if( Sys->start_char[side] >= 0 ){
		esel_crs_seek( side, Sys->start_char[side] ) ;
		return ;
	}
	y = SelectWork.cursor_pos[side][1] = pos[side * 2] ;
	x = SelectWork.cursor_pos[side][0] = pos[side * 2 + 1] ;
	no = sel_grid[y][x] ;
	SelectWork.now_sel_no[side] = no ;
	if( Sys->use_player[no / 32] & ( 1 << ( no % 32 ) ) ) return ;
	dy = dx = ( side == 0 ) ? 1 : -1 ;
	if( esel_crsini_sub( side, dy, dx ) ) return ;
	if( esel_crsini_sub( side, 1, -1 ) ) return ;
	if( !side ){
		mask[0] = Sys->use_player[0] & 0xffff ;
		mask[1] = Sys->use_player[1] & 0xb03b ;
	} else {
		mask[0] = Sys->use_player[0] & 0xffff0000 ;
		mask[1] = Sys->use_player[1] & 0x4fc4 ;
	}
	for( i = 0 ; i < 48 ; i ++ ){
		if( ( mask[i / 32] & ( 1 << ( i % 32 ) ) ) && esel_crs_seek( side, i ) ) return ;
	}
	for( i = 0 ; i < 48 ; i ++ ){
		if( ( Sys->use_player[i / 32] & ( 1 << ( i % 32 ) ) ) && esel_crs_seek( side, i ) ) return ;
	}
}

/* a side's cursor put on a character: 0 if the grid has it nowhere */
int esel_crs_seek( Sint8 side, Sint8 no )
{
	Sint8 y ;
	Sint8 x ;

	for( y = 0 ; y < 12 ; y ++ ){
		for( x = 0 ; x < 12 ; x ++ ){
			if( sel_grid[y][x] == no ){
				SelectWork.cursor_pos[side][1] = y ;
				SelectWork.cursor_pos[side][0] = x ;
				SelectWork.now_sel_no[side] = no ;
				return 1 ;
			}
		}
	}
	return 0 ;
}

/* a side's cursor moved a step at a time until it is on a character it may choose: 0 if it runs off
   the grid's characters first */
static int esel_crsini_sub( int side, Sint8 dy, Sint8 dx )
{
	Sint8 y ;
	Sint8 x ;
	Sint8 no ;
	int i ;

	y = SelectWork.cursor_pos[side][1] ;
	x = SelectWork.cursor_pos[side][0] ;
	for( i = 0 ; i < 12 ; i ++ ){
		y += dy ;
		x += dx ;
		no = sel_grid[y][x] ;
		if( no == SEL_DC_NONE ) return 0 ;
		if( Sys->use_player[no / 32] & ( 1 << ( no % 32 ) ) ){
			SelectWork.cursor_pos[side][1] = y ;
			SelectWork.cursor_pos[side][0] = x ;
			SelectWork.now_sel_no[side] = no ;
			return 1 ;
		}
	}
	return 0 ;
}

/* a side's step, by the select's type */
static void esel_pl_main( PLAYER_WORK *w )
{
	esel_type_jmp[SelectWork.freeDT][SelectWork.pl_r_no[w->pl_id]]( w ) ;
}
