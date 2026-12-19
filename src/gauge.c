/* The fight's gauges of a side: the vitality bar and its red part, the guard bar and its warning,
   the frame's two lights, the marks of the team's members left, and the groove's power gauge with
   its parts, each a work of list 5 or 6. */
#include "system.h"
#include "work.h"
#include "player.h"

/* a part of a groove's power gauge: its routine, its kind, and its draw_type */
typedef struct {
	Uint8	func_no ;
	Sint8	kind ;
	Uint16	flag ;
} GROOVE_PART ;

#ifdef HOST_PORT
extern int mate_alive ;	/* disp.c: the vitality bar's work is running, so the HUD is up */
#endif
static void pit01_mv00( PLAYER_WORK *ew ) ;
static void pit01_00( PLAYER_WORK *ew, PLAYER_WORK *pl_w ) ;
static void pit01_04( PLAYER_WORK *ew, PLAYER_WORK *pl_w ) ;
static void pit01_01( PLAYER_WORK *ew, PLAYER_WORK *pl_w ) ;
static void pit01_02( PLAYER_WORK *ew, PLAYER_WORK *pl_w ) ;
static void pit01_03( PLAYER_WORK *ew, PLAYER_WORK *pl_w ) ;
static void pit01_mv01( PLAYER_WORK *ew ) ;
static void gauge_pull( PLAYER_WORK *gw, int groove ) ;
static void pit01_mv02( PLAYER_WORK *ew ) ;
static void pit01_mv02_00( PLAYER_WORK *ew ) ;
static void pit01_mv02_c0( PLAYER_WORK *ew ) ;
static void pit01_mv02_c1( PLAYER_WORK *ew ) ;
static void pit01_mv02_a0( PLAYER_WORK *ew ) ;
static void pit01_mv02_a1( PLAYER_WORK *ew ) ;
static void pit01_mv02_p0( PLAYER_WORK *ew ) ;
static void pit01_mv02_p1( PLAYER_WORK *ew ) ;
static void pit01_mv02_s0( PLAYER_WORK *ew ) ;
static void pit01_mv02_s1( PLAYER_WORK *ew ) ;
static void pit01_mv02_n0( PLAYER_WORK *ew ) ;
static void pit01_mv02_n1( PLAYER_WORK *ew ) ;
static void pit01_mv02_k0( PLAYER_WORK *ew ) ;
static void pit01_mv02_k1( PLAYER_WORK *ew ) ;
static void pit01_mv03( PLAYER_WORK *ew ) ;

static VEC3 gauge_one = { 1.0f, 1.0f, 1.0f } ;
static VEC3 gauge_zero = { 0.0f, 0.0f, 0.0f } ;

/* the frame's two lights' models, by side */
static Uint16 gauge_icon_no[4] = { 2, 12, 6, 16 } ;

/* each groove's models of its power gauge, by side */
static Uint16 groove_obj_no[6 * 2 * 4] = {
	0, 75, 79, 0, 0, 85, 89, 0,
	0, 95, 99, 0, 0, 102, 106, 0,
	0, 109, 112, 0, 0, 115, 118, 0,
	0, 121, 123, 0, 0, 127, 129, 0,
	0, 133, 135, 138, 0, 143, 145, 148,
	0, 153, 155, 0, 0, 165, 167, 0,
} ;

/****************************************************************/
/*			A side's gauges set									*/
/****************************************************************/
void Pit01_set( PLAYER_WORK *pl_w )
{
	PLAYER_WORK *ew ;
	int i, j, k, n ;

	for( i = 0 ; i < 4 ; i ++ ){
		if( ( ew = Pull_work( NULL, 5, 1 ) ) == NULL ) return ;
		ew->jmp_addr = pit01_mv00 ;
		ew->ef_w = pl_w ;
		ew->draw_type |= OBJ_POS | OBJ_FADE ;
		/* a gauge part's bytes: id its part and routine (pit01_mv00), type its side, type0 its number among the side's */
		ew->id = i ;
		ew->type = pl_w->pl_id ;
		ew->master_add = pl_w ;
		ew->scale = gauge_one ;
	}
	for( i = 0 ; i < 2 ; i ++ ){
		if( ( ew = Pull_work( NULL, 5, 1 ) ) == NULL ) return ;
		ew->jmp_addr = pit01_mv00 ;
		ew->ef_w = pl_w ;
		ew->draw_type |= OBJ_POS | OBJ_FADE ;
		ew->id = 4 ;
		ew->type = pl_w->pl_id ;
		ew->type0 = i ;
		ew->master_add = pl_w ;
		ew->scale = gauge_one ;
	}
	if( Sys->battle_type == BATTLE_SINGLE ) n = 1 ;
	else n = pl_w->team_cnt - pl_w->team_no ;
	for( j = 0, k = i = 0 ; j < n ; j ++, i += 2, k += 2 ){
#ifdef HOST_PORT
		if( j > 0 && host_tag ) break ;	/* a tag match: the waiting members are a name and a bar (disp.c), not portraits */
#endif
		if( ( ew = Pull_work( NULL, 5, 1 ) ) == NULL ) return ;
		ew->jmp_addr = pit01_mv01 ;
		ew->draw_type |= OBJ_POS ;
		ew->type = pl_w->pl_id ;
		ew->id = 0 ;
		ew->in_screen = 1 ;
		ew->obj_no = pl_w->pl_id * 6 + k + 50 ;
		ew->obj = scene_head->obj[( Sint16 )( pl_w->pl_id * 6 + k + 50 )] ;
		if( ( ew = Pull_work( NULL, 5, 1 ) ) == NULL ) return ;
		ew->jmp_addr = pit01_mv01 ;
		ew->draw_type |= OBJ_POS ;
		ew->type = pl_w->pl_id ;
		ew->id = 1 ;
		ew->in_screen = 1 ;
		ew->obj_no = pl_w->pl_id * 6 + i + 51 ;
		ew->obj = scene_head->obj[( Sint16 )( pl_w->pl_id * 6 + i + 51 )] ;
	}
	if( ( ew = Pull_work( NULL, 6, 1 ) ) == NULL ) return ;
	ew->jmp_addr = pit01_mv02 ;
	ew->ef_w = pl_w ;
	ew->draw_type |= OBJ_POS ;
	ew->id = 0 ;
	ew->type0 = ew->type = pl_w->pl_id ;
	ew->pl_type = pl_w->pl_type ;
	ew->routine_3 = pl_w->gauge_type ;
}

