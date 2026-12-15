/* God Rugal (character 46): his win poses, entrance, normal attacks, special moves, super combos and
   throws, each a run of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"
#include "pl2e_def.h"

static void pl2e_win0( PLAYER_WORK *w ) ;
static void pl2e_win1( PLAYER_WORK *w ) ;
static void pl2e_win2( PLAYER_WORK *w ) ;
static void pl2e_win3( PLAYER_WORK *w ) ;
static void pl2e_appear0( PLAYER_WORK *w ) ;
static void pl2e_appear1( PLAYER_WORK *w ) ;
static void pl2e_appear2( PLAYER_WORK *w ) ;
static void pl2e_cpu_appear3( PLAYER_WORK *w ) ;
static void pl2e_cpu_appear4( PLAYER_WORK *w ) ;
static void pl2e_cpu_appear5( PLAYER_WORK *w ) ;
static void pl2e_nml_p00( PLAYER_WORK *w ) ;
static void pl2e_nml_k00( PLAYER_WORK *w ) ;
static void pl2e_sit_p00( PLAYER_WORK *w ) ;
static void pl2e_sit_k00( PLAYER_WORK *w ) ;
static int cmd_ashura_f_ck( PLAYER_WORK *w ) ;
static int cmd_ashura_ff_ck( PLAYER_WORK *w ) ;
static int cmd_ashura_b_ck( PLAYER_WORK *w ) ;
static int cmd_ashura_bf_ck( PLAYER_WORK *w ) ;
int cmd_gc2e_ck( PLAYER_WORK *w ) ;
static int cmd_syungoku_ck( PLAYER_WORK *w ) ;
static int cmd_gouki_ck( PLAYER_WORK *w ) ;
static int cmd_kwave_ck( PLAYER_WORK *w ) ;
static int cmd_jheaven_ck( PLAYER_WORK *w ) ;
static int cmd_gigpress_ck( PLAYER_WORK *w ) ;
static int cmd_jcut_ck( PLAYER_WORK *w ) ;
static int cmd_darkb_ck( PLAYER_WORK *w ) ;
static int cmd_excut_ck( PLAYER_WORK *w ) ;
static int cmd_jdsmash_ck( PLAYER_WORK *w ) ;
static int cmd_gpress_ck( PLAYER_WORK *w ) ;
static int cmd_reppu_ck( PLAYER_WORK *w ) ;
static int cmd_provoke_ck( PLAYER_WORK *w ) ;
static void pl2e_sp0( PLAYER_WORK *w ) ;
static void pl2e_sp00( PLAYER_WORK *w ) ;
static void pl2e_sp01( PLAYER_WORK *w ) ;
static void pl2e_sp1( PLAYER_WORK *w ) ;
static void pl2e_sp10( PLAYER_WORK *w ) ;
static void pl2e_sp11( PLAYER_WORK *w ) ;
static void pl2e_sp12( PLAYER_WORK *w ) ;
static void pl2e_sp13( PLAYER_WORK *w ) ;
static void pl2e_sp2( PLAYER_WORK *w ) ;
static void pl2e_sp20( PLAYER_WORK *w ) ;
static void pl2e_sp21( PLAYER_WORK *w ) ;
static void pl2e_sp22( PLAYER_WORK *w ) ;
static void pl2e_sp3( PLAYER_WORK *w ) ;
static void pl2e_sp30( PLAYER_WORK *w ) ;
static void pl2e_sp31( PLAYER_WORK *w ) ;
static void pl2e_sp32( PLAYER_WORK *w ) ;
#ifdef CVS2_REV2
static void pl2e_sp34( PLAYER_WORK *w ) ;
#endif
static void pl2e_sp4( PLAYER_WORK *w ) ;
static void pl2e_sp40( PLAYER_WORK *w ) ;
static void pl2e_sp41( PLAYER_WORK *w ) ;
static void pl2e_sp42( PLAYER_WORK *w ) ;
static void pl2e_sp45( PLAYER_WORK *w ) ;
static void pl2e_sp46( PLAYER_WORK *w ) ;
static void pl2e_sp5( PLAYER_WORK *w ) ;
static void pl2e_sp50( PLAYER_WORK *w ) ;
static void pl2e_sp51( PLAYER_WORK *w ) ;
static void pl2e_sp52( PLAYER_WORK *w ) ;
static void pl2e_sp53( PLAYER_WORK *w ) ;
static void pl2e_sp6( PLAYER_WORK *w ) ;
static void pl2e_sp60( PLAYER_WORK *w ) ;
static void pl2e_sp61( PLAYER_WORK *w ) ;
static void pl2e_sp62( PLAYER_WORK *w ) ;
static void pl2e_sp7( PLAYER_WORK *w ) ;
static void pl2e_sp70( PLAYER_WORK *w ) ;
static void pl2e_sp71( PLAYER_WORK *w ) ;
static void pl2e_sp72( PLAYER_WORK *w ) ;
static void pl2e_sp73( PLAYER_WORK *w ) ;
static void pl2e_sp74( PLAYER_WORK *w ) ;
static void pl2e_sp77( PLAYER_WORK *w ) ;
static void pl2e_sp78( PLAYER_WORK *w ) ;
static void pl2e_sp79( PLAYER_WORK *w ) ;
static void pl2e_sp7a( PLAYER_WORK *w ) ;
static void pl2e_sp7b( PLAYER_WORK *w ) ;
static void pl2e_sp8( PLAYER_WORK *w ) ;
static void pl2e_sp80( PLAYER_WORK *w ) ;
static void pl2e_sp81( PLAYER_WORK *w ) ;
static void pl2e_sp82( PLAYER_WORK *w ) ;
static void pl2e_sp84( PLAYER_WORK *w ) ;
static void pl2e_sp9( PLAYER_WORK *w ) ;
static void pl2e_sp90( PLAYER_WORK *w ) ;
static void pl2e_sp91( PLAYER_WORK *w ) ;
static void pl2e_sp92( PLAYER_WORK *w ) ;
static void pl2e_sp93( PLAYER_WORK *w ) ;
static void pl2e_sp94( PLAYER_WORK *w ) ;
static void pl2e_sp95( PLAYER_WORK *w ) ;
static void pl2e_sp97( PLAYER_WORK *w ) ;
static void pl2e_spa( PLAYER_WORK *w ) ;
static void pl2e_spa0( PLAYER_WORK *w ) ;
static void pl2e_spb( PLAYER_WORK *w ) ;
static void pl2e_spb0( PLAYER_WORK *w ) ;
static void pl2e_spb1( PLAYER_WORK *w ) ;
static void pl2e_spb2( PLAYER_WORK *w ) ;
static void pl2e_spc( PLAYER_WORK *w ) ;
static void pl2e_spc0( PLAYER_WORK *w ) ;
static void pl2e_spc1( PLAYER_WORK *w ) ;
static void pl2e_spc2( PLAYER_WORK *w ) ;
static void pl2e_spc3( PLAYER_WORK *w ) ;
static void pl2e_spc3_ok( PLAYER_WORK *w ) ;
static void pl2e_spc3_ng( PLAYER_WORK *w ) ;
static void pl2e_spc4( PLAYER_WORK *w ) ;
static void pl2e_spc5( PLAYER_WORK *w ) ;
static void pl2e_spc7( PLAYER_WORK *w ) ;
static void pl2e_spd( PLAYER_WORK *w ) ;
static void pl2e_spd0( PLAYER_WORK *w ) ;
static void pl2e_spd1( PLAYER_WORK *w ) ;
static void pl2e_spd2( PLAYER_WORK *w ) ;
static void pl2e_spd3( PLAYER_WORK *w ) ;
static void pl2e_spd5( PLAYER_WORK *w ) ;
static void pl2e_spd6( PLAYER_WORK *w ) ;
static void pl2e_spe( PLAYER_WORK *w ) ;
static void pl2e_spe0( PLAYER_WORK *w ) ;
static void pl2e_spe1( PLAYER_WORK *w ) ;
static void pl2e_spe2( PLAYER_WORK *w ) ;
static void pl2e_nage0( PLAYER_WORK *w ) ;
static void pl2e_nage1( PLAYER_WORK *w ) ;
static void pl2e_nage2( PLAYER_WORK *w ) ;
static void pl2e_jnage0( PLAYER_WORK *w ) ;
static void pl2e_jnage1( PLAYER_WORK *w ) ;


/****************************************************************/
/*			His effects											*/
/****************************************************************/
void pl2e_init( PLAYER_WORK *w )
{
	PL2E_LOCAL *lw = PL2E_LW( w ) ;
	PLAYER_WORK *em = w->vs_player ;

	w->blade_use = 1 ;
	lw->em_team_no = em->team_no ;
	efct2e_set( w ) ;
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl2e_win( PLAYER_WORK *w )
{
	static void ( *pl2e_win_tbl[] )( PLAYER_WORK *w ) = {
		pl2e_win0,
		pl2e_win1,
		pl2e_win2,
		pl2e_win3,
	} ;

	pl2e_win_tbl[w->routine_3]( w ) ;
}

static void pl2e_win0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
}

