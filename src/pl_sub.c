/* The fighter's moves that the grooves allow (the roll, the dodge, the safe fall, the charge and the
   gauge's max), the wall jump, the guard, the walk, the round's end, a fighter set up for a round, and
   the commands read each frame: the custom combo, the max mode, the parry's and Just Defend's windows,
   the guard cancels, and the special moves and super combos set. */
#include "player.h"
#include "pl05_def.h"
#include "pl08_def.h"
#ifdef HOST_PORT
#include "groove_run.h"	/* Groove Endless's cards (port/sys/groove_run.c): each hook below is inert until a run starts */
#endif
#ifdef HOST_PORT
static void groove_gauge_fill( PLAYER_WORK *w ) ;
static void groove_cards_set( PLAYER_WORK *w ) ;
#endif

extern const Sint8 sp_gauge_tbl[16], sp_gauge_tbl2[16] ;	/* the charge's frames for each level, and the same once weak */
extern const Uint8 pl_delta_tbl[] ;	/* 1 for each character that jumps off the walls */
extern Sint8 gp_guard_timer[2] ;	/* the frames each side has held back, up to 40 */
extern Sint8 pl_action_flag[2] ;	/* set as each side attacks or throws */
extern struct HIT_DATA *hit_keeper[2] ;	/* the attack that hit each side */
extern const Uint8 pl_spr_x1_tbl[] ;
extern const JUMP_SPD_TBL *const pl_jump_spd_tbl[] ;
extern const Sint32 *const pl_walk_spd_tbl[], *const pl_dash_spd_tbl[], *const pl_roll_spd_tbl[], *const pl_run_spd_tbl[] ;
extern const Uint8 pl_stun_tbl[], pl_sex_tbl[] ;
extern const Sint16 pl_vital_tbl[] ;
extern const Uint8 catch_no_tbl[] ;	/* four a character */
extern void ( *pl_ef_set_tbl[] )( PLAYER_WORK *w ) ;
extern void ( *pl_sp_ck_jmp[] )( PLAYER_WORK *w ) ;	/* each character's commands read */

/* the side's setting (Sys->guard_type) that never guards; the second version has one more before it */
#ifdef CVS2_REV2
#define NO_GUARD	13
#else
#define NO_GUARD	12
#endif

static void pl_ism_set( PLAYER_WORK *w ) ;
static void pl_oricom_set( PLAYER_WORK *w ) ;
static int max_start_ck( PLAYER_WORK *w ) ;
static void blocking_ck( PLAYER_WORK *w ) ;
static void jd_ck( PLAYER_WORK *w ) ;
static int pl_gc_roll_ck( PLAYER_WORK *w ) ;
static void pl_gc_roll_set( PLAYER_WORK *w ) ;

/****************************************************************/
/*			A roll, or the dodge in the groove that has it		*/
/****************************************************************/
void pl_escape_set( PLAYER_WORK *w )
{
	if( w->reversal_ok ){
		w->reversal_flag = 1 ;
		w->reversal_ok = 0 ;
	}
	w->no_catch_cnt = 0 ;
	w->muteki_timer = 0 ;
	w->muteki_flag = 0 ;
	w->hit_muteki_timer = 0 ;
	w->pl_stand_flag = 0 ;
	if( w->roll_flag == 1 ){
		w->routine_0 = 1 ;
		w->routine_1 = 0 ;
		w->routine_2 = 10 ;
		w->routine_3 = 0 ;
		w->pl_stand_flag = 0 ;
		w->pl_oshi_prio = 1 ;
		w->esc_cancel_cnt = 0 ;
		w->cancel_flag = 3 ;
		w->sp_cancel_flag = 3 ;
		w->hit_muteki_timer = 27 ;
		w->dir = 1 ;
		pl_escape_vc( w ) ;
		pl_char_set( w, 0, 30 ) ;
		ef_zanzo_set( w, 2 ) ;
	} else {
		w->routine_0 = 1 ;
		w->routine_1 = 0 ;
		w->routine_2 = 14 ;
		w->routine_3 = 0 ;
		w->pl_stand_flag = 0 ;
		w->pl_oshi_prio = 1 ;
		w->esc_cancel_cnt = 0 ;
		w->cancel_flag = 0 ;
		w->sp_cancel_flag = 0 ;
		w->timer0 = 3 ;
		w->dir = 1 ;
		pl_sake_vc( w ) ;
		pl_char_set( w, 0, 61 ) ;
		ef_zanzo_set( w, 7 ) ;
	}
}

/****************************************************************/
/*			A safe fall: two punches as it lands, in a groove	*/
/*			that has it; the computer's by its level			*/
/****************************************************************/
int down_esc_ck( PLAYER_WORK *w )
{
	if( w->down_escape_ok == 1 && w->damage_new >= 0 && w->xyz.y.w.h < w->land_pos + 16 && w->pl_piyo_flag == 0
	 && w->down_esc_disable == 0 ){
#ifdef TARGET_DC
		switch( Sys->sit_up_type[w->pl_id] ){
		case 0 :
			if( w->pl_enemy_flag == 0 ) return cmd_PP_check( w ) ;
			if( w->timer0 == 1 ){
				if( ( Rnd() & 63 ) < w->pl_nando && ( Rnd() & 1 ) == 0 ) return 1 ;
			}
			break ;
		case 3 :
		case 4 :
			return 0 ;
		case 1 :
			return 1 ;
		case 2 :
			if( Rnd() & 1 ) return 1 ;
			else return 0 ;
			break ;
		case 5 :
			if( w->down_delay_flag == 0 ) return 1 ;
			if( Rnd() & 1 ) return 1 ;
			return 0 ;
		}
#else
		if( w->pl_enemy_flag == 0 ) return cmd_PP_check( w ) ;
		if( w->timer0 == 1 && ( Rnd() & 63 ) < w->pl_nando && ( Rnd() & 1 ) == 0 ) return 1 ;
#endif
	}
	return 0 ;
}

void down_esc_set( PLAYER_WORK *w )
{
	w->routine_0 = 1 ;
	w->routine_1 = 0 ;
	w->routine_2 = 12 ;
	w->routine_3 = 0 ;
	pl_to_clr( w ) ;
	w->dm_elem = 0 ;
	w->dm_dm_cnt = 0 ;
	w->hs_timer = 0 ;
	w->hs_timer2 = 0 ;
	w->back_stop = 0 ;
	w->muteki_flag = 1 ;
	w->catch_dm_flag = 0 ;
	w->pl_damage_flag = 0 ;
	w->pl_piyo_flag = 0 ;
	w->poison_dm_flag = 0 ;
	w->pl_tech_flag = 1 ;
	pl_dm_stop( w ) ;
	auto_grd_time_set( w ) ;
}

/****************************************************************/
/*			The charge of the groove that charges its gauge		*/
/****************************************************************/
int sp_gauge_up_ck( PLAYER_WORK *w )
{
	if( w->pl_enemy_flag == 0 && w->gauge_type == 3 && cmd_HH_check( w ) == 1 && w->jump_flag == 0 && w->power_up_flag == 0 ){
		return 1 ;
	}
	return 0 ;
}

void sp_gauge_up_set( PLAYER_WORK *w )
{
	if( w->reversal_ok ){
		w->reversal_flag = 1 ;
		w->reversal_ok = 0 ;
	}
	w->routine_0 = 1 ;
	w->routine_1 = 0 ;
	w->routine_2 = 11 ;
	w->routine_3 = 0 ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_stand_flag = 0 ;
	w->sp_gauge_lv = 0 ;
	if( w->damage_new <= w->pinch_vital ) w->sp_gauge_timer = sp_gauge_tbl2[w->sp_gauge_lv] ;
	else w->sp_gauge_timer = sp_gauge_tbl[w->sp_gauge_lv] ;
	pl_kiai_sd( w ) ;
	pl_kiai_vc( w ) ;
	pl_char_set( w, 0, 39 ) ;
	ef_tame_set( w ) ;
}

/* the charge's frame: 1 once the gauge is at its max */
int sp_gauge_up( PLAYER_WORK *w )
{
	if( w->gauge_type == 3 ){
		sp_gauge_up_sub( w ) ;
		if( w->power_up_flag == 0 ){
			if( -- w->sp_gauge_timer == 0 ){
			super_calc( w, 1 ) ;
			w->sp_gauge_lv ++ ;
			if( w->sp_gauge_lv == 16 ) w->sp_gauge_lv = 15 ;
				if( w->damage_new <= w->pinch_vital ) w->sp_gauge_timer = sp_gauge_tbl2[w->sp_gauge_lv] ;
				else w->sp_gauge_timer = sp_gauge_tbl[w->sp_gauge_lv] ;
			}
			sp_gauge_up_sub( w ) ;
			if( w->power_up_flag == 0 ) return 0 ;
		}
		return 1 ;
	} else if( w->gauge_type == 5 ){
		sp_gauge_up_sub( w ) ;
	}
	return 0 ;
}

/****************************************************************/
/*			The gauge at its max, in the grooves that hold it	*/
/****************************************************************/
void sp_gauge_up_sub( PLAYER_WORK *w )
{
	if( w->gauge_type == 3 ){
		if( w->power_up_flag == 0 ){
			if( w->sp_gauge >= 100 ){
				w->sp_gauge = 100 ;
				w->sp_gauge_timer = 10 ;
				w->power_up_flag = 1 ;
				if( Sys->game_status != PLAY_DEMO ) pl_gauge_max_sd( w ) ;
			}
		}
	} else if( w->gauge_type == 5 ){
		if( w->power_up_flag == 0 ){
			if( w->sp_gauge >= 72 ){
				w->sp_gauge = 0 ;
				if( w->damage_new >= 0 ){
					ef_ikari_set( w, 0, 64 ) ;
					pl_dm_stop( w ) ;
					if( Sys->game_status != PLAY_DEMO ) pl_gauge_max_sd( w ) ;
					w->power_up_flag = 1080 ;
				}
			}
		}
	}
}

