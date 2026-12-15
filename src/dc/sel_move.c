/* The home game's character select: the cursors of the order, the handicap and the stage, and the
   pieces of the select's screen. */
#include "dc.h"
#include "scr.h"
#include "player.h"

extern void esel_work_mov03( PLAYER_WORK *w ) ;
extern void esel_work_mov04( PLAYER_WORK *w ) ;
extern void esel_work_mov05( PLAYER_WORK *w ) ;
extern void esel_work_mov06( PLAYER_WORK *w ) ;
extern void esel_work_mov07( PLAYER_WORK *w ) ;
extern void esel_work_mov08( PLAYER_WORK *w ) ;
extern void esel_work_mov09( PLAYER_WORK *w ) ;
extern void esel_work_mov0a( PLAYER_WORK *w ) ;
extern void esel_work_mov0b( PLAYER_WORK *w ) ;
extern void esel_work_mov0c( PLAYER_WORK *w ) ;
extern void esel_work_mov0d( PLAYER_WORK *w ) ;
extern void esel_work_mov0e( PLAYER_WORK *w ) ;
extern void esel_work_mov0f( PLAYER_WORK *w ) ;
extern void esel_work_mov10( PLAYER_WORK *w ) ;
extern void esel_work_mov11( PLAYER_WORK *w ) ;
extern void esel_work_mov12( PLAYER_WORK *w ) ;
extern void esel_work_mov13( PLAYER_WORK *w ) ;
extern void esel_work_mov14( PLAYER_WORK *w ) ;
extern void esel_work_mov15( PLAYER_WORK *w ) ;
extern void esel_work_mov16( PLAYER_WORK *w ) ;
extern void esel_work_mov17( PLAYER_WORK *w ) ;
extern void esel_work_mov18( PLAYER_WORK *w ) ;
extern void esel_work_mov19( PLAYER_WORK *w ) ;
extern void esel_work_mov02_01( PLAYER_WORK *w ) ;

void esel_sel_ratio( PLAYER_WORK *w ) ;
void esel_sel_handi( PLAYER_WORK *w ) ;
void esel_sel_stg( PLAYER_WORK *w ) ;
void esel_work_set( void ) ;
void esel_work_die( PLAYER_WORK *w ) ;
static void esel_work_move( PLAYER_WORK *w ) ;
static void esel_work_mov00( PLAYER_WORK *w ) ;
static void esel_work_mov01( PLAYER_WORK *w ) ;
static void esel_work_mov02( PLAYER_WORK *w ) ;
static void esel_work_mov02_00( PLAYER_WORK *w ) ;

/* the order's cursor moved left or right, round the three */
void esel_sel_ratio( register PLAYER_WORK *w )
{
	Uint16 key ;
	Sint8 old ;
	int side ;

	key = ( w->sys_sw_buff->on | w->sys_sw_buff->repeat ) & ( KEY_LEFT | KEY_RIGHT ) ;
	if( key != 0 ){
		side = w->pl_id ;
		old = SelectWork.ratio_ratio[side] ;
		if( key & KEY_RIGHT ) SelectWork.ratio_ratio[side] = ( SelectWork.ratio_ratio[side] + 1 ) % 3 ;
		else SelectWork.ratio_ratio[side] = ( SelectWork.ratio_ratio[side] + 2 ) % 3 ;
		if( 0 ){	/* left out of the build */
			w->pl_id = 3 ;
			SelectWork.ratio_ratio[1] = 3 ;
		}
		if( SelectWork.ratio_ratio[side] != old ) cs_snd_cur3( w->pl_id ) ;
	}
}

/* the handicap's cursor moved, 0 to 8; rate_gy the arrows shown */
void esel_sel_handi( PLAYER_WORK *w )
{
	Uint16 key ;
	Sint8 old, side ;

	key = ( w->sys_sw_buff->on | w->sys_sw_buff->repeat ) & ( KEY_LEFT | KEY_RIGHT ) ;
	if( key != 0 ){
		side = w->pl_id ;
		if( side == 0 ){
			if( key & KEY_LEFT ) key = KEY_RIGHT ;
			else key = KEY_LEFT ;
		}
		old = SelectWork.now_sel_no[side] ;
		if( ( key & KEY_RIGHT ) && old < 8 ){
			SelectWork.now_sel_no[side] ++ ;
			w->rate_gy = 3 ;
			if( SelectWork.now_sel_no[side] == 8 ){
				w->rate_gy = 2 ;
				if( side == 1 ) w->rate_gy = 1 ;
			}
		} else if( ( key & KEY_LEFT ) && old > 0 ){
			SelectWork.now_sel_no[side] -- ;
			w->rate_gy = 3 ;
			if( SelectWork.now_sel_no[side] == 0 ){
				w->rate_gy = 1 ;
				if( side == 1 ) w->rate_gy = 2 ;
			}
		}
		if( old != SelectWork.now_sel_no[side] ) cs_snd_cur4( w->pl_id ) ;
	}
}