static void pl2e_win1( PLAYER_WORK *w )
{
	if( !Sys->slow_timer0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* the pose: a short one (44), or a long one (47, for 108 frames), by the match */
static void pl2e_win2( PLAYER_WORK *w )
{
	PL2E_LOCAL *lw = PL2E_LW( w ) ;
	PLAYER_WORK *em = w->vs_player ;
	Sint8 flag ;

	w->routine_3 ++ ;
	flag = Sys->final_round_flag ;
	if( flag == 0 ){
#ifdef TARGET_DC
		if( Sys->cs_mode_flag != HOME_SURVIVAL || surv_team ){
			if( Sys->battle_type == BATTLE_SINGLE ){
				if( w->round_win_cnt == Sys->round_mode ) flag = 1 ;
			}
			else if( em->team_no == lw->em_team_no ) flag = 1 ;
		}
		else flag = 1 ;
#else
		if( Sys->battle_type == BATTLE_SINGLE ){
			if( w->round_win_cnt == Sys->round_mode ) flag = 1 ;
		}
		else if( em->team_no == lw->em_team_no ) flag = 1 ;
#endif
	}
	if( flag ){
		w->timer0 = 0 ;
		pl_char_set( w, 0, 44 ) ;
	}
	else {
		w->timer0 = 108 ;
		pl_char_set( w, 0, 47 ) ;
	}
}

static void pl2e_win3( PLAYER_WORK *w )
{
	if( w->timer0 == 0 ) score_wait_wait( w ) ;
	else {
		w->timer0 -- ;
		pl_char_move( w ) ;
	}
}

/****************************************************************/
/*			The entrance										*/
/****************************************************************/
void pl2e_appear( PLAYER_WORK *w )
{
	static void ( *pl2e_appear_tbl[] )( PLAYER_WORK *w ) = {
		pl2e_appear0,
		pl2e_appear1,
		pl2e_appear2,
		pl2e_cpu_appear3,
		pl2e_cpu_appear4,
		pl2e_cpu_appear5,
	} ;

	pl2e_appear_tbl[w->routine_3]( w ) ;
}

static void pl2e_appear0( PLAYER_WORK *w )
{
	if( w->pl_id == Sys->win_player ){
		pl_to_normal( w ) ;
		return ;
	}
	w->routine_3 ++ ;
	if( w->pl_enemy_flag == 0 ) pl_char_set( w, 0, 36 ) ;
	else {
		w->routine_3 = 3 ;
		pl_char_set( w, 0, 80 ) ;
	}
}

static void pl2e_appear1( PLAYER_WORK *w )
{
	if( Sys->wait_appear_flag ) return ;
	w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl2e_appear2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_0 = PL_FIGHT ;
		w->routine_1 = 0 ;
		w->routine_2 = 0 ;
		w->routine_3 = 0 ;
		w->pl_appear_end = 0 ;
		pl_char_set( w, 0, 0 ) ;
	}
	else pl_char_move( w ) ;
}

/* the computer's: held a while, then as the player's */
static void pl2e_cpu_appear3( PLAYER_WORK *w )
{
	if( !Sys->wait_appear_flag ){
		w->routine_3 ++ ;
		w->timer0 = 30 ;
	}
	pl_char_move( w ) ;
}

static void pl2e_cpu_appear4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( -- w->timer0 <= 0 ){
		w->routine_3 = 2 ;
		pl_char_set( w, 0, 81 ) ;
	}
}

static void pl2e_cpu_appear5( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_0 = PL_FIGHT ;
		w->routine_1 = 0 ;
		w->routine_2 = 0 ;
		w->routine_3 = 0 ;
		w->pl_appear_end = 0 ;
		pl_char_set( w, 0, 0 ) ;
	}
	else pl_char_move( w ) ;
}

/****************************************************************/
/*			The normal attacks									*/
/****************************************************************/
void pl2e_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl2e_nml_p00,
		pl_atck_move,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl2e_nml_k00,
		pl_atck_move,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl2e_sit_p00,
		pl_atck_move,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl2e_sit_k00,
		pl_atck_move,
	} ;

	if( w->atck_status == 0 ){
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

/* the punches, near and far */
static void pl2e_nml_p00( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_target_dist < 32 ) no = 0 ;
		else no = 1 ;
		break ;
	case 1 :
		if( w->em_target_dist < 44 ) no = 2 ;
		else no = 3 ;
		break ;
	case 2 :
		if( w->em_target_dist < 58 ) no = 4 ;
		else no = 5 ;
		break ;
	}
	pl_atck_nml( w, no ) ;
}

/* the kicks, near and far */
static void pl2e_nml_k00( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_target_dist < 48 ) no = 6 ;
		else no = 7 ;
		break ;
	case 1 :
		if( w->em_target_dist < 48 ) no = 8 ;
		else no = 9 ;
		break ;
	case 2 :
		if( w->em_target_dist < 46 ) no = 10 ;
		else no = 11 ;
		break ;
	}
	pl_atck_nml( w, no ) ;
}

static void pl2e_sit_p00( PLAYER_WORK *w )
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

static void pl2e_sit_k00( PLAYER_WORK *w )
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

