/* The home game's character select, each side's steps: the groove, the characters, their ratios,
   the stage and the handicap, and the cursor moves for them. */
#include "dc.h"
#include "scr.h"
#include "player.h"

extern Sint8 USER_PL_ID ;	/* in a network game, the side that is this console's */
extern Sint32 cursor_point[2][2] ;	/* select.c: each side's cursor's place, x then y */

extern int player_face_type_check( int side, int groove ) ;	/* 1 for the S, N and K grooves, and for a side's edited one like them */
extern void load_req_player_face_once( PLAYER_WORK *w, int no ) ;
extern void net_col_copy( Sint32 side ) ;
extern void net_col_set( int side, int no, int col ) ;
extern void cs_snd_chrcur( int side, int no ) ;
extern int ex_usable_check( EDIT_GROOVE *p ) ;
extern void esel_sel_ratio( PLAYER_WORK *w ) ;
extern void esel_sel_handi( PLAYER_WORK *w ) ;
extern void esel_sel_stg( PLAYER_WORK *w ) ;
extern void scene_file_req( int no ) ;
extern int esel_crs_seek( Sint8 side, Sint8 no ) ;

extern Uint16 BATTLE_CNT ;

void esel_gr( PLAYER_WORK *w ) ;
void esel_char( PLAYER_WORK *w ) ;
void esel_ratio( PLAYER_WORK *w ) ;
void esel_tr_ratio( PLAYER_WORK *w ) ;
void esel_stg( PLAYER_WORK *w ) ;
void esel_netstg( PLAYER_WORK *w ) ;
void esel_handi( PLAYER_WORK *w ) ;
void esel_cng( PLAYER_WORK *w ) ;
void esel_end( PLAYER_WORK *w ) ;
static int esel_char_exit_ck( PLAYER_WORK *w ) ;
static void esel_sel_crs( PLAYER_WORK *w ) ;
static void setbit_sel_ok_player( PLAYER_WORK *w, Uint32 *mask ) ;
static void esel_char_rnd( PLAYER_WORK *w ) ;
static Sint8 esel_rnd_same_char_ck( PLAYER_WORK *w, Sint8 no, Sint8 old, Sint8 same ) ;
static void esel_sel_col( PLAYER_WORK *w, Uint16 key ) ;
static Sint8 esel_color_set( PLAYER_WORK *w, Sint8 col ) ;
static void esel_same_char_ck( PLAYER_WORK *w ) ;
static void esel_sel_gv( PLAYER_WORK *w ) ;
static void esel_sel_gv_sub0( Sint8 *list, Sint8 *n, Sint8 side ) ;
static int esel_sel_gv_inick( PLAYER_WORK *w ) ;
#ifdef HOST_PORT
extern int ex_bank_listed( int k ) ;
extern void ex_bank_take( int side, int k ) ;
#endif

#ifdef HOST_PORT
extern void host_font_load( void ) ;
extern int host_tag ;
Sint8 ex_pick[2] ;		/* the EX groove each side has */

/* a groove a fighter: the side's members each with their own, by the slot picked into: 0 to 5, 6 to 13 EX1 to EX8 */
#define MIX_ENTRY 14			/* its entry in the groove list, after the last */
Sint8 mix_on[2] ;
static Sint8 mix_full[2] ;	/* the team was complete as its last member was picked: said before the cursor moves off that member, which may land it on END */
Sint8 mix_cursor[2] ;		/* the list's cursor is on that entry */
Sint8 mix_gr[2][3] ;
static Sint8 mix_meter_type[2] ;	/* the gauge the meter kept was filled in, -1 none yet */
static Uint8 mix_set[2] ;			/* the slots whose groove is chosen, a bit each */
Sint8 mix_list[2] ;				/* the arcade's groove list's cursor is on MIXED GROOVE */
Sint8 arc_cur[2] ;				/* the entry each side's cursor is on, in that list */
Sint8 mix_scroll ;				/* the first entry in its eight rows */
Sint8 ex_new[2] ;				/* a side's EX groove changed this frame: its panel to follow */
EDIT_GROOVE ex_was[2] ;			/* and what it was */
static Sint8 mix_from ;				/* the arcade's list handed over to this select */
static Sint8 mix_side[2], mix_kept[2] ;	/* what each side chose there: mixed, else its groove */
static Sint8 mix_easy ;				/* Sys->easy_sel_flag to put back */
extern Float host_outline_text( Float x, Float y, Float z, const char *str, Float height, Uint32 argb ) ;
extern void *host_borrow( Uint8 **keep, int scene, int no, int slot ) ;
extern void mix_label( Float cx, Float y, Float z, Float height, Uint32 argb ) ;
extern void ex_label( int k, Float cx, Float y, Float z, Float height, Uint32 argb ) ;

/* the teams it is offered to, and played in: more than one fighter, offline, and no replay (it keeps one groove a side) */
static int mix_mode( void )
{
	if( Sys->cs_mode_flag != HOME_ARCADE && Sys->cs_mode_flag != HOME_VERSUS && Sys->cs_mode_flag != HOME_SURVIVAL ) return 0 ;
	return Sys->battle_type != BATTLE_SINGLE && Sys->fix_mode != 1 ;
}

int groove_mix_active( PLAYER_WORK *w )
{
	return mix_on[w->pl_id] && !w->pl_enemy_flag && mix_mode() ;
}

/* a computer team facing a side that has it: a groove of the six for each of its members, drawn again for a new team */
static int mix_cpu( PLAYER_WORK *w )
{
	static Sint32 team[2] ;
	Sint32 now ;
	int i, side = w->pl_id ;

	if( !w->pl_enemy_flag || !groove_mix_active( &player_work[side ^ 1] ) ) return 0 ;
	now = ( ( w->team_pl_type[0] & 0xff ) | ( w->team_pl_type[1] & 0xff ) << 8 | ( w->team_pl_type[2] & 0xff ) << 16 ) + 0x1000000 ;
	if( now != team[side] ){
		team[side] = now ;
		for( i = 0 ; i < 3 ; i ++ ) mix_gr[side][i] = Rnd() % 6 ;
		mix_meter_type[side] = -1 ;
	}
	return 1 ;
}

/* the side's groove set to the fighter's who is in */
/* ---- a remix in a replay: each member's groove in the file's spare bytes. "GR", the remixed sides a bit each, then a
   side's three members of four bytes: the groove, and an EX one's abilities (two) and gauge ---- */
extern unsigned ex_bank_bits( int k, int *gauge ) ;	/* groove_edit.c */
extern void ex_set( int side, unsigned bits, int gauge ) ;

/* before the recording takes its random seed: the computer's grooves are rolled here if they are to be */
void groove_mix_record( void )
{
	Uint8 *p = ReplayWork.free, *q ;
	int side, m, g, gauge ;
	unsigned bits ;

	memset( p, 0, sizeof( ReplayWork.free ) ) ;
	for( side = 0 ; side < 2 ; side ++ ){
		PLAYER_WORK *w = &player_work[side] ;

		if( !groove_mix_active( w ) && !mix_cpu( w ) ) continue ;
		p[0] = 'G' ;
		p[1] = 'R' ;
		p[2] |= 1 << side ;
		for( m = 0 ; m < 3 ; m ++ ){
			q = p + 3 + side * 12 + m * 4 ;
			g = mix_gr[side][m] ;
			q[0] = g ;
			if( g < 6 ) continue ;
			bits = ex_bank_bits( g - 6, &gauge ) ;
			q[1] = bits & 0xff ;
			q[2] = bits >> 8 ;
			q[3] = gauge < 0 ? 6 : gauge ;
		}
	}
}

void groove_mix_play( void )
{
	mix_meter_type[0] = mix_meter_type[1] = -1 ;
}

static int mix_replayed( PLAYER_WORK *w )
{
	const Uint8 *p = ReplayWork.free ;

	return Sys->cs_mode_flag == HOME_REPLAY && p[0] == 'G' && p[1] == 'R' && ( p[2] >> w->pl_id & 1 ) ;
}

