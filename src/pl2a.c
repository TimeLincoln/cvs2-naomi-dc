/* Hibiki (character 42): her win poses, entrances, normal attacks, special moves, super combos and
   throws, each a run of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"

static void pl2a_win0( PLAYER_WORK *w ) ;
static void pl2a_win1( PLAYER_WORK *w ) ;
static void pl2a_win2( PLAYER_WORK *w ) ;
static void pl2a_win3( PLAYER_WORK *w ) ;
static void pl2a_win4( PLAYER_WORK *w ) ;
static void pl2a_win5( PLAYER_WORK *w ) ;
static void pl2a_win6( PLAYER_WORK *w ) ;
static void pl2a_appear0( PLAYER_WORK *w ) ;
static void pl2a_appear1( PLAYER_WORK *w ) ;
static void pl2a_appear2( PLAYER_WORK *w ) ;
static void vs2f_appear0( PLAYER_WORK *w ) ;
static void vs2f_appear1( PLAYER_WORK *w ) ;
static void vs2f_appear2( PLAYER_WORK *w ) ;
static void vs2f_appear3( PLAYER_WORK *w ) ;
static void vs2f_appear4( PLAYER_WORK *w ) ;
static void vs2f_appear5( PLAYER_WORK *w ) ;
static void pl2a_nml_p00( PLAYER_WORK *w ) ;
static void pl2a_nml_p01( PLAYER_WORK *w ) ;
static void pl2a_nml_p02( PLAYER_WORK *w ) ;
static void pl2a_nml_k00( PLAYER_WORK *w ) ;
static void pl2a_nml_k01( PLAYER_WORK *w ) ;
static void pl2a_nml_k02( PLAYER_WORK *w ) ;
static void pl2a_sit_p00( PLAYER_WORK *w ) ;
static void pl2a_sit_p01( PLAYER_WORK *w ) ;
static void pl2a_sit_k00( PLAYER_WORK *w ) ;
static void pl2a_sit_k01( PLAYER_WORK *w ) ;
static int cmd_sp_kiri( PLAYER_WORK *w ) ;
static int cmd_sp_iai_ck( PLAYER_WORK *w ) ;
static int cmd_sp_touma( PLAYER_WORK *w ) ;
static int cmd_sp_button( PLAYER_WORK *w ) ;
static int cmd_sp_ranbu_ck( PLAYER_WORK *w ) ;
static int cmd_sake_ck( PLAYER_WORK *w ) ;
static int cmd_touma_ck( PLAYER_WORK *w ) ;
static int cmd_chika_ck( PLAYER_WORK *w ) ;
static int cmd_mizo_ck( PLAYER_WORK *w ) ;
static int cmd_atemi_ck( PLAYER_WORK *w ) ;
static int cmd_provoke_ck( PLAYER_WORK *w ) ;
int cmd_gc2a_ck( PLAYER_WORK *w ) ;
static void pl2a_sp0( PLAYER_WORK *w ) ;
static void pl2a_sp00( PLAYER_WORK *w ) ;
static void pl2a_sp01( PLAYER_WORK *w ) ;
static void pl2a_sp1( PLAYER_WORK *w ) ;
static void pl2a_sp10( PLAYER_WORK *w ) ;
static void pl2a_sp11( PLAYER_WORK *w ) ;
static void pl2a_sp12( PLAYER_WORK *w ) ;
static void pl2a_sp13( PLAYER_WORK *w ) ;
static void pl2a_sp14( PLAYER_WORK *w ) ;
static void pl2a_sp15( PLAYER_WORK *w ) ;
static void pl2a_sp16( PLAYER_WORK *w ) ;
static void pl2a_sp17( PLAYER_WORK *w ) ;
static void pl2a_sp2( PLAYER_WORK *w ) ;
static void pl2a_sp20( PLAYER_WORK *w ) ;
static void pl2a_sp3( PLAYER_WORK *w ) ;
static void pl2a_sp30( PLAYER_WORK *w ) ;
static void pl2a_sp31( PLAYER_WORK *w ) ;
static void pl2a_sp32( PLAYER_WORK *w ) ;
static void pl2a_sp33( PLAYER_WORK *w ) ;
static void pl2a_sp34( PLAYER_WORK *w ) ;
static void pl2a_sp35( PLAYER_WORK *w ) ;
static void pl2a_sp4( PLAYER_WORK *w ) ;
static void pl2a_sp40( PLAYER_WORK *w ) ;
static void pl2a_sp41( PLAYER_WORK *w ) ;
static void pl2a_sp42( PLAYER_WORK *w ) ;
static void pl2a_sp43( PLAYER_WORK *w ) ;
static void pl2a_sp44( PLAYER_WORK *w ) ;
static void pl2a_sp45( PLAYER_WORK *w ) ;
static void pl2a_sp5( PLAYER_WORK *w ) ;
static void pl2a_sp50( PLAYER_WORK *w ) ;
static void pl2a_sp51( PLAYER_WORK *w ) ;
static void pl2a_sp52( PLAYER_WORK *w ) ;
static void pl2a_sp53( PLAYER_WORK *w ) ;
static void pl2a_sp54( PLAYER_WORK *w ) ;
static void pl2a_sp55( PLAYER_WORK *w ) ;
static void pl2a_sp56( PLAYER_WORK *w ) ;
static void pl2a_sp57( PLAYER_WORK *w ) ;
static void pl2a_sp58( PLAYER_WORK *w ) ;
static void pl2a_sp6( PLAYER_WORK *w ) ;
static void pl2a_sp60( PLAYER_WORK *w ) ;
static void pl2a_sp61( PLAYER_WORK *w ) ;
static void pl2a_sp62( PLAYER_WORK *w ) ;
static void pl2a_sp63( PLAYER_WORK *w ) ;
static void pl2a_sp64( PLAYER_WORK *w ) ;
static void pl2a_sp65( PLAYER_WORK *w ) ;
static void pl2a_sp66( PLAYER_WORK *w ) ;
static void pl2a_sp7( PLAYER_WORK *w ) ;
static void pl2a_sp70( PLAYER_WORK *w ) ;
static void pl2a_sp71( PLAYER_WORK *w ) ;
static void pl2a_sp72( PLAYER_WORK *w ) ;
static void pl2a_sp73( PLAYER_WORK *w ) ;
static void pl2a_sp74( PLAYER_WORK *w ) ;
static void pl2a_sp75( PLAYER_WORK *w ) ;
static void pl2a_sp76( PLAYER_WORK *w ) ;
static void pl2a_sp77( PLAYER_WORK *w ) ;
static void pl2a_sp78( PLAYER_WORK *w ) ;
static void pl2a_sp79( PLAYER_WORK *w ) ;
static void pl2a_sp7a( PLAYER_WORK *w ) ;
static void pl2a_sp7b( PLAYER_WORK *w ) ;
static void pl2a_sp8( PLAYER_WORK *w ) ;
static void pl2a_sp80( PLAYER_WORK *w ) ;
static void pl2a_sp9( PLAYER_WORK *w ) ;
static void pl2a_sp90( PLAYER_WORK *w ) ;
static void pl2a_nage0( PLAYER_WORK *w ) ;
static void pl2a_nage1( PLAYER_WORK *w ) ;
static void pl2a_nage2( PLAYER_WORK *w ) ;
/****************************************************************/
/*			Her effects											*/
/****************************************************************/
void pl2a_init( PLAYER_WORK *w )
{
	w->blade_use = 1 ;
	efct2a_set( w ) ;
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl2a_win( PLAYER_WORK *w )
{
	static void ( *pl2a_win_tbl[] )( PLAYER_WORK *w ) = {
		pl2a_win0,
		pl2a_win1,
		pl2a_win2,
		pl2a_win3,
		pl2a_win4,
		pl2a_win5,
		pl2a_win6,
	} ;

	pl2a_win_tbl[w->routine_3]( w ) ;
}

static void pl2a_win0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl2a_win1( PLAYER_WORK *w )
{
	if( !Sys->slow_timer0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl2a_win2( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->scr_stop_req = 1 ;
	pl_char_set( w, 0, w->win_pause_no + 44 ) ;
}

/* the pose, stepping by its frames' marks; some end with a cry */
static void pl2a_win3( PLAYER_WORK *w )
{
	static Sint16 step_tbl[] = { 0, -16, -2 } ;

	pl_char_move( w ) ;
	if( w->cg_prm ){
		if( w->chr_dir ) w->xyz.x.w.h += step_tbl[w->cg_prm] ;
		else w->xyz.x.w.h -= step_tbl[w->cg_prm] ;
		w->cg_prm = 0 ;
	}
	switch( w->win_pause_no ){
	case 0 :
	case 3 :
		if( w->cg_end_flag < 0 ){
			w->routine_3 = 5 ;
			w->timer0 = 36 ;
		}
		break ;
	case 1 :
	case 4 :
	case 2 :
	case 5 :
		if( w->cg_type ){
			w->routine_3 ++ ;
			pl_speech( w, 4 ) ;
			w->timer0 = 54 ;
		}
		break ;
	}
}

static void pl2a_win4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->timer0 ){
		w->routine_3 = 6 ;
		pl_char_set( w, 0, 80 ) ;
	}
	else w->timer0 -- ;
}

static void pl2a_win5( PLAYER_WORK *w )
{
	static Sint16 pl2a_win5_tbl[] = { 0, -16, -8 } ;

	pl_char_move( w ) ;
	if( w->cg_prm ){
		if( w->chr_dir ) w->xyz.x.w.h += pl2a_win5_tbl[w->cg_prm] ;
		else w->xyz.x.w.h -= pl2a_win5_tbl[w->cg_prm] ;
		w->cg_prm = 0 ;
	}
	if( !w->timer0 ) score_wait_wait( w ) ;
	else w->timer0 -- ;
}

static void pl2a_win6( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 = 5 ;
		switch( w->win_pause_no ){
		case 1 :
		case 4 :
		case 2 :
		case 5 :
			pl_speech( w, 5 ) ;
			w->timer0 = 150 ;
			break ;
		}
	}
}