/* in the air */
void pl2e_jatck_set( PLAYER_WORK *w )
{
	w->routine_3 = 3 ;
	if( w->dir == 0 ){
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
	else {
		if( !w->atck_kind ){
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
}

/****************************************************************/
/*			The commands										*/
/****************************************************************/
void pl2e_special_ck( PLAYER_WORK *w )
{
	if( cmd_syungoku_ck( w ) ) return ;
	if( cmd_gouki_ck( w ) ) return ;
	if( cmd_kwave_ck( w ) ) return ;
	if( cmd_gigpress_ck( w ) ) return ;
	if( cmd_jheaven_ck( w ) ) return ;
	if( cmd_ashura_f_ck( w ) ) return ;
	if( cmd_ashura_ff_ck( w ) ) return ;
	if( cmd_ashura_b_ck( w ) ) return ;
	if( cmd_ashura_bf_ck( w ) ) return ;
	if( cmd_jcut_ck( w ) ) return ;
	if( cmd_darkb_ck( w ) ) return ;
	if( cmd_gpress_ck( w ) ) return ;
	if( cmd_jdsmash_ck( w ) ) return ;
	if( cmd_reppu_ck( w ) ) return ;
	if( cmd_provoke_ck( w ) ) return ;
	if( cmd_excut_ck( w ) ) return ;
	if( cmd_gc2e_ck( w ) ) return ;
}

/* Ashura Senkuu forward, by the punches */
static int cmd_ashura_f_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[14] ;

	if( cmd_623p_check( w, cw ) != 1 || cmd_PP_check( w ) != 1 ) return 0 ;
	if( pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 14 ;
		w->chr_dir = w->pl_chr_dir ;
		w->dir = w->chr_dir ;
		w->pl_atck_flag = 0 ;
		pl_sp_punch( w, cw ) ;
		w->atck_kind = 0 ;
		w->atck_level = 0 ;
		return 1 ;
	}
	return 0 ;
}

/* Ashura Senkuu forward, by the kicks */
static int cmd_ashura_ff_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[16] ;

	if( cmd_623k_check( w, cw ) != 1 || cmd_KK_check( w ) != 1 ) return 0 ;
	if( pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 14 ;
		w->chr_dir = w->pl_chr_dir ;
		w->dir = w->chr_dir ;
		w->pl_atck_flag = 0 ;
		pl_sp_kick( w, cw ) ;
		w->atck_kind = 1 ;
		w->atck_level = 0 ;
		return 1 ;
	}
	return 0 ;
}

/* Ashura Senkuu back, by the punches */
static int cmd_ashura_b_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[15] ;

	if( cmd_421p_check( w, cw ) != 1 || cmd_PP_check( w ) != 1 ) return 0 ;
	if( pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 14 ;
		w->chr_dir = w->pl_chr_dir ;
		w->dir = w->chr_dir ^ 1 ;
		w->pl_atck_flag = 0 ;
		pl_sp_punch( w, cw ) ;
		w->atck_kind = 0 ;
		w->atck_level = 0 ;
		return 1 ;
	}
	return 0 ;
}

/* Ashura Senkuu back, by the kicks */
static int cmd_ashura_bf_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[17] ;

	if( cmd_421k_check( w, cw ) != 1 || cmd_KK_check( w ) != 1 ) return 0 ;
	if( pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 14 ;
		w->chr_dir = w->pl_chr_dir ;
		w->dir = w->chr_dir ^ 1 ;
		w->pl_atck_flag = 0 ;
		pl_sp_kick( w, cw ) ;
		w->atck_kind = 1 ;
		w->atck_level = 0 ;
		return 1 ;
	}
	return 0 ;
}

int cmd_gc2e_ck( PLAYER_WORK *w )
{
	if( w->gc_attack_ok == 1 && cmd_gc_check( w ) == 1 && pl_sp_ok_ck3( w ) == 1 ){
		w->pl_sp_kind = 11 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		w->atck_level = 1 ;
		pl_gc_set( w ) ;
		return 1 ;
	}
	return 0 ;
}

/* Shun Goku Satsu, level 3 only */
static int cmd_syungoku_ck( PLAYER_WORK *w )
{
	if( btn_aa6cd_check( w, &w->com_w[12] ) == 1 && super3_ck( w ) == 1 && pl_btn_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 12 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		w->atck_level = 2 ;
		pl_com_all_clr( w ) ;
		return 1 ;
	}
	return 0 ;
}

/* the level 3 super combo */
static int cmd_gouki_ck( PLAYER_WORK *w )
{
	if( cmd_6321463214p_check( w, &w->com_w[13] ) == 1 && super3_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 13 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		w->atck_level = 2 ;
		return 1 ;
	}
	return 0 ;
}

/* the Kaiser Wave */
static int cmd_kwave_ck( PLAYER_WORK *w )
{
	PL2E_LOCAL *lw = PL2E_LW( w ) ;
	COM_WORK *cw = &w->com_w[1] ;

	if( cmd_641236p_check( w, cw ) == 1 && !w->pl_shl_cnt && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 1 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		lw->unk_3ca = 0 ;
		return 1 ;
	}
	return 0 ;
}

