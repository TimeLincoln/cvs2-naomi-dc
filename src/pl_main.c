/* The fighters' frame: who faces where, their stick and buttons read, the order they move in, a
   fighter's start, its move by routine, its guard, and the commands' works cleared. */
#include "player.h"
#include "pl2d_def.h"
#ifdef HOST_PORT
#include "groove_run.h"	/* Groove Endless's cards (port/sys/groove_run.c): each hook below is inert until a run starts */
#endif

extern void *memset( void *s, int c, unsigned long n ) ;

#define KEY_LR	( KEY_LEFT | KEY_RIGHT )	/* the stick's two sides, swapped for a fighter facing right */

Uint8 reversal_timer[2] ;	/* the frames each side's REVERSAL! is shown */
static Sint16 vital_rec_timer[2] ;	/* the frames before each side's life comes back, on the Dreamcast */
static Sint8 vital_rec_flag[2] ;	/* and set while it does */
Sint16 catch_rl, catch_x, catch_em_x ;	/* a throw's way, and the two places, kept for an escape */
Sint8 pl_action_flag[2] ;	/* set as each side attacks or throws */
Sint8 gp_penalty[2], gp_hp_max[2], gp_hp_min[2] ;	/* the groove's penalty and life limits */
static Sint16 gp_penalty_timer[2], gp_hp_max_timer[2], gp_hp_min_timer[2], gp_jmark_timer[2] ;	/* the groove's timers: the round's time as it starts, read by nothing */
Sint8 gp_guard_timer[2] ;	/* the frames each side has held back, up to 40 */
extern const Sint8 *pl_guard_rec_tbl[] ;	/* each character's guard levels */
extern void ( *pl_sp_clr_jmp[] )( PLAYER_WORK *w ) ;	/* each character's commands cleared */

static void player_move_main( void ) ;
static void pl_lever_set( PLAYER_WORK *w ) ;
static void chr_dir_sub( PLAYER_WORK *w, PLAYER_WORK *em ) ;
static void player_move( PLAYER_WORK *w ) ;
static void pl_init( PLAYER_WORK *w ) ;
static void pl_move( PLAYER_WORK *w ) ;
static void vit_rcv_sub( PLAYER_WORK *w ) ;

/****************************************************************/
/*			The two fighters' frame: their facing, their		*/
/*			switches, their moves and which is drawn in front	*/
/****************************************************************/
void move_player_work( void )
{
	chr_dir_sub( &player_work[0], &player_work[1] ) ;
	chr_dir_sub( &player_work[1], &player_work[0] ) ;
	player_work[0].jump_flag_old = player_work[0].jump_flag ;
	player_work[1].jump_flag_old = player_work[1].jump_flag ;
	player_work[1].reversal_flag = player_work[0].reversal_flag = 0 ;
	if( Sys->slow_busy_flag == 0 ){
		pl_lever_set( &player_work[0] ) ;
		pl_lever_set( &player_work[1] ) ;
		player_move_main() ;
	}
	if( player_work[0].yusen_flag != 0 || player_work[1].yusen_flag != 0 ){
		player_work[0].pl_chr_prio = 0 ;
		player_work[1].pl_chr_prio = 0 ;
		if( player_work[0].yusen_flag != 0 ){
			if( player_work[0].yusen_flag < 0 ){
				if( player_work[1].yusen_flag < 0 ) player_work[1].pl_chr_prio += 8 ;
				else player_work[0].pl_chr_prio += 8 ;
			}
			else player_work[1].pl_chr_prio += 8 ;
		} else if( player_work[1].yusen_flag < 0 ) player_work[1].pl_chr_prio += 8 ;
		else player_work[0].pl_chr_prio += 8 ;
		if( player_work[0].pl_chr_prio < player_work[1].pl_chr_prio ){
			player_work[0].obj_prio = 3 ;
			player_work[1].obj_prio = 4 ;
		} else {
			player_work[0].obj_prio = 4 ;
			player_work[1].obj_prio = 3 ;
		}
	} else {
		pl_yusen_set( &player_work[0] ) ;
		pl_yusen_set( &player_work[1] ) ;
		if( player_work[0].catch_flag == 0 && player_work[1].catch_flag == 0 ){
			if( player_work[0].pl_chr_prio < player_work[1].pl_chr_prio ){
				player_work[0].obj_prio = 3 ;
				player_work[1].obj_prio = 4 ;
			} else {
				player_work[0].obj_prio = 4 ;
				player_work[1].obj_prio = 3 ;
			}
		} else {
			if( player_work[0].catch_flag == 1 ){
				if( player_work[1].pl_catch_prio == 0 ){
					player_work[0].obj_prio = 4 ;
					player_work[1].obj_prio = 3 ;
				} else {
					player_work[0].obj_prio = 3 ;
					player_work[1].obj_prio = 4 ;
				}
			} else if( player_work[0].pl_catch_prio == 0 ){
				player_work[1].obj_prio = 4 ;
				player_work[0].obj_prio = 3 ;
			} else {
				player_work[1].obj_prio = 3 ;
				player_work[0].obj_prio = 4 ;
			}
		}
	}
}

