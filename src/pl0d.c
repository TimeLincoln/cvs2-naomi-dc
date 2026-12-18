/* Akuma (character 13): his win poses, entrances, normal attacks, special moves, super combos and throw,
   each a run of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"
#include "pl0d_def.h"

static void pl0d_win0( PLAYER_WORK *w ) ;
static void pl0d_win1( PLAYER_WORK *w ) ;
static void pl0d_win2( PLAYER_WORK *w ) ;
static void pl0d_win3( PLAYER_WORK *w ) ;
static void pl0d_appear0( PLAYER_WORK *w ) ;
static void pl0d_appear1( PLAYER_WORK *w ) ;
static void pl0d_appear_2( PLAYER_WORK *w ) ;
static void pl0d_appear_3( PLAYER_WORK *w ) ;
static void pl0d_nml_p00( PLAYER_WORK *w ) ;
static void pl0d_nml_p02( PLAYER_WORK *w ) ;
static void pl0d_nml_k00( PLAYER_WORK *w ) ;
static void pl0d_sit_p00( PLAYER_WORK *w ) ;
static void pl0d_sit_k00( PLAYER_WORK *w ) ;
static void pl0d_jatck00( PLAYER_WORK *w ) ;
static void pl0d_jatck01( PLAYER_WORK *w ) ;
int cmd_gc0d_ck( PLAYER_WORK *w ) ;
static int cmd_syungoku_ck( PLAYER_WORK *w ) ;
static int cmd_sp_zanku_ck( PLAYER_WORK *w ) ;
static int cmd_sp_hadou_ck( PLAYER_WORK *w ) ;
static int cmd_reppa_ck( PLAYER_WORK *w ) ;
static int cmd_ashura_f_ck( PLAYER_WORK *w ) ;
static int cmd_ashura_ff_ck( PLAYER_WORK *w ) ;
static int cmd_ashura_b_ck( PLAYER_WORK *w ) ;
static int cmd_ashura_bf_ck( PLAYER_WORK *w ) ;
static int cmd_syoryu_ck( PLAYER_WORK *w ) ;
static int cmd_hyakki_ck( PLAYER_WORK *w ) ;
static int cmd_f_hadou_ck( PLAYER_WORK *w ) ;
static int cmd_hadou_ck( PLAYER_WORK *w ) ;
static int cmd_senpu_ck( PLAYER_WORK *w ) ;
static int cmd_tensin_ck( PLAYER_WORK *w ) ;
static int cmd_provoke_ck( PLAYER_WORK *w ) ;
static void pl0d_sp00( PLAYER_WORK *w ) ;
static void pl0d_sp000( PLAYER_WORK *w ) ;
static void pl0d_sp001( PLAYER_WORK *w ) ;
static void pl0d_sp002( PLAYER_WORK *w ) ;
static void pl0d_sp003( PLAYER_WORK *w ) ;
static void pl0d_sp01( PLAYER_WORK *w ) ;
static void pl0d_sp010( PLAYER_WORK *w ) ;
static void pl0d_sp011( PLAYER_WORK *w ) ;
static void pl0d_sp02( PLAYER_WORK *w ) ;
static void pl0d_sp020( PLAYER_WORK *w ) ;
static void pl0d_sp021( PLAYER_WORK *w ) ;
static void pl0d_sp022( PLAYER_WORK *w ) ;
static void pl0d_sp023( PLAYER_WORK *w ) ;
static void pl0d_sp03( PLAYER_WORK *w ) ;
static void pl0d_sp030( PLAYER_WORK *w ) ;
static void pl0d_sp031( PLAYER_WORK *w ) ;
static void pl0d_sp032( PLAYER_WORK *w ) ;
static void pl0d_sp033( PLAYER_WORK *w ) ;
static void pl0d_sp03_e( PLAYER_WORK *w ) ;
static void pl0d_sp04( PLAYER_WORK *w ) ;
static void pl0d_sp040( PLAYER_WORK *w ) ;
static void pl0d_sp041( PLAYER_WORK *w ) ;
static void pl0d_sp042( PLAYER_WORK *w ) ;
static void pl0d_sp043( PLAYER_WORK *w ) ;
static void pl0d_sp4_land_set( PLAYER_WORK *w ) ;
static void pl0d_sp05( PLAYER_WORK *w ) ;
static void pl0d_sp050( PLAYER_WORK *w ) ;
static void pl0d_sp051( PLAYER_WORK *w ) ;
static void pl0d_sp052( PLAYER_WORK *w ) ;
static void pl0d_sp053( PLAYER_WORK *w ) ;
static void pl0d_sp06( PLAYER_WORK *w ) ;
static void pl0d_sp060( PLAYER_WORK *w ) ;
static void pl0d_sp07( PLAYER_WORK *w ) ;
static void pl0d_sp070( PLAYER_WORK *w ) ;
static void pl0d_sp071( PLAYER_WORK *w ) ;
static void pl0d_sp072( PLAYER_WORK *w ) ;
static void pl0d_sp073( PLAYER_WORK *w ) ;
static void pl0d_sp074( PLAYER_WORK *w ) ;
static void pl0d_sp075( PLAYER_WORK *w ) ;
static void pl0d_sp08( PLAYER_WORK *w ) ;
static void pl0d_sp080( PLAYER_WORK *w ) ;
static void pl0d_sp081( PLAYER_WORK *w ) ;
static void pl0d_sp082( PLAYER_WORK *w ) ;
static void pl0d_sp083( PLAYER_WORK *w ) ;
static void pl0d_sp09( PLAYER_WORK *w ) ;
static void pl0d_sp090( PLAYER_WORK *w ) ;
static void pl0d_sp091( PLAYER_WORK *w ) ;
static void pl0d_sp092( PLAYER_WORK *w ) ;
static void pl0d_sp093( PLAYER_WORK *w ) ;
static void pl0d_sp094( PLAYER_WORK *w ) ;
static void pl0d_sp09_land_set( PLAYER_WORK *w ) ;
static void pl0d_sp0a( PLAYER_WORK *w ) ;
static void pl0d_sp0a0( PLAYER_WORK *w ) ;
static void pl0d_sp0a1( PLAYER_WORK *w ) ;
static void pl0d_sp0a2( PLAYER_WORK *w ) ;
static void pl0d_sp0b( PLAYER_WORK *w ) ;
static void pl0d_sp0b0( PLAYER_WORK *w ) ;
static void pl0d_sp0b1( PLAYER_WORK *w ) ;
static void pl0d_sp0b2( PLAYER_WORK *w ) ;
static void pl0d_sp0b3( PLAYER_WORK *w ) ;
static void pl0d_sp0b3_ok( PLAYER_WORK *w ) ;
static void pl0d_sp0b3_ng( PLAYER_WORK *w ) ;
static void pl0d_sp0b4( PLAYER_WORK *w ) ;
static void pl0d_sp0b5( PLAYER_WORK *w ) ;
static void pl0d_sp0b7( PLAYER_WORK *w ) ;
static void pl0d_sp0c( PLAYER_WORK *w ) ;
static void pl0d_sp0c0( PLAYER_WORK *w ) ;
static void pl0d_sp0c1( PLAYER_WORK *w ) ;
static void pl0d_sp0d( PLAYER_WORK *w ) ;
static void pl0d_sp0d0( PLAYER_WORK *w ) ;
static void pl0d_sp0d1( PLAYER_WORK *w ) ;
static void pl0d_sp0e( PLAYER_WORK *w ) ;
static void pl0d_sp0e0( PLAYER_WORK *w ) ;
static void pl0d_sp0e1( PLAYER_WORK *w ) ;
static void pl0d_sp0e2( PLAYER_WORK *w ) ;
static void pl0d_sp0e3( PLAYER_WORK *w ) ;
static void pl0d_sp0e_p_check( PLAYER_WORK *w ) ;
static void pl0d_sp0e_k_check( PLAYER_WORK *w ) ;
static void pl0d_sp0e4( PLAYER_WORK *w ) ;
static void pl0d_sp0e6( PLAYER_WORK *w ) ;
static void pl0d_sp0e7( PLAYER_WORK *w ) ;
static void pl0d_sp0e9( PLAYER_WORK *w ) ;
static void pl0d_sp0ec( PLAYER_WORK *w ) ;
static void pl0d_sp0ed( PLAYER_WORK *w ) ;
static void pl0d_sp0ee( PLAYER_WORK *w ) ;
static void pl0d_sp0ef( PLAYER_WORK *w ) ;
static void pl0d_sp0e11( PLAYER_WORK *w ) ;
static void pl0d_sp12( PLAYER_WORK *w ) ;
static void pl0d_sp120( PLAYER_WORK *w ) ;
static void pl0d_nage0( PLAYER_WORK *w ) ;
static void pl0d_nage1( PLAYER_WORK *w ) ;
static void pl0d_nage2( PLAYER_WORK *w ) ;
static void pl0d_suki_sit( PLAYER_WORK *w ) ;


void pl0d_init( PLAYER_WORK *w )
{
	efct0d_set( w ) ;
	pls0d_set( w, 0 ) ;
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl0d_win( PLAYER_WORK *w )
{
	static void ( *pl0d_win_tbl[] )( PLAYER_WORK *w ) = {
		pl0d_win0,
		pl0d_win1,
		pl0d_win2,
		pl0d_win3,
	} ;

	pl0d_win_tbl[w->routine_3]( w ) ;
}

static void pl0d_win0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->chr_dir = w->pl_chr_dir ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl0d_win1( PLAYER_WORK *w )
{
	if( !Sys->slow_timer0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* the pose, by win_pause_no */