/*--------------------------------------------------------------*/
/*			A gauge's model, by its kind (id)				*/
/*--------------------------------------------------------------*/
static void pit01_mv00( PLAYER_WORK *ew )
{
	if( ew->id == 0 ) pit01_00( ew, ew->master_add ) ;
	else if( ew->id == 1 ) pit01_01( ew, ew->master_add ) ;
	else if( ew->id == 2 ) pit01_02( ew, ew->master_add ) ;
	else if( ew->id == 3 ) pit01_03( ew, ew->master_add ) ;
	else pit01_04( ew, ew->master_add ) ;
}

/*--------------------------------------------------------------*/
/*			The vitality bar, its texture moved by the			*/
/*			vitality and shaken as it falls; in the groove		*/
/*			that charges, flashing while the side is weak		*/
/*--------------------------------------------------------------*/
static void pit01_00( PLAYER_WORK *ew, PLAYER_WORK *pl_w )
{
	Float rate ;

#ifdef HOST_PORT
	mate_alive = 1 ;	/* the waiting teammates' bars show while this runs: the scenes after the fight clear the gauges' works, not the frame's drawing (game.c clears it each step) */
#endif
	rate = ( Float )pl_w->damage_new / pl_w->damage_max ;
	ew->scroll_v = 0.0f ;
	ew->scroll_u = ( 1.0f - rate ) * 0.5f ;
	switch( ew->routine_0 ){
	case 0 :
		ew->obj_no = ew->type * 4 ;
		ew->obj = scene_head->obj[ew->type * 4] ;
		ew->in_screen = 1 ;
		ew->routine_0 ++ ;
		ew->draw_type = OBJ_UV_SCROLL ;
		ew->scroll_v = 0.0f ;
		ew->timer0 = 0 ;
		ew->timer1 = 0 ;
		ew->utimer = 0 ;
		break ;
	case 1 :
		if( rate <= 0.75f ) ew->scroll_v = -0.005f ;
		if( rate <= 0.5f ) ew->scroll_v = -0.01f ;
		if( rate <= 0.25f ) ew->scroll_v = -0.015f ;
		if( pl_w->gauge_type != 3 ) break ;
		if( pl_w->damage_new > pl_w->pinch_vital ) break ;
		ew->routine_0 ++ ;
	case 2 :
		if( pl_w->damage_new > pl_w->pinch_vital ){
			if( rate <= 0.75f ) ew->scroll_v = -0.005f ;
			if( rate <= 0.5f ) ew->scroll_v = -0.01f ;
			if( rate <= 0.25f ) ew->scroll_v = -0.015f ;
			ew->routine_0 = 1 ;
			break ;
		}
		if( ew->timer1 & 1 ){
			if( -- ew->timer0 < 0 ){
				ew->timer0 = 0 ;
				ew->timer1 ^= 1 ;
			}
		} else {
			if( ++ ew->timer0 > 6 ){
				ew->timer0 = 6 ;
				ew->timer1 ^= 1 ;
			}
		}
		ew->scroll_v = -( ew->timer0 * 0.003f ) + 0.006f ;
		break ;
	}
#ifdef HOST_PORT
	if( host_red ) ew->scroll_v = pl_w->damage_new < pl_w->damage_max ? -0.005f : 0.0f ;	/* red health: the undamaged row only until the first damage, then the first step's yellow throughout: no orange or red rows, no pinch pulse */
#endif
}

/*--------------------------------------------------------------*/
/*			One of the frame's two lights (type0), flashing	*/
/*			from routine_0 2 on									*/
/*--------------------------------------------------------------*/
static void pit01_04( PLAYER_WORK *ew, PLAYER_WORK *pl_w )
{
	switch( ew->routine_0 ){
	case 0 :
		ew->obj_no = gauge_icon_no[ew->type * 2 + ew->type0] ;
		if( 1 ) ew->obj = scene_head->obj[gauge_icon_no[ew->type * 2 + ew->type0]] ;
		else ew->obj = scene_head->obj[gauge_icon_no[ew->type * 2 + ew->type0]] ;	/* never run */
		ew->in_screen = 1 ;
		ew->routine_0 ++ ;
		ew->scroll_u = 0.0f ;
		ew->scroll_v = 0.0f ;
		ew->timer0 = 0 ;
		ew->timer1 = 0 ;
		ew->col.r = 1.0f ;
		ew->col.g = 1.0f ;
		ew->col.b = 1.0f ;
		break ;
	case 1 :
		break ;
	case 2 :
		ew->routine_0 ++ ;
		ew->timer0 = 3 ;
		if( !( ew->timer1 & 1 ) ){
			ew->col.r = 1.0f ;
			ew->col.g = 0.1875f ;
			ew->col.b = 0.0f ;
		} else {
			ew->col.r = 1.0f ;
			ew->col.g = 1.0f ;
			ew->col.b = 1.0f ;
		}
	case 3 :
		if( -- ew->timer0 < 0 ){
			ew->routine_0 = 2 ;
			ew->timer1 ^= 1 ;
		}
		break ;
	}
}