/* the max's frame: the gauge or its time runs down */
void sp_gauge_sub( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( !Sys->round_clr_flag && w->power_up_flag != 0 ){
		if( !w->pl_special_req && !em->pl_special_req ){
			if( w->gauge_type == 3 ){
				if( -- w->sp_gauge_timer == 0 ){
					w->sp_gauge_timer = 10 ;
#ifdef TARGET_DC
					if( Sys->super_type[w->pl_id] != 3 )
#endif
					super_calc( w, -1 ) ;
					if( w->sp_gauge == 0 ){
						w->power_up_flag = 0 ;
						w->super_rcv_time = 0 ;
					}
				}
			} else if( w->gauge_type == 4 || w->gauge_type == 5 ){
				if( w->power_up_flag ){
#ifdef TARGET_DC
					if( Sys->super_type[w->pl_id] != 3 )
#endif
					w->power_up_flag -- ;
					if( w->power_up_flag == 0 && w->gauge_type == 5 ) w->sp_gauge = 0 ;
				}
			}
		}
	}
}

/****************************************************************/
/*			A jump off the wall it is against					*/
/****************************************************************/
int pl_delta_ck( PLAYER_WORK *w )
{
	if( pl_delta_tbl[w->pl_type] == 1 && w->xyz.y.w.h > w->land_pos + 32 && w->dir
	 && ( w->pl_sw_buff.new & KEY_UP ) && w->kabe_flag ){
		if( w->rate_x > 0 ){
			if( w->kabe_flag == 2 && ( w->pl_io_buff.new & KEY_LEFT ) ) return 1 ;
		} else if( w->rate_x < 0 ){
			if( w->kabe_flag == 1 && ( w->pl_io_buff.new & KEY_RIGHT ) ) return 1 ;
		}
	}
	return 0 ;
}

void pl_delta_set( PLAYER_WORK *w )
{
	w->routine_0 = 1 ;
	w->routine_1 = 0 ;
	w->routine_2 = 3 ;
	w->routine_3 = 5 ;
	w->dir = 1 ;
	if( w->kabe_flag == 1 ) w->chr_dir = 0 ;
	else w->chr_dir = 1 ;
	pl_char_set( w, 0, 60 ) ;
}

/****************************************************************/
/*			A guard against an attack that is out, while		*/
/*			held back											*/
/****************************************************************/
int pl_guard_ck( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;
	PLAYER_WORK *ew ;

	if( w->grd_disable || w->oricom_flag || Sys->guard_type[w->pl_id] == NO_GUARD ) return 0 ;
	if( w->pl_enemy_flag ) return 0 ;
	if( w->pl_sp_buff.new & KEY_BACK ){
		if( gp_guard_timer[w->pl_id] < 40 ) gp_guard_timer[w->pl_id] ++ ;
		if( w->jump_flag == 0 ){
			ew = Hitck_chain_top[0] ;
			if( ew ){
				do {
					if( ew->in_screen && ew->be_flag == 1 && ew->no_hit_flag == 0 && ew->master_id != w->master_id
					 && ew->code_ptr->atck_no != 0 ) return 1 ;
				} while( ( ew = ew->work_next ) ) ;
			}
			if( em->pl_atck_flag != 0 && em->frame_act->yoke_no >= 0 ) return 1 ;
		}
	} else gp_guard_timer[w->pl_id] = 0 ;
	return 0 ;
}

/* the same */
int pl_guard_ck2( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;
	PLAYER_WORK *ew ;

	if( w->grd_disable || w->oricom_flag || Sys->guard_type[w->pl_id] == NO_GUARD ) return 0 ;
	if( w->pl_enemy_flag ) return 0 ;
	if( w->pl_sp_buff.new & KEY_BACK ){
		if( gp_guard_timer[w->pl_id] < 40 ) gp_guard_timer[w->pl_id] ++ ;
		if( w->jump_flag == 0 ){
			ew = Hitck_chain_top[0] ;
			if( ew ){
				do {
					if( ew->in_screen && ew->be_flag == 1 && ew->no_hit_flag == 0 && ew->master_id != w->master_id
					 && ew->code_ptr->atck_no != 0 ) return 1 ;
				} while( ( ew = ew->work_next ) ) ;
			}
			if( em->pl_atck_flag != 0 && em->frame_act->yoke_no >= 0 ) return 1 ;
		}
	} else gp_guard_timer[w->pl_id] = 0 ;
	return 0 ;
}

void pl_guard_set( PLAYER_WORK *w )
{
	pl_action_flag[w->pl_id] = 1 ;
	if( w->jump_flag == 0 ){
		w->chr_dir = w->pl_chr_dir ;
		w->routine_0 = 1 ;
		w->routine_1 = 0 ;
		w->routine_2 = 6 ;
		if( ( w->pl_sw_buff.new & KEY_DOWN ) == 0 ){
			w->pl_stand_flag = 0 ;
			w->routine_3 = 0 ;
			pl_char_set( w, 0, 21 ) ;
		} else {
			w->pl_stand_flag = 1 ;
			w->routine_3 = 2 ;
			pl_char_set( w, 0, 24 ) ;
		}
	} else {
		w->routine_0 = 1 ;
		w->routine_1 = 0 ;
		w->routine_2 = 3 ;
		w->routine_3 = 4 ;
		pl_char_set( w, 0, 27 ) ;
	}
}

/****************************************************************/
/*			The walk											*/
/****************************************************************/
int pl_walk_ck( PLAYER_WORK *w )
{
	if( w->pl_enemy_flag == 0 && ( w->pl_sw_buff.new & ( KEY_UP | KEY_DOWN ) ) == 0 && ( w->pl_sw_buff.new & ( KEY_FORWARD | KEY_BACK ) ) ) return 1 ;
	return 0 ;
}

void pl_walk_set( PLAYER_WORK *w )
{
	w->routine_0 = 1 ;
	w->routine_1 = 0 ;
	w->routine_2 = 2 ;
	w->routine_3 = 1 ;
	w->pl_stand_flag = 0 ;
	if( w->pl_sp_buff.new & KEY_FORWARD ){
		w->dir = 0 ;
		pl_char_set( w, 0, 2 ) ;
	} else {
		w->dir = 1 ;
		pl_char_set( w, 0, 3 ) ;
	}
	pl_walk_rate( w ) ;
}

/* the walk's speed, forward or back */
void pl_walk_rate( PLAYER_WORK *w )
{
	if( w->dir == 0 ) w->rate_x = w->walk_spd_tbl[0] ;
	else w->rate_x = w->walk_spd_tbl[1] ;
	if( w->chr_dir != 0 ) w->rate_x = -w->rate_x ;
}

/* a walk while crouching, which no fighter makes */
int pl_swalk_ck( PLAYER_WORK *w )
{
	return 0 ;
}

void pl_swalk_set( PLAYER_WORK *w )
{
	w->routine_0 = 1 ;
	w->routine_1 = 0 ;
	w->routine_2 = 2 ;
	w->routine_3 = 3 ;
	w->pl_stand_flag = 1 ;
	w->dir = 0 ;
	pl_walk_rate( w ) ;
	w->rate_x = w->rate_x / 3 ;
	pl_char_set( w, 0, 41 ) ;
}

/****************************************************************/
/*			The round's end: the opponent beaten, or the		*/
/*			system's end										*/
/****************************************************************/
int pl_win_ck( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( ( em->routine_0 == 1 && em->routine_1 == 6 && em->routine_2 == 1 && !pl_has_next( em ) ) || Sys->time_over_flag ) return 1 ;	/* a tag team's next to come: not over */
	return 0 ;
}

void pl_win_set( PLAYER_WORK *w )
{
	if( w->oricom_flag ){
		w->oricom_flag = 0 ;
		w->sp_gauge = 0 ;
	}
	if( !( w->routine_0 == 1 && w->routine_1 == 0 && w->routine_2 == 0 && w->routine_3 == 1 ) ){
		pl_char_set( w, 0, 0 ) ;
	}
	if( w->win_flag == 1 ){
		w->routine_0 = 1 ;
		w->routine_1 = 4 ;
		w->routine_2 = 0 ;
		w->routine_3 = 0 ;
		w->muteki_flag = 1 ;
		w->chr_dir = w->pl_chr_dir ;
		w->win_pause_no = Rnd() % 6 ;
	} else {
		w->routine_0 = 1 ;
		w->routine_1 = 5 ;
		w->routine_2 = 0 ;
		w->routine_3 = 0 ;
		w->muteki_flag = 1 ;
		w->chr_dir = w->pl_chr_dir ;
	}
}

/* standing still while the system's here_busy_flag is set */
int pl_here_ck( PLAYER_WORK *w )
{
	if( Sys->here_busy_flag ){
		w->routine_0 = 1 ;
		w->routine_1 = 0 ;
		w->routine_2 = 0 ;
		w->routine_3 = 3 ;
		w->muteki_flag = 1 ;
		pl_char_set( w, 0, 42 ) ;
		return 1 ;
	}
	return 0 ;
}

/* the round over by the system: the side it names wins */
void pl_time_over( PLAYER_WORK *w )
{
	if( Sys->win_player == w->pl_id ){
		w->routine_0 = 1 ;
		w->routine_1 = 4 ;
		w->routine_2 = 0 ;
		w->routine_3 = 0 ;
	} else {
		w->routine_0 = 1 ;
		w->routine_1 = 5 ;
		w->routine_2 = 0 ;
		w->routine_3 = 0 ;
	}
	if( w->pl_enemy_flag == 0 ) w->boss_ng_flag |= 1 ;
	w->muteki_flag = 1 ;
	w->chr_dir = w->pl_chr_dir ;
	pl_char_set( w, 0, 0 ) ;
}

/****************************************************************/
/*			Back to standing, crouching or falling				*/
/****************************************************************/
void pl_to_normal( PLAYER_WORK *w )
{
	w->routine_0 = 1 ;
	w->routine_1 = 0 ;
	w->routine_2 = 0 ;
	w->routine_3 = 0 ;
	land_pos_set( w ) ;
	pl_to_clr( w ) ;
	w->pl_stand_flag = 0 ;
	pl_char_set( w, 0, 0 ) ;
}

