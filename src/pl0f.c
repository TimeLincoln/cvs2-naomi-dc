/* Evil Ryu (character 15): his win poses, entrance, normal attacks, special moves, super combos and
   throw, each a run of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"
#include "pl0f_def.h"

static void pl0f_win0( PLAYER_WORK *w ) ;
static void pl0f_win1( PLAYER_WORK *w ) ;
static void pl0f_win2( PLAYER_WORK *w ) ;
static void pl0f_win3( PLAYER_WORK *w ) ;
static void pl0f_appear0( PLAYER_WORK *w ) ;
static void pl0f_appear1( PLAYER_WORK *w ) ;
static void pl0f_appear2( PLAYER_WORK *w ) ;
static void pl0f_appear3( PLAYER_WORK *w ) ;
static void pl0f_nml_p00( PLAYER_WORK *w ) ;
static void pl0f_nml_p02( PLAYER_WORK *w ) ;
#ifdef CVS2_REV2
static void pl0f_nml_p03( PLAYER_WORK *w ) ;
#endif
static void pl0f_nml_k00( PLAYER_WORK *w ) ;
static void pl0f_nml_k02( PLAYER_WORK *w ) ;
static void pl0f_sit_p00( PLAYER_WORK *w ) ;
static void pl0f_sit_k00( PLAYER_WORK *w ) ;
static void pl0f_jatck00( PLAYER_WORK *w ) ;
static void pl0f_jatck01( PLAYER_WORK *w ) ;
int cmd_gc0f_ck( PLAYER_WORK *w ) ;
static int com_pleasure( PLAYER_WORK *w ) ;
static int com_sp_syoryu( PLAYER_WORK *w ) ;
static int com_sp_hadou( PLAYER_WORK *w ) ;
static int com_ex_hadou( PLAYER_WORK *w ) ;
static int com_syoryu( PLAYER_WORK *w ) ;
static int com_ashura0( PLAYER_WORK *w ) ;
static int com_ashura0_n( PLAYER_WORK *w ) ;
static int com_ashura1( PLAYER_WORK *w ) ;
static int com_ashura1_n( PLAYER_WORK *w ) ;
static int com_fire_hadou( PLAYER_WORK *w ) ;
static int com_hadou( PLAYER_WORK *w ) ;
static int com_jp_senpu( PLAYER_WORK *w ) ;
static int com_senpu( PLAYER_WORK *w ) ;
static int com_provoke( PLAYER_WORK *w ) ;
static void pl0f_sp00( PLAYER_WORK *w ) ;
static void pl0f_sp000( PLAYER_WORK *w ) ;
static void pl0f_sp001( PLAYER_WORK *w ) ;
static void pl0f_sp002( PLAYER_WORK *w ) ;
static void pl0f_sp003( PLAYER_WORK *w ) ;
static void pl0f_sp01( PLAYER_WORK *w ) ;
static void pl0f_sp010( PLAYER_WORK *w ) ;
static void pl0f_sp011( PLAYER_WORK *w ) ;
static void pl0f_sp02( PLAYER_WORK *w ) ;
static void pl0f_sp020( PLAYER_WORK *w ) ;
static void pl0f_sp021( PLAYER_WORK *w ) ;
static void pl0f_sp022( PLAYER_WORK *w ) ;
static void pl0f_sp023( PLAYER_WORK *w ) ;
static void pl0f_sp03( PLAYER_WORK *w ) ;
static void pl0f_sp030( PLAYER_WORK *w ) ;
static void pl0f_sp031( PLAYER_WORK *w ) ;
static void pl0f_sp032( PLAYER_WORK *w ) ;
static void pl0f_sp033( PLAYER_WORK *w ) ;
static void pl0f_sp03_e( PLAYER_WORK *w ) ;
static void pl0f_sp04( PLAYER_WORK *w ) ;
static void pl0f_sp040( PLAYER_WORK *w ) ;
static void pl0f_sp041( PLAYER_WORK *w ) ;
static void pl0f_sp042( PLAYER_WORK *w ) ;
static void pl0f_sp043( PLAYER_WORK *w ) ;
static void pl0f_sp05( PLAYER_WORK *w ) ;
static void pl0f_sp050( PLAYER_WORK *w ) ;
static void pl0f_sp051( PLAYER_WORK *w ) ;
static void pl0f_sp052( PLAYER_WORK *w ) ;
static void pl0f_sp053( PLAYER_WORK *w ) ;
static void pl0f_sp054( PLAYER_WORK *w ) ;
static void pl0f_sp055( PLAYER_WORK *w ) ;
static void pl0f_sp06( PLAYER_WORK *w ) ;
static void pl0f_sp060( PLAYER_WORK *w ) ;
static void pl0f_sp061( PLAYER_WORK *w ) ;
static void pl0f_sp07( PLAYER_WORK *w ) ;
static void pl0f_sp070( PLAYER_WORK *w ) ;
static void pl0f_sp071( PLAYER_WORK *w ) ;
static void pl0f_sp072( PLAYER_WORK *w ) ;
static void pl0f_sp073( PLAYER_WORK *w ) ;
static void pl0f_sp073_ok( PLAYER_WORK *w ) ;
static void pl0f_sp073_ng( PLAYER_WORK *w ) ;
static void pl0f_sp074( PLAYER_WORK *w ) ;
static void pl0f_sp075( PLAYER_WORK *w ) ;
static void pl0f_sp077( PLAYER_WORK *w ) ;
static void pl0f_sp08( PLAYER_WORK *w ) ;
static void pl0f_sp080( PLAYER_WORK *w ) ;
static void pl0f_sp0a( PLAYER_WORK *w ) ;
static void pl0f_sp0a0( PLAYER_WORK *w ) ;
static void pl0f_sp0a1( PLAYER_WORK *w ) ;
static void pl0f_sp0a2( PLAYER_WORK *w ) ;
static void pl0f_sp0a3( PLAYER_WORK *w ) ;
static void pl0f_sp0a4( PLAYER_WORK *w ) ;
static void pl0f_sp0a6( PLAYER_WORK *w ) ;
static void pl0f_sp0a7( PLAYER_WORK *w ) ;
static void pl0f_sp0b( PLAYER_WORK *w ) ;
static void pl0f_sp0b0( PLAYER_WORK *w ) ;
static void pl0f_sp0b1( PLAYER_WORK *w ) ;
static void pl0f_sp0b2( PLAYER_WORK *w ) ;
static void pl0f_sp0b3( PLAYER_WORK *w ) ;
static void pl0f_sp0b4( PLAYER_WORK *w ) ;
static void pl0f_sp0b5( PLAYER_WORK *w ) ;
static void pl0f_sp0c( PLAYER_WORK *w ) ;
static void pl0f_sp0c0( PLAYER_WORK *w ) ;
static void pl0f_sp0c1( PLAYER_WORK *w ) ;
static void pl0f_sp0c2( PLAYER_WORK *w ) ;
static void pl0f_sp0c3( PLAYER_WORK *w ) ;
static void pl0f_sp0d( PLAYER_WORK *w ) ;
static void pl0f_sp0d0( PLAYER_WORK *w ) ;
static void pl0f_sp0e( PLAYER_WORK *w ) ;
static void pl0f_sp0e0( PLAYER_WORK *w ) ;
static void pl0f_sp0e1( PLAYER_WORK *w ) ;
static void pl0f_sp0e2( PLAYER_WORK *w ) ;
static void pl0f_sp0e3( PLAYER_WORK *w ) ;
static void pl0f_sp0f( PLAYER_WORK *w ) ;
static void pl0f_sp0f0( PLAYER_WORK *w ) ;
static void pl0f_sp0f1( PLAYER_WORK *w ) ;
static void pl0f_sp0f2( PLAYER_WORK *w ) ;
static void pl0f_sp0f3( PLAYER_WORK *w ) ;
static void pl0f_sp0f4( PLAYER_WORK *w ) ;
static void pl0f_sp0f_e( PLAYER_WORK *w ) ;
static void pl0f_nage0( PLAYER_WORK *w ) ;
static void pl0f_nage1( PLAYER_WORK *w ) ;
static void pl0f_nage2( PLAYER_WORK *w ) ;



void pl0f_init( PLAYER_WORK *w )
{
	efct0f_set( w ) ;
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl0f_win( PLAYER_WORK *w )
{
	static void ( *pl0f_win_tbl[] )( PLAYER_WORK *w ) = {
		pl0f_win0,
		pl0f_win1,
		pl0f_win2,
		pl0f_win3,
	} ;

	pl0f_win_tbl[w->routine_3]( w ) ;
}

static void pl0f_win0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl0f_win1( PLAYER_WORK *w )
{
	if( !Sys->slow_timer0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* the pose, by win_pause_no, with a word half the time */