/*==============================================================*/
/*	The two fighters moved: the one whose catch_flag is above 0	*/
/*	first, else in an order at random; one below 0 moves twice	*/
/*==============================================================*/
static void player_move_main( void )
{
	if( player_work[0].catch_flag != 0 || player_work[1].catch_flag != 0 ){
		if( player_work[0].catch_flag > 0 ){
			player_move( &player_work[0] ) ;
			player_move( &player_work[1] ) ;
		} else {
			player_move( &player_work[1] ) ;
			player_move( &player_work[0] ) ;
		}
	} else if( !( Rnd() & 1 ) ){
		player_move( &player_work[0] ) ;
		player_move( &player_work[1] ) ;
		if( player_work[0].catch_flag < 0 ) player_move( &player_work[0] ) ;
	} else {
		player_move( &player_work[1] ) ;
		player_move( &player_work[0] ) ;
		if( player_work[1].catch_flag < 0 ) player_move( &player_work[1] ) ;
	}
}

/*==============================================================*/
/*	The stick and buttons read for this frame: as they are,		*/
/*	back and forward by the facing, and by pl_chr_dir			*/
/*==============================================================*/
static void pl_lever_set( PLAYER_WORK *w )
{
	Uint16 sw ;

	if( !w->pl_enemy_flag ){
		w->pl_io_buff.old = w->pl_io_buff.new ;
		w->pl_io_buff.on1 = w->pl_io_buff.on ;
		w->pl_io_buff.new = w->sw_buff->new ;
		w->pl_io_buff.on = ~w->pl_io_buff.old & w->pl_io_buff.new ;
		w->pl_io_buff.off = ~w->pl_io_buff.new & w->pl_io_buff.old ;
		w->pl_io_buff.trg = w->pl_io_buff.new ^ w->pl_io_buff.old ;
		w->pl_sw_buff.old = w->pl_sw_buff.new ;
		w->pl_sw_buff.on1 = w->pl_sw_buff.on ;
		w->pl_sw_buff.new = w->pl_io_buff.new ;
		w->pl_sw_buff.on = w->pl_io_buff.on ;
		w->pl_sw_buff.off = w->pl_io_buff.off ;
		if( w->chr_dir ){
			if( ( sw = w->pl_sw_buff.new & KEY_LR ) && sw != KEY_LR ) w->pl_sw_buff.new ^= KEY_LR ;
			if( ( sw = w->pl_sw_buff.on & KEY_LR ) && sw != KEY_LR ) w->pl_sw_buff.on ^= KEY_LR ;
			if( ( sw = w->pl_sw_buff.off & KEY_LR ) && sw != KEY_LR ) w->pl_sw_buff.off ^= KEY_LR ;
		}
		w->pl_sw_buff.trg = w->pl_sw_buff.new ^ w->pl_sw_buff.old ;
		w->atck_lever = w->pl_sw_buff.new ;
		w->pl_sp_buff.old = w->pl_sp_buff.new ;
		w->pl_sp_buff.on1 = w->pl_sp_buff.on ;
		w->pl_sp_buff.new = w->pl_io_buff.new ;
		w->pl_sp_buff.on = w->pl_io_buff.on ;
		w->pl_sp_buff.off = w->pl_io_buff.off ;
		if( w->pl_chr_dir ){
			if( ( sw = w->pl_sp_buff.new & KEY_LR ) && sw != KEY_LR ) w->pl_sp_buff.new ^= KEY_LR ;
			if( ( sw = w->pl_sp_buff.on & KEY_LR ) && sw != KEY_LR ) w->pl_sp_buff.on ^= KEY_LR ;
			if( ( sw = w->pl_sp_buff.off & KEY_LR ) && sw != KEY_LR ) w->pl_sp_buff.off ^= KEY_LR ;
		}
		w->pl_sp_buff.trg = w->pl_sp_buff.new ^ w->pl_sp_buff.old ;
		if( pl_win_ck( w ) != 1 ) return ;
		w->atck_lever = 0 ;
		if( w->routine_1 == 4 && w->routine_1 == 6 ) return ;	/* never both: the switches are always cleared */
	}
	memset( &w->pl_sw_buff, 0, sizeof( PL_SW ) * 3 ) ;
}

