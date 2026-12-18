/* Iori Yagami (character 17): his win poses, entrances, normal attacks, special moves, super combos
   and throw, each a run of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"
#include "pl11_def.h"

static void pl11_win0( PLAYER_WORK *w ) ;
static void pl11_win1( PLAYER_WORK *w ) ;
static void pl11_win2( PLAYER_WORK *w ) ;
static void pl11_win20( PLAYER_WORK *w ) ;
static void pl11_win21( PLAYER_WORK *w ) ;
static void pl11_win22( PLAYER_WORK *w ) ;
static void pl11_win23( PLAYER_WORK *w ) ;
static void pl11_win3( PLAYER_WORK *w ) ;
static void pl11_appear0( PLAYER_WORK *w ) ;
static void pl11_appear1( PLAYER_WORK *w ) ;
static void pl11_appear2( PLAYER_WORK *w ) ;
static void pl11_appear3( PLAYER_WORK *w ) ;
static void vs10_appear0( PLAYER_WORK *w ) ;
static void vs10_appear1( PLAYER_WORK *w ) ;
static void vs10_appear2( PLAYER_WORK *w ) ;
static void vs10_appear3( PLAYER_WORK *w ) ;
static void vs10_appear4( PLAYER_WORK *w ) ;
static void vs0a_appear0( PLAYER_WORK *w ) ;
static void vs0a_appear1( PLAYER_WORK *w ) ;
static void vs0a_appear2( PLAYER_WORK *w ) ;
static void vs0a_appear3( PLAYER_WORK *w ) ;
static void vs0a_appear4( PLAYER_WORK *w ) ;
static void vs0a_appear5( PLAYER_WORK *w ) ;
static void vs0a_appear6( PLAYER_WORK *w ) ;
static void vs0a_appear7( PLAYER_WORK *w ) ;
static void vs0a_appear8( PLAYER_WORK *w ) ;
static void pl11_nml_p00( PLAYER_WORK *w ) ;
static void pl11_nml_p02( PLAYER_WORK *w ) ;
static void pl11_nml_k00( PLAYER_WORK *w ) ;
static void pl11_sit_p00( PLAYER_WORK *w ) ;
static void pl11_sit_k00( PLAYER_WORK *w ) ;
int cmd_gc11_ck( PLAYER_WORK *w ) ;
static int cmd_yaotome_ck( PLAYER_WORK *w ) ;
static int cmd_yasakazuki_ck( PLAYER_WORK *w ) ;
static int cmd_kuzukaze_ck( PLAYER_WORK *w ) ;
static int cmd_kototuki_ck( PLAYER_WORK *w ) ;
static int cmd_oniyaki_ck( PLAYER_WORK *w ) ;
static int cmd_yamibarai_ck( PLAYER_WORK *w ) ;
static int cmd_aoihana_ck( PLAYER_WORK *w ) ;
static int cmd_provoke_ck( PLAYER_WORK *w ) ;
static void pl11_sp0( PLAYER_WORK *w ) ;
static void pl11_sp00( PLAYER_WORK *w ) ;
static void pl11_sp01( PLAYER_WORK *w ) ;
static void pl11_sp02( PLAYER_WORK *w ) ;
static void pl11_sp03( PLAYER_WORK *w ) ;
static void pl11_sp1( PLAYER_WORK *w ) ;
static void pl11_sp10( PLAYER_WORK *w ) ;
static void pl11_sp11( PLAYER_WORK *w ) ;
static void pl11_sp2( PLAYER_WORK *w ) ;
static void pl11_sp20( PLAYER_WORK *w ) ;
static void pl11_sp21( PLAYER_WORK *w ) ;
static void pl11_sp22( PLAYER_WORK *w ) ;
static void pl11_sp3( PLAYER_WORK *w ) ;
static void pl11_sp30( PLAYER_WORK *w ) ;
static void pl11_sp31( PLAYER_WORK *w ) ;
static void pl11_sp32( PLAYER_WORK *w ) ;
static void pl11_sp33( PLAYER_WORK *w ) ;
static void pl11_sp4( PLAYER_WORK *w ) ;
static void pl11_sp40( PLAYER_WORK *w ) ;
static void pl11_sp41( PLAYER_WORK *w ) ;
static void pl11_sp410( PLAYER_WORK *w ) ;
static void pl11_sp411( PLAYER_WORK *w ) ;
static void pl11_sp412( PLAYER_WORK *w ) ;
static void pl11_sp42( PLAYER_WORK *w ) ;
static void pl11_sp420( PLAYER_WORK *w ) ;
static void pl11_sp421( PLAYER_WORK *w ) ;
static void pl11_sp422( PLAYER_WORK *w ) ;
static void pl11_sp43( PLAYER_WORK *w ) ;
static void pl11_sp430( PLAYER_WORK *w ) ;
static void pl11_sp431( PLAYER_WORK *w ) ;
static void pl11_sp432( PLAYER_WORK *w ) ;
static void rekka11_rate_set( PLAYER_WORK *w ) ;
static void rekka11_rate_set2( PLAYER_WORK *w ) ;
static void pl11_sp5( PLAYER_WORK *w ) ;
static void pl11_sp50( PLAYER_WORK *w ) ;
static void pl11_sp51( PLAYER_WORK *w ) ;
static void pl11_sp52( PLAYER_WORK *w ) ;
static void pl11_sp54( PLAYER_WORK *w ) ;
static void pl11_sp56( PLAYER_WORK *w ) ;
static void pl11_sp57( PLAYER_WORK *w ) ;
static void pl11_sp6( PLAYER_WORK *w ) ;
static void pl11_sp60( PLAYER_WORK *w ) ;
static void pl11_sp61( PLAYER_WORK *w ) ;
static void pl11_sp62( PLAYER_WORK *w ) ;
static void pl11_sp63( PLAYER_WORK *w ) ;
static void pl11_sp64( PLAYER_WORK *w ) ;
static void pl11_sp65( PLAYER_WORK *w ) ;
static void pl11_sp66( PLAYER_WORK *w ) ;
static void pl11_sp67( PLAYER_WORK *w ) ;
static void pl11_sp7( PLAYER_WORK *w ) ;
static void pl11_sp70( PLAYER_WORK *w ) ;
static void pl11_sp71( PLAYER_WORK *w ) ;
static void pl11_sp72( PLAYER_WORK *w ) ;
static void pl11_sp73( PLAYER_WORK *w ) ;
static void pl11_sp74( PLAYER_WORK *w ) ;
static void pl11_sp8( PLAYER_WORK *w ) ;
static void pl11_sp80( PLAYER_WORK *w ) ;
static void pl11_sp81( PLAYER_WORK *w ) ;
static void pl11_sp82( PLAYER_WORK *w ) ;
static void pl11_sp83( PLAYER_WORK *w ) ;
static void pl11_nage0( PLAYER_WORK *w ) ;
static void pl11_nage1( PLAYER_WORK *w ) ;

void pl11_init( PLAYER_WORK *w )
{
	w->blade_use = 1 ;
	efct11_set( w ) ;
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl11_win( PLAYER_WORK *w )
{
	static void ( *pl11_win_tbl[] )( PLAYER_WORK *w ) = {
		pl11_win0,
		pl11_win1,
		pl11_win2,
		pl11_win3,
	} ;

	pl11_win_tbl[w->routine_3]( w ) ;
}

static void pl11_win0( PLAYER_WORK *w )
{
	PL11_LOCAL *lw = PL11_LW( w ) ;

	w->routine_3 ++ ;
	lw->win_step = 0 ;
	w->chr_dir = w->pl_chr_dir ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl11_win1( PLAYER_WORK *w )
{
	if( !Sys->slow_timer0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl11_win2( PLAYER_WORK *w )
{
	static void ( *pl11_win2_tbl[] )( PLAYER_WORK *w ) = {
		pl11_win20,
		pl11_win21,
		pl11_win22,
		pl11_win23,
	} ;
	PL11_LOCAL *lw = PL11_LW( w ) ;

	pl11_win2_tbl[lw->win_step]( w ) ;
}

/* the pose, by win_pause_no; poses 1, 3 and 5 with his words and laugh */
static void pl11_win20( PLAYER_WORK *w )
{
	static Uint8 tbl[] = { 0, 1, 2, 3, 4, 5 } ;
	PL11_LOCAL *lw = PL11_LW( w ) ;

	switch( w->win_pause_no ){
	case 0 :
	case 2 :
	case 4 :
		w->routine_3 ++ ;
		pl_char_set( w, 0, tbl[w->win_pause_no] + 44 ) ;
		break ;
	case 1 :
	case 3 :
	case 5 :
		lw->win_step ++ ;
		w->timer = pl_speech( w, 3 ) ;
		pl_char_set( w, 0, tbl[w->win_pause_no] + 44 ) ;
		break ;
	}
}