static void pl0f_win2( PLAYER_WORK *w )
{
	static Uint8 win_chr_tbl[] = { 0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5, 0, 1, 2, 3 } ;

	w->routine_3 ++ ;
	switch( Rnd() & 1 ){
	case 0 :
		CpSnd_pl_vo_Req( w, 19 ) ;
		break ;
	}
	pl_char_set( w, 0, win_chr_tbl[w->win_pause_no] + 44 ) ;
}

static void pl0f_win3( PLAYER_WORK *w )
{
	score_wait_wait( w ) ;
}

/****************************************************************/
/*			The entrance										*/
/****************************************************************/
void pl0f_appear( PLAYER_WORK *w )
{
	static void ( *pl0f_appear_tbl[] )( PLAYER_WORK *w ) = {
		pl0f_appear0,
		pl0f_appear1,
		pl0f_appear2,
		pl0f_appear3,
	} ;

	pl0f_appear_tbl[w->routine_3]( w ) ;
}

static void pl0f_appear0( PLAYER_WORK *w )
{
	if( w->pl_id == Sys->win_player ){
		pl_to_normal( w ) ;
		return ;
	}
	w->routine_3 ++ ;
	pl_char_set( w, 0, 36 ) ;
}

/* one of three words, waited out */
static void pl0f_appear1( PLAYER_WORK *w )
{
	if( Sys->wait_appear_flag ) return ;
	w->routine_3 ++ ;
	switch( Rnd() % 3 ){
	case 0 :
		w->timer0 = pl_speech( w, 0 ) ;
		break ;
	case 1 :
		w->timer0 = pl_speech( w, 1 ) ;
		break ;
	case 2 :
		w->timer0 = pl_speech( w, 2 ) ;
		break ;
	}
	pl_char_move( w ) ;
}

static void pl0f_appear2( PLAYER_WORK *w )
{
	if( -- w->timer0 == 0 ) w->routine_3 ++ ;
	if( w->cg_type == 0 ) pl_char_move( w ) ;
}

static void pl0f_appear3( PLAYER_WORK *w )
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
void pl0f_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl0f_nml_p00,
		pl_atck_move,
		pl0f_nml_p02,
#ifdef CVS2_REV2
		pl0f_nml_p03,
#endif
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl0f_nml_k00,
		pl_atck_move,
		pl0f_nml_k02,
		pl_suki_move,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl0f_sit_p00,
		pl_atck_move,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl0f_sit_k00,
		pl_atck_move,
	} ;
	static void ( *j_tbl[] )( PLAYER_WORK *w ) = {
		pl0f_jatck00,
		pl0f_jatck01,
	} ;

	if( w->atck_status == 0 ){
		w->pl_stand_flag = 0 ;
		if( !w->atck_kind ) p_tbl[w->routine_3]( w ) ;
		else k_tbl[w->routine_3]( w ) ;
	}
	else if( w->atck_status == 1 ){
		w->pl_stand_flag = 1 ;
		if( !w->atck_kind ) cp_tbl[w->routine_3]( w ) ;
		else ck_tbl[w->routine_3]( w ) ;
	}
	else if( w->atck_status == 2 ) j_tbl[w->routine_3]( w ) ;
}

/* the punches, near or far; forward and the middle punch, a step in */
static void pl0f_nml_p00( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_target_dist < 32 ) no = 0 ;
		else no = 1 ;
		break ;
	case 1 :
		if( w->atck_lever & KEY_FORWARD ){
			w->routine_3 = 2 ;
			w->rate_x = 0x20000 ;
			w->rate_gx = 0 ;
			rate_x_dir( w ) ;
			no = 30 ;
		}
		else if( w->em_target_dist < 48 ){
#ifdef CVS2_REV2
			w->routine_3 = 3 ;
#endif
			no = 2 ;
		}
		else no = 3 ;
		break ;
	case 2 :
		if( w->em_target_dist < 58 ) no = 4 ;
		else no = 5 ;
		break ;
	}
	pl_atck_nml( w, no ) ;
}

