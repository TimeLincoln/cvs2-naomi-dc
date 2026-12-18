/* Rock Howard (character 41): his win poses, entrances, normal attacks, special moves, super combos and
   throws, each a run of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"
#include "pl29_def.h"

static void pl29_win0( PLAYER_WORK *w ) ;
static void pl29_win1( PLAYER_WORK *w ) ;
static void pl29_win2( PLAYER_WORK *w ) ;
static void pl29_win3( PLAYER_WORK *w ) ;
static void pl29_win_type0( PLAYER_WORK *w ) ;
static void pl29_win_type1( PLAYER_WORK *w ) ;
static void pl29_win_type2( PLAYER_WORK *w ) ;
static void pl29_win_type3( PLAYER_WORK *w ) ;
static void pl29_appear0( PLAYER_WORK *w ) ;
static void pl29_appear1( PLAYER_WORK *w ) ;
static void pl29_appear2( PLAYER_WORK *w ) ;
static void vs16_appear0( PLAYER_WORK *w ) ;
static void vs16_appear1( PLAYER_WORK *w ) ;
static void vs16_appear2( PLAYER_WORK *w ) ;
static void vs16_appear3( PLAYER_WORK *w ) ;
static void pl29_nml_p00( PLAYER_WORK *w ) ;
static void pl29_nml_p01( PLAYER_WORK *w ) ;
static void pl29_nml_k00( PLAYER_WORK *w ) ;
static void pl29_nml_k01( PLAYER_WORK *w ) ;
static void pl29_nml_k02( PLAYER_WORK *w ) ;
static void pl29_sit_p00( PLAYER_WORK *w ) ;
static void pl29_sit_p01( PLAYER_WORK *w ) ;
static void pl29_sit_p02( PLAYER_WORK *w ) ;
static void pl29_sit_k00( PLAYER_WORK *w ) ;
static void pl29_sit_k01( PLAYER_WORK *w ) ;
static int cmd_sp_rage_ck( PLAYER_WORK *w ) ;
static int cmd_sp_shine_ck( PLAYER_WORK *w ) ;
static int cmd_sp_rave_ck( PLAYER_WORK *w ) ;
static int cmd_sp_rave_ck2( PLAYER_WORK *w ) ;
static int lk_sp_ck( PLAYER_WORK *w ) ;
static int hp_sp_ck( PLAYER_WORK *w ) ;
static int cmd_rage_ck( PLAYER_WORK *w ) ;
static int cmd_reppu_ck( PLAYER_WORK *w ) ;
static int cmd_tackle_ck( PLAYER_WORK *w ) ;
static int cmd_hard_ck( PLAYER_WORK *w ) ;
static int cmd_sinku_ck( PLAYER_WORK *w ) ;
static int cmd_crack_ck( PLAYER_WORK *w ) ;
static int cmd_provoke_ck( PLAYER_WORK *w ) ;
int cmd_gc29_ck( PLAYER_WORK *w ) ;
static void pl29_sp0( PLAYER_WORK *w ) ;
static void pl29_sp00( PLAYER_WORK *w ) ;
static void pl29_sp01( PLAYER_WORK *w ) ;
static void pl29_sp1( PLAYER_WORK *w ) ;
static void pl29_sp10( PLAYER_WORK *w ) ;
static void pl29_sp11( PLAYER_WORK *w ) ;
static void pl29_sp12( PLAYER_WORK *w ) ;
static void pl29_sp13( PLAYER_WORK *w ) ;
static void pl29_sp2( PLAYER_WORK *w ) ;
static void pl29_sp20( PLAYER_WORK *w ) ;
static void pl29_sp21( PLAYER_WORK *w ) ;
static void pl29_sp22( PLAYER_WORK *w ) ;
static void pl29_sp23( PLAYER_WORK *w ) ;
static void pl29_sp24( PLAYER_WORK *w ) ;
static void pl29_sp3( PLAYER_WORK *w ) ;
static void pl29_sp30( PLAYER_WORK *w ) ;
static void pl29_sp31( PLAYER_WORK *w ) ;
static void pl29_sp32( PLAYER_WORK *w ) ;
static void pl29_sp33( PLAYER_WORK *w ) ;
static void pl29_sp34( PLAYER_WORK *w ) ;
static void pl29_sp4( PLAYER_WORK *w ) ;
static void pl29_sp40( PLAYER_WORK *w ) ;
static void pl29_sp41( PLAYER_WORK *w ) ;
static void pl29_sp42( PLAYER_WORK *w ) ;
static void pl29_sp43( PLAYER_WORK *w ) ;
static void pl29_sp44( PLAYER_WORK *w ) ;
static void pl29_sp45( PLAYER_WORK *w ) ;
static void pl29_sp46( PLAYER_WORK *w ) ;
static int pl29_sp4_key_ck( PLAYER_WORK *w ) ;
static int pl29_sp4_key_ck2( PLAYER_WORK *w ) ;
static void pl29_sp5( PLAYER_WORK *w ) ;
static void pl29_sp50( PLAYER_WORK *w ) ;
static void pl29_sp51( PLAYER_WORK *w ) ;
static void pl29_sp52( PLAYER_WORK *w ) ;
static void pl29_sp53( PLAYER_WORK *w ) ;
static void pl29_sp54( PLAYER_WORK *w ) ;
static void pl29_sp6( PLAYER_WORK *w ) ;
static void pl29_sp60( PLAYER_WORK *w ) ;
static void pl29_sp61( PLAYER_WORK *w ) ;
static void pl29_sp62( PLAYER_WORK *w ) ;
static void pl29_sp63( PLAYER_WORK *w ) ;
static void pl29_sp64( PLAYER_WORK *w ) ;
static void pl29_sp65( PLAYER_WORK *w ) ;
static void pl29_sp6_key_ck( PLAYER_WORK *w ) ;
static void pl29_sp7( PLAYER_WORK *w ) ;
static void pl29_sp70( PLAYER_WORK *w ) ;
static void pl29_sp71( PLAYER_WORK *w ) ;
static void pl29_sp72( PLAYER_WORK *w ) ;
static void pl29_sp73( PLAYER_WORK *w ) ;
static void pl29_sp74( PLAYER_WORK *w ) ;
static void pl29_sp75( PLAYER_WORK *w ) ;
static void pl29_sp76( PLAYER_WORK *w ) ;
static void pl29_sp77( PLAYER_WORK *w ) ;
static void pl29_sp78( PLAYER_WORK *w ) ;
static void pl29_sp8( PLAYER_WORK *w ) ;
static void pl29_sp80( PLAYER_WORK *w ) ;
static void pl29_sp81( PLAYER_WORK *w ) ;
static void pl29_sp82( PLAYER_WORK *w ) ;
static void pl29_sp83( PLAYER_WORK *w ) ;
static void pl29_sp84( PLAYER_WORK *w ) ;
static void pl29_sp85( PLAYER_WORK *w ) ;
static void pl29_sp9( PLAYER_WORK *w ) ;
static void pl29_sp90( PLAYER_WORK *w ) ;
static void pl29_sp91( PLAYER_WORK *w ) ;
static void pl29_spa( PLAYER_WORK *w ) ;
static void pl29_spa0( PLAYER_WORK *w ) ;
static void pl29_spb( PLAYER_WORK *w ) ;
static void pl29_spb0( PLAYER_WORK *w ) ;
static void pl29_spb1( PLAYER_WORK *w ) ;
static void pl29_spb2( PLAYER_WORK *w ) ;
static void pl29_spb3( PLAYER_WORK *w ) ;
static void pl29_nage0( PLAYER_WORK *w ) ;
static void pl29_nage1( PLAYER_WORK *w ) ;
static void pl29_nage2( PLAYER_WORK *w ) ;
static void pl29_suki_move( PLAYER_WORK *w ) ;

/****************************************************************/
/*			His effects											*/
/****************************************************************/
void pl29_init( PLAYER_WORK *w )
{
	PL29_LOCAL *lw = PL29_LW( w ) ;

	lw->win_sp_kind = 0 ;
	efct29_set( w ) ;
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl29_win( PLAYER_WORK *w )
{
	static void ( *pl29_win_tbl[] )( PLAYER_WORK *w ) = {
		pl29_win0,
		pl29_win1,
		pl29_win2,
		pl29_win3,
	} ;

	pl29_win_tbl[w->routine_3]( w ) ;
}

static void pl29_win0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl29_win1( PLAYER_WORK *w )
{
	if( !Sys->slow_timer0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* the pose, by the super combo that won the round */
static void pl29_win2( PLAYER_WORK *w )
{
	PL29_LOCAL *lw = PL29_LW( w ) ;
	int no ;

	if( !Sys->round && !Sys->final_round_flag ){
		w->type = 0 ;
		w->timer0 = 3 ;
		w->timer1 = 60 ;
		no = 44 ;
	}
	else {
		switch( lw->win_sp_kind ){
		case 7 :
			w->type = 2 ;
			no = 46 ;
			break ;
		case 6 :
		case 8 :
		case 9 :
			w->type = 3 ;
			no = 47 ;
			break ;
		default :
			w->type = 1 ;
			w->timer1 = 60 ;
			no = 45 ;
			break ;
		}
	}
	w->routine_3 ++ ;
	lw->win_step = 0 ;
	lw->win_sp_kind = 0 ;
	pl_char_set( w, 0, no ) ;
}

static void pl29_win3( PLAYER_WORK *w )
{
	static void ( *win_move_tbl[] )( PLAYER_WORK *w ) = {
		pl29_win_type0,
		pl29_win_type1,
		pl29_win_type2,
		pl29_win_type3,
	} ;

	win_move_tbl[w->type]( w ) ;
}

static void pl29_win_type0( PLAYER_WORK *w )
{
	PL29_LOCAL *lw = PL29_LW( w ) ;

	if( w->timer1 ) w->timer1 -- ;
	if( lw->win_step == 0 ){
		pl_char_move( w ) ;
		if( w->cg_type == 1 ){
			if( -- w->timer0 == 0 ){
				lw->win_step ++ ;
				pl_char_set( w, 0, 83 ) ;
			}
			w->cg_type = 0 ;
		}
	}
	else if( w->timer1 == 0 ) score_wait_wait( w ) ;
	else pl_char_move( w ) ;
}

static void pl29_win_type1( PLAYER_WORK *w )
{
	PL29_LOCAL *lw = PL29_LW( w ) ;

	switch( lw->win_step ){
	case 0 :
		pl_char_move( w ) ;
		if( w->cg_type == 1 ){
			lw->win_step ++ ;
			w->cg_type = 0 ;
			w->timer1 = 42 ;
		}
		break ;
	case 1 :
		if( w->timer1 <= 0 ) score_wait_wait( w ) ;
		else {
			w->timer1 -- ;
			pl_char_move( w ) ;
		}
		break ;
	}
}

/* the Raging Storm's pose waits for its effect */
static void pl29_win_type2( PLAYER_WORK *w )
{
	PL29_LOCAL *lw = PL29_LW( w ) ;

	pl_char_move( w ) ;
	if( !lw->win_step ){
		if( w->cg_type == 1 ){
			w->timer0 = 180 ;
			lw->win_step ++ ;
			lw->win_ef_end_flag = 0 ;
			pls29_set( w, 2, 0 ) ;
		}
	}
	else if( lw->win_ef_end_flag || -- w->timer0 <= 0 ) score_wait_set( w ) ;
}

static void pl29_win_type3( PLAYER_WORK *w )
{
	PL29_LOCAL *lw = PL29_LW( w ) ;

	pl_char_move( w ) ;
	switch( lw->win_step ){
	case 0 :
		if( w->cg_type == 1 ){
			lw->win_step ++ ;
			w->timer0 = 48 ;
			pls29_set( w, 3, 0 ) ;
		}
		break ;
	case 1 :
		if( -- w->timer0 == 0 ){
			lw->win_step ++ ;
			pl_char_set( w, 0, 84 ) ;
		}
		break ;
	case 2 :
		if( w->cg_type == 1 ){
			lw->win_step ++ ;
			w->timer0 = 144 ;
		}
		break ;
	case 3 :
		if( w->timer0 == 0 ){
			if( w->cg_end_flag < 0 ) score_wait_set( w ) ;
		}
		else w->timer0 -- ;
		break ;
	}
}

/****************************************************************/
/*			The entrance, his own against Geese					*/
/****************************************************************/
void pl29_appear( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl29_appear0,
		pl29_appear1,
		pl29_appear2,
	} ;
	static void ( *tbl22[] )( PLAYER_WORK *w ) = {
		vs16_appear0,
		vs16_appear1,
		vs16_appear2,
		vs16_appear3,
	} ;
	PLAYER_WORK *em = w->vs_player ;

	if( em->pl_type == PL_GEESE ) tbl22[w->routine_3]( w ) ;
	else tbl[w->routine_3]( w ) ;
}

static void pl29_appear0( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( w->pl_id == Sys->win_player && em->pl_type != PL_TERRY ){
		pl_to_normal( w ) ;
		return ;
	}
	w->routine_3 ++ ;
	pl_char_set( w, 0, 36 ) ;
}

/* his cry, another against Terry */
static void pl29_appear1( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( Sys->wait_appear_flag ) return ;
	w->routine_3 ++ ;
	if( em->pl_type == PL_TERRY ) pl_speech( w, 1 ) ;
	else pl_speech( w, 0 ) ;
	pl_char_move( w ) ;
}

static void pl29_appear2( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( w->cg_end_flag < 0 ){
		w->routine_0 = PL_FIGHT ;
		w->routine_1 = 0 ;
		w->routine_2 = 0 ;
		w->routine_3 = 0 ;
		w->pl_appear_end = 0 ;
		pl_char_set( w, 0, 0 ) ;
	}
	else {
		pl_char_move( w ) ;
		if( w->cg_type == 1 ){
			w->cg_type = 0 ;
			if( em->pl_type == PL_TERRY ) pl_speech( w, 2 ) ;
			else CpSnd_pl_vo_Req( w, 48 ) ;
		}
	}
}

static void vs16_appear0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, 81 ) ;
}