static int cmd_jheaven_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[9] ;

	if( cmd_236236k_check( w, cw ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 9 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Gigantic Pressure */
static int cmd_gigpress_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[7] ;

	if( cmd_2363214p_check( w, cw ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 7 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Genocide Cutter */
static int cmd_jcut_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[3] ;

	if( cmd_623k_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Dark Barrier */
static int cmd_darkb_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[2] ;

	if( cmd_41236k_check( w, cw ) == 1 && !w->pl_shl_cnt && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 2 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the leap that grabs */
static int cmd_excut_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[8] ;

	if( cmd_63214k_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 8 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* in the air */
static int cmd_jdsmash_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[6] ;

	if( w->jump_flag && cmd_236p_check( w, cw ) == 1 && !land_pos_ck2( w, -24 ) && !w->pl_shl_cnt
	 && pl_sp_ok_ck2( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 6 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the God Press */
static int cmd_gpress_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[4] ;

	if( cmd_63214p_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Reppuken */
static int cmd_reppu_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[0] ;

	if( cmd_236p_check( w, cw ) == 1 && !w->pl_shl_cnt && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 0 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int cmd_provoke_ck( PLAYER_WORK *w )
{
	if( cmd_start_check( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 10 ;
		w->pl_atck_flag = 0 ;
		w->chr_dir = w->pl_chr_dir ;
		return 1 ;
	}
	return 0 ;
}

/* whether a move can be cancelled into another */
int em2e_special_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 14 :
	case 15 :
	case 16 :
	case 17 :
		w->dir = w->chr_dir ^ w->em_dir ;
		if( w->atck_level == 0 ) w->atck_kind = 1 ;
		else w->atck_kind = 0 ;
		w->pl_atck_flag = 0 ;
		return 1 ;
	case 8 :
	case 10 :
		w->pl_atck_flag = 0 ;
	case 3 :
	case 4 :
		return 1 ;
		break ;
	case 0 :
	case 1 :
	case 2 :
		if( !w->pl_shl_cnt ) return 1 ;
		break ;
	case 5 :
		break ;
	case 6 :
		if( w->jump_flag ) return 1 ;
		else break ;
	case 7 :
	case 9 :
		return em_super_ck( w ) ;
		break ;
	case 12 :
	case 13 :
		return em_super3_ck( w ) ;
		break ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves and super combos					*/
/****************************************************************/
void pl2e_special( PLAYER_WORK *w )
{
	static void ( *pl2e_sp_tbl[] )( PLAYER_WORK *w ) = {
		pl2e_sp0,
		pl2e_sp1,
		pl2e_sp2,
		pl2e_sp3,
		pl2e_sp4,
		pl2e_sp5,
		pl2e_sp6,
		pl2e_sp7,
		pl2e_sp8,
		pl2e_sp9,
		pl2e_spa,
		pl2e_spb,
		pl2e_spc,
		pl2e_spd,
		pl2e_spe,
		pl2e_spe,
		pl2e_spe,
		pl2e_spe,
	} ;

	pl2e_sp_tbl[w->pl_sp_kind]( w ) ;
}

/*==============================================================*/
/*			The Reppuken										*/
/*==============================================================*/
static void pl2e_sp0( PLAYER_WORK *w )
{
	static void ( *pl2e_sp0_tbl[] )( PLAYER_WORK *w ) = {
		pl2e_sp00,
		pl2e_sp01,
	} ;

	pl2e_sp0_tbl[w->routine_3]( w ) ;
}

static void pl2e_sp00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level ) ;
}

static void pl2e_sp01( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		pl_to_normal( w ) ;
		return ;
	}
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		pshl2e_set( w, 0 ) ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			The Kaiser Wave: charged while its button is held	*/
/*==============================================================*/
static void pl2e_sp1( PLAYER_WORK *w )
{
	static void ( *pl2e_sp0_tbl[] )( PLAYER_WORK *w ) = {
		pl2e_sp10,
		pl2e_sp11,
		pl2e_sp12,
		pl2e_sp13,
		pl_suki_move,
	} ;

	pl2e_sp0_tbl[w->routine_3]( w ) ;
}

static void pl2e_sp10( PLAYER_WORK *w )
{
	PL2E_LOCAL *lw = PL2E_LW( w ) ;

	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	lw->move_timer = 0 ;
	lw->wave_level = 0 ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, 3 ) ;
}

static void pl2e_sp11( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 4 ) ;
	}
	else pl_char_move( w ) ;
}

/* the charge: a level every 50 frames (25 on the Dreamcast), up to 2, till the button is let go */
static void pl2e_sp12( PLAYER_WORK *w )
{
	PL2E_LOCAL *lw = PL2E_LW( w ) ;
	int end = 0 ;

	if( !w->pl_enemy_flag ){
		lw->move_timer ++ ;
#ifdef CVS2_REV2
		if( lw->move_timer == 25 ){
#else
		if( lw->move_timer == 50 ){
#endif
			lw->wave_level ++ ;
			lw->move_timer = 0 ;
			if( lw->wave_level >= 3 ){
				lw->wave_level = 2 ;
				end = 1 ;
			}
			pl_char_set( w, 2, lw->wave_level + 4 ) ;
		}
		switch( w->atck_level ){
		case 0 :
			if( w->pl_sp_buff.new & KEY_LP ) break ;
			end = 1 ;
			break ;
		case 1 :
			if( w->pl_sp_buff.new & KEY_MP ) break ;
			else {			/* the button let go */
				end = 1 ;
				break ;
			}
		case 2 :
			if( w->pl_sp_buff.new & KEY_HP ) break ;
			end = 1 ;
			break ;
		}
	}
	else end = 1 ;
	if( end ){
		w->routine_3 ++ ;
		w->atck_level = lw->wave_level ;
		w->pl_atck_flag = 1 ;
		pl_char_set( w, 2, 7 ) ;
	}
	pl_char_move( w ) ;
}

static void pl2e_sp13( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) w->routine_3 ++ ;
	else {
		pl_char_move( w ) ;
		if( w->cg_type == 1 ){
			w->cg_type = 0 ;
			pshl2e_set( w, 1 ) ;
		}
	}
}

/*==============================================================*/
/*			The Dark Barrier: a shot, held till it is gone		*/
/*==============================================================*/
static void pl2e_sp2( PLAYER_WORK *w )
{
	static void ( *pl2e_sp2_tbl[] )( PLAYER_WORK *w ) = {
		pl2e_sp20,
		pl2e_sp21,
		pl2e_sp22,
		pl_suki_move,
	} ;

	pl2e_sp2_tbl[w->routine_3]( w ) ;
}

static void pl2e_sp20( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 8 ) ;
}

static void pl2e_sp21( PLAYER_WORK *w )
{
	if( w->cg_type == 2 ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		pshl2e_set( w, 2 ) ;
	}
	pl_char_move( w ) ;
}

static void pl2e_sp22( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->ef_w ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 11 ) ;
	}
}

static void pl2e_sp3( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl2e_sp30,
		pl2e_sp31,
		pl2e_sp32,
		pl_suki_move,
#ifdef CVS2_REV2
		pl2e_sp34,
#endif
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl2e_sp30( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
#ifdef CVS2_REV2
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x8000 ;
		w->rate_y = 0x50000 ;
		w->rate_gy = -0x6000 ;
		break ;
	case 1 :
		w->rate_x = 0xc000 ;
		w->rate_y = 0x70000 ;
		w->rate_gy = -0x6000 ;
		break ;
	case 2 :
		w->rate_x = 0x10000 ;
		w->rate_y = 0x50000 ;
		w->rate_gy = -0x4000 ;
		break ;
	}
	w->rate_gx = 0 ;
#else
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x8000 ;
		w->rate_y = 0x50000 ;
		break ;
	case 1 :
		w->rate_x = 0xc000 ;
		w->rate_y = 0x70000 ;
		break ;
	case 2 :
		w->rate_x = 0x10000 ;
		w->rate_y = 0x90000 ;
		break ;
	}
	w->rate_gx = 0 ;
	w->rate_gy = -0x6000 ;
#endif
	pl_char_set( w, 2, w->atck_level + 14 ) ;
}

/* the rise; on the Dreamcast, the heavy one's top turns into a dive forward */
static void pl2e_sp31( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->jump_flag = 1 ;
		pl_rate_dir( w ) ;
		if( w->rate_y <= 0 ){
#ifdef CVS2_REV2
			if( w->atck_level == 2 ){
				w->routine_3 = 4 ;
				w->rate_x = 0x38000 ;
				w->rate_y = 0x48000 ;
				w->rate_gx = 0 ;
				w->rate_gy = -0x4000 ;
				pl_char_set( w, 2, 77 ) ;
			}
			else {
				w->routine_3 ++ ;
				w->rate_x = 0x8000 ;
				pl_char_set( w, 2, w->atck_level + 17 ) ;
			}
#else
			w->routine_3 ++ ;
			w->rate_x = 0x8000 ;
			pl_char_set( w, 2, w->atck_level + 17 ) ;
#endif
		}
	}
	pl_char_move( w ) ;
}

static void pl2e_sp32( PLAYER_WORK *w )
{
	pl_rate_dir( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 2, w->atck_level + 20 ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
	pl_char_move( w ) ;
}

#ifdef CVS2_REV2
/* the dive's rise, then the fall of step 2 */
static void pl2e_sp34( PLAYER_WORK *w )
{
	pl_rate_dir( w ) ;
	if( w->rate_y <= 0 ){
		w->routine_3 = 2 ;
		w->rate_x = 0x10000 ;
		w->rate_gx = 0 ;
	}
	pl_char_move( w ) ;
}
#endif

/*==============================================================*/
/*			The God Press: a rush that grabs and carries the	*/
/*			opponent into the screen's side						*/
/*==============================================================*/
static void pl2e_sp4( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl2e_sp40,
		pl2e_sp41,
		pl2e_sp42,
		pl_suki_move,
		pl_suki_move,
		pl2e_sp45,
		pl2e_sp46,
	} ;

	tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl2e_sp40( PLAYER_WORK *w )
{
	PL2E_LOCAL *lw = PL2E_LW( w ) ;

	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x60000 ;
		lw->move_timer = 30 ;
		break ;
	case 1 :
		w->rate_x = 0x70000 ;
		lw->move_timer = 45 ;
		break ;
	case 2 :
		w->rate_x = 0x80000 ;
		lw->move_timer = 60 ;
		break ;
	}
	w->rate_gx = 0 ;
	rate_x_dir( w ) ;
	pl_char_set( w, 2, 23 ) ;
}

static void pl2e_sp41( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 24 ) ;
		pl_rate_add_x( w ) ;
	}
	else pl_char_move( w ) ;
}

