/* Shin Gouki (character 45): his win poses, entrance, normal attacks, special moves, super combos and
   throws, each a run of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"
#include "pl2d_def.h"

static void pl2d_win0( PLAYER_WORK *w ) ;
static void pl2d_win1( PLAYER_WORK *w ) ;
static void pl2d_win2( PLAYER_WORK *w ) ;
static void pl2d_win3( PLAYER_WORK *w ) ;
static void pl2d_win4( PLAYER_WORK *w ) ;
static void pl2d_win5( PLAYER_WORK *w ) ;
static void pl2d_appear0( PLAYER_WORK *w ) ;
static void pl2d_appear1( PLAYER_WORK *w ) ;
static void pl2d_nml_p00( PLAYER_WORK *w ) ;
static void pl2d_nml_p02( PLAYER_WORK *w ) ;
#ifdef CVS2_REV2
static void pl2d_nml_p03( PLAYER_WORK *w ) ;
#endif
static void pl2d_nml_k00( PLAYER_WORK *w ) ;
static void pl2d_sit_p00( PLAYER_WORK *w ) ;
static void pl2d_sit_k00( PLAYER_WORK *w ) ;
static void pl2d_jatck00( PLAYER_WORK *w ) ;
static void pl2d_jatck01( PLAYER_WORK *w ) ;
int cmd_gc2d_ck( PLAYER_WORK *w ) ;
static int cmd_kaireki_ck( PLAYER_WORK *w ) ;
static int cmd_syungoku_ck( PLAYER_WORK *w ) ;
static int cmd_sp_zanku_ck( PLAYER_WORK *w ) ;
static int cmd_sp_hadou_ck( PLAYER_WORK *w ) ;
static int cmd_reppa_ck( PLAYER_WORK *w ) ;
static int cmd_ashura_f_ck( PLAYER_WORK *w ) ;
static int cmd_ashura_ff_ck( PLAYER_WORK *w ) ;
static int cmd_ashura_b_ck( PLAYER_WORK *w ) ;
static int cmd_ashura_bf_ck( PLAYER_WORK *w ) ;
static int cmd_syoryu_ck( PLAYER_WORK *w ) ;
static int cmd_f_hadou_ck( PLAYER_WORK *w ) ;
static int cmd_hadou_ck( PLAYER_WORK *w ) ;
static int cmd_senpu_ck( PLAYER_WORK *w ) ;
static int cmd_utusemi_u_ck( PLAYER_WORK *w ) ;
static int cmd_utusemi_d_ck( PLAYER_WORK *w ) ;
static int cmd_provoke_ck( PLAYER_WORK *w ) ;
static void pl2d_sp00( PLAYER_WORK *w ) ;
static void pl2d_sp000( PLAYER_WORK *w ) ;
static void pl2d_sp001( PLAYER_WORK *w ) ;
static void pl2d_sp002( PLAYER_WORK *w ) ;
static void pl2d_sp003( PLAYER_WORK *w ) ;
static void pl2d_sp01( PLAYER_WORK *w ) ;
static void pl2d_sp010( PLAYER_WORK *w ) ;
static void pl2d_sp011( PLAYER_WORK *w ) ;
static void pl2d_sp02( PLAYER_WORK *w ) ;
static void pl2d_sp020( PLAYER_WORK *w ) ;
static void pl2d_sp021( PLAYER_WORK *w ) ;
static void pl2d_sp022( PLAYER_WORK *w ) ;
static void pl2d_sp023( PLAYER_WORK *w ) ;
static void pl2d_sp03( PLAYER_WORK *w ) ;
static void pl2d_sp030( PLAYER_WORK *w ) ;
static void pl2d_sp031( PLAYER_WORK *w ) ;
static void pl2d_sp032( PLAYER_WORK *w ) ;
static void pl2d_sp033( PLAYER_WORK *w ) ;
static void pl2d_sp03_e( PLAYER_WORK *w ) ;
static void pl2d_sp04( PLAYER_WORK *w ) ;
static void pl2d_sp040( PLAYER_WORK *w ) ;
static void pl2d_sp041( PLAYER_WORK *w ) ;
static void pl2d_sp042( PLAYER_WORK *w ) ;
static void pl2d_sp043( PLAYER_WORK *w ) ;
static void pl2d_sp4_land_set( PLAYER_WORK *w ) ;
static void pl2d_sp05( PLAYER_WORK *w ) ;
static void pl2d_sp050( PLAYER_WORK *w ) ;
static void pl2d_sp051( PLAYER_WORK *w ) ;
static void pl2d_sp052( PLAYER_WORK *w ) ;
static void pl2d_sp053( PLAYER_WORK *w ) ;
static void pl2d_sp06( PLAYER_WORK *w ) ;
static void pl2d_sp060( PLAYER_WORK *w ) ;
static void pl2d_sp061( PLAYER_WORK *w ) ;
static void pl2d_sp062( PLAYER_WORK *w ) ;
static void pl2d_sp063( PLAYER_WORK *w ) ;
static void pl2d_sp07( PLAYER_WORK *w ) ;
static void pl2d_sp070( PLAYER_WORK *w ) ;
static void pl2d_sp071( PLAYER_WORK *w ) ;
static void pl2d_sp072( PLAYER_WORK *w ) ;
static void pl2d_sp073( PLAYER_WORK *w ) ;
static void pl2d_sp074( PLAYER_WORK *w ) ;
static void pl2d_sp075( PLAYER_WORK *w ) ;
static void pl2d_sp08( PLAYER_WORK *w ) ;
static void pl2d_sp080( PLAYER_WORK *w ) ;
static void pl2d_sp081( PLAYER_WORK *w ) ;
static void pl2d_sp082( PLAYER_WORK *w ) ;
static void pl2d_sp09( PLAYER_WORK *w ) ;
static void pl2d_sp090( PLAYER_WORK *w ) ;
static void pl2d_sp091( PLAYER_WORK *w ) ;
static void pl2d_sp092( PLAYER_WORK *w ) ;
static void pl2d_sp093( PLAYER_WORK *w ) ;
static void pl2d_sp094( PLAYER_WORK *w ) ;
static void pl2d_sp09_land_set( PLAYER_WORK *w ) ;
static void pl2d_sp0a( PLAYER_WORK *w ) ;
static void pl2d_sp0a0( PLAYER_WORK *w ) ;
static void pl2d_sp0a1( PLAYER_WORK *w ) ;
static void pl2d_sp0a2( PLAYER_WORK *w ) ;
static void pl2d_sp0b( PLAYER_WORK *w ) ;
static void pl2d_sp0b0( PLAYER_WORK *w ) ;
static void pl2d_sp0b1( PLAYER_WORK *w ) ;
static void pl2d_sp0b2( PLAYER_WORK *w ) ;
static void pl2d_sp0b3( PLAYER_WORK *w ) ;
static void pl2d_sp0b3_ok( PLAYER_WORK *w ) ;
static void pl2d_sp0b3_ng( PLAYER_WORK *w ) ;
static void pl2d_sp0b4( PLAYER_WORK *w ) ;
static void pl2d_sp0b5( PLAYER_WORK *w ) ;
static void pl2d_sp0b7( PLAYER_WORK *w ) ;
static void pl2d_sp0c( PLAYER_WORK *w ) ;
static void pl2d_sp0c0( PLAYER_WORK *w ) ;
static void pl2d_sp0c1( PLAYER_WORK *w ) ;
static void pl2d_sp0e( PLAYER_WORK *w ) ;
static void pl2d_sp0e0( PLAYER_WORK *w ) ;
static void pl2d_sp0e2( PLAYER_WORK *w ) ;
static void pl2d_sp0e3( PLAYER_WORK *w ) ;
static void pl2d_sp12( PLAYER_WORK *w ) ;
static void pl2d_sp120( PLAYER_WORK *w ) ;
static void pl2d_sp121( PLAYER_WORK *w ) ;
static void pl2d_sp122( PLAYER_WORK *w ) ;
static void pl2d_sp123( PLAYER_WORK *w ) ;
static void pl2d_sp124( PLAYER_WORK *w ) ;
static void pl2d_sp125( PLAYER_WORK *w ) ;
static void pl2d_sp126( PLAYER_WORK *w ) ;
static void pl2d_nage0( PLAYER_WORK *w ) ;
static void pl2d_nage1( PLAYER_WORK *w ) ;
static void pl2d_nage2( PLAYER_WORK *w ) ;
static void pl2d_suki_sit( PLAYER_WORK *w ) ;


void pl2d_init( PLAYER_WORK *w )
{
	PL2D_LOCAL *lw = PL2D_LW( w ) ;

	if( w->pl_enemy_flag ) w->pl_nando = 31 ;
	lw->ko_mute_flag = 0 ;
	efct2d_set( w ) ;
	pls2d_set( w, 0 ) ;
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl2d_win( PLAYER_WORK *w )
{
	static void ( *pl2d_win_tbl[] )( PLAYER_WORK *w ) = {
		pl2d_win0,
		pl2d_win1,
		pl2d_win2,
		pl2d_win3,
		pl2d_win4,
		pl2d_win5,
	} ;

	pl2d_win_tbl[w->routine_3]( w ) ;
}

static void pl2d_win0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl2d_win1( PLAYER_WORK *w )
{
	if( !Sys->slow_timer0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* the pose, by the way it faces */