void groove_mix_apply( PLAYER_WORK *w )
{
	int m, g ;

	if( !mix_replayed( w ) && !groove_mix_active( w ) && !mix_cpu( w ) ) return ;
	m = w->team_order[w->team_no] ;
	if( m < 0 || m > 2 ) return ;
	g = mix_replayed( w ) ? ReplayWork.free[3 + w->pl_id * 12 + m * 4] : mix_gr[w->pl_id][m] ;
	if( g < 6 ) w->groove = g ;
	else if( mix_replayed( w ) ){
		const Uint8 *q = ReplayWork.free + 3 + w->pl_id * 12 + m * 4 ;

		ex_set( w->pl_id, q[1] | q[2] << 8, q[3] ) ;
		w->groove = 6 + w->pl_id ;
	} else {
		ex_bank_take( w->pl_id, g - 6 ) ;
		ex_pick[w->pl_id] = g - 6 ;
		w->groove = 6 + w->pl_id ;
	}
#ifdef CVS2_REV2
	w->snk_groove = player_face_type_check( w->pl_id, w->groove ) ;
#else
	w->snk_groove = player_face_type_check( w->groove ) ;
#endif
}

/* meter from another kind of gauge keeps the same share of its own */
void groove_mix_meter( PLAYER_WORK *w )
{
	static const Sint16 full[6] = { 168, 144, 192, 100, 216, 72 } ;
	int old = mix_meter_type[w->pl_id], now = w->gauge_type ;

	if( ( !mix_replayed( w ) && !groove_mix_active( w ) && !mix_cpu( w ) ) || now < 0 || now > 5 ) return ;
	if( old >= 0 && old != now ) w->keep_sp_gauge = w->keep_sp_gauge * full[now] / full[old] ;
	mix_meter_type[w->pl_id] = now ;
}
#endif

/*==============================================================*/
/*	The groove															*/
/*==============================================================*/
void esel_gr( PLAYER_WORK *w )
{
	Uint16 key ;

	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->rate_y = 0 ;
		SelectWork.groove_cur[w->pl_id] = 0 ;
		SelectWork.sel_wait_flag[w->pl_id] = 0 ;
		SelectWork.free_timer1[w->pl_id] = 4 ;
#ifdef HOST_PORT
		mix_on[w->pl_id] = mix_cursor[w->pl_id] = 0 ;
		mix_set[w->pl_id] = 0 ;
		mix_meter_type[w->pl_id] = -1 ;
		ex_pick[w->pl_id] = w->pl_id ;
		host_font_load() ;	/* the EX grooves' names, and the mixed entry's */
#endif
#ifdef HOST_PORT
		if( mix_from ){		/* chosen on the arcade's list already */
			int g = mix_kept[w->pl_id] ;

			SelectWork.rnd_pl_type[w->pl_id] = 0 ;
			mix_cursor[w->pl_id] = mix_side[w->pl_id] ;
			if( g >= 6 ){
				ex_bank_take( w->pl_id, g - 6 ) ;
				ex_pick[w->pl_id] = g - 6 ;
				g = 6 + w->pl_id ;
			}
			w->groove = g ;
			goto decide ;
		}
#endif
		if( esel_sel_gv_inick( w ) ) goto decide ;
		SelectWork.rnd_pl_type[w->pl_id] = 0 ;
	case 1 :
		key = w->sys_sw_buff->on ;
		if( !SelectWork.sel_timer ) key = KEY_BUTTON ;
		if( key & KEY_BUTTON ){
	decide :
			cs_snd_ok2( w->pl_id ) ;
			w->routine_0 ++ ;
			w->timer0 = 32 ;
			SelectWork.sel_wait_flag[w->pl_id] = 1 ;
			return ;
		}
		esel_sel_gv( w ) ;
		break ;
	case 2 :
		if( -- w->timer0 <= 0 ) w->routine_0 ++ ;
		break ;
	case 3 :
#ifdef HOST_PORT
		mix_on[w->pl_id] = mix_cursor[w->pl_id] ;
		mix_cursor[w->pl_id] = 0 ;
#endif
		w->snk_groove = player_face_type_check( w->pl_id, w->groove ) ;
		SelectWork.pl_r_no[w->pl_id] ++ ;
		w->routine_0 = 0 ;
		w->timer0 = 0 ;
		SelectWork.groove_cur[w->pl_id] = 0 ;
		break ;
	}
}

/*==============================================================*/
/*	The characters														*/
/*==============================================================*/
void esel_char( PLAYER_WORK *w )
{
	SEL_WORK *sw = &SelectWork ;
	Uint16 key ;

	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->rate_y = 1 ;
		sw->sel_wait_flag[w->pl_id] = 0 ;
		sw->rnd_pl_type[w->pl_id] = 0 ;
		sw->free_timer1[w->pl_id] = 1 ;
		esel_char_rnd( w ) ;
	case 1 :
		key = w->sys_sw_buff->on & ( KEY_BUTTON | KEY_START ) ;
		if( SelectWork.sel_timer == 0 ){
			if( w->team_cnt && Sys->fix_mode == 0 ){
				sw->cursor_pos[w->pl_id][1] = 6 ;
				sw->cursor_pos[w->pl_id][0] = 5 ;
				sw->now_sel_no[w->pl_id] = SEL_DC_END ;
				w->pl_type = SEL_DC_END ;
			}
			key = KEY_LP ;
		} else {
			esel_sel_crs( w ) ;
			esel_char_rnd( w ) ;
		}
		if( !key ) break ;
		cs_snd_ok2( w->pl_id ) ;
		if( w->pl_type != SEL_DC_END ){
			w->team_pl_type[w->team_cnt] = w->pl_type ;
			if( w->rate_gx ) w->team_pl_type[w->team_cnt] = SelectWork.rnd_pl_type[w->pl_id] ;
			w->team_pl_type[w->team_cnt + 1] = -1 ;
			w->team_order[w->team_cnt] = w->team_cnt ;
			w->team_order[w->team_cnt + 1] = -1 ;
			esel_sel_col( w, key ) ;
			sw->free_timer1[w->pl_id] = 1 ;
			esel_char_rnd( w ) ;
			if( w->pl_type != SEL_DC_END || Sys->fix_mode || !w->team_cnt ) w->team_cnt ++ ;
#ifdef HOST_PORT	/* mixed: the groove of the one just picked, before going on */
			if( mix_on[w->pl_id] && w->pl_type != SEL_DC_END && w->team_cnt ){
				mix_full[w->pl_id] = esel_char_exit_ck( w ) ;
				esel_same_char_ck( w ) ;
				if( Sys->cs_mode_flag != HOME_COLOR_EDIT && Sys->back_load_flag ) load_req_player_face_once( w, w->team_cnt - 1 ) ;
				w->routine_0 = 10 ;
				w->rate_y = 0 ;
				sw->groove_cur[w->pl_id] = 0 ;
				sw->rnd_pl_type[w->pl_id] = 0 ;
				sw->free_timer1[w->pl_id] = 4 ;
				sw->sel_wait_flag[w->pl_id] = 0 ;
				esel_sel_gv_inick( w ) ;
				break ;
			}
#endif
		} else {
			w->team_pl_type[w->team_cnt] = -1 ;
			w->team_pl_type[w->team_cnt + 1] = -1 ;
			w->team_order[w->team_cnt] = w->team_cnt ;
			w->team_order[w->team_cnt + 1] = -1 ;
		}
		if( esel_char_exit_ck( w ) ){
			w->routine_0 += 2 ;
			w->timer0 = 32 ;
			sw->sel_wait_flag[w->pl_id] = 1 ;
			w->pl_type = -1 ;
			if( Sys->cs_mode_flag != HOME_COLOR_EDIT && Sys->back_load_flag ) load_req_player_face_once( w, w->team_cnt - 1 ) ;
			net_col_copy( w->pl_id ) ;
			return ;
		}
		esel_same_char_ck( w ) ;
		if( sw->sel_timer ){
			w->routine_0 ++ ;
			sw->sel_wait_flag[w->pl_id] = 1 ;
			w->timer0 = 8 ;
		}
		if( Sys->cs_mode_flag != HOME_COLOR_EDIT && Sys->back_load_flag ) load_req_player_face_once( w, w->team_cnt - 1 ) ;
		break ;
	case 2 :
		if( -- w->timer0 <= 0 ){
			w->routine_0 -- ;
			w->timer0 = 0 ;
			sw->sel_wait_flag[w->pl_id] = 0 ;
		}
		break ;
	case 3 :
		if( -- w->timer0 <= 0 ) w->routine_0 ++ ;
		break ;
	case 4 :
		w->routine_0 = 0 ;
		w->timer0 = 0 ;
		sw->pl_r_no[w->pl_id] ++ ;
		break ;
#ifdef HOST_PORT
	case 10 :	/* the fighter's groove */
		key = w->sys_sw_buff->on ;
		if( !sw->sel_timer ) key = KEY_BUTTON ;
		if( !( key & KEY_BUTTON ) ){
			esel_sel_gv( w ) ;
			break ;
		}
		cs_snd_ok2( w->pl_id ) ;
		if( w->team_cnt >= 1 && w->team_cnt <= 3 ){
			mix_gr[w->pl_id][w->team_cnt - 1] = w->groove < 6 ? w->groove : 6 + ex_pick[w->pl_id] ;
			mix_set[w->pl_id] |= 1 << ( w->team_cnt - 1 ) ;
		}
		w->routine_0 = 11 ;
		w->timer0 = 16 ;
		sw->sel_wait_flag[w->pl_id] = 1 ;
		break ;
	case 11 :	/* and back to the grid, or done */
		if( -- w->timer0 > 0 ) break ;
		w->rate_y = 1 ;
		sw->groove_cur[w->pl_id] = 0 ;
		sw->rnd_pl_type[w->pl_id] = 0 ;
		sw->free_timer1[w->pl_id] = 1 ;
		esel_char_rnd( w ) ;
		if( mix_full[w->pl_id] ){
			w->routine_0 = 3 ;
			w->timer0 = 32 ;
			sw->sel_wait_flag[w->pl_id] = 1 ;
			w->pl_type = -1 ;
			net_col_copy( w->pl_id ) ;
		} else {
			w->routine_0 = 1 ;
			w->timer0 = 0 ;
			sw->sel_wait_flag[w->pl_id] = 0 ;
		}
		break ;
#endif
	}
}

