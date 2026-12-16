/* The home game's screens after a versus match, with each side's wins and their rate, and after a
   replay, with each side's team: the menus to go on, save the replay, or leave. */
#include "dc.h"
#include "scr.h"
#include "player.h"

extern int joy_ok_ck_each( Sint8 id ) ;	/* the side pressed its decide button */
extern int joy_cancel_ck_each( Sint8 id ) ;	/* and its cancel button */
/* the replay saves: this module sees a byte result, where net_mdm.c sees an int */
extern Sint8 replay_save_move( void ) ;	/* the last match's replay saved: nonzero once done */
extern Sint8 replay_copy_move( void ) ;	/* the replay played saved again: nonzero once done */
extern void CS_SoftReset( int trans ) ;
extern void ToSelect( void ) ;	/* back to the title */
extern void ToFileSelect2( void ) ;	/* the replay mode's list, coming back here after */
extern Sint8 pl_name_code[][8] ;	/* each character's name, coded */
extern int sprintf( char *s, const char *format, ... ) ;
extern char end_str0[16], end_str1[16] ;	/* each side's line */
extern Sint8 end_cursor ;	/* the menu's choice */
extern Float end_step ;	/* the cursor's step down, a line at a time */

void VersusResult( void ) ;
void ReplayResult( void ) ;
static void dc15_model_set( void ) ;
static void dc15_model_set2( void ) ;
static void dc15_mv( PLAYER_WORK *w ) ;

#ifdef HOST_PORT
extern int vs_set_to, vs_set_wins[2], vs_set_winner ;	/* home_menu.c */
extern int vs_draft_main( void ) ;	/* surv.c: EX's cards */
extern int gr_versus( void ) ;
#endif