static void pl0f_nml_p02( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else {
		if( w->cg_prm != 0 ) pl_rate_add_x( w ) ;
		pl_char_move( w ) ;
	}
}

#ifdef CVS2_REV2
/* the near middle punch on the Dreamcast: the heavy punch once it hits */
static void pl0f_nml_p03( PLAYER_WORK *w )
{
	Uint16 sw ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else if( !w->pl_enemy_flag && w->hit_flag ){
		if( w->chain_sw ){
			sw = w->chain_sw ;
			w->chain_sw = 0 ;
		}
		else sw = w->pl_sw_buff.on ;
		if( sw & KEY_HP && !( w->pl_sw_buff.new & KEY_LEVER ) ){
			w->routine_3 = 1 ;
			w->hit_flag = 0 ;
			pl_char_set( w, 3, 35 ) ;
		}
	}
}
#endif

/* the kicks, near or far; forward and the middle kick, a hop */
static void pl0f_nml_k00( PLAYER_WORK *w )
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
			w->rate_x = 0x36000 ;
			w->rate_y = 0x40000 ;
			w->rate_gx = 0 ;
			w->rate_gy = -0x6000 ;
			ef_jmp_set( w ) ;
			rate_x_dir( w ) ;
			no = 31 ;
		}
		else if( w->em_target_dist < 50 ) no = 8 ;
		else no = 9 ;
		break ;
	case 2 :
		if( w->em_target_dist < 52 ) no = 10 ;
		else no = 11 ;
		break ;
	}
	pl_atck_nml( w, no ) ;
}

/* the hop, to its landing */
static void pl0f_nml_k02( PLAYER_WORK *w )
{
	if( w->cg_type != 1 ){
		w->jump_flag = 1 ;
		pl_jump_sub( w ) ;
		if( land_pos_ck( w ) == 1 ){
			w->routine_3 ++ ;
			land_pos_set( w ) ;
			w->jump_flag = 0 ;
			w->pl_atck_flag = 0 ;
			pl_char_set( w, 3, 32 ) ;
		}
		else pl_char_move( w ) ;
	}
	else pl_char_move( w ) ;
}

static void pl0f_sit_p00( PLAYER_WORK *w )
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

static void pl0f_sit_k00( PLAYER_WORK *w )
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

/* the kick down from a jump forward, set by pl0f_jatck_set */
static void pl0f_jatck00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_y = -0x4c000 ;
	w->rate_x = 0x40000 ;
	w->rate_gx = 0 ;
	w->rate_gy = 0 ;
	rate_x_dir( w ) ;
	pl0f_jatck01( w ) ;
}

static void pl0f_jatck01( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ) pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		pl_land_set( w ) ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
	}
}