static void vs16_appear1( PLAYER_WORK *w )
{
	if( !Sys->wait_appear_flag ){
		w->routine_3 ++ ;
		w->timer0 = 194 ;
		pl_speech( w, 3 ) ;
	}
}

static void vs16_appear2( PLAYER_WORK *w )
{
	if( w->timer0 ) w->timer0 -- ;
	if( w->cg_type == 1 && w->timer0 == 0 ){
		w->routine_3 ++ ;
		w->timer0 = 42 ;
		CpSnd_pl_vo_Req( w, 9 ) ;
		pl_char_set( w, 0, 82 ) ;
	}
	else pl_char_move( w ) ;
}

static void vs16_appear3( PLAYER_WORK *w )
{
	if( w->timer0 ) w->timer0 -- ;
	if( w->cg_end_flag < 0 && w->timer0 == 0 ){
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
void pl29_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl29_nml_p00,
		pl29_nml_p01,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl29_nml_k00,
		pl29_nml_k01,
		pl29_nml_k02,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl29_sit_p00,
		pl29_sit_p01,
		pl29_sit_p02,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl29_sit_k00,
		pl29_sit_k01,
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

/* the punches, near and far */
static void pl29_nml_p00( PLAYER_WORK *w )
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

static void pl29_nml_p01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

/* the kicks, near and far; forward and the medium one steps in */
static void pl29_nml_k00( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_target_dist < 48 ) no = 6 ;
		else no = 7 ;
		break ;
	case 1 :
		if( w->atck_lever & KEY_FORWARD ){
			w->routine_3 = 2 ;
			no = 30 ;
			w->rate_x = 0x10000 ;
			w->rate_gx = 0 ;
			pl_rate_dir_x( w ) ;
		}
		else if( w->em_target_dist < 48 ) no = 8 ;
		else no = 9 ;
		break ;
	case 2 :
		if( w->em_target_dist < 52 ) no = 10 ;
		else no = 11 ;
		break ;
	}
	pl_atck_nml( w, no ) ;
}

