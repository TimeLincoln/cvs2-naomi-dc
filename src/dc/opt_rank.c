/* The options' ranking page: a groove's ranking chosen from the Capcom, SNK and EX grooves and
   shown, or the rankings cleared; its works, run by his_mode_move. */
#include "dc.h"
#include "scr.h"
#include "player.h"
#include "key.h"
#include "font.h"

extern char *strcpy( char *s1, const char *s2 ) ;
extern unsigned long strlen( const char *s ) ;
extern void host_rank_caption( int table, Float y ) ;	/* surv.c */

void history_option_move( void ) ;
static void his_mode_move( PLAYER_WORK *w ) ;
static void his_model_000( PLAYER_WORK *w ) ;
static void his_model_001( PLAYER_WORK *w ) ;
static void his_model_002( PLAYER_WORK *w ) ;
static void his_model_003( PLAYER_WORK *w ) ;
static void his_model_004_sub( PLAYER_WORK *w ) ;
static void his_model_004( PLAYER_WORK *w ) ;
static void his_model_005_sub( PLAYER_WORK *w ) ;
static void his_model_005( PLAYER_WORK *w ) ;
static void his_model_006( PLAYER_WORK *w ) ;
static void his_model_007( PLAYER_WORK *w ) ;
static void history_op_set00( void ) ;
static void history_op_set01( void ) ;
static void history_op_set02( void ) ;

/* the third choice's tables in the order the team types go in every menu (ratio, 3 on 3, single, ratio tag, 3 on 3 tag),
   each its endless table then its all one: by the numbers cnt_4 holds (0 and 1 are the single matches') */
static const Sint8 rank_order[10] = { 2, 6, 4, 8, 0, 1, 3, 7, 5, 9 } ;

/* the choice a step on from the one at cnt_4: 1 on, -1 back */
static int rank_step( int cur, int d )
{
	int i ;

	for( i = 0 ; i < 10 && rank_order[i] != cur ; i ++ ) ;
	return rank_order[( i + d + 10 ) % 10] ;
}

Sint16 op_free ;	/* the SNK groove chosen (the Capcom one is Sys->cnt_1, the EX one Sys->cnt_4) */
static Sint8 opt_rank_lr ;	/* the arrow pressed this frame: 1 left, 2 right */