static void pl2d_win2( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, w->chr_dir + 44 ) ;
	w->chr_dir = 0 ;
}

static void pl2d_win3( PLAYER_WORK *w )
{
	if( w->cg_type != 0 ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->timer = 60 ;
		if( Rnd() & 1 ) CpSnd_pl_vo_Req( w, 19 ) ;
		else CpSnd_pl_vo_Req( w, 18 ) ;
	}
	pl_char_move( w ) ;
}

static void pl2d_win4( PLAYER_WORK *w )
{
	if( -- w->timer == 0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl2d_win5( PLAYER_WORK *w )
{
	score_wait_wait( w ) ;
	pl_char_move( w ) ;
}

/****************************************************************/
/*			The entrance										*/
/****************************************************************/
void pl2d_appear( PLAYER_WORK *w )
{
	static void ( *pl2d_appear_tbl[] )( PLAYER_WORK *w ) = {
		pl2d_appear0,
		pl2d_appear1,
	} ;

	pl2d_appear_tbl[w->routine_3]( w ) ;
}

/* by pl_id, and another as the computer's boss */
static void pl2d_appear0( PLAYER_WORK *w )
{
	if( w->pl_id == Sys->win_player ){
		pl_to_normal( w ) ;
		return ;
	}
	w->routine_3 ++ ;
	if( w->pl_enemy_flag ){
		pl_char_set( w, 0, w->pl_id + 82 ) ;
		pls2d_set( w, 3 ) ;
	}
	else pl_char_set( w, 0, w->pl_id + 80 ) ;
	if( w->pl_id == 0 ) w->chr_dir ^= 1 ;
}

static void pl2d_appear1( PLAYER_WORK *w )
{
	if( Sys->wait_appear_flag == 0 ){
		if( w->cg_end_flag < 0 ){
			w->routine_0 = PL_FIGHT ;
			w->routine_1 = 0 ;
			w->routine_2 = 0 ;
			w->routine_3 = 0 ;
			w->pl_appear_end = 0 ;
			w->chr_dir = w->pl_chr_dir ;
			pl_char_set( w, 0, 0 ) ;
		}
		else {
			pl_char_move( w ) ;
			if( w->cg_type ){
				w->cg_type = 0 ;
				w->chr_dir = w->pl_chr_dir ;
			}
		}
	}
}

/****************************************************************/
/*			The normal attacks									*/
/****************************************************************/
void pl2d_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl2d_nml_p00,
		pl_atck_move,
		pl2d_nml_p02,
#ifdef CVS2_REV2
		pl2d_nml_p03,
#endif
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl2d_nml_k00,
		pl_atck_move,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl2d_sit_p00,
		pl_atck_move,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl2d_sit_k00,
		pl_atck_move,
	} ;
	static void ( *j_tbl[] )( PLAYER_WORK *w ) = {
		pl2d_jatck00,
		pl2d_jatck01,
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

/* the punches, near or far, and forward with the medium a step */
static void pl2d_nml_p00( PLAYER_WORK *w )
{
	int chr_no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_target_dist < 32 ) chr_no = 0 ;
		else chr_no = 1 ;
		break ;
	case 1 :
		if( w->atck_lever & KEY_FORWARD ){
			w->routine_3 = 2 ;
			w->rate_x = 0x20000 ;
			w->rate_gx = 0 ;
			rate_x_dir( w ) ;
			chr_no = 30 ;
		}
		else if( w->em_target_dist < 48 ){
#ifdef CVS2_REV2
			w->routine_3 = 3 ;
#endif
			chr_no = 2 ;
		}
		else chr_no = 3 ;
		break ;
	case 2 :
		if( w->em_target_dist < 58 ) chr_no = 4 ;
		else chr_no = 5 ;
		break ;
	}
	pl_atck_nml( w, chr_no ) ;
}