/****************************************************************/
/*			The entrances										*/
/****************************************************************/
void pl2a_appear( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl2a_appear0,
		pl2a_appear1,
		pl2a_appear2,
	} ;
	static void ( *tbl47[] )( PLAYER_WORK *w ) = {
		vs2f_appear0,
		vs2f_appear1,
		vs2f_appear2,
		vs2f_appear3,
		vs2f_appear4,
		vs2f_appear5,
	} ;
	PLAYER_WORK *em = w->vs_player ;

	if( em->pl_type == PL_ROLENTO ) tbl47[w->routine_3]( w ) ;
	else tbl[w->routine_3]( w ) ;
}

static void pl2a_appear0( PLAYER_WORK *w )
{
	if( w->pl_id == Sys->win_player ){
		pl_to_normal( w ) ;
		return ;
	}
	w->routine_3 ++ ;
	w->scr_stop_req = 1 ;
	if( !w->chr_dir ) w->xyz.x.w.h += 24 ;
	else w->xyz.x.w.h -= 24 ;
	pl_char_set( w, 0, 36 ) ;
}

static void pl2a_appear1( PLAYER_WORK *w )
{
	if( !Sys->wait_appear_flag ){
		w->routine_3 ++ ;
		pl_char_move( w ) ;
	}
}

static void pl2a_appear2( PLAYER_WORK *w )
{
	static Sint32 pl2a_app_tbl[] = { 0, 0x80000, 0x100000 } ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_0 = PL_FIGHT ;
		w->routine_1 = 0 ;
		w->routine_2 = 0 ;
		w->routine_3 = 0 ;
		w->pl_appear_end = 0 ;
		w->scr_stop_req = 0 ;
		pl_char_set( w, 0, 0 ) ;
	}
	else {
		w->rate_x = pl2a_app_tbl[w->cg_prm] ;
		w->cg_prm = 0 ;
		if( !w->chr_dir ) w->rate_x = -w->rate_x ;
		pl_rate_add_x( w ) ;
	}
}

/* against character 47: she comes in from off the screen with a leap */
static void vs2f_appear0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->scr_stop_req = 1 ;
	if( !w->chr_dir ) w->xyz.x.l -= 0x592000 ;
	else w->xyz.x.l += 0x592000 ;
	w->timer0 = 111 ;
	pl_char_set( w, 0, 81 ) ;
}

static void vs2f_appear1( PLAYER_WORK *w )
{
	if( !Sys->wait_appear_flag ){
		if( -- w->timer0 <= 0 ){
			w->routine_3 ++ ;
			w->rate_x = -0x58000 ;
			w->rate_gx = 0x1000 ;
			w->rate_y = 0x48000 ;
			w->rate_gy = -0x8000 ;
			rate_x_dir( w ) ;
			pl_char_set( w, 0, 82 ) ;
		}
		else pl_char_move( w ) ;
	}
}

static void vs2f_appear2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
	}
}

static void vs2f_appear3( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		w->xyz.x.l = pl_init_pos_tbl[w->pl_id].x.l ;
		pl_char_set( w, 0, 17 ) ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
	else pl_char_move( w ) ;
}

static void vs2f_appear4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->timer0 = 40 ;
		w->timer1 = 0 ;
		pl_char_set( w, 0, 0 ) ;
	}
}

