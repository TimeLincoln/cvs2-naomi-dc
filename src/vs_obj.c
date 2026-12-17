/* The versus screen's models, run by their kinds: most move along their keys, some flash, flicker or
   throw lights. */
#include "system.h"
#include "nl.h"
#include "work.h"
#include "scr.h"
#include "player.h"
#include "select.h"
#include "vs.h"

/* the value a part t of the way from a to b */
#define VS_LERP( a, b, t )	( ( a ) + ( ( b ) - ( a ) ) * ( t ) )

#if defined( HOST_PORT ) && defined( TARGET_DC )
#define TAG_ON	host_tag
#else
#define TAG_ON	0
#endif
/* a fight of one on each side: on the Dreamcast, always in survival, training and the replays */
#ifdef TARGET_DC
extern int surv_fallen( PLAYER_WORK *pl, int slot ) ;	/* a ratio run's fallen member (surv.c) */
#define VS_SINGLE	( ( Sys->cs_mode_flag == HOME_SURVIVAL && !surv_team ) || ( Sys->cs_mode_flag == HOME_TRAINING && !TAG_ON ) || Sys->cs_mode_flag == HOME_REPLAY \
			|| ( Sys->cs_mode_flag == HOME_ARCADE && Sys->battle_type == BATTLE_SINGLE ) || ( Sys->cs_mode_flag == HOME_VERSUS && Sys->battle_type == BATTLE_SINGLE ) )
#else
#define VS_SINGLE	( Sys->battle_type == BATTLE_SINGLE )
#endif

static void get_tbl_num( PLAYER_WORK *w, Sint16 *key ) ;
static void get_seq_idx( PLAYER_WORK *w, Sint16 *key ) ;
static void dm03_tbl_set( PLAYER_WORK *w, Sint16 no ) ;
static void dm03_pos_set( PLAYER_WORK *w ) ;
static void dm03_ang_set( PLAYER_WORK *w ) ;
static void dm03_scl_set( PLAYER_WORK *w ) ;
static void dm03_alp_set( PLAYER_WORK *w ) ;
static void dm03_id00( PLAYER_WORK *w ) ;
static void dm03_id00_init( PLAYER_WORK *w ) ;
static void dm03_id00_move( PLAYER_WORK *w ) ;
static void dm03_id01( PLAYER_WORK *w ) ;
static void dm03_id01_init( PLAYER_WORK *w ) ;
static void dm03_id01_move( PLAYER_WORK *w ) ;
static void dm03_id02( PLAYER_WORK *w ) ;
static void dm03_id02_init( PLAYER_WORK *w ) ;
static void dm03_id02_move( PLAYER_WORK *w ) ;
static void dm03_id03( PLAYER_WORK *w ) ;
static void dm03_id03_init( PLAYER_WORK *w ) ;
static void dm03_id03_move( PLAYER_WORK *w ) ;
static void dm03_id04( PLAYER_WORK *w ) ;
static void dm03_id04_init( PLAYER_WORK *w ) ;
static void dm03_id04_move( PLAYER_WORK *w ) ;
static void dm03_id05( PLAYER_WORK *w ) ;
static void dm03_id05_init( PLAYER_WORK *w ) ;
static void dm03_id05_move( PLAYER_WORK *w ) ;
static void dm03_id06( PLAYER_WORK *w ) ;
static void id06_uv_set( PLAYER_WORK *w ) ;
static void dm03_id06_init( PLAYER_WORK *w ) ;
static void dm03_id06_move( PLAYER_WORK *w ) ;
static void dm03_id07( PLAYER_WORK *w ) ;
static void dm03_id07_init( PLAYER_WORK *w ) ;
static void dm03_id07_move( PLAYER_WORK *w ) ;
static void dm03_id08( PLAYER_WORK *w ) ;
static void dm03_id08_init( PLAYER_WORK *w ) ;
static void dm03_id08_move( PLAYER_WORK *w ) ;
static void dm03_id09( PLAYER_WORK *w ) ;
static void dm03_id09_init( PLAYER_WORK *w ) ;
static void dm03_id09_move( PLAYER_WORK *w ) ;
static void dm03_id0a( PLAYER_WORK *w ) ;
static void dm03_id0a_init( PLAYER_WORK *w ) ;
static void dm03_id0a_move( PLAYER_WORK *w ) ;
static void dm03_id0b( PLAYER_WORK *w ) ;
static void dm03_id0b_init( PLAYER_WORK *w ) ;
static void dm03_id0b_move( PLAYER_WORK *w ) ;
static void dm03_id0c( PLAYER_WORK *w ) ;
static void dm03_id0c_init( PLAYER_WORK *w ) ;
static void dm03_id0c_move( PLAYER_WORK *w ) ;
static void dm03_id0d( PLAYER_WORK *w ) ;
static void dm03_id0d_init( PLAYER_WORK *w ) ;
static void dm03_id0d_move( PLAYER_WORK *w ) ;
static void dm03_id0e( PLAYER_WORK *w ) ;
static void dm03_id0e_init( PLAYER_WORK *w ) ;
static void dm03_id0e_move( PLAYER_WORK *w ) ;
static void dm03_id0f( PLAYER_WORK *w ) ;
static void dm03_id0f_init( PLAYER_WORK *w ) ;
static void dm03_id0f_move( PLAYER_WORK *w ) ;
static void dm03_id10( PLAYER_WORK *w ) ;
static void dm03_id10_init( PLAYER_WORK *w ) ;
static void dm03_id10_move( PLAYER_WORK *w ) ;
static void dm03_id11( PLAYER_WORK *w ) ;
static void dm03_id11_move( PLAYER_WORK *w ) ;
static void dm03_id12( PLAYER_WORK *w ) ;
static void dm03_id12_init( PLAYER_WORK *w ) ;
static void dm03_id12_move( PLAYER_WORK *w ) ;