static void pl0d_win2( PLAYER_WORK *w )
{
	static Uint8 win_chr_tbl[] = { 0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5, 0, 1, 2, 3 } ;

	w->routine_3 ++ ;
	pl_char_set( w, 0, win_chr_tbl[w->win_pause_no] + 44 ) ;
}

static void pl0d_win3( PLAYER_WORK *w )
{
	score_wait_wait( w ) ;
	if( w->cg_type != 0 ){
		w->cg_type = 0 ;
		pls0d_set( w, 2 ) ;
	}
}

/****************************************************************/
/*			The entrances										*/
/****************************************************************/
void pl0d_appear( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl0d_appear0,
		pl0d_appear1,
		pl0d_appear_2,
		pl0d_appear_3,
	} ;
	PLAYER_WORK *em = w->vs_player ;	/* not used */

	tbl[w->routine_3]( w ) ;
}

static void pl0d_appear0( PLAYER_WORK *w )
{
	if( w->pl_id == Sys->win_player ){
		pl_to_normal( w ) ;
		return ;
	}
	w->routine_3 ++ ;
	pl_char_set( w, 0, 36 ) ;
}

static void pl0d_appear1( PLAYER_WORK *w )
{
	if( Sys->wait_appear_flag ) return ;
	else if( w->cg_end_flag < 0 ){
		w->routine_0 = PL_FIGHT ;
		w->routine_1 = 0 ;
		w->routine_2 = 0 ;
		w->routine_3 = 0 ;
		w->pl_appear_end = 0 ;
		pl_char_set( w, 0, 0 ) ;
	}
	else pl_char_move( w ) ;
}