/*==============================================================*/
/*	The ratios, in the order chosen										*/
/*==============================================================*/
void esel_ratio( PLAYER_WORK *w )
{
	Sint16 i ;
	Uint16 key ;

	switch( w->routine_0 ){
	case 0 :
		if( Sys->fix_mode ){
			for( i = 0 ; i < Sys->fix_mode ; i ++ ){
				if( !Sys->member_ratio ) w->team_ratio[i] = 1 ;
				else w->team_ratio[i] = Sys->member_ratio - 1 ;
			}
			w->team_ratio[i] = -1 ;
			SelectWork.pl_r_no[w->pl_id] ++ ;
			return ;
		}
		w->routine_0 ++ ;
		w->rate_y = 2 ;
		SelectWork.sel_wait_flag[w->pl_id] = 0 ;
	case 1 :
		key = w->sys_sw_buff->on ;
		if( !SelectWork.sel_timer ) key = KEY_BUTTON ;
		if( w->team_cnt == 1 ) key = KEY_BUTTON ;
		if( key & ( KEY_BUTTON | KEY_START ) ){
			cs_snd_ok2( w->pl_id ) ;
			w->routine_0 ++ ;
			w->timer0 = 32 ;
			SelectWork.sel_wait_flag[w->pl_id] = 1 ;
			return ;
		}
		esel_sel_ratio( w ) ;
		return ;
	case 2 :
		if( -- w->timer0 <= 0 ) w->routine_0 ++ ;
		return ;
	case 3 :
		w->routine_0 = 0 ;
		w->timer0 = 0 ;
		for( i = 0 ; i < 3 ; i ++ ) w->team_ratio[i] = sel_ratio_tbl[w->team_cnt - 1][SelectWork.ratio_ratio[w->pl_id]][i] ;
		SelectWork.pl_r_no[w->pl_id] ++ ;
		break ;
	}
}

/*==============================================================*/
/*	The order of the members												*/
/*==============================================================*/
void esel_tr_ratio( PLAYER_WORK *w )
{
	Uint16 key ;

#ifdef HOST_PORT
	if( host_tag ){	/* a tag team's ratios, as a match's */
		esel_ratio( w ) ;
		return ;
	}
#endif
	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->rate_y = 4 ;
		SelectWork.ratio_ratio[w->pl_id] = 1 ;
		SelectWork.sel_wait_flag[w->pl_id] = 0 ;
	case 1 :
		key = w->sys_sw_buff->on ;
		if( key & ( KEY_BUTTON | KEY_START ) ){
			cs_snd_ok2( w->pl_id ) ;
			w->routine_0 ++ ;
			w->timer0 = 32 ;
			SelectWork.sel_wait_flag[w->pl_id] = 1 ;
			break ;
		}
		key = ( w->sys_sw_buff->on | w->sys_sw_buff->repeat ) & ( KEY_LEFT | KEY_RIGHT ) ;
		if( key != 0 ){
			if( ( key & KEY_RIGHT ) && SelectWork.ratio_ratio[w->pl_id] < 3 ){
				cs_snd_cur3( w->pl_id ) ;
				SelectWork.ratio_ratio[w->pl_id] ++ ;
			} else if( ( key & KEY_LEFT ) && SelectWork.ratio_ratio[w->pl_id] > 0 ){
				cs_snd_cur3( w->pl_id ) ;
				SelectWork.ratio_ratio[w->pl_id] -- ;
			}
		}
		break ;
	case 2 :
		if( -- w->timer0 <= 0 ) w->routine_0 ++ ;
		break ;
	case 3 :
		w->routine_0 = 0 ;
		w->timer0 = 0 ;
		w->team_ratio[0] = SelectWork.ratio_ratio[w->pl_id] ;
		SelectWork.pl_r_no[w->pl_id] ++ ;
		break ;
	}
}

/*==============================================================*/
/*	The stage																*/
/*==============================================================*/
void esel_stg( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;
	Uint16 key ;

	switch( w->routine_0 ){
	case 0 :
		if( SelectWork.pl_r_no[w->pl_id] != SelectWork.pl_r_no[w->pl_id ^ 1] ) break ;
		w->routine_0 ++ ;
	case 1 :
		w->routine_0 ++ ;
		w->timer0 = 16 ;
		w->rate_y = 3 ;
		stage_type = 11 ;
		if( SelectWork.freeDT == 3 ) stage_type = 10 ;
	case 2 :
		if( -- w->timer0 > 0 ) break ;
		w->routine_0 ++ ;
		SelectWork.sel_wait_flag[w->pl_id] = 0 ;
	case 3 :
		if( em->routine_0 > w->routine_0 ){
			w->routine_0 ++ ;
			w->timer0 = 32 ;
			SelectWork.sel_wait_flag[w->pl_id] = 1 ;
			return ;
		}
		key = w->sys_sw_buff->on ;
		if( SelectWork.sel_timer == 0 ) key = KEY_BUTTON ;
		if( key & ( KEY_BUTTON | KEY_START ) ){
			cs_snd_ok2( w->pl_id ) ;
			w->routine_0 ++ ;
			w->timer0 = 32 ;
			SelectWork.sel_wait_flag[w->pl_id] = 1 ;
			if( stage_type == 11 ){
				stage_type = Rnd() % 11 ;
				if( !( ( ( ( Sys->secret_stage & 1 ) ? 0x100 : 0 ) | ( ( Sys->secret_stage & 2 ) ? 0x200 : 0 ) | 0xcff ) & ( 1 << stage_type ) ) ){
					stage_type = ( stage_type + 2 ) % 11 ;
				}
			}
			if( Sys->back_load_flag ) scene_file_req( SCENE_STAGE ) ;
			return ;
		}
		esel_sel_stg( w ) ;
		break ;
	case 4 :
		if( -- w->timer0 <= 0 ) w->routine_0 ++ ;
		break ;
	case 5 :
		w->routine_0 = 0 ;
		w->timer0 = 0 ;
		SelectWork.pl_r_no[w->pl_id] ++ ;
		if( SelectWork.freeDT == 5 ) SelectWork.sel_timer = 3000 ;
		break ;
	}
}