/*--------------------------------------------------------------*/
/*			A model's keys, counted								*/
/*--------------------------------------------------------------*/
static void get_tbl_num( PLAYER_WORK *w, Sint16 *key )
{
	Sint32 i ;
	Sint32 n ;

	for( i = 0 ; ; i ++ ) if( key[i] == 0 || key[i] == -1 ) break ;
	n = i ;
	if( !i ) while( 1 ) ;		/* a model with no keys */
	VS_WK( w )->keys = n - 1 ;
}

/*--------------------------------------------------------------*/
/*			The key the screen's frame is in (dir), the			*/
/*			frames into it (timer0) and its length (timer1)		*/
/*--------------------------------------------------------------*/
static void get_seq_idx( PLAYER_WORK *w, Sint16 *key )
{
	Sint32 i ;

	if( Sys->cnt_3 < key[0] ){
		w->timer1 = key[0] - VS_WK( w )->start ;
		w->timer0 = Sys->cnt_3 - VS_WK( w )->start ;
		w->dir = 0 ;
	} else {
		for( i = 0 ; i < VS_WK( w )->keys ; i ++ ){
			if( Sys->cnt_3 >= key[i] && Sys->cnt_3 < *( key + i + 1 ) ){
				w->timer0 = Sys->cnt_3 - key[i] ;
				w->timer1 = *( key + i + 1 ) - key[i] ;
				w->dir = i + 1 ;
				return ;
			}
		}
		w->dir = VS_WK( w )->keys ;
		w->timer1 = Sys->cnt_3 ;
		w->timer0 = Sys->cnt_3 ;
	}
}

/*--------------------------------------------------------------*/
/*			A model put at its key no							*/
/*--------------------------------------------------------------*/
static void dm03_tbl_set( PLAYER_WORK *w, Sint16 no )
{
	w->pos = vs_pos_tbl[w->type][no] ;
	if( w->type0 != 0xff ) w->rot = vs_rot_tbl[w->type0][no] ;
	else {
		w->rot.x = 0.0f ;
		w->rot.y = 0.0f ;
		w->rot.z = 0.0f ;
	}
}

/*--------------------------------------------------------------*/
/*			A model's place between its keys					*/
/*--------------------------------------------------------------*/
static void dm03_pos_set( PLAYER_WORK *w )
{
	VEC3 *now, *next ;
	Float t ;

	now = &vs_pos_tbl[w->type][w->dir] ;
	next = &vs_pos_tbl[w->type][w->dir + 1] ;
	t = ( Float )w->timer0 / w->timer1 ;
	w->pos.x = VS_LERP( now->x, next->x, t ) ;
	w->pos.y = VS_LERP( now->y, next->y, t ) ;
	w->pos.z = VS_LERP( now->z, next->z, t ) ;
}

/*--------------------------------------------------------------*/
/*			Its turn											*/
/*--------------------------------------------------------------*/
static void dm03_ang_set( PLAYER_WORK *w )
{
	VEC3 *now, *next ;
	Float t ;

	if( w->type0 != 0xff ){
		now = &vs_rot_tbl[w->type0][w->dir] ;
		next = &vs_rot_tbl[w->type0][w->dir + 1] ;
		t = ( Float )w->timer0 / w->timer1 ;
		w->rot.x = VS_LERP( now->x, next->x, t ) ;
		w->rot.y = VS_LERP( now->y, next->y, t ) ;
		w->rot.z = VS_LERP( now->z, next->z, t ) ;
	} else {
		w->rot.x = 0.0f ;
		w->rot.y = 0.0f ;
		w->rot.z = 0.0f ;
	}
}

/*--------------------------------------------------------------*/
/*			Its size											*/
/*--------------------------------------------------------------*/
static void dm03_scl_set( PLAYER_WORK *w )
{
	VEC3 *now, *next ;
	Float t ;

	now = &vs_rot_tbl[w->type0][w->dir] ;
	next = &vs_rot_tbl[w->type0][w->dir + 1] ;
	t = ( Float )w->timer0 / w->timer1 ;
	w->scale.x = VS_LERP( now->x, next->x, t ) ;
	w->scale.y = VS_LERP( now->y, next->y, t ) ;
	w->scale.z = VS_LERP( now->z, next->z, t ) ;
}

/*--------------------------------------------------------------*/
/*			Its fade											*/
/*--------------------------------------------------------------*/
static void dm03_alp_set( PLAYER_WORK *w )
{
	Float *now, *next ;
	Float t ;

	now = &vs_fade_tbl[VS_WK( w )->fade][w->dir] ;
	next = &vs_fade_tbl[VS_WK( w )->fade][w->dir + 1] ;
	t = ( Float )w->timer0 / w->timer1 ;
	w->col.a = VS_LERP( *now, *next, t ) ;
}

/*==============================================================*/
/*			A model of the screen, run by its kind				*/
/*==============================================================*/
void vs_obj_move( PLAYER_WORK *w )
{
	static void ( *vs_obj_jmp[] )( PLAYER_WORK *w ) = {
		dm03_id00, dm03_id01, dm03_id02, dm03_id03, dm03_id04, dm03_id05, dm03_id06, dm03_id07, dm03_id08, dm03_id09,
		dm03_id0a, dm03_id0b, dm03_id0c, dm03_id0d, dm03_id0e, dm03_id0f, dm03_id10, dm03_id11, dm03_id12,
	} ;

	vs_obj_jmp[w->id]( w ) ;
}