static void pl11_win21( PLAYER_WORK *w )
{
	PL11_LOCAL *lw = PL11_LW( w ) ;

	if( -- w->timer == 0 ){
		lw->win_step ++ ;
		w->timer = pl_speech( w, 7 ) ;
		pl_char_set( w, 0, 82 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl11_win22( PLAYER_WORK *w )
{
	PL11_LOCAL *lw = PL11_LW( w ) ;

	if( -- w->timer == 0 ){
		lw->win_step ++ ;
		CpSnd_pl_vo_Req( w, 61 ) ;
		w->timer = 136 ;
		pl_char_set( w, 0, 83 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl11_win23( PLAYER_WORK *w )
{
	if( -- w->timer == 0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl11_win3( PLAYER_WORK *w )
{
	score_wait_wait( w ) ;
}

/****************************************************************/
/*			The entrances: against Kyo and M. Bison his own		*/
/****************************************************************/
void pl11_appear( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl11_appear0,
		pl11_appear1,
		pl11_appear2,
		pl11_appear3,
	} ;
	static void ( *tbl16[] )( PLAYER_WORK *w ) = {
		vs10_appear0,
		vs10_appear1,
		vs10_appear2,
		vs10_appear3,
		vs10_appear4,
	} ;
	static void ( *tbl10[] )( PLAYER_WORK *w ) = {
		vs0a_appear0,
		vs0a_appear1,
		vs0a_appear2,
		vs0a_appear3,
		vs0a_appear4,
		vs0a_appear5,
		vs0a_appear6,
		vs0a_appear7,
		vs0a_appear8,
	} ;
	PLAYER_WORK *em = w->vs_player ;

	if( em->pl_type == PL_KYO ) tbl16[w->routine_3]( w ) ;
	else if( em->pl_type == PL_BISON ) tbl10[w->routine_3]( w ) ;
	else tbl[w->routine_3]( w ) ;
}

static void pl11_appear0( PLAYER_WORK *w )
{
	if( w->pl_id == Sys->win_player ){
		pl_to_normal( w ) ;
		return ;
	}
	w->routine_3 ++ ;
	pl_char_set( w, 0, 36 ) ;
}

static void pl11_appear1( PLAYER_WORK *w )
{
	if( Sys->wait_appear_flag ) return ;
	w->routine_3 ++ ;
	switch( Rnd() & 1 ){
	case 0 :
		pl_speech( w, 0 ) ;
		w->timer0 = 120 ;
		break ;
	case 1 :
		pl_speech( w, 1 ) ;
		w->timer0 = 30 ;
		break ;
	}
	pl_char_move( w ) ;
}

static void pl11_appear2( PLAYER_WORK *w )
{
	if( -- w->timer0 == 0 ) w->routine_3 ++ ;
	if( w->cg_type == 0 ) pl_char_move( w ) ;
}

static void pl11_appear3( PLAYER_WORK *w )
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

/* against Kyo: he waits for Kyo's step 3 */
static void vs10_appear0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, 80 ) ;
}

static void vs10_appear1( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( Sys->wait_appear_flag ) return ;
	if( em->routine_3 == 3 ) w->routine_3 ++ ;
}

static void vs10_appear2( PLAYER_WORK *w )
{
	if( w->cg_prm == -1 ){
		w->routine_3 ++ ;
		w->timer = pl_speech( w, 2 ) ;
	}
	else if( w->cg_prm == 2 ){
		w->cg_prm = 0 ;
		pls11_set( w, 2 ) ;
	}
	else if( w->cg_prm == 1 ){
		w->cg_prm = 0 ;
		pls11_set( w, 1 ) ;
	}
	pl_char_move( w ) ;
}

static void vs10_appear3( PLAYER_WORK *w )
{
	if( -- w->timer <= 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 0, 81 ) ;
	}
	else pl_char_move( w ) ;
}

static void vs10_appear4( PLAYER_WORK *w )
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

/* against M. Bison: in from the side, a Yami Barai at him, and a jump back to his place */
static void vs0a_appear0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->scr_stop_req = 1 ;
	pl_char_set( w, 0, 84 ) ;
	if( !w->pl_id ) w->xyz.x.l = pl_init_pos_tbl[w->pl_id].x.l + 0x800000 ;
	else w->xyz.x.l = pl_init_pos_tbl[w->pl_id].x.l - 0x800000 ;
}

static void vs0a_appear1( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( Sys->wait_appear_flag ) return ;
	if( em->timer1 ){
		w->routine_3 ++ ;
		pl_char_set( w, 0, 85 ) ;
	}
}

static void vs0a_appear2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->chr_dir ^= 1 ;
		pl_char_set( w, 2, 6 ) ;
	}
}

static void vs0a_appear3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		pshl11_set( w, 0 ) ;
		w->pl_shl_cnt ++ ;
	}
}