static void vs2f_appear5( PLAYER_WORK *w )
{
	if( -- w->timer0 <= 0 ){
		if( w->timer1 == 0 ){
			pl_speech( w, 1 ) ;
			w->timer1 ++ ;
			w->timer0 = 32 ;
		}
		else {
			w->routine_0 = PL_FIGHT ;
			w->routine_1 = 0 ;
			w->routine_2 = 0 ;
			w->routine_3 = 0 ;
			w->pl_appear_end = 0 ;
			w->scr_stop_req = 0 ;
		}
	}
	pl_char_move( w ) ;
}

/****************************************************************/
/*			The normal attacks									*/
/****************************************************************/
void pl2a_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl2a_nml_p00,
		pl2a_nml_p01,
		pl2a_nml_p02,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl2a_nml_k00,
		pl2a_nml_k01,
		pl2a_nml_k02,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl2a_sit_p00,
		pl2a_sit_p01,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl2a_sit_k00,
		pl2a_sit_k01,
	} ;

	if( !w->atck_status ){
		w->pl_stand_flag = 0 ;
		if( !w->atck_kind ) p_tbl[w->routine_3]( w ) ;
		else k_tbl[w->routine_3]( w ) ;
	}
	else {
		w->pl_stand_flag = 1 ;
		if( !w->atck_kind ) cp_tbl[w->routine_3]( w ) ;
		else ck_tbl[w->routine_3]( w ) ;
	}
}

/* the punches, near and far; the near heavy one goes on to another while it is held */
static void pl2a_nml_p00( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_target_dist < 32 ) no = 0 ;
		else no = 1 ;
		break ;
	case 1 :
		if( w->em_target_dist < 54 ) no = 2 ;
		else no = 3 ;
		break ;
	case 2 :
		if( w->em_target_dist < 58 ){
			w->routine_3 = 2 ;
			no = 4 ;
		}
		else no = 5 ;
		break ;
	}
	pl_atck_nml( w, no ) ;
}

static void pl2a_nml_p01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

static void pl2a_nml_p02( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		pl_to_normal( w ) ;
	}
	else if( w->cg_prm && !w->pl_enemy_flag && ( w->pl_sw_buff.new & KEY_HP ) ){
		w->routine_3 = 1 ;
		pl_atck_nml( w, 30 ) ;
	}
}

/* the kicks, near and far; the far medium one steps in */
static void pl2a_nml_k00( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_target_dist < 48 ) no = 6 ;
		else no = 7 ;
		break ;
	case 1 :
		if( w->em_target_dist < 52 ) no = 8 ;
		else {
			no = 9 ;
			w->routine_3 = 2 ;
		}
		break ;
	case 2 :
		if( w->em_target_dist < 52 ) no = 10 ;
		else no = 11 ;
		break ;
	}
	pl_atck_nml( w, no ) ;
}

static void pl2a_nml_k01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

static void pl2a_nml_k02( PLAYER_WORK *w )
{
	static Sint32 pl2a_k02_tbl[] = { 0, 0x1a0000, 0x180000, -0x1a0000, -0x180000 } ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		pl_to_normal( w ) ;
	}
	else {
		w->rate_x = pl2a_k02_tbl[w->cg_prm] ;
		w->cg_prm = 0 ;
		if( !w->chr_dir ) w->rate_x = -w->rate_x ;
		pl_rate_add_x( w ) ;
	}
}

/* crouching */
static void pl2a_sit_p00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		pl_atck_nml( w, 12 ) ;
		break ;
	case 1 :
		pl_atck_nml( w, 13 ) ;
		break ;
	case 2 :
		pl_atck_nml( w, 14 ) ;
		break ;
	}
}

static void pl2a_sit_p01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

static void pl2a_sit_k00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		pl_atck_nml( w, 15 ) ;
		break ;
	case 1 :
		pl_atck_nml( w, 16 ) ;
		break ;
	case 2 :
		pl_atck_nml( w, 17 ) ;
		break ;
	}
}

static void pl2a_sit_k01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

/****************************************************************/
/*			The attacks in the air								*/
/****************************************************************/
void pl2a_jatck_set( PLAYER_WORK *w )
{
	w->routine_3 = 3 ;
	if( !w->dir ){
		if( !w->atck_kind ){
			switch( w->atck_level ){
			case 0 :
				pl_atck_nml( w, 18 ) ;
				break ;
			case 1 :
				pl_atck_nml( w, 19 ) ;
				break ;
			case 2 :
				pl_atck_nml( w, 20 ) ;
				break ;
			}
		}
		else {
			switch( w->atck_level ){
			case 0 :
				pl_atck_nml( w, 21 ) ;
				break ;
			case 1 :
				pl_atck_nml( w, 22 ) ;
				break ;
			case 2 :
				pl_atck_nml( w, 23 ) ;
				break ;
			}
		}
	}
	else if( !w->atck_kind ){
		switch( w->atck_level ){
		case 0 :
			pl_atck_nml( w, 24 ) ;
			break ;
		case 1 :
			pl_atck_nml( w, 25 ) ;
			break ;
		case 2 :
			pl_atck_nml( w, 26 ) ;
			break ;
		}
	}
	else {
		switch( w->atck_level ){
		case 0 :
			pl_atck_nml( w, 27 ) ;
			break ;
		case 1 :
			pl_atck_nml( w, 28 ) ;
			break ;
		case 2 :
			pl_atck_nml( w, 29 ) ;
			break ;
		}
	}
}

/****************************************************************/
/*			The commands										*/
/****************************************************************/
void pl2a_special_ck( PLAYER_WORK *w )
{
	if( cmd_sp_button( w ) ) return ;
	if( cmd_sp_touma( w ) ) return ;
	if( cmd_sp_kiri( w ) ) return ;
	if( cmd_sp_iai_ck( w ) ) return ;
	if( cmd_sp_ranbu_ck( w ) ) return ;
	if( cmd_mizo_ck( w ) ) return ;
	if( cmd_touma_ck( w ) ) return ;
	if( cmd_chika_ck( w ) ) return ;
	if( cmd_atemi_ck( w ) ) return ;
	if( cmd_sake_ck( w ) ) return ;
	if( cmd_provoke_ck( w ) ) return ;
	if( cmd_gc2a_ck( w ) ) return ;
}

/* 2141236p, also out of the rush's end or the kick */
static int cmd_sp_kiri( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[5] ;

	if( cmd_21416p_check( w, cw ) == 1 && super_ck( w ) == 1 ){
		if( w->routine_0 == PL_FIGHT && w->routine_1 == 0 && w->routine_2 == 7 && w->routine_3 >= 5 && w->hit_flag == 1 && w->chr_dir != w->pl_chr_dir && w->pl_sp_kind == 1 ){
			pl_super_set( w ) ;
			w->pl_sp_kind = 5 ;
			w->chr_dir = w->pl_chr_dir ;
			w->pl_atck_flag = 1 ;
			combo_punch( w, cw ) ;
			return 1 ;
		}
		if( w->routine_0 == PL_FIGHT && w->routine_1 == 0 && w->routine_2 == 7 && w->hit_flag == 1 && w->pl_sp_kind == 2 ){
			pl_super_set( w ) ;
			w->pl_sp_kind = 5 ;
			w->chr_dir = w->pl_chr_dir ;
			w->pl_atck_flag = 1 ;
			combo_punch( w, cw ) ;
			return 1 ;
		}
		if( super_ok_ck( w ) == 1 ){
			pl_super_set( w ) ;
			w->pl_sp_kind = 5 ;
			w->chr_dir = w->pl_chr_dir ;
			w->pl_atck_flag = 1 ;
			combo_punch( w, cw ) ;
			return 1 ;
		}
	}
	return 0 ;
}