/*==============================================================*/
/*			Kind 0: moved and turned along its keys				*/
/*==============================================================*/
static void dm03_id00( PLAYER_WORK *w )
{
	static void ( *dm03_id00_jmp[] )( PLAYER_WORK *w ) = { dm03_id00_init, dm03_id00_move, } ;

	dm03_id00_jmp[w->routine_0]( w ) ;
}
static void dm03_id00_init( PLAYER_WORK *w )
{
	if( Sys->cnt_3 < w->timer0 ) return ;
	if( VS_SINGLE && w->obj_no == 5 ){
		Push_work( w ) ;
		return ;
	}
	get_tbl_num( w, VS_WK( w )->key ) ;
	w->in_screen = 1 ;
	w->routine_0 ++ ;
	get_seq_idx( w, VS_WK( w )->key ) ;
	dm03_pos_set( w ) ;
	dm03_ang_set( w ) ;
}

static void dm03_id00_move( PLAYER_WORK *w )
{
	Sint16 *key ;

	if( w->obj_no == 5 && Sys->cnt_3 > 175 ){
		Push_work( w ) ;
		return ;
	}
	get_seq_idx( w, VS_WK( w )->key ) ;
	dm03_pos_set( w ) ;
	dm03_ang_set( w ) ;
	w->in_screen = 1 ;
	if( w->timer0 == w->timer1 ){
		key = VS_WK( w )->key ;
		if( key[w->dir + 1] < 0 ) Push_work( w ) ;
	}
}

/*==============================================================*/
/*			Kind 1: a plate whose texture slides in, then		*/
/*			flickers											*/
/*==============================================================*/
static void dm03_id01( PLAYER_WORK *w )
{
	static void ( *vs_obj1_jmp[] )( PLAYER_WORK *w ) = { dm03_id01_init, dm03_id01_move, } ;

	vs_obj1_jmp[w->routine_0]( w ) ;
}
static void dm03_id01_init( PLAYER_WORK *w )
{
	if( Sys->cnt_3 < w->timer0 ) return ;
	if( VS_SINGLE ){
		Push_work( w ) ;
		return ;
	}
	w->in_screen = 1 ;
	w->routine_0 ++ ;
	w->routine_1 = 0 ;
	w->draw_type &= ~( OBJ_ROT_X | OBJ_ROT_Y | OBJ_ROT_Z ) ;
	w->draw_type |= OBJ_UV_SCROLL ;
	w->timer0 = Sys->cnt_3 - 28 ;
	w->timer1 = 11 ;
	dm03_id01_move( w ) ;
}

static void dm03_id01_move( register PLAYER_WORK *w )
{
	Float t ;

	if( Sys->cnt_3 > 54 ){
		Push_work( w ) ;
		return ;
	}
	switch( w->routine_1 ){
	case 0:
		if( Sys->cnt_3 >= 39 ){
			w->routine_1 ++ ;
			w->scroll_v = 0.5f ;
		} else {
			w->timer0 = Sys->cnt_3 - 28 ;
			t = ( Float )w->timer0 / w->timer1 ;
			w->scroll_v = VS_LERP( 0.0f, 0.5f, t ) ;
		}
		break ;
	case 1:
		w->in_screen = !( Sys->cnt_3 & 4 ) ;
		break ;
	}
}

/*==============================================================*/
/*			Kind 2: put at its first key						*/
/*==============================================================*/
static void dm03_id02( PLAYER_WORK *w )
{
	static void ( *dm03_id02_jmp[] )( PLAYER_WORK *w ) = { dm03_id02_init, dm03_id02_move, } ;

	dm03_id02_jmp[w->routine_0]( w ) ;
}
static void dm03_id02_init( PLAYER_WORK *w )
{
	if( Sys->cnt_3 < w->timer0 ) return ;
	if( VS_SINGLE ){
		if( w->obj_no == 7 || w->obj_no == 8 || w->obj_no == 103 || w->obj_no == 104 ){
			Push_work( w ) ;
			return ;
		}
	}
	w->in_screen = 1 ;
	w->routine_0 ++ ;
	dm03_tbl_set( w, 0 ) ;
}

static void dm03_id02_move( PLAYER_WORK *w )
{
	if( ( w->obj_no == 7 || w->obj_no == 8 || w->obj_no == 103 || w->obj_no == 104 ) && Sys->cnt_3 > 175 )
		Push_work( w ) ;
}

/*==============================================================*/
/*			Kind 3: moved and sized along its keys				*/
/*==============================================================*/
static void dm03_id03( PLAYER_WORK *w )
{
	static void ( *dm03_id03_jmp[] )( PLAYER_WORK *w ) = { dm03_id03_init, dm03_id03_move, } ;

	dm03_id03_jmp[w->routine_0]( w ) ;
}
static void dm03_id03_init( PLAYER_WORK *w )
{
	if( Sys->cnt_3 < w->timer0 ) return ;
	get_tbl_num( w, VS_WK( w )->key ) ;
	w->in_screen = 1 ;
	w->routine_0 ++ ;
	w->draw_type &= ~( OBJ_ROT_X | OBJ_ROT_Y | OBJ_ROT_Z ) ;
	w->draw_type |= OBJ_SCALE ;
	get_seq_idx( w, VS_WK( w )->key ) ;
	dm03_pos_set( w ) ;
	dm03_scl_set( w ) ;
}