/*==============================================================*/
/*	pl_chr_dir: 1 when em is on w's left, kept while they are		*/
/*	within 8 of each other										*/
/*==============================================================*/
static void chr_dir_sub( PLAYER_WORK *w, PLAYER_WORK *em )
{
	Sint16 dx ;
	Uint8 rl ;

	dx = w->xyz.x.w.h - em->xyz.x.w.h ;
	if( dx < 0 ){
		rl = 1 ;
		dx = -dx ;
	} else {
		rl = 0 ;
	}
	dx += 8 ;
	if( dx > 16 ) w->pl_chr_dir = rl ;
}

/*==============================================================*/
/*	A fighter's move for the frame: its start the first time	*/
/*==============================================================*/
static void player_move( PLAYER_WORK *w )
{
	if( w->routine_0 == 0 ){
		pl_init( w ) ;
		w->in_screen = 1 ;
		w->chr_dir = w->pl_id ^ 1 ;
	} else {
		pl_move( w ) ;
	}
}

/*==============================================================*/
/*	A fighter's start: on the floor at its side's place, with	*/
/*	its vitality, standing										*/
/*==============================================================*/
static void pl_init( PLAYER_WORK *w )
{
	land_pos_set( w ) ;
	pl_to_clr( w ) ;
	w->be_flag = 1 ;
	w->routine_0 ++ ;
	w->routine_1 = 7 ;
	w->routine_2 = 0 ;
	w->routine_3 = 0 ;
	pl_type_set( w ) ;
	oni_tbl_set() ;
#ifdef CVS2_REV2
	w->xyz = pl_init_pos_tbl[w->pl_id] ;
#else
	w->xyz.x.l = pl_init_pos_tbl[w->pl_id].x.l ;
	w->xyz.y.l = pl_init_pos_tbl[w->pl_id].y.l ;
	w->xyz.z.l = pl_init_pos_tbl[w->pl_id].z.l ;
#endif
	w->land_pos = w->xyz.y.w.h ;
	pl_action_flag[w->pl_id] = 0 ;
	gp_guard_timer[w->pl_id] = 0 ;
	gp_penalty[w->pl_id] = 0 ;
	gp_hp_max[w->pl_id] = 0 ;
	gp_hp_min[w->pl_id] = 0 ;
	gp_jmark_timer[w->pl_id] = Sys->round_timer0 ;
	gp_penalty_timer[w->pl_id] = Sys->round_timer0 ;
	gp_hp_max_timer[w->pl_id] = Sys->round_timer0 ;
	gp_hp_min_timer[w->pl_id] = Sys->round_timer0 ;
	w->pl_piyo_flag = 0 ;
	w->dm_dm_cnt = 0 ;
	w->win_flag = 0 ;
	if( Sys->win_player == w->pl_id ){
		w->damage_new = w->keep_damage_new ;
		w->damage_old = w->keep_damage_new ;
	} else {
		w->damage_new = w->damage_max ;
		w->damage_old = w->damage_max ;
	}
#ifdef CVS2_REV2
	if( Sys->battle_type == BATTLE_SINGLE ){
		w->damage_new = w->damage_max ;
		w->damage_old = w->damage_max ;
	}
#ifdef TARGET_DC
	if( surv_team && !w->pl_enemy_flag ){	/* the ratio run: each member's own vitality, what is left */
		w->damage_new = w->damage_old = w->damage_max * surv_hp[w->team_order[w->team_no]] / 1000 ;
	}
	else if( Sys->cs_mode_flag == HOME_SURVIVAL && !surv_team ){	/* survival */
		if( w->pl_demo_bit & 16 ){
			w->damage_new = w->keep_damage_new ;
			w->damage_old = w->keep_damage_new ;
		} else {
			w->damage_new = w->damage_max ;
			w->damage_old = w->damage_max ;
		}
	}
	if( Sys->cs_mode_flag == HOME_VERSUS || Sys->cs_mode_flag == HOME_REPLAY ){	/* versus and replays: the vitality by the handicap */
		if( Sys->win_player != w->pl_id || Sys->round_mode ){
			w->damage_old = w->damage_new = w->damage_max / 8 * Sys->handicap[w->pl_id] ;
			w->vs_damage_max = w->damage_new ;
		}
	}
#endif
#else
	if( Sys->round_mode ){
		w->damage_new = w->damage_max ;
		w->damage_old = w->damage_max ;
	}
#endif
	pl_char_set( w, 0, 0 ) ;
	if( Sys->appear_skip ) pl_to_normal( w ) ;
}