/* the rush: the grab (on to step 5), or a stop at the end of its time, a wall or
   when it is blocked (on to step 6) */
static void pl2e_sp42( PLAYER_WORK *w )
{
	PL2E_LOCAL *lw = PL2E_LW( w ) ;

	pl_rate_add_x( w ) ;
	lw->move_timer = lw->move_timer - 1 ;
	if( lw->move_timer <= 0 || w->kabe_flag || w->pl_oshi_flag ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 25 ) ;
	}
	if( w->hit_flag == 1 ){
		ok_catch( w ) ;
		w->scr_stop_req = 0 ;
		lw->move_timer = 120 ;
		w->jump_flag = 1 ;
		w->rate_x = 0xa0000 ;
		w->rate_y = 0x18000 ;
		w->rate_gy = -0x3000 ;
		rate_x_dir( w ) ;
		pl_char_set( w, 2, 26 ) ;
		w->routine_3 = 5 ;
		pl_catch_sd( w ) ;
	}
	if( w->hit_flag < 0 ){
		pl_char_set( w, 2, 27 ) ;
		w->routine_3 = 6 ;
	}
	pl_char_move( w ) ;
	if( !w->rate_y && w->cg_type == 1 ) w->cg_type = 0 ;
}

/* carried till the screen's side or the end of its time */
static void pl2e_sp45( PLAYER_WORK *w )
{
	PL2E_LOCAL *lw = PL2E_LW( w ) ;
	PLAYER_WORK *em = w->vs_player ;
	int wall ;
	Sint16 x ;

	w->scr_stop_req = 0 ;
	em->scr_stop_req = 0 ;
	wall = 0 ;
	if( !w->cg_type ) pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		w->rate_y = 0 ;
		w->rate_gy = 0 ;
		pl_char_set( w, 2, 29 ) ;
		ef_smoke_attack_set( w, 16 ) ;
		ef_smoke_dash_set( w, w->chr_dir ) ;
	}
	if( x = scroll_work.center_x.w.h, !w->chr_dir ){	/* the screen's place read and left unused */
		if( 0 ) w->xyz.x.w.h = x ;	/* left out of the build */
		x = w->xyz.x.w.h ;
		x += 0x180 ;
		if( ( Uint16 )x <= 112 ) wall = 1 ;
	}
	else {
		x = w->xyz.x.w.h ;
		x += 0x180 ;
		if( ( Uint16 )x >= 0x290 ) wall = 1 ;
	}
	if( wall ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 2, 28 ) ;
		ef_sp_wall_hit_set( w, -112, 72 ) ;
	}
	lw->move_timer = lw->move_timer - 1 ;
	if( lw->move_timer <= 0 ){
		w->routine_3 = 6 ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 2, 28 ) ;
	}
	pl_char_move( w ) ;
}

static void pl2e_sp46( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else {
		pl_char_move( w ) ;
		if( w->cg_type == 1 ){
			w->cg_type = 0 ;
			catch_out( w, w->atck_level + 25 ) ;
			ef_bomb_set( w, -112, 80 ) ;
			cam_shake_set( 3 ) ;
		}
	}
}

/*==============================================================*/
/*			Special move 5: a shot, slid back from				*/
/*==============================================================*/
static void pl2e_sp5( PLAYER_WORK *w )
{
	static void ( *pl2e_sp5_tbl[] )( PLAYER_WORK *w ) = {
		pl2e_sp50,
		pl2e_sp51,
		pl2e_sp52,
		pl2e_sp53,
	} ;

	pl2e_sp5_tbl[w->routine_3]( w ) ;
}

static void pl2e_sp50( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 45 ) ;
	if( !w->atck_level ){
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
	}
	else {
		w->rate_x = 0x54000 ;
		w->rate_gx = -0x4000 ;
	}
}

static void pl2e_sp51( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 47 ) ;
	}
	else {
		pl_char_move( w ) ;
		if( w->cg_type == 2 ) w->cg_type = 0 ;
	}
}

static void pl2e_sp52( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 49 ) ;
	}
	else {
		pl_char_move( w ) ;
		if( w->cg_type == 2 ){
			w->cg_type = 1 ;
			pshl2e_set( w, 3 ) ;
		}
		if( w->cg_type ){
			pl_rate_dir_x( w ) ;
			if( w->rate_x <= 0 ){
				w->rate_x = 0 ;
				w->rate_gx = 0 ;
			}
		}
	}
}

static void pl2e_sp53( PLAYER_WORK *w )
{
	pl_rate_dir_x( w ) ;
	if( w->rate_x <= 0 ){
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
	}
	pl_suki_move( w ) ;
}

/*==============================================================*/
/*			Special move 6: a shot from the air					*/
/*==============================================================*/
static void pl2e_sp6( PLAYER_WORK *w )
{
	static void ( *pl2e_sp6_tbl[] )( PLAYER_WORK *w ) = {
		pl2e_sp60,
		pl2e_sp61,
		pl2e_sp62,
		pl_suki_move,
	} ;

	pl2e_sp6_tbl[w->routine_3]( w ) ;
}

static void pl2e_sp60( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 30 ) ;
	pshl2e_set( w, 4 ) ;
}

static void pl2e_sp61( PLAYER_WORK *w )
{
	if( w->cg_type == 2 ){
		w->routine_3 ++ ;
		w->rate_x = 0x70000 ;
		w->rate_gx = 0 ;
		w->rate_y = -0x30000 ;
		w->rate_gy = -0x1000 ;
		rate_x_dir( w ) ;
	}
	else {
		if( w->cg_type == 1 ) w->cg_type = 0 ;
		pl_char_move( w ) ;
	}
}

static void pl2e_sp62( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	pl_char_move( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 2, 33 ) ;
	}
}

/*==============================================================*/
/*			The Gigantic Pressure: the God Press as a super		*/
/*			combo, the opponent carried into both sides			*/
/*==============================================================*/
static void pl2e_sp7( PLAYER_WORK *w )
{
	static void ( *pl2e_sp7_tbl[] )( PLAYER_WORK *w ) = {
		pl2e_sp70,
		pl2e_sp71,
		pl2e_sp72,
		pl2e_sp73,
		pl2e_sp74,
		pl_suki_move,
		pl_suki_move,
		pl2e_sp77,
		pl2e_sp78,
		pl2e_sp79,
		pl2e_sp7a,
		pl2e_sp7b,
	} ;

	pl2e_sp7_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl2e_sp70( PLAYER_WORK *w )
{
	PL2E_LOCAL *lw = PL2E_LW( w ) ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x60000 ;
		lw->move_timer = 30 ;
		break ;
	case 1 :
		w->rate_x = 0x70000 ;
		lw->move_timer = 45 ;
		break ;
	case 2 :
		w->rate_x = 0x80000 ;
		lw->move_timer = 60 ;
		break ;
	}
	w->rate_gx = 0 ;
	rate_x_dir( w ) ;
	combo_calc( w ) ;
	pl_char_set( w, 2, 34 ) ;
}

static void pl2e_sp71( PLAYER_WORK *w )
{
	if( w->cg_type == 2 ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 48, 88 ) ;
	}
	pl_char_move( w ) ;
}

static void pl2e_sp72( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
}

static void pl2e_sp73( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 35 ) ;
		pl_rate_add_x( w ) ;
		w->kabe_flag = 0 ;
	}
	else pl_char_move( w ) ;
}