static void pl29_nml_k01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

static void pl29_nml_k02( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
	if( w->cg_type == 1 ) pl_rate_dir_x( w ) ;
}

/* the crouching punches; the heavy one slides */
static void pl29_sit_p00( PLAYER_WORK *w )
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
		w->routine_3 = 2 ;
		w->rate_x = 0xc0000 ;
		w->rate_gx = -0x3c000 ;
		pl_atck_nml( w, 14 ) ;
		break ;
	}
}

static void pl29_sit_p01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

static void pl29_sit_p02( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
	if( w->cg_type == 1 ){
		if( w->rate_x < 0 ){
			w->rate_x = 0 ;
			w->rate_gx = 0 ;
		}
		pl_rate_dir_x( w ) ;
	}
}

static void pl29_sit_k00( PLAYER_WORK *w )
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

static void pl29_sit_k01( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

/****************************************************************/
/*			The jumping attacks									*/
/****************************************************************/
void pl29_jatck_set( PLAYER_WORK *w )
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
/*			The commands, the strongest first					*/
/****************************************************************/
void pl29_special_ck( PLAYER_WORK *w )
{
	if( cmd_sp_rage_ck( w ) ) return ;
	if( cmd_sp_shine_ck( w ) ) return ;
	if( cmd_sp_rave_ck( w ) ) return ;
	if( cmd_sp_rave_ck2( w ) ) return ;
	if( cmd_sinku_ck( w ) ) return ;
	if( cmd_tackle_ck( w ) ) return ;
	if( cmd_rage_ck( w ) ) return ;
	if( cmd_reppu_ck( w ) ) return ;
	if( cmd_hard_ck( w ) ) return ;
	if( cmd_crack_ck( w ) ) return ;
	if( cmd_provoke_ck( w ) ) return ;
	if( cmd_gc29_ck( w ) ) return ;
}

/* 236236p */
static int cmd_sp_rage_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[6] ;

	if( cmd_236236p_check( w, cw ) != 1 || w->pl_shl_cnt ) return 0 ;
	if( super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 6 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* 236236k */
static int cmd_sp_shine_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[7] ;

	if( cmd_236236k_check( w, cw ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 7 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* 632146 with the light kick, level 3 */
static int cmd_sp_rave_ck( PLAYER_WORK *w )
{
	if( cmd_632146k_check( w, &w->com_w[8] ) == 1 && super3_ck( w ) == 1 && lk_sp_ck( w ) && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 8 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		w->atck_level = 2 ;
		pl_com_all_clr( w ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Deadly Rave's buttons, one for each blow, and its end */
static Uint16 rave_sw_tbl[10] = {
	0x100, 0x100, 0x10, 0x10, 0x200, 0x20, 0x400, 0x40, 0, 0,
} ;

/* while the Deadly Rave hits: its next button, or once they are done, its end (214 with the heavy punch) */
static int cmd_sp_rave_ck2( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[9] ;
	PL29_LOCAL *lw = PL29_LW( w ) ;

	if( w->routine_0 == PL_FIGHT && w->routine_1 == 0 && w->routine_2 == 8 ){
		switch( w->pl_sp_kind ){
		case 8 :
			if( w->cg_prm ){
				if( rave_sw_tbl[lw->rave_cnt] ){
					if( w->pl_sw_buff.on == rave_sw_tbl[lw->rave_cnt] ){
						lw->rave_next_flag = 1 ;
						return 1 ;
					}
				}
				else if( cmd_214p_check( w, cw ) == 1 ){
					if( hp_sp_ck( w ) ){
						pl_super_set( w ) ;
						w->pl_sp_kind = 9 ;
						w->chr_dir = w->pl_chr_dir ;
						w->pl_atck_flag = 1 ;
						w->atck_level = 2 ;
						return 1 ;
					}
				}
			}
			break ;
		}
	}
	return 0 ;
}

/* the light kick just pressed */
static int lk_sp_ck( PLAYER_WORK *w )
{
	if( w->pl_sw_buff.trg & KEY_LK ) return 1 ;
	return 0 ;
}

/* the heavy punch just pressed */
static int hp_sp_ck( PLAYER_WORK *w )
{
	return ( w->pl_sw_buff.trg & KEY_HP ) ? 1 : 0 ;
}

/* 214k */
static int cmd_rage_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[3] ;

	if( cmd_214k_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* 236p */
static int cmd_reppu_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[0] ;

	if( cmd_236p_check( w, cw ) != 1 || w->pl_shl_cnt ) return 0 ;
	if( pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 0 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* down held, then up with a punch */
static int cmd_tackle_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[1] ;

	if( chg_28p_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 1 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* 214p */
static int cmd_hard_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[2] ;

	if( cmd_214p_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 2 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the stick turned round with a punch; also out of the heavy Rage Run's last steps */
static int cmd_sinku_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[4] ;

	if( round1_p_check( w, cw ) == 1 && ( pl_sp_ok_ck( w ) == 1
	 || w->routine_1 == 0 && w->routine_2 == 7 && w->pl_sp_kind == 3 && w->atck_level == 2 && w->cg_type >= 4 ) ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* 236k */
static int cmd_crack_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[5] ;

	if( cmd_236k_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 0 ;
		pl_sp_kick( w, cw ) ;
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

int cmd_gc29_ck( PLAYER_WORK *w )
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

/* whether a move can be cut short by another */
int em29_special_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 10 :
	case 5 :
	case 4 :
		w->pl_atck_flag = 0 ;
	case 3 :
	case 1 :
	case 2 :
		return 1 ;
		break ;
	case 0 :
		if( !w->pl_shl_cnt ) return 1 ;
		else break ;
	case 6 :
		if( !w->pl_shl_cnt ) return em_super_ck( w ) ;
		else break ;
	case 7 :
		return em_super_ck( w ) ;
		break ;
	case 8 :
		if( w->pl_shl_cnt == 0 ) return em_super3_ck( w ) ;
		break ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves and super combos					*/
/****************************************************************/
void pl29_special( PLAYER_WORK *w )
{
	static void ( *pl29_sp_tbl[] )( PLAYER_WORK *w ) = {
		pl29_sp0,
		pl29_sp1,
		pl29_sp2,
		pl29_sp3,
		pl29_sp4,
		pl29_sp5,
		pl29_sp6,
		pl29_sp7,
		pl29_sp8,
		pl29_sp9,
		pl29_spa,
		pl29_spb,
	} ;
	PL29_LOCAL *lw = PL29_LW( w ) ;
	PLAYER_WORK *em = w->vs_player ;

	pl29_sp_tbl[w->pl_sp_kind]( w ) ;
	if( ( w->pl_sp_kind == 6 || w->pl_sp_kind == 7 || w->pl_sp_kind == 8 || w->pl_sp_kind == 9 ) && pl_finishes( em ) ){
		lw->win_sp_kind = w->pl_sp_kind ;
	}
}

/*==============================================================*/
/*			Reppuken											*/
/*==============================================================*/
static void pl29_sp0( PLAYER_WORK *w )
{
	static void ( *pl29_sp0_tbl[] )( PLAYER_WORK *w ) = {
		pl29_sp00,
		pl29_sp01,
		pl29_suki_move,
	} ;

	pl29_sp0_tbl[w->routine_3]( w ) ;
}

static void pl29_sp00( PLAYER_WORK *w )
{
	PL29_LOCAL *lw = PL29_LW( w ) ;

	w->routine_3 ++ ;
	lw->reppu_flag = 0 ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 3 ) ;
}

static void pl29_sp01( PLAYER_WORK *w )
{
	PL29_LOCAL *lw = PL29_LW( w ) ;

	pl_char_move( w ) ;
	switch( w->cg_type ){
	case 1 :
		pshl29_set( w, 0, 0 ) ;
		lw->reppu_flag = 1 ;
		break ;
	case 2 :
		pshl29_set( w, 1, 0 ) ;
		break ;
	case 4 :
		w->routine_3 ++ ;
	}
	w->cg_type = 0 ;
}

/*==============================================================*/
/*			Rising Tackle										*/
/*==============================================================*/
static void pl29_sp1( PLAYER_WORK *w )
{
	static void ( *pl29_sp1_tbl[] )( PLAYER_WORK *w ) = {
		pl29_sp10,
		pl29_sp11,
		pl29_sp12,
		pl29_sp13,
		pl29_suki_move,
	} ;

	pl29_sp1_tbl[w->routine_3]( w ) ;
}

static void pl29_sp10( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x10000 ;
		w->rate_y = 0x50000 ;
		break ;
	case 1 :
		w->rate_x = 0x18000 ;
		w->rate_y = 0x70000 ;
		break ;
	case 2 :
		w->rate_x = 0x1c000 ;
		w->rate_y = 0x90000 ;
		break ;
	}
	w->rate_gx = 0 ;
	w->rate_gy = -0x6000 ;
	rate_x_dir( w ) ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 6 ) ;
}

static void pl29_sp11( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm != 0 ){
		if( w->chr_dir == 0 ) w->xyz.x.w.h -= w->cg_prm ;
		else w->xyz.x.w.h += w->cg_prm ;
		w->cg_prm = 0 ;
	}
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
	}
}

static void pl29_sp12( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add( w ) ;
	if( w->rate_y <= 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 9 ) ;
	}
}

static void pl29_sp13( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add_y( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		w->pl_atck_flag = 0 ;
		pl_char_set( w, 2, w->atck_level + 12 ) ;
	}
}

/*==============================================================*/
/*			Hard Edge											*/
/*==============================================================*/
static void pl29_sp2( PLAYER_WORK *w )
{
	static void ( *pl29_sp2_tbl[] )( PLAYER_WORK *w ) = {
		pl29_sp20,
		pl29_sp21,
		pl29_sp22,
		pl29_sp23,
		pl29_suki_move,
		pl29_sp24,
	} ;

	pl29_sp2_tbl[w->routine_3]( w ) ;
}

static void pl29_sp20( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0xa0000 ;
		w->rate_y = 0x5000 ;
		break ;
	case 1 :
		w->rate_x = 0xb0000 ;
		w->rate_y = 0x7000 ;
		break ;
	case 2 :
		w->rate_x = 0xc0000 ;
		w->rate_y = 0xa000 ;
		break ;
	}
	w->rate_gx = -0x400 ;
	w->rate_gy = -0x1000 ;
	rate_x_dir( w ) ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 15 ) ;
}

/* the dash starts, his shadows behind */
static void pl29_sp21( PLAYER_WORK *w )
{
	PL29_LOCAL *lw = PL29_LW( w ) ;

	pl_char_move( w ) ;
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		pls29_set( w, 4, 0 ) ;
	}
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		CpSnd_cm_vo_Req( w, 84 ) ;
		CpSnd_cm_vo_Req( w, 48 ) ;
		pls29_set( w, 5, 0 ) ;
		lw->shadow_timer = 1 ;
		lw->shadow_cnt = 3 ;
	}
}

/* the dash, till it lands; the heavy one goes on once it hits */
static void pl29_sp22( PLAYER_WORK *w )
{
	PL29_LOCAL *lw = PL29_LW( w ) ;

	pl_char_move( w ) ;
	pl_jump_sub( w ) ;
	if( w->hit_flag && w->atck_level == 2 ){
		w->routine_3 = 5 ;
		w->rate_gx = w->chr_dir ? -0x10000 : 0x10000 ;
		pl_char_set( w, 2, 21 ) ;
		return ;
	}
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		w->pl_atck_flag = 0 ;
		w->rate_gx = w->chr_dir ? -0x18000 : 0x18000 ;
		pl_char_set( w, 2, w->atck_level + 18 ) ;
	}
	else if( -- lw->shadow_timer == 0 ){
		lw->shadow_timer = 1 ;
		if( lw->shadow_cnt ) lw->shadow_cnt -- ;
		pls29_set( w, 6, lw->shadow_cnt ) ;
	}
}

static void pl29_sp23( PLAYER_WORK *w )
{
	PL29_LOCAL *lw = PL29_LW( w ) ;

	pl_rate_add_x( w ) ;
	pl_char_move( w ) ;
	switch( w->cg_type ){
	case 1 :
		w->routine_3 ++ ;
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
		break ;
	case 2 :
		w->cg_type = 0 ;
		pls29_set( w, 6, 3 ) ;
		pls29_set( w, 6, 4 ) ;
		pls29_set( w, 6, 5 ) ;
		break ;
	case 3 :
		w->cg_type = 0 ;
		pls29_set( w, 5, 1 ) ;
		break ;
	case 4 :
		if( -- lw->shadow_timer == 0 ){
			lw->shadow_timer = 1 ;
			if( lw->shadow_cnt ) lw->shadow_cnt -- ;
			pls29_set( w, 6, lw->shadow_cnt ) ;
		}
		break ;
	}
}

/* the heavy one's blows after it hits */
static void pl29_sp24( PLAYER_WORK *w )
{
	pl_rate_add_x( w ) ;
	pl_char_move( w ) ;
	switch( w->cg_type ){
	case 1 :
		w->cg_type = 0 ;
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pls29_set( w, 5, 1 ) ;
		break ;
	case 2 :
		w->routine_3 = 4 ;
		w->cg_type = 0 ;
		pls29_set( w, 6, 3 ) ;
		pls29_set( w, 6, 4 ) ;
		pls29_set( w, 6, 5 ) ;
		break ;
	}
}

/*==============================================================*/
/*			Rage Run											*/
/*==============================================================*/
static void pl29_sp3( PLAYER_WORK *w )
{
	static void ( *pl29_sp3_tbl[] )( PLAYER_WORK *w ) = {
		pl29_sp30,
		pl29_sp31,
		pl29_sp32,
		pl29_sp33,
		pl29_sp34,
		pl29_suki_move,
	} ;

	pl29_sp3_tbl[w->routine_3]( w ) ;
}

static void pl29_sp30( PLAYER_WORK *w )
{
	static Sint16 time_tbl[] = { 22, 22, 32 } ;
	static Sint16 wait_tbl[] = { 12, 12, 0 } ;

	w->routine_3 ++ ;
	w->rate_x = w->chr_dir ? 0x68000 : -0x68000 ;
	w->rate_gx = 0 ;
	w->timer0 = time_tbl[w->atck_level] ;
	w->timer1 = wait_tbl[w->atck_level] ;
	if( w->atck_level == 2 ) w->orig_cancel_ng = 1 ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 22 ) ;
	CpSnd_cm_vo_Req( w, 62 ) ;
}

/* the run, till it is near the opponent or its time ends: then the light one hops, the heavy one slides */
static void pl29_sp31( PLAYER_WORK *w )
{
	static Uint16 hit_range[] = { 112, 112, 64 } ;
	PLAYER_WORK *em = w->vs_player ;
	int d ;

	d = ( w->xyz.x.w.h - em->xyz.x.w.h < 0 ) ? em->xyz.x.w.h - w->xyz.x.w.h : w->xyz.x.w.h - em->xyz.x.w.h ;
	if( d <= hit_range[w->atck_level] && w->timer1 == 0 ){
		if( w->atck_level == 0 ){
			w->routine_3 = 3 ;
			w->jump_flag = 1 ;
			w->rate_x = 0x60000 ;
			w->rate_gx = -0x4000 ;
			w->rate_y = 0x60000 ;
			w->rate_gy = -0x8000 ;
			if( !w->chr_dir ){
				w->rate_x = -w->rate_x ;
				w->rate_gx = -w->rate_gx ;
			}
			pl_char_set( w, 2, w->atck_level + 25 ) ;
			ef_jmp_set( w ) ;
			CpSnd_cm_vo_Req( w, 60 ) ;
			return ;
		}
		else if( w->atck_level != 1 ){
			w->rate_x = w->chr_dir ? 0xa8000 : -0xa8000 ;
			w->routine_3 = 4 ;
			pl_char_set( w, 2, 27 ) ;
			w->draw_type = OBJ_TRNSL ;
			w->col.a = 0.9f ;
			CpSnd_pl_vo_Req( w, 6 ) ;
			CpSnd_pl_vo_Req( w, 42 ) ;
			return ;
		}
	}
	else {
		pl_char_move( w ) ;
		pl_rate_add_x( w ) ;
		if( w->timer1 ) w->timer1 -- ;
		if( -- w->timer0 ) return ;
	}
	w->routine_3 ++ ;
	w->rate_gx = w->chr_dir ? -0x8000 : 0x8000 ;
	pl_char_set( w, 2, w->atck_level + 28 ) ;
}

static void pl29_sp32( PLAYER_WORK *w )
{
	pl_rate_add_x( w ) ;
	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		w->routine_3 = 5 ;
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
	}
}