/* the other entrance, from step 2 */
static void pl0d_appear_2( PLAYER_WORK *w )
{
	if( w->pl_id == Sys->win_player ){
		pl_to_normal( w ) ;
		return ;
	}
	w->routine_3 ++ ;
	pl_char_set( w, 0, 80 ) ;
}

static void pl0d_appear_3( PLAYER_WORK *w )
{
	if( Sys->wait_appear_flag ) return ;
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
		if( w->cg_type ){
			w->cg_type = 0 ;
			pls0d_set( w, 3 ) ;
		}
	}
}

/****************************************************************/
/*			The normal attacks									*/
/****************************************************************/
void pl0d_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl0d_nml_p00,
		pl_atck_move,
		pl0d_nml_p02,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl0d_nml_k00,
		pl_atck_move,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl0d_sit_p00,
		pl_atck_move,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl0d_sit_k00,
		pl_atck_move,
	} ;
	static void ( *j_tbl[] )( PLAYER_WORK *w ) = {
		pl0d_jatck00,
		pl0d_jatck01,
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
static void pl0d_nml_p00( PLAYER_WORK *w )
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
		else if( w->em_target_dist < 48 ) no = 2 ;
		else no = 3 ;
		break ;
	case 2 :
		if( w->em_target_dist < 58 ) no = 4 ;
		else no = 5 ;
		break ;
	}
	pl_atck_nml( w, no ) ;
}

static void pl0d_nml_p02( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else {
		if( w->cg_prm != 0 ) pl_rate_add_x( w ) ;
		pl_char_move( w ) ;
	}
}

/* the kicks, near or far */
static void pl0d_nml_k00( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_target_dist < 48 ) no = 6 ;
		else no = 7 ;
		break ;
	case 1 :
		if( w->em_target_dist < 50 ) no = 8 ;
		else no = 9 ;
		break ;
	case 2 :
		if( w->em_target_dist < 52 ) no = 10 ;
		else no = 11 ;
		break ;
	}
	pl_atck_nml( w, no ) ;
}

static void pl0d_sit_p00( PLAYER_WORK *w )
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

static void pl0d_sit_k00( PLAYER_WORK *w )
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

/* Tenma Kuujinkyaku: the kick down from a jump forward, set by pl0d_jatck_set */
static void pl0d_jatck00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_y = -0x4c000 ;
	if( w->chr_dir ) w->rate_x = 0x40000 ;
	else w->rate_x = -0x40000 ;
	w->rate_gx = 0 ;
	w->rate_gy = 0 ;
	pl0d_jatck01( w ) ;
}