/*==============================================================*/
/*	The stage, in a network game: one side chooses it					*/
/*==============================================================*/
void esel_netstg( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;
	Uint16 key ;

	switch( w->routine_0 ){
	case 0 :
		if( SelectWork.pl_r_no[w->pl_id] != SelectWork.pl_r_no[w->pl_id ^ 1] ) break ;
		w->routine_0 ++ ;
	case 1 :
		w->routine_0 ++ ;
		w->timer0 = 16 ;
		w->rate_y = 3 ;
		stage_type = 11 ;
		SelectWork.end_sel_pl = ( BATTLE_CNT + 1 ) % 2 ;
		SelectWork.sel_end_status = Rnd() % 11 ;
	case 2 :
		if( -- w->timer0 > 0 ) break ;
		w->routine_0 ++ ;
		SelectWork.sel_wait_flag[w->pl_id] = 0 ;
	case 3 :
		if( em->routine_0 > w->routine_0 ){
			w->routine_0 ++ ;
			w->timer0 = 32 ;
			SelectWork.sel_wait_flag[w->pl_id] = 1 ;
			return ;
		}
		if( SelectWork.end_sel_pl != w->pl_id ) break ;
		SelectWork.sel_end_status = ( SelectWork.sel_end_status + 1 ) % 11 ;
		key = w->sys_sw_buff->on ;
		if( SelectWork.sel_timer == 0 ) key = KEY_BUTTON ;
		if( key & ( KEY_BUTTON | KEY_START ) ){
			cs_snd_ok2( w->pl_id ) ;
			w->routine_0 ++ ;
			w->timer0 = 32 ;
			SelectWork.sel_wait_flag[w->pl_id] = 1 ;
			if( stage_type == 11 ){
				stage_type = SelectWork.sel_end_status ;
				if( !( ( ( ( Sys->secret_stage & 1 ) ? 0x100 : 0 ) | ( ( Sys->secret_stage & 2 ) ? 0x200 : 0 ) | 0xcff ) & ( 1 << stage_type ) ) ){
					stage_type = ( stage_type + 2 ) % 11 ;
				}
			}
			if( Sys->back_load_flag ) scene_file_req( SCENE_STAGE ) ;
			return ;
		}
		esel_sel_stg( w ) ;
		break ;
	case 4 :
		if( -- w->timer0 <= 0 ) w->routine_0 ++ ;
		break ;
	case 5 :
		w->routine_0 = 0 ;
		w->timer0 = 0 ;
		SelectWork.pl_r_no[w->pl_id] ++ ;
		if( SelectWork.freeDT == 5 ) SelectWork.sel_timer = 3000 ;
		SelectWork.end_sel_pl = 0 ;
		SelectWork.sel_end_status = 0 ;
		break ;
	}
}

/*==============================================================*/
/*	The handicap															*/
/*==============================================================*/
void esel_handi( PLAYER_WORK *w )
{
	Uint16 key ;

	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		SelectWork.now_sel_no[w->pl_id] = 8 ;
		w->rate_y = 5 ;
		if( w->pl_id == 0 ) w->rate_gy = 2 ;
		else w->rate_gy = 1 ;
		SelectWork.sel_wait_flag[w->pl_id] = 0 ;
	case 1 :
		key = w->sys_sw_buff->on ;
		if( key & ( KEY_BUTTON | KEY_START ) ){
			cs_snd_ok2( w->pl_id ) ;
			Sys->handicap[w->pl_id] = SelectWork.now_sel_no[w->pl_id] ;
			w->routine_0 ++ ;
			w->timer0 = 32 ;
			SelectWork.sel_wait_flag[w->pl_id] = 1 ;
			break ;
		}
		esel_sel_handi( w ) ;
		break ;
	case 2 :
		if( -- w->timer0 <= 0 ) w->routine_0 ++ ;
		break ;
	case 3 :
		w->routine_0 = 0 ;
		w->timer0 = 0 ;
		w->rate_gy = 0 ;
		SelectWork.pl_r_no[w->pl_id] ++ ;
		break ;
	}
}

/*==============================================================*/
/*	The opponent's side chooses next										*/
/*==============================================================*/
void esel_cng( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	SelectWork.pl_r_no[w->pl_id] ++ ;
	CS_Train_Work.key_cng_flag ^= 1 ;
	SelectWork.keep_sanka_flag |= em->pl_flag ;
	if( SelectWork.pl_r_no[em->pl_id] == 0 ) SelectWork.pl_r_no[em->pl_id] ++ ;
}

/*==============================================================*/
/*	The end: the select goes on once both sides are done				*/
/*==============================================================*/
void esel_end( PLAYER_WORK *w )
{
	switch( w->routine_3 ){
	case 0 :
		w->routine_3 ++ ;
		w->timer0 = 32 ;
		return ;
	case 1 :
		w->timer0 -- ;
		if( w->timer0 <= 1 ) Sys->no_attend_flag = 1 ;
		if( w->timer0 > 0 ) return ;
		w->timer0 = 0 ;
	}
	if( SelectWork.keep_sanka_flag != 3 ) SelectWork.r_no[0] ++ ;
	else if( SelectWork.pl_r_no[w->pl_id] == SelectWork.pl_r_no[w->pl_id ^ 1] && SelectWork.r_no[0] == 2 ) SelectWork.r_no[0] ++ ;
	w->routine_3 = 0 ;
	if( Sys->cs_mode_flag == HOME_NETWORK ) com_load_set( 1 ) ;
}

/* the team is full: 1 */
static int esel_char_exit_ck( PLAYER_WORK *w )
{
	SEL_WORK *sw = &SelectWork ;
	int ret = 0 ;

	if( sw->end_ratio == 0 ){
		if( w->team_cnt >= 3 ) ret = 1 ;
		else if( w->team_cnt > 1 && sw->now_sel_no[w->pl_id] == SEL_DC_END ) ret = 1 ;
		else if( w->team_cnt && w->pl_type == SEL_DC_END ) ret = 1 ;
	} else if( w->team_cnt == SelectWork.end_ratio ) {
		ret = 1 ;
	}
	return ret ;
}

/* the character in the cursor's cell, moved by dy and dx, may be chosen */
#define SEL_CAN( dy, dx )	SEL_BIT( mask, sel_grid[SelectWork.cursor_pos[side][1] + ( dy )][SelectWork.cursor_pos[side][0] + ( dx )] )