/* after a versus match: each side's wins and their rate, and continue, save the replay, or exit */
void VersusResult( void )
{
	Uint16 sw ;
	Sint8 side ;
	int games ;
	int rate ;

	sw = Psw[0].on | Psw[0].repeat | Psw[1].on | Psw[1].repeat ;
	switch( Sys->r_no_4 ){
	case 0 :
		Palette_Init() ;
		Texture_Init() ;
		Work_init_all() ;
		camera_init( 0 ) ;
		bg_set( 0 ) ;
		fog_init( 0 ) ;
		light_set( 0 ) ;
		scene_file_set( SCENE_PLAY_END ) ;
		scene_file_set( SCENE_COMMON ) ;
		Sys->r_no_4 ++ ;
		end_cursor = 0 ;
		end_step = -5.0f ;
		screen_fade_set( 0, 0, SCREEN_WIPE_IN_A ) ;
		sel_item00_set() ;
		dc15_model_set() ;
		bgm_load( BGM_MENU ) ;
		break ;
	case 1 :
		if( screen_fade_ck() ) break ;
		Sys->r_no_4 ++ ;
		break ;
	case 2 :
		if( joy_ok_ck_each( 0 ) || joy_ok_ck_each( 1 ) ){
#ifdef HOST_PORT
			if( end_cursor == 1 && gr_versus() ){	/* a replay would play without the cards */
				CpSnd_cm_sd_Req( 0x94, 8 ) ;
				break ;
			}
#endif
			Sys->r_no_4 ++ ;
			screen_fade_set( -1, 30, SCREEN_FADE_OUT ) ;
			CpSnd_cm_sd_Req( 0x92, 8 ) ;
			if( end_cursor != 1 ) sdStreamFadeOutN( 30 ) ;
		} else if( joy_cancel_ck_each( 0 ) || joy_cancel_ck_each( 1 ) ){
			if( end_cursor != 2 ) CpSnd_cm_sd_Req( 0x93, 8 ) ;
			end_cursor = 2 ;
		} else if( sw & 1 ){
			end_cursor -- ;
			if( end_cursor < 0 ) end_cursor = 2 ;
			CpSnd_cm_sd_Req( 0x90, 8 ) ;
		} else if( sw & 2 ){
			end_cursor ++ ;
			if( end_cursor > 2 ) end_cursor = 0 ;
			CpSnd_cm_sd_Req( 0x90, 8 ) ;
		}
		break ;
	case 3 :
		if( screen_fade_ck() ) break ;
		Sys->r_no_4 ++ ;
		break ;
	case 4 :
		switch( end_cursor ){
		case 0 :
#ifdef HOST_PORT
			if( vs_set_winner ){	/* the set is won: back to the mode menu */
				sdStreamStopN() ;
				Sys->game_status = PLAY_TEST ;
				Sys->r_no_0 = 3 ;
				Sys->r_no_1 = Sys->r_no_2 = Sys->r_no_3 = Sys->r_no_4 = Sys->r_no_5 = Sys->r_no_6 = Sys->r_no_7 = 0 ;
				return ;
			}
			if( vs_draft_main() ) return ;	/* EX: the loser's card before the select */
#endif
			ToSelect() ;
			break ;
		case 1 :
			side = Sys->cs_player_flag ;
			Sys->cs_player_flag = 3 ;
			if( replay_save_move() ){
				Sys->r_no_4 = 5 ;
				Sys->cs_player_flag = side ;
			} else {
				Sys->cs_player_flag = side ;
				return ;
			}
			break ;
		case 2 :
			sdStreamStopN() ;
			CS_SoftReset( 1 ) ;
			return ;
		default :
			break ;
		}
		break ;
	case 5 :
		Palette_Init() ;
		Texture_Init() ;
		Work_init_all() ;
		camera_init( 0 ) ;
		scene_file_set( SCENE_PLAY_END ) ;
		scene_file_set( SCENE_COMMON ) ;
		Sys->r_no_4 = 1 ;
		screen_fade_set( -1, 30, SCREEN_FADE_IN ) ;
		sel_item00_set() ;
		dc15_model_set() ;
		break ;
	}
#ifdef HOST_PORT
	if( vs_set_to ){
		char line[40] ;

		if( vs_set_winner ) sprintf( line, "PLAYER %d WINS THE SET  %d - %d", vs_set_winner, vs_set_wins[0], vs_set_wins[1] ) ;
		else sprintf( line, "FIRST TO %d   %d - %d", vs_set_to, vs_set_wins[0], vs_set_wins[1] ) ;
		GTrPrint( vs_set_winner ? 122 : 220, 444, 16, "%s", line ) ;
	}
#endif
	GTrPrint( 126, 192, 16, "TOTAL WIN" ) ;
	GTrPrint( 380, 192, 16, "TOTAL WIN" ) ;
	games = Sys->battle_cnt ;
	sprintf( end_str0, "%2d /  %2d", player_work[0].win_cnt, games ) ;
	sprintf( end_str1, "%2d /  %2d", player_work[1].win_cnt, games ) ;
	GTrPrint( 126, 216, 16, "%s", end_str0 ) ;
	GTrPrint( 380, 216, 16, "%s", end_str1 ) ;
	GTrPrint( 102, 256, 16, "WIN" ) ;
	GTrPrint( 356, 256, 16, "WIN" ) ;
	GTrPrint( 158, 256, 16, "RATE" ) ;
	GTrPrint( 412, 256, 16, "RATE" ) ;
	if( player_work[0].win_cnt ){
		rate = ( Float )player_work[0].win_cnt / games * 100.0f ;
		sprintf( end_str0, "%3d", rate ) ;
	} else {
		rate = 0 ;
		sprintf( end_str0, "%3d", rate ) ;
	}
	if( player_work[1].win_cnt ){
		/* the two rates make 100 when no game was drawn */
		if( player_work[0].win_cnt + player_work[1].win_cnt == Sys->battle_cnt ) sprintf( end_str1, "%3d", 100 - rate ) ;
		else {
			rate = ( Float )player_work[1].win_cnt / games * 100.0f ;
			sprintf( end_str1, "%3d", rate ) ;
		}
	} else sprintf( end_str1, "%3d", 0 ) ;
	GTrPrint( 230, 256, 16, "%s%%", end_str0 ) ;
	GTrPrint( 484, 256, 16, "%s%%", end_str1 ) ;
	GTrPrint( 266, 327, 16, "CONTINUE" ) ;
	GTrPrint( 240, 359, 16, "REPLAY" ) ;
	GTrPrint( 344, 359, 16, "SAVE" ) ;
	GTrPrint( 292, 391, 16, "EXIT" ) ;
	Work_move( 5 ) ;
	GameTransSet( scene_disp_e ) ;
}