static void pl0d_jatck01( PLAYER_WORK *w )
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
void pl0d_jatck_set( PLAYER_WORK *w )
{
	if( w->atck_level == 1 && w->atck_kind && w->dir == 1 && w->atck_lever & KEY_DOWN
	 && w->land_pos + 80 < w->xyz.y.w.h ){
		w->atck_status = 2 ;
		w->routine_0 = 1 ;
		w->routine_1 = 0 ;
		w->routine_2 = 5 ;
		w->routine_3 = 0 ;
		pl_char_set( w, 3, 31 ) ;
		return ;
	}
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
void pl0d_special_ck( PLAYER_WORK *w )
{
	if( cmd_syungoku_ck( w ) ) return ;
	if( cmd_sp_zanku_ck( w ) ) return ;
	if( cmd_sp_hadou_ck( w ) ) return ;
	if( cmd_reppa_ck( w ) ) return ;
	if( cmd_ashura_f_ck( w ) ) return ;
	if( cmd_ashura_ff_ck( w ) ) return ;
	if( cmd_ashura_b_ck( w ) ) return ;
	if( cmd_ashura_bf_ck( w ) ) return ;
	if( cmd_syoryu_ck( w ) ) return ;
	if( cmd_hyakki_ck( w ) ) return ;
	if( cmd_f_hadou_ck( w ) ) return ;
	if( cmd_hadou_ck( w ) ) return ;
	if( cmd_senpu_ck( w ) ) return ;
	if( cmd_tensin_ck( w ) ) return ;
	if( cmd_provoke_ck( w ) ) return ;
	if( cmd_gc0d_ck( w ) ) return ;
}

int cmd_gc0d_ck( PLAYER_WORK *w )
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

/* Hyakki Shuu */
static int cmd_hyakki_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[14] ;

	if( cmd_623k_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 14 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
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

/* Zenpou Tenshin, the roll forward */
static int cmd_tensin_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[13] ;

	if( cmd_214p_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 13 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the taunt */
static int cmd_provoke_ck( PLAYER_WORK *w )
{
	if( cmd_start_check( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 12 ;
		w->pl_atck_flag = 0 ;
		w->chr_dir = w->pl_chr_dir ;
		return 1 ;
	}
	return 0 ;
}

/****************************************************************/
/*			Whether the special move can be cancelled			*/
/****************************************************************/
int em0d_special_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 8 :
	case 15 :
		w->dir = w->chr_dir ^ w->em_dir ;
		if( w->atck_level == 0 ) w->atck_kind = 1 ;
		else w->atck_kind = 0 ;
		w->pl_atck_flag = 0 ;
		return 1 ;
	case 12 :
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
		return em_super3_ck( w ) ;
	case 6 :
	case 13 :
	case 14 :
		break ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves									*/
/****************************************************************/
void pl0d_special( PLAYER_WORK *w )
{
	static void ( *pl0d_sp_tbl[] )( PLAYER_WORK *w ) = {
		pl0d_sp00,
		pl0d_sp01,
		pl0d_sp02,
		pl0d_sp03,
		pl0d_sp04,
		pl0d_sp05,
		pl0d_sp06,
		pl0d_sp07,
		pl0d_sp08,
		pl0d_sp09,
		pl0d_sp0a,
		pl0d_sp0b,
		pl0d_sp0c,
		pl0d_sp0d,
		pl0d_sp0e,
		pl0d_sp08,
		pl0d_sp08,
		pl0d_sp08,
		pl0d_sp12,
	} ;

	pl0d_sp_tbl[w->pl_sp_kind]( w ) ;
}

/*==============================================================*/
/*			Gou Shoryuken										*/
/*==============================================================*/
static void pl0d_sp00( PLAYER_WORK *w )
{
	static void ( *pl0d_sp00_tbl[] )( PLAYER_WORK *w ) = {
		pl0d_sp000,
		pl0d_sp001,
		pl0d_sp002,
		pl0d_sp003,
		pl_suki_move,
	} ;

	pl0d_sp00_tbl[w->routine_3]( w ) ;
}

static void pl0d_sp000( PLAYER_WORK *w )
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

static void pl0d_sp001( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_jump_sd( w ) ;
		ef_jmp_set( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl0d_sp002( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( !w->rate_x ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl0d_sp003( PLAYER_WORK *w )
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
static void pl0d_sp01( PLAYER_WORK *w )
{
	static void ( *pl0d_sp01_tbl[] )( PLAYER_WORK *w ) = {
		pl0d_sp010,
		pl0d_sp011,
		pl_suki_move,
	} ;

	pl0d_sp01_tbl[w->routine_3]( w ) ;
}

static void pl0d_sp010( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 6 ) ;
}

static void pl0d_sp011( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		pshl0d_set( w, 0 ) ;
		w->pl_shl_cnt ++ ;
	}
}

/*==============================================================*/
/*			Tatsumaki Zankuukyaku								*/
/*==============================================================*/
static void pl0d_sp02( PLAYER_WORK *w )
{
	static void ( *pl0d_sp02_tbl[] )( PLAYER_WORK *w ) = {
		pl0d_sp020,
		pl0d_sp021,
		pl0d_sp022,
		pl0d_sp023,
		pl0d_suki_sit,
	} ;

	pl0d_sp02_tbl[w->routine_3]( w ) ;
}

static void pl0d_sp020( PLAYER_WORK *w )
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
static void pl0d_sp021( PLAYER_WORK *w )
{
	pl_rate_add_x( w ) ;
	w->xyz.y.l += w->rate_y ;
	if( -- w->timer1 <= 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 10 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl0d_sp022( PLAYER_WORK *w )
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

static void pl0d_sp023( PLAYER_WORK *w )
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
static void pl0d_sp03( PLAYER_WORK *w )
{
	static void ( *pl0d_sp03_tbl[] )( PLAYER_WORK *w ) = {
		pl0d_sp030,
		pl0d_sp031,
		pl0d_sp032,
		pl0d_sp033,
		pl0d_suki_sit,
	} ;

	pl0d_sp03_tbl[w->routine_3]( w ) ;
}

static void pl0d_sp030( PLAYER_WORK *w )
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
	pl_char_set( w, 2, w->atck_level + 14 ) ;
}

static void pl0d_sp031( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		pl0d_sp03_e( w ) ;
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

static void pl0d_sp032( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		pl0d_sp03_e( w ) ;
		return ;
	}
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->rate_gy = -0x5000 ;
		pl_char_set( w, 0, 51 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl0d_sp033( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl0d_sp03_e( w ) ;
		return ;
	}
	pl_char_move( w ) ;
}

static void pl0d_sp03_e( PLAYER_WORK *w )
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
static void pl0d_sp04( PLAYER_WORK *w )
{
	static void ( *pl0d_sp04_tbl[] )( PLAYER_WORK *w ) = {
		pl0d_sp040,
		pl0d_sp041,
		pl0d_sp042,
		pl0d_sp043,
		pl0d_suki_sit,
	} ;

	pl0d_sp04_tbl[w->routine_3]( w ) ;
}

static void pl0d_sp040( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_gx = 0 ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 18 ) ;
}

static void pl0d_sp041( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ) pl0d_sp4_land_set( w ) ;
	else {
		pl_char_move( w ) ;
		if( w->cg_type == 1 ){
			w->routine_3 ++ ;
			pshl0d_set( w, 1 ) ;
			w->pl_shl_cnt ++ ;
		}
	}
}

static void pl0d_sp042( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ) pl0d_sp4_land_set( w ) ;
	else if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->pl_atck_flag = 0 ;
		pl_char_set( w, 0, 51 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl0d_sp043( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ) pl0d_sp4_land_set( w ) ;
	else pl_char_move( w ) ;
}

static void pl0d_sp4_land_set( PLAYER_WORK *w )
{
	land_pos_set( w ) ;
	ef_gr_set( w, 0, 0 ) ;
	w->jump_flag = 0 ;
	w->pl_atck_flag = 0 ;
	w->routine_3 = 4 ;
	pl_char_set( w, 2, w->atck_level + 21 ) ;
}

/*==============================================================*/
/*			Messatsu Gou Hadou									*/
/*==============================================================*/
static void pl0d_sp05( PLAYER_WORK *w )
{
	static void ( *pl0d_sp05_tbl[] )( PLAYER_WORK *w ) = {
		pl0d_sp050,
		pl0d_sp051,
		pl0d_sp052,
		pl0d_sp053,
	} ;

	pl0d_sp05_tbl[w->routine_3]( w ) ;
}

static void pl0d_sp050( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	combo_calc( w ) ;
	pl_char_set( w, 2, 24 ) ;
}

static void pl0d_sp051( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->timer = 50 ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, 30, 48 ) ;
	}
	pl_char_move( w ) ;
}

static void pl0d_sp052( PLAYER_WORK *w )
{
	if( -- w->timer <= 0 ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		shl_super_time_set( w ) ;
		pl_char_set( w, 2, w->atck_level + 25 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl0d_sp053( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else if( w->cg_type != 0 ){
		w->cg_type = 0 ;
		pshl0d_set( w, w->atck_level + 5 ) ;
		w->pl_shl_cnt ++ ;
	}
}

/*==============================================================*/
/*			The EX												*/
/*==============================================================*/
static void pl0d_sp06( PLAYER_WORK *w )
{
	static void ( *pl0d_sp06_tbl[] )( PLAYER_WORK *w ) = {
		pl0d_sp060,
		pl_suki_move,
	} ;

	pl0d_sp06_tbl[w->routine_3]( w ) ;
}

static void pl0d_sp060( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, 68 ) ;
}

/*==============================================================*/
/*			Messatsu Gou Shoryu									*/
/*==============================================================*/
static void pl0d_sp07( PLAYER_WORK *w )
{
	static void ( *pl0d_sp07_tbl[] )( PLAYER_WORK *w ) = {
		pl0d_sp070,
		pl0d_sp071,
		pl0d_sp072,
		pl0d_sp073,
		pl0d_sp074,
		pl0d_sp075,
		pl_suki_move,
	} ;

	pl0d_sp07_tbl[w->routine_3]( w ) ;
}

static void pl0d_sp070( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->dir = 1 ;
	w->rate_x = 0x80000 ;
	w->rate_gx = -0x8000 ;
	rate_x_dir( w ) ;
	combo_calc( w ) ;
	pl_char_set( w, 2, w->atck_level + 28 ) ;
}

static void pl0d_sp071( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		pl_spcom_ef( w, -15, 54 ) ;
	}
	pl_char_move( w ) ;
}

/* the three rises: the first two by cg_type 2, the last by its sign */
static void pl0d_sp072( PLAYER_WORK *w )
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

static void pl0d_sp073( PLAYER_WORK *w )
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

static void pl0d_sp074( PLAYER_WORK *w )
{
	pl_rate_add_y( w ) ;
	if( w->rate_y < 0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl0d_sp075( PLAYER_WORK *w )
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
static void pl0d_sp08( PLAYER_WORK *w )
{
	static void ( *pl0d_sp08_tbl[] )( PLAYER_WORK *w ) = {
		pl0d_sp080,
		pl0d_sp081,
		pl0d_sp082,
		pl0d_sp083,
	} ;

	pl0d_sp08_tbl[w->routine_3]( w ) ;
}

static void pl0d_sp080( PLAYER_WORK *w )
{
	PL0D_LOCAL *lw = PL0D_LW( w ) ;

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

static void pl0d_sp081( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl0d_sp082( w ) ;
	}
	else {
		w->xyz.x.w.h += w->cg_type ;
		pl_char_move( w ) ;
	}
}

/* the glide, dir's way, until it slows or reaches the screen's edge */
static void pl0d_sp082( PLAYER_WORK *w )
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

static void pl0d_sp083( PLAYER_WORK *w )
{
	if( -- w->timer == 0 ){
		w->chr_dir = w->pl_chr_dir ;
		pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			Tenma Gou Zankuu									*/
/*==============================================================*/
static void pl0d_sp09( PLAYER_WORK *w )
{
	static void ( *pl0d_sp09_tbl[] )( PLAYER_WORK *w ) = {
		pl0d_sp090,
		pl0d_sp091,
		pl0d_sp092,
		pl0d_sp093,
		pl0d_sp094,
		pl0d_suki_sit,
	} ;

	pl0d_sp09_tbl[w->routine_3]( w ) ;
}

static void pl0d_sp090( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_guard_req = 1 ;
	w->rate_gx = 0 ;
	combo_calc( w ) ;
	pl_char_set( w, 2, 35 ) ;
}

static void pl0d_sp091( PLAYER_WORK *w )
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

static void pl0d_sp092( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		w->routine_3 ++ ;
		w->timer = 8 ;
		pshl0d_set( w, w->atck_level + 8 ) ;
		w->pl_shl_cnt ++ ;
	}
}

/* held still for timer's frames, then thrown back up by the shot */
static void pl0d_sp093( PLAYER_WORK *w )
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
		pl_char_move( w ) ;
	}
	else {
		pl_jump_sub( w ) ;
		if( land_pos_ck( w ) == 1 ) pl0d_sp09_land_set( w ) ;
		else if( w->cg_end_flag < 0 ){
			w->routine_3 ++ ;
			w->pl_atck_flag = 0 ;
			pl_char_set( w, 0, 51 ) ;
		}
		else pl_char_move( w ) ;
	}
}

static void pl0d_sp094( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ) pl0d_sp09_land_set( w ) ;
}

static void pl0d_sp09_land_set( PLAYER_WORK *w )
{
	w->routine_3 = 5 ;
	land_pos_set( w ) ;
	w->jump_flag = 0 ;
	ef_gr_set( w, 0, 0 ) ;
	pl_char_set( w, 2, 36 ) ;
}

/*==============================================================*/
/*			Shakunetsu Hadouken									*/
/*==============================================================*/
static void pl0d_sp0a( PLAYER_WORK *w )
{
	static void ( *pl0d_sp0a_tbl[] )( PLAYER_WORK *w ) = {
		pl0d_sp0a0,
		pl0d_sp0a1,
		pl0d_sp0a2,
		pl_suki_move,
	} ;

	pl0d_sp0a_tbl[w->routine_3]( w ) ;
}

static void pl0d_sp0a0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, 37 ) ;
}

static void pl0d_sp0a1( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 38 ) ;
	}
	pl_char_move( w ) ;
}

static void pl0d_sp0a2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		pshl0d_set( w, w->atck_level + 2 ) ;
		w->pl_shl_cnt ++ ;
	}
}