/****************************************************************/
/*			The attacks in the air								*/
/****************************************************************/
void pl0f_jatck_set( PLAYER_WORK *w )
{
	w->routine_3 = 3 ;
	if( w->atck_level == 1 && w->atck_kind && w->dir == 1 && w->atck_lever & KEY_DOWN && w->land_pos + 80 < w->xyz.y.w.h ){
		w->atck_status = 2 ;
		w->routine_0 = 1 ;
		w->routine_1 = 0 ;
		w->routine_2 = 5 ;
		w->routine_3 = 0 ;
		pl_char_set( w, 3, 33 ) ;
		return ;
	}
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
void pl0f_special_ck( PLAYER_WORK *w )
{
	if( com_pleasure( w ) ) return ;
	if( com_ex_hadou( w ) ) return ;
	if( com_sp_syoryu( w ) ) return ;
	if( com_sp_hadou( w ) ) return ;
	if( com_ashura0( w ) ) return ;
	if( com_ashura0_n( w ) ) return ;
	if( com_ashura1( w ) ) return ;
	if( com_ashura1_n( w ) ) return ;
	if( com_syoryu( w ) ) return ;
	if( com_fire_hadou( w ) ) return ;
	if( com_hadou( w ) ) return ;
	if( com_jp_senpu( w ) ) return ;
	if( com_senpu( w ) ) return ;
	if( com_provoke( w ) ) return ;
	if( cmd_gc0f_ck( w ) ) return ;
}

int cmd_gc0f_ck( PLAYER_WORK *w )
{
	if( w->gc_attack_ok == 1 && cmd_gc_check( w ) == 1 && pl_sp_ok_ck3( w ) == 1 ){
		w->pl_sp_kind = 8 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		w->atck_level = 1 ;
		pl_gc_set( w ) ;
		return 1 ;
	}
	return 0 ;
}

/* Shun Goku Satsu, level 3 only */
static int com_pleasure( PLAYER_WORK *w )
{
	if( btn_aa6cd_check( w, &w->com_w[7] ) == 1 && super3_ck( w ) == 1 && pl_btn_ck( w ) == 1 ){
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

/* Messatsu Gou Shoryu */
static int com_sp_syoryu( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[11] ;

	if( cmd_23623p_check( w, cw ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 11 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Shinkuu Hadouken, here by 6321463214 and a punch */
static int com_sp_hadou( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[4] ;

	if( cmd_632163214p_check( w, cw ) == 1 && super_ck( w ) == 1 && !w->pl_shl_cnt && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the same by a kick, level 3 only */
static int com_ex_hadou( PLAYER_WORK *w )
{
	if( cmd_632163214k_check( w, &w->com_w[14] ) == 1 && super3_ck( w ) == 1 && !w->pl_shl_cnt && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 14 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_com_all_clr( w ) ;
		return 1 ;
	}
	return 0 ;
}

/* Shoryuken */
static int com_syoryu( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[0] ;

	if( cmd_623p_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 0 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Ashura Senkuu forward, by the punches */
static int com_ashura0( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[12] ;

	if( cmd_623p_check( w, cw ) != 1 || cmd_PP_check( w ) != 1 ) return 0 ;
	if( pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 12 ;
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
static int com_ashura0_n( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[16] ;

	if( cmd_623k_check( w, cw ) != 1 || cmd_KK_check( w ) != 1 ) return 0 ;
	if( pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 12 ;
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
static int com_ashura1( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[17] ;

	if( cmd_421p_check( w, cw ) != 1 || cmd_PP_check( w ) != 1 ) return 0 ;
	if( pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 12 ;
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
static int com_ashura1_n( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[18] ;

	if( cmd_421k_check( w, cw ) != 1 || cmd_KK_check( w ) != 1 ) return 0 ;
	if( pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 12 ;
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

/* Shakunetsu Hadouken */
static int com_fire_hadou( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[9] ;

	if( cmd_41236p_check( w, cw ) == 1 && !w->pl_shl_cnt && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 9 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Hadouken */
static int com_hadou( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[1] ;

	if( cmd_236p_check( w, cw ) == 1 && !w->pl_shl_cnt && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 1 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* special move 15 by 63214 and a kick, in the air only */
static int com_jp_senpu( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[15] ;

	if( cmd_63214k_check( w, cw ) == 1 && w->jump_flag == 1 && pl_sp_ok_ck2( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 15 ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Tatsumaki Senpuukyaku, on the ground or in the air */
static int com_senpu( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[2] ;

	if( cmd_214k_check( w, cw ) == 1 ){
		if( !w->jump_flag ){
			if( pl_sp_ok_ck( w ) == 1 ){
				pl_special_set( w ) ;
				w->pl_sp_kind = 2 ;
				w->chr_dir = w->pl_chr_dir ;
				w->pl_atck_flag = 1 ;
				pl_sp_kick( w, cw ) ;
				return 1 ;
			}
		}
		else if( pl_sp_ok_ck2( w ) == 1 ){
			pl_special_set( w ) ;
			w->pl_sp_kind = 3 ;
			w->pl_atck_flag = 1 ;
			pl_sp_kick( w, cw ) ;
			return 1 ;
		}
	}
	return 0 ;
}

/* the taunt */
static int com_provoke( PLAYER_WORK *w )
{
	if( cmd_start_check( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 6 ;
		w->pl_atck_flag = 0 ;
		w->chr_dir = w->pl_chr_dir ;
		return 1 ;
	}
	return 0 ;
}

/****************************************************************/
/*			Whether the special move can be cancelled			*/
/****************************************************************/
int em0f_special_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 12 :
	case 16 :
	case 17 :
	case 18 :
		w->dir = w->chr_dir ^ w->em_dir ;
		if( w->atck_level == 0 ) w->atck_kind = 1 ;
		else w->atck_kind = 0 ;
		w->pl_atck_flag = 0 ;
		return 1 ;
		break ;
	case 6 :
		w->pl_atck_flag = 0 ;
	case 0 :
	case 2 :
		return 1 ;
		break ;
	case 3 :
		if( Rnd() & 1 ) w->pl_sp_kind = 15 ;
		return 1 ;
		break ;
	case 1 :
	case 9 :
		if( !w->pl_shl_cnt ) return 1 ;
		break ;
	case 4 :
		if( !w->pl_shl_cnt ) return em_super_ck( w ) ;
		else break ;
	case 14 :
		if( !w->pl_shl_cnt ) return em_super3_ck( w ) ;
		break ;
	case 7 :
		w->pl_atck_flag = 0 ;
		return em_super3_ck( w ) ;
		break ;
	case 11 :
		return em_super_ck( w ) ;
		break ;
	case 5 :
	case 8 :
	case 10 :
	case 13 :
	case 15 :
		break ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves									*/
/****************************************************************/
void pl0f_special( PLAYER_WORK *w )
{
	static void ( *pl0f_sp_tbl[] )( PLAYER_WORK *w ) = {
		pl0f_sp00,
		pl0f_sp01,
		pl0f_sp02,
		pl0f_sp03,
		pl0f_sp04,
		pl0f_sp05,
		pl0f_sp06,
		pl0f_sp07,
		pl0f_sp08,
		pl0f_sp01,
		pl0f_sp0a,
		pl0f_sp0b,
		pl0f_sp0c,
		pl0f_sp0d,
		pl0f_sp0e,
		pl0f_sp0f,
		pl0f_sp0c,
		pl0f_sp0c,
		pl0f_sp0c,
	} ;

	pl0f_sp_tbl[w->pl_sp_kind]( w ) ;
}

/*==============================================================*/
/*			Shoryuken											*/
/*==============================================================*/
static void pl0f_sp00( PLAYER_WORK *w )
{
	static void ( *pl0f_sp00_tbl[] )( PLAYER_WORK *w ) = {
		pl0f_sp000,
		pl0f_sp001,
		pl0f_sp002,
		pl0f_sp003,
		pl_suki_move,
	} ;

	pl0f_sp00_tbl[w->routine_3]( w ) ;
}

static void pl0f_sp000( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x40000 ;
		w->rate_y = 0x50000 ;
		break ;
	case 1 :
		w->rate_x = 0x60000 ;
		w->rate_y = 0x70000 ;
		break ;
	case 2 :
		w->rate_x = 0x80000 ;
		w->rate_y = 0x90000 ;
		break ;
	}
	w->rate_gx = -0x8000 ;
	w->rate_gy = -0x6000 ;
	rate_x_dir( w ) ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level ) ;
}

static void pl0f_sp001( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_jump_sd( w ) ;
		ef_jmp_set( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl0f_sp002( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( !w->rate_x ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl0f_sp003( PLAYER_WORK *w )
{
	pl_rate_add_y( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		w->pl_atck_flag = 0 ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 3 ) ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			Hadouken and Shakunetsu Hadouken					*/
/*==============================================================*/
static void pl0f_sp01( PLAYER_WORK *w )
{
	static void ( *pl0f_sp01_tbl[] )( PLAYER_WORK *w ) = {
		pl0f_sp010,
		pl0f_sp011,
		pl_suki_move,
	} ;

	pl0f_sp01_tbl[w->routine_3]( w ) ;
}

static void pl0f_sp010( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	if( w->pl_sp_kind == 1 ) no = 6 ;
	else no = 9 ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + no ) ;
}

static void pl0f_sp011( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		if( w->pl_sp_kind == 1 ) pshl0f_set( w, 0 ) ;
		else pshl0f_set( w, 1 ) ;
		w->pl_shl_cnt ++ ;
	}
}

/*==============================================================*/
/*			Tatsumaki Senpuukyaku								*/
/*==============================================================*/
static void pl0f_sp02( PLAYER_WORK *w )
{
	static void ( *pl0f_sp02_tbl[] )( PLAYER_WORK *w ) = {
		pl0f_sp020,
		pl0f_sp021,
		pl0f_sp022,
		pl0f_sp023,
		pl_suki_move,
	} ;

	pl0f_sp02_tbl[w->routine_3]( w ) ;
}

static void pl0f_sp020( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->sit_grd_req = 1 ;
	w->jump_flag = 1 ;
	w->rate_y = 0x40000 ;
	w->rate_gy = -0x6000 ;
	w->rate_gx = 0 ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x28000 ;
		w->timer0 = 0 ;
		break ;
	case 1 :
		w->rate_x = 0x32000 ;
		w->timer0 = 3 ;
		break ;
	case 2 :
		w->rate_x = 0x3c000 ;
		w->timer0 = 4 ;
		break ;
	}
	rate_x_dir( w ) ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, 12 ) ;
}

/* the rise, to its top */
static void pl0f_sp021( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( w->rate_y <= 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 13 ) ;
	}
	else pl_char_move( w ) ;
}

/* the turns, timer0 more of them */
static void pl0f_sp022( PLAYER_WORK *w )
{
	if( w->cg_type != 0 ){
		w->cg_type = 0 ;
		if( -- w->timer0 < 0 ){
			w->routine_3 ++ ;
			pl_char_set( w, 2, 16 ) ;
			return ;
		}
	}
	pl_rate_add_x( w ) ;
	pl_char_move( w ) ;
}

static void pl0f_sp023( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 0, 17 ) ;
	}
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			Tatsumaki Senpuukyaku in the air					*/
/*==============================================================*/
static void pl0f_sp03( PLAYER_WORK *w )
{
	static void ( *pl0f_sp03_tbl[] )( PLAYER_WORK *w ) = {
		pl0f_sp030,
		pl0f_sp031,
		pl0f_sp032,
		pl0f_sp033,
		pl_suki_move,
	} ;

	pl0f_sp03_tbl[w->routine_3]( w ) ;
}

static void pl0f_sp030( PLAYER_WORK *w )
{
	Sint32 spd, acc ;	/* the speed it adds, and its change */

	spd = acc = 0 ;
	w->routine_3 ++ ;
	w->sit_grd_req = 1 ;
	if( w->rate_y >= 0 && w->xyz.y.w.h - w->land_pos > 40 ) w->rate_gy = -0x2000 ;
	if( w->rate_y >= 0 ){
		switch( w->atck_level ){
		case 0 :
			spd = 0x10000 ;
			break ;
		case 1 :
			spd = 0x18000 ;
			break ;
		case 2 :
			spd = 0x20000 ;
			break ;
		}
	}
	if( !w->rate_x ){
		if( w->chr_dir == 0 ) spd = -spd ;
	}
	else if( w->rate_x < 0 ) spd = -spd ;
	w->rate_x += spd ;
	w->rate_gx = acc ;
	super_add( w, 4 ) ;
	w->timer0 = 2 ;
	pl_char_set( w, 2, w->atck_level + 17 ) ;
}

static void pl0f_sp031( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ) pl0f_sp03_e( w ) ;
	else if( w->cg_type != 0 ){
		w->cg_type = 0 ;
		if( -- w->timer0 == 0 ){
			w->routine_3 ++ ;
			pl_char_set( w, 2, 16 ) ;
		}
	}
}

static void pl0f_sp032( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ) pl0f_sp03_e( w ) ;
	else if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->rate_gy = -0x5000 ;
		pl_char_set( w, 0, 51 ) ;
	}
}

static void pl0f_sp033( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ) pl0f_sp03_e( w ) ;
}

static void pl0f_sp03_e( PLAYER_WORK *w )
{
	w->routine_3 = 4 ;
	land_pos_set( w ) ;
	pl_land_sd( w ) ;
	ef_gr_set( w, 0, 0 ) ;
	w->jump_flag = 0 ;
	w->pl_atck_flag = 0 ;
	pl_char_set( w, 2, 20 ) ;
}

/*==============================================================*/
/*			Shinkuu Hadouken									*/
/*==============================================================*/
static void pl0f_sp04( PLAYER_WORK *w )
{
	static void ( *pl0f_sp04_tbl[] )( PLAYER_WORK *w ) = {
		pl0f_sp040,
		pl0f_sp041,
		pl0f_sp042,
		pl0f_sp043,
	} ;

	pl0f_sp04_tbl[w->routine_3]( w ) ;
}

static void pl0f_sp040( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	combo_calc( w ) ;
	pl_char_set( w, 2, 29 ) ;
}

static void pl0f_sp041( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 10, 71 ) ;
	}
	pl_char_move( w ) ;
}

static void pl0f_sp042( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_prm ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		shl_super_time_set( w ) ;
	}
}

static void pl0f_sp043( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else if( w->cg_end_flag == 0 && w->cg_type != 0 ){
		w->cg_type = 0 ;
		pshl0f_set( w, w->atck_level + 2 ) ;
		w->pl_shl_cnt ++ ;
	}
}

/*==============================================================*/
/*			Shinkuu Tatsumaki Senpuukyaku, which no command starts	*/
/*==============================================================*/
static void pl0f_sp05( PLAYER_WORK *w )
{
	static void ( *pl0f_sp05_tbl[] )( PLAYER_WORK *w ) = {
		pl0f_sp050,
		pl0f_sp051,
		pl0f_sp052,
		pl0f_sp053,
		pl0f_sp054,
		pl0f_sp055,
		pl_suki_move,
	} ;

	pl0f_sp05_tbl[w->routine_3]( w ) ;
}

static void pl0f_sp050( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_x = 0 ;
	w->rate_gx = 0 ;
	w->rate_y = 0x40000 ;
	w->rate_gy = -0x6000 ;
	combo_calc( w ) ;
	pl_char_set( w, 2, 21 ) ;
}

static void pl0f_sp051( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 38, 29 ) ;
	}
	pl_char_move( w ) ;
}

static void pl0f_sp052( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
	}
}

/* the rise, to its top */
static void pl0f_sp053( PLAYER_WORK *w )
{
	if( w->cg_type == 0 ){
		if( !w->jump_flag ) ef_jmp_set( w ) ;
		w->jump_flag = 1 ;
		pl_rate_add_y( w ) ;
		if( w->rate_y < 0 ){
			w->routine_3 ++ ;
			w->timer = w->atck_level * 2 + 1 ;
			pl_char_set( w, 2, w->atck_level + 22 ) ;
		}
	}
	pl_char_move( w ) ;
}

/* timer more turns at the top, rising a little */
static void pl0f_sp054( PLAYER_WORK *w )
{
	if( w->cg_type != 0 ){
		w->cg_type = 0 ;
		if( -- w->timer == 0 ){
			w->routine_3 ++ ;
			pl_char_set( w, 2, w->atck_level + 25 ) ;
			return ;
		}
	}
	w->xyz.y.l += 0x2000 ;
	pl_char_move( w ) ;
}

static void pl0f_sp055( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		land_pos_set( w ) ;
		w->routine_3 ++ ;
		pl_char_set( w, 2, 28 ) ;
	}
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl0f_sp06( PLAYER_WORK *w )
{
	static void ( *pl0f_sp06_tbl[] )( PLAYER_WORK *w ) = {
		pl0f_sp060,
		pl0f_sp061,
	} ;

	pl0f_sp06_tbl[w->routine_3]( w ) ;
}

static void pl0f_sp060( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_stand_flag = 0 ;
	w->pl_atck_flag = 0 ;
	provoke_gauge_up( w ) ;
	pl_char_set( w, 2, 30 ) ;
}

static void pl0f_sp061( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else {
		if( w->cg_type != 0 ){
			w->cg_type = 0 ;
			cam_shake_set( 0 ) ;
		}
		pl_char_move( w ) ;
	}
}

/*==============================================================*/
/*			Shun Goku Satsu										*/
/*==============================================================*/
static void pl0f_sp07( PLAYER_WORK *w )
{
	static void ( *pl0f_sp07_tbl[] )( PLAYER_WORK *w ) = {
		pl0f_sp070,
		pl0f_sp071,
		pl0f_sp072,
		pl0f_sp073,
		pl0f_sp074,
		pl0f_sp075,
		pl_suki_move,
		pl0f_sp077,
	} ;

	pl0f_sp07_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl0f_sp070( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->dir = w->chr_dir ;
	w->pl_atck_flag = 0 ;
	w->atck_level = 2 ;
	combo_calc( w ) ;
	pl_char_set( w, 2, 43 ) ;
}

static void pl0f_sp071( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, -13, 101 ) ;
		w->rate_x = 0x48000 ;
		w->rate_gx = 0 ;
		rate_x_dir( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl0f_sp072( PLAYER_WORK *w )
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
static void pl0f_sp073( PLAYER_WORK *w )
{
	if( -- w->timer1 == 0 ) pl0f_sp073_ng( w ) ;
	else if( w->timer == 0 ){
		pl_rate_add_x( w ) ;
		if( ( w->dir == 0 && w->kabe_flag == 1 ) || ( w->dir == 1 && w->kabe_flag == 2 ) ) pl0f_sp073_ng( w ) ;
		else if( catch_check( w, 83 ) == 1 ) pl0f_sp073_ok( w ) ;
		else pl_char_move( w ) ;
	}
	else w->timer -- ;
}

static void pl0f_sp073_ok( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->timer1 = 16 ;
	pl_char_set( w, 2, 44 ) ;
	ok_catch( w ) ;
	pl_catch_sd( w ) ;
}

static void pl0f_sp073_ng( PLAYER_WORK *w )
{
	w->routine_3 = 7 ;
	w->timer = 8 ;
	pl_land_sd( w ) ;
	pl_char_set( w, 0, 0 ) ;
}

/* the screen goes dark */
static void pl0f_sp074( PLAYER_WORK *w )
{
	if( -- w->timer1 == 0 ){
		w->routine_3 ++ ;
		w->timer1 = 60 ;
		gouki_mp_on( ) ;
		pl_char_move( w ) ;
	}
}

/* the hits in the dark, then the last one */
static void pl0f_sp075( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;
	Sint16 x ;

	if( -- w->timer1 == 0 ){
		w->routine_3 ++ ;
		pl_char_move( w ) ;
		em->down_flag = 1 ;
		x = -( Rnd() & 31 ) - 48 ;
		ef_phit_set( w, x, +32 + ( Rnd() & 31 ) ) ;	/* +32 in a register of its own */
		catch_out2( w, 83 ) ;
		gouki_mp_off( em ) ;
		if( pl_finishes( em ) ){
			w->routine_0 = PL_FIGHT ;
			w->routine_1 = 4 ;
			w->routine_2 = 2 ;
			w->routine_3 = 3 ;
			pl_char_set( w, 2, 45 ) ;
			pl_char_move( w ) ;
			pls0f_set( w, 0 ) ;
		}
		else CpSnd_pl_vo_Req( w, 17 ) ;
	}
	else {
		w->timer ++ ;
		if( !( w->timer & 3 ) ){
			x = -( Rnd() & 31 ) - 48 ;
			ef_phit_set( w, x, +32 + ( Rnd() & 31 ) ) ;
			catch_dm_calc( w, ( Rnd() & 1 ) + 86 ) ;
		}
	}
}

static void pl0f_sp077( PLAYER_WORK *w )
{
	if( -- w->timer == 0 ) pl_to_normal( w ) ;
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			The EX												*/
/*==============================================================*/
static void pl0f_sp08( PLAYER_WORK *w )
{
	static void ( *pl0f_sp08_tbl[] )( PLAYER_WORK *w ) = {
		pl0f_sp080,
		pl_suki_move,
	} ;

	pl0f_sp08_tbl[w->routine_3]( w ) ;
}

static void pl0f_sp080( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, 48 ) ;
}

/*==============================================================*/
/*			Shin Shoryuken, which no command starts			*/
/*==============================================================*/
static void pl0f_sp0a( PLAYER_WORK *w )
{
	static void ( *pl0f_sp0a_tbl[] )( PLAYER_WORK *w ) = {
		pl0f_sp0a0,
		pl0f_sp0a1,
		pl0f_sp0a2,
		pl0f_sp0a3,
		pl0f_sp0a4,
		pl_suki_move,
		pl0f_sp0a6,
		pl0f_sp0a7,
		pl_suki_move,
	} ;

	pl0f_sp0a_tbl[w->routine_3]( w ) ;
}

static void pl0f_sp0a0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_level = 2 ;
	combo_calc( w ) ;
	pl_char_set( w, 2, 32 ) ;
}

static void pl0f_sp0a1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 27, 56 ) ;
	}
}

static void pl0f_sp0a2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		w->hit_flag = 0 ;
		w->rate_x = -0x80000 ;
		w->rate_gx = 0x8000 ;
		w->rate_y = 0xa0000 ;
		w->rate_gy = -0x6000 ;
		rate_x_dir( w ) ;
		super_time_set( w ) ;
		w->muteki_flag = 10 ;
	}
}

/* on a hit (hit_flag) the rise, else a leap off */
static void pl0f_sp0a3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type != 0 ){
		w->cg_type = 0 ;
		if( !w->hit_flag ){
			w->routine_3 = 6 ;
			w->jump_flag = 1 ;
			pl_char_set( w, 2, 34 ) ;
		}
	}
	else if( w->cg_prm ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
	}
}

static void pl0f_sp0a4( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( w->rate_x <= 0 ){
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
	}
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 2, 33 ) ;
	}
	pl_char_move( w ) ;
}

static void pl0f_sp0a6( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( !w->rate_x ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl0f_sp0a7( PLAYER_WORK *w )
{
	pl_rate_add_y( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		w->pl_atck_flag = 0 ;
		pl_char_set( w, 2, 35 ) ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			Messatsu Gou Shoryu									*/
/*==============================================================*/
static void pl0f_sp0b( PLAYER_WORK *w )
{
	static void ( *pl0f_sp0b_tbl[] )( PLAYER_WORK *w ) = {
		pl0f_sp0b0,
		pl0f_sp0b1,
		pl0f_sp0b2,
		pl0f_sp0b3,
		pl0f_sp0b4,
		pl0f_sp0b5,
		pl_suki_move,
	} ;

	pl0f_sp0b_tbl[w->routine_3]( w ) ;
}

static void pl0f_sp0b0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->dir = 1 ;
	w->rate_x = 0x80000 ;
	w->rate_gx = -0x8000 ;
	rate_x_dir( w ) ;
	combo_calc( w ) ;
	pl_char_set( w, 2, w->atck_level + 36 ) ;
}

static void pl0f_sp0b1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, -15, 54 ) ;
	}
	pl_char_move( w ) ;
}

/* the dashes by cg_type 2, then the rise by its sign */
static void pl0f_sp0b2( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[] = {
		0x80000, 0x80000,
		0xc0000, 0xa0000,
		0xc0000, 0xa0000,
	} ;

	pl_char_move( w ) ;
	if( w->cg_type < 0 ){
		w->routine_3 ++ ;
		w->rate_gx = -0x8000 ;
		w->rate_gy = -0x6000 ;
		w->rate_x = spd_tbl[w->atck_level * 2] ;
		w->rate_y = spd_tbl[w->atck_level * 2 + 1] ;
		rate_x_dir( w ) ;
		w->sjump_flag = 1 ;
		pl_jump_sd( w ) ;
		w->sjump_flag = 0 ;
		ef_jmp_set( w ) ;
		return ;
	}
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		w->rate_x = 0x80000 ;
		w->rate_gx = -0x8000 ;
		rate_x_dir( w ) ;
		pl_jump_sd( w ) ;
		ef_jmp_set( w ) ;
	}
	if( w->cg_type == 0 ){
		if( w->pl_special_req ){
			w->pl_special_req = 0 ;
			super_time_set( w ) ;
		}
		pl_rate_add_x( w ) ;
		if( !w->rate_x ){
			w->rate_x = 0 ;
			w->rate_gx = 0 ;
		}
	}
}

static void pl0f_sp0b3( PLAYER_WORK *w )
{
	if( !w->rate_x ){
		w->routine_3 ++ ;
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
	}
	else if( w->cg_type == 0 ){
		if( w->jump_flag == 0 ){
			w->jump_flag = 1 ;
			ef_jmp_set( w ) ;
		}
		pl_rate_add_y( w ) ;
	}
	pl_rate_add_x( w ) ;
	pl_char_move( w ) ;
}

static void pl0f_sp0b4( PLAYER_WORK *w )
{
	pl_rate_add_y( w ) ;
	if( w->rate_y < 0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl0f_sp0b5( PLAYER_WORK *w )
{
	pl_rate_add_y( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		w->pl_atck_flag = 0 ;
		pl_char_set( w, 2, w->atck_level + 39 ) ;
	}
	else if( !w->cg_type ) pl_char_move( w ) ;
}

/*==============================================================*/
/*			Ashura Senkuu										*/
/*==============================================================*/
static void pl0f_sp0c( PLAYER_WORK *w )
{
	static void ( *pl0f_sp0c_tbl[] )( PLAYER_WORK *w ) = {
		pl0f_sp0c0,
		pl0f_sp0c1,
		pl0f_sp0c2,
		pl0f_sp0c3,
	} ;

	pl0f_sp0c_tbl[w->routine_3]( w ) ;
}

static void pl0f_sp0c0( PLAYER_WORK *w )
{
	PL0F_LOCAL *lw = PL0F_LW( w ) ;

	w->routine_3 ++ ;
	lw->ashura_flag = 1 ;
	w->orig_cancel_ng = 1 ;
	w->pl_atck_flag = 0 ;
	w->rate_gx = -0x3000 ;
	if( w->atck_kind == 0 ) w->rate_x = 0xb8000 ;
	else w->rate_x = 0x80000 ;
	ef_zanzo_set( w, 3 ) ;
	pl_char_set( w, 2, 42 ) ;
}

static void pl0f_sp0c1( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl0f_sp0c2( w ) ;
	}
	else {
		w->xyz.x.w.h += w->cg_type ;
		pl_char_move( w ) ;
	}
}

/* the glide, dir's way, until it slows or reaches the screen's edge */
static void pl0f_sp0c2( PLAYER_WORK *w )
{
	Sint32 spd ;

	if( !w->dir ) w->xyz.x.l -= w->rate_x ;
	else w->xyz.x.l += w->rate_x ;
	w->rate_x += w->rate_gx ;
	w->chr_dir = w->pl_chr_dir ;
	if( ( w->dir == 0 && w->kabe_flag == 1 ) || ( w->dir == 1 && w->kabe_flag == 2 ) ){
		w->pl_oshi_prio = 1 ;
		w->routine_3 ++ ;
		w->timer = 10 ;
		pl_land_sd( w ) ;
		pl_char_set( w, 0, 0 ) ;
	}
	else {
		if( !w->atck_kind ) spd = 0x30000 ;
		else spd = 0x24000 ;
		if( w->rate_x <= spd ){
			w->routine_3 ++ ;
			w->timer = 10 ;
			pl_land_sd( w ) ;
			pl_char_set( w, 0, 0 ) ;
		}
		else pl_char_move( w ) ;
	}
}

static void pl0f_sp0c3( PLAYER_WORK *w )
{
	if( -- w->timer == 0 ){
		w->chr_dir = w->pl_chr_dir ;
		pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			Special move 13: a pose								*/
/*==============================================================*/
static void pl0f_sp0d( PLAYER_WORK *w )
{
	static void ( *pl0f_sp0d_tbl[] )( PLAYER_WORK *w ) = {
		pl0f_sp0d0,
		pl_suki_move,
	} ;

	pl0f_sp0d_tbl[w->routine_3]( w ) ;
}

static void pl0f_sp0d0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_stand_flag = 0 ;
	w->pl_atck_flag = 0 ;
	pl_char_set( w, 2, 31 ) ;
}

/*==============================================================*/
/*			The super combo by 6321463214 and a kick			*/
/*==============================================================*/
static void pl0f_sp0e( PLAYER_WORK *w )
{
	static void ( *pl0f_sp0e_tbl[] )( PLAYER_WORK *w ) = {
		pl0f_sp0e0,
		pl0f_sp0e1,
		pl0f_sp0e2,
		pl0f_sp0e3,
	} ;

	pl0f_sp0e_tbl[w->routine_3]( w ) ;
}

static void pl0f_sp0e0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_level = 2 ;
	combo_calc( w ) ;
	pl_char_set( w, 2, 49 ) ;
}

static void pl0f_sp0e1( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 10, 71 ) ;
	}
	pl_char_move( w ) ;
}

static void pl0f_sp0e2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_prm ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		shl_super_time_set( w ) ;
		w->pl_rensya_flag = 1 ;
	}
}

static void pl0f_sp0e3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else if( w->cg_end_flag == 0 && w->cg_type != 0 ){
		w->cg_type = 0 ;
		pshl0f_set( w, 5 ) ;
		w->pl_shl_cnt ++ ;
	}
}