static void dm03_id03_move( PLAYER_WORK *w )
{
	Sint16 *key ;

	get_seq_idx( w, VS_WK( w )->key ) ;
	dm03_pos_set( w ) ;
	dm03_scl_set( w ) ;
	w->in_screen = 1 ;
	if( w->timer0 == w->timer1 ){
		key = VS_WK( w )->key ;
		if( key[w->dir + 1] < 0 ) Push_work( w ) ;
	}
}

/*==============================================================*/
/*			Kind 4: moved, sized and faded along its keys		*/
/*==============================================================*/
static void dm03_id04( PLAYER_WORK *w )
{
	static void ( *vs_obj4_jmp[] )( PLAYER_WORK *w ) = { dm03_id04_init, dm03_id04_move, } ;

	vs_obj4_jmp[w->routine_0]( w ) ;
}
static void dm03_id04_init( PLAYER_WORK *w )
{
	if( Sys->cnt_3 < w->timer0 ) return ;
	get_tbl_num( w, VS_WK( w )->key ) ;
	w->in_screen = 1 ;
	w->routine_0 ++ ;
	w->draw_type &= ~( OBJ_ROT_X | OBJ_ROT_Y | OBJ_ROT_Z ) ;
	w->draw_type |= OBJ_SCALE | OBJ_TRNSL ;
	get_seq_idx( w, VS_WK( w )->key ) ;
	dm03_pos_set( w ) ;
	dm03_scl_set( w ) ;
	dm03_alp_set( w ) ;
}

static void dm03_id04_move( PLAYER_WORK *w )
{
	Sint16 *key ;

	get_seq_idx( w, VS_WK( w )->key ) ;
	dm03_pos_set( w ) ;
	dm03_scl_set( w ) ;
	dm03_alp_set( w ) ;
	w->in_screen = 1 ;
	if( w->timer0 == w->timer1 ){
		key = VS_WK( w )->key ;
		if( key[w->dir + 1] < 0 ) Push_work( w ) ;
	}
}

/*==============================================================*/
/*			Kind 5: the stage's name, faded along its keys		*/
/*==============================================================*/
static void dm03_id05( PLAYER_WORK *w )
{
	static void ( *vs_obj5_jmp[] )( PLAYER_WORK *w ) = { dm03_id05_init, dm03_id05_move, } ;

	vs_obj5_jmp[w->routine_0]( w ) ;
}
static void dm03_id05_init( PLAYER_WORK *w )
{
	static Uint16 vs_stage_name[] = {
		78, 78, 82, 80, 80, 80, 84, 78, 78, 78, 78,
#ifdef CVS2_REV2
		79, 79, 83, 81, 81, 86, 85, 79, 79, 79, 79,
#else
		79, 79, 83, 81, 81, 86, 85, 79, 79, 79, 78,
#endif
	} ;
	Uint16 no ;

	if( Sys->cnt_3 < w->timer0 ) return ;
	get_tbl_num( w, VS_WK( w )->key ) ;
	w->in_screen = 1 ;
	w->routine_0 ++ ;
	w->draw_type &= ~( OBJ_ROT_X | OBJ_ROT_Y | OBJ_ROT_Z ) ;
	w->draw_type |= OBJ_TRNSL ;
	VS_WK( w )->fade = w->type0 ;
	no = w->routine_3 - 78 ;
	w->pos.z = -15.001f ;
	w->obj_no = vs_stage_name[no * 11 + stage_type] ;
	w->obj = scene_head->obj[vs_stage_name[no * 11 + stage_type]] ;
	get_seq_idx( w, VS_WK( w )->key ) ;
	dm03_alp_set( w ) ;
}

static void dm03_id05_move( PLAYER_WORK *w )
{
	Sint16 *key ;

	get_seq_idx( w, VS_WK( w )->key ) ;
	dm03_alp_set( w ) ;
	w->in_screen = 1 ;
	if( w->timer0 == w->timer1 ){
		key = VS_WK( w )->key ;
		if( key[w->dir + 1] < 0 ) Push_work( w ) ;
	}
}

/*==============================================================*/
/*			Kind 6: the stage's picture, moved and faded along	*/
/*			its keys, its texture swaying before it comes		*/
/*==============================================================*/
static void dm03_id06( PLAYER_WORK *w )
{
	static void ( *vs_obj6_jmp[] )( PLAYER_WORK *w ) = { dm03_id06_init, dm03_id06_move, } ;

	vs_obj6_jmp[w->routine_0]( w ) ;
}
/*--------------------------------------------------------------*/
/*			The picture's texture: swaying at its first key,	*/
/*			then the stage's own								*/
/*--------------------------------------------------------------*/
static void id06_uv_set( PLAYER_WORK *w )
{
	static Float vs_obj6_u[] = { 0.0f, 0.0f, 0.1875f, 0.1875f } ;
	Float *now, *next ;
	Float t ;

	now = &vs_obj6_u[w->dir] ;
	next = &vs_obj6_u[w->dir + 1] ;
	if( !w->dir ){
		w->rate_x += 0x200 ;
		w->scroll_u = nlSin( DEG_ANG( w->rate_x ) ) * 0.0625f ;
		w->scroll_v = 0.6640625f ;
		w->obj_no = 98 ;
		w->obj = scene_head->obj[98] ;
	} else {
		t = ( Float )w->timer0 / w->timer1 ;
		w->scroll_u = VS_LERP( *now, *next, t ) ;
		w->scroll_v = stage_type % 3 * 0.33203125f ;
		w->obj_no = stage_type / 3 + 95 ;
		w->obj = scene_head->obj[stage_type / 3 + 95] ;
	}
}