/*==============================================================*/
/*			Shun Goku Satsu										*/
/*==============================================================*/
static void pl0d_sp0b( PLAYER_WORK *w )
{
	static void ( *pl0d_sp0b_tbl[] )( PLAYER_WORK *w ) = {
		pl0d_sp0b0,
		pl0d_sp0b1,
		pl0d_sp0b2,
		pl0d_sp0b3,
		pl0d_sp0b4,
		pl0d_sp0b5,
		pl_suki_move,
		pl0d_sp0b7,
	} ;

	pl0d_sp0b_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl0d_sp0b0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->dir = w->chr_dir ;
	w->pl_atck_flag = 0 ;
	w->atck_level = 2 ;
	combo_calc( w ) ;
	pl_char_set( w, 2, 41 ) ;
}

static void pl0d_sp0b1( PLAYER_WORK *w )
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

static void pl0d_sp0b2( PLAYER_WORK *w )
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
static void pl0d_sp0b3( PLAYER_WORK *w )
{
	if( -- w->timer1 == 0 ) pl0d_sp0b3_ng( w ) ;
	else if( w->timer == 0 ){
		pl_rate_add_x( w ) ;
		if( ( w->dir == 0 && w->kabe_flag == 1 ) || ( w->dir == 1 && w->kabe_flag == 2 ) ) pl0d_sp0b3_ng( w ) ;
		else if( catch_check( w, 83 ) == 1 ) pl0d_sp0b3_ok( w ) ;
		else pl_char_move( w ) ;
	}
	else w->timer -- ;
}