/* the rush: the grab (on to step 7, or 10 for the light one), or a stop */
static void pl2e_sp74( PLAYER_WORK *w )
{
	PL2E_LOCAL *lw = PL2E_LW( w ) ;

	pl_rate_add_x( w ) ;
	lw->move_timer = lw->move_timer - 1 ;
	if( lw->move_timer <= 0 || w->kabe_flag || w->pl_oshi_flag ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 36 ) ;
	}
	if( w->hit_flag == 1 ){
		ok_catch( w ) ;
		w->scr_stop_req = 0 ;
		lw->move_timer = 120 ;
		lw->bounce_flag = 4 ;
		w->jump_flag = 1 ;
		w->rate_x = 0xa0000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x18000 ;
		w->rate_gy = -0x3000 ;
		rate_x_dir( w ) ;
		if( !w->atck_level ){
			w->routine_3 = 10 ;
			pl_char_set( w, 2, 37 ) ;
		}
		else {
			w->routine_3 = 7 ;
			pl_char_set( w, 2, 38 ) ;
		}
		pl_catch_sd( w ) ;
	}
	if( w->hit_flag < 0 ){
		pl_char_set( w, 2, 39 ) ;
		w->routine_3 = 6 ;
	}
	pl_char_move( w ) ;
}

/* carried into the side ahead, bounced back off it */
static void pl2e_sp77( PLAYER_WORK *w )
{
	PL2E_LOCAL *lw = PL2E_LW( w ) ;
	int wall ;
	Sint16 x ;

	wall = 0 ;
	if( !w->cg_type ){
		pl_rate_add( w ) ;
		if( !w->rate_y ){
			if( lw->bounce_flag ){
				lw->bounce_flag = 0 ;
				land_pos_set( w ) ;
				w->xyz.y.w.h += 2 ;
			}
			else {
				lw->bounce_flag = 1 ;
				land_pos_set( w ) ;
			}
		}
	}
	if( land_pos_ck( w ) == 1 ){
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		w->rate_y = 0 ;
		w->rate_gy = 0 ;
		pl_char_set( w, 2, 40 ) ;
		ef_smoke_attack_set( w, 8 ) ;
		ef_smoke_dash_set( w, w->chr_dir ) ;
	}
	if( x = scroll_work.center_x.w.h, !w->chr_dir ){	/* the screen's place read and left unused */
		if( 0 ) w->xyz.x.w.h = x ;	/* left out of the build */
		x = w->xyz.x.w.h ;
		x = x + 0x180 ;
		if( ( Uint16 )x <= 112 ) wall = 1 ;
	}
	else {
		x = w->xyz.x.w.h ;
		x += 0x180 ;
		if( ( Uint16 )x >= 0x290 ) wall = 1 ;
	}
	if( wall ){
		w->routine_3 ++ ;
		lw->move_timer = 120 ;
		w->kabe_flag = 0 ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		w->rate_x = -0xa0000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x18000 ;
		w->rate_gy = -0x2000 ;
		rate_x_dir( w ) ;
		pl_char_set( w, 2, 41 ) ;
		cam_shake_set( 2 ) ;
		ef_sp_wall_hit_set( w, -112, 72 ) ;
		ef_bomb_set( w, -112, 80 ) ;
	}
	lw->move_timer = lw->move_timer - 1 ;
	if( lw->move_timer <= 0 ){
		lw->move_timer = 120 ;
		w->routine_3 = 8 ;
		w->kabe_flag = 0 ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		w->rate_x = 0xa0000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x18000 ;
		w->rate_gy = -0x2000 ;
		rate_x_dir( w ) ;
		pl_char_set( w, 2, 41 ) ;
	}
	pl_char_move( w ) ;
	if( !w->rate_y && w->cg_type == 1 ) w->cg_type = 0 ;
}

static void pl2e_sp78( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 42 ) ;
	}
	else {
		pl_char_move( w ) ;
		if( w->cg_type == 1 ){
			w->cg_type = 0 ;
			if( w->atck_level == 2 ){
				pshl2e_set( w, 5 ) ;
				catch_dm_calc( w, 70 ) ;
			}
			else catch_dm_calc( w, 69 ) ;
		}
	}
}

/* turned round to carry the opponent back */
static void pl2e_sp79( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->pl_chr_dir = ( w->pl_chr_dir + 1 ) & 1 ;
		w->chr_dir = w->pl_chr_dir ;
		pl_char_set( w, 2, 43 ) ;
	}
	else pl_char_move( w ) ;
}

/* carried into the other side */
static void pl2e_sp7a( PLAYER_WORK *w )
{
	PL2E_LOCAL *lw = PL2E_LW( w ) ;
	int wall ;
	Sint16 x ;

	wall = 0 ;
	if( !w->cg_type ){
		pl_rate_add( w ) ;
		if( !w->rate_y ){
			if( lw->bounce_flag ){
				lw->bounce_flag = 0 ;
				land_pos_set( w ) ;
				w->xyz.y.w.h += 2 ;
			}
			else {
				lw->bounce_flag = 1 ;
				land_pos_set( w ) ;
			}
		}
	}
	if( land_pos_ck( w ) == 1 ){
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		w->rate_y = 0 ;
		w->rate_gy = 0 ;
		pl_char_set( w, 2, 40 ) ;
		ef_smoke_attack_set( w, 8 ) ;
		ef_smoke_dash_set( w, w->chr_dir ) ;
	}
	if( x = scroll_work.center_x.w.h, !w->chr_dir ){	/* the screen's place read and left unused */
		if( 0 ) w->xyz.x.w.h = x ;	/* left out of the build */
		x = w->xyz.x.w.h ;
		x += 0x180 ;
		if( ( Uint16 )x <= 112 ) wall = 1 ;
	}
	else {
		x = w->xyz.x.w.h ;
		x += 0x180 ;
		if( ( Uint16 )x >= 0x290 ) wall = 1 ;
	}
	if( wall ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 2, 44 ) ;
		cam_shake_set( 2 ) ;
		ef_sp_wall_hit_set( w, -112, 72 ) ;
		ef_bomb_set( w, -112, 80 ) ;
	}
	lw->move_timer = lw->move_timer - 1 ;
	if( lw->move_timer <= 0 ){
		w->routine_3 = 11 ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 2, 44 ) ;
	}
	pl_char_move( w ) ;
	if( !w->rate_y && w->cg_type == 1 ) w->cg_type = 0 ;
}

static void pl2e_sp7b( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else {
		pl_char_move( w ) ;
		if( w->cg_type == 1 ){
			w->cg_type = 0 ;
			catch_out( w, w->atck_level + 31 ) ;
			pshl2e_set( w, 5 ) ;
			cam_shake_set( 3 ) ;
		}
	}
}

/*==============================================================*/
/*			Special move 8: a leap that grabs					*/
/*==============================================================*/
static void pl2e_sp8( PLAYER_WORK *w )
{
	static void ( *pl2e_sp8_tbl[] )( PLAYER_WORK *w ) = {
		pl2e_sp80,
		pl2e_sp81,
		pl2e_sp82,
		pl_suki_move,
		pl2e_sp84,
	} ;

	pl2e_sp8_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl2e_sp80( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 68 ) ;
}