/* after a replay: each side's team and handicap, and restart, save it again, the file list, or exit */
void ReplayResult( void )
{
	Uint16 side ;
	Uint16 sw ;
	int i ;

	side = Sys->cs_player_flag ;
	sw = 0 ;
	if( side & 1 ) sw |= Psw[0].on | Psw[0].repeat ;
	if( side & 2 ) sw |= Psw[1].on | Psw[1].repeat ;
	switch( Sys->r_no_4 ){
	case 0 :
		Palette_Init() ;
		Texture_Init() ;
		Work_init_all() ;
		camera_init( 0 ) ;
		bg_set( 0 ) ;
		fog_init( 0 ) ;
		light_set( 0 ) ;
		scene_file_set( SCENE_PLAY_END ) ;
		scene_file_set( SCENE_COMMON ) ;
		Sys->r_no_4 ++ ;
		end_cursor = 0 ;
		end_step = -3.8f ;
		screen_fade_set( 0, 0, SCREEN_WIPE_IN_A ) ;
		sel_item00_set() ;
		dc15_model_set2() ;
		bgm_load( BGM_MENU ) ;
		break ;
	case 1 :
		if( screen_fade_ck() ) break ;
		Sys->r_no_4 ++ ;
		break ;
	case 2 :
		if( side & 1 && joy_ok_ck_each( 0 ) || side & 2 && joy_ok_ck_each( 1 ) ){
			Sys->r_no_4 ++ ;
			screen_fade_set( -1, 30, SCREEN_FADE_OUT ) ;
			CpSnd_cm_sd_Req( 0x92, 8 ) ;
			if( end_cursor != 1 && end_cursor != 2 ) sdStreamFadeOutN( 30 ) ;
		} else if( side & 1 && joy_cancel_ck_each( 0 ) || side & 2 && joy_cancel_ck_each( 1 ) ){
			if( end_cursor != 3 ) CpSnd_cm_sd_Req( 0x93, 8 ) ;
			end_cursor = 3 ;
		} else if( sw & 1 ){
			end_cursor -- ;
			if( end_cursor < 0 ) end_cursor = 3 ;
			CpSnd_cm_sd_Req( 0x90, 8 ) ;
		} else if( sw & 2 ){
			end_cursor ++ ;
			if( end_cursor > 3 ) end_cursor = 0 ;
			CpSnd_cm_sd_Req( 0x90, 8 ) ;
		}
		break ;
	case 3 :
		if( screen_fade_ck() ) break ;
		Sys->r_no_4 ++ ;
		break ;
	case 4 :
		switch( end_cursor ){
		case 0 :
			ToSelect() ;
			break ;
		case 1 :
			if( replay_copy_move() ) Sys->r_no_4 = 5 ;
			else return ;
			break ;
		case 2 :
			ToFileSelect2() ;
			break ;
		case 3 :
			sdStreamStopN() ;
			CS_SoftReset( 1 ) ;
			return ;
		default :
			break ;
		}
		break ;
	case 5 :
		Palette_Init() ;
		Texture_Init() ;
		Work_init_all() ;
		camera_init( 0 ) ;
		scene_file_set( SCENE_PLAY_END ) ;
		scene_file_set( SCENE_COMMON ) ;
		Sys->r_no_4 = 1 ;
		screen_fade_set( -1, 30, SCREEN_FADE_IN ) ;
		sel_item00_set() ;
		dc15_model_set2() ;
		break ;
	}
	if( ReplayWork.entry_flag & 1 ) GTrPrint( 118, 184, 16, "HUMAN" ) ;
	else GTrPrint( 118, 184, 16, "CPU" ) ;
	for( i = 0 ; i < ReplayWork.info.pl_num[0] ; i ++ ){
		no2code( pl_name_code[( Uint8 )ReplayWork.info.pl_type[0][i]], end_str0 ) ;
		GTrPrint( 118, i * 16 + 208, 16, "%s", end_str0 ) ;
	}
	sprintf( end_str0, "HANDICAP %2d", ReplayWork.handicap[0] - 8 ) ;
	GTrPrint( 118, 264, 16, "%s", end_str0 ) ;
	if( ReplayWork.entry_flag & 2 ) GTrPrint( 372, 184, 16, "HUMAN" ) ;
	else GTrPrint( 372, 184, 16, "CPU" ) ;
	for( i = 0 ; i < ReplayWork.info.pl_num[1] ; i ++ ){
		no2code( pl_name_code[( Uint8 )ReplayWork.info.pl_type[1][i]], end_str1 ) ;
		GTrPrint( 372, i * 16 + 208, 16, "%s", end_str1 ) ;
	}
	sprintf( end_str1, "HANDICAP %2d", ReplayWork.handicap[1] - 8 ) ;
	GTrPrint( 372, 264, 16, "%s", end_str1 ) ;
	GTrPrint( 272, 327, 16, "RESTART" ) ;
	GTrPrint( 224, 351, 16, "REPLAY" ) ;
	GTrPrint( 328, 351, 16, "RESAVE" ) ;
	GTrPrint( 240, 375, 16, "FILE SELECT" ) ;
	GTrPrint( 292, 399, 16, "EXIT" ) ;
	Work_move( 5 ) ;
	GameTransSet( scene_disp_e ) ;
}