/*==============================================================*/
/*			Special move 15: a flat Tatsumaki in the air		*/
/*==============================================================*/
static void pl0f_sp0f( PLAYER_WORK *w )
{
	static void ( *pl0f_sp0f_tbl[] )( PLAYER_WORK *w ) = {
		pl0f_sp0f0,
		pl0f_sp0f1,
		pl0f_sp0f2,
		pl0f_sp0f3,
		pl0f_sp0f4,
	} ;

	pl0f_sp0f_tbl[w->routine_3]( w ) ;
}

static void pl0f_sp0f0( PLAYER_WORK *w )
{
	Sint32 spd ;

	w->routine_3 ++ ;
	w->sit_grd_req = 1 ;
	switch( w->atck_level ){
	case 0 :
		w->timer0 = 0 ;
		spd = 0x50000 ;
		break ;
	case 1 :
		w->timer0 = 2 ;
		spd = 0x50000 ;
		break ;
	case 2 :
		w->timer0 = 3 ;
		spd = 0x50000 ;
		break ;
	}
	if( !w->rate_x ){
		if( w->chr_dir == 0 ) spd = -spd ;
	}
	else if( w->rate_x < 0 ) spd = -spd ;
	w->rate_x = spd ;
	w->rate_gx = 0 ;
	w->rate_y = spd = 0 ;
	w->rate_gy = spd ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 17 ) ;
}