/* the hop */
static void pl29_sp33( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		pls29_set( w, 8, 0 ) ;
	}
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 = 5 ;
		w->draw_type = 0 ;
		w->col.a = 1.0f ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 31 ) ;
	}
}

/* the slide, fading out and back in; the computer may throw out of it */
static void pl29_sp34( PLAYER_WORK *w )
{
	pl_rate_add_x( w ) ;
	pl_char_move( w ) ;
	switch( w->cg_type ){
	case 1 :
		w->draw_type = OBJ_TRNSL ;
		w->col.a -= 0.1f ;
		if( w->col.a < 0.1f ) w->col.a = 0.1f ;
		break ;
	case 2 :
		w->draw_type = OBJ_TRNSL ;
		w->col.a += 0.2f ;
		if( w->col.a > 1.0f ) w->col.a = 1.0f ;
		break ;
	case 3 :
		w->cg_type = 0 ;
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
		w->draw_type = 0 ;
		w->col.a = 1.0f ;
		CpSnd_cm_vo_Req( w, 75 ) ;
		if( ( w->chr_dir == 0 && w->kabe_flag == 1 ) || ( w->chr_dir == 1 && w->kabe_flag == 2 ) ) w->pl_oshi_prio = 1 ;
		break ;
	case 4 :
		if( w->pl_enemy_flag != 0 && w->cg_prm != 0 ){
			if( w->pl_nando >= w->cg_prm && ( Rnd() & 3 ) == 0 ){
				w->routine_3 = 0 ;
				w->pl_sp_kind = 4 ;
				w->chr_dir = w->pl_chr_dir ;
			}
			w->cg_prm = 0 ;
		}
		break ;
	case 8 :
		w->chr_dir ^= 1 ;
		pl29_suki_move( w ) ;
		break ;
	}
}