/* 641236p, level 3 */
static int cmd_sp_iai_ck( PLAYER_WORK *w )
{
	if( cmd_641236p_check( w, &w->com_w[6] ) == 1 && super3_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 6 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		w->atck_level = 2 ;
		pl_com_all_clr( w ) ;
		return 1 ;
	}
	return 0 ;
}

/* 236k at the chain's last blow: its kick end */
static int cmd_sp_touma( PLAYER_WORK *w )
{
	if( cmd_236k_check( w, &w->com_w[10] ) == 1 && w->routine_0 == PL_FIGHT && w->routine_1 == 0 && w->routine_2 == 8
	 && w->routine_3 == 5 && w->hit_flag == 1 && w->timer0 == 2 && w->timer1 == 9
	 && ( w->pl_sw_buff.trg & KEY_BUTTON ) == KEY_HK && w->pl_sp_kind == 7 ){
		w->routine_3 = 10 ;
		return 1 ;
	}
	return 0 ;
}

/* the chain's blows, one table of frames for each way it goes */
static const Uint8 chain0_tbl[11] = { 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 39 } ;
static const Uint8 chain1_tbl[11] = { 39, 40, 41, 42, 50, 51, 52, 53, 39, 39, 39 } ;
static const Uint8 chain2_tbl[11] = { 39, 40, 41, 42, 43, 44, 45, 54, 55, 56, 39 } ;

/* the chain's next button, pressed as a blow hits; the light kick turns it at the fourth and seventh */
static int cmd_sp_button( PLAYER_WORK *w )
{
	Uint16 sw0_tbl[10] = { 0, 0x100, 0x200, 0x400, 0x100, 0x200, 0x400, 0x100, 0x200, 0 } ;
	Uint16 sw1_tbl[10] = { 0, 0x100, 0x200, 0x400, 0x10, 0x20, 0x10, 0x40, 0, 0 } ;
	Uint16 sw2_tbl[10] = { 0, 0x100, 0x200, 0x400, 0x100, 0x200, 0x400, 0x10, 0x20, 0 } ;

	if( w->routine_0 != PL_FIGHT || w->routine_1 || w->routine_2 != 8 || w->routine_3 != 5 || !w->hit_flag || w->pl_sp_kind != 7 ) return 0 ;
	switch( w->timer0 ){
	case 0 :
		if( w->timer1 == 4 && ( w->pl_sw_buff.on & KEY_BUTTON ) == KEY_LK ){
			w->routine_3 = 4 ;
			w->timer0 = 1 ;
		}
		else if( w->timer1 == 7 && ( w->pl_sw_buff.on & KEY_BUTTON ) == KEY_LK ){
			w->routine_3 = 4 ;
			w->timer0 = 2 ;
		}
		else if( ( w->pl_sw_buff.on & KEY_BUTTON ) == sw0_tbl[w->timer1] && sw0_tbl[w->timer1] ) w->routine_3 = 4 ;
		break ;
	case 1 :
		if( ( w->pl_sw_buff.on & KEY_BUTTON ) == sw1_tbl[w->timer1] && sw1_tbl[w->timer1] ) w->routine_3 = 4 ;
		break ;
	case 2 :
		if( ( w->pl_sw_buff.on & KEY_BUTTON ) == sw2_tbl[w->timer1] && sw2_tbl[w->timer1] ) w->routine_3 = 4 ;
		break ;
	}
	return 0 ;
}

/* 632146k, level 3 */
static int cmd_sp_ranbu_ck( PLAYER_WORK *w )
{
	if( cmd_632146k_check( w, &w->com_w[7] ) == 1 && super3_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 7 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		w->atck_level = 2 ;
		pl_com_all_clr( w ) ;
		return 1 ;
	}
	return 0 ;
}