static void pl0d_sp0b3_ok( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->timer1 = 30 ;
	pl_char_set( w, 2, 42 ) ;
	ok_catch( w ) ;
	pl_catch_sd( w ) ;
}

static void pl0d_sp0b3_ng( PLAYER_WORK *w )
{
	w->routine_3 = 7 ;
	w->timer = 8 ;
	pl_land_sd( w ) ;
	pl_char_set( w, 0, 0 ) ;
}

/* the screen goes dark */
static void pl0d_sp0b4( PLAYER_WORK *w )
{
	if( -- w->timer1 == 0 ){
		w->routine_3 ++ ;
		w->timer1 = 60 ;
		gouki_mp_on( ) ;
		pl_char_move( w ) ;
	}
}

/* the hits in the dark, then the last one */
static void pl0d_sp0b5( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;
	Sint16 x ;

	if( -- w->timer1 == 0 ){
		w->routine_3 ++ ;
#ifndef CVS2_REV2
		pls0d_set( w, 1 ) ;
#endif
		pl_char_move( w ) ;
		em->down_flag = 1 ;
		x = -( Rnd() & 31 ) - 48 ;
		ef_phit_set( w, x, +32 + ( Rnd() & 31 ) ) ;	/* +32 in a register of its own */
		catch_out2( w, 83 ) ;
		gouki_mp_off( em ) ;
		if( pl_finishes( em ) ){
#ifdef CVS2_REV2
			pls0d_set( w, 5 ) ;
#endif
			w->routine_0 = PL_FIGHT ;
			w->routine_1 = 4 ;
			w->routine_2 = 2 ;
			w->routine_3 = 3 ;
			pl_char_set( w, 2, 43 ) ;
			pls0d_set( w, 4 ) ;
		}
		else {
#ifdef CVS2_REV2
			pls0d_set( w, 1 ) ;
#endif
			CpSnd_pl_vo_Req( w, 18 ) ;
		}
	}
	else {
		w->timer ++ ;
		if( !( w->timer & 3 ) ){
			x = -( Rnd() & 31 ) - 48 ;
			ef_phit_set( w, x, +32 + ( Rnd() & 31 ) ) ;
			catch_dm_calc( w, ( Sint16 )( ( Rnd() & 1 ) + 89 ) ) ;
		}
	}
}

static void pl0d_sp0b7( PLAYER_WORK *w )
{
	if( -- w->timer == 0 ) pl_to_normal( w ) ;
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl0d_sp0c( PLAYER_WORK *w )
{
	static void ( *pl0d_sp0c_tbl[] )( PLAYER_WORK *w ) = {
		pl0d_sp0c0,
		pl0d_sp0c1,
	} ;

	pl0d_sp0c_tbl[w->routine_3]( w ) ;
}

static void pl0d_sp0c0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_stand_flag = 0 ;
	w->pl_atck_flag = 0 ;
	provoke_gauge_up( w ) ;
	pl_char_set( w, 2, 44 ) ;
}