void history_option_move( void )
{
	Uint16 sw ;

	switch( Sys->r_no_6 ){
	case 0:
		Sys->r_no_6 ++ ;
		cs_option_init_sub() ;
		nfInit( 0 ) ;
		scene_file_set( SCENE_OPT_RANK ) ;
		scene_file_set( SCENE_COMMON ) ;
		op_free = 0 ;
		Sys->cnt_1 = 0 ;
		Sys->cnt_4 = rank_order[0] ;
		break ;
	case 1:
		if( LoadBusyCheck() ) return ;
		Sys->r_no_6 ++ ;
		sel_item00_set() ;
	case 2:
		Sys->r_no_6 ++ ;
		option_set_common_sub() ;
		Sys->cnt_0 = 20 ;
		Sys->cnt_3 = 0 ;
		Sys->cnt_1 = Sys->cnt_1 % 3 ;
		Sys->cnt_4 = Sys->cnt_4 % 10 ;
		op_free = op_free % 3 ;
		history_op_set00() ;
		screen_fade_set( -1, Sys->cnt_0, SCREEN_FADE_IN ) ;
		break ;
	case 3:
		Sys->cnt_0 -- ;
		if( Sys->cnt_0 > 0 ) break ;
		Sys->r_no_6 ++ ;
		break ;
	case 4:
		if( Sys->cnt_4 >= 2 ) host_rank_caption( Sys->cnt_4 - 2, 420.0f ) ;
		if( shot_ok_ck() ){
			switch( Sys->cnt_2 ){
			case 4:
				Sys->r_no_6 = 10 ;
				return ;
				break ;
			case 3:
				Sys->cnt_5 = 1 ;
				history_op_set01() ;
				Sys->cnt_0 = 0 ;
				Sys->r_no_6 = 8 ;
				return ;
				break ;
			default:
				Sys->cnt_0 = 20 ;
				screen_fade_set( -1, Sys->cnt_0, SCREEN_FADE_OUT ) ;
				Sys->r_no_6 = 5 ;
				his_rank_init() ;
			}
			break ;
		}
		if( !Sys->cnt_0 ){
			if( shot_ng_ck_no_snd() ){
				if( Sys->cnt_2 == 4 ) return ;
				Sys->cnt_0 = 8 ;
				Sys->cnt_2 = 4 ;
				cs_snd_can( 0 ) ;
			} else {
				sw = op_swdata() ;
				if( sw & ( KEY_UP | KEY_DOWN ) ){
					Sys->cnt_0 = 8 ;
					cs_snd_cur( 0 ) ;
					if( sw & KEY_UP ) Sys->cnt_2 -- ;
					if( sw & KEY_DOWN ) Sys->cnt_2 ++ ;
					Sys->cnt_2 = ( Sys->cnt_2 + 5 ) % 5 ;
				} else if( sw & ( KEY_LEFT | KEY_RIGHT ) ){
					switch( Sys->cnt_2 ){
					case 0:
						cs_snd_cur2( 0 ) ;
						if( sw & KEY_LEFT ){
							Sys->cnt_1 ++ ;
							opt_rank_lr = 1 ;
						}
						if( sw & KEY_RIGHT ){
							Sys->cnt_1 -- ;
							opt_rank_lr = 2 ;
						}
						Sys->cnt_1 = ( Sys->cnt_1 + 3 ) % 3 ;
						break ;
					case 2:
						cs_snd_cur2( 0 ) ;
						if( sw & KEY_LEFT ){
							Sys->cnt_4 = rank_step( Sys->cnt_4 % 10, -1 ) ;
							opt_rank_lr = 1 ;
						}
						if( sw & KEY_RIGHT ){
							Sys->cnt_4 = rank_step( Sys->cnt_4 % 10, 1 ) ;
							opt_rank_lr = 2 ;
						}
						break ;
					case 1:
						cs_snd_cur2( 0 ) ;
						if( sw & KEY_LEFT ){
							op_free ++ ;
							opt_rank_lr = 1 ;
						}
						if( sw & KEY_RIGHT ){
							op_free -- ;
							opt_rank_lr = 2 ;
						}
						op_free = ( op_free + 3 ) % 3 ;
						break ;
					}
				} else opt_rank_lr = 0 ;
			}
		} else Sys->cnt_0 -- ;
		break ;
	case 5:
		Sys->cnt_0 -- ;
		if( Sys->cnt_0 >= 0 ) return ;
		Sys->r_no_6 ++ ;
		Sys->cnt_0 = 20 ;
		screen_fade_set( -1, Sys->cnt_0, SCREEN_FADE_IN ) ;
		his_rank_move() ;
		Sys->cnt_3 = 1 ;
		break ;
	case 6:
		Sys->r_no_6 ++ ;
		Sys->cnt_3 = 0 ;
		history_op_set02() ;
	case 7:
		Sys->cnt_0 -- ;
		his_rank_move() ;
		if( Sys->cnt_0 > 0 ) break ;
		Sys->r_no_6 ++ ;
	case 8:
		switch( Sys->cnt_2 ){
		case 0:
		case 1:
		case 2:
			his_rank_move() ;
			if( shot_ng_ck() ){
				cs_snd_can( 0 ) ;
				Sys->r_no_6 = 9 ;
				Sys->cnt_0 = 20 ;
				screen_fade_set( -1, Sys->cnt_0, SCREEN_FADE_OUT ) ;
			}
			break ;
		case 3:
			if( shot_ng_ck() ) Sys->r_no_6 = 4 ;
			else if( shot_ok_ck() ){
				if( !Sys->cnt_5 ){
					Rank_work_init() ;
					op_his_clear = 1 ;
				}
				Sys->r_no_6 = 4 ;
			} else {
				sw = op_swdata() ;
				if( sw & ( KEY_LEFT | KEY_RIGHT ) ){
					cs_snd_cur2( 0 ) ;
					if( sw & KEY_LEFT ) Sys->cnt_5 -- ;
					if( sw & KEY_RIGHT ) Sys->cnt_5 ++ ;
					Sys->cnt_5 &= 1 ;
				}
			}
			break ;
		}
		break ;
	case 9:
		Sys->cnt_0 -- ;
		if( Sys->cnt_0 < 0 ){
			Sys->cnt_3 = 1 ;
			Sys->r_no_6 = 2 ;
		}
		his_rank_move() ;
		break ;
	case 10:
		Sys->r_no_6 ++ ;
		Sys->cnt_0 = 21 ;
		screen_fade_set( -1, 20, SCREEN_FADE_OUT ) ;
		break ;
	case 11:
		Sys->cnt_0 -- ;
		if( Sys->cnt_0 > 0 ) break ;
		option_menu_return() ;
		break ;
	}
}