/* both kicks */
static int cmd_sake_ck( PLAYER_WORK *w )
{
	if( cmd_KKK_check( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		return 1 ;
	}
	return 0 ;
}

/* 236p, also out of the kick and the rush's end, and the chain's punch end */
static int cmd_touma_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[0] ;

	if( cmd_236p_check( w, cw ) != 1 ) return 0 ;
	if( w->routine_0 == PL_FIGHT && w->routine_1 == 0 && w->routine_2 == 7 && w->hit_flag == 1 && w->pl_sp_kind == 2 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 0 ;
		w->pl_atck_flag = 1 ;
		w->timer0 = 0 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	if( w->routine_0 == PL_FIGHT && w->routine_1 == 0 && w->routine_2 == 7 && w->routine_3 >= 5 && w->hit_flag == 1
	 && w->chr_dir != w->pl_chr_dir && w->pl_sp_kind == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 0 ;
		w->pl_atck_flag = 1 ;
		w->chr_dir = w->pl_chr_dir ;
		w->timer0 = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	if( w->routine_0 == PL_FIGHT && w->routine_1 == 0 && w->routine_2 == 8 && w->routine_3 == 5 && w->hit_flag == 1
	 && w->timer0 == 0 && w->timer1 == 9 && ( w->pl_sw_buff.trg & KEY_BUTTON ) == KEY_HP && w->pl_sp_kind == 7 ){
		w->routine_3 = 6 ;
		return 1 ;
	}
	else if( pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 0 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		w->timer0 = 0 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* 214p */
static int cmd_chika_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[1] ;

	if( cmd_214p_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 1 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* 623k */
static int cmd_mizo_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[2] ;

	if( cmd_623k_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 2 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* 41236k, also out of the rush's end */
static int cmd_atemi_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[3] ;

	if( cmd_41236k_check( w, cw ) == 1
	 && ( ( w->routine_0 == PL_FIGHT && w->routine_1 == 0 && w->routine_2 == 7 && w->routine_3 >= 5 && w->hit_flag == 1
	     && w->chr_dir != w->pl_chr_dir && w->pl_sp_kind == 1 )
	   || pl_sp_ok_ck( w ) == 1 ) ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 0 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the taunt */
static int cmd_provoke_ck( PLAYER_WORK *w )
{
	if( cmd_start_check( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 8 ;
		w->pl_atck_flag = 0 ;
		w->chr_dir = w->pl_chr_dir ;
		return 1 ;
	}
	return 0 ;
}

/* forward with the medium punch and kick */
int cmd_gc2a_ck( PLAYER_WORK *w )
{
	if( w->gc_attack_ok == 1 && cmd_gc_check( w ) == 1 && pl_sp_ok_ck3( w ) == 1 ){
		w->pl_sp_kind = 9 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		w->atck_level = 1 ;
		pl_gc_set( w ) ;
		return 1 ;
	}
	return 0 ;
}

/* 1 when a move may be cancelled */
int em2a_special_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 8 :
	case 4 :
		w->pl_atck_flag = 0 ;
	case 1 :
	case 0 :
	case 3 :
	case 2 :
		return 1 ;
		break ;
	case 5 :
		return em_super_ck( w ) ;
		break ;
	case 6 :
	case 7 :
		return em_super3_ck( w ) ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves and super combos					*/
/****************************************************************/
void pl2a_special( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl2a_sp0,
		pl2a_sp1,
		pl2a_sp2,
		pl2a_sp3,
		pl2a_sp4,
		pl2a_sp5,
		pl2a_sp6,
		pl2a_sp7,
		pl2a_sp8,
		pl2a_sp9,
	} ;

	tbl[w->pl_sp_kind]( w ) ;
}

/*==============================================================*/
/*			The slash, 236p										*/
/*==============================================================*/
static void pl2a_sp0( PLAYER_WORK *w )
{
	static void ( *pl2a_sp0_tbl[] )( PLAYER_WORK *w ) = {
		pl2a_sp00,
		pl2a_sp01,
	} ;

	pl2a_sp0_tbl[w->routine_3]( w ) ;
}

/* another frame and sound when it follows the rush */
static void pl2a_sp00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	if( !w->timer0 ){
		switch( w->atck_level ){
		case 2 :
			w->sit_grd_req = 1 ;
			CpSnd_pl_vo_Req( w, 25 ) ;
			break ;
		default :
			CpSnd_pl_vo_Req( w, 24 ) ;
			break ;
		}
		pl_char_set( w, 2, w->atck_level + 10 ) ;
	}
	else {
		CpSnd_pl_vo_Req( w, 25 ) ;
		pl_char_set( w, 2, w->atck_level + 20 ) ;
	}
}

static void pl2a_sp01( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		pl_to_normal( w ) ;
	}
	else if( w->cg_prm ){
		pls2a_set( w, 1, w->cg_prm - 1 ) ;
		w->cg_prm = 0 ;
	}
}

/*==============================================================*/
/*			The rush, 214p, kept up while the punch is held		*/
/*==============================================================*/
static void pl2a_sp1( PLAYER_WORK *w )
{
	static void ( *pl2a_sp1_tbl[] )( PLAYER_WORK *w ) = {
		pl2a_sp10,
		pl2a_sp11,
		pl2a_sp12,
		pl2a_sp13,
		pl2a_sp14,
		pl2a_sp15,
		pl2a_sp16,
		pl2a_sp17,
	} ;

	w->pl_oshi_prio = 1 ;
	pl2a_sp1_tbl[w->routine_3]( w ) ;
}

static void pl2a_sp10( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	w->rate_x = 0x60000 ;
	w->rate_gx = 0 ;
	if( !w->chr_dir ) w->rate_x = -w->rate_x ;
	switch( w->atck_level ){
	case 0 :
		w->timer0 = 10 ;
		w->timer1 = 60 ;
		break ;
	case 1 :
		w->timer0 = 20 ;
		w->timer1 = 90 ;
		break ;
	case 2 :
		w->timer0 = 30 ;
		w->timer1 = 120 ;
		break ;
	}
	pl_char_set( w, 2, 13 ) ;
}

static void pl2a_sp11( PLAYER_WORK *w )
{
	if( !w->cg_type ) pl_rate_add_x( w ) ;
	if( w->cg_prm ){
		w->cg_prm = 0 ;
		if( w->atck_level ){
			if( w->chr_dir ) w->xyz.x.l += 0x120000 ;
			else w->xyz.x.l -= 0x120000 ;
		}
	}
	if( -- w->timer0 == 0 || w->em_target_dist < 32 ) w->routine_3 ++ ;
	else if( !w->pl_enemy_flag && !( w->pl_sw_buff.new & KEY_PUNCH ) ) w->timer1 = 0 ;
	pl_char_move( w ) ;
}

/* held: on until the time is up; then near, the end; far, a slash */
static void pl2a_sp12( PLAYER_WORK *w )
{
	pl_rate_add_x( w ) ;
	if( w->timer1 ) w->timer1 -- ;
	if( !w->pl_enemy_flag ){
		if( !( w->pl_sw_buff.new & KEY_PUNCH ) || !w->timer1 ){
			if( w->em_target_dist > 32 ){
				w->routine_3 ++ ;
				w->rate_gx = -0x2000 ;
				if( !w->chr_dir ) w->rate_gx = -w->rate_gx ;
				pl_char_set( w, 2, w->atck_level + 14 ) ;
			}
			else {
				w->routine_3 = 5 ;
				w->rate_x = 0xa0000 ;
				w->pl_oshi_prio = 1 ;
				if( !w->chr_dir ) w->rate_x = -w->rate_x ;
				pl_char_set( w, 2, w->atck_level + 17 ) ;
			}
		}
		else pl_char_move( w ) ;
	}
	else {
		if( w->em_target_dist > 32 ){
			w->routine_3 ++ ;
			w->rate_gx = -0x2000 ;
			if( !w->chr_dir ) w->rate_gx = -w->rate_gx ;
			pl_char_set( w, 2, w->atck_level + 14 ) ;
		}
		else {
			w->routine_3 = 5 ;
			w->rate_x = 0xa0000 ;
			if( !w->chr_dir ) w->rate_x = -w->rate_x ;
			pl_char_set( w, 2, w->atck_level + 17 ) ;
		}
	}
}

static void pl2a_sp13( PLAYER_WORK *w )
{
	pl_rate_add_x( w ) ;
	pl_char_move( w ) ;
	if( w->cg_type ) w->routine_3 ++ ;
	if( w->cg_prm ){
		pls2a_set( w, 1, w->cg_prm - 1 ) ;
		w->cg_prm = 0 ;
	}
}

static void pl2a_sp14( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}

static void pl2a_sp15( PLAYER_WORK *w )
{
	pl_rate_add_x( w ) ;
	pl_char_move( w ) ;
	if( w->cg_prm ){
		pls2a_set( w, 1, w->cg_prm - 1 ) ;
		w->cg_prm = 0 ;
	}
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->rate_x = 0xb0000 ;
		w->rate_gx = -0x8000 ;
		pl_rune_sd( w ) ;
	}
}

static void pl2a_sp16( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_dir_x( w ) ;
	if( w->rate_x < 0 ){
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
	}
	if( !w->cg_type ) w->routine_3 ++ ;
}

static void pl2a_sp17( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->chr_dir = w->pl_chr_dir ;
		pl_to_normal( w ) ;
	}
}

/*==============================================================*/
/*			The kick, 623k										*/
/*==============================================================*/
static void pl2a_sp2( PLAYER_WORK *w )
{
	static void ( *pl2a_sp2_tbl[] )( PLAYER_WORK *w ) = {
		pl2a_sp20,
		pl_suki_move,
	} ;

	pl2a_sp2_tbl[w->routine_3]( w ) ;
}

static void pl2a_sp20( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 7 ) ;
}

/*==============================================================*/
/*			The counter, 41236k: an attack caught, a throw		*/
/*==============================================================*/
static void pl2a_sp3( PLAYER_WORK *w )
{
	static void ( *pl2a_sp3_tbl[] )( PLAYER_WORK *w ) = {
		pl2a_sp30,
		pl2a_sp31,
		pl2a_sp32,
		pl2a_sp33,
		pl2a_sp34,
		pl2a_sp35,
	} ;

	pl2a_sp3_tbl[w->routine_3]( w ) ;
}

static void pl2a_sp30( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, 23 ) ;
}

static void pl2a_sp31( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}

/* an attack caught */
static void pl2a_sp32( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	ok_catch( w ) ;
	pl_catch_sd( w ) ;
	pl_char_set( w, 2, 24 ) ;
	ef_pgcancel_set( w, -50, 64 ) ;
}

static void pl2a_sp33( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		catch_hosei0( w ) ;
	}
}