static void vs0a_appear4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->chr_dir ^= 1 ;
		pl_char_set( w, 0, 10 ) ;
	}
}

static void vs0a_appear5( PLAYER_WORK *w )
{
	int x ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 0, 33 ) ;
		x = pl_init_pos_tbl[w->pl_id].x.l - w->xyz.x.l ;	/* the way back to his place */
		x = x / 20 * 15 / 16 ;
		w->rate_x = x ;
		w->rate_gx = 0 ;
		w->rate_y = 0x3e000 ;
		w->rate_gy = -0x6000 ;
	}
}

static void vs0a_appear6( PLAYER_WORK *w )
{
	if( !w->cg_type ) pl_rate_add( w ) ;
	pl_char_move( w ) ;
	if( land_pos_ck( w ) == 1 ){
		land_pos_set( w ) ;
		w->xyz.x.l = pl_init_pos_tbl[w->pl_id].x.l ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		w->routine_3 ++ ;
		pl_char_set( w, 0, 35 ) ;
		w->scr_stop_req = 0 ;
	}
}

static void vs0a_appear7( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 0, 0 ) ;
		w->timer0 = pl_speech( w, 1 ) ;
	}
}

static void vs0a_appear8( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->timer0 -- ) pl_to_normal( w ) ;
}

/****************************************************************/
/*			The normal attacks									*/
/****************************************************************/
void pl11_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl11_nml_p00,
		pl_atck_move,
		pl11_nml_p02,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl11_nml_k00,
		pl_atck_move,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl11_sit_p00,
		pl_atck_move,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl11_sit_k00,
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

/* the punches, near or far; forward and the medium punch, its own, and the medium punch's next */
static void pl11_nml_p00( PLAYER_WORK *w )
{
	PL11_LOCAL *lw = PL11_LW( w ) ;
	int chr_no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_target_dist < 32 ) chr_no = 0 ;
		else chr_no = 1 ;
		break ;
	case 1 :
		if( w->atck_lever & KEY_FORWARD ) chr_no = 32 ;
		else {
			lw->move_step = 0 ;
			if( w->em_target_dist < 44 ){
				w->routine_3 = 2 ;
				chr_no = 2 ;
			}
			else {
				w->routine_3 = 2 ;
				chr_no = 3 ;
			}
		}
		break ;
	case 2 :
		if( w->em_target_dist < 66 ) chr_no = 4 ;
		else chr_no = 5 ;
		break ;
	}
	pl_atck_nml( w, chr_no ) ;
}

/* the medium punch: forward and the heavy punch once it hits gives the next */
static void pl11_nml_p02( PLAYER_WORK *w )
{
	PL11_LOCAL *lw = PL11_LW( w ) ;
	Uint16 sw ;

	pl_atck_move( w ) ;
	if( w->hit_flag && w->pl_enemy_flag == 0 ){
		if( w->chain_sw ){
			sw = w->chain_sw ;
			w->chain_sw = 0 ;
		}
		else sw = w->pl_sw_buff.on ;
		if( sw & KEY_MP && ( w->pl_sw_buff.new & KEY_LEVER ) == KEY_FORWARD ) lw->move_step = 1 ;
	}
	if( w->cg_type && lw->move_step ){
		w->routine_3 = 1 ;
		pl_atck_nml( w, 33 ) ;
	}
}

/* the kicks, near or far; forward and the medium kick, its own */
static void pl11_nml_k00( PLAYER_WORK *w )
{
	int chr_no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_target_dist < 48 ) chr_no = 6 ;
		else chr_no = 7 ;
		break ;
	case 1 :
		if( w->atck_lever & KEY_FORWARD ) chr_no = 31 ;
		else if( w->em_target_dist < 48 ) chr_no = 8 ;
		else chr_no = 9 ;
		break ;
	case 2 :
		if( w->em_target_dist < 52 ) chr_no = 10 ;
		else chr_no = 11 ;
		break ;
	}
	pl_atck_nml( w, chr_no ) ;
}