void pl_to_sit( PLAYER_WORK *w )
{
	w->routine_0 = 1 ;
	w->routine_1 = 0 ;
	w->routine_2 = 0 ;
	w->routine_3 = 2 ;
	land_pos_set( w ) ;
	pl_to_clr( w ) ;
	w->pl_stand_flag = 1 ;
	pl_char_set( w, 0, 1 ) ;
}

void pl_to_ochi( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	w->routine_0 = 1 ;
	w->routine_1 = 0 ;
	w->routine_2 = 3 ;
	w->routine_3 = 3 ;
	w->back_stop = 0 ;
	w->fdash_flag = 0 ;
	w->bdash_flag = 0 ;
	w->sjump_flag = +0 ;	/* a plain jump */
	w->down_flag = 0 ;
	w->pl_special_req = 0 ;
	w->unk_19d = 0 ;
	w->shl_hit_flag = 0 ;
	w->hit_flag = 0 ;
	w->hit_back_flag = 0 ;
	w->cancel_flag = 0 ;
	w->sp_cancel_flag = 0 ;
	w->esc_cancel_cnt = 0 ;
	w->pl_rensya_flag = 0 ;
	w->chain_flag = 0 ;
	w->back_stop = 0 ;
	w->muteki_flag = 0 ;
	w->muteki_timer = 0 ;
	w->hit_muteki_timer = 0 ;
	w->scr_stop_req = 0 ;
	w->pl_damage_flag = 0 ;
	w->no_hit_flag = 0 ;
	w->no_hit_back = 0 ;
	w->out_range_flag = 0 ;
	w->catch_dm_flag = 0 ;
	w->pl_yure_x = 0 ;
	w->sit_grd_req = 0 ;
	w->hit_back_req = 0 ;
	w->pl_appear_end = 0 ;
	w->pl_atck_flag = 0 ;
	w->pl_touroku_flag = 0 ;
	w->chain_sw = 0 ;
	w->tobi_cnt = 0 ;
	w->ukemi_disable = 0 ;
	w->down_esc_disable = 0 ;
	w->catch_flag = 0 ;
	w->grd_disable = 0 ;
	w->guard_break_flag = 0 ;
	w->poison_dm_flag = 0 ;
	w->reversal_ok = 0 ;
	w->atemi_disable = 0 ;
	w->chouhatsu_flag = 0 ;
	w->orig_cancel_ng = 0 ;
	w->ex_chain_flag = 0 ;
	if( em->catch_flag ){
		em->catch_flag = 0 ;
		pl_to_ochi( em ) ;
		em->dir = 0 ;
		em->rate_x = +0 ;
		em->rate_gx = +0 ;
		em->rate_y = +0 ;
		em->rate_gy = -0x5000 ;
	}
	w->pl_stand_flag = 0 ;
	pl_char_set( w, 0, 51 ) ;
}

/****************************************************************/
/*			A move's flags cleared; one holding the opponent	*/
/*			lets it go											*/
/****************************************************************/
void pl_to_clr( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	w->fdash_flag = 0 ;
	w->bdash_flag = 0 ;
	w->sjump_flag = 0 ;
	w->jump_flag = 0 ;
	w->down_flag = 0 ;
	w->pl_special_req = 0 ;
	w->unk_19d = 0 ;
	w->hit_flag = 0 ;
	w->shl_hit_flag = 0 ;
	w->hit_back_flag = 0 ;
	w->back_stop = 0 ;
	w->cancel_flag = 0 ;
	w->sp_cancel_flag = 0 ;
	w->esc_cancel_cnt = 0 ;
	w->pl_rensya_flag = 0 ;
	w->chain_flag = 0 ;
	w->back_stop = 0 ;
	w->muteki_flag = 0 ;
	w->muteki_timer = 0 ;
	w->hit_muteki_timer = 0 ;
	w->scr_stop_req = 0 ;
	w->pl_damage_flag = 0 ;
	w->no_hit_flag = 0 ;
	w->no_hit_back = 0 ;
	w->out_range_flag = 0 ;
	w->catch_dm_flag = 0 ;
	w->pl_yure_x = 0 ;
	w->pl_guard_req = 0 ;
	w->sit_grd_req = 0 ;
	w->hit_back_req = 0 ;
	w->pl_appear_end = 0 ;
	w->pl_atck_flag = 0 ;
	w->pl_touroku_flag = 0 ;
	w->tobi_cnt = 0 ;
	w->down_esc_disable = 0 ;
	w->ukemi_disable = 0 ;
	w->catch_flag = 0 ;
	w->grd_disable = 0 ;
	w->guard_break_flag = 0 ;
	w->all_hit_ok = 0 ;
	w->catch_prio_keep = 0 ;
	w->dm_elem = 0 ;
	w->poison_dm_flag = 0 ;
	w->no_piyo_flag = 0 ;
	w->reversal_ok = 0 ;
	w->yusen_flag = 0 ;
	w->dm_chr_dir_fix = 0 ;
	w->chain_sw = 0 ;
	w->sp_chain_flag = 0 ;
	w->atemi_disable = 0 ;
	w->chouhatsu_flag = 0 ;
	w->orig_cancel_ng = 0 ;
	w->ex_chain_flag = 0 ;
	if( em->catch_flag ){
		em->catch_flag = 0 ;
		pl_to_normal( em ) ;
		land_pos_set( em ) ;
	}
	if( w->pl_type == PL_VEGA ){
		PL08_LW( w )->claw_hit_flag = 0 ;
		PL08_LW( w )->mask_hit_flag = 0 ;
	}
	if( w->pl_type == PL_DHALSIM ) PL05_LW( w )->air_move_flag = 0 ;
}