/*--------------------------------------------------------------*/
/*			The vitality's red part, the damage it falls		*/
/*			behind by												*/
/*--------------------------------------------------------------*/
static void pit01_01( PLAYER_WORK *ew, PLAYER_WORK *pl_w )
{
	if( !ew->routine_0 ){
		ew->obj_no = ew->type * 4 + 1 ;
		ew->obj = scene_head->obj[ew->type * 4 + 1] ;
		ew->in_screen = 1 ;
		ew->routine_0 ++ ;
		ew->draw_type = OBJ_UV_SCROLL ;
		ew->scroll_v = 0.0f ;
	}
	Sint32 hold = pl_w->damage_new ;

#ifdef HOST_PORT
	if( host_red && host_red_cap[pl_w->pl_id] > hold ) hold = host_red_cap[pl_w->pl_id] ;	/* red health: the layer stays out to the ceiling, behind the yellow */
#endif
	ew->scroll_u = ( 1.0f - ( Float )pl_w->damage_old / pl_w->damage_max ) * 0.5f ;
	if( pl_w->damage_old <= hold ){
		pl_w->damage_old = hold ;
		return ;
	}
	pl_w->damage_old -= 50 ;
}

/*--------------------------------------------------------------*/
/*			The guard bar									*/
/*--------------------------------------------------------------*/
static void pit01_02( PLAYER_WORK *ew, PLAYER_WORK *pl_w )
{
	Sint8 guard ;

	if( !ew->routine_0 ){
		ew->obj_no = ew->type * 4 + 10 ;
		ew->obj = scene_head->obj[ew->type * 4 + 10] ;
		ew->in_screen = 1 ;
		ew->routine_0 ++ ;
		ew->draw_type = OBJ_UV_SCROLL ;
		ew->scroll_v = 0.0f ;
	}
	guard = pl_w->guard_point ;
	if( guard < 0 ) guard = 0 ;
	ew->scroll_u = ( 1.0f - ( Float )guard / pl_w->guard_max ) * 0.5f ;
}

/*--------------------------------------------------------------*/
/*			The guard's warning, shown while the guard is low,	*/
/*			flashing											*/
/*--------------------------------------------------------------*/
static void pit01_03( PLAYER_WORK *ew, PLAYER_WORK *pl_w )
{
	VEC3 *col ;

	if( !ew->routine_0 ){
		ew->obj_no = ew->type * 4 + 11 ;
		ew->obj = scene_head->obj[ew->type * 4U + 11] ;
		ew->in_screen = 0 ;
		ew->routine_0 ++ ;
		ew->col.r = 1.0f ;
		ew->col.g = 1.0f ;
		ew->col.b = 1.0f ;
	}
	if( pl_w->guard_point <= 16 ){
		ew->in_screen = 1 ;
		if( !( Sys->system_timer & 4 ) ) col = &gauge_one ;
		else col = &gauge_zero ;
		ew->col.r = col->x ;
		ew->col.b = col->y ;
		ew->col.g = col->z ;
	} else {
		ew->in_screen = 0 ;
	}
}

/*--------------------------------------------------------------*/
/*			A mark of a team member left, as it is				*/
/*--------------------------------------------------------------*/
static void pit01_mv01( PLAYER_WORK *ew )
{
}

/*--------------------------------------------------------------*/
/*			A groove's parts of its power gauge set				*/
/*--------------------------------------------------------------*/
static void gauge_pull( PLAYER_WORK *gw, int groove )
{
	static GROOVE_PART c_parts[5] = {
		{ 0, 0, 0 }, { 0, 1, 0 }, { 1, 0, OBJ_POS | OBJ_SCALE }, { 1, 1, OBJ_POS | OBJ_SCALE }, { 1, 2, OBJ_POS | OBJ_SCALE },
	} ;
	static GROOVE_PART a_parts[2] = { { 2, 0, 0 }, { 3, 0, OBJ_POS | OBJ_SCALE } } ;
	static GROOVE_PART p_parts[2] = { { 4, 0, 0 }, { 5, 0, OBJ_POS | OBJ_SCALE } } ;
	static GROOVE_PART s_parts[2] = { { 6, 0, 0 }, { 7, 0, OBJ_POS | OBJ_SCALE } } ;
	static GROOVE_PART n_parts[10] = {
		{ 8, 0, 0 }, { 8, 1, 0 }, { 8, 2, 0 }, { 8, 3, 0 }, { 8, 4, 0 }, { 8, 5, 0 }, { 8, 6, 0 },
		{ 9, 0, OBJ_POS | OBJ_SCALE }, { 9, 1, OBJ_POS | OBJ_SCALE }, { 9, 2, OBJ_POS | OBJ_SCALE },
	} ;
	static GROOVE_PART k_parts[3] = { { 11, 0, 0x11 }, { 10, 0, 0 }, { 10, 1, 0 } } ;
	static GROOVE_PART *parts_tbl[6] = { c_parts, a_parts, p_parts, s_parts, n_parts, k_parts } ;
	static Uint8 parts_num[6] = { 5, 2, 2, 2, 10, 3 } ;
	static void ( *parts_jmp[12] )( PLAYER_WORK *ew ) = {
		pit01_mv02_c0, pit01_mv02_c1, pit01_mv02_a0, pit01_mv02_a1, pit01_mv02_p0, pit01_mv02_p1,
		pit01_mv02_s0, pit01_mv02_s1, pit01_mv02_n0, pit01_mv02_n1, pit01_mv02_k0, pit01_mv02_k1,
	} ;
	PLAYER_WORK *ew ;
	GROOVE_PART *p ;
	int i, n ;

	n = parts_num[groove] ;
	p = parts_tbl[groove] ;
	for( i = 0 ; i < n ; i ++, p ++ ){
		if( ( ew = Pull_work( NULL, 6, 1 ) ) == NULL ) return ;
		ew->jmp_addr = parts_jmp[p->func_no] ;
		ew->type = p->kind ;
		ew->type0 = gw->type0 ;
		ew->pl_type = gw->pl_type ;
		ew->routine_3 = gw->routine_3 ;
		ew->ef_w = gw->ef_w ;
		ew->draw_type = p->flag ;
		ew->scale = gauge_one ;
	}
}