/*==============================================================*/
/*			Shinkuu Nage										*/
/*==============================================================*/
static void pl29_sp4( PLAYER_WORK *w )
{
	static void ( *pl29_sp4_tbl[] )( PLAYER_WORK *w ) = {
		pl29_sp40,
		pl29_sp41,
		pl29_suki_move,
		pl29_sp42,
		pl29_sp43,
		pl29_sp44,
		pl29_sp45,
		pl29_sp46,
	} ;

	pl29_sp4_tbl[w->routine_3]( w ) ;
}

static void pl29_sp40( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->timer1 = -1 ;
	w->pl_atck_flag = 0 ;
	pl_char_set( w, 2, 33 ) ;
}

static void pl29_sp41( PLAYER_WORK *w )
{
	PL29_LOCAL *lw = PL29_LW( w ) ;

	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		if( catch_check( w, 48 ) == 1 ){
			w->routine_3 = 3 ;
			w->timer0 = 16 ;
			lw->pp_flag = 0 ;
			lw->hold_result = 0 ;
			lw->hold_timer = 0 ;
			super_add( w, 4 ) ;
			ok_catch( w ) ;
			pl_catch_sd( w ) ;
		}
		else {
			w->routine_3 ++ ;
			pl_char_set( w, 2, 35 ) ;
		}
	}
}