/* the cursor moved by the stick, through the cells of the characters that may be chosen */
static void esel_sel_crs( PLAYER_WORK *w )
{
	Uint32 mask[2] ;
	Uint16 key ;
	Sint8 side ;
	Sint16 dx, dy ;
	Sint16 x, y ;
	Sint8 no, old, pl ;

	key = w->sys_sw_buff->new & KEY_LEVER ;
	if( !key ) return ;
	side = w->pl_id ;
	dy = dx = 0 ;
	mask[0] = 0xffffffff ;
	mask[1] = 0x0000ffff ;
	mask[1] |= 0x00010000 ;
	if( SelectWork.freeDT != 4 ){
		mask[1] |= 0x00020000 ;
		mask[1] |= 0x00040000 ;
	}
	if( ( key & ( KEY_UP | KEY_LEFT ) ) == ( KEY_UP | KEY_LEFT ) ){
		dy -= 4 ;
	} else if( ( key & ( KEY_DOWN | KEY_LEFT ) ) == ( KEY_DOWN | KEY_LEFT ) ){
		dx = -4 ;
	} else if( ( key & ( KEY_UP | KEY_RIGHT ) ) == ( KEY_UP | KEY_RIGHT ) ){
		dx = 4 ;
	} else if( ( key & ( KEY_DOWN | KEY_RIGHT ) ) == ( KEY_DOWN | KEY_RIGHT ) ){
		dy = 4 ;
	} else if( ( key & KEY_UP ) == KEY_UP ){
		dy -= 4 ;
		dx = 4 ;
	} else if( ( key & KEY_DOWN ) == KEY_DOWN ){
		dy = 4 ;
		dx = -4 ;
	} else if( ( key & KEY_LEFT ) == KEY_LEFT ){
		dy -= 4 ;
		dx = -4 ;
	} else {
		dy = 4 ;
		dx = 4 ;
	}
	cursor_point[side][1] += dy ;
	cursor_point[side][0] += dx ;
	if( cursor_point[side][1] < 0 && cursor_point[side][0] < 0 ){
		if( SEL_CAN( -1, -1 ) ){
			SelectWork.cursor_pos[side][1] -- ;
			SelectWork.cursor_pos[side][0] -- ;
			cursor_point[side][1] = 44 ;
			cursor_point[side][0] = 44 ;
		} else if( SEL_CAN( -1, 0 ) ){
			SelectWork.cursor_pos[side][1] -- ;
			cursor_point[side][1] = 44 ;
			cursor_point[side][0] = 0 ;
		} else if( SEL_CAN( 0, -1 ) ){
			SelectWork.cursor_pos[side][0] -- ;
			cursor_point[side][1] = 0 ;
			cursor_point[side][0] = 44 ;
		} else {
			cursor_point[side][1] = 0 ;
			cursor_point[side][0] = 0 ;
		}
	} else if( cursor_point[side][1] >= 48 && cursor_point[side][0] >= 48 ){
		if( SEL_CAN( 1, 1 ) ){
			SelectWork.cursor_pos[side][1] ++ ;
			SelectWork.cursor_pos[side][0] ++ ;
			cursor_point[side][1] = 0 ;
			cursor_point[side][0] = 0 ;
		} else if( SEL_CAN( 1, 0 ) ){
			SelectWork.cursor_pos[side][1] ++ ;
			cursor_point[side][1] = 0 ;
			cursor_point[side][0] = 44 ;
		} else if( SEL_CAN( 0, 1 ) ){
			SelectWork.cursor_pos[side][0] ++ ;
			cursor_point[side][1] = 44 ;
			cursor_point[side][0] = 0 ;
		} else {
			cursor_point[side][1] = 44 ;
			cursor_point[side][0] = 44 ;
		}
	} else if( cursor_point[side][1] >= 48 && cursor_point[side][0] < 0 ){
		if( SEL_CAN( 1, -1 ) ){
			SelectWork.cursor_pos[side][1] ++ ;
			SelectWork.cursor_pos[side][0] -- ;
			cursor_point[side][1] = 0 ;
			cursor_point[side][0] = 44 ;
		} else if( SEL_CAN( 1, 0 ) ){
			SelectWork.cursor_pos[side][1] ++ ;
			cursor_point[side][1] = 0 ;
			cursor_point[side][0] = 0 ;
		} else if( SEL_CAN( 0, -1 ) ){
			SelectWork.cursor_pos[side][0] -- ;
			cursor_point[side][1] = 44 ;
			cursor_point[side][0] = 44 ;
		} else {
			cursor_point[side][1] = 44 ;
			cursor_point[side][0] = 0 ;
		}
	} else if( cursor_point[side][1] < 0 && cursor_point[side][0] >= 48 ){
		if( SEL_CAN( -1, 1 ) ){
			SelectWork.cursor_pos[side][1] -- ;
			SelectWork.cursor_pos[side][0] ++ ;
			cursor_point[side][1] = 44 ;
			cursor_point[side][0] = 0 ;
		} else if( SEL_CAN( -1, 0 ) ){
			SelectWork.cursor_pos[side][1] -- ;
			cursor_point[side][1] = 44 ;
			cursor_point[side][1] = 44 ;
		} else if( SEL_CAN( 0, 1 ) ){
			SelectWork.cursor_pos[side][0] ++ ;
			cursor_point[side][1] = 0 ;
			cursor_point[side][0] = 0 ;
		} else {
			cursor_point[side][1] = 0 ;
			cursor_point[side][0] = 44 ;
		}
	} else if( cursor_point[side][1] < 0 ){
		cursor_point[side][1] = 0 ;
		if( SEL_CAN( -1, 0 ) ){
			SelectWork.cursor_pos[side][1] -- ;
			cursor_point[side][1] = 44 ;
		} else if( ( key & ( KEY_UP | KEY_LEFT ) ) == ( KEY_UP | KEY_LEFT ) ){
			cursor_point[side][0] += 4 ;
			if( cursor_point[side][0] >= 48 ){
				cursor_point[side][0] = 44 ;
				if( SEL_CAN( -1, 1 ) ){
					SelectWork.cursor_pos[side][1] -- ;
					SelectWork.cursor_pos[side][0] ++ ;
					cursor_point[side][1] = 44 ;
					cursor_point[side][0] = 0 ;
				} else if( SEL_CAN( 0, 1 ) ){
					SelectWork.cursor_pos[side][0] ++ ;
					cursor_point[side][0] = 0 ;
				}
			}
		}
	} else if( cursor_point[side][0] < 0 ){
		cursor_point[side][0] = 0 ;
		if( SEL_CAN( 0, -1 ) ){
			SelectWork.cursor_pos[side][0] -- ;
			cursor_point[side][0] = 44 ;
		} else if( ( key & ( KEY_DOWN | KEY_LEFT ) ) == ( KEY_DOWN | KEY_LEFT ) ){
			cursor_point[side][1] += 4 ;
			if( cursor_point[side][1] >= 48 ){
				cursor_point[side][1] = 44 ;
				if( SEL_CAN( 1, -1 ) ){
					SelectWork.cursor_pos[side][1] ++ ;
					SelectWork.cursor_pos[side][0] -- ;
					cursor_point[side][1] = 0 ;
					cursor_point[side][0] = 44 ;
				} else if( SEL_CAN( 1, 0 ) ){
					SelectWork.cursor_pos[side][1] ++ ;
					cursor_point[side][1] = 0 ;
				}
			}
		}
	} else if( cursor_point[side][1] >= 48 ){
		cursor_point[side][1] = 44 ;
		if( SEL_CAN( 1, 0 ) ){
			SelectWork.cursor_pos[side][1] ++ ;
			cursor_point[side][1] = 0 ;
		} else if( ( key & ( KEY_DOWN | KEY_RIGHT ) ) == ( KEY_DOWN | KEY_RIGHT ) ){
			cursor_point[side][0] -= 4 ;
			if( cursor_point[side][0] < 0 ){
				cursor_point[side][0] = 0 ;
				if( SEL_CAN( 1, -1 ) ){
					SelectWork.cursor_pos[side][1] ++ ;
					SelectWork.cursor_pos[side][0] -- ;
					cursor_point[side][1] = 0 ;
					cursor_point[side][0] = 44 ;
				} else if( SEL_CAN( 0, -1 ) ){
					SelectWork.cursor_pos[side][0] -- ;
					cursor_point[side][0] = 44 ;
				}
			}
		}
	} else if( cursor_point[side][0] >= 48 ){
		cursor_point[side][0] = 44 ;
		if( SEL_CAN( 0, 1 ) ){
			SelectWork.cursor_pos[side][0] ++ ;
			cursor_point[side][0] = 0 ;
		} else if( ( key & ( KEY_UP | KEY_RIGHT ) ) == ( KEY_UP | KEY_RIGHT ) ){
			cursor_point[side][1] -= 4 ;
			if( cursor_point[side][1] < 0 ){
				cursor_point[side][1] = 0 ;
				if( SEL_CAN( -1, 1 ) ){
					SelectWork.cursor_pos[side][1] -- ;
					SelectWork.cursor_pos[side][0] ++ ;
					cursor_point[side][1] = 44 ;
					cursor_point[side][0] = 0 ;
				} else if( SEL_CAN( -1, 0 ) ){
					SelectWork.cursor_pos[side][1] -- ;
					cursor_point[side][1] = 44 ;
				}
			}
		}
	}
	y = SelectWork.cursor_pos[side][1] ;
	x = SelectWork.cursor_pos[side][0] ;
	no = sel_grid[y][x] ;
	old = SelectWork.now_sel_no[side] ;
	pl = w->pl_type ;
	SelectWork.now_sel_no[side] = no ;
	setbit_sel_ok_player( w, mask ) ;
	if( !SEL_BIT( mask, no ) && ( old == SEL_DC_RANDOM_C || old == SEL_DC_RANDOM_S ) ){
		w->rate_gx = old ;
		return ;
	}
	if( SEL_BIT( mask, no ) && ( no < PL_MAX || no == SEL_DC_END ) ){
		w->pl_type = no ;
		w->rate_gx = 0 ;
	}
	if( w->pl_type != pl ) cs_snd_chrcur( w->pl_id, w->pl_id ) ;
}

/* the characters a side may choose now, a bit each */
static void setbit_sel_ok_player( PLAYER_WORK *w, Uint32 *mask )
{
	int i ;

	mask[0] = Sys->use_player[0] ;
	mask[1] = Sys->use_player[1] ;
	if( Sys->fix_mode || !w->team_cnt ) mask[1] &= ~0x00010000 ;
	else mask[1] |= 0x00010000 ;
	if( SelectWork.freeDT != 4 ){
		mask[1] |= 0x00020000 ;
		mask[1] |= 0x00040000 ;
	}
	if( !Sys->same_char && w->team_cnt ){
		for( i = 0 ; i < w->team_cnt ; i ++ ) mask[w->team_pl_type[i] / 32] &= ~( 1 << ( w->team_pl_type[i] % 32 ) ) ;
	}
}