static void dm03_id06_init( PLAYER_WORK *w )
{
	if( Sys->cnt_3 < w->timer0 ) return ;
	get_tbl_num( w, VS_WK( w )->key ) ;
	w->in_screen = 1 ;
	w->routine_0 ++ ;
	w->draw_type &= ~( OBJ_ROT_X | OBJ_ROT_Y | OBJ_ROT_Z ) ;
	w->draw_type |= OBJ_SCALE | OBJ_TRNSL | OBJ_UV_SCROLL ;
	VS_WK( w )->fade = 1 ;
	w->rate_x = 0 ;
	get_seq_idx( w, VS_WK( w )->key ) ;
	dm03_pos_set( w ) ;
	dm03_alp_set( w ) ;
	id06_uv_set( w ) ;
}

static void dm03_id06_move( PLAYER_WORK *w )
{
	Sint16 *key ;
	Sint16 rot ;

	get_seq_idx( w, VS_WK( w )->key ) ;
	dm03_pos_set( w ) ;
	dm03_alp_set( w ) ;
	id06_uv_set( w ) ;
	rot = w->type0 ;
	w->type0 = 11 ;
	dm03_scl_set( w ) ;
	w->type0 = rot ;
	w->in_screen = 1 ;
	if( w->timer0 == w->timer1 ){
		key = VS_WK( w )->key ;
		if( key[w->dir + 1] < 0 ) Push_work( w ) ;
	}
}

/*==============================================================*/
/*			Kind 7: moved and faded along its keys				*/
/*==============================================================*/
static void dm03_id07( PLAYER_WORK *w )
{
	static void ( *dm03_id07_jmp[] )( PLAYER_WORK *w ) = { dm03_id07_init, dm03_id07_move, } ;

	dm03_id07_jmp[w->routine_0]( w ) ;
}
static void dm03_id07_init( PLAYER_WORK *w )
{
	if( Sys->cnt_3 < w->timer0 ) return ;
	get_tbl_num( w, VS_WK( w )->key ) ;
	w->in_screen = 1 ;
	w->routine_0 ++ ;
	w->draw_type &= ~( OBJ_ROT_X | OBJ_ROT_Y | OBJ_ROT_Z ) ;
	w->draw_type |= OBJ_TRNSL ;
	VS_WK( w )->fade = w->type0 ;
	get_seq_idx( w, VS_WK( w )->key ) ;
	dm03_pos_set( w ) ;
	dm03_alp_set( w ) ;
}

static void dm03_id07_move( PLAYER_WORK *w )
{
	Sint16 *key ;

	get_seq_idx( w, VS_WK( w )->key ) ;
	dm03_pos_set( w ) ;
	dm03_alp_set( w ) ;
	w->in_screen = 1 ;
	if( w->timer0 == w->timer1 ){
		key = VS_WK( w )->key ;
		if( key[w->dir + 1] < 0 ) Push_work( w ) ;
	}
}

/*==============================================================*/
/*			Kind 8: turned and sized along its keys in its		*/
/*			place												*/
/*==============================================================*/
static void dm03_id08( PLAYER_WORK *w )
{
	static void ( *dm03_id08_jmp[] )( PLAYER_WORK *w ) = { dm03_id08_init, dm03_id08_move, } ;

	dm03_id08_jmp[w->routine_0]( w ) ;
}
static void dm03_id08_init( PLAYER_WORK *w )
{
	static VEC3 id08_pos_tbl[] = {
		{ 2.477f, -1.591f, -7.0f },
		{ 3.114f, -2.227f, -7.0f },
		{ 3.75f, -2.864f, -7.0f },
		{ 4.386f, -3.5f, -7.0f },
		{ 5.023f, -4.136f, -7.0f },
		{ 5.654f, -4.768f, -7.0f },
	} ;
	Sint16 rot ;

	if( Sys->cnt_3 < w->timer0 ) return ;
	get_tbl_num( w, VS_WK( w )->key ) ;
	w->in_screen = 1 ;
	w->routine_0 ++ ;
	w->draw_type |= OBJ_SCALE ;
	w->pos = id08_pos_tbl[w->type] ;
	get_seq_idx( w, VS_WK( w )->key ) ;
	dm03_ang_set( w ) ;
	rot = w->type0 ;
	w->type0 = 7 ;
	dm03_scl_set( w ) ;
	w->type0 = rot ;
}

static void dm03_id08_move( PLAYER_WORK *w )
{
	Sint16 *key ;
	Sint16 rot ;

	get_seq_idx( w, VS_WK( w )->key ) ;
	dm03_ang_set( w ) ;
	rot = w->type0 ;
	w->type0 = 7 ;
	dm03_scl_set( w ) ;
	w->type0 = rot ;
	w->in_screen = 1 ;
	if( w->timer0 == w->timer1 ){
		key = VS_WK( w )->key ;
		if( key[w->dir + 1] < 0 ) Push_work( w ) ;
	}
}