/* held: both punches pressed in time, then held, make its stronger end */
static void pl29_sp42( PLAYER_WORK *w )
{
	PL29_LOCAL *lw = PL29_LW( w ) ;

	if( w->timer0 ){
		w->timer0 -- ;
		if( pl29_sp4_key_ck( w ) == 1 ){
			lw->pp_flag = 1 ;
			lw->hold_result = 0 ;
			lw->hold_timer = 0 ;
			w->timer0 = 0 ;
		}
	}
	else if( lw->pp_flag == 1 && lw->hold_result == 0 ){
		if( pl29_sp4_key_ck2( w ) == 1 ){
			if( ++ lw->hold_timer == 7 ){
				lw->hold_result = 1 ;
				lw->hold_timer = 180 ;
			}
		}
		else lw->hold_result = -1 ;
	}
	else if( lw->hold_result == 1 && pl29_sp4_key_ck2( w ) == 0 ) lw->hold_timer = 0 ;
	pl_char_move( w ) ;
	catch_hosei0( w ) ;
	if( w->cg_type == 4 ){
		w->cg_type = 0 ;
		ef_zanzo_set( w, 8 ) ;
	}
	if( w->cg_type == 2 ){
		if( w->pl_enemy_flag ){
			w->cg_type = 0 ;
			if( ( Rnd() & 3 ) == 0 ){
				lw->pp_flag = 1 ;
				w->timer0 = 0 ;
			}
			else lw->pp_flag = 0 ;
		}
		if( lw->pp_flag == 1 ){
			w->cg_type = 0 ;
			pl_char_set( w, 2, 34 ) ;
		}
	}
	if( w->cg_type == 1 ){
		if( w->pl_enemy_flag && lw->pp_flag == 1 ){
			if( ( Rnd() & 1 ) == 1 ){
				lw->hold_result = 1 ;
				lw->hold_timer = 30 ;
			}
		}
		w->cg_type = 0 ;
		switch( lw->hold_result ){
		case 1 :
			w->routine_3 = 4 ;
			break ;
		default :
			w->routine_3 = 6 ;
			break ;
		}
		catch_out( w, 48 ) ;
	}
}

/* the stronger end: he turns */
static void pl29_sp43( PLAYER_WORK *w )
{
	PL29_LOCAL *lw = PL29_LW( w ) ;

	if( pl29_sp4_key_ck2( w ) == 0 ) lw->hold_timer = 0 ;
	pl_char_move( w ) ;
	if( w->cg_type == 3 ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->chr_dir ^= 1 ;
		w->pl_atck_flag = 1 ;
		pl_char_set( w, 2, 36 ) ;
		w->timer1 = w->spr_no ;
		lw->nage_ef_flag = 0 ;
	}
}

/* held while the punches are */
static void pl29_sp44( PLAYER_WORK *w )
{
	PL29_LOCAL *lw = PL29_LW( w ) ;

	if( lw->hold_timer ) lw->hold_timer -- ;
	if( pl29_sp4_key_ck2( w ) == 0 ) lw->hold_timer = 0 ;
	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		if( lw->hold_timer == 0 ){
			w->cg_type = 0 ;
			w->routine_3 = 7 ;
			w->timer1 = 0 ;
			w->atemi_disable = 1 ;
			pl_char_set( w, 2, 37 ) ;
		}
		else if( lw->nage_ef_flag == 0 ){
			lw->nage_ef_flag = 1 ;
			pls29_set( w, 3, 1 ) ;
		}
	}
}

static void pl29_sp45( PLAYER_WORK *w )
{
	PL29_LOCAL *lw = PL29_LW( w ) ;
	PLAYER_WORK *em = w->vs_player ;

	if( w->cg_type == 7 ){
		w->cg_type = 0 ;
		w->timer1 = w->spr_no ;
	}
	pl29_suki_move( w ) ;
	if( w->cg_end_flag < 0 ) em->tobi_cnt = 0 ;
	if( w->cg_type == 1 && lw->hold_result != 1 ){
		w->cg_type = 0 ;
		w->chr_dir ^= 1 ;
	}
}

static void pl29_sp46( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		w->routine_3 = 6 ;
		w->timer1 = -1 ;
		ef_zanzo_set( w, 8 ) ;
	}
}

/* both punches pressed together */
static int pl29_sp4_key_ck( PLAYER_WORK *w )
{
	if( cmd_PPP_check( w ) == 1 ) return 1 ;
	return 0 ;
}

/* two of the punches held, or the computer */
static int pl29_sp4_key_ck2( PLAYER_WORK *w )
{
	Uint16 sw ;

	if( w->pl_enemy_flag ) return 1 ;
	if( ( ( sw = w->pl_sw_buff.new ) & ( KEY_LP | KEY_MP ) ) == ( KEY_LP | KEY_MP ) || ( sw & ( KEY_MP | KEY_HP ) ) == ( KEY_MP | KEY_HP ) || ( sw & ( KEY_LP | KEY_HP ) ) == ( KEY_LP | KEY_HP ) ) return 1 ;
	return 0 ;
}

/*==============================================================*/
/*			Crack Counter										*/
/*==============================================================*/
static void pl29_sp5( PLAYER_WORK *w )
{
	static void ( *pl29_sp5_tbl[] )( PLAYER_WORK *w ) = {
		pl29_sp50,
		pl29_sp51,
		pl_suki_move,
		pl29_sp52,
		pl29_sp53,
		pl29_sp54,
		pl29_suki_move,
	} ;

	pl29_sp5_tbl[w->routine_3]( w ) ;
}

static void pl29_sp50( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->timer1 = -1 ;
	super_add( w, 2 ) ;
	pl_char_set( w, 2, w->atck_level + 38 ) ;
}

static void pl29_sp51( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 1 ) w->routine_3 ++ ;
}

/* an attack caught: the kick up */
static void pl29_sp52( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		ef_zanzo_set( w, 8 ) ;
	}
	if( w->cg_type == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_x = 0x30000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x50000 ;
		w->rate_gy = -0x8000 ;
		rate_x_dir( w ) ;
	}
}

static void pl29_sp53( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 44 ) ;
	}
}

static void pl29_sp54( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		w->routine_3 ++ ;
		w->timer1 = w->spr_no ;
	}
}

/* an attack caught by the counter, from the hits */
void pl29_crack_set( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_special_set( w ) ;
	w->routine_3 = 3 ;
	w->pl_sp_kind = 5 ;
	w->hs_timer2 = 8 ;
	em->hs_timer2 = 32 ;
	w->pl_atck_flag = 1 ;
	pl_atemi_sd( w ) ;
	pl_char_set( w, 2, w->atck_level + 41 ) ;
	switch( w->atck_level ){
	case 0 :
		ef_pgcancel_set( w, -28, 88 ) ;
		break ;
	case 1 :
		ef_pgcancel_set( w, -28, 64 ) ;
		break ;
	case 2 :
		ef_pgcancel_set( w, -20, 32 ) ;
		break ;
	}
}

/*==============================================================*/
/*			Shine Knuckle, kept back while a punch is held		*/
/*==============================================================*/
static void pl29_sp6( PLAYER_WORK *w )
{
	static void ( *pl29_sp6_tbl[] )( PLAYER_WORK *w ) = {
		pl29_sp60,
		pl29_sp61,
		pl29_sp62,
		pl29_sp63,
		pl29_sp64,
		pl29_sp65,
		pl29_suki_move,
	} ;

	pl29_sp6_tbl[w->routine_3]( w ) ;
}

static void pl29_sp60( PLAYER_WORK *w )
{
	PL29_LOCAL *lw = PL29_LW( w ) ;

	w->routine_3 ++ ;
	combo_calc( w ) ;
	pl_char_set( w, 2, w->atck_level + 47 ) ;
	w->timer0 = 60 ;
	lw->knuckle_end_flag = 0 ;
	lw->nage_ef_flag = 0 ;
	w->atemi_disable = 1 ;
	pl29_sp6_key_ck( w ) ;
}