/* on a random cell, a character at random shown in turn */
static void esel_char_rnd( PLAYER_WORK *w )
{
	Sint16 old, no ;
	Sint8 same ;

	if( SelectWork.now_sel_no[w->pl_id] == SEL_DC_RANDOM_C || SelectWork.now_sel_no[w->pl_id] == SEL_DC_RANDOM_S || w->rate_gx ){
		if( -- SelectWork.free_timer1[w->pl_id] > 0 ) return ;
		SelectWork.free_timer1[w->pl_id] = 4 ;
		old = SelectWork.rnd_pl_type[w->pl_id] ;
		same = Sys->same_char ;
		if( Sys->game_timer % 3 ) same = 0 ;
		no = Rnd() % PL_MAX ;
		SelectWork.rnd_pl_type[w->pl_id] = esel_rnd_same_char_ck( w, no, old, same ) ;
		w->pl_type = SelectWork.rnd_pl_type[w->pl_id] ;
		cs_snd_chrcur( w->pl_id, w->pl_id ) ;
	}
}

/* the first character from no on that may be chosen and is not old */
static Sint8 esel_rnd_same_char_ck( PLAYER_WORK *w, Sint8 no, Sint8 old, Sint8 same )
{
	Uint32 mask[2] ;
	Sint8 i, q, r ;

	mask[0] = Sys->use_player[0] ;
	mask[1] = Sys->use_player[1] ;
	if( !same && w->team_cnt ){
		for( i = 0 ; i < w->team_cnt ; i ++ ){
			q = w->team_pl_type[i] / 32 ;
			r = w->team_pl_type[i] % 32 ;
			mask[q] &= ~( 1 << r ) ;
		}
	}
	for( i = 0 ; i < 48 ; i ++ ){
		q = no / 32 ;
		r = no % 32 ;
		if( ( mask[q] & ( 1 << r ) ) && old != no ) break ;
		no = ( no + 1 ) % 48 ;
	}
	return no ;
}

/* the colour, by the button the character was chosen with */
static void esel_sel_col( PLAYER_WORK *w, Uint16 key )
{
	Sint8 q, r ;
	Uint32 bit ;

	key &= 0x8770 ;
	if( !key ) return ;
	if( SelectWork.now_sel_no[w->pl_id] == SEL_DC_END && !Sys->fix_mode && w->team_cnt ){
		w->pl_type = w->team_pl_type[w->team_cnt] = -1 ;
		return ;
	}
	switch( key ){
	case 0x0100 :
		w->team_color[w->team_cnt] = esel_color_set( w, 0 ) ;
		break ;
	case 0x0200 :
		w->team_color[w->team_cnt] = esel_color_set( w, 1 ) ;
		break ;
	case 0x0400 :
		w->team_color[w->team_cnt] = esel_color_set( w, 2 ) ;
		break ;
	case 0x0010 :
		w->team_color[w->team_cnt] = esel_color_set( w, 3 ) ;
		break ;
	case 0x0020 :
		w->team_color[w->team_cnt] = esel_color_set( w, 4 ) ;
		break ;
	case 0x0040 :
		w->team_color[w->team_cnt] = esel_color_set( w, 5 ) ;
		break ;
	case 0x0700 :
		w->team_color[w->team_cnt] = esel_color_set( w, 6 ) ;
		break ;
	case 0x0070 :
		w->team_color[w->team_cnt] = esel_color_set( w, 7 ) ;
		break ;
	case 0x8000 :
		if( Sys->ex_col_flag ){
			q = w->pl_type / 32 ;
			r = w->pl_type % 32 ;
			if( Sys->cs_mode_flag != HOME_NETWORK ) bit = Sys->col_player[q] ;
			else if( USER_PL_ID == w->pl_id ) bit = col_open_bit[q] ;
			else bit = CS_net_vsconf->col_open[q] ;
			if( bit & ( 1 << r ) ) w->team_color[w->team_cnt] = esel_color_set( w, 8 ) ;
			else w->team_color[w->team_cnt] = esel_color_set( w, 0 ) ;
		} else {
			w->team_color[w->team_cnt] = esel_color_set( w, 0 ) ;
		}
		break ;
	default :
		w->team_color[w->team_cnt] = esel_color_set( w, 0 ) ;
		break ;
	}
	net_col_set( w->pl_id, w->team_cnt, w->team_color[w->team_cnt] ) ;
}

/* col, or the first colour no other member of the character has */
static Sint8 esel_color_set( PLAYER_WORK *w, Sint8 col )
{
	PLAYER_WORK *em = w->vs_player ;
	Sint8 no = w->team_pl_type[w->team_cnt] ;
	Sint16 used = 0 ;
	int i ;

	if( Sys->same_char && w->team_cnt ){
		for( i = 0 ; i < w->team_cnt ; i ++ ){
			if( w->team_pl_type[i] == no ) used |= 1 << w->team_color[i] ;
		}
	}
	if( em->team_cnt && ( SelectWork.keep_sanka_flag | Sys->entry_flag ) == 3 ){
		for( i = 0 ; i < em->team_cnt ; i ++ ){
			if( em->team_pl_type[i] == no ){
				if( SelectWork.freeDT != 5 ) used |= 1 << em->team_color[i] ;
				else if( em->team_color[i] != 8 ) used |= 1 << em->team_color[i] ;
			}
		}
	}
	if( !( used & ( 1 << col ) ) ) return col ;
	for( i = 0 ; i < 8 ; i ++ ){
		if( !( used & ( 1 << i ) ) ) return i ;
	}
	return 0 ;
}

/* once a character is chosen, the cursor moved off it to the nearest that may still be chosen */
static void esel_same_char_ck( PLAYER_WORK *w )
{
	Uint32 mask[2], half[2] ;
	Sint8 y, x, i, flag, no ;

	if( SelectWork.now_sel_no[w->pl_id] == SEL_DC_END && !SelectWork.end_ratio ){
		if( esel_crs_seek( w->pl_id, SEL_DC_END ) ){
			w->pl_type = SEL_DC_END ;
			w->rate_gx = 0 ;
			return ;
		}
	}
	if( SelectWork.now_sel_no[w->pl_id] == SEL_DC_RANDOM_C || SelectWork.now_sel_no[w->pl_id] == SEL_DC_RANDOM_S ) return ;
	if( w->rate_gx ) return ;
	if( Sys->same_char ) return ;
	setbit_sel_ok_player( w, mask ) ;
	y = SelectWork.cursor_pos[w->pl_id][1] ;
	x = SelectWork.cursor_pos[w->pl_id][0] ;
	flag = 0 ;
	if( y < 12 - x ){
		if( SEL_BIT( mask, sel_grid[y + 1][x + 1] ) ){
			SelectWork.cursor_pos[w->pl_id][1] ++ ;
			SelectWork.cursor_pos[w->pl_id][0] ++ ;
			flag = 1 ;
		}
	} else {
		if( SEL_BIT( mask, sel_grid[y - 1][x - 1] ) ){
			SelectWork.cursor_pos[w->pl_id][1] -- ;
			SelectWork.cursor_pos[w->pl_id][0] -- ;
			flag = 1 ;
		}
	}
	if( flag ) goto end ;
	if( SEL_BIT( mask, sel_grid[y + 1][x + 1] ) ){
		SelectWork.cursor_pos[w->pl_id][1] ++ ;
		SelectWork.cursor_pos[w->pl_id][0] ++ ;
	} else if( SEL_BIT( mask, sel_grid[y - 1][x - 1] ) ){
		SelectWork.cursor_pos[w->pl_id][1] -- ;
		SelectWork.cursor_pos[w->pl_id][0] -- ;
	} else if( SEL_BIT( mask, sel_grid[y + 1][x - 1] ) ){
		SelectWork.cursor_pos[w->pl_id][1] ++ ;
		SelectWork.cursor_pos[w->pl_id][0] -- ;
	} else if( SEL_BIT( mask, sel_grid[y - 1][x + 1] ) ){
		SelectWork.cursor_pos[w->pl_id][1] -- ;
		SelectWork.cursor_pos[w->pl_id][0] ++ ;
	} else if( SEL_BIT( mask, sel_grid[y][x + 1] ) ){
		SelectWork.cursor_pos[w->pl_id][0] ++ ;
	} else if( SEL_BIT( mask, sel_grid[y][x - 1] ) ){
		SelectWork.cursor_pos[w->pl_id][0] -- ;
	} else if( SEL_BIT( mask, sel_grid[y + 1][x] ) ){
		SelectWork.cursor_pos[w->pl_id][1] ++ ;
	} else if( SEL_BIT( mask, sel_grid[y - 1][x] ) ){
		SelectWork.cursor_pos[w->pl_id][1] -- ;
	} else {
		flag = 0 ;
		switch( flag ){	/* each search in turn, till one finds a cell */
		case 0 :
			for( i = 1 ; i + y < 12 ; i ++ ){
				if( SEL_BIT( mask, sel_grid[y + i][x + i] ) ){
					SelectWork.cursor_pos[w->pl_id][1] = y + i ;
					SelectWork.cursor_pos[w->pl_id][0] = x + i ;
					flag = 1 ;
					break ;
				}
			}
			if( flag ) break ;
		case 1 :
			for( i = -1 ; y + i > 0 ; i -- ){
				if( SEL_BIT( mask, sel_grid[y + i][x + i] ) ){
					SelectWork.cursor_pos[w->pl_id][1] = y + i ;
					SelectWork.cursor_pos[w->pl_id][0] = x + i ;
					flag = 1 ;
					break ;
				}
			}
			if( flag ) break ;
		case 2 :
			for( i = 1 ; y + i < 12 ; i ++ ){
				if( SEL_BIT( mask, sel_grid[y + i][x - i] ) ){
					SelectWork.cursor_pos[w->pl_id][1] = y + i ;
					SelectWork.cursor_pos[w->pl_id][1] = x - i ;
					flag = 1 ;
					break ;
				}
			}
			if( flag ) break ;
		case 3 :
			for( i = -1 ; y + i > 0 ; i -- ){
				if( SEL_BIT( mask, sel_grid[y + i][x - i] ) ){
					SelectWork.cursor_pos[w->pl_id][1] = y + i ;
					SelectWork.cursor_pos[w->pl_id][1] = x - i ;
					flag = 1 ;
					break ;
				}
			}
			if( flag ) break ;
		case 4 :
			if( w->pl_id == 0 ){
				half[0] = mask[0] & 0x0000ffff ;
				half[1] = mask[1] & 0x0000b03b ;
			} else {
				half[0] = mask[0] & 0xffff0000 ;
				half[1] = mask[1] & 0x00004fc4 ;
			}
			for( i = 0 ; i < 48 ; i ++ ){
				if( SEL_BIT( half, i ) ){
					if( esel_crs_seek( w->pl_id, i ) ){
						flag = 1 ;
						break ;
					}
				}
			}
			if( flag ) break ;
		case 5 :
			if( w->pl_id == 1 ){
				half[0] = mask[0] & 0x0000ffff ;
				half[1] = mask[1] & 0x0000b03b ;
			} else {
				half[0] = mask[0] & 0xffff0000 ;
				half[1] = mask[1] & 0x00004fc4 ;
			}
			i = 0 ;
			do {
				if( SEL_BIT( half, i ) ){
					if( esel_crs_seek( w->pl_id, i ) ) break ;
				}
			} while( ++ i < 48 ) ;
		}
	}
end :
	y = SelectWork.cursor_pos[w->pl_id][1] ;
	x = SelectWork.cursor_pos[w->pl_id][0] ;
	no = sel_grid[y][x] ;
	SelectWork.now_sel_no[w->pl_id] = no ;
	if( no < PL_MAX || no == SEL_DC_END ) w->pl_type = no ;
}