static void pl0f_sp0f1( PLAYER_WORK *w )
{
	pl_rate_add_x( w ) ;
	pl_char_move( w ) ;
	if( w->cg_type != 0 ){
		w->cg_type = 0 ;
		if( -- w->timer0 <= 0 ) w->routine_3 ++ ;
	}
}

static void pl0f_sp0f2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add_x( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->rate_gy = -0x6000 ;
	}
}

static void pl0f_sp0f3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ) pl0f_sp0f_e( w ) ;
}

static void pl0f_sp0f4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_sit( w ) ;
}

static void pl0f_sp0f_e( PLAYER_WORK *w )
{
	w->routine_3 = 4 ;
	land_pos_set( w ) ;
	pl_land_sd( w ) ;
	ef_gr_set( w, 0, 0 ) ;
	w->jump_flag = 0 ;
	w->pl_atck_flag = 0 ;
	pl_char_set( w, 2, 20 ) ;
}

/****************************************************************/
/*			The throws											*/
/****************************************************************/
void pl0f_nage( PLAYER_WORK *w )
{
	static void ( *pl0f_nage_tbl[] )( PLAYER_WORK *w ) = {
		pl0f_nage0,
		pl0f_nage1,
		pl0f_nage2,
	} ;

	pl0f_nage_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

/* by nage_status: 0 the punch's, else the kick's */
static void pl0f_nage0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( !w->nage_status ){
		w->chr_dir ^= 1 ;
		pl_char_set( w, 2, 46 ) ;
	}
	else {
		w->chr_dir ^= 1 ;
		pl_char_set( w, 2, 47 ) ;
	}
}

static void pl0f_nage1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		if( !w->nage_status ) catch_out( w, 62 ) ;
		else catch_out( w, 63 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl0f_nage2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->chr_dir ^= 1 ;
		pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}