/* nearer the opponent if it is in the air or far off */
static void pl2e_sp81( PLAYER_WORK *w )
{
	PL2E_LOCAL *lw = PL2E_LW( w ) ;
	PLAYER_WORK *em = w->vs_player ;

	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		switch( w->atck_level ){
		case 0 :
			lw->move_timer = 10 ;
			w->rate_x = 0x70000 ;
			w->rate_y = 0 ;
			w->rate_gx = 0 ;
			w->rate_gy = 0 ;
			break ;
		case 1 :
			lw->move_timer = 30 ;
			w->rate_x = 0x88000 ;
			w->rate_y = 0 ;
			w->rate_gx = 0 ;
			w->rate_gy = 0 ;
			break ;
		case 2 :
			lw->move_timer = 30 ;
			w->rate_x = 0xa0000 ;
			w->rate_y = 0 ;
			w->rate_gx = 0 ;
			w->rate_gy = 0 ;
			break ;
		}
		rate_x_dir( w ) ;
		pl_char_set( w, 2, w->atck_level + 71 ) ;
		if( em->jump_flag || w->em_target_dist >= 64 ){
			if( w->chr_dir == 0 ) w->xyz.x.w.h -= 63 ;
			else w->xyz.x.w.h += 63 ;
		}
		pls2e_set( w, 5 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl2e_sp82( PLAYER_WORK *w )
{
	PL2E_LOCAL *lw = PL2E_LW( w ) ;

	pl_rate_add_x( w ) ;
	lw->move_timer -- ;
	if( !lw->move_timer ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 75 ) ;
	}
	else {
		if( catch_check( w, 38 ) == 1 ){
			ok_catch( w ) ;
			pl_catch_sd( w ) ;
			w->routine_3 = 4 ;
			pl_char_set( w, 2, 74 ) ;
		}
		pl_char_move( w ) ;
		if( w->cg_type == 2 ){
			w->cg_type = 0 ;
			pls2e_set( w, 6 ) ;
		}
	}
}

static void pl2e_sp84( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else {
		pl_char_move( w ) ;
		if( w->cg_type == 2 ){
			w->cg_type = 0 ;
			pls2e_set( w, 4 ) ;
		}
		if( w->cg_type == 1 ){
			w->cg_type = 0 ;
			switch( w->atck_level ){
			case 0 :
				catch_out( w, 67 ) ;
				break ;
			case 1 :
				catch_out( w, 98 ) ;
				break ;
			case 2 :
				catch_out( w, 68 ) ;
				break ;
			}
			ef_bomb_set( w, -66, 131 ) ;
		}
	}
}

/*==============================================================*/
/*			Super combo 9: a leap								*/
/*==============================================================*/
static void pl2e_sp9( PLAYER_WORK *w )
{
	static void ( *pl2e_sp9_tbl[] )( PLAYER_WORK *w ) = {
		pl2e_sp90,
		pl2e_sp91,
		pl2e_sp92,
		pl2e_sp93,
		pl2e_sp94,
		pl2e_sp95,
		pl_suki_move,
		pl2e_sp97,
	} ;

	pl2e_sp9_tbl[w->routine_3]( w ) ;
}

static void pl2e_sp90( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	combo_calc( w ) ;
	pl_char_set( w, 2, w->atck_level + 45 ) ;
}

static void pl2e_sp91( PLAYER_WORK *w )
{
	if( w->cg_type == 2 ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, -42, 118 ) ;
	}
	pl_char_move( w ) ;
}

static void pl2e_sp92( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
	if( w->cg_type == 3 ) w->cg_type = 2 ;
}

static void pl2e_sp93( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->rate_x = 0x10000 ;
		w->rate_y = 0x60000 ;
		w->rate_gx = 0 ;
		w->rate_gy = -0x4000 ;
		if( w->atck_level == 2 ) w->rate_y = 0x50000 ;
		rate_x_dir( w ) ;
		pl_char_set( w, 2, w->atck_level + 48 ) ;
	}
	else pl_char_move( w ) ;
}

/* the top of the leap: the heavy one leaps again */
static void pl2e_sp94( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->jump_flag = 1 ;
		pl_rate_add( w ) ;
		if( w->rate_y <= 0 ){
			if( w->atck_level == 2 ){
				w->routine_3 = 7 ;
				pl_char_set( w, 2, 53 ) ;
				w->rate_x = 0x38000 ;
				w->rate_y = 0x48000 ;
				w->rate_gx = 0 ;
				w->rate_gy = -0x4000 ;
			}
			else {
				w->routine_3 ++ ;
				w->rate_x = 0x10000 ;
				w->rate_gx = 0 ;
				pl_char_set( w, 2, 51 ) ;
			}
			rate_x_dir( w ) ;
		}
	}
	pl_char_move( w ) ;
}

static void pl2e_sp95( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 2, 52 ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
	pl_char_move( w ) ;
}

static void pl2e_sp97( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( w->rate_y <= 0 ){
		w->routine_3 = 5 ;
		w->rate_x = 0x10000 ;
		w->rate_gx = 0 ;
		rate_x_dir( w ) ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl2e_spa( PLAYER_WORK *w )
{
	static void ( *pl2e_spa_tbl[] )( PLAYER_WORK *w ) = {
		pl2e_spa0,
		pl_suki_move,
	} ;

	pl2e_spa_tbl[w->routine_3]( w ) ;
}

static void pl2e_spa0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	w->pl_stand_flag = 0 ;
	provoke_gauge_up( w ) ;
	pl_char_set( w, 2, 54 ) ;
}

/*==============================================================*/
/*			The EX move: a jump								*/
/*==============================================================*/
static void pl2e_spb( PLAYER_WORK *w )
{
	static void ( *pl2e_spb_tbl[] )( PLAYER_WORK *w ) = {
		pl2e_spb0,
		pl2e_spb1,
		pl2e_spb2,
		pl_suki_move,
	} ;

	pl2e_spb_tbl[w->routine_3]( w ) ;
}

static void pl2e_spb0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_x = 0xc000 ;
	w->rate_y = 0x70000 ;
	w->rate_gx = 0 ;
	w->rate_gy = -0x6000 ;
	pl_char_set( w, 2, 57 ) ;
}

static void pl2e_spb1( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->jump_flag = 1 ;
		pl_rate_dir( w ) ;
		if( w->rate_y <= 0 ){
			w->routine_3 ++ ;
			w->rate_x = 0x8000 ;
			pl_char_set( w, 2, 58 ) ;
		}
	}
	pl_char_move( w ) ;
}

static void pl2e_spb2( PLAYER_WORK *w )
{
	pl_rate_dir( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 2, 59 ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
	pl_char_move( w ) ;
}

static void pl2e_spc( PLAYER_WORK *w )
{
	static void ( *pl2e_spc_tbl[] )( PLAYER_WORK *w ) = {
		pl2e_spc0,
		pl2e_spc1,
		pl2e_spc2,
		pl2e_spc3,
		pl2e_spc4,
		pl2e_spc5,
		pl_suki_move,
		pl2e_spc7,
	} ;

	pl2e_spc_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl2e_spc0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->dir = w->chr_dir ;
	w->pl_atck_flag = 0 ;
	w->atck_level = 2 ;
	combo_calc( w ) ;
	pl_char_set( w, 2, 61 ) ;
}

static void pl2e_spc1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, -14, 106 ) ;
		w->rate_x = 0x48000 ;
		w->rate_gx = 0 ;
		rate_x_dir( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl2e_spc2( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
		w->timer1 = 48 ;
		w->timer = 4 ;
		w->pl_rensya_flag = 1 ;
	}
	pl_char_move( w ) ;
}

/* the glide: a grab, or a miss when the time runs out or at the screen's edge */
static void pl2e_spc3( PLAYER_WORK *w )
{
	if( -- w->timer1 == 0 ) pl2e_spc3_ng( w ) ;
	else if( w->timer == 0 ){
		pl_rate_add_x( w ) ;
		if( ( w->dir == 0 && w->kabe_flag == 1 ) || ( w->dir == 1 && w->kabe_flag == 2 ) ) pl2e_spc3_ng( w ) ;
		else if( catch_check( w, 87 ) == 1 ) pl2e_spc3_ok( w ) ;
		else pl_char_move( w ) ;
	}
	else w->timer -- ;
}