static void pl2d_nml_p02( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else {
		if( w->cg_prm != 0 ) pl_rate_add_x( w ) ;
		pl_char_move( w ) ;
	}
}

#ifdef CVS2_REV2
/* the near middle punch on the Dreamcast: the heavy punch once it hits */
static void pl2d_nml_p03( PLAYER_WORK *w )
{
	Uint16 lev ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else if( !w->pl_enemy_flag && w->hit_flag ){
		if( w->chain_sw ){
			lev = w->chain_sw ;
			w->chain_sw = 0 ;
		}
		else lev = w->pl_sw_buff.on ;
		if( lev & KEY_HP && !( w->pl_sw_buff.new & KEY_LEVER ) ){
			w->routine_3 = 1 ;
			w->hit_flag = 0 ;
			pl_char_set( w, 3, 32 ) ;
		}
	}
}
#endif

/* the kicks, near or far */
static void pl2d_nml_k00( PLAYER_WORK *w )
{
	int chr_no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_target_dist < 48 ) chr_no = 6 ;
		else chr_no = 7 ;
		break ;
	case 1 :
		if( w->em_target_dist < 50 ) chr_no = 8 ;
		else chr_no = 9 ;
		break ;
	case 2 :
		if( w->em_target_dist < 52 ) chr_no = 10 ;
		else chr_no = 11 ;
		break ;
	}
	pl_atck_nml( w, chr_no ) ;
}

static void pl2d_sit_p00( PLAYER_WORK *w )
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

static void pl2d_sit_k00( PLAYER_WORK *w )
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

/* Tenma Kuujinkyaku: the kick down from a jump forward, set by pl2d_jatck_set */
static void pl2d_jatck00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_y = -0x4c000 ;
	if( w->chr_dir ) w->rate_x = 0x40000 ;
	else w->rate_x = -0x40000 ;
	w->rate_gx = 0 ;
	w->rate_gy = 0 ;
	pl2d_jatck01( w ) ;
}