static void pl0d_sp0c1( PLAYER_WORK *w )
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
/*			Zenpou Tenshin										*/
/*==============================================================*/
static void pl0d_sp0d( PLAYER_WORK *w )
{
	static void ( *pl0d_sp0d_tbl[] )( PLAYER_WORK *w ) = {
		pl0d_sp0d0,
		pl0d_sp0d1,
	} ;

	pl0d_sp0d_tbl[w->routine_3]( w ) ;
}

static void pl0d_sp0d0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	w->orig_cancel_ng = 1 ;
	if( w->chr_dir == 0 ) w->rate_x = -0x40000 ;
	else w->rate_x = 0x40000 ;
	w->rate_gx = 0 ;
	pl_char_set( w, 2, w->atck_level + 70 ) ;
}

static void pl0d_sp0d1( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else {
		if( w->cg_type == 0 ) pl_rate_add_x( w ) ;
		pl_char_move( w ) ;
	}
}

/*==============================================================*/
/*			Hyakki Shuu, and what follows it: a punch	(Gozan)	*/
/*			or a kick (Gojin), or a throw by either button		*/
/*==============================================================*/
static void pl0d_sp0e( PLAYER_WORK *w )
{
	static void ( *pl0d_sp0e_tbl[] )( PLAYER_WORK *w ) = {
		pl0d_sp0e0,
		pl0d_sp0e1,
		pl0d_sp0e2,
		pl0d_sp0e3,
		pl0d_sp0e4,
		pl0d_suki_sit,
		pl0d_sp0e6,
		pl0d_sp0e7,
		pl0d_suki_sit,
		pl0d_sp0e9,
		pl_suki_move,
		pl_suki_move,
		pl0d_sp0ec,
		pl0d_sp0ed,
		pl0d_sp0ee,
		pl0d_sp0ef,
		pl_suki_move,
		pl0d_sp0e11,
		pl0d_suki_sit,
	} ;

	pl0d_sp0e_tbl[w->routine_3]( w ) ;
}

static void pl0d_sp0e0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_stand_flag = 0 ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, 46 ) ;
}

/* the leap, by the button's strength */
static void pl0d_sp0e1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		w->jump_flag = 1 ;
		switch( w->atck_level ){
		case 0 :
			w->rate_x = 0x20000 ;
			break ;
		case 1 :
			w->rate_x = 0x30000 ;
			break ;
		case 2 :
			w->rate_x = 0x40000 ;
			break ;
		}
		w->rate_gx = 0 ;
		w->rate_y = 0x70000 ;
		w->rate_gy = -0x5800 ;
		rate_x_dir( w ) ;
	}
}

static void pl0d_sp0e2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
	}
	pl_rate_add( w ) ;
}

/* a slide on landing, or a button on the way down */
static void pl0d_sp0e3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		w->pl_stand_flag = 1 ;
		land_pos_set( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		w->pl_atck_flag = 1 ;
		switch( w->atck_level ){
		case 0 :
			w->rate_x = 0x30000 ;
			w->rate_gx = -0x3800 ;
			break ;
		case 1 :
			w->rate_x = 0x30000 ;
			w->rate_gx = -0x4800 ;
			break ;
		case 2 :
			w->rate_x = 0x30000 ;
			w->rate_gx = -0x5800 ;
			break ;
		}
		rate_x_dir( w ) ;
		pl_char_set( w, 2, w->atck_level + 50 ) ;
	}
	else if( w->rate_y < 0 && !w->pl_enemy_flag ){
		if( w->pl_sp_buff.on & KEY_PUNCH ) pl0d_sp0e_p_check( w ) ;
		else if( w->pl_sp_buff.on & KEY_KICK ) pl0d_sp0e_k_check( w ) ;
	}
}

/* a punch: the throw if the opponent stands near, else Hyakki Gozan */
static void pl0d_sp0e_p_check( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( w->pl_sp_buff.new & ( KEY_FORWARD | KEY_BACK ) && !em->kabe_flag && jp_catch_check2( w, w->atck_level + 113 ) == 1 ){
		ok_catch( w ) ;
		pl_catch_sd( w ) ;
		w->routine_3 = 6 ;
		w->rate_y = 0x40000 ;
		w->rate_gy = -0x5800 ;
		w->rate_gx = 0 ;
		w->rate_x = 0x20000 ;
		rate_x_dir( w ) ;
		pl_char_set( w, 2, 47 ) ;
		catch_hosei1( w ) ;
	}
	else {
		w->routine_3 = 17 ;
		w->pl_atck_flag = 1 ;
		pl_char_set( w, 2, w->atck_level + 63 ) ;
	}
}

/* a kick: the throw if the opponent stands near, else Hyakki Gojin */
static void pl0d_sp0e_k_check( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( w->pl_sp_buff.new & ( KEY_FORWARD | KEY_BACK ) && !em->kabe_flag && jp_catch_check2( w, w->atck_level + 116 ) == 1 ){
		ok_catch( w ) ;
		pl_catch_sd( w ) ;
		w->routine_3 = 12 ;
		w->rate_y = 0x58000 ;
		w->rate_gy = -0x1800 ;
		w->rate_gx = 0 ;
		w->rate_x = 0x20000 ;
		rate_x_dir( w ) ;
		pl_char_set( w, 2, 60 ) ;
		catch_hosei1( w ) ;
	}
	else {
		w->routine_3 = 9 ;
		w->pl_atck_flag = 1 ;
		pl_char_set( w, 2, w->atck_level + 55 ) ;
	}
}