/*==============================================================*/
/*	The guard at its start: full, less in the grooves that		*/
/*	parry or Just Defend										*/
/*==============================================================*/
void gc_init( PLAYER_WORK *w )
{
	w->guard_rec_wait = 0 ;
	w->guard_max = 48 ;
	if( w->blocking_flag == 1 ) w->guard_max = w->guard_max * 80 / 100 ;
	if( w->just_defence_ok == 1 ) w->guard_max = w->guard_max * 90 / 100 ;
#ifdef HOST_PORT
	gr_side( w->pl_id ) ;
	if( w->pl_enemy_flag == 0 ) w->guard_max = gr_guard( w->guard_max ) ;	/* Groove Endless's guard cards */
	if( w->pl_enemy_flag == 0 ) gr_note_guard( w->team_no >= 0 && w->team_no < 3 ? w->team_order[w->team_no] : -1, w->guard_max ) ;
#endif
	w->guard_point = w->guard_max ;
	w->guard_rec_timer = 0 ;
}

/*==============================================================*/
/*	The guard's level shown, 31 while it is over half			*/
/*==============================================================*/
void gc_ctr_set( PLAYER_WORK *w )
{
	const Sint8 *tbl ;

	if( w->blocking_flag ) goto max ;
	if( !w->just_defence_ok && w->guard_point < w->guard_max / 2 ){
		tbl = pl_guard_rec_tbl[w->pl_type] ;
		w->guard_rec_timer = tbl[w->guard_point] ;
	} else {
	max :
		w->guard_rec_timer = 31 ;
	}
}

/*==============================================================*/
/*	Every command's work cleared, then the character's own		*/
/*==============================================================*/
void pl_com_all_clr( PLAYER_WORK *w )
{
	int i ;

	for( i = 0 ; i < 12 ; i ++ ) pl_com_clr( &w->sys_com_w[i] ) ;
	pl_sp_clr_jmp[w->pl_type]( w ) ;
}

/*==============================================================*/
/*	The special moves' command works cleared					*/
/*==============================================================*/
void pl_command_clr( PLAYER_WORK *w )
{
	int i ;

	for( i = 0 ; i < 24 ; i ++ ) pl_com_clr( &w->com_w[i] ) ;
}

/*==============================================================*/
void pl_com_clr( COM_WORK *cw )
{
	cw->pl_check_no = 0 ;
	cw->pl_check_ptr = 0 ;
	cw->pl_check_cnt = 0 ;
	cw->pl_check_dir = 0 ;
	cw->pl_check_timer = 0 ;
	cw->pl_sw_flag = 0 ;
	cw->pl_check_ok = 0 ;
}

/*==============================================================*/
/*	A fighter's move by its routine_1, and its KO's sound		*/
/*==============================================================*/
void pl_move_2( PLAYER_WORK *w )
{
	static void ( *pl_move_tbl[] )( PLAYER_WORK *w ) = {
		pl_move0, pl_move1, pl_move2, pl_move3, pl_move4, pl_move5, pl_move6, pl_move7,
	} ;
	PLAYER_WORK *em = w->vs_player ;
	PL2D_LOCAL *elw = PL2D_LW( em ) ;

	if( ( w->pl_special_req | em->pl_special_req ) == 0 ){
		if( w->pl_enemy_flag != 0 ){
			if( em_eye_ck( w ) == 1 ) em_eye_set( w ) ;
		} else {
			pl_special_ck( w ) ;
		}
		timer_dec_sub( w ) ;
		pl_move_tbl[w->routine_1]( w ) ;
	} else if( w->pl_special_req != 0 ){
		if( w->pl_enemy_flag != 0 ){
			if( em_eye_ck( w ) == 1 ) em_eye_set( w ) ;
		} else {
			pl_special_ck( w ) ;
		}
		timer_dec_sub( w ) ;
		pl_move_tbl[w->routine_1]( w ) ;
	}
	pl_r_check( w ) ;
	if( w->pl_dead_vc == 2 ){
		w->pl_dead_vc = 3 ;
		w->pl_dead_vc_time = 3 ;
		slow_time_set( w, 0 ) ;
	}
	if( w->pl_dead_vc == 3 && -- w->pl_dead_vc_time == 0 ){
		w->pl_dead_vc = 4 ;
		if( w->dam_type != 34 ){
			if( em->pl_type != PL_SHIN_GOUKI || !elw->ko_mute_flag ) CpSnd_pl_vo_Req( w, 0 ) ;
		} else CpSnd_pl_vo_Req( w, 23 ) ;
	}
	hit_type_clr( w ) ;
	pl_type_changer( w ) ;
	yoke_checker( w ) ;
}