static void pl2d_jatck01( PLAYER_WORK *w )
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
void pl2d_jatck_set( PLAYER_WORK *w )
{
	w->routine_3 = 3 ;
	if( w->atck_level == 1 && w->atck_kind && w->dir == 1 && w->atck_lever & KEY_DOWN
	 && w->land_pos + 64 < w->xyz.y.w.h ){
		w->atck_status = 2 ;
		w->routine_0 = 1 ;
		w->routine_1 = 0 ;
		w->routine_2 = 5 ;
		w->routine_3 = 0 ;
		pl_char_set( w, 3, 31 ) ;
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
void pl2d_special_ck( PLAYER_WORK *w )
{
	if( cmd_syungoku_ck( w ) ) return ;
	if( cmd_kaireki_ck( w ) ) return ;
	if( cmd_sp_zanku_ck( w ) ) return ;
	if( cmd_sp_hadou_ck( w ) ) return ;
	if( cmd_reppa_ck( w ) ) return ;
	if( cmd_ashura_f_ck( w ) ) return ;
	if( cmd_ashura_ff_ck( w ) ) return ;
	if( cmd_ashura_b_ck( w ) ) return ;
	if( cmd_ashura_bf_ck( w ) ) return ;
	if( cmd_syoryu_ck( w ) ) return ;
	if( cmd_f_hadou_ck( w ) ) return ;
	if( cmd_hadou_ck( w ) ) return ;
	if( cmd_senpu_ck( w ) ) return ;
	if( cmd_utusemi_u_ck( w ) ) return ;
	if( cmd_utusemi_d_ck( w ) ) return ;
	if( cmd_provoke_ck( w ) ) return ;
	if( cmd_gc2d_ck( w ) ) return ;
}

int cmd_gc2d_ck( PLAYER_WORK *w )
{
	if( w->gc_attack_ok == 1 && cmd_gc_check( w ) == 1 && pl_sp_ok_ck3( w ) == 1 ){
		w->pl_sp_kind = 6 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		w->atck_level = 1 ;
		pl_gc_set( w ) ;
		return 1 ;
	}
	return 0 ;
}

/* the drop from above, level 3 only */
static int cmd_kaireki_ck( PLAYER_WORK *w )
{
	if( cmd_6321463214k_check( w, &w->com_w[12] ) == 1 && super3_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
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

/* Shun Goku Satsu, level 3 only */
static int cmd_syungoku_ck( PLAYER_WORK *w )
{
	if( btn_aa6cd_check( w, &w->com_w[11] ) == 1 && super3_ck( w ) == 1 && pl_btn_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 11 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		w->atck_level = 2 ;
		pl_com_all_clr( w ) ;
		return 1 ;
	}
	return 0 ;
}

/* Tenma Gou Zankuu, in the air */
static int cmd_sp_zanku_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[9] ;

	if( cmd_236236p_check( w, cw ) == 1 && super_ck( w ) == 1 && !w->pl_shl_cnt && super_ok_ck2( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 9 ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Messatsu Gou Hadou */
static int cmd_sp_hadou_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[5] ;

	if( cmd_632163214p_check( w, cw ) == 1 && super_ck( w ) == 1 && !w->pl_shl_cnt && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Messatsu Gou Shoryu */
static int cmd_reppa_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[7] ;

	if( cmd_23623p_check( w, cw ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 7 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Ashura Senkuu forward, by the punches */
static int cmd_ashura_f_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[8] ;

	if( cmd_623p_check( w, cw ) != 1 || cmd_PP_check( w ) != 1 ) return 0 ;
	if( pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 8 ;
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
		w->pl_sp_kind = 8 ;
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
		w->pl_sp_kind = 8 ;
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
		w->pl_sp_kind = 8 ;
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

/* Gou Shoryuken */
static int cmd_syoryu_ck( PLAYER_WORK *w )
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

/* Shakunetsu Hadouken */
static int cmd_f_hadou_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[10] ;

	if( cmd_63214p_check( w, cw ) == 1 && !w->pl_shl_cnt && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 10 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Gou Hadouken, or Zankuu Hadouken in the air */
static int cmd_hadou_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[1] ;

	if( cmd_236p_check( w, cw ) == 1 && w->pl_shl_cnt == 0 ){
		if( w->jump_flag == 0 ){
			if( pl_sp_ok_ck( w ) == 1 ){
				pl_special_set( w ) ;
				w->pl_sp_kind = 1 ;
				w->chr_dir = w->pl_chr_dir ;
				w->pl_atck_flag = 1 ;
				pl_sp_punch( w, cw ) ;
				return 1 ;
			}
		}
		else if( pl_sp_ok_ck2( w ) == 1 ){
			pl_special_set( w ) ;
			w->pl_sp_kind = 4 ;
			w->pl_atck_flag = 1 ;
			pl_sp_punch( w, cw ) ;
			return 1 ;
		}
	}
	return 0 ;
}

/* Tatsumaki Zankuukyaku, on the ground or in the air */
static int cmd_senpu_ck( PLAYER_WORK *w )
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

/* the warp above the opponent, by the punches */
static int cmd_utusemi_u_ck( PLAYER_WORK *w )
{
	if( cmd_22p_check( w, &w->com_w[13] ) == 1 && cmd_PPP_check( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 13 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		return 1 ;
	}
	return 0 ;
}

/* the warp, by the kicks */
static int cmd_utusemi_d_ck( PLAYER_WORK *w )
{
	if( cmd_22k_check( w, &w->com_w[14] ) == 1 && cmd_KKK_check( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 14 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		return 1 ;
	}
	return 0 ;
}

/* the taunt */
static int cmd_provoke_ck( PLAYER_WORK *w )
{
	if( cmd_start_check( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 18 ;
		w->pl_atck_flag = 0 ;
		w->chr_dir = w->pl_chr_dir ;
		return 1 ;
	}
	return 0 ;
}

/****************************************************************/
/*			Whether the special move can be cancelled			*/
/****************************************************************/
int em2d_special_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 8 :
	case 15 :
	case 16 :
	case 17 :
		w->dir = w->chr_dir ^ w->em_dir ;
		if( w->atck_level == 0 ) w->atck_kind = 1 ;
		else w->atck_kind = 0 ;
		w->pl_atck_flag = 0 ;
		return 1 ;
	case 13 :
	case 14 :
	case 18 :
		w->pl_atck_flag = 0 ;
	case 0 :
	case 2 :
		return 1 ;
		break ;
	case 1 :
	case 10 :
		if( !w->pl_shl_cnt ) return 1 ;
		break ;
	case 4 :
		if( w->pl_shl_cnt ) break ;
		if( w->jump_flag ) return 1 ;
		break ;
	case 3 :
		if( w->jump_flag ) return 1 ;
		break ;
	case 5 :
		if( !w->pl_shl_cnt ) return em_super_ck( w ) ;
		break ;
	case 7 :
		return em_super_ck( w ) ;
	case 9 :
		if( w->pl_shl_cnt == 0 && w->jump_flag != 0 ) return em_super_ck( w ) ;
		break ;
	case 11 :
		w->pl_atck_flag = 0 ;
	case 12 :
		return em_super3_ck( w ) ;
	case 6 :
		break ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves									*/
/****************************************************************/
void pl2d_special( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl2d_sp00,
		pl2d_sp01,
		pl2d_sp02,
		pl2d_sp03,
		pl2d_sp04,
		pl2d_sp05,
		pl2d_sp06,
		pl2d_sp07,
		pl2d_sp08,
		pl2d_sp09,
		pl2d_sp0a,
		pl2d_sp0b,
		pl2d_sp12,
		pl2d_sp0e,
		pl2d_sp0e,
		pl2d_sp08,
		pl2d_sp08,
		pl2d_sp08,
		pl2d_sp0c,
	} ;

	tbl[w->pl_sp_kind]( w ) ;
}

/*==============================================================*/
/*			Gou Shoryuken										*/
/*==============================================================*/
static void pl2d_sp00( PLAYER_WORK *w )
{
	static void ( *pl2d_sp00_tbl[] )( PLAYER_WORK *w ) = {
		pl2d_sp000,
		pl2d_sp001,
		pl2d_sp002,
		pl2d_sp003,
		pl_suki_move,
	} ;

	pl2d_sp00_tbl[w->routine_3]( w ) ;
}

static void pl2d_sp000( PLAYER_WORK *w )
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

static void pl2d_sp001( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_jump_sd( w ) ;
		ef_jmp_set( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl2d_sp002( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( !w->rate_x ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl2d_sp003( PLAYER_WORK *w )
{
	pl_rate_add_y( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		w->pl_atck_flag = 0 ;
		pl_char_set( w, 2, w->atck_level + 3 ) ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			Gou Hadouken										*/
/*==============================================================*/
static void pl2d_sp01( PLAYER_WORK *w )
{
	static void ( *pl2d_sp01_tbl[] )( PLAYER_WORK *w ) = {
		pl2d_sp010,
		pl2d_sp011,
		pl_suki_move,
	} ;

	pl2d_sp01_tbl[w->routine_3]( w ) ;
}

static void pl2d_sp010( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 6 ) ;
}

static void pl2d_sp011( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		pshl2d_set( w, 0 ) ;
		w->pl_shl_cnt ++ ;
	}
}

/*==============================================================*/
/*			Tatsumaki Zankuukyaku								*/
/*==============================================================*/
static void pl2d_sp02( PLAYER_WORK *w )
{
	static void ( *pl2d_sp02_tbl[] )( PLAYER_WORK *w ) = {
		pl2d_sp020,
		pl2d_sp021,
		pl2d_sp022,
		pl2d_sp023,
		pl2d_suki_sit,
	} ;

	pl2d_sp02_tbl[w->routine_3]( w ) ;
}

static void pl2d_sp020( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->jump_flag = 1 ;
	w->sit_grd_req = 1 ;
	ef_jmp_set( w ) ;
	w->timer1 = 8 ;
	w->rate_y = 0x2ec00 ;
	w->rate_gy = -0x6000 ;
	w->rate_gx = 0 ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x28000 ;
		w->timer0 = 0 ;
		break ;
	case 1 :
		w->rate_x = 0x32000 ;
		w->timer0 = 2 ;
		break ;
	case 2 :
		w->rate_x = 0x3c000 ;
		w->timer0 = 3 ;
		break ;
	}
	rate_x_dir( w ) ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, 9 ) ;
}

/* the rise, for unk_1e's frames */
static void pl2d_sp021( PLAYER_WORK *w )
{
	pl_rate_add_x( w ) ;
	w->xyz.y.l += w->rate_y ;
	if( -- w->timer1 <= 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 10 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl2d_sp022( PLAYER_WORK *w )
{
	if( w->cg_type != 0 ){
		w->cg_type = 0 ;
		if( -- w->timer0 < 0 ){
			w->routine_3 ++ ;
			w->rate_y = -0x2000 ;
			w->rate_gy = -0x6000 ;
			pl_char_set( w, 2, 13 ) ;
			return ;
		}
	}
	pl_rate_add_x( w ) ;
	pl_char_move( w ) ;
}

static void pl2d_sp023( PLAYER_WORK *w )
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
/*			Tatsumaki Zankuukyaku in the air					*/
/*==============================================================*/
static void pl2d_sp03( PLAYER_WORK *w )
{
	static void ( *pl2d_sp03_tbl[] )( PLAYER_WORK *w ) = {
		pl2d_sp030,
		pl2d_sp031,
		pl2d_sp032,
		pl2d_sp033,
		pl2d_suki_sit,
	} ;

	pl2d_sp03_tbl[w->routine_3]( w ) ;
}

static void pl2d_sp030( PLAYER_WORK *w )
{
	Sint32 rate_add, acc ;	/* the speed it adds, and its change */

	rate_add = acc = 0 ;
	w->routine_3 ++ ;
	w->sit_grd_req = 1 ;
	if( w->rate_y >= 0 && w->xyz.y.w.h - w->land_pos > 40 ) w->rate_gy = -0x2000 ;
	if( w->rate_y >= 0 ){
		switch( w->atck_level ){
		case 0 :
			rate_add = 0x10000 ;
			break ;
		case 1 :
			rate_add = 0x18000 ;
			break ;
		case 2 :
			rate_add = 0x20000 ;
			break ;
		}
	}
	if( !w->rate_x ){
		if( w->chr_dir == 0 ) rate_add = -rate_add ;
	}
	else if( w->rate_x < 0 ) rate_add = -rate_add ;
	w->rate_x += rate_add ;
	w->rate_gx = acc ;
	super_add( w, 4 ) ;
	w->timer0 = 2 ;
	pl_char_set( w, 2, w->atck_level + 14 ) ;
}

static void pl2d_sp031( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		pl2d_sp03_e( w ) ;
		return ;
	}
	if( w->cg_type != 0 ){
		w->cg_type = 0 ;
		if( -- w->timer0 == 0 ){
			w->routine_3 ++ ;
			pl_char_set( w, 2, 13 ) ;
			return ;
		}
	}
	pl_char_move( w ) ;
}

static void pl2d_sp032( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		pl2d_sp03_e( w ) ;
		return ;
	}
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->rate_gy = -0x5000 ;
		pl_char_set( w, 0, 51 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl2d_sp033( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl2d_sp03_e( w ) ;
		return ;
	}
	pl_char_move( w ) ;
}

static void pl2d_sp03_e( PLAYER_WORK *w )
{
	w->routine_3 = 4 ;
	land_pos_set( w ) ;
	ef_gr_set( w, 0, 0 ) ;
	w->jump_flag = 0 ;
	w->pl_atck_flag = 0 ;
	pl_char_set( w, 2, 17 ) ;
}

/*==============================================================*/
/*			Zankuu Hadouken, in the air							*/
/*==============================================================*/
static void pl2d_sp04( PLAYER_WORK *w )
{
	static void ( *pl2d_sp04_tbl[] )( PLAYER_WORK *w ) = {
		pl2d_sp040,
		pl2d_sp041,
		pl2d_sp042,
		pl2d_sp043,
	} ;

	pl2d_sp04_tbl[w->routine_3]( w ) ;
}

static void pl2d_sp040( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_gx = 0 ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 18 ) ;
}

/* the shot: on cg_type 2 a first one, on 1 the last */
static void pl2d_sp041( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ) pl2d_sp4_land_set( w ) ;
	else {
		pl_char_move( w ) ;
		if( w->cg_type == 2 ){
			w->cg_type = 0 ;
			CpSnd_pl_vo_Req( w, 8 ) ;
			CpSnd_pl_vo_Req( w, 40 ) ;
			pshl2d_set( w, 1 ) ;
			w->pl_shl_cnt ++ ;
		}
		if( w->cg_type == 1 ){
			w->routine_3 ++ ;
			pshl2d_set( w, 1 ) ;
			w->pl_shl_cnt ++ ;
		}
	}
}

static void pl2d_sp042( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ) pl2d_sp4_land_set( w ) ;
	else if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->pl_atck_flag = 0 ;
		pl_char_set( w, 0, 51 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl2d_sp043( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ) pl2d_sp4_land_set( w ) ;
	else pl_char_move( w ) ;
}

static void pl2d_sp4_land_set( PLAYER_WORK *w )
{
	land_pos_set( w ) ;
	ef_gr_set( w, 0, 0 ) ;
	w->jump_flag = 0 ;
	w->pl_atck_flag = 0 ;
	pl_to_sit( w ) ;
}

/*==============================================================*/
/*			Messatsu Gou Hadou									*/
/*==============================================================*/
static void pl2d_sp05( PLAYER_WORK *w )
{
	static void ( *pl2d_sp05_tbl[] )( PLAYER_WORK *w ) = {
		pl2d_sp050,
		pl2d_sp051,
		pl2d_sp052,
		pl2d_sp053,
	} ;

	pl2d_sp05_tbl[w->routine_3]( w ) ;
}

static void pl2d_sp050( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	combo_calc( w ) ;
	pl_char_set( w, 2, 24 ) ;
}

static void pl2d_sp051( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->timer = 50 ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 30, 48 ) ;
	}
	pl_char_move( w ) ;
}

static void pl2d_sp052( PLAYER_WORK *w )
{
	if( -- w->timer <= 0 ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		shl_super_time_set( w ) ;
		pl_char_set( w, 2, w->atck_level + 25 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl2d_sp053( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else if( w->cg_type != 0 ){
		w->cg_type = 0 ;
		pshl2d_set( w, w->atck_level + 5 ) ;
		w->pl_shl_cnt ++ ;
	}
}

/*==============================================================*/
/*			The EX: a hop forward								*/
/*==============================================================*/
static void pl2d_sp06( PLAYER_WORK *w )
{
	static void ( *pl2d_sp06_tbl[] )( PLAYER_WORK *w ) = {
		pl2d_sp060,
		pl2d_sp061,
		pl2d_sp062,
		pl2d_sp063,
		pl_suki_move,
	} ;

	pl2d_sp06_tbl[w->routine_3]( w ) ;
}

static void pl2d_sp060( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_x = 0x60000 ;
	w->rate_y = 0x70000 ;
	w->rate_gx = -0x8000 ;
	w->rate_gy = -0x6000 ;
	rate_x_dir( w ) ;
	pl_char_set( w, 2, 47 ) ;
}

static void pl2d_sp061( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_jump_sd( w ) ;
		ef_jmp_set( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl2d_sp062( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( !w->rate_x ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl2d_sp063( PLAYER_WORK *w )
{
	pl_rate_add_y( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		w->pl_atck_flag = 0 ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 48 ) ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			Messatsu Gou Shoryu									*/
/*==============================================================*/
static void pl2d_sp07( PLAYER_WORK *w )
{
	static void ( *pl2d_sp07_tbl[] )( PLAYER_WORK *w ) = {
		pl2d_sp070,
		pl2d_sp071,
		pl2d_sp072,
		pl2d_sp073,
		pl2d_sp074,
		pl2d_sp075,
		pl_suki_move,
	} ;

	pl2d_sp07_tbl[w->routine_3]( w ) ;
}

static void pl2d_sp070( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->dir = 1 ;
	w->rate_x = 0x80000 ;
	w->rate_gx = -0x8000 ;
	rate_x_dir( w ) ;
	combo_calc( w ) ;
	pl_char_set( w, 2, w->atck_level + 28 ) ;
}

static void pl2d_sp071( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, -15, 54 ) ;
	}
	pl_char_move( w ) ;
}

/* the three rises: the first two by cg_type 2, the last by its sign */
static void pl2d_sp072( PLAYER_WORK *w )
{
	static Sint32 pl2d_sp072_tbl[] = {
		0x80000, 0x80000,
		0xc0000, 0xa0000,
		0xc0000, 0xa0000,
	} ;

	pl_char_move( w ) ;
	if( w->cg_type < 0 ){
		w->routine_3 ++ ;
		w->rate_gx = -0x8000 ;
		w->rate_gy = -0x6000 ;
		w->rate_x = pl2d_sp072_tbl[w->atck_level * 2] ;
		w->rate_y = pl2d_sp072_tbl[w->atck_level * 2 + 1] ;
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

static void pl2d_sp073( PLAYER_WORK *w )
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

static void pl2d_sp074( PLAYER_WORK *w )
{
	pl_rate_add_y( w ) ;
	if( w->rate_y < 0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl2d_sp075( PLAYER_WORK *w )
{
	pl_rate_add_y( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		w->pl_atck_flag = 0 ;
		pl_char_set( w, 2, w->atck_level + 31 ) ;
	}
	else if( !w->cg_type ) pl_char_move( w ) ;
}

/*==============================================================*/
/*			Ashura Senkuu										*/
/*==============================================================*/
static void pl2d_sp08( PLAYER_WORK *w )
{
	static void ( *pl2d_sp08_tbl[] )( PLAYER_WORK *w ) = {
		pl2d_sp080,
		pl2d_sp081,
		pl2d_sp082,
	} ;

	pl2d_sp08_tbl[w->routine_3]( w ) ;
}

static void pl2d_sp080( PLAYER_WORK *w )
{
	PL2D_LOCAL *lw = PL2D_LW( w ) ;

	w->routine_3 ++ ;
	w->orig_cancel_ng = 1 ;
	lw->ashura_flag = 1 ;
	w->pl_atck_flag = 0 ;
	if( w->atck_kind == 0 ) w->rate_x = 0xb8000 ;
	else w->rate_x = 0x80000 ;
	w->rate_gx = -0x3000 ;
	ef_zanzo_set( w, 3 ) ;
	pl_char_set( w, 2, 34 ) ;
}

static void pl2d_sp081( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl2d_sp082( w ) ;
	}
	else {
		w->xyz.x.w.h += w->cg_type ;
		pl_char_move( w ) ;
	}
}

/* the glide, dir's way, until it slows or reaches the screen's edge */
static void pl2d_sp082( PLAYER_WORK *w )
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

/*==============================================================*/
/*			Tenma Gou Zankuu									*/
/*==============================================================*/
static void pl2d_sp09( PLAYER_WORK *w )
{
	static void ( *pl2d_sp09_tbl[] )( PLAYER_WORK *w ) = {
		pl2d_sp090,
		pl2d_sp091,
		pl2d_sp092,
		pl2d_sp093,
		pl2d_sp094,
	} ;

	pl2d_sp09_tbl[w->routine_3]( w ) ;
}

static void pl2d_sp090( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_guard_req = 1 ;
	w->rate_gx = 0 ;
	combo_calc( w ) ;
	pl_char_set( w, 2, 35 ) ;
}

static void pl2d_sp091( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		shl_super_time_set( w ) ;
	}
	else if( w->cg_type == 1 && w->pl_special_req == 0 ){
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, -52, 44 ) ;
	}
}

static void pl2d_sp092( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		w->routine_3 ++ ;
		w->timer = 8 ;
		pshl2d_set( w, w->atck_level + 8 ) ;
		w->pl_shl_cnt ++ ;
	}
}

/* held still for timer's frames, then thrown back up by the shot */
static void pl2d_sp093( PLAYER_WORK *w )
{
	if( w->timer ){
		if( -- w->timer == 0 ){
			if( !w->chr_dir ){
				w->rate_x = 0x10000 ;
				w->rate_gx = -0x500 ;
			}
			else {
				w->rate_x = -0x10000 ;
				w->rate_gx = 0x500 ;
			}
			w->rate_y = 0x74000 ;
			w->rate_gy = -0x5000 ;
		}
	}
	else {
		pl_jump_sub( w ) ;
		if( land_pos_ck( w ) == 1 ){
			pl2d_sp09_land_set( w ) ;
			return ;
		}
		else if( w->cg_end_flag < 0 ){
			w->routine_3 ++ ;
			w->pl_atck_flag = 0 ;
			pl_char_set( w, 0, 51 ) ;
			return ;
		}
		pl_char_move( w ) ;
		return ;
	}
	pl_char_move( w ) ;
}

static void pl2d_sp094( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ) pl2d_sp09_land_set( w ) ;
}

static void pl2d_sp09_land_set( PLAYER_WORK *w )
{
	land_pos_set( w ) ;
	w->jump_flag = 0 ;
	ef_gr_set( w, 0, 0 ) ;
	pl_to_sit( w ) ;
}

/*==============================================================*/
/*			Shakunetsu Hadouken									*/
/*==============================================================*/
static void pl2d_sp0a( PLAYER_WORK *w )
{
	static void ( *pl2d_sp0a_tbl[] )( PLAYER_WORK *w ) = {
		pl2d_sp0a0,
		pl2d_sp0a1,
		pl2d_sp0a2,
		pl_suki_move,
	} ;

	pl2d_sp0a_tbl[w->routine_3]( w ) ;
}

static void pl2d_sp0a0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, 37 ) ;
}

static void pl2d_sp0a1( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 38 ) ;
	}
	pl_char_move( w ) ;
}

static void pl2d_sp0a2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		pshl2d_set( w, w->atck_level + 2 ) ;
		w->pl_shl_cnt ++ ;
	}
}

/*==============================================================*/
/*			Shun Goku Satsu										*/
/*==============================================================*/
static void pl2d_sp0b( PLAYER_WORK *w )
{
	static void ( *pl2d_sp0b_tbl[] )( PLAYER_WORK *w ) = {
		pl2d_sp0b0,
		pl2d_sp0b1,
		pl2d_sp0b2,
		pl2d_sp0b3,
		pl2d_sp0b4,
		pl2d_sp0b5,
		pl_suki_move,
		pl2d_sp0b7,
	} ;

	pl2d_sp0b_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl2d_sp0b0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->dir = w->chr_dir ;
	w->pl_atck_flag = 0 ;
	w->atck_level = 2 ;
	combo_calc( w ) ;
	pl_char_set( w, 2, 41 ) ;
}

static void pl2d_sp0b1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, -13, 101 ) ;
#ifdef CVS2_REV2
		w->rate_x = 0x80000 ;
#else
		w->rate_x = 0x48000 ;
#endif
		w->rate_gx = 0 ;
		rate_x_dir( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl2d_sp0b2( PLAYER_WORK *w )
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
static void pl2d_sp0b3( PLAYER_WORK *w )
{
	if( -- w->timer1 == 0 ) pl2d_sp0b3_ng( w ) ;
	else if( w->timer == 0 ){
		pl_rate_add_x( w ) ;
		if( ( w->dir == 0 && w->kabe_flag == 1 ) || ( w->dir == 1 && w->kabe_flag == 2 ) ) pl2d_sp0b3_ng( w ) ;
		else if( catch_check( w, 83 ) == 1 ) pl2d_sp0b3_ok( w ) ;
		else pl_char_move( w ) ;
	}
	else w->timer -- ;
}

static void pl2d_sp0b3_ok( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->timer1 = 30 ;
	pl_char_set( w, 2, 42 ) ;
	ok_catch( w ) ;
	pl_catch_sd( w ) ;
}

static void pl2d_sp0b3_ng( PLAYER_WORK *w )
{
	w->routine_3 = 7 ;
	w->timer = 8 ;
	pl_land_sd( w ) ;
	pl_char_set( w, 0, 0 ) ;
}

/* the screen goes dark */
static void pl2d_sp0b4( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( -- w->timer1 == 0 ){
		w->routine_3 ++ ;
		w->timer1 = 32 ;
		w->timer0 = 12 ;
		gouki_mp_on( ) ;
		pl_char_move( w ) ;
		CpSnd_pl_vo_Req( em, 23 ) ;
	}
}

/* the hits in the dark, timed by the tables, then the last one */
static void pl2d_sp0b5( PLAYER_WORK *w )
{
	static Sint8 sp0b_time_tbl[] = {
		2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
		4, 4, 4, 4, 4, 4, 4, 4, 8, 8, 16, 8, 8, 8, 16, 4,
	} ;
	static Sint8 sp0b_cnt_tbl[] = {
		0, 1, 0, 0, 1, 0, 1, 0, 0, 1, 0, 0, 1, 0, 1, 0,
		0, 1, 0, 1, 0, 0, 1, 0, 1, 0, 1, 0, 1, 0, 0, 1,
	} ;
	PLAYER_WORK *em = w->vs_player ;
	PL2D_LOCAL *lw = PL2D_LW( w ) ;
	Sint16 x, y ;

	if( w->timer1 == 0 ){
		if( -- w->timer0 <= 0 ){
			w->routine_3 ++ ;
			pl_char_move( w ) ;
			em->down_flag = 1 ;
			x = -( Rnd() & 31 ) - 48 ;
			y = +32 + ( Rnd() & 31 ) ;
			ef_phit_set( w, x, y ) ;
			catch_out2( w, 83 ) ;
			gouki_mp_off( em ) ;
			if( pl_finishes( em ) ){
				w->chr_dir = 0 ;
				w->routine_0 = PL_FIGHT ;
				w->routine_1 = 4 ;
				w->routine_2 = 2 ;
				w->routine_3 = 4 ;
				w->timer = 60 ;
				pl_char_set( w, 2, w->pl_chr_dir + 50 ) ;
				CpSnd_pl_vo_Req( w, 56 ) ;
				lw->ko_mute_flag = 1 ;
				pls2d_set( w, 7 ) ;
			}
			else {
				pls2d_set( w, 8 ) ;
				CpSnd_pl_vo_Req( w, 18 ) ;
			}
		}
	}
	else if( -- w->timer0 == 0 ){
		w->timer1 -- ;
		w->timer0 = sp0b_time_tbl[w->timer1] ;
		x = -( Rnd() & 31 ) - 48 ;
		y = +32 + ( Rnd() & 31 ) ;
		ef_phit_set( w, x, y ) ;
		catch_dm_calc( w, ( Sint16 )( sp0b_cnt_tbl[w->timer1] + 89 ) ) ;	/* the hit's number as a short */
	}
}

static void pl2d_sp0b7( PLAYER_WORK *w )
{
	if( -- w->timer == 0 ) pl_to_normal( w ) ;
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl2d_sp0c( PLAYER_WORK *w )
{
	static void ( *pl2d_sp0c_tbl[] )( PLAYER_WORK *w ) = {
		pl2d_sp0c0,
		pl2d_sp0c1,
	} ;

	pl2d_sp0c_tbl[w->routine_3]( w ) ;
}

static void pl2d_sp0c0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_stand_flag = 0 ;
	w->pl_atck_flag = 0 ;
	provoke_gauge_up( w ) ;
	pl_char_set( w, 2, 44 ) ;
}

static void pl2d_sp0c1( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else {
		if( w->cg_type != 0 ){
			w->cg_type = 0 ;
			cam_shake_set( 1 ) ;
		}
		pl_char_move( w ) ;
	}
}

/*==============================================================*/
/*			The warp: down twice and two buttons, to over the	*/
/*			opponent, and the drop onto it						*/
/*==============================================================*/
static void pl2d_sp0e( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl2d_sp0e0,
		pl_suki_move,	/* the vanish plays out */
		pl2d_sp0e2,
		pl2d_sp0e3,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl2d_sp0e0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	w->pl_stand_flag = 0 ;
	if( w->pl_sp_kind == 13 ) pl_char_set( w, 2, 52 ) ;
	else pl_char_set( w, 2, 53 ) ;
}

/* high over the opponent, a little behind it */
static void pl2d_sp0e2( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	w->routine_3 ++ ;
	pls2d_set( w, w->pl_sp_kind == 13 ? 1 : 2 ) ;
	pl_char_set( w, 2, 54 ) ;
	w->muteki_flag = 0 ;
	w->xyz = em->xyz ;
	w->xyz.y.w.h = w->land_pos + 192 ;
	w->chr_dir = w->pl_chr_dir ;
	if( w->chr_dir ) w->xyz.x.w.h -= 16 ;
	else w->xyz.x.w.h += 16 ;
	w->chr_dir = w->pl_chr_dir ;
	w->jump_flag = 1 ;
	w->rate_x = 0 ;
	w->rate_y = -0x4c000 ;
	w->rate_gx = 0 ;
	w->rate_gy = -0x5000 ;
}

static void pl2d_sp0e3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ) pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
#ifdef CVS2_REV2
		w->jump_flag = 0 ;
#endif
		land_pos_set( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_land_sd( w ) ;
		pl_char_set( w, 2, 55 ) ;
	}
}

/*==============================================================*/
/*			The drop from above, level 3: up out of sight, over	*/
/*			the opponent, and down into the ground				*/
/*==============================================================*/
static void pl2d_sp12( PLAYER_WORK *w )
{
	static void ( *pl2d_sp12_tbl[] )( PLAYER_WORK *w ) = {
		pl2d_sp120,
		pl2d_sp121,
		pl2d_sp122,
		pl2d_sp123,
		pl2d_sp124,
		pl2d_sp125,
		pl2d_sp126,
	} ;

	pl2d_sp12_tbl[w->routine_3]( w ) ;
}

static void pl2d_sp120( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->muteki_flag = 0 ;
	w->atck_level = 2 ;
	combo_calc( w ) ;
	pl_char_set( w, 2, 58 ) ;
}

static void pl2d_sp121( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_prm ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 5, 59 ) ;
		w->timer0 = 50 ;
	}
}

static void pl2d_sp122( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	if( -- w->timer0 <= 0 ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
		w->timer1 = 8 ;
		w->timer = 4 ;
		pls2d_set( w, 6 ) ;
		CpSnd_pl_vo_Req( w, 42 ) ;
		w->xyz = em->xyz ;
		w->xyz.y.w.h = w->land_pos + 192 ;
		w->chr_dir = w->pl_chr_dir ;
		if( w->chr_dir ) w->xyz.x.w.h -= 16 ;
		else w->xyz.x.w.h += 16 ;
		w->chr_dir = w->pl_chr_dir ;
		w->jump_flag = 1 ;
		w->rate_x = 0 ;
		w->rate_y = -0xe4000 ;
		w->rate_gx = 0 ;
		w->rate_gy = -0x5000 ;
		pl_char_set( w, 2, 56 ) ;
	}
}

/* kept over the opponent for timer1's frames */
static void pl2d_sp123( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( -- w->timer1 <= 0 ){
		w->routine_3 ++ ;
		pl_char_move( w ) ;
	}
	w->xyz = em->xyz ;
	w->xyz.y.w.h = w->land_pos + 192 ;
	w->chr_dir = w->pl_chr_dir ;
	if( w->chr_dir ) w->xyz.x.w.h -= 16 ;
	else w->xyz.x.w.h += 16 ;
	w->chr_dir = w->pl_chr_dir ;
}

static void pl2d_sp124( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->timer0 = 7 ;
		cam_shake_set( 1 ) ;
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_land_sd( w ) ;
		pl_char_set( w, 2, 57 ) ;
	}
}

/* the blow into the ground, by whether it hit */
static void pl2d_sp125( PLAYER_WORK *w )
{
	if( -- w->timer0 == 0 ){
		w->timer0 = 7 ;
		cam_shake_set( 1 ) ;
	}
	pl_char_move( w ) ;
	w->routine_3 ++ ;
	if( w->hit_flag == 1 ){
		CpSnd_pl_vo_Req( w, 44 ) ;
		pls2d_set( w, 4 ) ;
	}
	else pls2d_set( w, 5 ) ;
}

static void pl2d_sp126( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else {
		pl_char_move( w ) ;
		if( w->cg_type ){
			w->cg_type = 0 ;
			if( w->hit_flag != 1 ) pl_char_set( w, 2, 59 ) ;
		}
	}
}

/****************************************************************/
/*			The throw											*/
/****************************************************************/
void pl2d_nage( PLAYER_WORK *w )
{
	static void ( *pl2d_nage_tbl[] )( PLAYER_WORK *w ) = {
		pl2d_nage0,
		pl2d_nage1,
		pl2d_nage2,
	} ;

	pl2d_nage_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

/* by nage_status: 0 the punch's, else the kick's */
static void pl2d_nage0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( !w->nage_status ){
		w->chr_dir ^= 1 ;
		pl_char_set( w, 2, 45 ) ;
	}
	else {
		w->chr_dir ^= 1 ;
		pl_char_set( w, 2, 46 ) ;
	}
}

static void pl2d_nage1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		if( !w->nage_status ) catch_out( w, 62 ) ;
		else catch_out( w, 63 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl2d_nage2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->chr_dir ^= 1 ;
		pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}

/* the end of a move in the air: crouched once its frames are done */
static void pl2d_suki_sit( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_sit( w ) ;
	else pl_char_move( w ) ;
}