static void pl2a_sp34( PLAYER_WORK *w )
{
	static Sint32 pl2a_sp34_tbl[] = { 0, 0x80000, 0x100000, 0x200000 } ;
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	w->rate_x = pl2a_sp34_tbl[w->cg_prm] ;
	w->cg_prm = 0 ;
	if( w->chr_dir ) w->rate_x = -w->rate_x ;
	pl_rate_add_x( w ) ;
	catch_hosei0( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		catch_out( w, 49 ) ;
		em->hs_timer = 0 ;
		em->hs_timer2 = 0 ;
	}
}

static void pl2a_sp35( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->chr_dir = w->pl_chr_dir ;
		em->tobi_cnt = 0 ;
		em->catch_out_flag = 0 ;
		pl_to_normal( w ) ;
	}
}

/*==============================================================*/
/*			The step, both kicks, then forward or back			*/
/*==============================================================*/
static void pl2a_sp4( PLAYER_WORK *w )
{
	static void ( *pl2a_sp4_tbl[] )( PLAYER_WORK *w ) = {
		pl2a_sp40,
		pl2a_sp41,
		pl2a_sp42,
		pl2a_sp43,
		pl2a_sp44,
		pl2a_sp45,
		pl_suki_move,
	} ;

	w->pl_oshi_prio = 1 ;
	pl2a_sp4_tbl[w->routine_3]( w ) ;
}

static void pl2a_sp40( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->yusen_flag = -1 ;
	pl_char_set( w, 2, 3 ) ;
}

/* a kick pressed with forward runs, with back hops back; the computer's pick is in em_r_buff2 */
static void pl2a_sp41( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else if( !w->pl_enemy_flag ){
		if( !( w->pl_sw_buff.on & KEY_KICK ) ) return ;
		if( ( w->pl_sp_buff.new & KEY_FORWARD ) == KEY_FORWARD ){
			w->routine_3 ++ ;
			w->rate_x = 0x60000 ;
			w->rate_gx = 0 ;
			w->timer0 = 30 ;
			if( !w->chr_dir ) w->rate_x = -w->rate_x ;
			pl_char_set( w, 2, 4 ) ;
			ef_zanzo_set( w, 6 ) ;
		}
		else if( ( w->pl_sp_buff.new & KEY_BACK ) == KEY_BACK ){
			w->routine_3 = 4 ;
			w->rate_x = -0x48000 ;
			w->rate_gx = 0x1000 ;
			w->rate_y = 0x68000 ;
			w->rate_gy = -0x8000 ;
			if( !w->chr_dir ){
				w->rate_x = -w->rate_x ;
				w->rate_gx = -w->rate_gx ;
			}
			pl_char_set( w, 2, 6 ) ;
			ef_zanzo_set( w, 6 ) ;
		}
	}
	else {
		switch( w->em_r_buff2 & 15 ){
		case 1 :
			w->routine_3 ++ ;
			w->rate_x = 0x60000 ;
			w->rate_gx = 0 ;
			w->timer0 = 30 ;
			if( !w->chr_dir ) w->rate_x = -w->rate_x ;
			pl_char_set( w, 2, 4 ) ;
			ef_zanzo_set( w, 6 ) ;
			break ;
		case 2 :
			w->routine_3 = 4 ;
			w->rate_x = -0x48000 ;
			w->rate_gx = 0x1000 ;
			w->rate_y = 0x68000 ;
			w->rate_gy = -0x8000 ;
			if( !w->chr_dir ){
				w->rate_x = -w->rate_x ;
				w->rate_gx = -w->rate_gx ;
			}
			pl_char_set( w, 2, 6 ) ;
			ef_zanzo_set( w, 6 ) ;
			break ;
		}
	}
}

/* the run, on while forward is held */
static void pl2a_sp42( PLAYER_WORK *w )
{
	if( w->timer0 ) w->timer0 -- ;
	if( !w->cg_type ) pl_rate_add_x( w ) ;
	pl_char_move( w ) ;
	if( ( w->pl_enemy_flag || ( w->pl_sp_buff.new & KEY_LEVER ) != KEY_FORWARD ) && !w->timer0 ){
		w->routine_3 ++ ;
		w->rate_gx = -0x6000 ;
		if( !w->chr_dir ) w->rate_gx = -w->rate_gx ;
		pl_char_set( w, 2, 5 ) ;
	}
}

static void pl2a_sp43( PLAYER_WORK *w )
{
	pl_rate_add_x( w ) ;
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}

/* the hop back */
static void pl2a_sp44( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
	}
}

static void pl2a_sp45( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 0, 17 ) ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
	else {
		pl_char_move( w ) ;
		if( pl_atck_ck( w ) == 1 ) pl_jatck_set( w ) ;
	}
}

/*==============================================================*/
/*			The rushing super combo, 2141236p: a grab, a dash		*/
/*			through and a cut									*/
/*==============================================================*/
static void pl2a_sp5( PLAYER_WORK *w )
{
	static void ( *pl2a_sp5_tbl[] )( PLAYER_WORK *w ) = {
		pl2a_sp50,
		pl2a_sp51,
		pl2a_sp52,
		pl2a_sp53,
		pl2a_sp54,
		pl2a_sp55,
		pl2a_sp56,
		pl2a_sp57,
		pl2a_sp58,
	} ;

	w->pl_oshi_prio = 1 ;
	pl2a_sp5_tbl[w->routine_3]( w ) ;
}