static void pl2e_spc3_ok( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->timer1 = 30 ;
	pl_char_set( w, 2, 62 ) ;
	ok_catch( w ) ;
	pl_catch_sd( w ) ;
}

static void pl2e_spc3_ng( PLAYER_WORK *w )
{
	w->routine_3 = 7 ;
	w->timer = 8 ;
	pl_land_sd( w ) ;
	pl_char_set( w, 0, 0 ) ;
}

/* the screen goes dark */
static void pl2e_spc4( PLAYER_WORK *w )
{
	if( -- w->timer1 == 0 ){
		w->routine_3 ++ ;
		w->timer1 = 60 ;
		gouki_mp_on( ) ;
		pl_char_move( w ) ;
	}
}

/* the hits in the dark, then the last one */
static void pl2e_spc5( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;
	Sint16 x ;

	if( -- w->timer1 == 0 ){
		w->routine_3 ++ ;
		pl_char_move( w ) ;
		em->down_flag = 1 ;
		land_pos_set( em ) ;
		x = -( Rnd() & 31 ) - 48 ;
		ef_phit_set( w, x, +32 + ( Rnd() & 31 ) ) ;
		catch_out2( w, 87 ) ;
		gouki_mp_off( em ) ;
		if( 0 ) gouki_mp_off( em ) ;	/* left out of the build */
		CpSnd_pl_vo_Req( w, 25 ) ;
		if( em->damage_new < 0 ){
			w->routine_0 = PL_FIGHT ;
			w->routine_1 = 4 ;
			w->routine_2 = 2 ;
			w->routine_3 = 3 ;
			pls2e_set( w, 0 ) ;
		}
	}
	else {
		w->timer ++ ;
		if( !( w->timer & 3 ) ){
			x = -( Rnd() & 31 ) - 48 ;
			ef_phit_set( w, x, +32 + ( Rnd() & 31 ) ) ;
			catch_dm_calc( w, ( Sint16 )( ( Rnd() & 1 ) + 85 ) ) ;
		}
	}
}

static void pl2e_spc7( PLAYER_WORK *w )
{
	if( -- w->timer == 0 ) pl_to_normal( w ) ;
	else pl_char_move( w ) ;
}

static void pl2e_spd( PLAYER_WORK *w )
{
	static void ( *pl2e_spd_tbl[] )( PLAYER_WORK *w ) = {
		pl2e_spd0,
		pl2e_spd1,
		pl2e_spd2,
		pl2e_spd3,
		pl_suki_move,
		pl2e_spd5,
		pl2e_spd6,
		pl_suki_move,
	} ;

	pl2e_spd_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl2e_spd0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_level = 2 ;
	combo_calc( w ) ;
	pl_char_set( w, 2, w->atck_level + 63 ) ;
}

static void pl2e_spd1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, -20, 108 ) ;
	}
	pl_char_move( w ) ;
}

static void pl2e_spd2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
}

/* a grab when the attack hits */
static void pl2e_spd3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		if( w->hit_flag > 0 ){
			w->routine_3 = 5 ;
			w->timer0 = 0 ;
			w->timer1 = ( w->atck_level + 1 ) * 2 + 6 ;
			ok_catch( w ) ;
			CpSnd_pl_vo_Req( w, 57 ) ;
			pl_char_set( w, 2, 66 ) ;
		}
		else w->routine_3 ++ ;
	}
}

/* the hits on the one held, then the throw */
static void pl2e_spd5( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ) return ;
	if( -- w->timer1 <= 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 67 ) ;
	}
	else {
		w->cg_type = 0 ;
		if( w->timer0 ) w->timer0 = 0 ;
		else w->timer0 = 1 ;
		pshl2e_set( w, 6 ) ;
		catch_dm_calc( w, w->atck_level + 91 ) ;
	}
}

static void pl2e_spd6( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		pshl2e_set( w, 6 ) ;
		w->timer0 ^= 1 ;
		catch_out( w, w->atck_level + 94 ) ;
	}
}

static void pl2e_spe( PLAYER_WORK *w )
{
	static void ( *pl2e_spe_tbl[] )( PLAYER_WORK *w ) = {
		pl2e_spe0,
		pl2e_spe1,
		pl2e_spe2,
	} ;

	pl2e_spe_tbl[w->routine_3]( w ) ;
}

static void pl2e_spe0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->orig_cancel_ng = 1 ;
	w->pl_atck_flag = 0 ;
	if( w->atck_kind == 0 ) w->rate_x = 0xb8000 ;
	else w->rate_x = 0x80000 ;
	w->rate_gx = -0x3000 ;
	ef_zanzo_set( w, 3 ) ;
	pl_char_set( w, 2, 76 ) ;
}

static void pl2e_spe1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		pl2e_spe2( w ) ;
	}
	else pl_char_move( w ) ;
}

/* the glide, dir's way, until it slows or reaches the screen's edge */
static void pl2e_spe2( PLAYER_WORK *w )
{
	Sint32 spd ;

	if( !w->dir ) w->xyz.x.l -= w->rate_x ;
	else w->xyz.x.l += w->rate_x ;
	w->rate_x += w->rate_gx ;
	w->chr_dir = w->pl_chr_dir ;
	if( ( ( w->dir == 0 && w->kabe_flag == 1 ) || ( w->dir == 1 && w->kabe_flag == 2 ) ) ){
		w->pl_oshi_prio = 1 ;
		pl_land_sd( w ) ;
		pl_to_normal( w ) ;
	}
	else {
		if( w->atck_kind == 0 ) spd = 0x30000 ;
		else spd = 0x24000 ;
		if( w->rate_x <= spd ){
			pl_land_sd( w ) ;
			pl_to_normal( w ) ;
		}
		else pl_char_move( w ) ;
	}
}

/****************************************************************/
/*			The throws: on the ground, and in the air			*/
/****************************************************************/
void pl2e_nage( PLAYER_WORK *w )
{
	static void ( *tbl0[] )( PLAYER_WORK *w ) = {
		pl2e_nage0,
		pl2e_nage1,
		pl2e_nage2,
	} ;
	static void ( *tbl1[] )( PLAYER_WORK *w ) = {
		pl2e_jnage0,
		pl2e_jnage1,
	} ;

	if( w->nage_status != 2 ) tbl0[w->routine_3]( w ) ;
	else tbl1[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

/* forward, or turned round to throw behind */
static void pl2e_nage0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( !w->nage_status ) pl_char_set( w, 2, 55 ) ;
	else {
		w->chr_dir = ( w->chr_dir + 1 ) & 1 ;
		w->pl_chr_dir = ( w->pl_chr_dir + 1 ) & 1 ;
		pl_char_set( w, 2, 56 ) ;
	}
}

static void pl2e_nage1( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( w->cg_prm != 0 ){
		w->cg_prm = 0 ;
		pl_tight_sd( em ) ;
		pl_bone_sd( em ) ;
	}
	if( w->cg_type ){
		w->routine_3 ++ ;
		if( !w->nage_status ) catch_out( w, 65 ) ;
		else catch_out( w, 66 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl2e_nage2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		if( w->nage_status ) w->chr_dir = ( w->chr_dir + 1 ) & 1 ;
		pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}

static void pl2e_jnage0( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		catch_out( w, 4 ) ;
	}
	pl_char_move( w ) ;
}

static void pl2e_jnage1( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}