static void his_mode_move( PLAYER_WORK *w )
{
	static void ( *opt_rank_obj_jmp[] )( PLAYER_WORK *w ) = {
		his_model_000, his_model_001, his_model_002, his_model_003, his_model_004, his_model_005,
		his_model_006, his_model_007,
	} ;

	opt_rank_obj_jmp[MENU_WK( w )->type]( w ) ;
}

/* the panels */
static void his_model_000( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 1 ;
	case 1:
		op_dead_check( w ) ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* the cursor: it moves to its row after six frames */
static void his_model_001( PLAYER_WORK *w )
{
	static Float pos_y[5] = { 0.0f, -130.0f, -260.0f, -390.0f, -875.0f } ;

	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		MENU_WK( w )->no = Sys->cnt_2 ;
		w->pos.y = pos_y[Sys->cnt_2] ;
	case 1:
		if( op_dead_check( w ) ) break ;
		if( MENU_WK( w )->no == Sys->cnt_2 ) break ;
		w->routine_0 ++ ;
		w->timer0 = 6 ;
		MENU_WK( w )->no = Sys->cnt_2 ;
		break ;
	case 2:
		if( op_dead_check( w ) ) break ;
		w->timer0 -- ;
		if( w->timer0 > 0 ) break ;
		w->routine_0 = 1 ;
		w->pos.y = pos_y[Sys->cnt_2] ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* the cursor's mark: it turns in to its row, then spins there */
static void his_model_002( PLAYER_WORK *w )
{
	static Float pos_y[5] = { 365.0f, 245.0f, 122.0f, 0.0f, -456.0f } ;

	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		w->draw_type |= OBJ_ROT_X | OBJ_ROT_Y ;
		w->rot.x = 360.0f ;
		w->rot.y = 360.0f ;
		w->timer0 = 10 ;
		w->acc.x = w->rot.x / w->timer0 ;
		w->acc.y = w->rot.y / w->timer0 ;
		w->pos.x = 50.0f ;
		w->pos.y = 30.0f ;
		w->pos.z = 150.0f ;
		w->spd.x = -730.0f ;
		w->spd.y = pos_y[Sys->cnt_2] ;
		w->spd.z = -880.0f ;
		w->spd.x = ( w->spd.x - w->pos.x ) / w->timer0 ;
		w->spd.y = ( w->spd.y - w->pos.y ) / w->timer0 ;
		w->spd.z = ( w->spd.z - w->pos.z ) / w->timer0 ;
	case 1:
		if( op_dead_check( w ) ) break ;
		w->timer0 -- ;
		if( w->timer0 <= 0 ){
			w->routine_0 ++ ;
			w->rot.x = w->rot.y = 0.0f ;
			w->timer1 = 0 ;
			w->pos.x = -730.0f ;
			w->pos.z = -880.0f ;
		} else {
			w->rot.x = w->rot.x - w->acc.x ;
			w->rot.y = w->rot.y - w->acc.y ;
			w->pos.x = w->pos.x + w->spd.x ;
			w->pos.y = w->pos.y + w->spd.y ;
			w->pos.z = w->pos.z + w->spd.z ;
		}
		break ;
	case 2:
		if( op_dead_check( w ) ) break ;
		w->timer1 += 4 ;
		if( w->timer1 > 360 ) w->timer1 = 0 ;
		w->rot.x = w->timer1 * 2 ;
		w->rot.y = w->timer1 ;
		w->pos.y = pos_y[Sys->cnt_2] ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* a row's name, lit while the cursor is on it */
static void his_model_003( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		MENU_WK( w )->no = Sys->cnt_2 ;
		if( MENU_WK( w )->item == Sys->cnt_2 ) w->col = op_argb_tbl[7] ;
		else w->col = op_argb_tbl[5] ;
	case 1:
		if( op_dead_check( w ) ) break ;
		if( MENU_WK( w )->no == Sys->cnt_2 ) break ;
		w->routine_0 ++ ;
		w->timer0 = 6 ;
		MENU_WK( w )->no = Sys->cnt_2 ;
		break ;
	case 2:
		if( op_dead_check( w ) ) break ;
		w->timer0 -- ;
		if( w->timer0 > 0 ) break ;
		w->routine_0 = 1 ;
		if( MENU_WK( w )->item == Sys->cnt_2 ) w->col = op_argb_tbl[7] ;
		else w->col = op_argb_tbl[5] ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* a row's groove: its name's model and colour */
static void his_model_004_sub( PLAYER_WORK *w )
{
	if( MENU_WK( w )->item == Sys->cnt_2 ) w->col = op_argb_tbl[6] ;
	else w->col = op_argb_tbl[8] ;
	switch( MENU_WK( w )->item ){
	case 0:
		w->obj_no = w->rate_x + Sys->cnt_1 ;
		w->obj = scene_head->obj[Sys->cnt_1 + w->rate_x] ;
		break ;
	case 1:
		w->obj_no = w->rate_x + op_free ;
		w->obj = scene_head->obj[w->rate_x + op_free] ;
		break ;
	case 2:
		/* a third choice, the ratio match's: the first rows' RATIO MATCH label (model 13) */
		w->in_screen = Sys->cnt_4 < 2 ;	/* a team run's is named in words */
		w->obj_no = Sys->cnt_4 >= 2 ? 13 : w->rate_x + Sys->cnt_4 ;
		w->obj = scene_head->obj[w->obj_no] ;
		break ;
	}
}

/* a row's groove */
static void his_model_004( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		MENU_WK( w )->sub = Sys->cnt_2 ;
		w->routine_1 = 0 ;
		w->pos.y = MENU_WK( w )->no * -130 ;
	case 1:
		if( op_dead_check( w ) ) break ;
		if( MENU_WK( w )->sub != ( Uint8 )Sys->cnt_2 ){
			w->routine_0 ++ ;
			w->timer0 = 6 ;
			MENU_WK( w )->sub = Sys->cnt_2 ;
			break ;
		}
		his_model_004_sub( w ) ;
		break ;
	case 2:
		if( op_dead_check( w ) ) break ;
		w->timer0 -- ;
		if( w->timer0 > 0 ) break ;
		w->routine_0 = 1 ;
		w->routine_1 = 0 ;
		his_model_004_sub( w ) ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* a row's arrow (item: left or right): shown on the cursor's row, lit for six frames as its key
   is pressed */
static void his_model_005_sub( PLAYER_WORK *w )
{
	if( Sys->cnt_2 == MENU_WK( w )->no ){
		w->in_screen = 1 ;
		switch( opt_rank_lr ){
		case 1:
			if( MENU_WK( w )->item == 0 ) w->timer0 = 6 ;
			break ;
		case 2:
			if( MENU_WK( w )->item != 0 ) w->timer0 = 6 ;
			break ;
		}
		if( w->timer0 ){
			w->timer0 -- ;
			w->col = op_argb_tbl[6] ;
		} else w->col = op_argb_tbl[10] ;
	} else {
		w->in_screen = 0 ;
		w->timer0 = 0 ;
		w->col = op_argb_tbl[5] ;
	}
}

/* a row's arrow */
static void his_model_005( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 0 ;
		w->timer0 = 0 ;
		MENU_WK( w )->sub = Sys->cnt_2 ;
	case 1:
		if( op_dead_check( w ) ) break ;
		if( ( Sint8 )MENU_WK( w )->sub != Sys->cnt_2 ){
			w->routine_0 ++ ;
			w->timer0 = 6 ;
			MENU_WK( w )->sub = Sys->cnt_2 ;
			break ;
		}
		his_model_005_sub( w ) ;
		break ;
	case 2:
		if( op_dead_check( w ) ) break ;
		w->timer0 -- ;
		if( w->timer0 > 0 ) break ;
		w->routine_0 = 1 ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* the question whether to clear the rankings, with its yes and no */
static void his_model_006( PLAYER_WORK *w )
{
	static char *clr_str[1] = { "\x82g\x82h\x82r\x82s\x82n\x82q\x82x\x82\xf0\x83N\x83\x8a\x83" "A\x82\xb5\x82\xdc\x82\xb7\x82\xa9\x81H" } ;
	char str[80] ;
	char **msg ;

	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 1 ;
	case 1:
		if( Sys->r_no_6 != 8 ){
			w->routine_0 = 99 ;
			w->in_screen = 0 ;
		} else {
			font_col_set( FONT_WHITE ) ;
			msg = clr_str ;
			strcpy( str, msg[0] ) ;
			gfDisp_yu( 320 - ( int )strlen( str ) / 2 * 10, 320.0f, FONT_WHITE, str ) ;
			yes_no_disp_yu( Sys->cnt_5, 350 ) ;
		}
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* the ranking's arrows (unk_00: up or down): the ones that slide as their key is held (item set)
   and the ones shown while the ranking can scroll that way */
static void his_model_007( PLAYER_WORK *w )
{
	Uint16 sw ;

	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		w->routine_1 = 0 ;
		w->spd = w->pos ;
	case 1:
		if( MENU_WK( w )->item ){
			if( Sys->cs_player_flag & 1 ) sw = Psw[0].new ;
			else sw = Psw[1].new ;
			if( ( ( sw & KEY_UP && MENU_WK( w )->no == 0 ) || ( sw & KEY_DOWN && MENU_WK( w )->no == 1 ) )
			 && hr_scr_ok_check( MENU_WK( w )->no ) ) w->routine_3 = 0 ;
			else w->routine_3 = 1 ;
			arrow_flash_move( w, MENU_WK( w )->no ) ;
		} else w->in_screen = hr_scr_ok_check( MENU_WK( w )->no ) ;
		op_dead_check( w ) ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

static void history_op_set00( void )
{
	/* the model, the kind and the colour */
	static struct {
		Sint32	model;
		Sint8	kind;
		Sint8	col;
	} rank_tbl[2] = { { 1, 2, 2 }, { 0, 1, 1 } } ;
	/* the rows' names: the model and the row */
	static struct {
		Sint32	model;
		Sint8	no;
	} rank_name_tbl[5] = { { 5, 0 }, { 30, 1 }, { 6, 2 }, { 7, 3 }, { 8, 4 } } ;
	/* the rows' grooves: the first model and the row */
	static struct {
		Sint32	model;
		Sint8	no;
	} rank_val_tbl[3] = { { 13, 0 }, { 13, 1 }, { 9, 2 } } ;
	PLAYER_WORK *w ;
	int i, j ;

	for( i = 0 ; i < sizeof( rank_tbl ) / sizeof( rank_tbl[0] ) ; i ++ ){
		if( ( w = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
		w->jmp_addr = his_mode_move ;
		w->draw_type = OBJ_POS ;
		w->in_screen = 0 ;
		w->rate_x = rank_tbl[i].model ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		MENU_WK( w )->type = rank_tbl[i].kind ;
		w->pos = op_p3_tbl[0] ;
		w->rot = op_p3_tbl[1] ;
		w->col = op_argb_tbl[rank_tbl[i].col] ;
		if( w->col.r != 1.0f || w->col.g != 1.0f || w->col.b != 1.0f ) w->draw_type |= OBJ_FADE ;
		if( w->col.a != 1.0f ) w->draw_type |= OBJ_TRNSL ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
		MENU_WK( w )->item = 0 ;
	}
	for( i = 0 ; i < sizeof( rank_name_tbl ) / sizeof( rank_name_tbl[0] ) ; i ++ ){
		if( ( w = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
		w->jmp_addr = his_mode_move ;
		w->draw_type = OBJ_POS | OBJ_FADE ;
		w->in_screen = 0 ;
		w->rate_x = rank_name_tbl[i].model ;
		MENU_WK( w )->item = rank_name_tbl[i].no ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		MENU_WK( w )->type = 3 ;
		w->pos = op_p3_tbl[0] ;
		w->rot = op_p3_tbl[1] ;
		if( MENU_WK( w )->item == Sys->cnt_2 ) w->col = op_argb_tbl[7] ;
		else w->col = op_argb_tbl[5] ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
	}
	for( i = 0 ; i < sizeof( rank_val_tbl ) / sizeof( rank_val_tbl[0] ) ; i ++ ){
		if( ( w = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
		w->jmp_addr = his_mode_move ;
		w->draw_type = OBJ_POS | OBJ_FADE ;
		w->in_screen = 0 ;
		w->rate_x = rank_val_tbl[i].model ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		MENU_WK( w )->item = rank_val_tbl[i].no ;
		MENU_WK( w )->type = 4 ;
		MENU_WK( w )->no = i ;
		w->pos = op_p3_tbl[0] ;
		w->rot = op_p3_tbl[1] ;
		if( MENU_WK( w )->item == Sys->cnt_2 ) w->col = op_argb_tbl[7] ;
		else w->col = op_argb_tbl[5] ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
	}
	for( i = 0 ; i < 3 ; i ++ ){
		for( j = 0 ; j < 2 ; j ++ ){
			if( ( w = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
			w->jmp_addr = his_mode_move ;
			w->draw_type = OBJ_POS | OBJ_FADE ;
			w->in_screen = 0 ;
			w->rate_x = j + 16 ;
			w->obj_no = w->rate_x ;
			w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
			MENU_WK( w )->type = 5 ;
			MENU_WK( w )->no = i ;
			MENU_WK( w )->item = j ;
			w->pos = op_p3_tbl[0] ;
			w->pos.y = i * -130 ;
			w->rot = op_p3_tbl[1] ;
			w->col = op_argb_tbl[7] ;
		}
	}
	option_bg_set( 12 ) ;
}

/* the question whether to clear the rankings */
static void history_op_set01( void )
{
	PLAYER_WORK *w ;

	if( ( w = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
	w->jmp_addr = his_mode_move ;
	w->draw_type = OBJ_POS ;
	w->in_screen = 0 ;
	w->rate_x = 11 ;
	w->obj_no = w->rate_x ;
	w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
	MENU_WK( w )->type = 6 ;
	w->pos = op_p3_tbl[0] ;
	w->rot = op_p3_tbl[1] ;
	w->col = op_argb_tbl[0] ;
	w->timer0 = 0 ;
	w->timer1 = 0 ;
	MENU_WK( w )->item = 0 ;
}

/* the ranking shown: its arrows, its five rows' panels, its frame and the groove's name */
static void history_op_set02( void )
{
	static Float pos_y[5] = { 350.0f, 160.0f, -30.0f, -220.0f, -410.0f } ;
	PLAYER_WORK *w ;
	Sint32 i, j ;

	for( i = 0 ; i < 2 ; i ++ ){
		for( j = 0 ; j < 2 ; j ++ ){
			if( ( w = Pull_work( NULL, 3, 1 ) ) == NULL ) return ;
			w->jmp_addr = his_mode_move ;
			w->draw_type = OBJ_POS ;
			w->in_screen = 0 ;
			w->rate_x = j + 24 ;
			w->obj_no = w->rate_x ;
			w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
			MENU_WK( w )->type = 7 ;
			MENU_WK( w )->no = j ;
			w->pos.x = 5.0f ;
			if( j & 1 ) w->pos.y = 57.0f ;
			else w->pos.y = 50.0f ;
			MENU_WK( w )->item = i ;
			if( MENU_WK( w )->item ) w->pos.z = 0.01f ;
			else w->pos.z = 0.0f ;
			w->rot = op_p3_tbl[1] ;
			w->col = op_argb_tbl[0] ;
		}
	}
	for( i = 0 ; i < 5 ; i ++ ){
		if( ( w = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
		w->jmp_addr = his_mode_move ;
		w->draw_type = OBJ_POS | OBJ_TRNSL | OBJ_FADE ;
		w->in_screen = 0 ;
		w->rate_x = 29 ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		MENU_WK( w )->type = 0 ;
		w->pos.x = 0.0f ;
		w->pos.y = pos_y[i] ;
		w->pos.z = -930.0f ;
		w->rot = op_p3_tbl[1] ;
		w->col = op_argb_tbl[3] ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
		MENU_WK( w )->item = 0 ;
	}
	if( ( w = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
	w->jmp_addr = his_mode_move ;
	w->draw_type = OBJ_POS | OBJ_FADE ;
	w->in_screen = 0 ;
	w->rate_x = 3 ;
	w->obj_no = w->rate_x ;
	w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
	MENU_WK( w )->type = 0 ;
	w->pos = op_p3_tbl[0] ;
	w->rot = op_p3_tbl[1] ;
	w->col = op_argb_tbl[4] ;
	if( ( w = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
	w->jmp_addr = his_mode_move ;
	w->draw_type = OBJ_POS ;
	w->in_screen = 0 ;
	{ w->rate_x = 4 ; }	/* a block of its own */
	w->obj_no = w->rate_x ;
	w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
	MENU_WK( w )->type = 0 ;
	w->pos = op_p3_tbl[0] ;
	w->rot = op_p3_tbl[1] ;
	w->col = op_argb_tbl[0] ;
	if( Sys->cnt_2 == 2 ){
		if( ( w = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
		w->jmp_addr = his_mode_move ;
		w->draw_type = OBJ_POS ;
		w->in_screen = 0 ;
		w->rate_x = Sys->cnt_4 >= 2 ? 23 : 23 - Sys->cnt_4 ;	/* the ratio table: the plain title, its subtitle below */
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[+( Sint16 )w->rate_x] ;	/* kept apart from the else's */
		MENU_WK( w )->type = 0 ;
		w->pos = op_p3_tbl[0] ;
		w->rot = op_p3_tbl[1] ;
		w->col = op_argb_tbl[0] ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
		MENU_WK( w )->item = 0 ;
	} else {
		if( ( w = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
		w->jmp_addr = his_mode_move ;
		w->draw_type = OBJ_POS ;
		w->in_screen = 0 ;
		if( Sys->cnt_2 == 0 ) w->rate_x = 18 ;
		else w->rate_x = 31 ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		MENU_WK( w )->type = 0 ;
		w->pos = op_p3_tbl[0] ;
		w->rot = op_p3_tbl[1] ;
		w->col = op_argb_tbl[0] ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
		MENU_WK( w )->item = 0 ;
		if( ( w = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
		w->jmp_addr = his_mode_move ;
		w->draw_type = OBJ_POS ;
		w->in_screen = 0 ;
		if( Sys->cnt_2 == 0 ) w->rate_x = Sys->cnt_1 + 19 ;
		else w->rate_x = op_free + 19 ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		MENU_WK( w )->type = 0 ;
		w->pos = op_p3_tbl[0] ;
		w->rot = op_p3_tbl[1] ;
		w->col = op_argb_tbl[0] ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
		MENU_WK( w )->item = 0 ;
	}
}