static void pl2a_sp50( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	combo_calc( w ) ;
	pl_char_set( w, 2, 25 ) ;
}

static void pl2a_sp51( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 40, 29 ) ;
	}
	pl_char_move( w ) ;
}

static void pl2a_sp52( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
}

static void pl2a_sp53( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->timer0 = 16 ;
		w->hit_flag = 0 ;
		w->rate_x = 0x40000 ;
		w->rate_gx = 0x8000 ;
		if( !w->chr_dir ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
		pls2a_set( w, 1, 6 ) ;
	}
	if( w->cg_type ) w->cg_type = 0 ;
}

/* the grab: the opponent held in front; missed, the end */
static void pl2a_sp54( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_rate_add_x( w ) ;
	pl_char_move( w ) ;
	if( w->hit_flag == 1 ){
		w->routine_3 ++ ;
		ok_catch( w ) ;
		w->timer0 = 40 ;
		w->rate_x = 0x10000 ;
		w->rate_gx = 0 ;
		if( !w->chr_dir ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
		em->jump_flag = 0 ;
		em->down_flag = 0 ;
		em->pl_stand_flag = 0 ;
		pls2a_set( w, 1, 5 ) ;
		pl_char_set( w, 2, w->atck_level + 28 ) ;
		catch_hosei1( w ) ;
		em->xyz.x.w.h = w->xyz.x.w.h ;
		em->xyz.y.w.h = w->xyz.y.w.h = w->land_pos ;
	}
	else if( -- w->timer0 == 0 ){
		w->routine_3 = 7 ;
		w->rate_gx = -0x10000 ;
		if( !w->chr_dir ) w->rate_gx = -w->rate_gx ;
		pl_char_set( w, 2, w->atck_level + 34 ) ;
	}
}

static void pl2a_sp55( PLAYER_WORK *w )
{
	pl_rate_add_x( w ) ;
	pl_char_move( w ) ;
	if( -- w->timer0 == 0 ){
		w->routine_3 ++ ;
		w->timer0 = 4 ;
		w->rate_x = 0x120000 ;
		w->rate_gx = 0 ;
		CpSnd_pl_vo_Req( w, 45 ) ;
		if( !w->chr_dir ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
		pl_char_set( w, 2, w->atck_level + 31 ) ;
	}
}

static void pl2a_sp56( PLAYER_WORK *w )
{
	if( w->kabe_flag ) w->rate_x = w->rate_gx = 0 ;
	pl_rate_add_x( w ) ;
	pl_char_move( w ) ;
	if( -- w->timer0 == 0 ){
		w->routine_3 ++ ;
		w->rate_x = 0x90000 ;
		w->rate_gx = -0x8000 ;
		if( !w->chr_dir ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
	}
}

static void pl2a_sp57( PLAYER_WORK *w )
{
	if( w->kabe_flag ) w->rate_x = w->rate_gx = 0 ;
	pl_char_move( w ) ;
	if( w->cg_prm ) pl_rate_add_x( w ) ;
	else w->routine_3 ++ ;
}

static void pl2a_sp58( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->chr_dir = w->pl_chr_dir ;
		pl_to_normal( w ) ;
	}
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->dm_chr_dir_fix = 1 ;
		catch_out( w, w->atck_level + 73 ) ;
		pls2a_set( w, 3, 0 ) ;
	}
}

/*==============================================================*/
/*			The level 3 cut, 641236p: a grab, the screen dark	*/
/*			and then white, one cut								*/
/*==============================================================*/
static void pl2a_sp6( PLAYER_WORK *w )
{
	static void ( *pl2a_sp6_tbl[] )( PLAYER_WORK *w ) = {
		pl2a_sp60,
		pl2a_sp61,
		pl2a_sp62,
		pl2a_sp63,
		pl2a_sp64,
		pl2a_sp65,
		pl2a_sp66,
	} ;

	pl2a_sp6_tbl[w->routine_3]( w ) ;
}

static void pl2a_sp60( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_level = 2 ;
	combo_calc( w ) ;
	pl_char_set( w, 2, 57 ) ;
}

static void pl2a_sp61( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 40, 29 ) ;
	}
	pl_char_move( w ) ;
}

static void pl2a_sp62( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		w->hit_flag = 0 ;
		super_time_set( w ) ;
		pls2a_set( w, 1, 4 ) ;
	}
}

/* caught: the screen goes dark and the song quiet; another frame when the cut will win */
static void pl2a_sp63( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

#ifndef CVS2_REV2
	pl_char_move( w ) ;
#endif
	if( w->cg_prm && w->hit_flag == 1 ){
		w->routine_3 ++ ;
		ok_catch( w ) ;
		hibiki_mp_on0() ;
		sdStrVolumeSetN( 0 ) ;
		pls2a_set( w, 0, 0 ) ;
		if( dm_die_ck( w, 69 ) ){
			w->timer1 = 1 ;
			pl_char_set( w, 2, 60 ) ;
		}
		else {
			w->timer1 = 0 ;
			pl_char_set( w, 2, 58 ) ;
		}
		em->jump_flag = 0 ;
		em->down_flag = 0 ;
		em->pl_stand_flag = 0 ;
		catch_hosei0( w ) ;
	}
	else {
#ifdef CVS2_REV2
		pl_char_move( w ) ;
		if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
#else
		if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
		if( w->cg_prm ){
			pls2a_set( w, 1, 4 ) ;
			w->cg_prm = 0 ;
		}
#endif
	}
}

static void pl2a_sp64( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		hibiki_mp_on1() ;
		w->elem_disp = em->elem_disp = 5 ;
		w->timer0 = 72 ;
	}
}

static void pl2a_sp65( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	if( -- w->timer0 == 0 ){
		w->routine_3 ++ ;
		w->elem_disp = w->vs_player->elem_disp = 0 ;
		if( w->timer1 ) pl_char_set( w, 2, 61 ) ;
		else pl_char_set( w, 2, 59 ) ;
		s3l_fade_in_set( 30 ) ;
		hibiki_mp_off( em ) ;
	}
}

/* the cut: a beaten opponent leaves the fight on its own end */
static void pl2a_sp66( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	if( w->cg_prm ) w->cg_prm = 0 ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		catch_out( w, 69 ) ;
		pls2a_set( w, 3, 0 ) ;
		if( pl_finishes( em ) ){
			w->routine_0 = PL_FIGHT ;
			w->routine_1 = 4 ;
			w->routine_2 = 2 ;
			w->routine_3 = 5 ;
			w->timer0 = 120 ;
		}
	}
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}