/*==============================================================*/
/*			Kind 9: the stage's mark, by stage_type				*/
/*==============================================================*/
static void dm03_id09( PLAYER_WORK *w )
{
	static void ( *vs_obj9_jmp[] )( PLAYER_WORK *w ) = { dm03_id09_init, dm03_id09_move, } ;

	vs_obj9_jmp[w->routine_0]( w ) ;
}
static void dm03_id09_init( PLAYER_WORK *w )
{
	static Uint8 vs_stage_mark[] = { 43, 44, 45, 46, 47, 48, 49, 50, 50, 50, 50 } ;

	if( Sys->cnt_3 < w->timer0 ) return ;
	w->in_screen = 1 ;
	w->routine_0 ++ ;
	w->draw_type &= ~( OBJ_ROT_X | OBJ_ROT_Y | OBJ_ROT_Z ) ;
	w->obj_no = vs_stage_mark[stage_type] ;
	w->obj = scene_head->obj[vs_stage_mark[stage_type]] ;
	dm03_id09_move( w ) ;
}

static void dm03_id09_move( PLAYER_WORK *w )
{
	if( Sys->cnt_3 >= 330 ) Push_work( w ) ;
}

/*==============================================================*/
/*			Kind 10: a light that slides and slows, throwing	*/
/*			sparks, then fades									*/
/*==============================================================*/
static void dm03_id0a( PLAYER_WORK *w )
{
	static void ( *dm03_id0a_jmp[] )( PLAYER_WORK *w ) = { dm03_id0a_init, dm03_id0a_move, } ;

	dm03_id0a_jmp[w->routine_0]( w ) ;
}
static void dm03_id0a_init( PLAYER_WORK *w )
{
	Sint16 sum ;

	if( Sys->cnt_3 < w->timer0 ) return ;
	w->in_screen = 1 ;
	w->routine_0 ++ ;
	w->draw_type &= ~( OBJ_ROT_X | OBJ_ROT_Y | OBJ_ROT_Z ) ;
	w->draw_type |= OBJ_FADE | OBJ_UV_SCROLL ;
	w->col.r = 1.0f ;
	w->col.g = 1.0f ;
	w->col.b = 1.0f ;
	w->timer1 = 10 ;
	w->timer0 = Sys->cnt_3 - 240 ;
	if( w->dir ){
		w->pos.x = w->pos.y = 0.0f ;
		w->pos.z = 1.25f ;
		w->timer0 = 5 ;
	} else w->timer0 = 10 ;
	sum = w->timer0 + w->timer0 * ( w->timer0 - 1 ) / 2 ;
	w->acc.x = 0.5f / sum ;
	w->spd.x = w->acc.x * w->timer0 ;
	w->acc.x = -w->acc.x ;
	dm03_id0a_move( w ) ;
}

static void dm03_id0a_move( PLAYER_WORK *w )
{
	switch( w->routine_1 ){
	case 0:
		if( -- w->timer1 <= 0 ){
			w->routine_1 ++ ;
			w->timer0 = 10 ;
			return ;
		}
		sel_spark_set( w ) ;
		w->scroll_v = w->scroll_v - w->spd.x ;
		w->spd.x = w->spd.x + w->acc.x ;
		break ;
	case 1:
		if( -- w->timer0 < 0 ){
			Push_work( w ) ;
			return ;
		}
		w->col.g = w->col.b = w->col.r = w->timer0 * 0.1f ;
		break ;
	}
}

/*==============================================================*/
/*			Kind 11: a model played through its frames, with	*/
/*			a sound												*/
/*==============================================================*/
static void dm03_id0b( PLAYER_WORK *w )
{
	static void ( *dm03_id0b_jmp[] )( PLAYER_WORK *w ) = { dm03_id0b_init, dm03_id0b_move, } ;

	dm03_id0b_jmp[w->routine_0]( w ) ;
}
static void dm03_id0b_init( PLAYER_WORK *w )
{
	if( Sys->cnt_3 < w->timer0 ) return ;
	w->in_screen = 1 ;
	w->routine_0 ++ ;
	w->draw_type &= ~( OBJ_ROT_X | OBJ_ROT_Y | OBJ_ROT_Z ) ;
	w->timer0 = 1 ;
	CpSnd_cm_sd_Req( 81, 8 ) ;
	dm03_id0b_move( w ) ;
}

static void dm03_id0b_move( PLAYER_WORK *w )
{
	if( Sys->cnt_3 >= 175 ){
		Push_work( w ) ;
		return ;
	}
	if( w->timer0 > 19 ){
		w->obj_no = ( Uint8 )w->routine_3 ;
		w->obj = scene_head->obj[( Uint8 )w->routine_3] ;
	} else {
		w->obj_no = ( Uint8 )w->routine_3 + w->timer0 ;
		w->obj = scene_head->obj[( Uint8 )w->routine_3 + w->timer0] ;
		w->timer0 ++ ;
	}
}

/*==============================================================*/
/*			Kind 12: a member's frame, moved, turned and sized	*/
/*			along its keys, its model by the team's members		*/
/*==============================================================*/
static void dm03_id0c( PLAYER_WORK *w )
{
	static void ( *dm03_id0c_jmp[] )( PLAYER_WORK *w ) = { dm03_id0c_init, dm03_id0c_move, } ;

	dm03_id0c_jmp[w->routine_0]( w ) ;
}
static void dm03_id0c_init( PLAYER_WORK *w )
{
	Sint16 side ;
	Sint16 no ;
	Sint16 rot ;

	if( Sys->cnt_3 < w->timer0 ) return ;
	get_tbl_num( w, VS_WK( w )->key ) ;
	w->in_screen = 1 ;
	w->routine_0 ++ ;
	w->draw_type |= OBJ_SCALE ;
	get_seq_idx( w, VS_WK( w )->key ) ;
	dm03_pos_set( w ) ;
	if( w->routine_3 >= 71 ) w->pos.z -= 0.001f ;
	else {
		side = ( w->type - 15 ) / 3 ;
		no = ( w->type - 15 ) % 3 ;
		switch( no ){
		case 0:
			if( player_work[side].team_cnt == 1 ){
				w->obj_no = w->type + 74 ;
				w->obj = scene_head->obj[( Sint32 )( w->type + 74 )] ;
			}
			break ;
		case 1:
			if( player_work[side].team_cnt == 2 ){
				w->obj_no = w->type + 74 ;
				w->obj = scene_head->obj[( Sint32 )( w->type + 74 )] ;
			}
			break ;
		case 2:
			if( player_work[side].team_cnt == 1 ){
				w->obj_no = w->type + 74 ;
				w->obj = scene_head->obj[( Sint32 )( w->type + 74 )] ;
			}
			break ;
		}
	}
	dm03_ang_set( w ) ;
	rot = w->type0 ;
	w->type0 = 2 ;
	dm03_scl_set( w ) ;
	w->type0 = rot ;
}

