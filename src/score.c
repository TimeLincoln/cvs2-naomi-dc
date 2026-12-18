/* The fight's score and time: the points a side scores, the round's time, the score's digits and
   its messages as points are scored, the versus wins, the single match's win marks and the ratio
   match's damage rates, each a work of list 5. */
#include "system.h"
#include "work.h"
#include "player.h"

/* the score's own data */
typedef struct {
	Sint8	num[7] ;	/* its digits from the highest, -1 not shown */
} SCORE_WORK ;
#define SCORE_WK( w )	( ( SCORE_WORK * )&( w )->rate_x )

static void pit02_mv00( PLAYER_WORK *ew ) ;
static void pit02_mv01( PLAYER_WORK *ew ) ;
static void pit02_mv02( PLAYER_WORK *ew ) ;
static void pit02_mv02_sub( PLAYER_WORK *ew ) ;
static void pit02_mv03( PLAYER_WORK *ew ) ;
static void pit02_mv04( PLAYER_WORK *ew ) ;
static void pit02_mv05( PLAYER_WORK *ew ) ;
static void pit02_mv06( PLAYER_WORK *ew ) ;
static void pit02_mv07( PLAYER_WORK *ew ) ;
static void pit02_mv08( PLAYER_WORK *ew ) ;

static Sint8 score_flag ;	/* set for a frame as points are scored */
static Sint8 score_no ;		/* the kind of points scored */

/****************************************************************/
/*			Points to a side's score							*/
/****************************************************************/
void pl_gp_calc( PLAYER_WORK *w, Sint32 pts, int no )
{
	if( w->pl_enemy_flag ) return ;
	if( Sys->vs_flag ) return ;
#ifdef TARGET_DC
	if( Sys->cs_mode_flag == HOME_TRAINING ) return ;
#endif
	w->gp_point += pts ;
	if( w->gp_point < -999999 ) w->gp_point = -999999 ;
	if( w->gp_point >= 10000000 ) w->gp_point = 9999999 ;
	if( no >= 0 ){
		score_flag = 1 ;
		score_no = no ;
	}
}

/****************************************************************/
/*			The score's message, with no points					*/
/****************************************************************/
void gp_judge( PLAYER_WORK *w, Sint8 no )
{
	if( w->pl_enemy_flag ) return ;
	if( Sys->vs_flag ) return ;
#ifdef TARGET_DC
	if( Sys->cs_mode_flag == HOME_TRAINING ) return ;
#endif
	score_flag = 1 ;
	score_no = no ;
}