/*--------------------------------------------------------------*/
/*			The groove's power gauge: its frame's models, the	*/
/*			name, and the groove's parts						*/
/*--------------------------------------------------------------*/
static void pit01_mv02( PLAYER_WORK *ew )
{
	PLAYER_WORK *pl_w, *w ;
	Uint16 *no ;
	int i ;

	pl_w = ew->ef_w ;
	switch( ew->routine_0 ){
	case 0 :
		if( pl_w->gauge_type == -1 ) break ;
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
		if( ( w = Pull_work( NULL, 6, 1 ) ) == NULL ) break ;
		else {
			w->jmp_addr = pit01_mv03 ;
			w->ef_w = pl_w ;
			no = &groove_obj_no[pl_w->pl_id * 4 + pl_w->gauge_type * 8] ;
			for( i = 0 ; i < 4 ; i ++ ){
				if( *no != 0 ){
					if( ( w = Pull_work( NULL, 6, 1 ) ) == NULL ) return ;
					w->jmp_addr = pit01_mv02_00 ;
					w->in_screen = 1 ;
					w->type0 = ew->type0 ;
					w->pl_type = ew->pl_type ;
					w->routine_3 = ew->routine_3 ;
					w->ef_w = ew->ef_w ;
					w->obj_no = *no ;
					w->obj = scene_head->obj[*no] ;
				}
				no ++ ;
			}
			gauge_pull( ew, pl_w->gauge_type ) ;
			break ;
		}
	}
}

/*--------------------------------------------------------------*/
/*			A model of the power gauge's frame, as it is		*/
/*--------------------------------------------------------------*/
static void pit01_mv02_00( PLAYER_WORK *ew )
{
}

#if defined( HOST_PORT ) && defined( TARGET_DC )
/*--------------------------------------------------------------*/
/*			A side's power gauge made again, by the groove it	*/
/*			has now: a tag brings in a fighter with another		*/
/*--------------------------------------------------------------*/
void gauge_rebuild( PLAYER_WORK *pl_w )
{
	static void ( *const made[] )( PLAYER_WORK *ew ) = {
		pit01_mv02, pit01_mv02_00, pit01_mv03,
		pit01_mv02_c0, pit01_mv02_c1, pit01_mv02_a0, pit01_mv02_a1, pit01_mv02_p0, pit01_mv02_p1,
		pit01_mv02_s0, pit01_mv02_s1, pit01_mv02_n0, pit01_mv02_n1, pit01_mv02_k0, pit01_mv02_k1,
	} ;
	PLAYER_WORK *w, *next ;
	int i ;

	for( w = Work_chain_top[6] ; w != NULL ; w = next ){
		next = w->work_next ;
		if( w->ef_w != pl_w ) continue ;
		for( i = 0 ; i < ( int )( sizeof made / sizeof made[0] ) && w->jmp_addr != made[i] ; i ++ ) ;
		if( i < ( int )( sizeof made / sizeof made[0] ) ) Push_work( w ) ;
	}
	if( ( w = Pull_work( NULL, 6, 1 ) ) == NULL ) return ;	/* as Pit01_set makes it */
	w->jmp_addr = pit01_mv02 ;
	w->ef_w = pl_w ;
	w->draw_type |= OBJ_POS ;
	w->type0 = w->type = pl_w->pl_id ;
	w->pl_type = pl_w->pl_type ;
	w->routine_3 = pl_w->gauge_type ;
}
#endif

/*--------------------------------------------------------------*/
/*			The C groove's level: its mark from the first		*/
/*			level on (kind 0), and the level's digit (kind 1)	*/
/*--------------------------------------------------------------*/
static void pit01_mv02_c0( PLAYER_WORK *ew )
{
	PLAYER_WORK *pl_w ;
	int lv ;

	pl_w = ew->ef_w ;
	if( !ew->type ){
		if( pl_w->sp_gauge >= 56 ){
			ew->in_screen = 1 ;
			lv = ew->type0 ? 10 : 0 ;
			ew->obj_no = lv + 80 ;
			ew->obj = scene_head->obj[( Sint16 )( lv + 80 )] ;
		} else {
			ew->in_screen = 0 ;
		}
	} else {
		lv = pl_w->sp_gauge / 56 ;
		if( lv == 0 ){
			ew->in_screen = 0 ;
		} else {
			ew->in_screen = 1 ;
			lv += ew->type0 ? 10 : 0 ;
			ew->obj_no = lv + 80 ;
			ew->obj = scene_head->obj[( Sint16 )( lv + 80 )] ;
		}
	}
}