static void dm03_id0c_move( PLAYER_WORK *w )
{
	Sint16 *key ;
	Sint16 rot ;

	get_seq_idx( w, VS_WK( w )->key ) ;
	dm03_pos_set( w ) ;
	if( w->routine_3 >= 71 ) w->pos.z -= 0.1f ;
	dm03_ang_set( w ) ;
	rot = w->type0 ;
	w->type0 = 2 ;
	dm03_scl_set( w ) ;
	w->type0 = rot ;
	w->in_screen = 1 ;
	if( w->timer0 == w->timer1 ){
		key = VS_WK( w )->key ;
		if( key[w->dir + 1] < 0 ) Push_work( w ) ;
	}
}

/*==============================================================*/
/*			Kind 13: a member's face, shown by the team's		*/
/*			members												*/
/*==============================================================*/
static void dm03_id0d( PLAYER_WORK *w )
{
	static void ( *dm03_id0d_jmp[] )( PLAYER_WORK *w ) = { dm03_id0d_init, dm03_id0d_move, } ;

	dm03_id0d_jmp[w->routine_0]( w ) ;
}
static void dm03_id0d_init( PLAYER_WORK *w )
{
	static VEC3 vs_face_pos1 = { -8.75f, -8.75f, 0.0f } ;
	static VEC3 vs_face_pos2 = { 8.75f, -8.75f, 0.0f } ;

	if( Sys->cnt_3 < w->timer0 ) return ;
	w->routine_0 ++ ;
	w->routine_1 = 0 ;
	w->timer0 = 0 ;
	w->draw_type &= ~( OBJ_ROT_X | OBJ_ROT_Y | OBJ_ROT_Z ) ;
	w->obj_no = w->type0 * 3 + w->type + 23 ;
	w->obj = scene_head->obj[( Sint32 )( w->type0 * 3 + w->type + 23 )] ;
	w->in_screen = 0 ;
#ifdef TARGET_DC
	if( surv_fallen( &player_work[w->type0], w->type ) ){	/* a ratio run's fallen member: greyed */
		w->draw_type |= OBJ_FADE ;
		w->col.r = w->col.g = w->col.b = 0.35f ;
	}
#endif
	switch( w->type ){
	case 0:
		w->in_screen = 1 ;
		if( player_work[w->type0].team_cnt == 1 ){
			w->pos = vs_face_pos1 ;
			if( w->type0 ) w->pos.x = -w->pos.x ;
		}
		break ;
	case 1:
		if( player_work[w->type0].team_cnt == 2 ){
			w->pos = vs_face_pos2 ;
			if( w->type0 ) w->pos.x = -w->pos.x ;
			w->in_screen = 1 ;
		} else if( player_work[w->type0].team_cnt == 3 ) w->in_screen = 1 ;
		break ;
	case 2:
		if( player_work[w->type0].team_cnt == 3 ) w->in_screen = 1 ;
		break ;
	default:
		Push_work( w ) ;
		break ;
	}
}

static void dm03_id0d_move( PLAYER_WORK *w )
{
	if( Sys->cnt_3 >= 176 ) Push_work( w ) ;
}

/*==============================================================*/
/*			Kind 14: the stage's name plate, which flashes		*/
/*			and throws lights									*/
/*==============================================================*/
static void dm03_id0e( PLAYER_WORK *w )
{
	static void ( *dm03_id0e_jmp[] )( PLAYER_WORK *w ) = { dm03_id0e_init, dm03_id0e_move, } ;

	dm03_id0e_jmp[w->routine_0]( w ) ;
}
static void dm03_id0e_init( PLAYER_WORK *w )
{
	if( Sys->cnt_3 < w->timer0 ) return ;
	w->routine_0 ++ ;
	w->in_screen = w->routine_1 = 0 ;
	w->pos = id0e_pos[stage_type] ;
	w->timer1 = 0 ;
}

static void dm03_id0e_move( PLAYER_WORK *w )
{
	PLAYER_WORK *nw ;
	Sint32 i ;

	if( Sys->cnt_3 >= 480 ){
		Push_work( w ) ;
		return ;
	}
	if( -- w->timer1 < 0 ){
		w->in_screen ^= 1 ;
		if( w->in_screen ){
			CpSnd_st_vo_Req( 3 ) ;
			for( i = 0 ; i < 2 ; i ++ ){
				nw = Pull_work( NULL, 5, 1 ) ;
				nw->jmp_addr = vs_obj_move ;
				nw->id = 15 ;
				nw->draw_type |= OBJ_POS | OBJ_SCALE | OBJ_FADE ;
				nw->master_add = w->master_add ;
				nw->obj_no = ( Uint8 )w->routine_3 + 1 ;
				nw->obj = scene_head->obj[( Uint8 )w->routine_3 + 1] ;
				nw->timer0 = i * 12 ;
			}
		}
		w->timer1 = 24 ;
	}
}