static void pl29_sp61( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl29_sp6_key_ck( w ) ;
	if( w->cg_type == 1 ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		if( w->atck_level == 2 ) pl_spcom_ef( w, -2, 70 ) ;
		else pl_spcom_ef( w, 3, 114 ) ;
	}
}

static void pl29_sp62( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl29_sp6_key_ck( w ) ;
	if( w->cg_type != 1 ){
		w->routine_3 = w->atck_level == 2 ? 3 : 4 ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
}

/* held back */
static void pl29_sp63( PLAYER_WORK *w )
{
	PL29_LOCAL *lw = PL29_LW( w ) ;

	pl_char_move( w ) ;
	pl29_sp6_key_ck( w ) ;
	if( w->timer0 ) w->timer0 -- ;
	if( w->cg_type == 2 ){
		if( w->timer0 == 0 ){
			w->routine_3 ++ ;
			pl_char_set( w, 2, w->atck_level + 50 ) ;
		}
		else if( lw->nage_ef_flag == 0 ){
			lw->nage_ef_flag = 1 ;
			pls29_set( w, 3, 2 ) ;
			pls29_set( w, 3, 3 ) ;
		}
	}
}

/* the punch: its hits by the strength */
static void pl29_sp64( PLAYER_WORK *w )
{
	static Uint8 time_tbl[] = { 36, 48, 60 } ;
	static Sint8 hit_tbl[] = { 3, 4, 5 } ;
	PL29_LOCAL *lw = PL29_LW( w ) ;

	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		lw->knuckle_hit_cnt = hit_tbl[w->atck_level] ;
		w->timer0 = time_tbl[w->atck_level] ;
		w->timer1 = 0 ;
		if( w->atck_level == 2 ){
			pls29_set( w, 1, 1 ) ;
			pls29_set( w, 1, 2 ) ;
			pls29_set( w, 1, 4 ) ;
		}
		else {
			pls29_set( w, 1, 0 ) ;
			pls29_set( w, 1, 3 ) ;
		}
		pshl29_set( w, 3, 0 ) ;
	}
}

static void pl29_sp65( PLAYER_WORK *w )
{
	PL29_LOCAL *lw = PL29_LW( w ) ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		if( -- lw->knuckle_hit_cnt <= 0 ){
			w->routine_3 ++ ;
			lw->knuckle_end_flag = 1 ;
			pl_char_set( w, 2, w->atck_level + 53 ) ;
		}
	}
}

/* never read: two words, as halves the light, medium and heavy punches */
static Uint32 sw_tbl[] = { 0x02000100, 0x400 } ;

/* the punch let go: no more waiting */
static void pl29_sp6_key_ck( PLAYER_WORK *w )
{
	if( !( w->atck_lever & KEY_PUNCH ) ) w->timer0 = 0 ;
}

/*==============================================================*/
/*			Raging Storm										*/
/*==============================================================*/
static void pl29_sp7( PLAYER_WORK *w )
{
	static void ( *pl29_sp7_tbl[] )( PLAYER_WORK *w ) = {
		pl29_sp70,
		pl29_sp71,
		pl29_sp72,
		pl29_sp73,
		pl29_sp74,
		pl29_sp75,
		pl29_suki_move,
		pl29_sp76,
		pl29_sp77,
		pl29_sp78,
	} ;

	pl29_sp7_tbl[w->routine_3]( w ) ;
}

static void pl29_sp70( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	combo_calc( w ) ;
	pl_char_set( w, 2, w->atck_level + 56 ) ;
}

static void pl29_sp71( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 52, 72 ) ;
	}
	pl_char_move( w ) ;
}

static void pl29_sp72( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
}

static void pl29_sp73( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		w->jump_flag = 1 ;
		switch( w->atck_level ){
		case 0 :
			w->rate_x = 0xc0000 ;
			w->rate_y = 0x5000 ;
			break ;
		case 1 :
			w->rate_x = 0xc0000 ;
			w->rate_y = 0x8000 ;
			break ;
		case 2 :
			w->rate_x = 0xc0000 ;
			w->rate_y = 0xa000 ;
			break ;
		}
		w->rate_gx = 0 ;
		w->rate_gy = -0x1000 ;
		rate_x_dir( w ) ;
		CpSnd_pl_vo_Req( w, 32 ) ;
		pls29_set( w, 10, w->atck_level ) ;
	}
}

/* the leap, till it lands; level 3's goes on once it hits */
static void pl29_sp74( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	pl_char_move( w ) ;
	if( w->hit_flag == 1 && w->atck_level == 2 && w->cg_type == 1 ){
		w->cg_type = 0 ;
		w->rate_gx = w->chr_dir ? -0x1000 : 0x1000 ;
		w->routine_3 = 7 ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 2, 62 ) ;
	}
	else if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		w->pl_atck_flag = 0 ;
		w->rate_gx = w->chr_dir ? -0x18000 : 0x18000 ;
		land_pos_set( w ) ;
		pl_char_set( w, 2, w->atck_level + 59 ) ;
	}
}

static void pl29_sp75( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add_x( w ) ;
	if( w->cg_type == 1 ){
		w->routine_3 ++ ;
		pl_rate_clr_x( w ) ;
	}
}

static void pl29_sp76( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		pl_rate_clr( w ) ;
	}
	else pl_rate_add_x( w ) ;
	if( w->cg_type == 3 ){
		w->cg_type = 0 ;
		em->tobi_cnt = 0 ;
	}
	if( w->cg_prm != 0 ){
		if( w->chr_dir == 0 ) w->xyz.x.w.h -= w->cg_prm ;
		else w->xyz.x.w.h += w->cg_prm ;
		w->cg_prm = 0 ;
	}
	if( w->cg_type == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_x = 0x1c000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x90000 ;
		w->rate_gy = -0x6000 ;
		rate_x_dir( w ) ;
	}
}

static void pl29_sp77( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add( w ) ;
	if( w->rate_y <= 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 63 ) ;
	}
}

static void pl29_sp78( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add_y( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 = 6 ;
		w->jump_flag = 0 ;
		w->pl_atck_flag = 0 ;
		land_pos_set( w ) ;
		pl_rate_clr( w ) ;
		pl_char_set( w, 2, 64 ) ;
	}
}

/*==============================================================*/
/*			Deadly Rave											*/
/*==============================================================*/
static void pl29_sp8( PLAYER_WORK *w )
{
	static void ( *pl29_sp8_tbl[] )( PLAYER_WORK *w ) = {
		pl29_sp80,
		pl29_sp81,
		pl29_sp82,
		pl29_sp83,
		pl29_sp84,
		pl29_sp85,
		pl_suki_move,
	} ;

	pl29_sp8_tbl[w->routine_3]( w ) ;
}

static void pl29_sp80( PLAYER_WORK *w )
{
	PL29_LOCAL *lw = PL29_LW( w ) ;

	w->routine_3 ++ ;
	lw->rave_next_flag = 0 ;
	lw->rave_cnt = 0 ;
	w->atck_level = 2 ;
	combo_calc( w ) ;
	pl_rate_clr( w ) ;
	pl_char_set( w, 2, 65 ) ;
}

static void pl29_sp81( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 0, 72 ) ;
	}
}

static void pl29_sp82( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
}

static void pl29_sp83( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		w->timer0 = 40 ;
		w->rate_x = 0x68000 ;
		w->rate_gx = 0 ;
		rate_x_dir( w ) ;
	}
}