/*--------------------------------------------------------------*/
/*			One of the C groove's three level bars (kind),		*/
/*			its light running while it is full					*/
/*--------------------------------------------------------------*/
static void pit01_mv02_c1( PLAYER_WORK *ew )
{
	static Float pos_x[3] = { -1.1519f, -3.8367f, -6.5186f } ;
	static Uint16 bar_min[3] = { 0, 56, 112 } ;
	PLAYER_WORK *pl_w ;
	Sint16 no ;

	pl_w = ew->ef_w ;
	if( ew->routine_0 == 0 ){
		ew->in_screen = 1 ;
		ew->routine_0 = 1 ;
		ew->routine_1 = 0 ;
		ew->draw_type |= OBJ_UV_SCROLL ;
	}
	no = ew->type0 ? ew->type + 86 : ew->type + 76 ;
	ew->scale.x = ( pl_w->sp_gauge - bar_min[ew->type] ) / 56.0f ;
	if( ew->scale.x >= 1.0f ) ew->scale.x = 1.0f ;
	else if( ew->scale.x < 0.0f ) ew->scale.x = 0.0f ;
	ew->obj_no = no ;
	ew->obj = scene_head->obj[no] ;
	ew->pos.x = pos_x[ew->type] ;
	if( ew->type0 ) ew->pos.x = -ew->pos.x ;
	switch( ew->routine_1 ){
	case 0 :
		if( pl_w->sp_gauge - bar_min[ew->type] - 56 >= 0 ){
			ew->routine_1 ++ ;
			ew->timer0 = 0 ;
			ew->scroll_u = 0.0f ;
			ew->scroll_v = 0.0f ;
		}
		break ;
	case 1 :
		if( pl_w->sp_gauge - bar_min[ew->type] - 56 < 0 ){
			ew->routine_1 = 0 ;
			ew->scroll_u = 0.0f ;
			break ;
		}
		ew->scroll_u = ew->timer0 * 0.025f ;
		if( ++ ew->timer0 >= 40 ) ew->timer0 = 0 ;
		break ;
	}
}

/*--------------------------------------------------------------*/
/*			The A groove's mark while its gauge is full			*/
/*--------------------------------------------------------------*/
static void pit01_mv02_a0( PLAYER_WORK *ew )
{
	PLAYER_WORK *pl_w ;
	int no ;

	pl_w = ew->ef_w ;
	if( ew->type ) return ;
	if( pl_w->sp_gauge >= 144 ){
		ew->in_screen = 1 ;
		no = ew->type0 ? 7 : 0 ;
		ew->obj_no = no + 100 ;
		ew->obj = scene_head->obj[( Sint16 )( no + 100 )] ;
	} else {
		ew->in_screen = 0 ;
	}
}

/*--------------------------------------------------------------*/
/*			The A groove's bar, flashing while it is full		*/
/*--------------------------------------------------------------*/
static void pit01_mv02_a1( PLAYER_WORK *ew )
{
	PLAYER_WORK *pl_w ;
	int no ;

	pl_w = ew->ef_w ;
	no = ew->type0 ? 7 : 0 ;
	switch( ew->routine_0 ){
	case 0 :
		ew->in_screen = 1 ;
		ew->routine_0 ++ ;
		ew->draw_type |= OBJ_UV_SCROLL ;
		ew->scroll_u = 0.5f ;
		ew->scroll_v = 0.0f ;
		ew->obj_no = no + 96 ;
		ew->obj = scene_head->obj[( Sint16 )( no + 96 )] ;
		break ;
	case 1 :
		if( pl_w->sp_gauge >= 144 ){
			ew->routine_0 ++ ;
			ew->scroll_u = 0.0f ;
			ew->timer0 = 0 ;
		} else {
			ew->scroll_u = ( 1.0f - pl_w->sp_gauge / 144.0f ) * 0.5f ;
		}
		break ;
	case 2 :
		if( pl_w->sp_gauge < 144 ){
			ew->obj_no = no + 96 ;
			ew->obj = scene_head->obj[( Sint16 )( no + 96 )] ;
			ew->routine_0 = 1 ;
			ew->scroll_u = 0.5f ;
			ew->scroll_v = 0.0f ;
		} else {
			ew->scroll_v = ( ew->timer0 / 5 & 1 ) * 0.004f ;
			if( ++ ew->timer0 >= 40 ) ew->timer0 = 0 ;
		}
		break ;
	}
}

/*--------------------------------------------------------------*/
/*			The P groove's mark while its gauge is full			*/
/*--------------------------------------------------------------*/
static void pit01_mv02_p0( PLAYER_WORK *ew )
{
	PLAYER_WORK *pl_w ;
	int no ;

	pl_w = ew->ef_w ;
	if( pl_w->sp_gauge >= 192 ){
		ew->in_screen = 1 ;
		no = ew->type0 ? 6 : 0 ;
		ew->obj_no = no + 113 ;
		ew->obj = scene_head->obj[( Sint16 )( no + 113 )] ;
	} else {
		ew->in_screen = 0 ;
	}
}

/*--------------------------------------------------------------*/
/*			The P groove's bar, its light running while it is	*/
/*			full												*/
/*--------------------------------------------------------------*/
static void pit01_mv02_p1( PLAYER_WORK *ew )
{
	PLAYER_WORK *pl_w ;
	int no ;
	int no2 ;

	pl_w = ew->ef_w ;
	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		ew->in_screen = 1 ;
		ew->draw_type |= OBJ_UV_SCROLL ;
		ew->scroll_u = 0.5f ;
		ew->scroll_v = 0.0f ;
		no = ew->type0 ? 116 : 110 ;
		ew->obj_no = no ;
		ew->obj = scene_head->obj[( Sint16 )no] ;
		break ;
	case 1 :
		if( pl_w->sp_gauge >= 192 ){
			ew->routine_0 ++ ;
			ew->scroll_u = 0.0f ;
			ew->scroll_u = -0.005f ;
			ew->timer0 = 0 ;
			no = ew->type0 ? 116 : 110 ;
			ew->obj_no = no2 = no + 1 ;
			ew->obj = scene_head->obj[no2] ;
		} else {
			ew->scroll_u = ( 1.0f - pl_w->sp_gauge / 192.0f ) * 0.5f ;
		}
		break ;
	case 2 :
		if( pl_w->sp_gauge < 192 ){
			ew->routine_0 = 0 ;
			ew->scroll_u = 0.5f ;
			ew->scroll_v = 0.0f ;
		} else {
			ew->scroll_u = ew->timer0 * 0.025f ;
			if( ++ ew->timer0 >= 40 ) ew->timer0 = 0 ;
		}
		break ;
	}
}