/*==============================================================*/
/*			Kind 15: the plate's light, which grows and fades	*/
/*==============================================================*/
static void dm03_id0f( PLAYER_WORK *w )
{
	static void ( *dm03_id0f_jmp[] )( PLAYER_WORK *w ) = { dm03_id0f_init, dm03_id0f_move, } ;

	dm03_id0f_jmp[w->routine_0]( w ) ;
}
static void dm03_id0f_init( PLAYER_WORK *w )
{
	if( -- w->timer0 < 0 ){
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		w->pos = id0e_pos[stage_type] ;
		w->pos.z = -13.0f ;
		w->col.r = 1.0f ;
		w->col.g = 1.0f ;
		w->col.b = 1.0f ;
		w->scale.x = w->scale.y = w->scale.z = 0.0f ;
		w->timer0 = 24 ;
		w->spd.x = -1.0f / 24.0f ;
		w->acc.x = 1.0f / 12.0f ;
	}
}

static void dm03_id0f_move( PLAYER_WORK *w )
{
	if( Sys->cnt_3 >= 480 ){
		Push_work( w ) ;
		return ;
	}
	w->col.r += w->spd.x ;
	w->col.g += w->spd.x ;
	w->col.b += w->spd.x ;
	w->scale.x += w->acc.x ;
	w->scale.y += w->acc.x ;
	w->scale.z += w->acc.x ;
	if( -- w->timer0 < 0 ) Push_work( w ) ;
}

/*==============================================================*/
/*			Kind 16: a side's mark, and its flash				*/
/*==============================================================*/
static void dm03_id10( PLAYER_WORK *w )
{
	static void ( *vs_obj16_jmp[] )( PLAYER_WORK *w ) = { dm03_id10_init, dm03_id10_move, } ;

	vs_obj16_jmp[w->routine_0]( w ) ;
}
static void dm03_id10_init( PLAYER_WORK *w )
{
	static VEC3 vs_mark_pos = { -10.2f, -2.0f, -30.0f } ;

	w->routine_0 ++ ;
	w->in_screen = 1 ;
	w->timer0 = 16 ;
	w->pos = vs_mark_pos ;
	if( w->type0 ) w->pos.x = -w->pos.x ;
	if( w->type ){
		w->col.r = w->col.g = w->col.b = 0.0f ;
		w->spd.x = 1.0f / ( w->timer0 / 2 ) ;
	}
	dm03_id10_move( w ) ;
}

static void dm03_id10_move( PLAYER_WORK *w )
{
	if( -- w->timer0 < 0 ) Push_work( w ) ;
	else if( w->type ){
		if( w->timer0 == 8 ) w->spd.x = -w->spd.x ;
		w->col.r += w->spd.x ;
		if( w->col.r < 0.0f ) w->col.r = 0.0f ;
		w->col.g = w->col.b = w->col.r ;
	}
}

/*==============================================================*/
/*			Kind 17: kind 0's, shown in flashes by the system's	*/
/*			cnt_7												*/
/*==============================================================*/
static void dm03_id11( PLAYER_WORK *w )
{
	static void ( *vs_obj17_jmp[] )( PLAYER_WORK *w ) = { dm03_id00_init, dm03_id11_move, } ;

	vs_obj17_jmp[w->routine_0]( w ) ;
}

static void dm03_id11_move( PLAYER_WORK *w )
{
	Sint8 bit ;

	dm03_id00_move( w ) ;
	if( !w->routine_1 ){
		bit = w->routine_3 - 15 ;
		if( Sys->cnt_7 & ( 1 << bit ) ){
			w->routine_1 ++ ;
			w->utimer = 16 ;
		}
	} else {
		w->in_screen = 0 ;
		if( !( -- w->utimer ) ){
			w->in_screen = 1 ;
			w->routine_1 = 0 ;
		}
	}
}

/*==============================================================*/
/*			Kind 18: a model's texture by its no, or a flicker	*/
/*==============================================================*/
static void dm03_id12( PLAYER_WORK *w )
{
	static void ( *vs_obj18_jmp[] )( PLAYER_WORK *w ) = { dm03_id12_init, dm03_id12_move, } ;

	vs_obj18_jmp[w->routine_0]( w ) ;
}
static void dm03_id12_init( PLAYER_WORK *w )
{
	if( Sys->cnt_3 < w->timer0 ) return ;
	w->routine_0 ++ ;
	w->in_screen = 1 ;
	w->draw_type &= ~( OBJ_ROT_X | OBJ_ROT_Y | OBJ_ROT_Z ) ;
	w->draw_type |= OBJ_UV_SCROLL ;
	dm03_id12_move( w ) ;
}

static void dm03_id12_move( PLAYER_WORK *w )
{
	static Uint8 vs_obj18_v[] = { 0, 7, 0, 0 } ;

	if( w->type != 4 ) w->scroll_v = vs_obj18_v[w->type] * 0.0625f ;
	else {
		switch( w->routine_1 ){
		case 0:
			w->timer0 = 20 ;
			w->routine_1 ++ ;
			break ;
		case 1:
			if( -- w->timer0 < 0 ){
				w->in_screen ^= 1 ;
				w->timer0 = 20 ;
			}
			break ;
		}
	}
}