/* the stage's cursor moved left or right, past the stages that may not be chosen */
void esel_sel_stg( PLAYER_WORK *w )
{
	Uint16 key, mask ;
	Sint16 old ;
	int i ;

	key = ( w->sys_sw_buff->on | w->sys_sw_buff->repeat ) & ( KEY_UP | KEY_DOWN ) ;
	if( key != 0 ){
		mask = ( ( Sys->secret_stage & 1 ) ? 0x100 : 0 ) | ( ( Sys->secret_stage & 2 ) ? 0x200 : 0 ) | 0xcff ;
		old = stage_type ;
		if( key & KEY_UP ){
			for( i = 0 ; i < 3 ; i ++ ){
				stage_type = ( stage_type + 11 ) % 12 ;
				if( mask & ( 1 << stage_type ) ) break ;
			}
		} else {
			for( i = 0 ; i < 3 ; i ++ ){
				stage_type = ( stage_type + 1 ) % 12 ;
				if( mask & ( 1 << stage_type ) ) break ;
			}
		}
		if( old != stage_type ) cs_snd_cur3( w->pl_id ) ;
	}
}

/* the select screen's pieces, from a table */
void esel_work_set( void )
{
	PLAYER_WORK *w ;
	const SEL_OBJ *p ;
	int i ;

	for( i = 0 ; ; i ++ ){
		p = &sel_obj_tbl[i] ;
		if( p->obj_no < 0 ) break ;
		if( ( w = Pull_work( NULL, 5, 0 ) ) == NULL ) return ;
		w->jmp_addr = esel_work_move ;
		w->id = p->sub_no ;
		w->type = p->type ;
		w->rate_x = p->obj_no ;
		w->pos = sel_obj_pos[p->pos] ;
		w->draw_type = OBJ_POS ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		w->in_screen = 0 ;
		esel_work_move( w ) ;
	}
}

void esel_work_die( PLAYER_WORK *w )
{
	Push_work( w ) ;
}

/* a piece's routine, by its kind */
static void esel_work_move( PLAYER_WORK *w )
{
	static void ( *sel_obj_jmp[] )( PLAYER_WORK *w ) = {
		esel_work_mov00, esel_work_mov01, esel_work_mov02, esel_work_mov03, esel_work_mov04, esel_work_mov05, esel_work_mov06,
		esel_work_mov07, esel_work_mov08, esel_work_mov09, esel_work_mov0a, esel_work_mov0b, esel_work_mov0c,
		esel_work_mov0d, esel_work_mov0e, esel_work_mov0f, esel_work_mov10, esel_work_mov11, esel_work_mov12,
		esel_work_mov13, esel_work_mov14, esel_work_mov15, esel_work_mov16, esel_work_mov17, esel_work_mov18,
		esel_work_mov19,
	} ;

	sel_obj_jmp[w->type]( w ) ;
}

/* always shown */
static void esel_work_mov00( PLAYER_WORK *w )
{
	w->in_screen = 1 ;
}

/* a side's piece (id: the side, and from 2 on, one shown only for a side that may pause in
   the training) */
static void esel_work_mov01( PLAYER_WORK *w )
{
	int side, n ;

	side = w->id % 2 ;
	n = w->id / 2 ;
	w->in_screen = 0 ;
	if( ( SelectWork.keep_sanka_flag | Sys->entry_flag ) & ( 1 << side ) ) w->in_screen = 1 ;
	if( n && SelectWork.freeDT == 3 && !( Sys->cs_player_flag & ( 1 << side ) ) ) w->in_screen = 0 ;
}

/* the title's pieces, by id */
static void esel_work_mov02( PLAYER_WORK *w )
{
	static void ( *sel_obj_2_jmp[] )( PLAYER_WORK *w ) = {
		esel_work_mov02_00, esel_work_mov02_01,
	} ;

	sel_obj_2_jmp[w->id]( w ) ;
}

/* the title, by the select's type */
static void esel_work_mov02_00( PLAYER_WORK *w )
{
	Sint8 tbl[8] = { 0, 1, 2, 3, 4, 75, 0, 0 } ;
	Sint8 type ;

	if( w->routine_0 == 0 ){
		w->routine_0 ++ ;
		type = SelectWork.freeDT ;
		if( surv_team ) type = 2 ;	/* a ratio run's title: survival's */
		w->obj_no = tbl[type] ;
		w->obj = scene_head->obj[tbl[type]] ;
		if( type == 1 || type == 0 || type == 5 ) w->pos.x = w->pos.x + -5.0f ;
		w->in_screen = 1 ;
	}
}