/* the groove's cursor moved by the stick, or turned round by itself */
#ifdef HOST_PORT
extern int ex_bank_listed( int k ) ;
extern void ex_bank_take( int side, int k ) ;
#endif

static void esel_sel_gv( register PLAYER_WORK *w )
{
	Sint8 n ;
	Uint16 on, ex, key ;
	Sint8 old ;
	Sint8 list[15] ;	/* six grooves, eight EX and the mixed entry */
	Sint8 cur ;

	on = w->sys_sw_buff->on ;
	key = ( on | w->sys_sw_buff->repeat ) & ( KEY_UP | KEY_DOWN ) ;
	ex = on & KEY_START ;
	old = SelectWork.groove_cur[w->pl_id] ;
	n = 0 ;
	esel_sel_gv_sub0( list, &n, w->pl_id ) ;
#ifdef HOST_PORT
	if( w->rate_y == 0 && w->routine_0 < 10 && mix_mode() ) list[n ++] = MIX_ENTRY ;
	mix_cursor[w->pl_id] = 0 ;
#endif
	if( ex ) SelectWork.rnd_pl_type[w->pl_id] ^= 1 ;
	if( SelectWork.rnd_pl_type[w->pl_id] ){
		if( -- SelectWork.free_timer1[w->pl_id] <= 0 ){
			SelectWork.free_timer1[w->pl_id] = 4 ;
			SelectWork.groove_cur[w->pl_id] = ( SelectWork.groove_cur[w->pl_id] + n - 1 ) % n ;
		}
	} else if( key & KEY_UP ){
		SelectWork.groove_cur[w->pl_id] = ( SelectWork.groove_cur[w->pl_id] + n - 1 ) % n ;
	} else if( key & KEY_DOWN ){
		SelectWork.groove_cur[w->pl_id] = ( SelectWork.groove_cur[w->pl_id] + 1 ) % n ;
	}
	cur = SelectWork.groove_cur[w->pl_id] ;
	w->groove = list[cur] ;
#ifdef HOST_PORT
	if( list[cur] == MIX_ENTRY ){
		mix_cursor[w->pl_id] = 1 ;
		w->groove = list[0] ;
	}
#endif
#ifdef HOST_PORT	/* 6 to 13 in the list: an EX groove, played from the side's own place */
	if( Sys->cs_mode_flag != HOME_NETWORK && list[cur] >= 6 && list[cur] != MIX_ENTRY ){
		w->groove = 6 + w->pl_id ;
		ex_bank_take( w->pl_id, list[cur] - 6 ) ;
		ex_pick[w->pl_id] = list[cur] - 6 ;
	}
#endif
	if( old != cur ) cs_snd_cur3( w->pl_id ) ;
}

/* the grooves a side may choose, in order */
static void esel_sel_gv_sub0( Sint8 *list, Sint8 *n, Sint8 side )
{
	Sint8 i, cnt ;

	cnt = 0 ;
	if( !Sys->groove_enable ){
		for( i = 0 ; i < 6 ; i ++ ){
			list[i] = i ;
			cnt ++ ;
		}
	} else {
		for( i = 0 ; i < 6 ; i ++ ){
			if( Sys->groove_enable & ( 1 << i ) ){
				list[cnt] = i ;
				cnt ++ ;
			}
		}
	}
	if( Sys->cs_mode_flag != HOME_NETWORK ){
		if( Sys->edit_groove_flag ){
#ifdef HOST_PORT
			for( i = 0 ; i < 8 ; i ++ ){
				if( !ex_bank_listed( i ) ) continue ;
				list[cnt] = i + 6 ;
				cnt ++ ;
			}
#else
			for( i = 0 ; i < 2 ; i ++ ){
				list[cnt] = i + 6 ;
				cnt ++ ;
			}
#endif
		}
	} else if( Sys->edit_groove_flag ){
		if( USER_PL_ID == player_work[side].pl_id ){
			if( CS_Option_Work.edit_groove_flag ){
				for( i = 0 ; i < 2 ; i ++ ){
					if( ex_usable_check( &CS_Groove_Work[i] ) ){
						list[cnt] = i + 6 ;
						cnt ++ ;
					}
				}
			}
		} else if( CS_net_vsconf->edit_groove[0].point_free == 2 ){
			for( i = 0 ; i < 2 ; i ++ ){
				if( ex_usable_check( &CS_net_vsconf->edit_groove[i] ) ){
					list[cnt] = i + 6 ;
					cnt ++ ;
				}
			}
		}
	}
	*n = cnt ;
}

/* the groove set when only one may be chosen: 1 then */
static int esel_sel_gv_inick( PLAYER_WORK *w )
{
	int i, n ;
	Sint8 no ;

	if( !Sys->groove_enable ){
		w->groove = 0 ;
		return 0 ;
	}
	n = 0 ;
	for( i = 7 ; i >= 0 ; i -- ){
		if( Sys->groove_enable & ( 1 << i ) ){
			n ++ ;
			no = i ;
		}
	}
	w->groove = no ;
	if( n == 1 ) return 1 ;
	return 0 ;
}

#ifdef HOST_PORT
/*==============================================================*/
/*	Mixed grooves: the badges, and the side's label				*/
/*==============================================================*/
static const Uint32 mix_colour[6] = { 0xff26ff00, 0xff00d2ff, 0xff00ffbf, 0xffc36dff, 0xfffaff19, 0xffff0c0c } ;