/****************************************************************/
/*			A fighter set up for a round: its data, its			*/
/*			groove, its gauge and its vitality					*/
/****************************************************************/
void pl_type_set( PLAYER_WORK *w )
{
	PL_DATA_HEAD *hd ;
	Sint32 *box ;
	HIT_ST *st ;
	Sint32 *tbl ;

#ifdef HOST_PORT
	{	/* a groove a fighter: this one's */
		extern void groove_mix_apply( PLAYER_WORK *w ) ;
		groove_mix_apply( w ) ;
	}
#endif
	w->pl_ism_flag = w->groove ;
	w->dm_rate = w->load_dm_rate ;
	hd = ( PL_DATA_HEAD * )w->table_bin->bin_hit ;
	box = ( Sint32 * )( w->table_bin->bin_hit + hd->box_tbl ) ;
	w->head_tbl_ptr = ( void * )( box[0] + w->table_bin->bin_hit ) ;
	w->body_tbl_ptr = ( void * )( box[1] + w->table_bin->bin_hit ) ;
	w->foot_tbl_ptr = ( void * )( box[2] + w->table_bin->bin_hit ) ;
	w->oshi_tbl_ptr = ( void * )( box[3] + w->table_bin->bin_hit ) ;
	w->atck_tbl_ptr = ( void * )( box[4] + w->table_bin->bin_hit ) ;
	w->pat_tbl_top = ( FRAME_BOX * )( hd->frame_box_tbl + w->table_bin->bin_hit ) ;
	w->pat_tbl_ptr = ( FRAME_BOX * )( hd->frame_box_tbl + w->table_bin->bin_hit ) ;
	tbl = ( Sint32 * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( *tbl + w->table_bin->bin_tbl ) ;
	w->char_tbl = tbl ;
	w->square_flag = pl_spr_x1_tbl[w->pl_type] ;
	w->scale.x = w->scale.y = w->scale.z = 1.0f ;
	w->jp_rate_ptr = pl_jump_spd_tbl[w->pl_type] ;
	w->walk_spd_tbl = pl_walk_spd_tbl[w->pl_type] ;
	w->dash_rate_ptr = pl_dash_spd_tbl[w->pl_type] ;
	w->escape_rate_ptr = pl_roll_spd_tbl[w->pl_type] ;
	w->run_spd_tbl = pl_run_spd_tbl[w->pl_type] ;
	w->frame_act_tbl = ( FRAME_ACT * )( hd->frame_act_tbl + w->table_bin->bin_hit ) ;
	w->frame_act = ( FRAME_ACT * )( hd->frame_act_tbl + w->table_bin->bin_hit ) ;
	w->hit_adrs_buff = NULL ;
	hit_keeper[w->pl_id] = w->atck_tbl_ptr ;
	w->em_status = 0 ;
	w->em_r_no_0 = 0 ;
	w->em_r_no_1 = 0 ;
	w->em_r_no_2 = 0 ;
	w->em_r_no_3 = 0 ;
	if( w->pl_id == 0 ) st = &hit_st0 ;
	else st = &hit_st1 ;
	st->routine_1 = 0 ;
	st->routine_2 = 0 ;
	st->routine_3 = 0 ;
	st->atck_level = 0 ;
	st->atck_hit = 0 ;
	st->guard_buff = 0 ;
	w->em_taiki = ( Uint16 * )w->table_bin->bin_emt ;
	w->em_atck = ( Uint16 * )w->table_bin->bin_ema ;
	w->em_yoke = ( Uint16 * )w->table_bin->bin_emy ;
	w->em_eye = ( Uint16 * )w->table_bin->bin_eme ;
	land_pos_set( w ) ;
	pl_to_clr( w ) ;
	w->blade_use = 0 ;
	w->pl_dead_vc = 0 ;
	w->pl_dead_vc_time = 0 ;
	w->pl_stand_flag = 0 ;
	w->catch_ang = 0 ;
	w->pl_no = w->pl_id ;
	w->master_id = w->pl_id ;
	w->pl_chr_dir = w->pl_id ^ 1 ;
	w->chr_dir = w->pl_chr_dir ;
	w->color_flag = 1 ;
	w->atck_status = 0 ;
	w->atck_level = 0 ;
	w->atck_kind = 0 ;
	w->atck_lever = 0 ;
	w->char_index = 0 ;
	w->chrno = 0 ;
	w->guard_gauge_mode_old = 0 ;
	w->disp_ang = 0 ;
	w->draw_type = OBJ_POS | OBJ_ROT_Z ;
	w->col.a = w->col.r = w->col.g = w->col.b = 1.0f ;
	pl_com_all_clr( w ) ;
	w->fdash_flag = 0 ;
	w->bdash_flag = 0 ;
	w->sjump_flag = 0 ;
	pl_ism_set( w ) ;
#ifdef HOST_PORT
	if( w->pl_enemy_flag == 0 ) groove_cards_set( w ) ;	/* Groove Endless's ability and gauge cards */
	{
		extern void groove_mix_meter( PLAYER_WORK *w ) ;
		groove_mix_meter( w ) ;
	}
#endif
	switch( w->gauge_type ){
	case 0 :
	case 1 :
	case 2 :
	case 4 :
		w->sp_gauge = w->keep_sp_gauge ;
		break ;
	case 3 :
		if( Sys->win_player != w->pl_id ) w->sp_gauge = 0 ;
		else w->sp_gauge = w->keep_sp_gauge ;
		break ;
	case 5 :
#ifdef TARGET_DC
		if( Sys->win_player != w->pl_id ){
			if( Sys->battle_type & 1 ) w->sp_gauge = w->keep_sp_gauge ;
			else if( Sys->cs_mode_flag == HOME_SURVIVAL ) w->sp_gauge = w->keep_sp_gauge ;
			else w->sp_gauge = 0 ;
		} else w->sp_gauge = w->keep_sp_gauge ;
#else
		if( Sys->win_player != w->pl_id ){
			if( Sys->battle_type & 1 ) w->sp_gauge = w->keep_sp_gauge ;
			else w->sp_gauge = 0 ;
		} else w->sp_gauge = w->keep_sp_gauge ;
#endif
		break ;
	case -1 :
		w->sp_gauge = 0 ;
		break ;
	}
	w->power_up_flag = 0 ;
#ifdef HOST_PORT
	gr_side( w->pl_id ) ;
	if( w->pl_enemy_flag == 0 && gr_gauge_fill_now() ) groove_gauge_fill( w ) ;	/* Groove Endless: a round that starts with a full gauge */
#endif
#ifdef TARGET_DC
	if( Sys->super_type[w->pl_id] == 1 ){
		switch( w->gauge_type ){
		case 0 :
			super_calc( w, 168 ) ;
			break ;
		case 1 :
			super_calc( w, 144 ) ;
			break ;
		case 2 :
			super_calc( w, 192 ) ;
			break ;
		case 3 :
			if( w->sp_gauge != 100 ){
				super_calc( w, 100 ) ;
				sp_gauge_up_sub( w ) ;
			}
			break ;
		case 4 :
			if( w->power_up_flag ){
				if( w->sp_gauge < 216 ){
					w->sp_gauge = 216 ;
					pl_gauge_max_sd( w ) ;
					pl_n_stock_sd( w ) ;
				}
			}
			else super_calc( w, 216 ) ;
			break ;
		case 5 :
			if( w->sp_gauge != 72 ){
				super_calc( w, 72 ) ;
				sp_gauge_up_sub( w ) ;
			}
			break ;
		case -1 :
			break ;
		}
	}
#endif
	w->dm_elem = 0 ;
	w->elem_disp = 0 ;
	w->reversal_ok = 0 ;
	w->reversal_flag = 0 ;
	if( Sys->game_status == PLAY_DEMO ){
		switch( w->gauge_type ){
		case 0 :
			super_calc( w, 168 ) ;
			break ;
		case 1 :
			super_calc( w, 144 ) ;
			break ;
		case 2 :
			super_calc( w, 192 ) ;
			break ;
		case 3 :
			if( w->sp_gauge != 100 ){
				super_calc( w, 100 ) ;
				sp_gauge_up_sub( w ) ;
			}
			break ;
		case 4 :
#ifdef CVS2_REV2
			if( w->power_up_flag ){
				if( w->sp_gauge < 216 ){
					w->sp_gauge = 216 ;
					pl_gauge_max_sd( w ) ;
					pl_n_stock_sd( w ) ;
				}
			}
			else super_calc( w, 216 ) ;
#else
			super_calc( w, 216 ) ;
#endif
			break ;
		case 5 :
			if( w->sp_gauge != 72 ){
				super_calc( w, 72 ) ;
				sp_gauge_up_sub( w ) ;
			}
			break ;
		case -1 :
			break ;
		}
	}
	gc_init( w ) ;
	w->pl_appear_end = 1 ;
	w->stun_max = pl_stun_tbl[w->pl_type] ;
	w->pl_sex = pl_sex_tbl[w->pl_type] ;
	w->damage_max = pl_vital_tbl[w->pl_type] ;
	if( w->pl_enemy_flag == 0 ){
#ifdef CVS2_REV2
		if( w->pl_type == PL_SHIN_GOUKI ) w->damage_max = w->damage_max * 50 / 100 ;
		if( w->pl_type == PL_GOD_RUGAL ) w->damage_max = w->damage_max * 60 / 100 ;
#else
		if( w->pl_type == PL_SHIN_GOUKI || w->pl_type == PL_GOD_RUGAL ) w->damage_max = w->damage_max * 80 / 100 ;
#endif
		if( w->pl_type == PL_EVIL_RYU || w->pl_type == PL_OROCHI_IORI ) w->damage_max = w->damage_max * 80 / 100 ;
	}
	switch( w->dm_rate ){
	case 0 :
		w->damage_max = w->damage_max * 80 / 100 ;
		break ;
	case 1 :
		if( Sys->battle_type == BATTLE_3ON3 ) w->damage_max = w->damage_max * 80 / 100 ;
		break ;
	case 2 :
		w->damage_max = w->damage_max * 117 / 100 ;
		break ;
	case 3 :
		w->damage_max = w->damage_max * 140 / 100 ;
		break ;
	}
#ifdef HOST_PORT
	gr_side( w->pl_id ) ;
	if( w->pl_enemy_flag == 0 ) w->damage_max = gr_vitality( w->damage_max ) ;	/* Groove Endless's vitality cards: the bar shows the same size */
	if( w->pl_enemy_flag == 0 ) gr_note_vit( w->team_no >= 0 && w->team_no < 3 ? w->team_order[w->team_no] : -1, w->damage_max ) ;	/* the draft's offer reads the size from here: the fight clears the fighter */
#endif
	w->pinch_vital = w->damage_max * 30 / 100 ;
	if( Sys->game_status == PLAY_DEMO ) w->damage_new = w->pinch_vital ;
	w->pl_touroku_flag = 0 ;
	w->nage_no_P = catch_no_tbl[w->pl_type * 4] ;
	w->nage_no_K = catch_no_tbl[w->pl_type * 4 + 1] ;
	w->nage_no_AP = catch_no_tbl[w->pl_type * 4 + 2] ;
	w->nage_no_AK = catch_no_tbl[w->pl_type * 4 + 3] ;
	w->pl_dm_cnt = 0 ;
	w->pl_shl_cnt = 0 ;
	pl_ef_set_tbl[w->pl_type]( w ) ;
}

/****************************************************************/
/*			What the groove allows; an edited groove's by its	*/
/*			bits												*/
/****************************************************************/
static void pl_ism_set( PLAYER_WORK *w )
{
	switch( w->pl_ism_flag ){
	case 0 :
		w->gauge_type = 0 ;
		break ;
	case 1 :
		w->gauge_type = 1 ;
		break ;
	case 2 :
		w->gauge_type = 2 ;
		break ;
	case 3 :
		w->gauge_type = 3 ;
		break ;
	case 4 :
		w->gauge_type = 4 ;
		break ;
	case 5 :
		w->gauge_type = 5 ;
		break ;
	case 6 :
	case 7 :
#ifdef CVS2_REV2
		if( Sys->ed_gauge[w->pl_id][w->pl_ism_flag - 6] == 6 ) w->gauge_type = -1 ;
		else w->gauge_type = Sys->ed_gauge[w->pl_id][w->pl_ism_flag - 6] ;
#else
		if( Sys->ed_gauge[w->pl_ism_flag - 6] == 6 ) w->gauge_type = -1 ;
		else w->gauge_type = Sys->ed_gauge[w->pl_ism_flag - 6] ;
#endif
		break ;
	}
	switch( w->pl_ism_flag ){
	case 0 :
	case 1 :
	case 2 :
		w->run_dash_flag = 1 ;
		break ;
	case 3 :
	case 4 :
	case 5 :
		w->run_dash_flag = -1 ;
		break ;
	case 6 :
	case 7 :
#ifdef CVS2_REV2
		if( Sys->ed_ability[w->pl_id][w->pl_ism_flag - 6] & 0x40 ) w->run_dash_flag = 1 ;
		else if( Sys->ed_ability[w->pl_id][w->pl_ism_flag - 6] & 0x80 ) w->run_dash_flag = -1 ;
#else
		if( Sys->ed_ability[w->pl_ism_flag - 6] & 0x40 ) w->run_dash_flag = 1 ;
		else if( Sys->ed_ability[w->pl_ism_flag - 6] & 0x80 ) w->run_dash_flag = -1 ;
#endif
		else w->run_dash_flag = 0 ;
		break ;
	}
	switch( w->pl_ism_flag ){
	case 0 :
	case 1 :
		w->small_jump_flag = 0 ;
		break ;
	case 2 :
	case 3 :
	case 4 :
	case 5 :
		w->small_jump_flag = 1 ;
		break ;
	case 6 :
	case 7 :
#ifdef CVS2_REV2
		if( Sys->ed_ability[w->pl_id][w->pl_ism_flag - 6] & 0x2000 ) w->small_jump_flag = 1 ;
#else
		if( Sys->ed_ability[w->pl_ism_flag - 6] & 0x2000 ) w->small_jump_flag = 1 ;
#endif
		else w->small_jump_flag = 0 ;
		break ;
	}
	switch( w->pl_ism_flag ){
	case 0 :
		w->air_guard_flag = 1 ;
		break ;
	case 1 :
	case 2 :
	case 3 :
	case 4 :
	case 5 :
		w->air_guard_flag = 0 ;
		break ;
	case 6 :
	case 7 :
#ifdef CVS2_REV2
		if( Sys->ed_ability[w->pl_id][w->pl_ism_flag - 6] & 0x1000 ) w->air_guard_flag = 1 ;
#else
		if( Sys->ed_ability[w->pl_ism_flag - 6] & 0x1000 ) w->air_guard_flag = 1 ;
#endif
		else w->air_guard_flag = 0 ;
		break ;
	}
	switch( w->pl_ism_flag ){
	case 0 :
		w->down_escape_ok = 0 ;
		break ;
	case 1 :
		w->down_escape_ok = 1 ;
		break ;
	case 2 :
	case 3 :
		w->down_escape_ok = 0 ;
		break ;
	case 4 :
	case 5 :
		w->down_escape_ok = 1 ;
		break ;
	case 6 :
	case 7 :
#ifdef CVS2_REV2
		if( Sys->ed_ability[w->pl_id][w->pl_ism_flag - 6] & 0x8000 ) w->down_escape_ok = 1 ;
#else
		if( Sys->ed_ability[w->pl_ism_flag - 6] & 0x8000 ) w->down_escape_ok = 1 ;
#endif
		else w->down_escape_ok = 0 ;
		break ;
	}
	switch( w->pl_ism_flag ){
	case 0 :
		w->down_delay_flag = 1 ;
		break ;
	case 1 :
		w->down_delay_flag = 0 ;
		break ;
	case 2 :
	case 3 :
		w->down_delay_flag = 1 ;
		break ;
	case 4 :
	case 5 :
		w->down_delay_flag = 0 ;
		break ;
	case 6 :
	case 7 :
#ifdef CVS2_REV2
		if( Sys->ed_ability[w->pl_id][w->pl_ism_flag - 6] & 0x4000 ) w->down_delay_flag = 1 ;
#else
		if( Sys->ed_ability[w->pl_ism_flag - 6] & 0x4000 ) w->down_delay_flag = 1 ;
#endif
		else w->down_delay_flag = 0 ;
		break ;
	}
	switch( w->pl_ism_flag ){
	case 0 :
	case 1 :
		w->roll_flag = 1 ;
		break ;
	case 2 :
		w->roll_flag = 0 ;
		break ;
	case 3 :
		w->roll_flag = -1 ;
		break ;
	case 4 :
		w->roll_flag = 1 ;
		break ;
	case 5 :
		w->roll_flag = 0 ;
		break ;
	case 6 :
	case 7 :
#ifdef CVS2_REV2
		if( Sys->ed_ability[w->pl_id][w->pl_ism_flag - 6] & 0x100 ) w->roll_flag = 1 ;
		else if( Sys->ed_ability[w->pl_id][w->pl_ism_flag - 6] & 0x200 ) w->roll_flag = -1 ;
#else
		if( Sys->ed_ability[w->pl_ism_flag - 6] & 0x100 ) w->roll_flag = 1 ;
		else if( Sys->ed_ability[w->pl_ism_flag - 6] & 0x200 ) w->roll_flag = -1 ;
#endif
		else w->roll_flag = 0 ;
		break ;
	}
	switch( w->pl_ism_flag ){
	case 0 :
	case 1 :
	case 2 :
	case 3 :
	case 4 :
	case 5 :
		w->chain_combo_flag = 0 ;
		break ;
	case 6 :
	case 7 :
#ifdef CVS2_REV2
		if( Sys->ed_ability[w->pl_id][w->pl_ism_flag - 6] & 4 ) w->chain_combo_flag = 1 ;
#else
		if( Sys->ed_ability[w->pl_ism_flag - 6] & 4 ) w->chain_combo_flag = 1 ;
#endif
		else w->chain_combo_flag = 0 ;
		break ;
	}
	if( w->pl_type == PL_MORRIGAN ){
		switch( w->pl_ism_flag ){
		case 0 :
		case 1 :
		case 2 :
		case 3 :
		case 4 :
		case 5 :
			w->chain_combo_flag = 1 ;
			break ;
		case 6 :
		case 7 :
			break ;
		}
	}
	switch( w->pl_ism_flag ){
	case 0 :
	case 1 :
	case 2 :
	case 3 :
	case 4 :
	case 5 :
		w->air_chain_flag = 0 ;
		break ;
	case 6 :
	case 7 :
#ifdef CVS2_REV2
		if( Sys->ed_ability[w->pl_id][w->pl_ism_flag - 6] & 8 ) w->air_chain_flag = 1 ;
#else
		if( Sys->ed_ability[w->pl_ism_flag - 6] & 8 ) w->air_chain_flag = 1 ;
#endif
		else w->air_chain_flag = 0 ;
		break ;
	}
	switch( w->pl_ism_flag ){
	case 0 :
	case 1 :
		w->blocking_flag = 0 ;
		break ;
	case 2 :
		w->blocking_flag = 1 ;
		break ;
	case 3 :
	case 4 :
	case 5 :
		w->blocking_flag = 0 ;
		break ;
	case 6 :
	case 7 :
#ifdef CVS2_REV2
		if( Sys->ed_ability[w->pl_id][w->pl_ism_flag - 6] & 1 ) w->blocking_flag = 1 ;
#else
		if( Sys->ed_ability[w->pl_ism_flag - 6] & 1 ) w->blocking_flag = 1 ;
#endif
		else w->blocking_flag = 0 ;
		break ;
	}
	switch( w->pl_ism_flag ){
	case 0 :
	case 1 :
	case 2 :
	case 3 :
	case 4 :
		w->just_defence_ok = 0 ;
		break ;
	case 5 :
		w->just_defence_ok = 1 ;
		break ;
	case 6 :
	case 7 :
#ifdef CVS2_REV2
		if( Sys->ed_ability[w->pl_id][w->pl_ism_flag - 6] & 2 ) w->just_defence_ok = 1 ;
#else
		if( Sys->ed_ability[w->pl_ism_flag - 6] & 2 ) w->just_defence_ok = 1 ;
#endif
		else w->just_defence_ok = 0 ;
		break ;
	}
	switch( w->pl_ism_flag ){
	case 0 :
	case 1 :
	case 2 :
	case 3 :
	case 4 :
	case 5 :
		w->all_cancel_ok = 0 ;
		break ;
	case 6 :
	case 7 :
#ifdef CVS2_REV2
		if( Sys->ed_ability[w->pl_id][w->pl_ism_flag - 6] & 0x20 ) w->all_cancel_ok = 1 ;
#else
		if( Sys->ed_ability[w->pl_ism_flag - 6] & 0x20 ) w->all_cancel_ok = 1 ;
#endif
		else w->all_cancel_ok = 0 ;
		break ;
	}
	switch( w->pl_ism_flag ){
	case 0 :
	case 1 :
	case 2 :
	case 3 :
	case 4 :
	case 5 :
		w->super_cancel_flag = 0 ;
		break ;
	case 6 :
	case 7 :
#ifdef CVS2_REV2
		if( 0 ) ;	/* left out of the build */
		if( Sys->ed_ability[w->pl_id][w->pl_ism_flag - 6] & 0x10 ) w->super_cancel_flag = 1 ;
#else
		if( Sys->ed_ability[w->pl_ism_flag - 6] & 0x10 ) w->super_cancel_flag = 1 ;
#endif
		else w->super_cancel_flag = 0 ;
		break ;
	}
	switch( w->pl_ism_flag ){
	case 0 :
	case 1 :
		w->gc_attack_ok = 1 ;
		break ;
	case 2 :
		w->gc_attack_ok = 0 ;
		break ;
	case 3 :
	case 4 :
		w->gc_attack_ok = 1 ;
		break ;
	case 5 :
		w->gc_attack_ok = 0 ;
		break ;
	case 6 :
	case 7 :
#ifdef CVS2_REV2
		if( Sys->ed_ability[w->pl_id][w->pl_ism_flag - 6] & 0x400 ) w->gc_attack_ok = 1 ;
#else
		if( Sys->ed_ability[w->pl_ism_flag - 6] & 0x400 ) w->gc_attack_ok = 1 ;
#endif
		else w->gc_attack_ok = 0 ;
		break ;
	}
	switch( w->pl_ism_flag ){
	case 0 :
	case 1 :
	case 2 :
	case 3 :
		w->gc_roll_ok = 0 ;
		break ;
	case 4 :
		w->gc_roll_ok = 1 ;
		break ;
	case 5 :
		w->gc_roll_ok = 0 ;
		break ;
	case 6 :
	case 7 :
#ifdef CVS2_REV2
		if( Sys->ed_ability[w->pl_id][w->pl_ism_flag - 6] & 0x800 ) w->gc_roll_ok = 1 ;
#else
		if( Sys->ed_ability[w->pl_ism_flag - 6] & 0x800 ) w->gc_roll_ok = 1 ;
#endif
		else w->gc_roll_ok = 0 ;
		break ;
	}
}

/****************************************************************/
/*			The walk's frame: turned back by the stick			*/
/****************************************************************/
void pl_walk_sub( PLAYER_WORK *w )
{
	if( w->dir == 0 ){
		if( w->pl_sp_buff.new & KEY_BACK ) pl_walk_set( w ) ;
	} else if( w->pl_sp_buff.new & KEY_FORWARD ) pl_walk_set( w ) ;
	w->xyz.x.l += w->rate_x ;
}

int pl_jump_sub( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	return land_pos_ck( w ) ;
}

/****************************************************************/
/*			The commands read, and the groove's moves they		*/
/*			start												*/
/****************************************************************/
void pl_special_ck( PLAYER_WORK *w )
{
	if( w->pl_enemy_flag == 0 ){
		pl_sp_ck_jmp[w->pl_type]( w ) ;
		joke_ck( w ) ;
		if( special_req_ck() == 0 && w->hs_timer == 0 && w->hs_timer2 == 0 ){
			if( oricom_ck( w ) == 1 ){
				pl_oricom_set( w ) ;
				return ;
			}
			if( max_start_ck( w ) == 1 ){
				max_start_set( w ) ;
				return ;
			}
			blocking_ck( w ) ;
			jd_ck( w ) ;
		}
		if( pl_gc_roll_ck( w ) == 1 ){
			pl_gc_roll_set( w ) ;
			return ;
		}
		if( fdash_check( w ) == 1 ) w->fdash_flag = 1 ;
		else w->fdash_flag = 0 ;
		if( bdash_check( w ) == 1 ) w->bdash_flag = 1 ;
		else w->bdash_flag = 0 ;
		if( sjump_check( w ) == 1 ){
			pl_com_clr( &w->sys_com_w[2] ) ;
			if( w->routine_1 || w->routine_2 != 3 ) w->sjump_flag = 1 ;
		}
	}
}

void joke_ck( PLAYER_WORK *w )
{
}

/****************************************************************/
/*			The custom combo, in the groove that has it			*/
/****************************************************************/
int oricom_ck( PLAYER_WORK *w )
{
	if( w->gauge_type == 1 ){
		if( w->pl_enemy_flag == 0 ){
			if( cmd_HH_check( w ) == 1 ){
				if( w->sp_gauge == 144 ) return oricom_ok_ck( w ) ;
			}
		}
	}
	return 0 ;
}

static void pl_oricom_set( PLAYER_WORK *w )
{
	w->routine_0 = 1 ;
	w->routine_1 = 0 ;
	w->routine_2 = 15 ;
	w->routine_3 = 0 ;
	w->pl_stand_flag = 0 ;
	w->pl_oshi_prio = 1 ;
	w->pl_atck_flag = 1 ;
}

/****************************************************************/
/*			The max mode, in the groove that has it				*/
/****************************************************************/
static int max_start_ck( PLAYER_WORK *w )
{
	if( w->gauge_type == 4 ){
		if( w->pl_enemy_flag == 0 ){
			if( w->power_up_flag == 0 ){
				if( cmd_HH_check( w ) == 1 ){
					if( w->sp_gauge >= 72 ) return max_start_ok_ck( w ) ;
				}
			}
		}
	}
	return 0 ;
}

void max_start_set( PLAYER_WORK *w )
{
	w->routine_0 = 1 ;
	w->routine_1 = 0 ;
	w->routine_2 = 17 ;
	w->routine_3 = 0 ;
	w->pl_stand_flag = 0 ;
	w->pl_oshi_prio = 1 ;
	w->dir = 1 ;
	pl_char_set( w, 0, 69 ) ;
}

/****************************************************************/
/*			The parry's windows: the stick tapped forward,		*/
/*			down, or forward in the air							*/
/****************************************************************/
static void blocking_ck( PLAYER_WORK *w )
{
	if( w->blocking_flag != 0 ){
		if( ( w->pl_sp_buff.trg & KEY_BUTTON ) == 0 ){
			if( w->block_nml_ng == 0 ){
				if( w->block_nml == 0 ){
					if( ( w->pl_sp_buff.on & ( KEY_LEVER | KEY_BUTTON ) ) == KEY_FORWARD && ( w->pl_sp_buff.old & ( KEY_LEVER | KEY_BUTTON ) ) == 0 ){
						w->block_nml = 6 ;
						w->block_nml_ng = 24 ;
					}
				}
			} else if( w->block_nml ){
				if( ( w->pl_sp_buff.on & ( KEY_LEVER | KEY_BUTTON ) ) == KEY_FORWARD || ( w->pl_sp_buff.new & KEY_BACK ) ) w->block_nml = 0 ;
				else if( ( w->pl_sp_buff.off & ( KEY_LEVER | KEY_BUTTON ) ) == KEY_FORWARD && ( w->pl_sp_buff.new & ( KEY_LEVER | KEY_BUTTON ) ) == 0 ) w->block_nml += 5 ;
				if( w->pl_sp_buff.new & KEY_LEVER ){
					if( ( w->pl_sp_buff.new & KEY_LEVER ) != KEY_FORWARD ) w->block_nml = 0 ;
				}
			}
			if( w->block_sit_ng == 0 ){
				if( w->block_sit == 0 ){
					if( ( w->pl_sp_buff.on & ( KEY_LEVER | KEY_BUTTON ) ) == KEY_DOWN && ( w->pl_sp_buff.old & ( KEY_LEVER | KEY_BUTTON ) ) == 0 ){
						w->block_sit = 6 ;
						w->block_sit_ng = 24 ;
					}
				}
			} else if( w->block_sit ){
				if( ( w->pl_sp_buff.on & ( KEY_LEVER | KEY_BUTTON ) ) == KEY_DOWN || ( w->pl_sp_buff.new & KEY_BACK ) ) w->block_sit = 0 ;
				else if( ( w->pl_sp_buff.off & ( KEY_LEVER | KEY_BUTTON ) ) == KEY_DOWN && ( w->pl_sp_buff.new & ( KEY_LEVER | KEY_BUTTON ) ) == 0 ) w->block_sit += 5 ;
				if( w->pl_sp_buff.new & KEY_LEVER ){
					if( ( w->pl_sp_buff.new & KEY_LEVER ) != KEY_DOWN ) w->block_sit = 0 ;
				}
			}
			if( w->block_jmp_ng == 0 ){
				if( w->block_jmp == 0 ){
					if( ( w->pl_sp_buff.on & ( KEY_LEVER | KEY_BUTTON ) ) == KEY_FORWARD && ( w->pl_sp_buff.old & ( KEY_LEVER | KEY_BUTTON ) ) == 0 ){
						w->block_jmp = 6 ;
						w->block_jmp_ng = 24 ;
					}
				}
			} else if( w->block_jmp ){
				if( ( w->pl_sp_buff.on & ( KEY_LEVER | KEY_BUTTON ) ) == KEY_FORWARD || ( w->pl_sp_buff.new & KEY_BACK ) ) w->block_jmp = 0 ;
				else if( ( w->pl_sp_buff.off & ( KEY_LEVER | KEY_BUTTON ) ) == KEY_FORWARD && ( w->pl_sp_buff.new & ( KEY_LEVER | KEY_BUTTON ) ) == 0 ) w->block_jmp += 3 ;
				if( w->pl_sp_buff.new & KEY_LEVER ){
					if( ( w->pl_sp_buff.new & KEY_LEVER ) == KEY_FORWARD ) return ;
					w->block_jmp = 0 ;
				}
			}
			return ;
		}
	}
	w->block_nml = 0 ;
	w->block_sit = 0 ;
	w->block_jmp = 0 ;
}

/****************************************************************/
/*			Just Defend's windows: the stick tapped back or		*/
/*			down and back										*/
/****************************************************************/
static void jd_ck( PLAYER_WORK *w )
{
	if( w->just_defence_ok == 0 ) goto clear ;
	if( ( w->pl_sp_buff.trg & KEY_BUTTON ) == 0 ){
		if( w->jd_nml == 0 ){
			if( w->jd_nml_ng == 0 ){
				if( ( w->pl_sp_buff.on & ( KEY_LEVER | KEY_BUTTON ) ) == KEY_BACK && ( w->pl_sp_buff.old & ( KEY_LEVER | KEY_BUTTON ) ) == 0 ) w->jd_nml = 8 ;
			}
		} else if( ( w->pl_sp_buff.new & ( KEY_LEVER | KEY_BUTTON ) ) == ( KEY_DOWN | KEY_BACK ) ){
			w->jd_sit = w->jd_nml ;
			w->jd_nml = 0 ;
		}
		if( w->jd_sit == 0 ){
			if( w->jd_sit_ng == 0 ){
				if( ( w->pl_sp_buff.on & ( KEY_LEVER | KEY_BUTTON ) ) == ( KEY_DOWN | KEY_BACK ) && ( w->pl_sp_buff.old & ( KEY_LEVER | KEY_BUTTON ) ) == 0 ) w->jd_sit = 8 ;
			}
		} else if( ( w->pl_sp_buff.new & ( KEY_LEVER | KEY_BUTTON ) ) == KEY_BACK ){
			w->jd_nml = w->jd_sit ;
			w->jd_sit = 0 ;
		}
		if( w->jd_jmp == 0 && w->jd_jmp_ng == 0 ){
			if( ( w->pl_sp_buff.on & ( KEY_LEVER | KEY_BUTTON ) ) == KEY_BACK || ( w->pl_sp_buff.on & ( KEY_LEVER | KEY_BUTTON ) ) == ( KEY_DOWN | KEY_BACK ) ){
				if( ( w->pl_sp_buff.old & ( KEY_LEVER | KEY_BUTTON ) ) == 0 ) w->jd_jmp = 8 ;
			}
		}
		if( w->pl_sp_buff.off & KEY_BACK ){
			w->jd_nml = 0 ;
			w->jd_sit = 0 ;
			w->jd_jmp = 0 ;
			w->jd_nml_ng = 8 ;
			w->jd_sit_ng = 8 ;
			w->jd_jmp_ng = 8 ;
		}
	} else {
	clear :
		w->jd_nml = 0 ;
		w->jd_sit = 0 ;
		w->jd_jmp = 0 ;
	}
}

/****************************************************************/
/*			A special move, a super combo, and a guard cancel	*/
/*			set													*/
/****************************************************************/
void pl_special_set( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_action_flag[w->pl_id] = 1 ;
	w->routine_0 = 1 ;
	w->routine_1 = 0 ;
	w->routine_2 = 7 ;
	w->routine_3 = 0 ;
	w->reversal_ok = 0 ;
	w->atemi_disable = 0 ;
	w->no_catch_cnt = 0 ;
	w->no_hit_flag = 0 ;
	w->draw_type = 0 ;
	w->col.a = 1.0f ;
	w->hit_flag = 0 ;
	w->shl_hit_flag = 0 ;
	w->chain_sw = 0 ;
	w->pl_stand_flag = 0 ;
	w->pl_atck_flag = 1 ;
	w->out_range_flag = 0 ;
	if( w->sp_chain_flag ){
		em->tobi_cnt = 0 ;
		pl_all_stop( w ) ;
		pl_sd_stop( w ) ;
	}
	if( w->pl_type == PL_BLANKA ) pl_sd_stop( w ) ;
	special_nando( w ) ;
}

void pl_super_set( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_action_flag[w->pl_id] = 1 ;
	w->routine_0 = 1 ;
	w->routine_1 = 0 ;
	w->routine_2 = 8 ;
	w->routine_3 = 0 ;
	w->reversal_ok = 0 ;
	w->atemi_disable = 0 ;
	w->no_catch_cnt = 0 ;
	w->no_hit_flag = 0 ;
	w->orig_cancel_ng = 1 ;
	w->draw_type = 0 ;
	w->col.a = 1.0f ;
	w->hit_flag = 0 ;
	w->shl_hit_flag = 0 ;
	w->chain_sw = 0 ;
	w->pl_stand_flag = 0 ;
	w->pl_atck_flag = 1 ;
	w->out_range_flag = 0 ;
	if( w->sp_chain_flag ){
		em->tobi_cnt = 0 ;
		pl_all_stop( w ) ;
		pl_sd_stop( w ) ;
	}
	if( w->pl_type == PL_BLANKA ) pl_sd_stop( w ) ;
	super_nando( w ) ;
}

/* the guard cancel's attack */
void pl_gc_set( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_action_flag[w->pl_id] = 1 ;
	w->grd_cancel_flag = 1 ;
#ifdef TARGET_DC
	switch( Sys->guard_gauge_mode[w->pl_id] ){
	case 0 :
		w->guard_point -= 15 ;
		if( w->guard_point < 0 ) w->guard_point = 0 ;
		break ;
	case 1 :
		w->guard_point = 0 ;
		break ;
	case 2 :
	case 3 :
		break ;
	}
#else
	w->guard_point -= 15 ;
	if( w->guard_point < 0 ) w->guard_point = 0 ;
#endif
	w->routine_0 = 1 ;
	w->routine_1 = 0 ;
	w->routine_2 = 7 ;
	w->routine_3 = 0 ;
	w->muteki_timer = 18 ;
	w->reversal_ok = 0 ;
	w->atemi_disable = 0 ;
	w->no_catch_cnt = 0 ;
	w->no_hit_flag = 0 ;
	w->hit_flag = 0 ;
	w->shl_hit_flag = 0 ;
	w->pl_stand_flag = 0 ;
	w->chain_sw = 0 ;
	w->pl_atck_flag = 1 ;
	w->out_range_flag = 0 ;
	atemi_nando( w ) ;
	w->hs_timer2 = 16 ;
	em->hs_timer2 = 8 ;
	gc_calc( w ) ;
	ef_gcancel_set( w ) ;
}

/* the guard cancel's move, in the groove that has it */
static int pl_gc_roll_ck( PLAYER_WORK *w )
{
	if( w->gc_roll_ok == 1 && cmd_gc_r_check( w ) == 1 && pl_sp_ok_ck3( w ) == 1 ) return 1 ;
	return 0 ;
}

static void pl_gc_roll_set( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_action_flag[w->pl_id] = 1 ;
	w->grd_cancel_flag = 1 ;
#ifdef TARGET_DC
	switch( Sys->guard_gauge_mode[w->pl_id] ){
	case 0 :
		w->guard_point -= 10 ;
		if( w->guard_point < 0 ) w->guard_point = 0 ;
		break ;
	case 1 :
		w->guard_point = 0 ;
		break ;
	case 2 :
	case 3 :
		break ;
	}
#else
	w->guard_point -= 10 ;
	if( w->guard_point < 0 ) w->guard_point = 0 ;
#endif
	w->routine_0 = 1 ;
	w->routine_1 = 0 ;
	w->routine_2 = 19 ;
	w->routine_3 = 0 ;
	if( w->pl_enemy_flag == 0 ){
#ifdef TARGET_DC
		w->dir = 0 ;
		switch( Sys->guard_type[w->pl_id] ){
		case 0 :
		case 1 :
		case 2 :
		case 3 :
		case 4 :
		case 5 :
		case 6 :
		case 7 :
		case 8 :
		case 9 :
		case 13 :
			break ;
		case 10 :
			w->dir = 1 ;
			break ;
		case 11 :
			w->dir = -1 ;
			break ;
		case 12 :
			if( Rnd() & 1 ) w->dir = -1 ;
			else w->dir = 1 ;
			break ;
		}
		if( w->dir == 0 ){
			if( w->pl_sp_buff.new & KEY_BACK ) w->dir = -1 ;
			else w->dir = 1 ;
		}
#else
		if( w->pl_sp_buff.new & KEY_BACK ) w->dir = -1 ;
		else w->dir = 1 ;
#endif
	} else if( Rnd() & 1 ) w->dir = -1 ;
	else w->dir = 1 ;
	w->pl_stand_flag = 0 ;
	w->pl_oshi_prio = 1 ;
	w->esc_cancel_cnt = 0 ;
	w->cancel_flag = 0 ;
	w->sp_cancel_flag = 0 ;
	w->hit_muteki_timer = 27 ;
	w->hs_timer2 = 16 ;
	em->hs_timer2 = 16 ;
	gc_calc( w ) ;
	ef_gcancel_set( w ) ;
}

/****************************************************************/
/*			Kept within the screen's edges, 160 each side of	*/
/*			its middle, and the opponent pushed back with it	*/
/****************************************************************/
void pl_range_ck( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;
	Sint16 x ;
	Sint16 hb_pos ;

	if( w->out_range_flag ) return ;
	pl_screen_ck( w ) ;
	w->kabe_flag = 0 ;
	x = scroll_work.center_x.w.h ;
	if( w->xyz.x.w.h <= x - 160 ){
		hb_pos = w->xyz.x.w.h - x + 160 ;
		if( w->catch_flag > 0 ) em->xyz.x.w.h -= hb_pos ;
		w->xyz.x.w.h -= hb_pos ;
		w->kabe_flag = 1 ;
	} else if( w->xyz.x.w.h >= x + 160 ){
		hb_pos = w->xyz.x.w.h - x - 160 ;
		if( w->catch_flag > 0 ) em->xyz.x.w.h -= hb_pos ;
		w->xyz.x.w.h -= hb_pos ;
		w->kabe_flag = 2 ;
	} else return ;
	if( w->routine_0 == 1 ){
		if( ( w->routine_1 == 1 || ( w->routine_1 == 0 && w->routine_2 == 18 ) ) && w->shl_hit_flag == 0
		 && ( w->jump_flag == 0 || w->hit_back_req != 0 ) && ( w->no_hit_back == 0 || em->no_hit_back == 0 )
		 && ( !em->kabe_flag || w->kabe_flag == em->kabe_flag ) ) em->xyz.x.w.h -= hb_pos ;
	}
}

/* both fighters kept within the screen's edges together */
void catch_range( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;
	PLAYER_WORK *l ;
	PLAYER_WORK *r ;
	Sint16 hb_pos ;

	if( w->xyz.x.w.h < em->xyz.x.w.h ){
		l = w ;
		r = em ;
	} else {
		l = em ;
		r = w ;
	}
	if( w->out_range_flag != 0 ) return ;
	l->kabe_flag = 0 ;
	r->kabe_flag = 0 ;
	if( l->xyz.x.w.h <= scroll_work.center_x.w.h - 160 ){
		hb_pos = l->xyz.x.w.h - scroll_work.center_x.w.h + 160 ;
		w->xyz.x.w.h -= hb_pos ;
		em->xyz.x.w.h -= hb_pos ;
		l->kabe_flag = 1 ;
	}
	if( r->xyz.x.w.h >= scroll_work.center_x.w.h + 160 ){
		hb_pos = r->xyz.x.w.h - scroll_work.center_x.w.h - 160 ;
		w->xyz.x.w.h -= hb_pos ;
		em->xyz.x.w.h -= hb_pos ;
		r->kabe_flag = 2 ;
	}
}

void yoke_checker( PLAYER_WORK *w )
{
}

void pl_type_changer( PLAYER_WORK *w )
{
}

/****************************************************************/
/*			The fighter's drawing priority (pl_chr_prio): by what	*/
/*			it is doing, then by its character, and the second	*/
/*			side's after the first's							*/
/****************************************************************/
void pl_yusen_set( PLAYER_WORK *w )
{
	if( w->catch_prio_keep ) return ;
	switch( w->routine_1 ){
	case 0 :
		switch( w->routine_2 ){
		case 0 :
		case 1 :
		case 2 :
		case 3 :
		case 4 :
		case 9 :
		case 16 :
			if( w->jump_flag == 0 ){
				if( w->pl_stand_flag == 0 ) w->pl_chr_prio = 0xd000 ;
				else w->pl_chr_prio = 0xc000 ;
			} else w->pl_chr_prio = 0xb000 ;
			break ;
		case 5 :
			if( w->jump_flag == 0 ){
				if( w->pl_stand_flag == 0 ) w->pl_chr_prio = 0xa000 ;
				else w->pl_chr_prio = 0x9000 ;
			} else w->pl_chr_prio = 0x8000 ;
			break ;
		case 6 :
		case 18 :
		case 19 :
			w->pl_chr_prio = 0xe000 ;
			break ;
		case 13 :
			w->pl_chr_prio = 0x1000 ;
			break ;
		case 10 :
		case 12 :
			w->pl_chr_prio = 0 ;
			break ;
		case 8 :
		case 15 :
		case 17 :
			if( w->jump_flag == 0 ){
				if( w->pl_stand_flag == 0 ) w->pl_chr_prio = 0x4000 ;
				else w->pl_chr_prio = 0x3000 ;
			} else w->pl_chr_prio = 0x2000 ;
			break ;
		case 14 :
			if( w->routine_3 != 4 ) w->pl_chr_prio = 0xf000 ;
			else if( w->jump_flag == 0 ){
				if( w->pl_stand_flag == 0 ) w->pl_chr_prio = 0xa000 ;
				else w->pl_chr_prio = 0x9000 ;
			} else w->pl_chr_prio = 0x8000 ;
			break ;
		case 7 :
		case 11 :
			if( w->jump_flag == 0 ){
				if( w->pl_stand_flag == 0 ) w->pl_chr_prio = 0x7000 ;
				else w->pl_chr_prio = 0x6000 ;
			} else w->pl_chr_prio = 0x5000 ;
			break ;
		}
		break ;
	case 4 :
	case 7 :
		if( w->jump_flag == 0 ){
			if( w->pl_stand_flag == 0 ) w->pl_chr_prio = 0xd000 ;
			else w->pl_chr_prio = 0xc000 ;
		} else w->pl_chr_prio = 0xb000 ;
		break ;
	case 5 :
	case 1 :
	case 6 :
		w->pl_chr_prio = 0xe000 ;
		break ;
	case 2 :
	case 3 :
		break ;
	}
	switch( w->pl_type ){
	case PL_NAKORURU : break ;
	case PL_YURI : w->pl_chr_prio += 0x010 ; break ;
	case PL_ATHENA : w->pl_chr_prio += 0x020 ; break ;
	case PL_MAI : w->pl_chr_prio += 0x030 ; break ;
	case PL_CAMMY : w->pl_chr_prio += 0x040 ; break ;
	case PL_SAKURA : w->pl_chr_prio += 0x050 ; break ;
	case PL_HIBIKI : w->pl_chr_prio += 0x060 ; break ;
	case PL_CHUN_LI : w->pl_chr_prio += 0x070 ; break ;
	case PL_MORRIGAN : w->pl_chr_prio += 0x080 ; break ;
	case PL_MAKI : w->pl_chr_prio += 0x090 ; break ;
	case PL_YUN : w->pl_chr_prio += 0x0a0 ; break ;
	case PL_DAN : w->pl_chr_prio += 0x0b0 ; break ;
	case PL_ROLENTO : w->pl_chr_prio += 0x0c0 ; break ;
	case PL_KING : w->pl_chr_prio += 0x0d0 ; break ;
	case PL_VICE : w->pl_chr_prio += 0x0e0 ; break ;
	case PL_OROCHI_IORI : w->pl_chr_prio += 0x0f0 ; break ;
	case PL_EVIL_RYU : w->pl_chr_prio += 0x100 ; break ;
	case PL_JOE : w->pl_chr_prio += 0x110 ; break ;
	case PL_SHIN_GOUKI : w->pl_chr_prio += 0x120 ; break ;
	case PL_AKUMA : w->pl_chr_prio += 0x130 ; break ;
	case PL_KYO : w->pl_chr_prio += 0x140 ; break ;
	case PL_KEN : w->pl_chr_prio += 0x150 ; break ;
	case PL_RYU : w->pl_chr_prio += 0x160 ; break ;
	case PL_IORI : w->pl_chr_prio += 0x170 ; break ;
	case PL_GUILE : w->pl_chr_prio += 0x180 ; break ;
	case PL_ROCK : w->pl_chr_prio += 0x190 ; break ;
	case PL_HAOHMARU : w->pl_chr_prio += 0x1a0 ; break ;
	case PL_BENIMARU : w->pl_chr_prio += 0x1b0 ; break ;
	case PL_RYO : w->pl_chr_prio += 0x1c0 ; break ;
	case PL_KIM : w->pl_chr_prio += 0x1d0 ; break ;
	case PL_TERRY : w->pl_chr_prio += 0x1e0 ; break ;
	case PL_BALROG : w->pl_chr_prio += 0x1f0 ; break ;
	case PL_KYOSUKE : w->pl_chr_prio += 0x200 ; break ;
	case PL_DHALSIM : w->pl_chr_prio += 0x210 ; break ;
	case PL_BISON : w->pl_chr_prio += 0x220 ; break ;
	case PL_VEGA : w->pl_chr_prio += 0x230 ; break ;
	case PL_TODOH : w->pl_chr_prio += 0x240 ; break ;
	case PL_EAGLE : w->pl_chr_prio += 0x250 ; break ;
	case PL_BLANKA : w->pl_chr_prio += 0x260 ; break ;
	case PL_GEESE : w->pl_chr_prio += 0x270 ; break ;
	case PL_HONDA : w->pl_chr_prio += 0x280 ; break ;
	case PL_YAMAZAKI : w->pl_chr_prio += 0x290 ; break ;
	case PL_GOD_RUGAL : w->pl_chr_prio += 0x2a0 ; break ;
	case PL_RUGAL : w->pl_chr_prio += 0x2b0 ; break ;
	case PL_SAGAT : w->pl_chr_prio += 0x2c0 ; break ;
	case PL_ZANGIEF : w->pl_chr_prio += 0x2d0 ; break ;
	case PL_RAIDEN : w->pl_chr_prio += 0x2e0 ; break ;
	case PL_CHANG : w->pl_chr_prio += 0x2f0 ; break ;
	default : w->pl_chr_prio += 0x100 ; break ;
	}
	if( w->pl_id != 0 ) w->pl_chr_prio += 8 ;
}

/****************************************************************/
/*			An attack started while the last one's hit holds	*/
/*			the fighters, on the floor and in the air			*/
/****************************************************************/
void oricom_atck_ck( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( w->pl_enemy_flag == 0 && w->oricom_flag > 1 && w->orig_cancel_ng == 0 && ( w->hit_flag || w->shl_hit_flag ) && w->routine_2 != 9
	 && w->jump_flag == 0 && special_req_ck() == 0 && w->col.a == 1.0f && w->catch_flag == 0 && em->catch_flag == 0
	 && pl_atck_ck( w ) == 1 ){
		if( w->shl_hit_flag != 0 ) w->chain_sw = w->pl_sw_buff.on ;
		if( w->jump_flag == 0 ) pl_atck_set( w ) ;
	}
}

void oricom_jatck_ck( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( w->pl_enemy_flag == 0 && w->oricom_flag > 1 && w->orig_cancel_ng == 0 && ( w->hit_flag || w->shl_hit_flag )
	 && special_req_ck() == 0 && w->col.a == 1.0f && w->catch_flag == 0 && em->catch_flag == 0 && pl_atck_ck( w ) == 1 ){
		if( w->shl_hit_flag != 0 ) w->chain_sw = w->pl_sw_buff.on ;
		pl_jatck_set( w ) ;
	}
}

#ifdef HOST_PORT
/* the run's ability and gauge cards over what the groove set: the flags in ed_ability's order, the gauge replaced. The
   draft is told the groove's own first */
static void groove_cards_set( PLAYER_WORK *w )
{
	unsigned own, has ;
	int gauge ;

	own = ( w->blocking_flag == 1 ) | ( w->just_defence_ok == 1 ) << 1 | ( w->chain_combo_flag == 1 ) << 2
		| ( w->air_chain_flag == 1 ) << 3 | ( w->super_cancel_flag == 1 ) << 4 | ( w->all_cancel_ok == 1 ) << 5
		| ( w->run_dash_flag == 1 ) << 6 | ( w->run_dash_flag == -1 ) << 7 | ( w->roll_flag == 1 ) << 8
		| ( w->roll_flag == -1 ) << 9 | ( w->gc_attack_ok == 1 ) << 10 | ( w->gc_roll_ok == 1 ) << 11
		| ( w->air_guard_flag == 1 ) << 12 | ( w->small_jump_flag == 1 ) << 13 | ( w->down_delay_flag == 1 ) << 14
		| ( w->down_escape_ok == 1 ) << 15 ;
	gr_side( w->pl_id ) ;
#ifdef TARGET_DC
	{	extern int gd_fighter_slot( PLAYER_WORK *w ) ;	/* dc/surv.c: cards are kept per member */

		gr_fighter( gd_fighter_slot( w ) ) ;
	}
#endif
	gr_note_groove( own, w->gauge_type ) ;
	if( !gr_active() ) return ;
	has = gr_abilities_with( own ) ;
	if( gr_groups() & 1 ){	/* a system card's set in place of the groove's; Morrigan keeps her chains */
		w->blocking_flag = has & 1 ;
		w->just_defence_ok = has >> 1 & 1 ;
		w->chain_combo_flag = ( has >> 2 & 1 ) || w->pl_type == PL_MORRIGAN ;
		w->air_chain_flag = has >> 3 & 1 ;
		w->super_cancel_flag = has >> 4 & 1 ;
		w->all_cancel_ok = has >> 5 & 1 ;
	}
	if( gr_groups() & 2 ){	/* and a sub system card's */
		w->run_dash_flag = has & 0x0040 ? 1 : has & 0x0080 ? -1 : 0 ;
		w->roll_flag = has & 0x0100 ? 1 : has & 0x0200 ? -1 : 0 ;
		w->gc_attack_ok = has >> 10 & 1 ;
		w->gc_roll_ok = has >> 11 & 1 ;
		w->air_guard_flag = has >> 12 & 1 ;
		w->small_jump_flag = has >> 13 & 1 ;
		w->down_delay_flag = has >> 14 & 1 ;
		w->down_escape_ok = has >> 15 & 1 ;
	}
	gauge = gr_gauge() ;
	if( gauge >= 0 ){
		w->gauge_type = gauge ;
		if( gr_gauge_changed() ) w->keep_sp_gauge = 0 ;
	}
}

/* a full gauge, by the groove: the same top-ups as the cheats' (s_play.c's cheat_apply) */
static void groove_gauge_fill( PLAYER_WORK *w )
{
	switch( w->gauge_type ){
	case 0 :
		super_calc( w, 168 ) ;
		break ;
	case 1 :
		super_calc( w, 144 ) ;
		break ;
	case 2 :
		super_calc( w, 192 ) ;
		break ;
	case 3 :
		if( w->sp_gauge != 100 ){
			super_calc( w, 100 ) ;
			sp_gauge_up( w ) ;
		}
		break ;
	case 4 :
		if( !w->power_up_flag ) super_calc( w, 216 ) ;
		break ;
	case 5 :
		if( w->sp_gauge != 72 ){
			super_calc( w, 72 ) ;
			sp_gauge_up( w ) ;
		}
		break ;
	}
}
#endif