/****************************************************************/
/*			The score and time set								*/
/****************************************************************/
void Pit02_set( void )
{
	static VEC3 time_pos[3] = {
		{ -1.5f, 0.0f, 0.0f }, { 7.0f, 0.0f, 0.0f }, { 15.5f, 0.0f, 0.0f },
	} ;
	static VEC3 score_pos[12] = {
		{ 0.0f, -0.4f, 0.0f }, { 3.5f, -0.4f, -0.005f }, { 7.0f, -0.4f, -0.01f }, { 10.5f, -0.4f, -0.015f },
		{ 0.0f, -0.4f, 0.0f }, { 2.45f, -0.4f, -0.005f }, { 4.9f, -0.4f, -0.01f },
		{ 0.0f, -0.4f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
	} ;
	static VEC3 win_pos[4 * 2] = {
		{ 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
		{ -39.9f, 65.8f, -100.0f }, { 25.4f, 65.8f, -100.0f },
		{ -37.1f, 65.8f, -100.0f }, { 28.2f, 65.8f, -100.0f },
		{ -34.3f, 65.8f, -100.0f }, { 31.0f, 65.8f, -100.0f },
	} ;
	PLAYER_WORK *w, *sw, *pl_w, *bw ;
	int i, j ;

	/* the works' bytes: id a digit's place, type a side or a message's kind, type0 a win mark's number, dir a blink's toggle */
#ifdef TARGET_DC
	score_no = 0 ;
	score_flag = 0 ;
#else
	score_flag = score_no = 0 ;
#endif
	if( ( w = Pull_work( NULL, 5, 1 ) ) == NULL ) return ;
	w->jmp_addr = pit02_mv01 ;
	w->draw_type |= OBJ_POS ;
	w->id = 0 ;
	if( Sys->timer_type == 3 ){
		if( ( w = Pull_work( NULL, 5, 1 ) ) == NULL ) return ;
		w->jmp_addr = pit02_mv00 ;
		w->id = 0 ;
	} else {
		for( i = 0 ; i < 3 ; i ++ ){
			if( ( w = Pull_work( NULL, 5, 1 ) ) == NULL ) return ;
			w->jmp_addr = pit02_mv00 ;
			w->draw_type |= OBJ_POS ;
			w->id = i ;
			w->pos = time_pos[i] ;
		}
	}
#ifdef TARGET_DC
	if( Sys->cs_mode_flag == HOME_TRAINING ) goto vs_set ;	/* no score in home mode 3: the vs frame instead */
#endif
	if( !Sys->vs_flag ){
		if( ( w = Pull_work( NULL, 5, 1 ) ) == NULL ) return ;
		w->jmp_addr = pit02_mv02 ;
		if( Sys->entry_flag & 1 ){
			w->ef_w = &player_work[0] ;
			pl_w = &player_work[0] ;
		} else {
			w->ef_w = &player_work[1] ;
			pl_w = &player_work[1] ;
		}
		sw = w ;
		for( i = 0 ; i < 12 ; i ++ ){
			bw = w ;
			if( ( w = Pull_work( bw, 5, 2 ) ) == NULL ) return ;
			w->jmp_addr = pit02_mv02_sub ;
			w->draw_type |= OBJ_POS ;
			w->id = i ;
			w->pos = score_pos[i] ;
			w->in_screen = 1 ;
			w->master_add = sw ;
			w->ef_w = pl_w ;
		}
		if( ( w = Pull_work( NULL, 5, 1 ) ) == NULL ) return ;
		w->jmp_addr = pit02_mv06 ;
		w->pl_no = pl_w->pl_id ;
		w->ef_w = pl_w ;
		if( ( w = Pull_work( NULL, 5, 1 ) ) == NULL ) return ;
		w->jmp_addr = pit02_mv05 ;
		w->pl_no = pl_w->pl_id ;
		w->ef_w = pl_w ;
#ifdef TARGET_DC
		/* survival counts its wins too */
		if( Sys->cs_mode_flag == HOME_SURVIVAL ) goto win_set ;
#endif
	} else {
#ifdef TARGET_DC
	vs_set :
#endif
		if( ( w = Pull_work( NULL, 5, 1 ) ) == NULL ) return ;
		w->jmp_addr = pit02_mv03 ;
#ifdef TARGET_DC
	win_set :
#endif
		for( j = 0 ; j < 2 ; j ++ ){
			pl_w = &player_work[j] ;
			for( i = 0 ; i < 4 ; i ++ ){
				if( ( w = Pull_work( NULL, 5, 1 ) ) == NULL ) return ;
				w->jmp_addr = pit02_mv04 ;
				w->master_add = pl_w ;
				w->type = i ;
				w->pos = win_pos[i * 2 + j] ;
#ifdef TARGET_DC
				/* lower on a television */
				if( Sys->monitor_type != 0 && i * 2 + j >= 2 ) w->pos.y = 60.8f ;
#endif
			}
		}
	}
#ifdef TARGET_DC
	if( Sys->cs_mode_flag != HOME_SURVIVAL && Sys->battle_type == BATTLE_SINGLE ){
#else
	if( Sys->battle_type == BATTLE_SINGLE ){
#endif
		for( j = 0 ; j < 2 ; j ++ ){
			pl_w = &player_work[j] ;
			for( i = 0 ; i < Sys->round_mode ; i ++ ){
				if( ( w = Pull_work( NULL, 5, 1 ) ) == NULL ) return ;
				w->jmp_addr = pit02_mv07 ;
				w->master_add = pl_w ;
				w->type = i & 1 ;
				w->type0 = i ;
			}
		}
	}
	if( ( w = Pull_work( NULL, 5, 1 ) ) == NULL ) return ;
	w->jmp_addr = pit02_mv08 ;
	w->ef_w = &player_work[0] ;
	w->pl_no = player_work[0].pl_id ;
	if( ( w = Pull_work( NULL, 5, 1 ) ) == NULL ) return ;
	w->jmp_addr = pit02_mv08 ;
	w->ef_w = &player_work[1] ;
	w->pl_no = player_work[1].pl_id ;
}

/*--------------------------------------------------------------*/
/*			The round's time, a digit (id), reddened		*/
/*			under 10; a sign of its own with no time limit		*/
/*--------------------------------------------------------------*/
static void pit02_mv00( PLAYER_WORK *ew )
{
	int no ;

	if( !ew->routine_0 ){
		ew->routine_0 ++ ;
		ew->draw_type = ew->draw_type | OBJ_FADE ;
		ew->col.r = 1.0f ;
		ew->col.g = 1.0f ;
		ew->col.b = 1.0f ;
		ew->in_screen = 1 ;
	}
	if( ew->routine_0 == 1 ){
		if( Sys->round_timer0 < 10 ){
			ew->col.r = 1.0f ;
			ew->col.g = 0.1875f ;
			ew->col.b = 0.0f ;
			ew->routine_0 ++ ;
		}
	}
	if( Sys->timer_type == 3 ){
		ew->obj_no = 196 ;
		ew->obj = scene_head->obj[196] ;
	} else {
		if( ew->id == 0 ) no = Sys->round_timer0 / 10 ;
		else if( ew->id == 1 ) no = Sys->round_timer0 % 10 ;
		else no = round_timer_calc() ;
		ew->obj_no = no + 40 ;
		ew->obj = scene_head->obj[( Sint16 )( no + 40 )] ;
	}
}

/*--------------------------------------------------------------*/
/*			The score's frame, its texture run as points		*/
/*			are scored, its model changed each time				*/
/*--------------------------------------------------------------*/
static void pit02_mv01( PLAYER_WORK *ew )
{
	if( score_flag ){
		ew->routine_1 = 1 ;
		ew->scroll_u = 0.0f ;
		ew->dir = ( score_no == 2 ) ? 0 : 1 ;
	}
	switch( ew->routine_0 ){
	case 0 :
		ew->in_screen = 1 ;
		ew->routine_0 ++ ;
		ew->draw_type |= OBJ_UV_SCROLL ;
		ew->obj_no = 20 ;
		ew->obj = scene_head->obj[20] ;
	case 1 :
		switch( ew->routine_1 ){
		case 0 :
			break ;
		case 1 :
			ew->routine_1 ++ ;
			if( !ew->dir ){
				ew->obj_no = 20 ;
				ew->obj = scene_head->obj[20] ;
			} else {
				ew->obj_no = 8 ;
				ew->obj = scene_head->obj[8] ;
			}
			ew->spd.x = 0.046875f ;
			ew->timer0 = 16 ;
			ew->dir ^= 1 ;
			break ;
		case 2 :
			ew->scroll_u += ew->spd.x ;
			if( -- ew->timer0 < 0 ){
				ew->scroll_u = 0.0f ;
				ew->routine_1 = 0 ;
			}
			break ;
		}
		break ;
	}
}

/*--------------------------------------------------------------*/
/*			A side's score, cut into its digits; from 90 on		*/
/*			the clock, 500 off each second						*/
/*--------------------------------------------------------------*/
static void pit02_mv02( PLAYER_WORK *ew )
{
	PLAYER_WORK *pl_w ;
	Sint8 *num ;
	int score, div ;
	int i, flag ;

	pl_w = ew->ef_w ;
	if( ew->routine_0 == 0 ){
		ew->routine_0 ++ ;
		ew->timer0 = Sys->round_timer0 ;
	}
	score = pl_w->gp_point < 0 ? -pl_w->gp_point : pl_w->gp_point ;
	for( i = 0 ; i < 7 ; i ++ ) SCORE_WK( ew )->num[i] = -1 ;
	num = &SCORE_WK( ew )->num[0] ;
	if( score == 0 ){
		SCORE_WK( ew )->num[3] = SCORE_WK( ew )->num[4] = SCORE_WK( ew )->num[5] = SCORE_WK( ew )->num[6] = 0 ;
	} else {
		if( score < 1000 ){
			SCORE_WK( ew )->num[3] = 0 ;
			SCORE_WK( ew )->num[4] = SCORE_WK( ew )->num[5] = SCORE_WK( ew )->num[6] = 0 ;
		}
		div = 1 ;
		for( i = 0 ; i < 6 ; i ++ ) div *= 10 ;
		flag = 0 ;
		for( i = 0 ; i < 7 ; i ++ ){
			if( score >= div ){
				num[i] = score / div ;
				flag = 1 ;
			} else if( flag ){
				num[i] = 0 ;
			}
			score %= div ;
			div /= 10 ;
		}
	}
	if( Sys->timer_type != 3 && Sys->akebono_timer == 0 && ( player_work[0].pl_special_req | player_work[1].pl_special_req ) == 0
	 && !Sys->vs_flag && Sys->round_timer0 < 90 ){
		if( ew->timer0 - Sys->round_timer0 >= 1 ){
			ew->timer0 = Sys->round_timer0 ;
			pl_gp_calc( pl_w, -500, 2 ) ;
		}
	}
}

/*--------------------------------------------------------------*/
/*			A part of the score (id): its digits, its		*/
/*			marks, and the minus sign before the first digit	*/
/*--------------------------------------------------------------*/
static void pit02_mv02_sub( PLAYER_WORK *ew )
{
	static VEC3 minus_pos[5] = {
		{ 0.0f, 0.0f, 0.0f }, { 3.5f, 0.0f, -0.005f }, { 7.0f, 0.0f, -0.01f }, { -3.5f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
	} ;
	PLAYER_WORK *sw, *pl_w ;
	Sint16 no ;
	int k ;

	sw = ew->master_add ;
	pl_w = sw->ef_w ;
	switch( ew->id ){
	case 0 :
	case 1 :
	case 2 :
	case 3 :
		if( SCORE_WK( sw )->num[ew->id] < 0 ) ew->in_screen = 0 ;
		else {
			ew->in_screen = 1 ;
			no = SCORE_WK( sw )->num[ew->id] + 21 ;
		}
		break ;
	case 4 :
	case 5 :
	case 6 :
		if( SCORE_WK( sw )->num[ew->id] < 0 ) ew->in_screen = 0 ;
		else {
			ew->in_screen = 1 ;
			no = SCORE_WK( sw )->num[ew->id] + 62 ;
		}
		break ;
	case 7 :
		no = 32 ;
		break ;
	case 8 :
		no = 33 ;
		break ;
	case 9 :
		no = 35 ;
		break ;
	case 10 :
		no = 37 ;
		break ;
	case 11 :
		if( pl_w->gp_point < 0 ){
			ew->in_screen = 1 ;
			no = 31 ;
			for( k = 2 ; k >= 0 ; k -- ){
				if( SCORE_WK( sw )->num[k] < 0 ) break ;
			}
			if( k < 0 ) ew->pos = minus_pos[3] ;
			else ew->pos = minus_pos[k] ;
		} else ew->in_screen = 0 ;
		break ;
	}
	ew->obj_no = no ;
	ew->obj = scene_head->obj[no] ;
}

/*--------------------------------------------------------------*/
/*			Versus' frame, by the country						*/
/*--------------------------------------------------------------*/
static void pit02_mv03( PLAYER_WORK *ew )
{
	ew->in_screen = 1 ;
#ifdef TARGET_DC
	ew->obj_no = 18 ;
	ew->obj = scene_head->obj[18] ;
#else
	if( !Sys->country_flag ){
		ew->obj_no = 18 ;
		ew->obj = scene_head->obj[18] ;
	} else {
		ew->obj_no = 19 ;
		ew->obj = scene_head->obj[19] ;
	}
#endif
}

/*--------------------------------------------------------------*/
/*			A side's wins in versus (win_cnt): the word, one	*/
/*			or more, and three digits; set again as they change	*/
/*--------------------------------------------------------------*/
static void pit02_mv04( PLAYER_WORK *ew )
{
	PLAYER_WORK *pl_w ;
	Sint16 win ;

	pl_w = ew->master_add ;
#ifdef TARGET_DC
	/* none in replays; survival's count of wins */
	if( Sys->cs_mode_flag == HOME_REPLAY ){
		Push_work( ew ) ;
		return ;
	}
	if( Sys->cs_mode_flag == HOME_SURVIVAL ) win = pl_w->surv_win_cnt ;
	else win = pl_w->win_cnt ;
#else
	win = pl_w->win_cnt ;
#endif
	if( !win ){
		ew->in_screen = 0 ;
		ew->routine_0 = 0 ;
		return ;
	}
#ifdef HOST_PORT
	if( host_tag && Sys->battle_type != BATTLE_SINGLE ){	/* a tag match: the counter below the main bar, the number growing away from the line it hangs on */
		static const Float digit_x[4][2] = { { 0.0f, 0.0f }, { -39.9f, 25.4f }, { -37.1f, 28.2f }, { -34.3f, 31.0f } } ;
		int nd = win >= 100 ? 3 : win >= 10 ? 2 : 1 ;

		ew->pos.y = ( ew->type ? 65.8f : 0.0f ) - 17.3f ;
		if( !pl_w->pl_id ) ew->pos.x = digit_x[ew->type][0] + 8.41f ;	/* the right edge on the line at 272: the ones stay, the rest add on the left */
		else ew->pos.x = digit_x[ew->type][1] - 9.67f - ( 3 - nd ) * 2.8f ;	/* the left edge on the line at 368: all draw in from it */
	}
#endif
	if( !ew->routine_0 ){
		ew->routine_0 ++ ;
		ew->in_screen = 1 ;
		ew->draw_type |= OBJ_POS ;
		ew->timer0 = win ;
		switch( ew->type ){
		case 0 :
			if( win < 2 ){
				ew->obj_no = pl_w->pl_id + 237 ;
				ew->obj = scene_head->obj[pl_w->pl_id + 237] ;
			} else {
				ew->obj_no = pl_w->pl_id + 104 ;
				ew->obj = scene_head->obj[pl_w->pl_id + 104] ;
			}
			break ;
		case 1 :
			ew->in_screen = win >= 100 ? 1 : 0 ;
			ew->obj_no = win / 100 + 240 ;
			ew->obj = scene_head->obj[win / 100 + 240] ;
			break ;
		case 2 :
			ew->in_screen = win >= 10 ? 1 : 0 ;
			ew->obj_no = win % 100 / 10 + 240 ;
			ew->obj = scene_head->obj[win % 100 / 10 + 240] ;
			break ;
		case 3 :
			ew->obj_no = win % 10 + 240 ;
			ew->obj = scene_head->obj[win % 10 + 240] ;
			break ;
		}
		if( ew->type ){
			ew->draw_type |= OBJ_FADE ;
			ew->col.r = 1.0f ;
			ew->col.g = 0.78125f ;
			ew->col.b = 0.0f ;
		}
	}
	if( ew->timer0 != win ){
		ew->timer0 = win ;
		ew->routine_0 = 0 ;
	}
}

/*--------------------------------------------------------------*/
/*			The message of the points scored (score_no),		*/
/*			swelling for 8 frames								*/
/*--------------------------------------------------------------*/
static void pit02_mv05( PLAYER_WORK *ew )
{
	static VEC3 mes_pos[3] = {
		{ -7.0f, 69.428f, 0.0f }, { 3.5f, 69.428f, 0.0f }, { 10.374f, 69.428f, 0.0f },
	} ;
	Sint8 no ;

	no = score_no ;
	switch( ew->routine_0 ){
	case 0 :
		if( !score_flag ) break ;
		ew->type = no ;
		ew->routine_0 ++ ;
		ew->in_screen = 1 ;
		if( ew->type == 2 ){
			ew->obj_no = 149 ;
			ew->obj = scene_head->obj[149] ;
		} else {
			ew->obj_no = 234 ;
			ew->obj = scene_head->obj[234] ;
		}
		if( !ew->type ) ew->scale.x = 1.4f ;
		else ew->scale.x = 1.0f ;
		ew->scale.z = 1.0f ;
		ew->scale.y = 1.0f ;
		ew->pos = mes_pos[ew->type] ;
#ifdef TARGET_DC
		if( Sys->monitor_type ) ew->pos.y = 64.428f ;	/* lower on a television */
#endif
		ew->timer0 = 8 ;
		ew->spd.x = 0.05f ;
		ew->col.r = 0.8f ;
		ew->col.g = 0.8f ;
		ew->col.b = 0.8f ;
		ew->draw_type |= OBJ_POS | OBJ_SCALE | OBJ_FADE ;
		break ;
	case 1 :
		if( no != ew->type ){
			ew->routine_0 = 0 ;
			ew->in_screen = 0 ;
		}
		ew->timer0 -- ;
		if( ew->timer0 == 4 ) ew->spd.x = -ew->spd.x ;
		ew->scale.x += ew->spd.x ;
		if( ew->timer0 < 0 ){
			ew->routine_0 = 0 ;
			ew->in_screen = 0 ;
		}
		break ;
	}
}

/*--------------------------------------------------------------*/
/*			The mark of the points scored, for 8 frames			*/
/*--------------------------------------------------------------*/
static void pit02_mv06( PLAYER_WORK *ew )
{
	Sint8 no ;

	no = score_no ;
	switch( ew->routine_0 ){
	case 0 :
		if( !score_flag ) break ;
		ew->type = no ;
		ew->routine_0 ++ ;
		ew->in_screen = 1 ;
		ew->obj_no = ew->type * 2 + 34 ;
		ew->obj = scene_head->obj[ew->type * 2 + 34] ;
		ew->timer0 = 8 ;
		ew->spd.x = 0.05f ;
		break ;
	case 1 :
		if( no != ew->type ){
			ew->routine_0 = 0 ;
			ew->in_screen = 0 ;
		}
		if( -- ew->timer0 < 0 ){
			ew->routine_0 = 0 ;
			ew->in_screen = 0 ;
		}
		break ;
	}
}

/*--------------------------------------------------------------*/
/*			A single match's win mark (type0), lit once the	*/
/*			side has won as many rounds							*/
/*--------------------------------------------------------------*/
static void pit02_mv07( PLAYER_WORK *ew )
{
	static Float mark_x[3 * 2] = {
		-18.0f, 18.0f, -24.0f, 24.0f, -30.0f, 30.0f,
	} ;
	PLAYER_WORK *pl_w ;

	pl_w = ew->master_add ;
	if( !ew->routine_0 ){
		ew->in_screen = 1 ;
#ifdef TARGET_DC
		if( Sys->cs_mode_flag != HOME_SURVIVAL && Sys->battle_type == BATTLE_SINGLE ){
#else
		if( Sys->battle_type == BATTLE_SINGLE ){
#endif
			ew->routine_0 ++ ;
			ew->draw_type |= OBJ_POS ;
			ew->pos.x = mark_x[ew->type0 * 2 + pl_w->pl_id] ;
			ew->obj_no = 73 ;
			ew->obj = scene_head->obj[73] ;
		} else {
			Push_work( ew ) ;
			return ;
		}
	}
	if( pl_w->round_win_cnt >= ew->type0 + 1 ){
		ew->obj_no = 72 ;
		ew->obj = scene_head->obj[72] ;
	}
}

/*--------------------------------------------------------------*/
/*			A ratio match's damage rate of a side (dm_rate),	*/
/*			its texture moved by it; the score's flag cleared	*/
/*--------------------------------------------------------------*/
static void pit02_mv08( PLAYER_WORK *ew )
{
	PLAYER_WORK *pl_w ;

	pl_w = ew->ef_w ;
#ifdef TARGET_DC
	if( !Sys->battle_type && ( Sys->cs_mode_flag != HOME_SURVIVAL || surv_team ) ){	/* a ratio run shows its ratios */
#else
	if( !Sys->battle_type ){
#endif
		if( !ew->routine_0 ){
			ew->in_screen = 1 ;
			ew->routine_0 ++ ;
			ew->draw_type |= OBJ_POS | OBJ_UV_SCROLL ;
			ew->obj_no = 236 ;
			ew->obj = scene_head->obj[236] ;
			if( !ew->pl_no ) ew->pos.x = -95.853f ;
			else ew->pos.x = 95.853f ;
		}
		ew->scroll_u = pl_w->dm_rate * 0.125f ;	/* each frame: a tag brings in another ratio */
	} else ew->in_screen = 0 ;
	score_flag = 0 ;
}