static void pl11_sit_p00( PLAYER_WORK *w )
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

static void pl11_sit_k00( PLAYER_WORK *w )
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

/****************************************************************/
/*			The attacks in the air								*/
/****************************************************************/
void pl11_jatck_set( PLAYER_WORK *w )
{
	w->routine_3 = 3 ;
	if( w->atck_level == 0 && w->atck_kind && ( w->atck_lever & KEY_LEVER ) == KEY_BACK ){
		pl_atck_nml( w, 30 ) ;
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
void pl11_special_ck( PLAYER_WORK *w )
{
	if( cmd_yaotome_ck( w ) ) return ;
	if( cmd_yasakazuki_ck( w ) ) return ;
	if( cmd_kuzukaze_ck( w ) ) return ;
	if( cmd_kototuki_ck( w ) ) return ;
	if( cmd_oniyaki_ck( w ) ) return ;
	if( cmd_yamibarai_ck( w ) ) return ;
	if( cmd_aoihana_ck( w ) ) return ;
	if( cmd_provoke_ck( w ) ) return ;
	if( cmd_gc11_ck( w ) ) return ;
}

int cmd_gc11_ck( PLAYER_WORK *w )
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

/* Kin 1211 Shiki Ya Otome */
static int cmd_yaotome_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[6] ;

	if( cmd_2363214p_check( w, cw ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 6 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Ura 316 Shiki Saika */
static int cmd_yasakazuki_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[7] ;

	if( cmd_2141236p_check( w, cw ) == 1 && super_ck( w ) == 1 && !w->pl_shl_cnt && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 7 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Kuzukaze */
static int cmd_kuzukaze_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[3] ;

	if( cmd_632146p_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->chr_dir = w->pl_chr_dir ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* 212 Shiki Kototsuki In */
static int cmd_kototuki_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[5] ;

	if( cmd_63214k_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->pl_atck_flag = 1 ;
		w->chr_dir = w->pl_chr_dir ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* 100 Shiki Oniyaki */
static int cmd_oniyaki_ck( PLAYER_WORK *w )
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

/* 108 Shiki Yami Barai, one at a time */
static int cmd_yamibarai_ck( PLAYER_WORK *w )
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

/* 127 Shiki Aoi Hana, and its next blows by the same command */
static int cmd_aoihana_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[4] ;
	PL11_LOCAL *lw = PL11_LW( w ) ;

	if( w->routine_0 == 1 && w->routine_1 == 0 && w->routine_2 == 7 && w->pl_sp_kind == 4 ){
		cw->pl_sw_flag = 1 ;
		if( cmd_214p_check( w, cw ) == 1 ){
			lw->next_flag = 1 ;
			lw->hana_cnt ++ ;
			pl_sp_punch( w, cw ) ;
			pl_com_clr( cw ) ;
			return 1 ;
		}
	}
	else if( cmd_214p_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->chr_dir = w->pl_chr_dir ;
		w->pl_atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		pl_com_clr( cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the taunt */
static int cmd_provoke_ck( PLAYER_WORK *w )
{
	if( cmd_start_check( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 2 ;
		w->pl_atck_flag = 0 ;
		w->chr_dir = w->pl_chr_dir ;
		return 1 ;
	}
	return 0 ;
}

/****************************************************************/
/*			Whether the special move can be cancelled			*/
/****************************************************************/
int em11_special_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 2 :
	case 3 :
		w->pl_atck_flag = 0 ;
	case 0 :
	case 4 :
	case 5 :
		return 1 ;
	default :
		break ;
	case 1 :
		if( w->pl_shl_cnt == 0 ) return 1 ;
		break ;
	case 7 :
		if( w->pl_shl_cnt ) break ;
	case 6 :
		return em_super_ck( w ) ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves									*/
/****************************************************************/
void pl11_special( PLAYER_WORK *w )
{
	static void ( *pl11_sp_tbl[] )( PLAYER_WORK *w ) = {
		pl11_sp0,
		pl11_sp1,
		pl11_sp2,
		pl11_sp3,
		pl11_sp4,
		pl11_sp5,
		pl11_sp6,
		pl11_sp7,
		pl11_sp8,
	} ;

	pl11_sp_tbl[w->pl_sp_kind]( w ) ;
}

/*==============================================================*/
/*			100 Shiki Oniyaki									*/
/*==============================================================*/
static void pl11_sp0( PLAYER_WORK *w )
{
	static void ( *pl11_sp0_tbl[] )( PLAYER_WORK *w ) = {
		pl11_sp00,
		pl11_sp01,
		pl11_sp02,
		pl11_sp03,
		pl_suki_move,
	} ;

	pl11_sp0_tbl[w->routine_3]( w ) ;
}

static void pl11_sp00( PLAYER_WORK *w )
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
		w->rate_x = 0x20000 ;
		w->rate_y = 0x90000 ;
		break ;
	}
	w->rate_gx = -0x2000 ;
	w->rate_gy = -0x6000 ;
	rate_x_dir( w ) ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level ) ;
}

static void pl11_sp01( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm != 0 ){
		if( w->chr_dir == 0 ) w->xyz.x.w.h -= 16 ;
		else w->xyz.x.w.h += 16 ;
		w->cg_prm = 0 ;
	}
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_jump_sd( w ) ;
		ef_jmp_set( w ) ;
	}
	else if( w->cg_type == 2 ){
		w->cg_type = 1 ;
		pls11_set( w, 0 ) ;
	}
}

static void pl11_sp02( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( !w->rate_x ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl11_sp03( PLAYER_WORK *w )
{
	pl_rate_add_y( w ) ;
	pl_char_move( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		w->pl_atck_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 3 ) ;
	}
}

/*==============================================================*/
/*			108 Shiki Yami Barai								*/
/*==============================================================*/
static void pl11_sp1( PLAYER_WORK *w )
{
	static void ( *pl11_sp1_tbl[] )( PLAYER_WORK *w ) = {
		pl11_sp10,
		pl11_sp11,
		pl_suki_move,
	} ;

	pl11_sp1_tbl[w->routine_3]( w ) ;
}

static void pl11_sp10( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 6 ) ;
}

static void pl11_sp11( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type != 0 ){
		pshl11_set( w, 0 ) ;
		w->pl_shl_cnt ++ ;
		w->routine_3 ++ ;
	}
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl11_sp2( PLAYER_WORK *w )
{
	static void ( *pl11_sp2_tbl[] )( PLAYER_WORK *w ) = {
		pl11_sp20,
		pl11_sp21,
		pl11_sp22,
		pl_suki_move,
	} ;

	pl11_sp2_tbl[w->routine_3]( w ) ;
}

static void pl11_sp20( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	w->pl_stand_flag = 0 ;
	provoke_gauge_up( w ) ;
	pl_char_set( w, 2, 9 ) ;
}

static void pl11_sp21( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		if( !( Rnd() & 1 ) ){
			CpSnd_pl_vo_Req( w, 16 ) ;
			w->timer = 99 ;
		}
		else {
			CpSnd_pl_vo_Req( w, 17 ) ;
			w->timer = 104 ;
		}
	}
}

static void pl11_sp22( PLAYER_WORK *w )
{
	if( -- w->timer == 0 ){
		w->routine_3 ++ ;
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
	}
}

/*==============================================================*/
/*			Kuzukaze: the throw by 632146						*/
/*==============================================================*/
static void pl11_sp3( PLAYER_WORK *w )
{
	static void ( *pl11_sp3_tbl[] )( PLAYER_WORK *w ) = {
		pl11_sp30,
		pl11_sp31,
		pl11_sp32,
		pl11_sp33,
		pl_suki_move,
	} ;

	pl11_sp3_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl11_sp30( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->pl_atck_flag = 0 ;
	w->pl_stand_flag = 0 ;
	pl_char_set( w, 2, 10 ) ;
}

/* the reach: the opponent grabbed, or the miss */
static void pl11_sp31( PLAYER_WORK *w )
{
	if( w->cg_type != 0 ){
		w->cg_type = 0 ;
		if( catch_check( w, 32 ) == 1 ){
			w->routine_3 ++ ;
			super_add( w, 4 ) ;
			pl_char_set( w, 2, 11 ) ;
			pl_catch_sd( w ) ;
			ok_catch( w ) ;
		}
		else w->routine_3 = 4 ;
	}
	else pl_char_move( w ) ;
}

static void pl11_sp32( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( w->cg_type ){
		w->routine_3 ++ ;
		catch_out( w, 32 ) ;
		dm_cnt_calc( w, em ) ;
	}
	else pl_char_move( w ) ;
}

static void pl11_sp33( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->chr_dir ^= 1 ;
		pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			127 Shiki Aoi Hana: three blows, each asked for		*/
/*==============================================================*/
static void pl11_sp4( PLAYER_WORK *w )
{
	static void ( *pl11_sp4_tbl[] )( PLAYER_WORK *w ) = {
		pl11_sp40,
		pl11_sp41,
		pl11_sp42,
		pl11_sp43,
	} ;

	pl11_sp4_tbl[w->routine_3]( w ) ;
}

/* the computer's count of blows from em_r_buff2 */
static void pl11_sp40( PLAYER_WORK *w )
{
	PL11_LOCAL *lw = PL11_LW( w ) ;
	Sint32 spd ;

	w->routine_3 ++ ;
	lw->next_flag = 0 ;
	lw->hana_cnt = 0 ;
	lw->move_step = 0 ;
	w->rate_y = spd = 0 ;
	w->rate_gy = spd ;
	super_add( w, 4 ) ;
	if( w->pl_enemy_flag ) w->timer = w->em_r_buff2 & 15 ;
	pl_char_set( w, 2, w->atck_level + 12 ) ;
}

/* the first blow */
static void pl11_sp41( PLAYER_WORK *w )
{
	static void ( *pl11_sp41_tbl[] )( PLAYER_WORK *w ) = {
		pl11_sp410,
		pl11_sp411,
		pl11_sp412,
	} ;
	PL11_LOCAL *lw = PL11_LW( w ) ;

	pl11_sp41_tbl[lw->move_step]( w ) ;
}

static void pl11_sp410( PLAYER_WORK *w )
{
	PL11_LOCAL *lw = PL11_LW( w ) ;

	if( w->cg_type ){
		lw->move_step ++ ;
		rekka11_rate_set( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl11_sp411( PLAYER_WORK *w )
{
	PL11_LOCAL *lw = PL11_LW( w ) ;

	if( w->cg_type ) pl_rate_add_x( w ) ;
	else lw->move_step ++ ;
	pl_char_move( w ) ;
}

static void pl11_sp412( PLAYER_WORK *w )
{
	PL11_LOCAL *lw = PL11_LW( w ) ;

	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else if( w->cg_prm != 0 ){
		if( w->pl_enemy_flag != 0 ){
			if( w->timer > 0 ) lw->next_flag = 1 ;
			else lw->next_flag = 0 ;
		}
		if( lw->next_flag ){
			w->routine_3 ++ ;
			lw->move_step = 0 ;
			lw->next_flag = 0 ;
			rekka11_rate_set( w ) ;
			pl_char_set( w, 2, w->atck_level + 15 ) ;
			return ;
		}
	}
	pl_char_move( w ) ;
}

/* the second blow */
static void pl11_sp42( PLAYER_WORK *w )
{
	static void ( *pl11_sp42_tbl[] )( PLAYER_WORK *w ) = {
		pl11_sp420,
		pl11_sp421,
		pl11_sp422,
	} ;
	PL11_LOCAL *lw = PL11_LW( w ) ;

	pl11_sp42_tbl[lw->move_step]( w ) ;
}

static void pl11_sp420( PLAYER_WORK *w )
{
	PL11_LOCAL *lw = PL11_LW( w ) ;

	if( w->cg_type ){
		lw->move_step ++ ;
		rekka11_rate_set( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl11_sp421( PLAYER_WORK *w )
{
	PL11_LOCAL *lw = PL11_LW( w ) ;

	if( w->cg_type ) pl_rate_add_x( w ) ;
	else lw->move_step ++ ;
	pl_char_move( w ) ;
}

static void pl11_sp422( PLAYER_WORK *w )
{
	PL11_LOCAL *lw = PL11_LW( w ) ;

	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else if( w->cg_prm ){
		if( w->pl_enemy_flag == 1 ){
			if( w->timer == 2 ) lw->next_flag = 1 ;
			else lw->next_flag = 0 ;
		}
		if( lw->next_flag ){
			w->routine_3 ++ ;
			lw->move_step = 0 ;
			rekka11_rate_set( w ) ;
			pl_char_set( w, 2, w->atck_level + 18 ) ;
			return ;
		}
	}
	pl_char_move( w ) ;
}

/* the third blow, from a hop */
static void pl11_sp43( PLAYER_WORK *w )
{
	static void ( *pl11_sp43_tbl[] )( PLAYER_WORK *w ) = {
		pl11_sp430,
		pl11_sp431,
		pl11_sp432,
		pl_suki_move,
	} ;
	PL11_LOCAL *lw = PL11_LW( w ) ;

	pl11_sp43_tbl[lw->move_step]( w ) ;
}

static void pl11_sp430( PLAYER_WORK *w )
{
	PL11_LOCAL *lw = PL11_LW( w ) ;

	lw->move_step ++ ;
	rekka11_rate_set2( w ) ;
	ef_jmp_set( w ) ;
	pl_char_move( w ) ;
}

static void pl11_sp431( PLAYER_WORK *w )
{
	PL11_LOCAL *lw = PL11_LW( w ) ;

	pl_jump_sub( w ) ;
	if( w->rate_y < 0 ){
		lw->move_step ++ ;
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
	}
	else if( w->cg_type == 0 ) pl_char_move( w ) ;
}

static void pl11_sp432( PLAYER_WORK *w )
{
	PL11_LOCAL *lw = PL11_LW( w ) ;

	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		lw->move_step ++ ;
		pl_char_set( w, 2, w->atck_level + 21 ) ;
	}
	else pl_char_move( w ) ;
}

/* the first two blows' step forward, by the button's strength */
static void rekka11_rate_set( PLAYER_WORK *w )
{
	static const Sint32 spd_tbl[] = {
		0x60000, -0x3000,
		0x78000, -0x3c00,
		0x90000, -0x4800,
	} ;

	w->rate_x = spd_tbl[w->atck_level * 2] ;
	w->rate_gx = spd_tbl[w->atck_level * 2 + 1] ;
	rate_x_dir( w ) ;
}

/* the third blow's hop */
static void rekka11_rate_set2( PLAYER_WORK *w )
{
	w->jump_flag = 1 ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x58000 ;
		w->rate_y = 0x40000 ;
		w->rate_gx = 0 ;
		w->rate_gy = -0x6000 ;
		break ;
	case 1 :
		w->rate_x = 0x64000 ;
		w->rate_y = 0x40000 ;
		w->rate_gx = 0 ;
		w->rate_gy = -0x6000 ;
		break ;
	case 2 :
		w->rate_x = 0x70000 ;
		w->rate_y = 0x40000 ;
		w->rate_gx = 0 ;
		w->rate_gy = -0x6000 ;
		break ;
	}
	rate_x_dir( w ) ;
}

/*==============================================================*/
/*			212 Shiki Kototsuki In								*/
/*==============================================================*/
static void pl11_sp5( PLAYER_WORK *w )
{
	static void ( *pl11_sp5_tbl[] )( PLAYER_WORK *w ) = {
		pl11_sp50,
		pl11_sp51,
		pl11_sp52,
		pl_suki_move,
		pl11_sp54,
		pl_suki_move,
		pl11_sp56,
		pl11_sp57,
	} ;

	pl11_sp5_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

/* the run, its length by the button's strength */
static void pl11_sp50( PLAYER_WORK *w )
{
	static const Sint16 sp5_time_tbl[] = { 32, 48, 64 } ;

	w->routine_3 ++ ;
	w->timer0 = sp5_time_tbl[w->atck_level] ;
	w->rate_x = 0x60000 ;
	w->rate_gx = 0 ;
	rate_x_dir( w ) ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 24 ) ;
}

static void pl11_sp51( PLAYER_WORK *w )
{
	if( !w->cg_type ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* running: the blow once near the opponent, or the stop once the time is out */
static void pl11_sp52( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;
	Sint16 x ;

	pl_char_move( w ) ;
	pl_rate_add_x( w ) ;
	x = ( w->xyz.x.w.h - em->xyz.x.w.h < 0 ) ? em->xyz.x.w.h - w->xyz.x.w.h : w->xyz.x.w.h - em->xyz.x.w.h ;
	if( x < 64 ){
		w->routine_3 = 4 ;
		pl_char_set( w, 2, w->atck_level + 30 ) ;
	}
	else if( -- w->timer0 < 0 ){
		w->routine_3 = 3 ;
		pl_char_set( w, 2, w->atck_level + 27 ) ;
	}
}

/* the blow: guarded, or a hit that catches */
static void pl11_sp54( PLAYER_WORK *w )
{
	if( w->hit_flag != 0 ){
		if( w->hit_flag < 0 ){
			w->routine_3 = 5 ;
			pl_char_set( w, 2, w->atck_level + 33 ) ;
		}
		else {
			w->routine_3 = 6 ;
			pl_char_set( w, 2, w->atck_level + 36 ) ;
			ok_catch( w ) ;
		}
	}
	else if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else pl_char_move( w ) ;
}

static void pl11_sp56( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		cam_shake_set( 1 ) ;
		exp11_set( w, 0, -82, 7 ) ;
		ef_sp_gr_hit_set( w, -85, 0 ) ;
		catch_out( w, w->atck_level + 80 ) ;
	}
}

static void pl11_sp57( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else {
		pl_char_move( w ) ;
		if( w->cg_type == 1 ){
			w->cg_type = 0 ;
			exp11_set( w, 0, -111, 25 ) ;
		}
		if( w->cg_type == 2 ){
			w->cg_type = 0 ;
			exp11_set( w, 0, -47, 41 ) ;
		}
	}
}

/*==============================================================*/
/*			Kin 1211 Shiki Ya Otome								*/
/*==============================================================*/
static void pl11_sp6( PLAYER_WORK *w )
{
	static void ( *pl11_sp6_tbl[] )( PLAYER_WORK *w ) = {
		pl11_sp60,
		pl11_sp61,
		pl11_sp62,
		pl11_sp63,
		pl11_sp64,
		pl11_sp65,
		pl11_sp66,
		pl11_sp67,
		pl_suki_move,
	} ;

	pl11_sp6_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl11_sp60( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->dir = w->chr_dir ;
	combo_calc( w ) ;
	pl_char_set( w, 2, 39 ) ;
}

static void pl11_sp61( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		if( w->chr_dir == 0 ) w->rate_x = -0x70000 ;
		else w->rate_x = 0x70000 ;
		w->rate_gx = 0 ;
		pl_spcom_ef( w, 0, 108 ) ;
	}
}

/* the dash, its length by the button's strength */
static void pl11_sp62( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_prm ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
		pl_char_set( w, 2, w->atck_level + 40 ) ;
		w->timer0 = ( w->atck_level + 1 ) * 16 ;
	}
}

/* dashing: the hit that starts the blows, the guard, or the run out */
static void pl11_sp63( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( !w->cg_type ) pl_char_move( w ) ;
	pl_rate_add_x( w ) ;
	if( w->hit_flag != 0 ){
		if( w->hit_flag == 1 ){
			w->routine_3 ++ ;
			ok_catch( w ) ;
			em->jump_flag = 0 ;
			em->down_flag = 0 ;
			em->pl_stand_flag = 0 ;
			w->muteki_flag = 1 ;
			pl_char_set( w, 2, w->atck_level + 44 ) ;
		}
		else {
			w->routine_3 = 6 ;
			pl_char_set( w, 2, 43 ) ;
		}
	}
	else if( -- w->timer0 == 0 ){
		w->routine_3 = 6 ;
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
		if( w->chr_dir == 0 ) w->rate_x = -0x30000 ;
		else w->rate_x = 0x30000 ;
		w->rate_gx = 0 ;
	}
}

/* the blows; the end once the opponent is beaten */
static void pl11_sp64( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	pl_char_move( w ) ;
	if( w->cg_type != 0 ){
		w->cg_type = 0 ;
		catch_out( w, 45 ) ;
	}
	if( w->cg_end_flag < 0 ){
		if( pl_finishes( em ) ){
			w->routine_3 = 8 ;
			pl_char_set( w, 2, w->atck_level + 47 ) ;
		}
		else {
			w->routine_3 ++ ;
			pl_char_set( w, 2, w->atck_level + 50 ) ;
		}
	}
}

/* the last blow, the claw and its fire */
static void pl11_sp65( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->catch_flag == 0 && w->cg_type == 2 ){
		w->cg_type = 0 ;
		ok_catch( w ) ;
	}
	if( w->cg_prm != 0 ){
		if( w->chr_dir != 0 ) w->xyz.x.w.h += w->cg_prm ;
		else w->xyz.x.w.h -= w->cg_prm ;
		w->cg_prm = 0 ;
	}
	if( w->atck_level == 1 && w->cg_type < 0 ){
		w->cg_type = 0 ;
		w->scr_stop_req = 0 ;
		cam_shake_set( 0 ) ;
		ef_sp_gr_hit_set( w, -85, 0 ) ;
		exp11_set( w, 0, -79, 9 ) ;
		catch_dm_calc( w, 57 ) ;
	}
	if( w->atck_level == 2 && w->cg_type < 0 ){
		w->cg_type = 0 ;
		w->scr_stop_req = 0 ;
		cam_shake_set( 0 ) ;
		ef_sp_gr_hit_set( w, 24, 0 ) ;
		exp11_set( w, 1, 28, 14 ) ;
		catch_dm_calc( w, 56 ) ;
	}
	if( w->cg_type == 1 ){
		w->routine_3 = 7 ;
		w->cg_type = 0 ;
		cam_shake_set( 1 ) ;
		w->muteki_flag = 0 ;
		switch( w->atck_level ){
		case 0 :
			exp11_set( w, 0, -30, 75 ) ;
			catch_out( w, 42 ) ;
			break ;
		case 1 :
			ef_sp_gr_hit_set( w, -85, 0 ) ;
			exp11_set( w, 0, -79, 9 ) ;
			catch_out( w, 54 ) ;
			break ;
		case 2 :
			ef_sp_gr_hit_set( w, 24, 0 ) ;
			exp11_set( w, 1, 28, 14 ) ;
			catch_out( w, 55 ) ;
			break ;
		}
	}
}

/* the run out after a miss */
static void pl11_sp66( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else if( w->cg_type == 0 ) pl_rate_add_x( w ) ;
}

static void pl11_sp67( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		switch( w->atck_level ){
		case 0 :
			exp11_set( w, 0, -62, 91 ) ;
			break ;
		case 1 :
			exp11_set( w, 0, -111, 25 ) ;
			break ;
		case 2 :
			exp11_set( w, 1, 4, 46 ) ;
			break ;
		}
	}
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		switch( w->atck_level ){
		case 0 :
			exp11_set( w, 0, 2, 107 ) ;
			break ;
		case 1 :
			exp11_set( w, 0, -47, 41 ) ;
			break ;
		case 2 :
			exp11_set( w, 1, 60, 30 ) ;
			break ;
		}
	}
	if( w->cg_prm != 0 ){
		if( w->chr_dir != 0 ) w->xyz.x.w.h += w->cg_prm ;
		else w->xyz.x.w.h -= w->cg_prm ;
		w->cg_prm = 0 ;
	}
	if( w->cg_end_flag < 0 ){
		if( w->atck_level == 2 ) w->chr_dir ^= 1 ;
		pl_to_normal( w ) ;
	}
}

/*==============================================================*/
/*			Ura 316 Shiki Saika									*/
/*==============================================================*/
static void pl11_sp7( PLAYER_WORK *w )
{
	static void ( *pl11_sp7_tbl[] )( PLAYER_WORK *w ) = {
		pl11_sp70,
		pl11_sp71,
		pl11_sp72,
		pl11_sp73,
		pl11_sp74,
	} ;

	pl11_sp7_tbl[w->routine_3]( w ) ;
}

static void pl11_sp70( PLAYER_WORK *w )
{
	PL11_LOCAL *lw = PL11_LW( w ) ;
	PLAYER_WORK *em = w->vs_player ;

	switch( w->atck_level ){
	case 0 :
		em->damage_pow = 58 ;
		break ;
	case 1 :
		em->damage_pow = 59 ;
		break ;
	case 2 :
		em->damage_pow = 60 ;
		break ;
	}
	w->routine_3 ++ ;
	lw->flame_hold_flag = 0 ;
	lw->saika_flag = 1 ;
	combo_calc( w ) ;
	pl_char_set( w, 2, 53 ) ;
}

static void pl11_sp71( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->pl_special_req = 1 ;
		w->timer0 = 50 ;
		pls11_set( w, 3 ) ;
		pl_spcom_ef( w, 29, 79 ) ;
	}
	pl_char_move( w ) ;
}

static void pl11_sp72( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( -- w->timer0 <= 0 ){
		w->routine_3 ++ ;
		w->pl_special_req = 0 ;
		super_time_set( w ) ;
		w->timer0 = 60 ;
		pl_char_set( w, 2, w->atck_level + 54 ) ;
	}
}

/* held while the punches are, for at most 60 frames */
static void pl11_sp73( PLAYER_WORK *w )
{
	if( !( w->atck_lever & KEY_PUNCH ) || -- w->timer0 == 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 57 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl11_sp74( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else if( w->cg_end_flag == 0 && w->cg_type != 0 ){
		w->cg_type = 0 ;
		pshl11_set( w, 1 ) ;
		if( w->atck_level == 0 ) w->pl_shl_cnt ++ ;
	}
}

/*==============================================================*/
/*			The EX move: a lesser Oniyaki						*/
/*==============================================================*/
static void pl11_sp8( PLAYER_WORK *w )
{
	static void ( *pl11_sp8_tbl[] )( PLAYER_WORK *w ) = {
		pl11_sp80,
		pl11_sp81,
		pl11_sp82,
		pl11_sp83,
		pl_suki_move,
	} ;

	pl11_sp8_tbl[w->routine_3]( w ) ;
}

static void pl11_sp80( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_x = 0x18000 ;
	w->rate_y = 0x70000 ;
	w->rate_gx = -0x2000 ;
	w->rate_gy = -0x6000 ;
	rate_x_dir( w ) ;
	pl_char_set( w, 2, 62 ) ;
}

static void pl11_sp81( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm != 0 ){
		if( w->chr_dir == 0 ) w->xyz.x.w.h -= 16 ;
		else w->xyz.x.w.h += 16 ;
		w->cg_prm = 0 ;
	}
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_jump_sd( w ) ;
		ef_jmp_set( w ) ;
	}
	else if( w->cg_type == 2 ){
		w->cg_type = 1 ;
		pls11_set( w, 0 ) ;
	}
}

static void pl11_sp82( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( !w->rate_x ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl11_sp83( PLAYER_WORK *w )
{
	pl_rate_add_y( w ) ;
	pl_char_move( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		w->pl_atck_flag = 0 ;
		pl_land_sd( w ) ;
		ef_gr_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 63 ) ;
	}
}

/****************************************************************/
/*			The throw											*/
/****************************************************************/
void pl11_nage( PLAYER_WORK *w )
{
	static void ( *pl11_nage_tbl[] )( PLAYER_WORK *w ) = {
		pl11_nage0,
		pl11_nage1,
		pl_suki_move,
	} ;

	pl11_nage_tbl[w->routine_3]( w ) ;
	if( w->cg_type == 2 ) catch_hosei1( w ) ;
	else catch_hosei0( w ) ;
}

/* by nage_status: 1 the kick's, a leap back */
static void pl11_nage0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->nage_status != 0 ){
		w->rate_x = -0x40000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0 ;
		w->rate_gy = 0 ;
		if( w->chr_dir != 0 ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
	}
	pl_char_set( w, 2, 60 ) ;
}

static void pl11_nage1( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	if( w->cg_type == 1 ){
		w->routine_3 ++ ;
		if( !w->nage_status ) catch_out( w, 43 ) ;
		else catch_out( w, 44 ) ;
		ef_phit_blade_set( em, -30, 67 ) ;
	}
	else {
		if( w->cg_type == 2 ) pl_jump_sub( w ) ;
		pl_char_move( w ) ;
	}
}