/* the slide, until it stops */
static void pl0d_sp0e4( PLAYER_WORK *w )
{
	if( !w->cg_type ) pl_char_move( w ) ;
	pl_rate_add_x( w ) ;
	if( w->rate_gx < 0 ){
		if( w->rate_x < 0 ){
			w->routine_3 ++ ;
			w->cg_ctr = 1 ;
			pl_char_set( w, 2, 53 ) ;
		}
	}
	else if( w->rate_x > 0 ){
		w->routine_3 ++ ;
		w->cg_ctr = 1 ;
		pl_char_set( w, 2, 53 ) ;
	}
}

/* the punch's throw */
static void pl0d_sp0e6( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 0 ){
		pl_rate_add( w ) ;
		if( land_pos_ck( w ) == 1 ){
			w->routine_3 ++ ;
			w->jump_flag = 0 ;
			land_pos_set( w ) ;
#ifdef CVS2_REV2
			ef_sp_gr_hit_set( w, 0, 0 ) ;
#else
			ef_gr_set( w, 0, 0 ) ;
#endif
			pl_land_sd( w ) ;
			catch_dm_calc( w, w->atck_level + 113 ) ;
			pl_char_set( w, 2, 48 ) ;
		}
		catch_hosei0( w ) ;
	}
	else catch_hosei1( w ) ;
}

static void pl0d_sp0e7( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		em->down_flag = 1 ;
		catch_out( w, 120 ) ;
		pl_char_set( w, 2, 54 ) ;
	}
	if( w->cg_type != 0 ){
		w->cg_type = 0 ;
		if( Sys->slow_timer0 == 0 ){
			Sys->slow_timer0 = 10 ;
			Sys->slow_timer1 = 2 ;
			Sys->slow_timer2 = 2 ;
		}
	}
	catch_hosei0( w ) ;
}

/* Hyakki Gojin's landing */
static void pl0d_sp0e9( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		w->rate_x = 0x20000 ;
		switch( w->atck_level ){
		case 0 :
			w->rate_gx = -0x2800 ;
			break ;
		case 1 :
			w->rate_gx = -0x3800 ;
			break ;
		case 2 :
			w->rate_gx = -0x4800 ;
			break ;
		}
		rate_x_dir( w ) ;
		pl_char_set( w, 2, 58 ) ;
	}
}

/* the kick's throw */
static void pl0d_sp0ec( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		w->chr_dir = w->chr_dir ^ 1 ;
	}
	catch_hosei0( w ) ;
}

static void pl0d_sp0ed( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( w->rate_y < 0 ){
		w->routine_3 ++ ;
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
		w->rate_y = 0 ;
		w->rate_gy = -0x9000 ;
		pl_char_set( w, 2, 61 ) ;
	}
	else pl_char_move( w ) ;
	catch_hosei0( w ) ;
}

static void pl0d_sp0ee( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
#ifdef CVS2_REV2
		ef_sp_gr_hit_set( w, 0, 0 ) ;
#else
		ef_gr_set( w, 0, 0 ) ;
#endif
		pl_land_sd( w ) ;
		catch_dm_calc( w, w->atck_level + 116 ) ;
		pl_char_set( w, 2, 62 ) ;
	}
	else pl_char_move( w ) ;
	catch_hosei0( w ) ;
}

static void pl0d_sp0ef( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		em->down_flag = 1 ;
		catch_out( w, 119 ) ;
		em->muteki_flag = 1 ;
	}
	catch_hosei0( w ) ;
}

/* Hyakki Gozan's landing */
static void pl0d_sp0e11( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_land_sd( w ) ;
		pl_char_set( w, 2, 66 ) ;
	}
}

/*==============================================================*/
/*			Move 18: a pose										*/
/*==============================================================*/
static void pl0d_sp12( PLAYER_WORK *w )
{
	static void ( *pl0d_sp12_tbl[] )( PLAYER_WORK *w ) = {
		pl0d_sp120,
		pl_suki_move,
	} ;

	pl0d_sp12_tbl[w->routine_3]( w ) ;
}

static void pl0d_sp120( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	w->pl_stand_flag = 0 ;
	pl_char_set( w, 2, 69 ) ;
}

/****************************************************************/
/*			The throw											*/
/****************************************************************/
void pl0d_nage( PLAYER_WORK *w )
{
	static void ( *pl0d_nage_tbl[] )( PLAYER_WORK *w ) = {
		pl0d_nage0,
		pl0d_nage1,
		pl0d_nage2,
	} ;

	pl0d_nage_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

/* by nage_status: 0 the punch's, else the kick's */
static void pl0d_nage0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( !w->nage_status ){
		w->chr_dir ^= 1 ;
		pl_char_set( w, 2, 45 ) ;
	}
	else {
		w->chr_dir ^= 1 ;
		pl_char_set( w, 2, 67 ) ;
	}
}

static void pl0d_nage1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		if( !w->nage_status ) catch_out( w, 62 ) ;
		else catch_out( w, 63 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl0d_nage2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->chr_dir ^= 1 ;
		pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}

/* the end of a move in the air: crouched once its frames are done */
static void pl0d_suki_sit( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_sit( w ) ;
	else pl_char_move( w ) ;
}