/*==============================================================*/
/*			The level 3 chain, 632146k: a dash, then blows by	*/
/*			button												*/
/*==============================================================*/
static void pl2a_sp7( PLAYER_WORK *w )
{
	static void ( *pl2a_sp7_tbl[] )( PLAYER_WORK *w ) = {
		pl2a_sp70,
		pl2a_sp71,
		pl2a_sp72,
		pl2a_sp73,
		pl2a_sp74,
		pl2a_sp75,
		pl2a_sp76,
		pl2a_sp77,
		pl2a_sp78,
		pl2a_sp79,
		pl2a_sp7a,
		pl2a_sp7b,
	} ;

	pl2a_sp7_tbl[w->routine_3]( w ) ;
}

static void pl2a_sp70( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_level = 2 ;
	combo_calc( w ) ;
	pl_char_set( w, 2, 38 ) ;
}

static void pl2a_sp71( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 32, 52 ) ;
	}
	pl_char_move( w ) ;
}

static void pl2a_sp72( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
		w->rate_x = 0x80000 ;
		w->rate_gx = 0 ;
		if( !w->chr_dir ) w->rate_x = -w->rate_x ;
		w->timer0 = 72 ;
	}
}

/* the dash, until near; the computer picks the way the chain goes */
static void pl2a_sp73( PLAYER_WORK *w )
{
	pl_rate_add_x( w ) ;
	pl_char_move( w ) ;
	if( -- w->timer0 == 0 || w->em_target_dist < 32 ){
		w->routine_3 ++ ;
		if( w->pl_enemy_flag ) w->timer0 = w->em_r_buff2 & 15 ;
		else w->timer0 = 0 ;
		w->timer1 = 0 ;
		w->rate_x = 0x10000 ;
		w->rate_gx = 0 ;
		if( !w->chr_dir ) w->rate_x = -w->rate_x ;
	}
}

/* the next blow */
static void pl2a_sp74( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->hit_flag = 0 ;
	switch( w->timer0 ){
	case 0 :
		pl_char_set( w, 2, chain0_tbl[w->timer1] ) ;
		break ;
	case 1 :
		pl_char_set( w, 2, chain1_tbl[w->timer1] ) ;
		break ;
	case 2 :
		pl_char_set( w, 2, chain2_tbl[w->timer1] ) ;
		break ;
	}
	w->timer1 ++ ;
}

/* the blow; the computer goes on as it hits */
static void pl2a_sp75( PLAYER_WORK *w )
{
	pl_rate_add_x( w ) ;
	pl_char_move( w ) ;
	if( w->pl_enemy_flag && w->hit_flag ){
		if( w->timer0 == 0 && w->timer1 == 9 ){
			w->routine_3 = 6 ;
			return ;
		}
		if( w->timer0 == 2 && w->timer1 == 9 ){
			w->routine_3 = 10 ;
			return ;
		}
		switch( w->timer0 ){
		case 0 :
			if( chain0_tbl[w->timer1] != 39 ) w->routine_3 = 4 ;
			break ;
		case 1 :
			if( chain1_tbl[w->timer1] != 39 ) w->routine_3 = 4 ;
			break ;
		case 2 :
			if( chain2_tbl[w->timer1] != 39 ) w->routine_3 = 4 ;
			break ;
		}
	}
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}

/* the punch end */
static void pl2a_sp76( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_x = 0xa0000 ;
	w->rate_gx = 0 ;
	if( !w->chr_dir ) w->rate_x = -w->rate_x ;
	pl_char_set( w, 2, 49 ) ;
}

static void pl2a_sp77( PLAYER_WORK *w )
{
	pl_rate_add_x( w ) ;
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->rate_x = 0xb0000 ;
		w->rate_gx = -0x8000 ;
		pl_rune_sd( w ) ;
	}
}

static void pl2a_sp78( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_dir_x( w ) ;
	if( w->rate_x < 0 ){
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
	}
	if( !w->cg_type ) w->routine_3 ++ ;
}

static void pl2a_sp79( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->chr_dir = w->pl_chr_dir ;
		pl_to_normal( w ) ;
	}
}

/* the kick end */
static void pl2a_sp7a( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, 56 ) ;
}

static void pl2a_sp7b( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl2a_sp8( PLAYER_WORK *w )
{
	static void ( *pl2a_sp8_tbl[] )( PLAYER_WORK *w ) = {
		pl2a_sp80,
		pl_suki_move,
	} ;

	pl2a_sp8_tbl[w->routine_3]( w ) ;
}

static void pl2a_sp80( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	w->pl_stand_flag = 0 ;
	provoke_gauge_up( w ) ;
	pl_char_set( w, 2, 0 ) ;
}

/*==============================================================*/
/*			Forward with the medium punch and kick				*/
/*==============================================================*/
static void pl2a_sp9( PLAYER_WORK *w )
{
	static void ( *pl2a_sp9_tbl[] )( PLAYER_WORK *w ) = {
		pl2a_sp90,
		pl_suki_move,
	} ;

	pl2a_sp9_tbl[w->routine_3]( w ) ;
}

static void pl2a_sp90( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, 62 ) ;
}

/****************************************************************/
/*			The throws											*/
/****************************************************************/
void pl2a_nage( PLAYER_WORK *w )
{
	static void ( *pl2a_nage_tbl[] )( PLAYER_WORK *w ) = {
		pl2a_nage0,
		pl2a_nage1,
		pl2a_nage2,
	} ;

	pl2a_nage_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl2a_nage0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( !w->nage_status ){
		w->chr_dir ^= 1 ;
		pl_char_set( w, 2, 1 ) ;
	}
	else pl_char_set( w, 2, 2 ) ;
}

static void pl2a_nage1( PLAYER_WORK *w )
{
	static Sint32 pl2a_nage1_tbl[] = { 0, 0x80000, 0x100000, 0x200000 } ;
	PLAYER_WORK *em = w->vs_player ;

	if( w->cg_type ){
		w->routine_3 ++ ;
		if( !w->nage_status ) catch_out( w, 44 ) ;
		else {
			catch_out( w, 45 ) ;
#ifdef CVS2_REV2
			Vib_req( em->pl_id, 3 ) ;
#endif
			dm_cnt_calc( w, em ) ;
			em->catch_out_flag = 0 ;
		}
	}
	else {
		pl_char_move( w ) ;
		if( w->cg_prm == 119 ){
			w->cg_prm = 0 ;
			ef_phit_set( w, -36, 50 ) ;
			pl_kick0_sd( em ) ;
		}
		w->rate_x = pl2a_nage1_tbl[w->cg_prm] ;
		w->cg_prm = 0 ;
		if( w->chr_dir ) w->rate_x = -w->rate_x ;
		pl_rate_add_x( w ) ;
	}
}

static void pl2a_nage2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		if( !w->nage_status ) w->chr_dir ^= 1 ;
		pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}