/* the versus end's pieces: the three menu models, the cursor, and each side's mark */
static void dc15_model_set( void )
{
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < 3 ; i ++ ){
		if( !( w = Pull_work( NULL, 5, 0 ) ) ) return ;
		w->jmp_addr = dc15_mv ;
		MENU_WK( w )->no = i ;
		MENU_WK( w )->type = 0 ;
	}
	if( !( w = Pull_work( NULL, 5, 0 ) ) ) return ;
	w->jmp_addr = dc15_mv ;
	MENU_WK( w )->type = 1 ;
	if( !( w = Pull_work( NULL, 5, 0 ) ) ) return ;
	w->jmp_addr = dc15_mv ;
	MENU_WK( w )->type = 2 ;
	MENU_WK( w )->no = 0 ;
	if( Sys->win_player == -1 ) MENU_WK( w )->item = -1 ;
	else if( Sys->win_player == 0 ) MENU_WK( w )->item = 0 ;
	else MENU_WK( w )->item = 1 ;
	if( !( w = Pull_work( NULL, 5, 0 ) ) ) return ;
	w->jmp_addr = dc15_mv ;
	MENU_WK( w )->type = 2 ;
	MENU_WK( w )->no = 1 ;
	if( Sys->win_player == -1 ) MENU_WK( w )->item = -1 ;
	else if( Sys->win_player == 1 ) MENU_WK( w )->item = 0 ;
	else MENU_WK( w )->item = 1 ;
}

/* the replay end's pieces: its menu models, the cursor, and each side's mark */
static void dc15_model_set2( void )
{
	PLAYER_WORK *w ;
	int i ;

	if( !( w = Pull_work( NULL, 5, 0 ) ) ) return ;
	w->jmp_addr = dc15_mv ;
	MENU_WK( w )->no = 6 ;
	MENU_WK( w )->type = 0 ;
	for( i = 1 ; i < 3 ; i ++ ){
		if( !( w = Pull_work( NULL, 5, 0 ) ) ) return ;
		w->jmp_addr = dc15_mv ;
		MENU_WK( w )->no = i ;
		MENU_WK( w )->type = 0 ;
	}
	if( !( w = Pull_work( NULL, 5, 0 ) ) ) return ;
	w->jmp_addr = dc15_mv ;
	MENU_WK( w )->type = 1 ;
	if( !( w = Pull_work( NULL, 5, 0 ) ) ) return ;
	w->jmp_addr = dc15_mv ;
	MENU_WK( w )->type = 2 ;
	MENU_WK( w )->no = 0 ;
	if( ReplayWork.info.winner == -1 ) MENU_WK( w )->item = -1 ;
	else if( ReplayWork.info.winner == 0 ) MENU_WK( w )->item = 0 ;
	else MENU_WK( w )->item = 1 ;
	if( !( w = Pull_work( NULL, 5, 0 ) ) ) return ;
	w->jmp_addr = dc15_mv ;
	MENU_WK( w )->type = 2 ;
	MENU_WK( w )->no = 1 ;
	if( ReplayWork.info.winner == -1 ) MENU_WK( w )->item = -1 ;
	else if( ReplayWork.info.winner == 1 ) MENU_WK( w )->item = 0 ;
	else MENU_WK( w )->item = 1 ;
}