/*--------------------------------------------------------------*/
/*			The S groove's mark: lit while its gauge is at		*/
/*			its max												*/
/*--------------------------------------------------------------*/
static void pit01_mv02_s0( PLAYER_WORK *ew )
{
	PLAYER_WORK *pl_w ;
	int n ;

	pl_w = ew->ef_w ;
	n = ew->type0 ? 6 : 0 ;
	switch( ew->routine_0 ){
	case 0 :
		ew->in_screen = 1 ;
	case 1 :
		if( pl_w->power_up_flag ){
			ew->obj_no = n + 125 ;
			ew->obj = scene_head->obj[( Sint16 )( n + 125 )] ;
			ew->routine_0 ++ ;
		} else {
			ew->obj_no = n + 124 ;
			ew->obj = scene_head->obj[( Sint16 )( n + 124 )] ;
		}
		break ;
	case 2 :
		if( !pl_w->power_up_flag ) ew->routine_0 = 1 ;
		break ;
	}
}

/*--------------------------------------------------------------*/
/*			The S groove's bar									*/
/*--------------------------------------------------------------*/
static void pit01_mv02_s1( PLAYER_WORK *ew )
{
	PLAYER_WORK *pl_w ;
	int no ;

	pl_w = ew->ef_w ;
	ew->in_screen = 1 ;
	if( ew->type0 ) no = 128 ;
	else no = 122 ;
	ew->scale.x = pl_w->sp_gauge / 100.0f ;
	if( ew->scale.x >= 1.0f ) ew->scale.x = 1.0f ;
	else if( ew->scale.x < 0.0f ) ew->scale.x = 0.0f ;
	ew->obj_no = no ;
	ew->obj = scene_head->obj[no] ;
	ew->pos.x = -1.405f ;
	if( ew->type0 ) ew->pos.x = -ew->pos.x ;
}

/*--------------------------------------------------------------*/
/*			The N groove's stocks: its mark while all three		*/
/*			are full (kind 0), and each stock's lamp, the first	*/
/*			row glowing and the second's swelling (kinds 1 to 6)	*/
/*--------------------------------------------------------------*/
static void pit01_mv02_n0( PLAYER_WORK *ew )
{
	static Float lamp_x[6] = { 0.0f, -0.51f, -1.02f, 2.748f, 3.258f, 3.768f } ;
	static Float lamp2_x[6] = { -1.3739f, -1.8839f, -2.3939f, 1.3741f, 1.8841f, 2.3941f } ;
	PLAYER_WORK *pl_w ;
	int ofs ;

	pl_w = ew->ef_w ;
	if( ew->type == 0 ){
		ew->in_screen = 1 ;
		ofs = ew->type0 ? 10 : 0 ;
		if( pl_w->sp_gauge >= 216 ){
			ew->obj_no = ofs + 137 ;
			ew->obj = scene_head->obj[( Sint16 )( ofs + 137 )] ;
		} else {
			ew->obj_no = ofs + 136 ;
			ew->obj = scene_head->obj[( Sint16 )( ofs + 136 )] ;
		}
		return ;
	}
	if( ew->routine_0 == 0 ){
		if( pl_w->sp_gauge / 72 < ( ew->type - 1 ) % 3 + 1 ){
			ew->in_screen = 0 ;
			return ;
		}
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->draw_type |= OBJ_POS ;
		ew->in_screen = 1 ;
		if( ( ew->type - 1 ) / 3 == 0 ){
			ew->draw_type |= OBJ_FADE ;
			ew->obj_no = 139 ;
			ew->obj = scene_head->obj[139] ;
			ew->pos.x = lamp_x[ew->type0 * 3 + ( ew->type - 1 ) % 3] ;
			ew->col.r = 0.1875f ;
			ew->col.g = 0.0f ;
			ew->col.b = 0.0f ;
			ew->spd.x = 0.05078125f ;
			ew->spd.y = 0.01171875f ;
			ew->timer0 = 16 ;
		} else {
			ew->obj_no = 235 ;
			ew->obj = scene_head->obj[235] ;
			ew->pos.x = lamp2_x[ew->type0 * 3 + ( ew->type - 1 ) % 3] ;
#ifdef TARGET_DC
			ew->pos.y = Sys->monitor_type ? -6.2323f : -6.7323f ;	/* higher on a television */
#else
			ew->pos.y = -6.7323f ;
#endif
			ew->scale.x = 0.0f ;
			ew->scale.y = 0.0f ;
			ew->scale.z = 1.0f ;
			ew->draw_type |= OBJ_SCALE | OBJ_FADE ;
			ew->col.r = 1.0f ;
			ew->col.g = 1.0f ;
			ew->col.b = 1.0f ;
			ew->timer1 = 12 ;
			ew->timer0 = 4 ;
			ew->spd.x = 1.0f / ew->timer0 ;
		}
		return ;
	}
	if( ( ew->type - 1 ) / 3 == 0 ){
		if( ew->routine_1 == 0 ){
			ew->col.r += ew->spd.x ;
			ew->col.g += ew->spd.y ;
			if( -- ew->timer0 < 0 ){
				ew->timer0 = 16 ;
				ew->routine_1 ^= 1 ;
				ew->col.r = 1.0f ;
				ew->col.g = 0.1875f ;
			}
		} else {
			ew->col.r -= ew->spd.x ;
			ew->col.g -= ew->spd.y ;
			if( -- ew->timer0 < 0 ){
				ew->timer0 = 16 ;
				ew->routine_1 ^= 1 ;
				ew->col.r = 0.1875f ;
				ew->col.g = 0.0f ;
			}
		}
	} else {
		switch( ew->routine_1 ){
		case 0 :
			if( -- ew->timer1 <= 0 ){
				ew->routine_1 ++ ;
				ew->timer0 = 4 ;
			}
			break ;
		case 1 :
			ew->scale.x += ew->spd.x ;
			ew->scale.y += ew->spd.x ;
			if( -- ew->timer0 < 0 ){
				ew->timer0 = 16 ;
				ew->routine_1 ++ ;
				ew->scale.x = 0.0f ;
				ew->scale.y = 0.0f ;
			}
			break ;
		case 2 :
			if( -- ew->timer0 < 0 ){
				ew->routine_1 = 0 ;
				ew->timer0 = 4 ;
				ew->timer1 = 12 ;
			}
			break ;
		}
	}
	if( pl_w->sp_gauge / 72 < ( ew->type - 1 ) % 3 + 1 ){
		ew->routine_0 = 0 ;
		ew->in_screen = 0 ;
	}
}