/* each picked fighter's groove on the corner of the portrait: the letter in its colour, an EX groove's number */
void mix_select_badges( void )
{
	static const Float row[3] = { 30.0f, 126.0f, 222.0f } ;
	char s[4] ;
	int side, slot, g ;

	for( side = 0 ; side < 2 ; side ++ ){
		if( !mix_on[side] ) continue ;
		/* the side's choice, under the column's GROOVE SELECT */
		host_outline_text( ( side ? 460.0f : 180.0f ) - host_outline_text( 0.0f, 0.0f, 0.0f, "GROOVE RMX", 14.0f, 0 ) / 2.0f, 448.0f, 3.0f, "GROOVE RMX", 14.0f, 0 ) ;
		for( slot = 0 ; slot < 3 ; slot ++ ){
			if( !( mix_set[side] & ( 1 << slot ) ) ) continue ;
			g = mix_gr[side][slot] ;
			if( g < 6 ) sprintf( s, "%c", "CAPSNK"[g] ) ;
			else sprintf( s, "%d", g - 5 ) ;
			host_outline_text( ( side ? 600.0f : 40.0f ) - host_outline_text( 0.0f, 0.0f, 0.0f, s, 24.0f, 0 ) / 2.0f, row[slot], 3.0f, s, 24.0f, g < 6 ? mix_colour[g] : 0 ) ;
		}
	}
}
/* the arcade list's place on screen */
#define MIX_LIST_X		320.0f
#define MIX_LIST_Y		110.0f	/* the first row's top, and a row to the next */
#define MIX_LIST_STEP	33.85f
#define MIX_LIST_H		20.0f

/*==============================================================*/
/*	The arcade's own select (select.c): MIXED GROOVE after the	*/
/*	last groove of its list, and on to this select for the rest	*/
/*==============================================================*/
/* the list: Versus's own, then MIXED GROOVE */
static int arc_list( Sint8 *list, int side )
{
	Sint8 n = 0 ;

	esel_sel_gv_sub0( list, &n, side ) ;
	if( mix_mode() ) list[n ++] = MIX_ENTRY ;
	return n ;
}

/* the side's cursor on entry cur: its groove taken, and the list scrolled to show it */
static void arc_take( PLAYER_WORK *w, const Sint8 *list, int n, int cur )
{
	int side = w->pl_id, g = list[cur] ;

	arc_cur[side] = cur ;
	mix_list[side] = g == MIX_ENTRY ;
	if( g < 6 ) w->groove = g ;
	else if( g != MIX_ENTRY ){
		ex_was[side] = CS_Groove_Work[side] ;
		ex_bank_take( side, g - 6 ) ;
		ex_pick[side] = g - 6 ;
		ex_new[side] = 1 ;
		w->groove = 6 + side ;
	}
	if( cur < mix_scroll ) mix_scroll = cur ;
	if( cur > mix_scroll + 7 ) mix_scroll = cur - 7 ;
}

/* its groove step, a frame: 1 when the cursor moved. down and up are this frame's */
int mix_list_move( PLAYER_WORK *w, int down, int up )
{
	Sint8 list[15] ;
	int n = arc_list( list, w->pl_id ) ;

	if( !up && !down ) return 0 ;
	arc_take( w, list, n, ( arc_cur[w->pl_id] + ( up ? n - 1 : 1 ) ) % n ) ;
	return 1 ;
}

/* a frame's start, before the sides move */
void mix_list_frame( void )
{
	ex_new[0] = ex_new[1] = 0 ;
}

/* the arrows: the ranking page's own two (its models 24 and 25), white as there */
#define MIX_ARROW_SLOT	3200
#define MIX_ARROW_NEAR	0.12f
static PLAYER_WORK *mix_arrow_w[2] ;	/* up, down */

static void mix_arrow_move( PLAYER_WORK *w )
{
}

static void mix_arrow_set( void )
{
	static Uint8 *keep ;
	PLAYER_WORK *w ;
	void *obj ;
	int i ;

	for( i = 0 ; i < 2 ; i ++ ){
		mix_arrow_w[i] = NULL ;
		obj = host_borrow( &keep, SCENE_OPT_RANK, 24 + i, MIX_ARROW_SLOT ) ;
		if( obj == NULL || ( w = Pull_work( NULL, 5, 1 ) ) == NULL ) continue ;
		w->jmp_addr = mix_arrow_move ;
		w->obj_no = 24 + i ;
		w->obj = obj ;
		/* the model is some 98 units off, at the screen's left: drawn smaller about the eye, the same
		   on screen but in front of the list, then moved to its middle, above and below it */
		w->draw_type = OBJ_POS | OBJ_SCALE ;
		w->scale.x = w->scale.y = w->scale.z = MIX_ARROW_NEAR ;
		w->pos.x = 88.0f * MIX_ARROW_NEAR ;
		w->pos.y = ( i ? 15.8f : -9.5f ) * MIX_ARROW_NEAR ;
		w->pos.z = 0.0f ;
		w->col = op_argb_tbl[0] ;
		w->in_screen = 0 ;
		mix_arrow_w[i] = w ;
	}
}

/* the groove screen set up: each side on the groove it has */
void mix_list_set( void )
{
	Sint8 list[15] ;
	PLAYER_WORK *w ;
	int i, n, k, want ;

	mix_scroll = 0 ;
	mix_list_frame() ;
	for( i = 0 ; i < 2 ; i ++ ){
		w = &player_work[i] ;
		arc_cur[i] = mix_list[i] = 0 ;
		if( !( Sys->sanka_flag & ( 1 << i ) ) ) continue ;
		n = arc_list( list, i ) ;
		want = w->groove < 6 ? w->groove : 6 + ex_pick[i] ;
		for( k = 0 ; k < n && list[k] != want ; k ++ ) ;
		arc_take( w, list, n, k < n ? k : 0 ) ;
	}
	mix_arrow_set() ;
}

/* the list's own part, a frame: the rows without a name model (EX3 to EX8 and MIXED GROOVE,
   by the names the other select has for them), and an arrow where there is more */
void mix_list_label( void )
{
	Sint8 list[15] ;
	int n = arc_list( list, 0 ), i, lit ;
	Float y ;

	if( SelectWork.sel_timer < 125 ) return ;
	for( i = mix_scroll ; i < n && i < mix_scroll + 8 ; i ++ ){
		if( list[i] < 8 ) continue ;
		lit = ( ( Sys->sanka_flag & 1 ) && arc_cur[0] == i ) || ( ( Sys->sanka_flag & 2 ) && arc_cur[1] == i ) ;
		y = MIX_LIST_Y + MIX_LIST_STEP * ( i - mix_scroll ) ;
		if( list[i] == MIX_ENTRY ) mix_label( MIX_LIST_X, y, 3.0f, MIX_LIST_H, lit ? 0xffffffffu : 0xff8c8c8cu ) ;
		else ex_label( list[i] - 6, MIX_LIST_X, y, 3.0f, MIX_LIST_H, lit ? 0xffffffffu : 0xff8c8c8cu ) ;
	}
	if( mix_arrow_w[0] != NULL ) mix_arrow_w[0]->in_screen = mix_scroll > 0 ;
	if( mix_arrow_w[1] != NULL ) mix_arrow_w[1]->in_screen = mix_scroll + 8 < n ;
}

/* the grooves chosen: 1 when a side took mixed, and this select takes over */
int mix_list_leave( void )
{
	int i ;

	if( !mix_list[0] && !mix_list[1] ) return 0 ;
	for( i = 0 ; i < 2 ; i ++ ){
		mix_side[i] = mix_list[i] ;
		mix_kept[i] = mix_list[i] ? 0 : player_work[i].groove < 6 ? player_work[i].groove : 6 + ex_pick[i] ;
		mix_list[i] = 0 ;
	}
	mix_from = 1 ;
	mix_easy = Sys->easy_sel_flag ;
	Sys->easy_sel_flag = 1 ;
	Sys->r_no_3 = 0 ;
	return 1 ;
}

/* this select over */
void mix_select_end( void )
{
	if( !mix_from ) return ;
	mix_from = 0 ;
	Sys->easy_sel_flag = mix_easy ;
}

/* a game starting: nothing left over from a select broken off */
void mix_select_reset( void )
{
	mix_from = 0 ;
	mix_on[0] = mix_on[1] = 0 ;
	mix_list[0] = mix_list[1] = 0 ;
	mix_scroll = 0 ;
}
#endif