/* a piece of the screens after a match: type 0 a menu model, 1 the cursor, 2 a side's win, loss or draw */
static void dc15_mv( PLAYER_WORK *w )
{
	/* the marks' colours: a win, a loss and a draw */
	static NLCOLOR end_col_tbl[3] = {
		{ 0.0f, 1.0f, 0.15f, 0.0f },
		{ 0.0f, 0.0f, 0.5f, 1.0f },
		{ 0.0f, 0.75f, 0.15f, 1.0f },
	} ;

	switch( MENU_WK( w )->type ){
	case 0 :
		if( w->routine_0 ) break ;
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		w->obj_no = MENU_WK( w )->no ;
		w->obj = scene_head->obj[MENU_WK( w )->no] ;
		if( MENU_WK( w )->no != 1 ) break ;
		w->draw_type |= OBJ_POS | OBJ_TRNSL | OBJ_FADE ;
		w->pos.z = -100.0f ;
		w->col.a = 0.7f ;
		w->col.r = 0.149f ;
		w->col.g = 0.066f ;
		w->col.b = 0.0f ;
		break ;
	case 1 :
		if( !w->routine_0 ){
			w->routine_0 ++ ;
			w->in_screen = 1 ;
			w->draw_type |= OBJ_POS | OBJ_TRNSL | OBJ_FADE ;
			MENU_WK( w )->item = end_cursor ;
			w->pos.z = -50.0f ;
			w->obj_no = 3 ;
			w->obj = scene_head->obj[3] ;
		}
		if( w->routine_0 == 1 ){
			w->routine_0 = 2 ;
			w->timer0 = 30 ;
			w->col.a = 1.0f ;
			w->col.r = 0.95f ;
			w->col.g = 0.1f ;
			w->col.b = 0.0f ;
			w->spd.x = w->col.r / w->timer0 ;
			w->spd.y = w->col.g / w->timer0 ;
			w->spd.z = w->col.a / w->timer0 ;
		} else if( w->routine_0 == 2 ){
			/* it fades out and back in */
			w->col.a -= w->spd.z ;
			if( -- w->timer0 <= 0 ){
				w->timer0 = 30 ;
				w->spd.x = -w->spd.x ;
				w->spd.y = -w->spd.y ;
				w->spd.z = -w->spd.z ;
			}
		}
		if( end_cursor != MENU_WK( w )->item ){
			MENU_WK( w )->item = end_cursor ;
			w->routine_0 = 1 ;
			w->pos.y = end_cursor * end_step ;
		}
		else w->pos.y = end_cursor * end_step ;
		break ;
	case 2 :
		if( w->routine_0 ) break ;
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		w->draw_type |= OBJ_POS | OBJ_FADE ;
		if( MENU_WK( w )->item == -1 ){
			w->obj_no = 7 ;
			w->obj = scene_head->obj[7] ;
			w->col = end_col_tbl[2] ;
		} else {
			w->obj_no = MENU_WK( w )->item + 4 ;
			w->obj = scene_head->obj[MENU_WK( w )->item + 4] ;
			w->col = end_col_tbl[MENU_WK( w )->item] ;
		}
		w->pos.x = MENU_WK( w )->no * 40 ;
		break ;
	}
}