/*--------------------------------------------------------------*/
/*			The N groove's bars: the stock filling (kind 0),	*/
/*			the mark of its power-up (kind 1), and the bar of	*/
/*			the power-up's time left (kind 2)					*/
/*--------------------------------------------------------------*/
static void pit01_mv02_n1( PLAYER_WORK *ew )
{
	static Uint16 bar_min[3] = { 0, 48, 96 } ;	/* not used */
	PLAYER_WORK *pl_w ;
	Sint16 no ;
	int no2, k ;

	pl_w = ew->ef_w ;
	if( ew->type == 0 ){
		ew->in_screen = 1 ;
		no = ew->type0 ? 144 : 134 ;
		if( pl_w->sp_gauge == 216 ){
			ew->scale.x = 1.0f ;
		} else {
			ew->scale.x = pl_w->sp_gauge % 72 / 72.0f ;
			if( ew->scale.x >= 1.0f ) ew->scale.x = 1.0f ;
			else if( ew->scale.x < 0.0f ) ew->scale.x = 0.0f ;
		}
		ew->obj_no = no ;
		ew->obj = scene_head->obj[no] ;
		ew->pos.x = -2.8491f ;
		if( ew->type0 ) ew->pos.x = -ew->pos.x ;
	} else if( ew->type == 1 ){
		ew->in_screen = 0 ;
		if( pl_w->power_up_flag ){
			ew->in_screen = 1 ;
			no = ew->type0 ? 150 : 140 ;
			ew->obj_no = no ;
			ew->obj = scene_head->obj[no] ;
		}
	} else if( ew->routine_0 == 0 ){
		ew->in_screen = 0 ;
		if( pl_w->power_up_flag == 0 ) return ;
		ew->routine_0 ++ ;
		ew->timer0 = pl_w->power_up_flag ;
		no2 = ew->type0 ? 150 : 140 ;
		ew->obj_no = k = no2 + 1 ;
		ew->obj = scene_head->obj[k] ;
		ew->in_screen = 1 ;
		ew->pos.x = -1.135f ;
		if( ew->type0 ) ew->pos.x = -ew->pos.x ;
	} else {
		if( pl_w->power_up_flag ){
			ew->in_screen = 1 ;
			ew->scale.x = ( Float )pl_w->power_up_flag / ew->timer0 ;
		} else {
			ew->routine_0 = 0 ;
		}
	}
}