/* the rush, till it hits or its time ends */
static void pl29_sp84( PLAYER_WORK *w )
{
	pl_rate_add_x( w ) ;
	pl_char_move( w ) ;
	if( w->hit_flag ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		w->rate_x /= 4 ;
		super_time_set( w ) ;
		pl_char_set( w, 2, 68 ) ;
		return ;
	}
	if( -- w->timer0 == 0 ){
		w->routine_3 = 6 ;
		pl_char_set( w, 2, 67 ) ;
		pl_land_sd( w ) ;
	}
}

/* the blows, each as its button is pressed; the computer presses them all, then the end */
static void pl29_sp85( PLAYER_WORK *w )
{
	static Uint8 rave_char_tbl[8] = { 69, 70, 71, 72, 73, 74, 75, 76 } ;
	PL29_LOCAL *lw = PL29_LW( w ) ;

	pl_rate_add_x( w ) ;
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		pl_to_normal( w ) ;
	}
	else {
		if( w->pl_enemy_flag && w->cg_prm == 2 ){
			if( rave_sw_tbl[lw->rave_cnt] ) lw->rave_next_flag = 1 ;
			else {
				w->routine_3 = 0 ;
				w->pl_sp_kind = 9 ;
				return ;
			}
		}
		if( lw->rave_next_flag ){
			lw->rave_next_flag = 0 ;
			pl_char_set( w, 2, rave_char_tbl[lw->rave_cnt] ) ;
			lw->rave_cnt ++ ;
		}
	}
}

/*==============================================================*/
/*			The Deadly Rave's end								*/
/*==============================================================*/
static void pl29_sp9( PLAYER_WORK *w )
{
	static void ( *pl29_sp9_tbl[] )( PLAYER_WORK *w ) = {
		pl29_sp90,
		pl29_sp91,
		pl29_suki_move,
	} ;

	pl29_sp9_tbl[w->routine_3]( w ) ;
}

static void pl29_sp90( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, 66 ) ;
	w->atemi_disable = 1 ;
	Sys->akebono_timer = -1 ;
	pls29_set( w, 9, 0 ) ;
	pl_rate_clr( w ) ;
}

static void pl29_sp91( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 2 ){
		if( Sys->akebono_timer <= -1 ) Sys->akebono_timer = 0 ;
		w->routine_3 ++ ;
	}
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl29_spa( PLAYER_WORK *w )
{
	static void ( *pl29_spa_tbl[] )( PLAYER_WORK *w ) = {
		pl29_spa0,
		pl_suki_move,
	} ;

	pl29_spa_tbl[w->routine_3]( w ) ;
}

static void pl29_spa0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	w->pl_stand_flag = 0 ;
	provoke_gauge_up( w ) ;
	pl_char_set( w, 2, 0 ) ;
}

/*==============================================================*/
/*			The EX move, a Hard Edge							*/
/*==============================================================*/
static void pl29_spb( PLAYER_WORK *w )
{
	static void ( *pl29_spb_tbl[] )( PLAYER_WORK *w ) = {
		pl29_spb0,
		pl29_spb1,
		pl29_spb2,
		pl29_spb3,
		pl29_suki_move,
	} ;

	pl29_spb_tbl[w->routine_3]( w ) ;
}

static void pl29_spb0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_x = 0xa0000 ;
	w->rate_y = 0x5000 ;
	w->rate_gx = 0 ;
	w->rate_gy = -0x1000 ;
	rate_x_dir( w ) ;
	pl_char_set( w, 2, 77 ) ;
}

static void pl29_spb1( PLAYER_WORK *w )
{
	PL29_LOCAL *lw = PL29_LW( w ) ;

	pl_char_move( w ) ;
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		pls29_set( w, 4, 0 ) ;
	}
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		CpSnd_cm_vo_Req( w, 84 ) ;
		CpSnd_cm_vo_Req( w, 48 ) ;
		pls29_set( w, 5, 0 ) ;
		lw->shadow_timer = 1 ;
		lw->shadow_cnt = 3 ;
	}
}

static void pl29_spb2( PLAYER_WORK *w )
{
	PL29_LOCAL *lw = PL29_LW( w ) ;

	pl_char_move( w ) ;
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		w->pl_atck_flag = 0 ;
		w->rate_gx = w->chr_dir ? -0xc000 : 0xc000 ;
		pl_char_set( w, 2, 78 ) ;
	}
	else if( -- lw->shadow_timer == 0 ){
		lw->shadow_timer = 1 ;
		if( lw->shadow_cnt ) lw->shadow_cnt -- ;
		pls29_set( w, 6, lw->shadow_cnt ) ;
	}
}

static void pl29_spb3( PLAYER_WORK *w )
{
	PL29_LOCAL *lw = PL29_LW( w ) ;

	pl_rate_add_x( w ) ;
	pl_char_move( w ) ;
	switch( w->cg_type ){
	case 1 :
		w->routine_3 ++ ;
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
		break ;
	case 2 :
		w->cg_type = 0 ;
		pls29_set( w, 6, 3 ) ;
		pls29_set( w, 6, 4 ) ;
		pls29_set( w, 6, 5 ) ;
		break ;
	case 3 :
		w->cg_type = 0 ;
		pls29_set( w, 5, 1 ) ;
		break ;
	case 4 :
		if( -- lw->shadow_timer == 0 ){
			lw->shadow_timer = 1 ;
			if( lw->shadow_cnt ) lw->shadow_cnt -- ;
			pls29_set( w, 6, lw->shadow_cnt ) ;
		}
		break ;
	}
}

/****************************************************************/
/*			The throws											*/
/****************************************************************/
void pl29_nage( PLAYER_WORK *w )
{
	static void ( *pl29_nage_tbl[] )( PLAYER_WORK *w ) = {
		pl29_nage0,
		pl29_nage1,
		pl29_nage2,
	} ;

	pl29_nage_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl29_nage0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( !w->nage_status ){
		w->chr_dir ^= 1 ;
		pl_char_set( w, 2, 1 ) ;
	}
	else pl_char_set( w, 2, 2 ) ;
}

static void pl29_nage1( PLAYER_WORK *w )
{
	if( w->cg_type == 1 ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		if( w->nage_status == 0 ) catch_out( w, 73 ) ;
		else catch_out( w, 74 ) ;
	}
	else {
		pl_char_move( w ) ;
		if( w->cg_type == 2 ){
			w->cg_type = 0 ;
			if( !w->nage_status ){
				catch_dm_calc( w, 75 ) ;
				cam_shake_set( 0 ) ;
				ef_sp_gr_hit_set( w, 64, 0 ) ;
				pl_down3_sd( w ) ;
			}
			else {
				catch_dm_calc( w, 76 ) ;
				ef_phit_set( w, -36, 76 ) ;
			}
		}
	}
}

static void pl29_nage2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		if( !w->nage_status ) w->chr_dir ^= 1 ;
		pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}

/* a move's last step, his own: also over at the animation's mark 8 */
static void pl29_suki_move( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 || w->cg_type == 8 ){
		w->routine_0 = PL_FIGHT ;
		w->routine_1 = 0 ;
		w->routine_2 = 0 ;
		w->routine_3 = 1 ;
		land_pos_set( w ) ;
		pl_to_clr( w ) ;
		w->pl_stand_flag = 0 ;
	}
	else pl_char_move( w ) ;
}