/*==============================================================*/
/*	A fighter's move in the fight								*/
/*==============================================================*/
static void pl_move( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	target_dist( w ) ;
	if( ( ( w->pl_special_req == 0 ) | ( em->pl_special_req == 0 ) ) && w->routine_2 != 8 ) sp_gauge_sub( w ) ;
	vit_rcv_sub( w ) ;
#ifdef TARGET_DC
	switch( Sys->guard_gauge_mode[w->pl_id] ){
	case 0:
		if( w->guard_gauge_mode_old != Sys->guard_gauge_mode[w->pl_id] ){
			if( w->guard_gauge_mode_old == 1 ){
				gc_init( w ) ;
				break ;
			}
		}
		break ;
	case 2:
	case 3:
		break ;
	case 1:
		if( w->guard_point > 0 ) w->guard_point = 0 ;
		break ;
	}
	if( w->guard_gauge_mode_old != Sys->guard_gauge_mode[w->pl_id] ){
		gc_ctr_set( w ) ;
		w->guard_gauge_mode_old = Sys->guard_gauge_mode[w->pl_id] ;
	}
#endif
	pl_move_2( w ) ;
}

/*==============================================================*/
void vit_rcv_time_set( PLAYER_WORK *w )
{
#ifdef TARGET_DC
	if( Sys->life_type[w->pl_id] == 2 || Sys->life_type[w->pl_id] == 1 ){
		vital_rec_timer[w->master_id] = 60 ;
		vital_rec_flag[w->pl_id] = 0 ;
	}
#endif
}

/*==============================================================*/
static void vit_rcv_sub( PLAYER_WORK *w )
{
#ifdef TARGET_DC
	if( w->routine_1 != 0 ) return ;
	if( special_req_ck() == 1 ) return ;
	switch( Sys->life_type[w->pl_id] ){
	case 2:
		w->damage_new = w->damage_new ;	/* left out of the build */
		break ;
	default:
		break ;
	case 1:
		if( w->damage_new > w->pinch_vital ){
			w->damage_new = w->pinch_vital ;
			vital_rec_flag[w->pl_id] = 0 ;
		} else if( vital_rec_flag[w->pl_id] ){
			w->damage_new += 200 ;
			if( w->damage_new > w->pinch_vital ){
				w->damage_new = w->pinch_vital ;
				vital_rec_flag[w->pl_id] = 0 ;
			}
		}
		break ;
	case 0:
	case 3:
		return ;
	}
	if( vital_rec_flag[w->pl_id] ){
		if( Sys->cs_mode_flag == HOME_VERSUS || Sys->cs_mode_flag == HOME_REPLAY ){
			if( w->damage_new == w->vs_damage_max ){
				vital_rec_flag[w->pl_id] = 0 ;
			} else {
				w->damage_new += 200 ;
				if( w->damage_new > w->vs_damage_max ) w->damage_new = w->vs_damage_max ;
			}
		} else {
			if( w->damage_new == w->damage_max ){
				vital_rec_flag[w->pl_id] = 0 ;
			} else {
				w->damage_new += 200 ;
				if( w->damage_new > w->damage_max ) w->damage_new = w->damage_max ;
			}
		}
	} else if( vital_rec_timer[w->pl_id] ){
		if( -- vital_rec_timer[w->pl_id] == 0 ) vital_rec_flag[w->pl_id] = 1 ;
	} else {
		vital_rec_flag[w->pl_id] = 1 ;
	}
#else
	if( w->routine_1 == 0 ){
		if( special_req_ck() == 1 ){
			w->routine_1 ;	/* a statement that does nothing */
		}
	}
	return ;
#endif
}