/*--------------------------------------------------------------*/
/*			The K groove's rage: its mark swelling and			*/
/*			throbbing while the rage lasts (kind 0), and the	*/
/*			rage's flames (kind 1)								*/
/*--------------------------------------------------------------*/
static void pit01_mv02_k0( PLAYER_WORK *ew )
{
	PLAYER_WORK *pl_w ;
	int ofs, k ;

	pl_w = ew->ef_w ;
	if( !ew->type ){
		ofs = ew->type0 ? 12 : 0 ;
		switch( ew->routine_0 ){
		case 0 :
			ew->in_screen = 1 ;
			ew->draw_type |= OBJ_POS | OBJ_SCALE ;
			ew->pos.x = 0.0f ;
			ew->pos.y = 0.0f ;
			ew->obj_no = ofs + 156 ;
			ew->obj = scene_head->obj[( Sint16 )( ofs + 156 )] ;	/* the number as obj_no holds it */
		case 1 :
			if( pl_w->power_up_flag == 0 ) break ;
			ew->routine_0 ++ ;
			ew->obj_no = k = ofs + 157 ;
			ew->obj = scene_head->obj[k] ;
			ew->pos.x = -7.98f ;
#ifdef TARGET_DC
			ew->pos.y = Sys->monitor_type ? -6.63f : -7.13f ;	/* higher on a television */
#else
			ew->pos.y = -7.13f ;
#endif
			if( ew->type0 ) ew->pos.x = -ew->pos.x ;
			ew->timer0 = 8 ;
			ew->spd.x = 0.14999998f / ew->timer0 ;
			ew->scale.x = 0.85f ;
			ew->scale.y = 0.85f ;
		case 2 :
			if( pl_w->power_up_flag ){
				if( ew->timer0 ){
					ew->timer0 -- ;
					ew->scale.x += ew->spd.x ;
					ew->scale.y += ew->spd.x ;
				} else {
					ew->routine_0 ++ ;
					ew->scale.x = ew->scale.y = 1.0f ;
					ew->timer0 = 60 ;
					ew->spd.x = 0.15f / ew->timer0 ;
				}
			} else {
				ew->scale.x = ew->scale.y = 1.0f ;
				ew->routine_0 = 1 ;
				ew->obj_no = ofs + 156 ;
				ew->obj = scene_head->obj[( Sint16 )( ofs + 156 )] ;
				ew->pos.x = 0.0f ;
				ew->pos.y = 0.0f ;
			}
			break ;
		case 3 :
			if( pl_w->power_up_flag ){
				ew->scale.x += ew->spd.x ;
				ew->scale.y += ew->spd.x ;
				if( -- ew->timer0 <= 0 ){
					ew->timer0 = 60 ;
					ew->spd.x = -ew->spd.x ;
				}
			} else {
				ew->scale.x = ew->scale.y = 1.0f ;
				ew->routine_0 = 1 ;
				ew->obj_no = ofs + 156 ;
				ew->obj = scene_head->obj[( Sint16 )( ofs + 156 )] ;
				ew->pos.x = 0.0f ;
				ew->pos.y = 0.0f ;
			}
			break ;
		}
	} else if( ew->routine_0 == 0 ){
		ew->in_screen = 0 ;
		if( pl_w->power_up_flag == 0 ) return ;
		ew->in_screen = 0 ;
		ew->routine_0 ++ ;
		ew->timer0 = 0 ;
		ew->timer1 = 0 ;
		ew->utimer = 8 ;
		k = ew->type0 ? 12 : 0 ;
		ew->obj_no = k + 158 ;
		ew->obj = scene_head->obj[( Sint16 )( k + 158 )] ;
		pl_k_stock_sd( pl_w ) ;
	} else {
		if( pl_w->power_up_flag == 0 ){
			ew->routine_0 = 0 ;
			return ;
		}
		else if( !ew->utimer ) ew->in_screen = 1 ;
		else ew->utimer -- ;
		ew->timer0 ++ ;
		ew->timer0 &= 3 ;
		if( ew->timer0 == 0 ){
			ew->timer1 = ew->timer1 + 1 ;
			ew->timer1 = ew->timer1 % 6 ;
			ofs = ew->type0 ? 12 : 0 ;
			ew->obj_no = ew->timer1 + ofs + 158 ;
			ew->obj = scene_head->obj[ofs + 158 + ew->timer1] ;
		}
	}
}

/*--------------------------------------------------------------*/
/*			The K groove's bar: the rage gauge, and while the	*/
/*			rage lasts its time left							*/
/*--------------------------------------------------------------*/
static void pit01_mv02_k1( PLAYER_WORK *ew )
{
	PLAYER_WORK *pl_w ;
	int no ;

	pl_w = ew->ef_w ;
	ew->in_screen = 1 ;
	if( ew->type0 ) no = 166 ;
	else no = 154 ;
	if( !pl_w->power_up_flag ) ew->scale.x = pl_w->sp_gauge / 72.0f ;
	else ew->scale.x = pl_w->power_up_flag / 1080.0f ;
	if( ew->scale.x >= 1.0f ) ew->scale.x = 1.0f ;
	else if( ew->scale.x < 0.0f ) ew->scale.x = 0.0f ;
	ew->obj_no = no ;
	ew->obj = scene_head->obj[( Sint16 )no] ;
	ew->pos.x = -1.1955f ;
	if( ew->type0 ) ew->pos.x = -ew->pos.x ;
}

/*--------------------------------------------------------------*/
/*			The groove's name, by the groove and the side; a	*/
/*			name of its own for pl_ism_flag 6 and 7				*/
/*--------------------------------------------------------------*/
#ifdef HOST_PORT
extern Sint8 ex_pick[2] ;
extern void ex_label( int k, Float cx, Float y, Float z, Float height, Uint32 argb ) ;
#endif
static void pit01_mv03( PLAYER_WORK *ew )
{
	static Uint16 name_no[6 * 2] = {
		74, 84, 94, 101, 108, 114, 120, 126, 132, 142, 152, 164,
	} ;
	static Float name_x[2 * 2] = { 0.0f, 5.1f, 0.0f, 5.15f } ;
	PLAYER_WORK *pl_w ;

	pl_w = ew->ef_w ;
#ifdef HOST_PORT	/* the third to the eighth EX groove: no model, its name drawn each frame */
	if( ( pl_w->pl_ism_flag == 6 || pl_w->pl_ism_flag == 7 ) && pl_w->gauge_type != -1 && ex_pick[pl_w->pl_id] >= 2 ){
		ew->in_screen = 0 ;
		ex_label( ex_pick[pl_w->pl_id], pl_w->pl_id ? 400.0f : 244.0f, 437.0f, 3.0f, 12.0f, 0 ) ;
		return ;
	}
#endif
	if( ew->routine_0 != 0 ) return ;
	ew->routine_0 ++ ;
	ew->in_screen = 1 ;
	ew->draw_type |= OBJ_POS ;
	if( pl_w->gauge_type == -1 ){
		Push_work( ew ) ;
		return ;
	}
	if( pl_w->pl_ism_flag == 6 || pl_w->pl_ism_flag == 7 ){
		int k = pl_w->pl_ism_flag - 6 ;

#ifdef HOST_PORT
		k = ex_pick[pl_w->pl_id] ;
#endif
		ew->pos.x = name_x[k * 2 + pl_w->pl_id] ;
		ew->obj_no = k + 97 ;
		ew->obj = scene_head->obj[k + 97] ;
	} else {
		ew->obj_no = name_no[pl_w->gauge_type * 2 + pl_w->pl_id] ;
		ew->obj = scene_head->obj[name_no[pl_w->gauge_type * 2 + pl_w->pl_id]] ;
	}
}
