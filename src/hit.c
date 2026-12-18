/* The hit check: each fighter's attack boxes against the other's body boxes, and what a hit does
   to the fighter struck; its damage and gauge (Just Defend, the damage and its rates, the vitality
   and the KO, the super combo gauge); the fighters pushed apart, the shots against each other and
   the fighters, the boxes met, and whether an attack would beat the opponent. */
#include "player.h"
#include "pl08_def.h"
#ifdef HOST_PORT
#include "groove_run.h"	/* Groove Endless's cards (port/sys/groove_run.c): each hook below is inert until a run starts */
#endif

extern Sint8 dbg_flag_ck( Sint8 col, Sint8 row ) ;
extern Sint8 gp_guard_timer[] ;
extern const Sint16 pl_stun_reset_tbl[] ;
extern void ef_just_dif_set( PLAYER_WORK *w ) ;	/* jd_ef.c's, called without its place */
extern const Uint8 dm_pow_tbl[] ;	/* the damage of an attack, by its unk_08 and the attacker's pl_nando */

/* the frames the attacker and the fighter hit stop for, by the attack's unk_10 */
Uint8 hs_timer_tbl[35][2][2] = {
	{ { 0, 0 }, { 0, 0 } },
	{ { 1, 1 }, { 1, 1 } },
	{ { 2, 2 }, { 2, 2 } },
	{ { 3, 3 }, { 3, 3 } },
	{ { 4, 4 }, { 4, 4 } },
	{ { 5, 5 }, { 5, 5 } },
	{ { 6, 6 }, { 6, 6 } },
	{ { 7, 7 }, { 7, 7 } },
	{ { 8, 8 }, { 8, 8 } },
	{ { 9, 9 }, { 9, 9 } },
	{ { 10, 10 }, { 10, 10 } },
	{ { 11, 11 }, { 11, 11 } },
	{ { 12, 12 }, { 12, 12 } },
	{ { 13, 13 }, { 13, 13 } },
	{ { 14, 14 }, { 14, 14 } },
	{ { 15, 15 }, { 15, 15 } },
	{ { 16, 16 }, { 16, 16 } },
	{ { 17, 17 }, { 17, 17 } },
	{ { 18, 18 }, { 18, 18 } },
	{ { 19, 19 }, { 19, 19 } },
	{ { 20, 20 }, { 20, 20 } },
	{ { 21, 21 }, { 21, 21 } },
	{ { 22, 22 }, { 22, 22 } },
	{ { 23, 23 }, { 23, 23 } },
	{ { 24, 24 }, { 24, 24 } },
	{ { 25, 25 }, { 25, 25 } },
	{ { 26, 26 }, { 26, 26 } },
	{ { 27, 27 }, { 27, 27 } },
	{ { 28, 28 }, { 28, 28 } },
	{ { 29, 29 }, { 29, 29 } },
	{ { 30, 30 }, { 30, 30 } },
	{ { 31, 31 }, { 31, 31 } },
	{ { 2, 2 }, { 4, 4 } },
	{ { 0, 0 }, { 31, 31 } },
	{ { 0, 12 }, { 0, 12 } },
} ;
#ifndef CVS2_REV2	/* the Dreamcast's program has no copy */
Sint32 hit_dummy_1[32] = {
	0, 100, 100, 100, 100, 200, 200, 200, 300, 300, 300, 400, 400, 400, 400, 500,
	500, 500, 500, 1000, 1000, 1000, 1000, 1500, 1500, 1500, 1500, 2000, 2000, 2000, 2000, 3000,
} ;
#endif

HIT_ST hit_st0, hit_st1 ;
Sint8 auto_guard[2] ;
Sint8 atemi_ok_flag ;	/* the hits that did something of their own */
Sint8 dm_calc_flag ;	/* set once a hit's damage is made */
Sint16 dm_buff ;	/* the damage of the hit being made */
Sint16 vital_buff0[2] ;	/* the damage of each side's last hit */
Sint16 vital_total[2] ;	/* the damage of each side's combo */
HIT_DATA *hit_keeper[2] ;	/* the attack that hit each fighter */
Sint16 guard_adj ;	/* the guard's damage */
Sint16 guard_org ;	/* and before its changes */

/* the points of a finishing hit, by its kind and the attack */
static const Sint32 fko_level_tbl[6][6] = {
	{ 2000, 5000, 10000, 2000, 20000, 40000 },
	{ 5000, 10000, 20000, 5000, 40000, 70001 },
	{ 10000, 20000, 40000, 50001, 80001, 90001 },
	{ 10000, 20000, 40000, 50001, 80001, 90001 },
	{ 10000, 20000, 40000, 50001, 80001, 90001 },
	{ 20000, 40000, 50001, 60001, 90001, 100001 },
} ;

/* the points of a hit, for the attacker */
static const Sint32 gp_at_tbl[8][3] = {
	{ -50, 500, 1001 }, { -50, 500, 1001 }, { -50, 500, 1001 }, { -30, 500, 3001 },
	{ -20, 500, 5001 }, { -20, 500, 5001 }, { -20, 500, 5001 }, { -20, 500, 5001 },
} ;

/* and for the fighter hit */
static const Sint32 gp_guard_tbl[7][3] = {
	{ -500, 50, 101 }, { -500, 50, 101 }, { -500, 50, 101 }, { -300, 50, 201 },
	{ -200, 50, 301 }, { -200, 50, 301 }, { -200, 50, 301 },
} ;


static Sint8 pl_na_check( PLAYER_WORK *w ) ;
static void player_check( void ) ;
static void dist_init( PLAYER_WORK *w ) ;
static void hit_check_sub( PLAYER_WORK *p1, PLAYER_WORK *p2 ) ;
static void hit_checker( PLAYER_WORK *p1, PLAYER_WORK *p2 ) ;
static Sint32 gp_at_sub( PLAYER_WORK *at_w, HIT_DATA *hd, HIT_ST *st ) ;
static Sint32 gp_dm_sub( PLAYER_WORK *at_w, HIT_DATA *hd, PLAYER_WORK *dm_w ) ;
static Sint32 gp_fko_sub( PLAYER_WORK *at_w, HIT_DATA *hd, HIT_ST *st ) ;
static Sint32 gp_at_calc( PLAYER_WORK *w, HIT_ST *st, int k ) ;
static Sint32 gp_dm_calc( PLAYER_WORK *w, int k ) ;
static Sint32 gp_fko_calc( HIT_ST *st, int k ) ;
static void judge_mark_add( PLAYER_WORK *w, Sint32 pts ) ;
static void fko_mark_add( PLAYER_WORK *at_w, HIT_DATA *hd, Sint32 pts ) ;
static void hit_mark_set( PLAYER_WORK *w ) ;
static void hit_mark_head( PLAYER_WORK *w ) ;
static void hit_mark_body( PLAYER_WORK *w ) ;
static void hit_mark_foot( PLAYER_WORK *w ) ;
static void hit_mark_sub( PLAYER_WORK *w ) ;
static void shl_slow_ck( PLAYER_WORK *at_w, PLAYER_WORK *dm_w ) ;
static void hit_flag_set( PLAYER_WORK *at_w, PLAYER_WORK *dm_w ) ;
static void no_guard_sub( PLAYER_WORK *at_w, PLAYER_WORK *dm_w ) ;
static void hs_timer_set( PLAYER_WORK *at_w, PLAYER_WORK *dm_w ) ;
static void dm_set_nml( PLAYER_WORK *w ) ;
static void dm_set_head0( PLAYER_WORK *w ) ;
static void dm_set_head1( PLAYER_WORK *w ) ;
static void dm_set_head2( PLAYER_WORK *w ) ;
static void dm_set_body0( PLAYER_WORK *w ) ;
static void dm_set_body1( PLAYER_WORK *w ) ;
static void dm_set_body2( PLAYER_WORK *w ) ;
static void dm_set_sit0( PLAYER_WORK *w ) ;
static void dm_set_sit1( PLAYER_WORK *w ) ;
static void dm_set_sit2( PLAYER_WORK *w ) ;
static void dm_set_tobi( PLAYER_WORK *w ) ;
static void dm_set_down( PLAYER_WORK *w ) ;
static void dm_set_vec( PLAYER_WORK *w ) ;
static void dm_set_ashi( PLAYER_WORK *w ) ;
static void dm_set_hbokki( PLAYER_WORK *w ) ;
static void dm_set_seiou( PLAYER_WORK *w ) ;
static void dm_set_bbokki( PLAYER_WORK *w ) ;
static void dm_set_kihon( PLAYER_WORK *w ) ;
static void dm_set_poison( PLAYER_WORK *w ) ;
static void dm_set_guru( PLAYER_WORK *w ) ;
static void dm_set_dkihon( PLAYER_WORK *w ) ;
static void dm_set_fdown( PLAYER_WORK *w ) ;
static void dm_set_pdown( PLAYER_WORK *w ) ;
static void dm_set_edown( PLAYER_WORK *w ) ;
static void dm_set_poidown( PLAYER_WORK *w ) ;
static void dm_set_die( PLAYER_WORK *w ) ;
static void dm_set_sleep( PLAYER_WORK *w ) ;
static void dm_set_ne( PLAYER_WORK *w ) ;
static void dm_set_kuzure( PLAYER_WORK *w ) ;
static void dm_set_ranbu( PLAYER_WORK *w ) ;
static void dm_set_land( PLAYER_WORK *w ) ;
static void piyo_calc( PLAYER_WORK *w ) ;
static void damage_set( PLAYER_WORK *at_w, PLAYER_WORK *dm_w ) ;
static void grd_special( PLAYER_WORK *at_w, PLAYER_WORK *dm_w ) ;
static int grd_enable_ck( PLAYER_WORK *dm_w, PLAYER_WORK *at_w, HIT_DATA *at_tbl ) ;
static void total_calc( PLAYER_WORK *dm_w, HIT_DATA *atck_ad ) ;
static void calc_die_set( PLAYER_WORK *at_w, PLAYER_WORK *dm_w ) ;
static void pshl_vs_sub( PLAYER_WORK *w1, PLAYER_WORK *w2 ) ;
static void pshl_damage( PLAYER_WORK *w ) ;
static void pshl_pl_hit( PLAYER_WORK *w, PLAYER_WORK *em ) ;
static void oshi_check( PLAYER_WORK *w1, PLAYER_WORK *w2 ) ;
static void kabe_oshi_set( PLAYER_WORK *w1, PLAYER_WORK *w2, Sint16 len ) ;
static void oshi_set( PLAYER_WORK *w1, PLAYER_WORK *w2, Sint16 len, Uint8 dir ) ;
static int hit_range_ck2( PLAYER_WORK *at_w, PLAYER_WORK *dm_w, HIT_BOX *range1, HIT_BOX *range2 ) ;

/****************************************************************/
/*			The hit check, each frame of the fight				*/
/****************************************************************/
void hit_ck0( void )
{
	player_work[0].hit_adrs_buff = NULL ;
	player_work[1].hit_adrs_buff = NULL ;
	player_work[0].hit_pl_buff = NULL ;
	player_work[1].hit_pl_buff = NULL ;
	player_work[0].counter_flag = 0 ;
	player_work[1].counter_flag = 0 ;
	player_work[0].shot_dm_flag = 0 ;
	player_work[1].shot_dm_flag = 0 ;
	player_work[0].no_dm_flag = 0 ;
	player_work[1].no_dm_flag = 0 ;
#ifdef TARGET_DC
	if( !Sys->guard_type[0] ) auto_guard[0] = 0 ;	/* the Dreamcast's keeps them for the other settings */
	if( !Sys->guard_type[1] ) auto_guard[1] = 0 ;
#else
	auto_guard[0] = 0 ;
	auto_guard[1] = 0 ;
#endif
	if( player_work[0].pl_special_req == 0 && player_work[1].pl_special_req == 0 ){
		if( Sys->guard_type[0] == 2 ) auto_guard[0] = 2 ;
		if( Sys->guard_type[1] == 2 ) auto_guard[1] = 2 ;
		if( auto_guard[0] != 0 ) auto_guard[0] -- ;
		if( auto_guard[1] != 0 ) auto_guard[1] -- ;
		dist_init( &player_work[0] ) ;
		dist_init( &player_work[1] ) ;
		pshl_pshl_check() ;
		dist_init( &player_work[0] ) ;
		dist_init( &player_work[1] ) ;
		player_check() ;
		dist_init( &player_work[0] ) ;
		dist_init( &player_work[1] ) ;
		pshl_pl_check() ;
	}
	if( Sys->pl_na_timer ){
		Sys->pl_na_timer -- ;
	} else if( Sys->stage_timer == 300 && Sys->first_attack == 0 ){
		Sys->pl_na_timer = 300 ;
		if( Sys->game_status != PLAY_DEMO ){
			if( player_work[0].pl_dead_vc == 0 && player_work[1].pl_dead_vc == 0 ){
				if( na_check() == 1 ) CpSnd_na_vo_Req( 0x8c, 8 ) ;
			}
		}
	}
}

/*==============================================================*/
Sint8 na_check( void )
{
	if( !pl_na_check( &player_work[0] ) || !pl_na_check( &player_work[1] ) ) return 0 ;
	return 1 ;
}

/*==============================================================*/
static Sint8 pl_na_check( PLAYER_WORK *w )
{
	if( w->pl_enemy_flag ){
		if( w->pl_type == PL_AKUMA || w->pl_type == PL_RUGAL || w->pl_type == PL_SHIN_GOUKI || w->pl_type == PL_GOD_RUGAL ) return 0 ;
	}
	return 1 ;
}

/*==============================================================*/
static void player_check( void )
{
	pl_ck_sub( &player_work[0], &player_work[1] ) ;
	pl_ck_sub( &player_work[1], &player_work[0] ) ;
	hit_checker( &player_work[0], &player_work[1] ) ;
}

/*==============================================================*/
/*	at_w's attack against dm_w's three body boxes				*/
/*==============================================================*/
void pl_ck_sub( PLAYER_WORK *at_w, PLAYER_WORK *dm_w )
{
	HIT_DATA *atck_ptr ;
	Sint16 d0 ;

	atck_ptr = &at_w->atck_tbl_ptr[at_w->code_ptr->atck_no] ;
	at_w->atari_ok_bit = 0 ;
	if( dm_w->jump_flag != 0 && dm_w->aerial_timer == 0 && atck_ptr->max_combo < dm_w->tobi_cnt && at_w->oricom_flag == 0 ) return ;
	if( at_w->be_flag != 1 ) return ;
	if( at_w->no_hit_flag != 0 ) return ;
	if( at_w->catch_flag != 0 ) return ;
	if( vs_no_hit_ck( dm_w ) != 1 ) return ;
	if( at_w->all_hit_ok == 0 && dm_w->code_ptr->guard == -1 ) return ;
	if( at_w->code_ptr->atck_no != 0 ){
		if( at_shl_ck( at_w ) == 1 || dm_w->hit_type != atck_ptr->atck_type ){
			if( dm_w->pat_tbl_ptr->head ){
				if( hit_range_ck( at_w, dm_w, &atck_ptr->box, &dm_w->head_tbl_ptr[dm_w->pat_tbl_ptr->head] ) == 1 ){
					at_w->atari_ok_bit += 1 ;
					dm_w->head_x0 = dm_w->hit_mark_x0 ;
					dm_w->head_x1 = dm_w->hit_mark_x1 ;
					d0 = dm_w->hit_mark_x0 - dm_w->hit_mark_x1 ;
					if( d0 < 0 ) d0 = -d0 ;
					dm_w->head_dist = d0 ;
					dm_w->head_y0 = dm_w->hit_mark_y0 ;
					dm_w->head_y1 = dm_w->hit_mark_y1 ;
					d0 = dm_w->hit_mark_y0 - dm_w->hit_mark_y1 ;
					if( d0 < 0 ) d0 = -d0 ;
					dm_w->head_dist = d0 + dm_w->head_dist ;
				}
			}
			if( dm_w->pat_tbl_ptr->body ){
				if( hit_range_ck( at_w, dm_w, &atck_ptr->box, &dm_w->body_tbl_ptr[dm_w->pat_tbl_ptr->body] ) == 1 ){
					at_w->atari_ok_bit += 2 ;
					dm_w->body_x0 = dm_w->hit_mark_x0 ;
					dm_w->body_x1 = dm_w->hit_mark_x1 ;
					d0 = dm_w->hit_mark_x0 - dm_w->hit_mark_x1 ;
					if( d0 < 0 ) d0 = -d0 ;
					dm_w->body_dist = d0 ;
					dm_w->body_y0 = dm_w->hit_mark_y0 ;
					dm_w->body_y1 = dm_w->hit_mark_y1 ;
					d0 = dm_w->hit_mark_y0 - dm_w->hit_mark_y1 ;
					if( d0 < 0 ) d0 = -d0 ;
					dm_w->body_dist = d0 + dm_w->body_dist ;
				}
			}
			if( dm_w->pat_tbl_ptr->foot ){
				if( hit_range_ck( at_w, dm_w, &atck_ptr->box, &dm_w->foot_tbl_ptr[dm_w->pat_tbl_ptr->foot] ) == 1 ){
					at_w->atari_ok_bit += 4 ;
					dm_w->foot_x0 = dm_w->hit_mark_x0 ;
					dm_w->foot_x1 = dm_w->hit_mark_x1 ;
					d0 = dm_w->hit_mark_x0 - dm_w->hit_mark_x1 ;
					if( d0 < 0 ) d0 = -d0 ;
					dm_w->foot_dist = d0 ;
					dm_w->foot_y0 = dm_w->hit_mark_y0 ;
					dm_w->foot_y1 = dm_w->hit_mark_y1 ;
					d0 = dm_w->hit_mark_y0 - dm_w->hit_mark_y1 ;
					if( d0 < 0 ) d0 = -d0 ;
					dm_w->foot_dist = d0 + dm_w->foot_dist ;
				}
			}
			if( at_w->atari_ok_bit ){
				dm_w->hit_adrs_buff = atck_ptr ;
				dm_w->hit_pl_buff = at_w ;
			}
		}
	}
	if( dbg_flag_ck( 0, 6 ) ){
		at_w->atari_ok_bit ++ ;
		dm_w->damage_new = 0 ;
		atck_ptr = &at_w->atck_tbl_ptr[1] ;
		dm_w->hit_adrs_buff = atck_ptr ;
		dm_w->hit_pl_buff = at_w ;
	}
}

/*==============================================================*/
static void dist_init( PLAYER_WORK *w )
{
	w->head_dist = 0xffff ;
	w->body_dist = 0xffff ;
	w->foot_dist = 0xffff ;
	w->head_x0 = 0xffff ;
	w->head_y0 = 0xffff ;
	w->body_x0 = 0xffff ;
	w->body_y0 = 0xffff ;
	w->foot_x0 = 0xffff ;
	w->foot_y0 = 0xffff ;
}

/*==============================================================*/
int vs_no_hit_ck( PLAYER_WORK *w )
{
	if( w->be_flag == 1 && w->catch_flag == 0 && w->muteki_flag == 0 && w->ori_muteki_timer == 0 && w->muteki_timer == 0 && w->hit_muteki_timer == 0
	 && w->pl_piyo_flag == 0 && w->code_ptr->hit_no ) return 1 ;
	return 0 ;
}

/*==============================================================*/
/*	Each side's state before the hits are taken					*/
/*==============================================================*/
static void hit_check_sub( PLAYER_WORK *p1, PLAYER_WORK *p2 )
{
	if( p1->routine_1 != 1 && p1->routine_1 != 3 ){
		hit_st0.routine_1 = p1->routine_1 ;
		hit_st0.routine_2 = p1->routine_2 ;
		hit_st0.routine_3 = p1->routine_3 ;
		hit_st0.atck_level = p1->atck_level ;
		hit_st0.atck_hit = p1->code_ptr->atck_no ;
	}
	if( p2->routine_1 != 1 && p2->routine_1 != 3 ){
		hit_st1.routine_1 = p2->routine_1 ;
		hit_st1.routine_2 = p2->routine_2 ;
		hit_st1.routine_3 = p2->routine_3 ;
		hit_st1.atck_level = p2->atck_level ;
		hit_st1.atck_hit = p2->code_ptr->atck_no ;
	}
}

/*==============================================================*/
/*	The hits taken, and their points							*/
/*==============================================================*/
static void hit_checker( PLAYER_WORK *p1, PLAYER_WORK *p2 )
{
	hit_check_sub( p1, p2 ) ;
	if( p1->be_flag == 1 && p2->be_flag == 1 ){
		if( p1->hit_adrs_buff ){
			if( p2->hit_adrs_buff ){
				dm_data_set( p1, p2 ) ;
				dm_data_set( p2, p1 ) ;
				gp_at_checker( p1, p2, &hit_st1 ) ;
			} else {
				dm_data_set( p2, p1 ) ;
			}
			gp_at_checker( p2, p1, &hit_st0 ) ;
			return ;
		}
		if( p2->hit_adrs_buff ){
			dm_data_set( p1, p2 ) ;
			gp_at_checker( p1, p2, &hit_st1 ) ;
		}
	}
}

/*==============================================================*/
void gp_at_checker( PLAYER_WORK *at_w, PLAYER_WORK *dm_w, HIT_ST *st )
{
	if( dm_w->no_dm_flag ) return ;
	if( dm_w->damage_new >= 0 ){
		judge_mark_add( at_w, gp_at_sub( at_w, dm_w->hit_adrs_buff, st ) ) ;
	} else if( dm_w->pl_dead_vc == 1 ){
		dm_w->pl_dead_vc = 2 ;
		fko_mark_add( at_w, dm_w->hit_adrs_buff, gp_fko_sub( at_w, dm_w->hit_adrs_buff, st ) ) ;
	}
	if( dm_w->routine_1 == 1 || dm_w->routine_1 == 3 ){
		if( at_w->routine_1 != 2 || ( dm_w->pl_damage_flag && dm_w->dm_dm_cnt == 1 ) ){
			judge_mark_add( dm_w, gp_dm_sub( at_w, dm_w->hit_adrs_buff, dm_w ) ) ;
		}
	}
}

/*==============================================================*/
static Sint32 gp_at_sub( PLAYER_WORK *at_w, HIT_DATA *hd, HIT_ST *st )
{
	if( at_w->oricom_flag ) return gp_at_calc( at_w, st, 6 ) ;
	if( hd->waz_kind == WAZA_SUPER ){
		switch( at_w->atck_level ){
		case 0 :
		default :
			return gp_at_calc( at_w, st, 4 ) ;
			break ;
		case 1 :
			return gp_at_calc( at_w, st, 5 ) ;
			break ;
		case 2 :
			return gp_at_calc( at_w, st, 7 ) ;
		}
	}
	if( hd->waz_kind == WAZA_SPECIAL ) return gp_at_calc( at_w, st, 3 ) ;
	if( hd->waz_kind == WAZA_NODEATH ) return gp_at_calc( at_w, st, 3 ) ;
	switch( at_w->atck_level ){
	case 0 :
	default :
		return gp_at_calc( at_w, st, 0 ) ;
		break ;
	case 1 :
		return gp_at_calc( at_w, st, 1 ) ;
		break ;
	case 2 :
		return gp_at_calc( at_w, st, 2 ) ;
	}
}

/*==============================================================*/
static Sint32 gp_dm_sub( PLAYER_WORK *at_w, HIT_DATA *hd, PLAYER_WORK *dm_w )
{
	if( at_w->oricom_flag ) return gp_dm_calc( dm_w, 5 ) ;
	if( hd->waz_kind == WAZA_SUPER ){
		switch( at_w->atck_level ){
		case 0 :
		default :
			return gp_dm_calc( dm_w, 4 ) ;
			break ;
		case 1 :
			return gp_dm_calc( dm_w, 5 ) ;
			break ;
		case 2 :
			return gp_dm_calc( dm_w, 6 ) ;
		}
	}
	if( hd->waz_kind == WAZA_SPECIAL ) return gp_dm_calc( dm_w, 3 ) ;
	if( hd->waz_kind == WAZA_NODEATH ) return gp_dm_calc( dm_w, 3 ) ;
	switch( at_w->atck_level ){
	case 0 :
	default :
		return gp_dm_calc( dm_w, 0 ) ;
		break ;
	case 1 :
		return gp_dm_calc( dm_w, 1 ) ;
		break ;
	case 2 :
		return gp_dm_calc( dm_w, 2 ) ;
	}
}

/*==============================================================*/
static Sint32 gp_fko_sub( PLAYER_WORK *at_w, HIT_DATA *hd, HIT_ST *st )
{
	if( at_w->oricom_flag ) return gp_fko_calc( st, 4 ) ;
	if( hd->waz_kind == WAZA_SUPER ){
		switch( at_w->atck_level ){
		case 0 :
		default :
			return gp_fko_calc( st, 2 ) ;
			break ;
		case 1 :
			return gp_fko_calc( st, 3 ) ;
			break ;
		case 2 :
			return gp_fko_calc( st, 5 ) ;
		}
	}
	if( hd->waz_kind == WAZA_SPECIAL ) return gp_fko_calc( st, 1 ) ;
	if( hd->waz_kind == WAZA_NODEATH ) return gp_fko_calc( st, 1 ) ;
	else
		return gp_fko_calc( st, 0 ) ;
}

/*==============================================================*/
static Sint32 gp_at_calc( PLAYER_WORK *w, HIT_ST *st, int k )
{
	PLAYER_WORK *em = w->vs_player ;
	int i ;

	if( em->grd_disable != 0 || em->guard_break_flag != 0 ){
#ifdef CVS2_REV2
		st->routine_1 = em->routine_1 ;	/* the Dreamcast's keeps the state the fighter is in */
		st->routine_2 = em->routine_2 ;
		st->routine_3 = em->routine_3 ;
		st->atck_level = 0 ;
		st->atck_hit = 0 ;
		st->guard_buff = 0 ;
#endif
		goto other ;
	}
	if( ( st->guard_buff || st->routine_2 == 13 || st->routine_2 == 18 || ( st->routine_1 == 0 && st->routine_2 == 6 ) )
	 && em->routine_1 != 3 ){
		i = 0 ;
		gp_judge( w, 2 ) ;
	} else if( st->atck_hit ){
		i = 2 ;
		gp_judge( w, 0 ) ;
	} else {
other :
		i = 1 ;
		gp_judge( w, 1 ) ;
	}
	return gp_at_tbl[k][i] ;
}

/*==============================================================*/
static Sint32 gp_dm_calc( PLAYER_WORK *w, int k )
{
	int i ;

	if( w->dam_type == -1 && w->routine_1 != 3 && w->damage_new >= 0 && w->grd_disable == 0 && w->guard_break_flag == 0 ){
		if( gp_guard_timer[w->pl_id] <= 8 ){
			i = 2 ;
			gp_judge( w, 0 ) ;
		} else {
			i = 1 ;
			gp_judge( w, 1 ) ;
		}
	} else {
		i = 0 ;
		gp_judge( w, 2 ) ;
	}
	return gp_guard_tbl[k][i] ;
}

/*==============================================================*/
static Sint32 gp_fko_calc( HIT_ST *st, int k )
{
	int i ;

	if( st->routine_2 == 8 ){
		if( st->atck_hit ) i = 5 ;
		else i = 4 ;
	} else if( st->routine_2 == 7 ){
		i = 2 ;
	} else if( st->routine_2 == 5 || ( st->routine_2 == 3 && st->routine_3 == 3 ) ){
		i = 1 ;
	} else {
		i = 0 ;
	}
	return fko_level_tbl[k][i] ;
}

/*==============================================================*/
static void judge_mark_add( PLAYER_WORK *w, Sint32 pts )
{
	pl_gp_calc( w, pts, -1 ) ;
}

/*==============================================================*/
/*	The points of a finishing hit								*/
/*==============================================================*/
static void fko_mark_add( PLAYER_WORK *at_w, HIT_DATA *hd, Sint32 pts )
{
	PLAYER_WORK *em = at_w->vs_player ;
	PLAYER_WORK *aw = em->hit_pl_buff ;

	Sys->akebono_type = 0 ;
	if( at_w->damage_new >= 0 && em->damage_new < 0 ){
		if( at_w->pl_enemy_flag == 0 ) bonus_gp_calc( at_w, pts ) ;
		else pl_gp_calc( em, -pts, -1 ) ;
		at_w->finish_kind = hd->waz_kind ;
		if( at_w->finish_kind == 3 ) at_w->finish_kind = 1 ;
		if( at_w->finish_kind == 2 ) Sys->akebono_type = at_w->snk_groove + 2 ;
		if( aw->oricom_flag ){
			at_w->finish_kind = 4 ;
			Sys->akebono_type = at_w->snk_groove + 2 ;
		}
		if( pts > 50000 ){
			at_w->finish_kind = 5 ;
			Sys->akebono_type = 1 ;
		}
		if( at_w->pl_type == PL_AKUMA && at_w->pl_sp_kind == 11 && at_w->routine_2 == 8 && at_w->routine_3 == 6 ) Sys->akebono_type = 4 ;
		if( at_w->pl_type == PL_SHIN_GOUKI && at_w->pl_sp_kind == 11 && at_w->routine_2 == 8 && at_w->routine_3 == 6 ) Sys->akebono_type = 4 ;
		if( at_w->pl_type == PL_EVIL_RYU && at_w->pl_sp_kind == 7 && at_w->routine_2 == 8 && at_w->routine_3 == 6 ) Sys->akebono_type = 4 ;
		if( at_w->pl_type == PL_GOD_RUGAL && at_w->pl_sp_kind == 12 && at_w->routine_2 == 8 && at_w->routine_3 == 6 ) Sys->akebono_type = 4 ;
		if( !pl_finishes( em ) ) Sys->akebono_type = 0 ;	/* a tag team's next is still to come */
	}
}

/*==============================================================*/
/*	at_w's attack has hit dm_w									*/
/*==============================================================*/
void dm_data_set( PLAYER_WORK *at_w, PLAYER_WORK *dm_w )
{
	atemi_ok_flag = 0 ;
	damage_set( at_w, dm_w ) ;
#ifndef CVS2_REV2
	sp_point_set( dm_w ) ;
#endif
	if( atemi_ok_flag == 0 ){
		calc_main( at_w, dm_w ) ;
		hs_timer_set( at_w, dm_w ) ;
		shl_slow_ck( at_w, dm_w ) ;
		shock_set( at_w, dm_w ) ;
		hit_mark_set( dm_w ) ;
		hit_flag_set( at_w, dm_w ) ;
		score_set( dm_w ) ;
	}
#ifdef CVS2_REV2
	sp_point_set( dm_w ) ;	/* on the Dreamcast, last */
#endif
}

/*==============================================================*/
void score_set( PLAYER_WORK *w )
{
#ifndef CVS2_REV2
	HIT_DATA *at_tbl = w->hit_adrs_buff ;

	if( 0 ){	/* left out */
		at_tbl->atck_type = 0 ;
	}
#endif
}

/*==============================================================*/
/*	The hit's place, from the body box it hit nearest			*/
/*==============================================================*/
static void hit_mark_set( PLAYER_WORK *w )
{
	if( w->body_dist > w->head_dist ){
		if( w->foot_dist > w->head_dist ) hit_mark_head( w ) ;
		else hit_mark_foot( w ) ;
	} else if( w->body_dist < w->foot_dist ){
		hit_mark_body( w ) ;
	} else {
		hit_mark_foot( w ) ;
	}
	w->pl_dm_cnt ++ ;
}

/*==============================================================*/
static void hit_mark_head( PLAYER_WORK *w )
{
	w->hit_mark_x0 = w->head_x0 ;
	w->hit_mark_x1 = w->head_x1 ;
	w->hit_mark_y0 = w->head_y0 ;
	w->hit_mark_y1 = w->head_y1 ;
	hit_mark_sub( w ) ;
}

/*==============================================================*/
static void hit_mark_body( PLAYER_WORK *w )
{
	w->hit_mark_x0 = w->body_x0 ;
	w->hit_mark_x1 = w->body_x1 ;
	w->hit_mark_y0 = w->body_y0 ;
	w->hit_mark_y1 = w->body_y1 ;
	hit_mark_sub( w ) ;
}

/*==============================================================*/
static void hit_mark_foot( PLAYER_WORK *w )
{
	w->hit_mark_x0 = w->foot_x0 ;
	w->hit_mark_x1 = w->foot_x1 ;
	w->hit_mark_y0 = w->foot_y0 ;
	w->hit_mark_y1 = w->foot_y1 ;
	hit_mark_sub( w ) ;
}

/*==============================================================*/
/*	The hit's sound and its mark, half way between the boxes	*/
/*==============================================================*/
static void hit_mark_sub( PLAYER_WORK *w )
{
	HIT_DATA *at_tbl = w->hit_adrs_buff ;
	Sint16 x, y ;

	if( at_tbl->quake_kind >= 0 ) cam_shake_set( at_tbl->quake_kind ) ;
	x = ( w->hit_mark_x0 - w->hit_mark_x1 ) / 2 + w->hit_mark_x1 ;
	y = ( w->hit_mark_y0 - w->hit_mark_y1 ) / 2 + w->hit_mark_y1 ;
	w->hit_mark_x = x ;
	w->hit_mark_y = y ;
	if( w->dam_type < 0 ){
		if( w->guard_break_flag == 0 ){
			if( at_tbl->hmk_kind >= 0 ) ef_guard_set( w ) ;
			pl_guard_sd( w ) ;
		} else {
			ef_gcrush_set( w ) ;
		}
	} else {
		if( at_tbl->hmk_kind >= 0 ) ef_hit_set( w ) ;
		if( at_tbl->sound_No != -1 ) pl_hit_tbl_sd( w, at_tbl->sound_No ) ;
	}
}

/*==============================================================*/
static void shl_slow_ck( PLAYER_WORK *at_w, PLAYER_WORK *dm_w )
{
	PLAYER_WORK *mw = at_w->master_add ;
	HIT_DATA *hd = dm_w->hit_adrs_buff ;

	if( at_shl_ck( at_w ) == 1 ){
		dm_w->shot_dm_flag = 1 ;
		if( hd->waz_kind == WAZA_SUPER ){
			mw->shl_hit_flag = 2 ;
			dm_w->shl_hit_flag = -2 ;
		} else {
			mw->shl_hit_flag = 1 ;
			dm_w->shl_hit_flag = -1 ;
		}
	}
}

/*==============================================================*/
static void hit_flag_set( PLAYER_WORK *at_w, PLAYER_WORK *dm_w )
{
	PLAYER_WORK *mw = at_w->master_add ;
	HIT_DATA *hd = dm_w->hit_adrs_buff ;

	if( dm_w->dam_type == -1 ){
		at_w->hit_flag = -1 ;
		if( at_shl_ck( at_w ) == 1 ){
			if( hd->waz_kind == WAZA_SUPER ) mw->shl_hit_flag = -2 ;
			else mw->shl_hit_flag = -1 ;
		}
	}
}

/*==============================================================*/
static void no_guard_sub( PLAYER_WORK *at_w, PLAYER_WORK *dm_w )
{
	no_guard_set( at_w, dm_w ) ;
	shl_slow_ck( at_w, dm_w ) ;
	shock_set( at_w, dm_w ) ;
	hit_flag_set( at_w, dm_w ) ;
}

/*==============================================================*/
/*	The frames each side stops for at the hit					*/
/*==============================================================*/
static void hs_timer_set( PLAYER_WORK *at_w, PLAYER_WORK *dm_w )
{
	HIT_DATA *hd = dm_w->hit_adrs_buff ;
	Uint8 *hs_ptr ;
	Uint8 at, dm ;

	if( hd->hs_kind >= 0 ){
		if( dm_w->dam_type != -1 ) hs_ptr = hs_timer_tbl[hd->hs_kind][0] ;
		else hs_ptr = hs_timer_tbl[hd->hs_kind][1] ;
		at = hs_ptr[0] ;
		dm = hs_ptr[1] ;
		if( dm_w->guard_break_flag ){
			if( at < 16 ) at = 16 ;
			if( dm < 16 ) dm = 16 ;
		}
		at_w->hs_timer = at ;
		dm_w->hs_timer = dm ;
	} else {
		at_w->hs_timer = 0 ;
		dm_w->hs_timer = 0 ;
	}
	if( at_w->oricom_flag != 0 ){
		at_w->hs_timer = at_w->hs_timer / 2 ;
		dm_w->hs_timer = dm_w->hs_timer / 2 ;
	}
}

/*==============================================================*/
/*	dm_w takes the hit: its reaction, its stun and the combo	*/
/*==============================================================*/
void no_guard_set( PLAYER_WORK *at_w, PLAYER_WORK *dm_w )
{
	static void ( *dm_set_nml_jmp[] )( PLAYER_WORK *w, HIT_DATA *at_tbl ) = {
		dm_set_nml, dm_set_nml, dm_set_nml, dm_set_head0, dm_set_head1,
		dm_set_head2, dm_set_body0, dm_set_body1, dm_set_body2, dm_set_sit0,
		dm_set_sit1, dm_set_sit2, dm_set_tobi, dm_set_down, dm_set_ashi,
		dm_set_dkihon, dm_set_hbokki, dm_set_bbokki, dm_set_dkihon, dm_set_kihon,
		dm_set_kihon, dm_set_fdown, dm_set_kihon, dm_set_kihon, dm_set_pdown,
		dm_set_dkihon, dm_set_guru, dm_set_dkihon, dm_set_dkihon, dm_set_dkihon,
		dm_set_sleep, dm_set_dkihon, dm_set_ne, dm_set_kuzure, dm_set_kuzure,
		dm_set_kihon, dm_set_kihon, dm_set_poison, dm_set_nml, dm_set_ranbu,
		dm_set_kihon, dm_set_kihon, dm_set_poidown, dm_set_vec, dm_set_vec,
		dm_set_vec, dm_set_vec, dm_set_vec, dm_set_land, dm_set_seiou
	} ;
	static void ( *dm_set_jmp_jmp[] )( PLAYER_WORK *w, HIT_DATA *at_tbl ) = {
		dm_set_tobi, dm_set_tobi, dm_set_tobi, dm_set_tobi, dm_set_tobi,
		dm_set_tobi, dm_set_tobi, dm_set_tobi, dm_set_tobi, dm_set_tobi,
		dm_set_tobi, dm_set_tobi, dm_set_tobi, dm_set_down, dm_set_ashi,
		dm_set_down, dm_set_down, dm_set_down, dm_set_dkihon, dm_set_fdown,
		dm_set_fdown, dm_set_fdown, dm_set_pdown, dm_set_pdown, dm_set_pdown,
		dm_set_dkihon, dm_set_guru, dm_set_edown, dm_set_dkihon, dm_set_down,
		dm_set_sleep, dm_set_dkihon, dm_set_ne, dm_set_down, dm_set_down,
		dm_set_edown, dm_set_edown, dm_set_poison, dm_set_down, dm_set_ranbu,
		dm_set_poidown, dm_set_poidown, dm_set_poidown, dm_set_vec, dm_set_vec,
		dm_set_vec, dm_set_vec, dm_set_vec, dm_set_land, dm_set_guru
	} ;
	PLAYER_WORK *w = at_w ;
	HIT_DATA *at_tbl = dm_w->hit_adrs_buff ;

	if( at_shl_ck( at_w ) == 1 ) w = at_w->master_add ;
	if( !Sys->first_attack ){
		Sys->first_attack = dm_w->master_id + 1 ;
		if( w->pl_enemy_flag ) w->vs_player->first_atck_cnt ++ ;
	}
	dm_cnt_calc( w, dm_w ) ;
	dm_w->pl_damage_flag = 1 ;
	dm_w->reversal_ok = 0 ;
	if( dm_w->pl_atck_flag != 0 && dm_w->frame_act->yoke_no >= 0 ){
		dm_w->counter_flag = 1 ;
		dm_w->counter_req = 1 ;
		pl_counter_sd( dm_w ) ;
	}
	if( dm_w->keep_r_no1 == 0 && dm_w->keep_r_no2 == 16 ){
		dm_w->counter_flag = 1 ;
		dm_w->counter_req = 1 ;
		pl_counter_sd( dm_w ) ;
	}
#ifdef TARGET_DC
	if( dm_w->counter_flag == 0 ){
		switch( Sys->counter_ok[dm_w->pl_id] ){
		case 2 :
			if( Rnd() & 1 ) break ;
		case 1 :
			if( dm_w->keep_r_no1 == 1 || dm_w->keep_r_no1 == 3 ) break ;
			dm_w->counter_flag = 1 ;
			dm_w->counter_req = 1 ;
			pl_counter_sd( dm_w ) ;
		case 0 :
			break ;
		}
	}
#endif
	piyo_calc( dm_w ) ;
	if( dm_w->damage_new < 0 ){
		dm_calc_die( dm_w ) ;
		return ;
	} else if( Sys->stage_timer < 300 && Sys->pl_na_timer == 0 && ( at_tbl->waz_kind != WAZA_NORMAL || at_w->oricom_flag ) ){
		Sys->pl_na_timer = 300 ;
		if( Sys->game_status != PLAY_DEMO ){
			if( player_work[0].pl_dead_vc == 0 && player_work[1].pl_dead_vc == 0 ){
				if( na_check() == 1 ) CpSnd_na_vo_Req( 0x8d, 8 ) ;
			}
		}
	}
	dm_w->down_esc_disable = at_tbl->down_esc ;
	if( at_tbl->slow_type ) slow_time_set( dm_w, at_tbl->slow_type ) ;
	if( at_tbl->waz_kind == WAZA_SUPER ){
		dm_w->down_esc_disable = 1 ;
		Vib_req( dm_w->pl_id, 5 ) ;
	}
	if( at_tbl->waz_kind == WAZA_SPECIAL ) Vib_req( dm_w->pl_id, 4 ) ;
	if( at_tbl->waz_kind == WAZA_NODEATH ) Vib_req( dm_w->pl_id, 4 ) ;
#ifdef CVS2_REV2
	if( at_tbl->waz_kind == WAZA_NORMAL ) Vib_req( dm_w->pl_id, 3 ) ;
#else
	if( at_tbl->waz_kind == WAZA_NORMAL && at_w->atck_level ) Vib_req( dm_w->pl_id, 3 ) ;
#endif
	if( dm_w->pl_piyo_flag != 0 || dm_w->jump_flag ) dm_set_jmp_jmp[at_tbl->dmg_kind]( dm_w, at_tbl ) ;
	else dm_set_nml_jmp[at_tbl->dmg_kind]( dm_w, at_tbl ) ;
	if( dm_w->dam_type == 12 ){
		if( dm_w->pl_dead_vc == 0 ){
			pl_all_stop( dm_w ) ;
			CpSnd_pl_vo_Req( dm_w, ( Rnd() & 1 ) + 2 ) ;
		}
	} else if( dm_w->down_flag != 0 ){
		if( dm_w->pl_dead_vc == 0 ){
			pl_all_stop( dm_w ) ;
			CpSnd_pl_vo_Req( dm_w, ( Rnd() & 1 ) + 2 ) ;
		}
	} else {
		pl_dm1_sd( dm_w ) ;
	}
}

/*==============================================================*/
/*	The hit has beaten dm_w, or caught it in the air			*/
/*==============================================================*/
void dm_calc_die( PLAYER_WORK *dm_w )
{
	static void ( *dm_air_jmp[] )( PLAYER_WORK *w ) = {
		dm_set_die, dm_set_die, dm_set_die, dm_set_die, dm_set_die,
		dm_set_die, dm_set_die, dm_set_die, dm_set_die, dm_set_die,
		dm_set_die, dm_set_die, dm_set_die, dm_set_die, dm_set_die,
		dm_set_die, dm_set_die, dm_set_die, dm_set_dkihon, dm_set_fdown,
		dm_set_fdown, dm_set_fdown, dm_set_pdown, dm_set_pdown, dm_set_pdown,
		dm_set_dkihon, dm_set_guru, dm_set_edown, dm_set_dkihon, dm_set_dkihon,
		dm_set_sleep, dm_set_dkihon, dm_set_ne, dm_set_die, dm_set_die,
		dm_set_edown, dm_set_edown, dm_set_pdown, dm_set_down, dm_set_down,
		dm_set_poidown, dm_set_poidown, dm_set_poidown, dm_set_vec, dm_set_vec,
		dm_set_vec, dm_set_vec, dm_set_vec, dm_set_die, dm_set_seiou
	} ;
	HIT_DATA *hd = dm_w->hit_adrs_buff ;

	Vib_req( dm_w->pl_id, 5 ) ;
	if( dm_w->jump_flag == 0 && ( dm_w->guard_buff || hd->dmg_kind == 33 || hd->dmg_kind == 34 ) ){
		dm_w->pl_stand_flag = 0 ;
		dm_w->down_flag = 1 ;
		dm_w->muteki_flag = 1 ;
		dm_w->dam_type = 34 ;
		dm_set_h_back( dm_w ) ;
		pl_die2_sd( dm_w ) ;
		if( hd->slow_type ) slow_time_set( dm_w, hd->slow_type ) ;
	} else {
		dm_w->down_flag = 1 ;
		dm_w->pl_damage_flag = 1 ;
		dm_w->guard_break_flag = 0 ;
		dm_w->dam_type = hd->dmg_kind ;
		if( hd->slow_type ) slow_time_set( dm_w, hd->slow_type ) ;
		dm_air_jmp[hd->dmg_kind]( dm_w ) ;
		pl_die1_sd( dm_w ) ;
	}
}

/*==============================================================*/
/*	The reactions, by the hit's unk_0d							*/
/*==============================================================*/
static void dm_set_nml( PLAYER_WORK *w )
{
	HIT_DATA *hd = w->hit_adrs_buff ;

	if( w->head_dist < w->body_dist ){
		if( hd->dmg_kind == 0 ) dm_set_head0( w ) ;
		else if( hd->dmg_kind == 1 ) dm_set_head1( w ) ;
		else dm_set_head2( w ) ;
	} else {
		if( hd->dmg_kind == 0 ) dm_set_body0( w ) ;
		else if( hd->dmg_kind == 1 ) dm_set_body1( w ) ;
		else dm_set_body2( w ) ;
	}
}

/*==============================================================*/
static void dm_set_head0( PLAYER_WORK *w )
{
	if( w->pl_stand_flag == 0 ){
		w->dam_type = 3 ;
		dm_set_h_back( w ) ;
	} else {
		dm_set_sit0( w ) ;
	}
}

/*==============================================================*/
static void dm_set_head1( PLAYER_WORK *w )
{
	if( w->pl_stand_flag == 0 ){
		w->dam_type = 4 ;
		dm_set_h_back( w ) ;
	} else {
		dm_set_sit1( w ) ;
	}
}

/*==============================================================*/
static void dm_set_head2( PLAYER_WORK *w )
{
	if( w->pl_stand_flag == 0 ){
		w->dam_type = 5 ;
		dm_set_h_back( w ) ;
	} else {
		dm_set_sit2( w ) ;
	}
}

/*==============================================================*/
static void dm_set_body0( PLAYER_WORK *w )
{
	if( w->pl_stand_flag == 0 ){
		w->dam_type = 6 ;
		dm_set_h_back( w ) ;
	} else {
		dm_set_sit0( w ) ;
	}
}

/*==============================================================*/
static void dm_set_body1( PLAYER_WORK *w )
{
	if( w->pl_stand_flag == 0 ){
		w->dam_type = 7 ;
		dm_set_h_back( w ) ;
	} else {
		dm_set_sit1( w ) ;
	}
}

/*==============================================================*/
static void dm_set_body2( PLAYER_WORK *w )
{
	if( w->pl_stand_flag == 0 ){
		w->dam_type = 8 ;
		dm_set_h_back( w ) ;
	} else {
		dm_set_sit2( w ) ;
	}
}

/*==============================================================*/
static void dm_set_sit0( PLAYER_WORK *w )
{
	w->dam_type = 9 ;
	dm_set_h_back( w ) ;
}

/*==============================================================*/
static void dm_set_sit1( PLAYER_WORK *w )
{
	w->dam_type = 10 ;
	dm_set_h_back( w ) ;
}

/*==============================================================*/
static void dm_set_sit2( PLAYER_WORK *w )
{
	w->dam_type = 11 ;
	dm_set_h_back( w ) ;
}

/*==============================================================*/
static void dm_set_tobi( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;
	HIT_DATA *hd = w->hit_adrs_buff ;

	if( em->oricom_flag == 0 ) w->down_flag = 0 ;
	if( w->pl_piyo_flag != 0 || hd->waz_kind != WAZA_NORMAL || w->damage_new < 0 || w->down_flag != 0 ) dm_set_down( w ) ;
	else w->dam_type = 12 ;
}

/*==============================================================*/
static void dm_set_down( PLAYER_WORK *w )
{
	w->down_flag = 1 ;
	w->dam_type = 13 ;
}

/*==============================================================*/
static void dm_set_vec( PLAYER_WORK *w )
{
	HIT_DATA *hd = w->hit_adrs_buff ;

	w->down_flag = 1 ;
	w->dam_type = hd->dmg_kind ;
}

/*==============================================================*/
static void dm_set_ashi( PLAYER_WORK *w )
{
	HIT_DATA *hd = w->hit_adrs_buff ;

	w->down_flag = 1 ;
	w->dam_type = hd->dmg_kind ;
}

/*==============================================================*/
static void dm_set_hbokki( PLAYER_WORK *w )
{
	w->pl_stand_flag = 0 ;
	w->dam_type = 5 ;
}

/*==============================================================*/
static void dm_set_seiou( PLAYER_WORK *w )
{
	w->pl_stand_flag = 0 ;
	w->dam_type = 49 ;
}

/*==============================================================*/
static void dm_set_bbokki( PLAYER_WORK *w )
{
	w->pl_stand_flag = 0 ;
	w->dam_type = 8 ;
}

/*==============================================================*/
static void dm_set_kihon( PLAYER_WORK *w )
{
	HIT_DATA *hd = w->hit_adrs_buff ;

	w->dam_type = hd->dmg_kind ;
}

/*==============================================================*/
static void dm_set_poison( PLAYER_WORK *w )
{
	HIT_DATA *hd = w->hit_adrs_buff ;

	w->pl_stand_flag = 0 ;
	w->poison_dm_flag = 1 ;
	w->muteki_timer = 2 ;
	w->tobi_cnt = 0 ;
	w->dam_type = hd->dmg_kind ;
}

/*==============================================================*/
static void dm_set_guru( PLAYER_WORK *w )
{
	pl_spin_sd( w ) ;
	dm_set_dkihon( w ) ;
	w->dam_type = 26 ;
}

/*==============================================================*/
static void dm_set_dkihon( PLAYER_WORK *w )
{
	HIT_DATA *at_tbl = w->hit_adrs_buff ;

	w->down_flag = 1 ;
	w->dam_type = at_tbl->dmg_kind ;
}

/*==============================================================*/
static void dm_set_fdown( PLAYER_WORK *w )
{
	w->down_flag = 1 ;
	w->dam_type = 21 ;
}

/*==============================================================*/
static void dm_set_pdown( PLAYER_WORK *w )
{
	w->down_flag = 1 ;
	w->dam_type = 24 ;
}

/*==============================================================*/
static void dm_set_edown( PLAYER_WORK *w )
{
	w->down_flag = 1 ;
	w->dam_type = 27 ;
}

/*==============================================================*/
static void dm_set_poidown( PLAYER_WORK *w )
{
	w->down_flag = 1 ;
	w->dam_type = 42 ;
}

/*==============================================================*/
static void dm_set_die( PLAYER_WORK *w )
{
	w->down_flag = 1 ;
	w->dam_type = 13 ;
}

/*==============================================================*/
static void dm_set_sleep( PLAYER_WORK *w )
{
	w->dam_type = 30 ;
	w->jump_flag = 0 ;
	w->down_flag = 1 ;
	land_pos_set( w ) ;
}

/*==============================================================*/
static void dm_set_ne( PLAYER_WORK *w )
{
	w->dam_type = 32 ;
	w->jump_flag = 0 ;
	w->down_flag = 1 ;
	land_pos_set( w ) ;
}

/*==============================================================*/
static void dm_set_kuzure( PLAYER_WORK *w )
{
	w->dam_type = 33 ;
	w->muteki_flag = 1 ;
	w->damage_back = 0 ;
}

/*==============================================================*/
static void dm_set_ranbu( PLAYER_WORK *w )
{
	HIT_DATA *hd = w->hit_adrs_buff ;

	w->dam_type = hd->dmg_kind ;
}

/*==============================================================*/
static void dm_set_land( PLAYER_WORK *w )
{
	w->jump_flag = 0 ;
	w->pl_stand_flag = 0 ;
	w->down_flag = 0 ;
	land_pos_set( w ) ;
	w->dam_type = 8 ;
	dm_set_h_back( w ) ;
}

/*==============================================================*/
/*	The reaction's strength, from the attack's					*/
/*==============================================================*/
void dm_set_h_back( PLAYER_WORK *w )
{
	HIT_DATA *hd = w->hit_adrs_buff ;
	PLAYER_WORK *em = w->vs_player ;

	if( w->damage_back < 3 ){
		if( hd->waz_kind == WAZA_NORMAL ){
			if( em->jump_flag ) w->damage_back = ( em->atck_level == 0 ) ? 32 : 0 ;
			if( w->counter_flag ){
				switch( w->damage_back ){
				case 0 :
					w->damage_back = 34 ;
					break ;
				case 1 :
					w->damage_back = 35 ;
					break ;
				case 2 :
					w->damage_back = 36 ;
					break ;
				}
			}
		}
	}
}

/*==============================================================*/
/*	The slow motion at a heavy hit							*/
/*==============================================================*/
void slow_time_set( PLAYER_WORK *w, Sint8 slow_type )
{
	switch( slow_type ){
	case 0 :
		if( w->guard_buff == 0 ){
			Sys->slow_timer0 = 30 ;
			Sys->slow_timer1 = 60 ;
			Sys->slow_timer2 = 5 ;
		} else {
			Sys->slow_timer0 = 30 ;
			Sys->slow_timer1 = 5 ;
			Sys->slow_timer2 = 5 ;
		}
		break ;
	case 1 :
		Sys->slow_timer0 = 20 ;
		Sys->slow_timer1 = 3 ;
		Sys->slow_timer2 = 3 ;
		break ;
	}
}

/*==============================================================*/
/*	The hit's stun: enough of it dizzies the fighter			*/
/*==============================================================*/
static void piyo_calc( PLAYER_WORK *w )
{
	HIT_DATA *at_tbl = w->hit_adrs_buff ;
	PLAYER_WORK *em = w->vs_player ;
	Uint8 stun ;

	if( at_tbl->piyo_pnt == -1 ) return ;
	if( w->damage_new < 0 ) return ;
	stun = at_tbl->piyo_pnt ;
	if( stun == 0 && ( at_tbl->atck_pow & 0x80 ) == 0 ){
		switch( at_tbl->waz_kind ){
		case WAZA_NORMAL :
		case WAZA_SPECIAL :
			stun = at_tbl->atck_pow & 0x7f ;
			break ;
		case WAZA_NODEATH :
		case WAZA_SUPER :
			stun = 0 ;
			break ;
		}
	}
	if( w->counter_flag ) stun = stun * 120 / 100 ;
	if( em->oricom_flag == 0 && em->no_piyo_flag == 0 && em->chain_flag == 0 && w->piyo_dis_flag == 0 ){
		w->stun_point = stun + w->stun_point ;
		if( w->stun_point >= w->stun_max ){
			w->pl_piyo_flag = 1 ;
			w->stun_max += 3 ;
			if( w->stun_max > 150 ) w->stun_max = 150 ;
			w->pl_piyo_ctr = 0 ;
			w->stun_point = 0 ;
			w->ukemi_disable = 1 ;
			w->down_esc_disable = 1 ;
			w->piyo_dis_flag = 1 ;
		}
	}
}

/*==============================================================*/
/*	One more hit of w's combo on dm_w							*/
/*==============================================================*/
void dm_cnt_calc( PLAYER_WORK *w, PLAYER_WORK *dm_w )
{
	if( dm_w->dm_dm_cnt == 100 ) return ;
#ifdef CVS2_REV2
	if( dm_w->dm_dm_cnt == 0 || dm_w->dam_type == -1 ) vital_total[dm_w->pl_id] = 0 ;	/* a new combo */
#endif
	dm_w->dm_dm_cnt ++ ;
	combo_nando( dm_w ) ;
	if( w->combo_max_cnt < dm_w->dm_dm_cnt ){
		w->combo_max_cnt = dm_w->dm_dm_cnt ;
		if( dm_w->dm_dm_cnt > 4 ){
			if( Sys->pl_na_timer == 0 ){
				if( Sys->stage_timer > 300 ){
					Sys->pl_na_timer = 300 ;
					if( Sys->game_status != PLAY_DEMO ){
						if( player_work[0].pl_dead_vc == 0 && player_work[1].pl_dead_vc == 0 ){
							if( na_check() == 1 ) CpSnd_na_vo_Req( 0x8f, 8 ) ;
						}
					}
				}
			}
		}
	}
}

/*==============================================================*/
/*	What the hit does to dm_w, by the kind of body it struck		*/
/*==============================================================*/
static void damage_set( PLAYER_WORK *at_w, PLAYER_WORK *dm_w )
{
	HIT_DATA *atck_ad = dm_w->hit_adrs_buff ;
	PLAYER_WORK *pw = at_w ;
	Sint8 blocking_buff ;
	Sint16 dmg ;
	int kind ;

	dm_w->guard_buff = 0 ;
	if( dm_w->pl_id == 0 ) hit_st0.guard_buff = 0 ;
	else hit_st1.guard_buff = 0 ;
	dm_w->reversal_ok = 0 ;
	guard_adj = 0 ;
	guard_org = 0 ;
	hit_keeper[dm_w->master_id] = atck_ad ;
	if( at_shl_ck( at_w ) == 0 ) dm_w->hit_type = atck_ad->atck_type & 0x7f ;
	else pw = at_w->master_add ;
	dm_w->keep_r_no1 = dm_w->routine_1 ;
	dm_w->keep_r_no2 = dm_w->routine_2 ;
	dm_w->keep_r_no3 = dm_w->routine_3 ;
	blocking_buff = blocking_ok_ck( dm_w, atck_ad ) ;
	if( blocking_buff != 0 ){
		blocking_set( dm_w, at_w, blocking_buff ) ;
		return ;
	}
	blocking_buff = jd_ok_ck( dm_w, atck_ad ) ;
	if( blocking_buff != 0 ){
		jd_set( dm_w, at_w, blocking_buff, atck_ad ) ;
		return ;
	}
	if( pw->atemi_disable == 0 ){
		switch( dm_w->code_ptr->guard ){
		case 4 :
			if( dm_w->chr_dir == dm_w->pl_chr_dir ){
				if( ( at_w->atari_ok_bit & 1 ) && atck_ad->waz_kind != WAZA_SUPER ){
					grd_special( at_w, dm_w ) ;
					return ;
				}
			}
			break ;
		case 5 :
			if( at_shl_ck( at_w ) == 0 && dm_w->chr_dir == dm_w->pl_chr_dir ){
				if( ( at_w->atari_ok_bit & 1 ) && atck_ad->waz_kind != WAZA_SUPER ){
					atemi_ok_flag ++ ;
					dm_w->no_dm_flag = 1 ;
					dm_w->atemi_bonus = 1 ;
					pl17_sado_set( dm_w ) ;
					if( atck_ad->sound_No != -1 ) pl_hit_tbl_sd( dm_w, atck_ad->sound_No ) ;
					return ;
				}
			}
			break ;
		case 6 :
			if( dm_w->chr_dir != at_w->chr_dir && at_shl_ck( at_w ) == 1 && at_w->atari_ok_bit && at_w->baigaeshi_ok == 1 ){
				atemi_ok_flag ++ ;
				dm_w->no_dm_flag = 1 ;
				dm_w->atemi_bonus = -1 ;
				pl17_kaesi_set( dm_w, at_w ) ;
				return ;
			}
			break ;
		case 7 :
			if( dm_w->chr_dir != dm_w->pl_chr_dir || at_w->atari_ok_bit == 0 || at_w != dm_w->vs_player ) break ;
			else if( at_w->jump_flag || atck_ad->waz_kind == WAZA_SUPER || atck_ad->waz_kind == WAZA_SPECIAL || atck_ad->waz_kind == WAZA_NODEATH ){
				atemi_ok_flag ++ ;
				dm_w->no_dm_flag = 1 ;
				dm_w->atemi_bonus = 1 ;
				dm_w->muteki_flag = 1 ;
				pl16_atemi_set( dm_w ) ;
				return ;
			}
			break ;
		case 8 :
			if( dm_w->chr_dir != dm_w->pl_chr_dir || at_w->atari_ok_bit == 0 || at_w != dm_w->vs_player ) break ;
			else if( ( atck_ad->guard_ng & 1 ) == 0 && at_w->jump_flag == 0 && atck_ad->waz_kind == WAZA_NORMAL ){
				atemi_ok_flag ++ ;
				dm_w->no_dm_flag = 1 ;
				dm_w->atemi_bonus = 1 ;
				dm_w->muteki_flag = 1 ;
				pl16_atemi_set( dm_w ) ;
				return ;
			}
			break ;
		case 9 :
			if( dm_w->chr_dir != dm_w->pl_chr_dir || at_w->atari_ok_bit == 0 || at_w != dm_w->vs_player ) break ;
			else if( ( atck_ad->guard_ng & 1 ) && at_w->jump_flag == 0 && atck_ad->waz_kind == WAZA_NORMAL ){
				atemi_ok_flag ++ ;
				dm_w->no_dm_flag = 1 ;
				dm_w->atemi_bonus = 1 ;
				dm_w->muteki_flag = 1 ;
				pl16_atemi_set( dm_w ) ;
				return ;
			}
			break ;
		case 10 :
			if( dm_w->chr_dir != dm_w->pl_chr_dir || at_w != dm_w->vs_player ) break ;
			else if( ( at_w->atari_ok_bit & ( 1 << dm_w->atck_level ) ) && atck_ad->waz_kind != WAZA_SUPER ){
				atemi_ok_flag ++ ;
				dm_w->muteki_flag = 1 ;
				pl23_gatck_set( dm_w ) ;
				return ;
			}
			break ;
		case 11 :
			if( dm_w->chr_dir == dm_w->pl_chr_dir && at_shl_ck( at_w ) == 1 && at_w->atari_ok_bit && at_w->repel_ok == 1 ){
				atemi_ok_flag ++ ;
				dm_w->atemi_bonus = -1 ;
				dm_w->no_dm_flag = 1 ;
				pl23_golf_set( dm_w, at_w ) ;
				return ;
			}
			break ;
		case 12 :
			if( dm_w->chr_dir != dm_w->pl_chr_dir || at_w->atari_ok_bit == 0 || at_w != dm_w->vs_player ) break ;
			else if( atck_ad->waz_kind == WAZA_NORMAL || atck_ad->waz_kind == WAZA_SUPER || atck_ad->waz_kind == WAZA_SPECIAL || atck_ad->waz_kind == WAZA_NODEATH ){
				atemi_ok_flag ++ ;
				dm_w->no_dm_flag = 1 ;
				dm_w->atemi_bonus = 1 ;
				dm_w->routine_3 ++ ;
				dm_w->muteki_flag = 1 ;
				at_w->hs_timer2 = 16 ;
				dm_w->hs_timer2 = 8 ;
				pl_guard_sd( at_w ) ;
				return ;
			}
			break ;
		case 13 :
			if( dm_w->chr_dir != dm_w->pl_chr_dir || at_w->atari_ok_bit == 0 || at_w != dm_w->vs_player ) break ;
			else if( ( atck_ad->guard_ng & 1 ) == 0 ){
				if( atck_ad->waz_kind == WAZA_NORMAL || atck_ad->waz_kind == WAZA_SPECIAL || atck_ad->waz_kind == WAZA_NODEATH ){
					atemi_ok_flag ++ ;
					dm_w->no_dm_flag = 1 ;
					dm_w->atemi_bonus = 1 ;
					dm_w->routine_3 ++ ;
					dm_w->muteki_flag = 1 ;
					at_w->hs_timer2 = 16 ;
					dm_w->hs_timer2 = 0 ;
					pl_atemi_sd( at_w ) ;
					return ;
				}
			}
			break ;
		case 14 :
			if( dm_w->chr_dir == dm_w->pl_chr_dir && at_w->atari_ok_bit != 0 && at_w == dm_w->vs_player && atck_ad->waz_kind != WAZA_SUPER
			 && ( at_w->jump_flag || atck_ad->waz_kind == WAZA_SPECIAL || atck_ad->waz_kind == WAZA_NODEATH ) ){
				atemi_ok_flag ++ ;
				dm_w->no_dm_flag = 1 ;
				dm_w->atemi_bonus = 1 ;
				dm_w->muteki_flag = 1 ;
				pl29_crack_set( dm_w ) ;
				return ;
			}
			break ;
		case 15 :
			if( dm_w->chr_dir != dm_w->pl_chr_dir || at_w->atari_ok_bit == 0 || at_w != dm_w->vs_player ) break ;
			else if( ( atck_ad->guard_ng & 1 ) == 0 && at_w->jump_flag == 0 && atck_ad->waz_kind == WAZA_NORMAL ){
				atemi_ok_flag ++ ;
				dm_w->no_dm_flag = 1 ;
				dm_w->atemi_bonus = 1 ;
				dm_w->muteki_flag = 1 ;
				pl29_crack_set( dm_w ) ;
				return ;
			}
			break ;
		case 16 :
			if( dm_w->chr_dir != dm_w->pl_chr_dir || at_w->atari_ok_bit == 0 || at_w != dm_w->vs_player ) break ;
			else if( ( atck_ad->guard_ng & 1 ) && at_w->jump_flag == 0 && atck_ad->waz_kind == WAZA_NORMAL ){
				atemi_ok_flag ++ ;
				dm_w->no_dm_flag = 1 ;
				dm_w->atemi_bonus = 1 ;
				dm_w->muteki_flag = 1 ;
				pl29_crack_set( dm_w ) ;
				return ;
			}
			break ;
		case 17 :
			if( dm_w->chr_dir != dm_w->pl_chr_dir || at_w->atari_ok_bit == 0 || at_w != dm_w->vs_player ) break ;
			else if( ( atck_ad->guard_ng & 1 ) == 0 ){
				atemi_ok_flag ++ ;
				dm_w->no_dm_flag = 1 ;
				dm_w->atemi_bonus = 1 ;
				dm_w->routine_3 ++ ;
				dm_w->muteki_flag = 1 ;
				pl_guard_sd( dm_w ) ;
				return ;
			}
			break ;
		case 18 :
			if( dm_w->chr_dir != dm_w->pl_chr_dir || at_w->atari_ok_bit == 0 || at_w != dm_w->vs_player ) break ;
			else if( atck_ad->guard_ng & 1 ){
				atemi_ok_flag ++ ;
				dm_w->no_dm_flag = 1 ;
				dm_w->atemi_bonus = 1 ;
				dm_w->routine_3 ++ ;
				dm_w->muteki_flag = 1 ;
				pl_guard_sd( dm_w ) ;
				return ;
			}
			break ;
		}
	}
	at_w->hit_flag = 1 ;
	dm_w->shl_hit_flag = 0 ;
	dm_w->guard_buff = 0 ;
	if( dm_w->pl_id == 0 ) hit_st0.guard_buff = 0 ;
	else hit_st1.guard_buff = 0 ;
	dm_w->pl_piyo_ctr = pl_stun_reset_tbl[dm_w->pl_type] ;	/* set twice, as the arcade's code does */
	dm_w->pl_piyo_ctr = 180 ;
	dm_w->catch_dm_flag = 0 ;
	dm_w->guard_rec_wait = 120 ;
	if( dm_w->pl_piyo_flag ) dm_w->pl_piyo_flag = 0 ;
	dm_w->damage_vec = atck_ad->atck_vec ;
	dm_w->down_timer = atck_ad->down_timer ;
	dm_w->damage_back = atck_ad->hit_back ;
	dm_w->aerial_timer = atck_ad->aerial_time ;
	dm_w->routine_0 = 1 ;
	dm_w->routine_1 = 1 ;
	dm_w->routine_2 = 0 ;
	dm_w->routine_3 = 0 ;
	kind = dm_w->code_ptr->guard ;
	if( kind >= 0 && kind <= 3 && dm_w->grd_disable == 0 && dm_w->guard_break_flag == 0 ){
		if( grd_enable_ck( dm_w, at_w, atck_ad ) == 1 ){
			auto_grd_time_set( dm_w ) ;
#ifdef CVS2_REV2
			vital_total[dm_w->pl_id] = 0 ;
#endif
			Vib_req( dm_w->pl_id, 2 ) ;
			dm_w->guard_buff = 1 ;
			if( dm_w->pl_id == 0 ) hit_st0.guard_buff = 1 ;
			else hit_st1.guard_buff = 1 ;
			dm_w->dam_type = -1 ;
			if( atck_ad->grd_pnt == 0 ) dmg = atck_ad->atck_pow & 0x7f ;
			else if( atck_ad->grd_pnt > 0 ) dmg = atck_ad->grd_pnt ;
			else return ;
			dmg &= 0x7f ;
			guard_org = dmg ;
			switch( pw->gauge_type ){
			case 0 :
				if( pw->sp_gauge >= PL_GAUGE_LV ){
					if( pw->sp_gauge >= PL_GAUGE_LV * 2 ){
						if( pw->sp_gauge == PL_GAUGE_LV * 3 ) dmg = dmg * 105 / 100 ;
						else dmg = dmg * 102 / 100 ;
					} else {
						dmg = dmg * 101 / 100 ;
					}
				}
				break ;
			case 1 :
				break ;
			case 2 :
				break ;
			case 3 :
				if( pw->power_up_flag ) dmg = dmg * 115 / 100 ;
				break ;
			case 4 :
				if( pw->power_up_flag ) dmg = dmg * 120 / 100 ;
				break ;
			case 5 :
				if( pw->power_up_flag ){
					switch( atck_ad->waz_kind ){
					case WAZA_NORMAL :
						dmg = dmg * 135 / 100 ;
						break ;
					case WAZA_SPECIAL :
						dmg = dmg * 130 / 100 ;
						break ;
					case WAZA_SUPER :
#ifndef CVS2_REV2
						dmg = dmg * 110 / 100 ;
#endif
						break ;
					}
				}
#ifdef CVS2_REV2
				if( atck_ad->waz_kind == WAZA_SUPER ) dmg = dmg * 110 / 100 ;	/* in the second version, with the gauge at its max or not */
#endif
				break ;
			case -1 :
				break ;
			}
			dmg &= 0x7f ;
			if( dm_w->jump_flag ) dmg = dmg * 150 / 100 ;
			dmg &= 0x7f ;
			dmg -= dmg * 100 / 2 / 100 ;
			dmg &= 0x7f ;
			if( at_w->oricom_flag ) dmg = dmg / 4 ;
			if( atck_ad->waz_kind == WAZA_SUPER ) dmg = dmg / 4 ;
			if( at_w->chain_flag != 0 ) dmg = dmg / 2 ;
			if( dmg == 0 ) dmg = 1 ;
			guard_adj = dmg ;
#ifdef TARGET_DC
			switch( Sys->guard_gauge_mode[dm_w->pl_id] ){
			case 2 :
				dmg = 0 ;	/* the guard isn't broken */
				break ;
			case 0 :
			case 3 :
			case 1 :
				break ;
			default :
				break ;
			}
#endif
			dm_w->guard_point -= dmg ;
			if( dm_w->guard_point < 0 ){
				dm_w->guard_break_flag = 1 ;
				dm_w->muteki_timer = 2 ;
#ifdef CVS2_REV2
				dm_w->guard_buff = 0 ;
#endif
			} else {
				gc_ctr_set( dm_w ) ;
			}
			return ;
		}
		no_guard_sub( at_w, dm_w ) ;
		return ;
	}
	no_guard_sub( at_w, dm_w ) ;
}

/*==============================================================*/
/*	A hit on a body of kind 4: only its mark					*/
/*==============================================================*/
static void grd_special( PLAYER_WORK *at_w, PLAYER_WORK *dm_w )
{
	atemi_ok_flag ++ ;
	dm_w->hit_mark_x = ( dm_w->hit_mark_x0 - dm_w->hit_mark_x1 ) / 2 + dm_w->hit_mark_x1 ;
	dm_w->hit_mark_y = ( dm_w->hit_mark_y0 - dm_w->hit_mark_y1 ) / 2 + dm_w->hit_mark_y1 ;
	ef_gcancel_set( dm_w ) ;
	dm_w->hs_timer = 0 ;
	dm_w->hit_flag = -1 ;
	at_w->hs_timer2 = 16 ;
}

/*==============================================================*/
void auto_grd_time_set( PLAYER_WORK *w )
{
	if( Sys->guard_type[w->pl_id] == 1 ) auto_guard[w->master_id] = 60 ;
}

/*==============================================================*/
/*	1 if dm_w guards the hit									*/
/*==============================================================*/
static int grd_enable_ck( PLAYER_WORK *dm_w, PLAYER_WORK *at_w, HIT_DATA *at_tbl )
{
	Sint8 guard_hit = dm_w->code_ptr->guard ;
	Sint8 grd_kind = at_tbl->guard_ng ;

	if( dm_w->grd_disable || dm_w->guard_break_flag ) return 0 ;
	if( dm_w->oricom_flag ) return 0 ;
#ifdef CVS2_REV2
	if( Sys->guard_type[dm_w->pl_id] == 13 ) return 0 ;
	dm_w->gc_1st = 0 ;
	if( Sys->guard_type[dm_w->pl_id] ){	/* on the Dreamcast, a side that doesn't guard by its setting guards as it would */
		if( dm_w->jump_flag ){
			if( ( dm_w->keep_r_no1 == 0 && dm_w->keep_r_no2 == 3 && dm_w->sjump_flag != -1
			   && ( dm_w->keep_r_no3 == 1 || dm_w->keep_r_no3 == 4 || dm_w->keep_r_no3 == 5 || dm_w->keep_r_no3 == 6 ) )
			 || dm_w->keep_r_no2 == 13 || ( dm_w->keep_r_no1 == 1 && dm_w->dam_type == -1 ) ){
				if( dm_w->air_guard_flag == 0 ) return 0 ;
				if( at_tbl->waz_kind == WAZA_SUPER ) return 0 ;
				if( at_tbl->air_grd_dis ) return 0 ;
				if( at_shl_ck( at_w ) == 0 && at_w->jump_flag == 0 ) return 0 ;
				switch( Sys->guard_type[dm_w->pl_id] ){
				case 0 :
				case 4 :
				case 5 :
				case 6 :
				case 7 :
					break ;
				case 3 :
					if( Rnd() & 1 ) break ;
				case 8 :
				case 9 :
				case 10 :
				case 11 :
				case 12 :
					auto_guard[dm_w->pl_id] = 1 ;
				case 1 :
				case 2 :
					break ;
				}
				if( auto_guard[dm_w->master_id] ) return 1 ;
			}
		} else if( ( dm_w->keep_r_no1 == 0 && ( dm_w->keep_r_no2 == 0 || dm_w->keep_r_no2 == 1 || dm_w->keep_r_no2 == 2
		   || dm_w->keep_r_no2 == 4 || dm_w->keep_r_no2 == 13 || dm_w->keep_r_no2 == 6 ) )
		 || ( dm_w->keep_r_no1 == 1 && dm_w->dam_type == -1 ) || ( dm_w->keep_r_no1 == 1 && dm_w->keep_r_no2 == 2 ) ){
			switch( Sys->guard_type[dm_w->pl_id] ){
			case 0 :
			case 4 :
			case 5 :
			case 6 :
			case 7 :
				break ;
			case 3 :
				if( Rnd() & 1 ) break ;
			case 8 :
			case 9 :
			case 10 :
			case 11 :
			case 12 :
				auto_guard[dm_w->pl_id] = 1 ;
			case 1 :
			case 2 :
				break ;
			}
			if( auto_guard[dm_w->master_id] ){
				if( ( grd_kind & 1 ) == 0 ){
					dm_w->pl_stand_flag = 0 ;
					pl_char_set( dm_w, 1, 12 ) ;
					return 1 ;
				}
				if( ( grd_kind & 2 ) == 0 ){
					dm_w->pl_stand_flag = 1 ;
					pl_char_set( dm_w, 1, 15 ) ;
					return 1 ;
				}
			}
		}
	}
#else
	if( Sys->guard_type[dm_w->pl_id] == 12 ) return 0 ;
	if( Sys->guard_type[dm_w->pl_id] ){
		if( dm_w->jump_flag ){
			if( ( dm_w->keep_r_no1 == 0 && dm_w->keep_r_no2 == 3 && dm_w->sjump_flag != -1
			   && ( dm_w->keep_r_no3 == 1 || dm_w->keep_r_no3 == 4 || dm_w->keep_r_no3 == 5 || dm_w->keep_r_no3 == 6 ) )
			 || dm_w->keep_r_no2 == 13 || ( dm_w->keep_r_no1 == 1 && dm_w->dam_type == -1 ) ){
				if( dm_w->air_guard_flag == 0 ) return 0 ;
				if( at_tbl->waz_kind == WAZA_SUPER ) return 0 ;
				if( at_tbl->air_grd_dis ) return 0 ;
				if( at_shl_ck( at_w ) == 0 && at_w->jump_flag == 0 ) return 0 ;
				switch( Sys->guard_type[dm_w->pl_id] ){
				case 0 :
				case 4 :
				case 5 :
				case 6 :
				case 7 :
					return 0 ;
					break ;
				case 3 :
					if( Rnd() & 1 ) return 0 ;
					else auto_guard[dm_w->pl_id] = 1 ;
					break ;
				case 1 :
				case 2 :
					break ;
				case 8 :
				case 9 :
				case 10 :
				case 11 :
					auto_guard[dm_w->pl_id] = 1 ;
					break ;
				}
				if( auto_guard[dm_w->master_id] != 0 ) return 1 ;
				return 0 ;
			}
			return 0 ;
		} else if( ( dm_w->keep_r_no1 == 0 && ( dm_w->keep_r_no2 == 0 || dm_w->keep_r_no2 == 1 || dm_w->keep_r_no2 == 2
		   || dm_w->keep_r_no2 == 4 || dm_w->keep_r_no2 == 13 || dm_w->keep_r_no2 == 6 ) )
		 || ( dm_w->keep_r_no1 == 1 && dm_w->dam_type == -1 ) || ( dm_w->keep_r_no1 == 1 && dm_w->keep_r_no2 == 2 ) ){
			switch( Sys->guard_type[dm_w->pl_id] ){
			case 0 :
			case 4 :
			case 5 :
			case 6 :
			case 7 :
				return 0 ;
				break ;
			case 3 :
				if( Rnd() & 1 ) return 0 ;
				else auto_guard[dm_w->pl_id] = 1 ;
				break ;
			case 1 :
			case 2 :
				break ;
			case 8 :
			case 9 :
			case 10 :
			case 11 :
				auto_guard[dm_w->pl_id] = 1 ;
				break ;
			}
			if( auto_guard[dm_w->master_id] == 0 ) return 0 ;
			if( ( grd_kind & 1 ) == 0 ){
				dm_w->pl_stand_flag = 0 ;
				pl_char_set( dm_w, 1, 12 ) ;
				return 1 ;
			} else {
				if( grd_kind & 2 ) return 0 ;
				dm_w->pl_stand_flag = 1 ;
				pl_char_set( dm_w, 1, 15 ) ;
			}
			return 1 ;
		}
		return 0 ;
	}
#endif
	switch( guard_hit ){
	case 0 :
		if( dm_w->jump_flag == 0 ) return 0 ;
		if( ( dm_w->keep_r_no1 == 0 && dm_w->keep_r_no2 == 3 && dm_w->sjump_flag != -1
		   && ( dm_w->keep_r_no3 == 1 || dm_w->keep_r_no3 == 4 || dm_w->keep_r_no3 == 5 || dm_w->keep_r_no3 == 6 ) )
		 || ( dm_w->keep_r_no1 == 1 && dm_w->dam_type == -1 ) ){
			if( dm_w->pl_enemy_flag == 0 ){
				if( ( dm_w->pl_sp_buff.new & KEY_BACK ) == 0 ) return 0 ;
			} else {
				if( ( Rnd() & 63 ) >= dm_w->pl_nando ) return 0 ;
			}
			if( dm_w->air_guard_flag == 0 ) return 0 ;
			if( at_tbl->waz_kind == WAZA_SUPER ) return 0 ;
			if( at_tbl->air_grd_dis ) return 0 ;
			if( at_shl_ck( at_w ) == 0 && at_w->jump_flag == 0 ) return 0 ;
			break ;
		}
		return 0 ;
	case 1 :
		if( grd_kind & 1 ) return 0 ;
		break ;
	case 2 :
		if( grd_kind & 2 ) return 0 ;
		break ;
	case 3 :
		if( dm_w->air_guard_flag == 0 ) return 0 ;
		if( dm_w->jump_flag == 0 ) return 0 ;
		if( at_tbl->waz_kind == WAZA_SUPER ) return 0 ;
		if( at_tbl->air_grd_dis ) return 0 ;
		if( at_shl_ck( at_w ) == 1 ) break ;
		if( at_w->jump_flag ) break ;
		return 0 ;
	default :
		return 0 ;
	}
	return 1 ;
}

/*==============================================================*/
/*	The parry dm_w makes of the hit: 1 high, 2 low, 3 in the air; 0 none	*/
/*==============================================================*/
#ifdef CVS2_REV2
Sint8 blocking_ok_ck( PLAYER_WORK *w, HIT_DATA *at_tbl )
{
	Sint8 blk_kind = at_tbl->block_ng ;
	PLAYER_WORK *em = w->vs_player ;

	/* the tests that fail are joined into few returns */
	if( w->routine_0 != 1 || w->routine_1 || w->routine_2 == 5 || w->routine_2 == 7 || w->routine_2 == 8 || w->routine_2 == 9 || w->routine_2 == 19
	 || w->routine_2 == 16 || w->routine_2 == 10 || w->routine_2 == 14 || w->routine_2 == 17 || w->routine_2 == 11
	 || w->routine_2 == 12 ) return 0 ;
	w->gc_1st = 0 ;
	if( w->blocking_flag == 1 ){
		switch( Sys->guard_type[w->pl_id] ){
		case 4 :
			w->block_extra = 1 ;
			break ;
		case 5 :
			if( Rnd() & 1 ) w->block_extra = 1 ;
			break ;
		case 0 :
		case 1 :
		case 2 :
		case 3 :
		case 6 :
		case 7 :
		case 8 :
		case 9 :
		case 10 :
		case 11 :
		case 12 :
		case 13 :
			break ;
		}
	}
	if( w->oricom_flag != 0 ) return 0 ;
	if( Sys->game_demo_flag || Sys->time_over_flag || w->win_flag || w->pl_dead_vc || em->pl_dead_vc != 0 || w->oricom_flag || Sys->here_busy_flag ) return 0 ;
	else if( w->block_extra ){
		if( w->jump_flag == 0 ){
			if( w->keep_r_no1 == 0 && w->keep_r_no2 == 3 && ( w->keep_r_no3 != 2 || w->timer ) ) return 0 ;
			if( ( blk_kind & 1 ) == 0 ) return 1 ;
			if( ( blk_kind & 2 ) == 0 ) return 2 ;
		} else if( w->keep_r_no1 == 0 ){
			if( w->keep_r_no2 == 3 && ( w->keep_r_no3 == 1 || w->keep_r_no3 == 4 || w->keep_r_no3 == 5 || w->keep_r_no3 == 6 ) ){
				if( w->sjump_flag != -1 ){
					if( ( blk_kind & 4 ) == 0 ) return 3 ;
				}
			} else if( w->keep_r_no1 == 0 && w->keep_r_no2 == 13 ){
				if( ( blk_kind & 4 ) == 0 ) return 3 ;
			}
		}
	}
	if( w->blocking_flag == 0 ) return 0 ;
	if( w->pl_enemy_flag ){
		if( at_tbl->waz_kind == WAZA_SUPER || ( Rnd() & 127 ) >= w->pl_nando ) return 0 ;
		else if( w->jump_flag == 0 ){
			if( w->jump_flag || ( w->keep_r_no1 == 0 && w->keep_r_no2 == 3 && ( w->keep_r_no3 != 2 || w->timer ) ) ) return 0 ;	/* 15b tested again */
			else if( ( blk_kind & 1 ) == 0 ) return 1 ;
			if( blk_kind & 2 ) return 0 ;
			return 2 ;
		}
		if( w->keep_r_no1 ) return 0 ;
		if( w->keep_r_no2 == 3 && ( w->keep_r_no3 == 1 || w->keep_r_no3 == 4 || w->keep_r_no3 == 5 || w->keep_r_no3 == 6 ) ){
			if( w->sjump_flag != -1 ){
				if( ( blk_kind & 4 ) == 0 ) return 3 ;
				else return 0 ;	/* each test its own return 0 */
			}
		} else if( w->keep_r_no1 == 0 && w->keep_r_no2 == 13 ){
			if( ( blk_kind & 4 ) == 0 ) return 3 ;
			else return 0 ;
		}
		return 0 ;
	}
	if( w->jump_flag == 0 ){
		if( w->keep_r_no1 == 0 && w->keep_r_no2 == 3 && ( w->keep_r_no3 != 2 || w->timer != 0 ) ) return 0 ;
		if( w->block_nml != 0 ){
			if( ( blk_kind & 1 ) == 0 ) return 1 ;
		}
		if( w->block_sit == 0 ) return 0 ;
		if( blk_kind & 2 ) return 0 ;
		else return 2 ;
	}
	if( w->block_jmp != 0 ){
		if( w->keep_r_no1 == 0 && w->keep_r_no2 == 3 && ( w->keep_r_no3 == 1 || w->keep_r_no3 == 4 || w->keep_r_no3 == 5 || w->keep_r_no3 == 6 ) ){
			if( w->sjump_flag != -1 ){
				if( ( blk_kind & 4 ) == 0 ) return 3 ;
				else return 0 ;
			}
		} else if( w->keep_r_no1 == 0 && w->keep_r_no2 == 13 ){
			if( ( blk_kind & 4 ) == 0 ) return 3 ;
		}
	}
	return 0 ;
}
#else
Sint8 blocking_ok_ck( PLAYER_WORK *w, HIT_DATA *hd )
{
	Sint8 ng = hd->block_ng ;

	/* the tests that fail are joined into few returns */
	if( w->routine_0 != 1 || w->routine_1 || w->routine_2 == 5 || w->routine_2 == 7 || w->routine_2 == 8 || w->routine_2 == 9 || w->routine_2 == 19
	 || w->routine_2 == 16 || w->routine_2 == 10 || w->routine_2 == 14 || w->routine_2 == 17 || w->routine_2 == 11
	 || w->routine_2 == 12 ) return 0 ;
	if( w->blocking_flag == 1 ){
		switch( Sys->guard_type[w->pl_id] ){
		case 4 :
			w->block_extra = 1 ;
			break ;
		case 5 :
			if( Rnd() & 1 ) w->block_extra = 1 ;
			break ;
		case 0 :
		case 1 :
		case 2 :
		case 3 :
		case 6 :
		case 7 :
		case 8 :
		case 9 :
		case 10 :
		case 11 :
		case 12 :
			break ;
		}
	}
	if( w->oricom_flag ) return 0 ;
	if( w->block_extra ){
		if( w->jump_flag == 0 ){
			if( w->keep_r_no1 == 0 && w->keep_r_no2 == 3 && ( w->keep_r_no3 != 2 || w->timer ) ) return 0 ;
			if( ( ng & 1 ) == 0 ) return 1 ;
			if( ( ng & 2 ) == 0 ) return 2 ;
		} else if( w->keep_r_no1 == 0 ){
			if( w->keep_r_no2 == 3 && ( w->keep_r_no3 == 1 || w->keep_r_no3 == 4 || w->keep_r_no3 == 5 || w->keep_r_no3 == 6 ) ){
				if( w->sjump_flag != -1 ){
					if( ( ng & 4 ) == 0 ) return 3 ;
				}
			} else if( w->keep_r_no1 == 0 && w->keep_r_no2 == 13 ){
				if( ( ng & 4 ) == 0 ) return 3 ;
			}
		}
	}
	if( w->blocking_flag == 0 ) return 0 ;
	if( w->pl_enemy_flag ){
		if( hd->waz_kind == WAZA_SUPER || ( Rnd() & 127 ) >= w->pl_nando ) return 0 ;
		else if( w->jump_flag == 0 ){
			if( w->jump_flag || ( w->keep_r_no1 == 0 && w->keep_r_no2 == 3 && ( w->keep_r_no3 != 2 || w->timer ) ) ) return 0 ;	/* 15b tested again */
			else if( ( ng & 1 ) == 0 ) return 1 ;
			if( ng & 2 ) return 0 ;
			return 2 ;
		}
		if( w->keep_r_no1 ) return 0 ;
		if( w->keep_r_no2 == 3 && ( w->keep_r_no3 == 1 || w->keep_r_no3 == 4 || w->keep_r_no3 == 5 || w->keep_r_no3 == 6 ) ){
			if( w->sjump_flag != -1 ){
				if( ( ng & 4 ) == 0 ) return 3 ;
				else return 0 ;	/* each test its own return 0 */
			}
		} else if( w->keep_r_no1 == 0 && w->keep_r_no2 == 13 ){
			if( ( ng & 4 ) == 0 ) return 3 ;
			else return 0 ;
		}
		return 0 ;
	}
	if( w->jump_flag == 0 ){
		if( w->keep_r_no1 == 0 && w->keep_r_no2 == 3 && ( w->keep_r_no3 != 2 || w->timer != 0 ) ) return 0 ;
		if( w->block_nml != 0 ){
			if( ( ng & 1 ) == 0 ) return 1 ;
		}
		if( w->block_sit == 0 ) return 0 ;
		if( ng & 2 ) return 0 ;
		else return 2 ;
	}
	if( w->block_jmp != 0 ){
		if( w->keep_r_no1 == 0 && w->keep_r_no2 == 3 && ( w->keep_r_no3 == 1 || w->keep_r_no3 == 4 || w->keep_r_no3 == 5 || w->keep_r_no3 == 6 ) ){
			if( w->sjump_flag != -1 ){
				if( ( ng & 4 ) == 0 ) return 3 ;
				else return 0 ;
			}
		} else if( w->keep_r_no1 == 0 && w->keep_r_no2 == 13 ){
			if( ( ng & 4 ) == 0 ) return 3 ;
		}
	}
	return 0 ;
}
#endif

/*==============================================================*/
/*	w parries at_w's attack: no is blocking_ok_ck's					*/
/*==============================================================*/
void blocking_set( PLAYER_WORK *w, PLAYER_WORK *at_w, Uint8 block_kind )
{
	Sint16 x1, x2, y1, y2 ;

	atemi_ok_flag ++ ;
	w->no_dm_flag = 1 ;
	w->pl_blk_flag = 1 ;
	w->blocking_now = 1 ;
	w->chr_dir = w->pl_chr_dir ;
	if( w->routine_1 == 0 && w->routine_2 == 3 && w->jump_flag && w->rate_y < 0 ){
		w->rate_y = -w->rate_y ;
		w->rate_y = w->rate_y / 10 * 3 ;
	}
	w->routine_0 = 1 ;
	w->routine_1 = 0 ;
	w->routine_2 = 13 ;
	w->routine_3 = 0 ;
	w->block_nml = 0 ;
	w->block_sit = 0 ;
	w->block_jmp = 0 ;
	w->block_nml_ng = 0 ;
	w->block_sit_ng = 0 ;
	w->block_jmp_ng = 0 ;
	w->jd_nml = 0 ;
	w->jd_sit = 0 ;
	w->jd_jmp = 0 ;
	w->jd_nml_ng = 0 ;
	w->jd_sit_ng = 0 ;
	w->jd_jmp_ng = 0 ;
	w->fdash_flag = 0 ;
	w->bdash_flag = 0 ;
	pl_com_clr( &w->sys_com_w[0] ) ;
	pl_com_clr( &w->sys_com_w[1] ) ;
	w->block_extra = 6 ;
	w->chain_sw = 0 ;
	w->dam_type = 0 ;
	at_w->hit_flag = -2 ;
	at_w->shl_hit_flag = -1 ;
	if( at_shl_ck( at_w ) == 1 ) w->shl_hit_flag = -1 ;
	w->timer = 18 ;
	at_w->hs_timer2 = 17 ;
#ifdef CVS2_REV2	/* the Dreamcast's parry gives more of the gauge */
	switch( w->gauge_type ){
	case 0 :
		super_calc( w, 5 ) ;
		break ;
	case 1 :
		if( !w->oricom_flag ) super_calc( w, 5 ) ;
		break ;
	case 2 :
		super_calc( w, 5 ) ;
		break ;
	case 3 :
	case 4 :
	case 5 :
		if( w->power_up_flag == 0 ) super_calc( w, 5 ) ;
		break ;
	}
#else
	switch( w->gauge_type ){
	case 0 :
		super_add( w, 3 ) ;
		break ;
	case 1 :
		if( !w->oricom_flag ) super_add( w, 3 ) ;
		break ;
	case 2 :
		super_add( w, 3 ) ;
		break ;
	case 3 :
	case 4 :
	case 5 :
		if( w->power_up_flag == 0 ) super_add( w, 3 ) ;
		break ;
	}
#endif
	pl_block_vc( w ) ;
	pl_block_sd( w ) ;
	pl_char_set( w, 0, block_kind + 63 ) ;
	if( block_kind == 2 ) w->pl_stand_flag = 1 ;
	else w->pl_stand_flag = 0 ;
	x1 = w->hit_mark_x0 ;
	x2 = w->hit_mark_x1 ;
	x1 = ( x1 - x2 ) / 2 + x2 ;
	y1 = w->hit_mark_y0 ;
	y2 = w->hit_mark_y1 ;
	y1 = ( y1 - y2 ) / 2 ;
	y1 += y2 ;
	w->hit_mark_x = x1 ;
	w->hit_mark_y = y1 ;
	ef_blocking_set( w ) ;
}

/*==============================================================*/
/*	The Just Defend w makes of the hit: 1 high, 2 low, 3 in the air; 0 none	*/
/*==============================================================*/
Sint8 jd_ok_ck( PLAYER_WORK *w, HIT_DATA *hd )
{
	Sint8 ng = hd->guard_ng ;
#ifdef CVS2_REV2
	PLAYER_WORK *em = w->vs_player ;
#endif

	/* the tests that fail are joined into few returns */
	if( w->routine_0 != 1 || w->routine_1 || w->routine_2 == 5 || w->routine_2 == 7 || w->routine_2 == 8 || w->routine_2 == 9 || w->routine_2 == 19
	 || w->routine_2 == 16 || w->routine_2 == 10 || w->routine_2 == 14 || w->routine_2 == 17 || w->routine_2 == 11
	 || w->routine_2 == 12 ) return 0 ;
#ifdef CVS2_REV2
	w->gc_1st = 0 ;
#endif
	if( w->just_defence_ok == 1 ){
		switch( Sys->guard_type[w->pl_id] ){
		case 6 :
			w->auto_jd_timer = 1 ;
			break ;
		case 7 :
			if( Rnd() & 1 ) w->auto_jd_timer = 1 ;
			break ;
		case 0 :
		case 1 :
		case 2 :
		case 3 :
		case 4 :
		case 5 :
		case 8 :
		case 9 :
		case 10 :
		case 11 :
		case 12 :
#ifdef CVS2_REV2
		case 13 :
#endif
			break ;
		}
	}
	if( w->oricom_flag != 0 ) return 0 ;
#ifdef CVS2_REV2
	if( Sys->game_demo_flag || Sys->time_over_flag || w->win_flag || w->pl_dead_vc || em->pl_dead_vc != 0 || w->oricom_flag || Sys->here_busy_flag ) return 0 ;
#endif
	if( w->auto_jd_timer ){
		if( w->jump_flag == 0 ){
			if( w->keep_r_no1 == 0 && w->keep_r_no2 == 3 && ( w->keep_r_no3 != 2 || w->timer ) ) return 0 ;
			if( ( ng & 1 ) == 0 ) return 1 ;
			if( ( ng & 2 ) == 0 ) return 2 ;
		} else if( ( w->keep_r_no1 == 0 && w->keep_r_no2 == 3 && w->keep_r_no3 == 1 ) || w->keep_r_no3 == 4 || w->keep_r_no3 == 5
		 || w->keep_r_no3 == 6 ){
			if( w->sjump_flag != -1 ) return 3 ;
		} else if( w->keep_r_no1 == 0 && w->keep_r_no2 == 18 ){
			return 3 ;
		}
	}
	if( w->just_defence_ok == 0 ) return 0 ;
	if( w->pl_enemy_flag ){
		if( hd->waz_kind == WAZA_SUPER || ( Rnd() & 127 ) >= w->pl_nando ) return 0 ;
		else {
			if( w->jump_flag == 0 ){
				if( w->keep_r_no1 == 0 && w->keep_r_no2 == 3 && ( w->keep_r_no3 != 2 || w->timer ) ) return 0 ;
				if( ( ng & 1 ) == 0 ) return 1 ;
				if( ng & 2 ) return 0 ;
				return 2 ;
			}
			if( ( w->keep_r_no1 == 0 && w->keep_r_no2 == 3 && w->keep_r_no3 == 1 ) || w->keep_r_no3 == 4 || w->keep_r_no3 == 5
			 || w->keep_r_no3 == 6 ){
				if( w->sjump_flag != -1 ) return 3 ;
			} else if( w->keep_r_no1 == 0 && w->keep_r_no2 == 18 ) return 3 ;
			return 0 ;
		}
	}
	if( w->jump_flag == 0 ){
		if( w->keep_r_no1 == 0 && w->keep_r_no2 == 3 && ( w->keep_r_no3 != 2 || w->timer ) ) return 0 ;
		if( w->jd_nml != 0 ){
			if( ( ng & 1 ) == 0 ) return 1 ;
		}
		if( w->jd_sit != 0 ){
			if( ng & 2 ) return 0 ;
			return 2 ;
		}
		return 0 ;
	}
	if( w->jd_jmp != 0 ){
		if( ( w->keep_r_no1 == 0 && w->keep_r_no2 == 3 && w->keep_r_no3 == 1 ) || w->keep_r_no3 == 4 || w->keep_r_no3 == 5
		 || w->keep_r_no3 == 6 ){
			if( w->sjump_flag != -1 ) return 3 ;
		}
	} else if( w->keep_r_no1 == 0 && w->keep_r_no2 == 18 ) return 3 ;
	return 0 ;
}

/*==============================================================*/
/*	w makes a Just Defend of at_w's attack hd: no is jd_ok_ck's	*/
/*==============================================================*/
void jd_set( PLAYER_WORK *w, PLAYER_WORK *at_w, Uint8 no, HIT_DATA *hd )
{
	Uint8 *p ;
	Sint16 x1, x2, y1, y2 ;

	atemi_ok_flag ++ ;
	w->no_dm_flag = 1 ;
	w->pl_blk_flag = -1 ;
	w->back_stop = 127 ;
	w->chr_dir = w->pl_chr_dir ;
	w->dam_type = 0 ;
#ifdef CVS2_REV2
	if( Sys->game_demo_flag == 0 && Sys->time_over_flag == 0 && at_w->pl_dead_vc == 0 && w->pl_dead_vc == 0 && at_w->oricom_flag == 0 && Sys->here_busy_flag == 0 ){
		w->damage_new += ( ( hd->atck_pow & 127 ) / 16 + 1 ) * 100 ;
#ifdef TARGET_DC
		if( Sys->cs_mode_flag == HOME_VERSUS || Sys->cs_mode_flag == HOME_REPLAY ){
			if( w->damage_new > w->vs_damage_max ) w->damage_new = w->vs_damage_max ;
		} else
#endif
		if( w->damage_new > w->damage_max ) w->damage_new = w->damage_max ;
	}
#else
	w->damage_new += ( ( hd->atck_pow & 127 ) / 16 + 1 ) * 100 ;
	if( w->damage_new > w->damage_max ) w->damage_new = w->damage_max ;
#endif
	w->routine_0 = 1 ;
	w->routine_1 = 0 ;
	w->routine_2 = 18 ;
	w->routine_3 = 0 ;
	w->jd_nml = 0 ;
	w->jd_sit = 0 ;
	w->jd_jmp = 0 ;
	w->jd_nml_ng = 0 ;
	w->jd_sit_ng = 0 ;
	w->jd_jmp_ng = 0 ;
	w->block_nml = 0 ;
	w->block_sit = 0 ;
	w->block_jmp = 0 ;
	w->block_nml_ng = 0 ;
	w->block_sit_ng = 0 ;
	w->block_jmp_ng = 0 ;
	w->fdash_flag = 0 ;
	w->bdash_flag = 0 ;
	pl_com_clr( &w->sys_com_w[0] ) ;
	pl_com_clr( &w->sys_com_w[1] ) ;
	at_w->hit_flag = -1 ;
	at_w->shl_hit_flag = -1 ;
	if( at_shl_ck( at_w ) == 1 ) w->shl_hit_flag = -1 ;
	w->damage_back = hd->hit_back ;
	w->damage_vec = hd->atck_vec ;
	shock_set( at_w, w ) ;
	if( w->jump_flag != 0 ){
		dm_rate_set( w, 0 ) ;
		w->rate_x /= 4 ;
		w->rate_gx /= 4 ;
	} else {
		dm_set_h_back( w ) ;
	}
	w->hit_back_timer = 0 ;
	w->dm_elem = 0 ;
	if( hd->hs_kind >= 0 ){
		p = hs_timer_tbl[hd->hs_kind][1] ;
		at_w->hs_timer2 = p[0] ;
		w->hs_timer2 = p[1] ;
	} else {
		at_w->hs_timer2 = 0 ;
		w->hs_timer2 = 0 ;
	}
	at_w->hs_timer2 = at_w->hs_timer2 + 3 ;
	switch( w->gauge_type ){
	case 0 :
		super_calc( w, 6 ) ;
		break ;
	case 1 :
		if( w->oricom_flag == 0 ) super_calc( w, 6 ) ;
		break ;
	case 2 :
		super_calc( w, 6 ) ;
		break ;
	case 3 :
	case 4 :
	case 5 :
		if( w->power_up_flag == 0 ) super_calc( w, 6 ) ;
		break ;
	}
	if( no == 2 ) w->pl_stand_flag = 1 ;
	else w->pl_stand_flag = 0 ;
	pl_char_set( w, 0, ( no - 1 ) * 3 + 22 ) ;
	pl_guard_sd( w ) ;
	pl_jdef_sd( w ) ;
	pl_block_vc( w ) ;
	x1 = w->hit_mark_x0 ;
	x2 = w->hit_mark_x1 ;
	x1 = ( x1 - x2 ) / 2 + x2 ;
	y1 = w->hit_mark_y0 ;
	y2 = w->hit_mark_y1 ;
	w->hit_mark_x = x1 ;
	w->hit_mark_y = ( y1 - y2 ) / 2 + y2 ;
	ef_just_dif_set( w ) ;
}

/*==============================================================*/
/*	The way dm_w is knocked, from at_w's and the attack's		*/
/*==============================================================*/
void shock_set( PLAYER_WORK *at_w, PLAYER_WORK *dm_w )
{
	dm_w->shock = at_w->chr_dir ;
	if( dm_w->hit_adrs_buff->atck_dir == 4 ){
		if( at_w->em_target_dist > 24 ) dm_w->damage_vec = 5 ;
		if( at_w->xyz.x.w.h > dm_w->xyz.x.w.h ) dm_w->shock = 0 ;
		else dm_w->shock = 1 ;
	} else if( dm_w->hit_adrs_buff->atck_dir == 3 ){
		if( at_w->xyz.x.w.h < dm_w->xyz.x.w.h ) dm_w->shock = 0 ;
		else dm_w->shock = 1 ;
	} else if( dm_w->hit_adrs_buff->atck_dir >= 0 ){
		dm_w->shock ^= dm_w->hit_adrs_buff->atck_dir ;
	} else {
		if( at_w->xyz.x.w.h > dm_w->xyz.x.w.h ) dm_w->shock = 0 ;
		else dm_w->shock = 1 ;
	}
}

/*==============================================================*/
/*	The damage at_w's hit does dm_w, by the attack, the grooves and	*/
/*	the vitality left, taken from dm_w's vitality					*/
/*==============================================================*/
void calc_main( PLAYER_WORK *at_w, PLAYER_WORK *dm_w )
{
	PLAYER_WORK *w = at_w ;
	HIT_DATA *at_tbl = dm_w->hit_adrs_buff ;
	Sint16 dm_calc_buff ;

	if( Sys->time_over_flag || Sys->game_demo_flag || Sys->here_busy_flag != 0 ) return ;
	if( dm_w->damage_new < 0 ) return ;
	vital_buff0[dm_w->pl_id] = 0 ;
	dm_calc_flag = 1 ;
	dm_buff = 0 ;
	if( at_shl_ck( at_w ) == 1 ) w = at_w->master_add ;
	dm_calc_buff = ( at_tbl->atck_pow & 127 ) * 32 + w->pl_nando ;
	dm_calc_buff = dm_pow_tbl[dm_calc_buff] ;
	dm_buff = dm_calc_buff * 100 ;
	if( at_tbl->waz_kind != WAZA_SUPER ){
		if( dm_buff ){
			if( at_w->oricom_flag ){
				if( at_tbl->waz_kind == WAZA_NORMAL ){
					dm_buff = dm_buff * ( 10 - dm_w->dm_dm_cnt ) / 10 ;
					if( dm_buff <= 100 ) dm_buff = 100 ;
				} else {
					dm_buff = dm_buff * ( 10 - dm_w->dm_dm_cnt ) / 10 ;
					if( dm_buff <= 100 ) dm_buff = 100 ;
				}
			} else if( dm_w->dm_dm_cnt > 5 ){
				dm_buff = dm_buff * ( 29 - dm_w->dm_dm_cnt ) / 24 ;
				if( dm_buff <= 100 ) dm_buff = 100 ;
			}
		}
	}
	if( dm_w->counter_flag ) dm_buff = dm_buff * 120 / 100 ;
	switch( w->gauge_type ){
	case 0 :
		if( w->sp_gauge >= PL_GAUGE_LV ){
			if( w->sp_gauge >= PL_GAUGE_LV * 2 ){
				if( w->sp_gauge == PL_GAUGE_LV * 3 ) dm_buff = dm_buff * 105 / 100 ;
				else dm_buff = dm_buff * 102 / 100 ;
			} else {
				dm_buff = dm_buff * 101 / 100 ;
			}
		}
		break ;
	case 1 :
		break ;
	case 2 :
		break ;
	case 3 :
		if( w->power_up_flag ) dm_buff = dm_buff * 115 / 100 ;
		break ;
	case 4 :
		if( w->power_up_flag ) dm_buff = dm_buff * 120 / 100 ;
		break ;
	case 5 :
		if( w->power_up_flag ){
			switch( at_tbl->waz_kind ){
			case WAZA_NORMAL :
				dm_buff = dm_buff * 135 / 100 ;
				break ;
			case WAZA_SPECIAL :
				dm_buff = dm_buff * 130 / 100 ;
				break ;
#ifdef CVS2_REV2
			case WAZA_SUPER :
				break ;
#endif
			}
		}
		if( at_tbl->waz_kind == WAZA_SUPER ) dm_buff = dm_buff * 110 / 100 ;
		break ;
	case -1 :
		break ;
	}
	if( dm_buff ){
		if( dm_w->gauge_type == 5 && dm_w->power_up_flag ){
			dm_buff -= dm_buff / 8 ;
			if( dm_buff <= 100 ) dm_buff = 100 ;
		}
		atck_calc( w ) ;
		def_calc( dm_w ) ;
		if( dm_w->dam_type == -1 ) kezuri_calc( w, at_tbl ) ;
	}
	vital_buff0[dm_w->pl_id] = dm_buff ;
	total_calc( dm_w, at_tbl ) ;
	if( dm_w->damage_new < 0 && dm_w->catch_flag == 0 ) calc_die_set( w, dm_w ) ;
}

/*==============================================================*/
/*	A guarded hit's damage, from at_w's attack hd				*/
/*==============================================================*/
void kezuri_calc( PLAYER_WORK *at_w, HIT_DATA *atck_ad )
{
	if( at_w->catch_flag == 0 ){
		if( atck_ad->kezuri ){
			if( dm_buff ){
				dm_buff = dm_buff / 8 ;
				if( dm_buff <= 100 ) dm_buff = 100 ;
			}
		} else {
			dm_buff = 0 ;
		}
#ifdef HOST_PORT
		gr_pair( at_w->pl_id, at_w->vs_player->pl_id ) ;
		dm_buff = gr_chip( dm_buff, !at_w->pl_enemy_flag, !at_w->vs_player->pl_enemy_flag ) ;	/* Groove Endless's chip cards */
#endif
	}
}

/*==============================================================*/
/*	The damage by the vitality dm_w has left					*/
/*==============================================================*/
void def_calc( PLAYER_WORK *dm_w )
{
	if( dm_w->damage_new <= (Sint16)( dm_w->damage_max * 15 / 100 ) ) dm_buff = dm_buff * 75 / 100 ;
	else if( dm_w->damage_new <= (Sint16)( dm_w->damage_max * 30 / 100 ) ) dm_buff = dm_buff * 90 / 100 ;
	if( dm_buff ){
		if( dm_buff <= 100 ) dm_buff = 100 ;
	}
}

/*==============================================================*/
/*	The damage by the attacker w: its character, its vitality left	*/
/*	and the damage's level										*/
/*==============================================================*/
void atck_calc( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;
	PL08_LOCAL *lw = PL08_LW( em ) ;

	switch( w->dm_rate ){
	case 0 :
		dm_buff = dm_buff * 82 / 100 ;
		break ;
	case 1 :
		break ;
	case 2 :
		dm_buff = dm_buff * 117 / 100 ;
		break ;
	case 3 :
		dm_buff = dm_buff * 130 / 100 ;
		if( em->dm_rate == 3 ) dm_buff = dm_buff * 80 / 100 ;
		break ;
	}
	if( em->pl_type == PL_VEGA && lw->mask_flag == 0 ) dm_buff = dm_buff * 125 / 100 ;
	if( w->pl_type == PL_VEGA && lw->mask_flag == 0 ) dm_buff = dm_buff * 105 / 100 ;
	if( ( w->pl_type == PL_SHIN_GOUKI || w->pl_type == PL_GOD_RUGAL ) && w->pl_enemy_flag ) dm_buff = dm_buff * 150 / 100 ;
	if( w->damage_new <= (Sint16)( w->damage_max * 15 / 100 ) ) dm_buff = dm_buff * 110 / 100 ;
	else if( w->damage_new <= (Sint16)( w->damage_max * 30 / 100 ) ) dm_buff = dm_buff * 105 / 100 ;
	switch( Sys->damage_level ){
	case 0 :
		dm_buff = dm_buff * 80 / 100 ;
		break ;
	case 1 :
		dm_buff = dm_buff ;	/* left out of the build */
		break ;
	case 2 :
		dm_buff = dm_buff * 120 / 100 ;
		break ;
	case 3 :
		dm_buff = dm_buff * 140 / 100 ;
		break ;
	}
	if( w->oricom_flag ) dm_buff = dm_buff * 80 / 100 ;
	if( w->pl_type == PL_VEGA ) dm_buff = dm_buff * 95 / 100 ;
#ifdef HOST_PORT
	if( host_dmg != 4 && host_dmg <= 20 ) dm_buff = dm_buff * host_dmg / 4 ;	/* the setup screen's DAMAGE, in quarters */
	gr_pair( w->pl_id, em->pl_id ) ;
	dm_buff = gr_hit_damage( dm_buff, !w->pl_enemy_flag, !em->pl_enemy_flag, em->dm_dm_cnt ) ;	/* Groove Endless's damage, reduction and combo cards, before the floor below */
#endif
	if( dm_buff ){
		if( dm_buff <= 100 ) dm_buff = 100 ;
	}
	if( dm_buff > 0x7fff ) dm_buff = 0x7fff ;
}

/*==============================================================*/
/*	The hit's damage taken from dm_w's vitality, and added to its	*/
/*	combo's															*/
/*==============================================================*/
static void total_calc( PLAYER_WORK *dm_w, HIT_DATA *atck_ad )
{
	vital_buff0[dm_w->pl_id] = dm_buff ;
#ifdef HOST_PORT
	if( host_dmg > 20 && Sys->game_status != PLAY_DEMO ){
		/* 1 HIT or 2 HIT: the first of a combo, or a lone blow, takes one of that many parts of the bar and the last one beats the
		   fighter; the rest of the combo and what a guard takes take nothing. The count is the bar's, so it goes with a member
		   tagged out and back */
		int n = 23 - host_dmg, left ;	/* 21 is 2 HIT, 22 is 1 HIT */

		if( dm_w->dam_type != -1 && dm_w->dm_dm_cnt <= 1 && dm_w->damage_new >= 0 ){
			left = ( dm_w->damage_new * n + dm_w->damage_max - 1 ) / dm_w->damage_max - 1 ;	/* the parts it has, less this hit's */
			dm_w->damage_new = left > 0 ? dm_w->damage_max * left / n : -1 ;
		}
	} else
#endif
	if( Sys->game_status != PLAY_DEMO ){
#ifdef HOST_PORT
		int was = dm_w->damage_new ;

#endif
		if( Sys->life_type[dm_w->pl_id] != 3 ) dm_w->damage_new = dm_w->damage_new - vital_buff0[dm_w->pl_id] ;
#ifdef HOST_PORT
		if( host_red && was > 0 && Sys->cs_mode_flag != HOME_TRAINING ){
			/* red health: a quarter of what the fighter lost can come back, so the ceiling falls by the other three; a guard's
			   chip takes the ceiling down as far as the vitality, and leaves nothing to come back */
			int lost = was - ( dm_w->damage_new > 0 ? dm_w->damage_new : 0 ), *cap = &host_red_cap[dm_w->pl_id] ;

			*cap -= dm_w->dam_type == -1 ? lost : lost * 3 / 4 ;
			if( *cap < dm_w->damage_new ) *cap = dm_w->damage_new ;
			if( *cap < 0 ) *cap = 0 ;
		}
#endif
	}
#ifdef CVS2_REV2
	vital_total[dm_w->pl_id] = vital_buff0[dm_w->pl_id] + vital_total[dm_w->pl_id] ;	/* the Dreamcast's doesn't start it again here */
#else
	if( dm_w->dm_dm_cnt == 1 || dm_w->dam_type == -1 ) vital_total[dm_w->pl_id] = 0 ;
	vital_total[dm_w->pl_id] = vital_buff0[dm_w->pl_id] + vital_total[dm_w->pl_id] ;
#endif
	if( vital_total[dm_w->pl_id] >= 0x7fff || vital_total[dm_w->pl_id] < 0 ) vital_total[dm_w->pl_id] = 0x7fff ;
	if( vital_total[dm_w->pl_id] > dm_w->damage_max / 4 ){
		if( Sys->pl_na_timer == 0 ){
			Sys->pl_na_timer = 300 ;
			if( Sys->game_status != PLAY_DEMO ){
				if( player_work[0].pl_dead_vc == 0 && player_work[1].pl_dead_vc == 0 ){
					if( na_check() == 1 ) CpSnd_na_vo_Req( 0x8e, 8 ) ;
				}
			}
		}
	}
#ifdef TARGET_DC
	if( ( ( atck_ad->atck_pow & 128 ) || Sys->training ) && dm_w->damage_new < 0 ) dm_w->damage_new = 0 ;
#else
	if( ( atck_ad->atck_pow & 128 ) && dm_w->damage_new < 0 ) dm_w->damage_new = 0 ;
#endif
	switch( Sys->life_type[dm_w->pl_id] ){
	case 2 :
	case 3 :
	case 1 :
		if( dm_w->damage_new < 0 ) dm_w->damage_new = 0 ;
		break ;
	case 0 :
		dm_w->damage_new = dm_w->damage_new ;	/* left out of the build */
		break ;
	}
	if( atck_ad->waz_kind == WAZA_NODEATH && dm_w->damage_new < 0 ) dm_w->damage_new = 0 ;
#ifdef HOST_PORT
	/* the vitality cheat tops a fighter up once a frame, before the hits: a hit bigger than a whole bar still beat it */
	if( ( host_cheats & ( 1 << dm_w->pl_id ) ) && dm_w->damage_new < 0 ) dm_w->damage_new = 0 ;
#endif
}

/*==============================================================*/
/*	dm_w is beaten												*/
/*==============================================================*/
static void calc_die_set( PLAYER_WORK *at_w, PLAYER_WORK *dm_w )
{
	dm_w->damage_new = -1 ;
	dm_w->damage_old = -1 ;
	dm_w->guard_break_flag = 0 ;
	dm_w->routine_0 = 1 ;
	dm_w->routine_1 = 1 ;
	dm_w->routine_2 = 0 ;
	dm_w->routine_3 = 0 ;
	if( dm_w->guard_buff == 0 ) dm_calc_die( dm_w ) ;
	else no_guard_set( at_w, dm_w ) ;
}

/*==============================================================*/
/*	The gauge a hit gives: the attacker's by the hit, then dm_w's	*/
/*==============================================================*/
void sp_point_set( PLAYER_WORK *dm_w )
{
	PLAYER_WORK *em = dm_w->vs_player ;
	HIT_DATA *at_tbl = dm_w->hit_adrs_buff ;
	Sint16 super_buff ;

	if( em->damage_new < 0 || dm_w->damage_new < 0 ) return ;
	super_buff = at_tbl->sp_point ;
	if( super_buff == 0 ){
		switch( at_tbl->waz_kind ){
		case WAZA_NORMAL :
			if( dm_w->dam_type == -1 ) super_buff = 1 ;
			else if( dm_w->dm_dm_cnt != 1 ) super_buff = 2 ;
			else {
				switch( em->atck_level ){
				case 0 :
					super_buff = 2 ;
					break ;
				case 1 :
					super_buff = 4 ;
					break ;
				case 2 :
					super_buff = 6 ;
					break ;
				}
			}
			break ;
		case WAZA_SPECIAL :
			if( dm_w->dam_type == -1 ) super_buff = 1 ;
			else if( dm_w->dm_dm_cnt == 1 ) super_buff = 4 ;
			else super_buff = 2 ;
			break ;
		case WAZA_SUPER :
		case WAZA_NODEATH :
			super_buff = 0 ;
			break ;
		}
	} else if( super_buff == -1 ){
		super_buff = 0 ;
	}
	super_buff *= 2 ;
	super_add( em, super_buff ) ;
	damage_point_set( dm_w ) ;
}

/*==============================================================*/
/*	The gauge dm_w takes from the hit, by its groove			*/
/*==============================================================*/
void damage_point_set( PLAYER_WORK *dm_w )
{
	HIT_DATA *hd = dm_w->hit_adrs_buff ;
	Sint16 no ;

	if( dm_w->dam_type == -1 && dm_w->gauge_type == 5 ) return ;
	if( dm_w->routine_2 == 18 ) return ;
#ifdef CVS2_REV2
	if( dm_w->routine_2 == 13 ) return ;
#endif
	if( hd->atck_pow & 127 ){
		if( dm_w->power_up_flag == 0 ){
			if( dm_w->gauge_type == 5 ){
				no = hd->atck_pow & 127 ;
#ifdef CVS2_REV2
				if( no < 126 ) no = ( no + 2 ) & 127 ;	/* the Dreamcast's doesn't wrap */
#else
				no = ( no + 2 ) & 127 ;
#endif
				if( dm_w->damage_new <= dm_w->damage_max / 2 ){
					if( dm_w->damage_new <= dm_w->damage_max / 4 ) no = no * 125 / 100 ;
					else no = no * 110 / 100 ;
					no &= 127 ;
				}
				super_calc( dm_w, no ) ;
			} else {
				super_calc( dm_w, 2 ) ;
			}
		} else if( dm_w->gauge_type == 4 && dm_w->power_up_flag == 0 ){
			super_calc( dm_w, 1 ) ;
		}
	}
	sp_gauge_up_sub( dm_w ) ;
}

/*==============================================================*/
/*	The taunt: its count, and the opponent's gauge by its groove	*/
/*==============================================================*/
void provoke_gauge_up( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	w->chouhatsu_flag = 1 ;
	if( Sys->vs_flag == 0 && w->pl_enemy_flag == 0 ){
		w->provoke_cnt ++ ;
		if( w->provoke_cnt > 99 ) w->provoke_cnt = 99 ;
	}
	switch( em->gauge_type ){
	case 0 :
		super_calc( em, 21 ) ;
		break ;
	case 1 :
		if( em->oricom_flag == 0 ) super_calc( em, 18 ) ;
		break ;
	case 2 :
		super_calc( em, 24 ) ;
		break ;
	case 3 :
		if( em->power_up_flag == 0 ) super_calc( em, 12 ) ;
		break ;
	case 4 :
		if( em->power_up_flag == 0 ) super_calc( em, 27 ) ;
		break ;
	case 5 :
		if( em->power_up_flag == 0 ) super_calc( em, 9 ) ;
		break ;
	}
	sp_gauge_up_sub( em ) ;
}

/*==============================================================*/
/*	The super combo gauge added to (or taken from), by w's groove	*/
/*==============================================================*/
void super_calc( PLAYER_WORK *w, Sint16 super_buff )
{
	PLAYER_WORK *em = w->vs_player ;

#ifdef CVS2_REV2
	if( Sys->time_over_flag != 0 || w->win_flag != 0 || w->pl_dead_vc != 0 || em->pl_dead_vc != 0 || w->oricom_flag != 0 || Sys->here_busy_flag != 0 ) return ;
#else
	if( Sys->game_demo_flag && Sys->time_over_flag && w->win_flag && w->pl_dead_vc && em->pl_dead_vc && w->oricom_flag && Sys->here_busy_flag ) return ;
#endif
	if( super_buff > 0 ){
		switch( w->gauge_type ){
		case 0 :
			if( w->sp_gauge >= 168 ) return ;
			if( super_buff == 0 ) super_buff = 1 ;
			if( w->sp_gauge < 56 && w->sp_gauge + super_buff >= 56 ) pl_gauge_max_sd( w ) ;
			if( w->sp_gauge < 112 && w->sp_gauge + super_buff >= 112 ) pl_gauge_max_sd( w ) ;
			w->sp_gauge = super_buff + w->sp_gauge ;
			if( w->sp_gauge < 168 ) return ;
			w->sp_gauge = 168 ;
			pl_gauge_max_sd( w ) ;
			break ;
		case 1 :
			if( w->oricom_flag != 0 ) return ;
			if( w->sp_gauge >= 144 ) return ;
			if( super_buff == 0 ) super_buff = 1 ;
			if( w->sp_gauge < 72 && w->sp_gauge + super_buff >= 72 ) pl_gauge_max_sd( w ) ;
			w->sp_gauge = super_buff + w->sp_gauge ;
			if( w->sp_gauge < 144 ) return ;
			w->sp_gauge = 144 ;
			pl_gauge_max_sd( w ) ;
			break ;
		case 2 :
			if( w->sp_gauge >= 192 ) return ;
			if( super_buff == 0 ) super_buff = 1 ;
			w->sp_gauge = super_buff + w->sp_gauge ;
			if( w->sp_gauge < 192 ) return ;
			w->sp_gauge = 192 ;
			pl_gauge_max_sd( w ) ;
			break ;
		case 3 :
			if( w->sp_gauge >= 100 ) return ;
			if( super_buff == 0 ) super_buff = 1 ;
			w->sp_gauge = super_buff + w->sp_gauge ;
			if( w->sp_gauge < 100 ) return ;
			w->sp_gauge = 100 ;
			sp_gauge_up_sub( w ) ;
			pl_gauge_max_sd( w ) ;
			break ;
		case 4 :
			if( w->power_up_flag ) return ;
			if( w->sp_gauge >= 216 ) return ;
			if( super_buff == 0 ) super_buff = 1 ;
			if( w->sp_gauge < 72 && w->sp_gauge + super_buff >= 72 ) pl_n_stock_sd( w ) ;
			if( w->sp_gauge < 144 && w->sp_gauge + super_buff >= 144 ) pl_n_stock_sd( w ) ;
			w->sp_gauge = super_buff + w->sp_gauge ;
			if( w->sp_gauge < 216 ) return ;
			w->sp_gauge = 216 ;
			pl_gauge_max_sd( w ) ;
			pl_n_stock_sd( w ) ;
			break ;
		case 5 :
			if( w->sp_gauge >= 72 ) return ;
			if( super_buff == 0 ) super_buff = 1 ;
			w->sp_gauge = super_buff + w->sp_gauge ;
			if( w->sp_gauge < 72 ) return ;
			w->sp_gauge = 72 ;
			sp_gauge_up_sub( w ) ;
			pl_gauge_max_sd( w ) ;
			break ;
		case -1 :
			break ;
		}
	} else {
		w->sp_gauge = super_buff + w->sp_gauge ;
		if( w->sp_gauge < 0 ) w->sp_gauge = 0 ;
#ifdef TARGET_DC
		if( super_buff ){
			if( Sys->super_type[w->pl_id] ) w->super_rcv_time = 120 ;
		}
#endif
	}
}

/*==============================================================*/
/*	The gauge an attack of w's gives: the same, but none in the	*/
/*	grooves whose gauges fill otherwise							*/
/*==============================================================*/
void super_add( PLAYER_WORK *w, Sint16 super_buff )
{
	PLAYER_WORK *em = w->vs_player ;

#ifdef CVS2_REV2
	if( Sys->time_over_flag != 0 || w->win_flag != 0 || w->pl_dead_vc != 0 || em->pl_dead_vc != 0 || w->oricom_flag != 0 || Sys->here_busy_flag != 0 ) return ;
#else
	if( Sys->game_demo_flag && Sys->time_over_flag && w->win_flag && w->pl_dead_vc && em->pl_dead_vc && w->oricom_flag && Sys->here_busy_flag ) return ;
#endif
#ifdef HOST_PORT
	gr_side( w->pl_id ) ;
	super_buff = gr_gauge_gain( super_buff, !w->pl_enemy_flag, w->gauge_type ) ;	/* Groove Endless's gauge gain cards */
#endif
	if( super_buff > 0 ){
		switch( w->gauge_type ){
		case 0 :
			if( w->sp_gauge >= 168 ) return ;
			if( super_buff == 0 ) super_buff = 1 ;
			if( w->sp_gauge < 56 && w->sp_gauge + super_buff >= 56 ) pl_gauge_max_sd( w ) ;
			if( w->sp_gauge < 112 && w->sp_gauge + super_buff >= 112 ) pl_gauge_max_sd( w ) ;
			w->sp_gauge = super_buff + w->sp_gauge ;
			if( w->sp_gauge < 168 ) return ;
			w->sp_gauge = 168 ;
			pl_gauge_max_sd( w ) ;
			break ;
		case 1 :
			if( w->oricom_flag != 0 ) return ;
			if( w->sp_gauge >= 144 ) return ;
			if( super_buff == 0 ) super_buff = 1 ;
			if( w->sp_gauge < 72 && w->sp_gauge + super_buff >= 72 ) pl_gauge_max_sd( w ) ;
			w->sp_gauge = super_buff + w->sp_gauge ;
			if( w->sp_gauge < 144 ) return ;
			w->sp_gauge = 144 ;
			pl_gauge_max_sd( w ) ;
			break ;
		case 2 :
			if( w->sp_gauge >= 192 ) return ;
			if( super_buff == 0 ) super_buff = 1 ;
			w->sp_gauge = super_buff + w->sp_gauge ;
			if( w->sp_gauge < 192 ) return ;
			w->sp_gauge = 192 ;
			pl_gauge_max_sd( w ) ;
			break ;
		case 3 :
			break ;
		case 4 :
			if( w->power_up_flag ) return ;
			if( w->sp_gauge >= 216 ) return ;
			if( super_buff == 0 ) super_buff = 1 ;
			if( w->sp_gauge < 72 && w->sp_gauge + super_buff >= 72 ) pl_n_stock_sd( w ) ;
			if( w->sp_gauge < 144 && w->sp_gauge + super_buff >= 144 ) pl_n_stock_sd( w ) ;
			w->sp_gauge = super_buff + w->sp_gauge ;
			if( w->sp_gauge < 216 ) return ;
			w->sp_gauge = 216 ;
			pl_gauge_max_sd( w ) ;
			pl_n_stock_sd( w ) ;
			break ;
		case 5 :
			break ;
		case -1 :
			break ;
		}
	} else {
		w->sp_gauge = super_buff + w->sp_gauge ;
		if( w->sp_gauge < 0 ) w->sp_gauge = 0 ;
#ifdef TARGET_DC
		if( super_buff ){
			if( Sys->super_type[w->pl_id] ) w->super_rcv_time = 120 ;
		}
#endif
	}
}

/*==============================================================*/
/*	The two fighters pushed apart; the one whose pl_oshi_prio	*/
/*	or kabe_flag is set pushes the other						*/
/*==============================================================*/
void oshi_move( void )
{
	player_work[0].pl_oshi_flag = 0 ;
	player_work[1].pl_oshi_flag = 0 ;
	if( player_work[0].pl_oshi_prio != 0 || player_work[1].pl_oshi_prio != 0 ){
		if( player_work[0].pl_oshi_prio ) oshi_check( &player_work[1], &player_work[0] ) ;
		else oshi_check( &player_work[0], &player_work[1] ) ;
		player_work[0].pl_oshi_prio = 0 ;
		player_work[1].pl_oshi_prio = 0 ;
	} else if( player_work[0].kabe_flag ){
		if( player_work[0].kabe_flag == 1 ){
			if( player_work[0].chr_dir == 1 ) oshi_check( &player_work[1], &player_work[0] ) ;
			else oshi_check( &player_work[0], &player_work[1] ) ;
		} else if( player_work[0].chr_dir == 0 ) oshi_check( &player_work[1], &player_work[0] ) ;
		else oshi_check( &player_work[0], &player_work[1] ) ;
	} else if( player_work[1].kabe_flag ){
		if( player_work[1].kabe_flag == 1 ){
			if( player_work[1].chr_dir == 1 ) oshi_check( &player_work[1], &player_work[0] ) ;
			else oshi_check( &player_work[0], &player_work[1] ) ;
		} else if( player_work[1].chr_dir == 0 ) oshi_check( &player_work[1], &player_work[0] ) ;
		else oshi_check( &player_work[0], &player_work[1] ) ;
	} else {
		oshi_check( &player_work[0], &player_work[1] ) ;
	}
}

/*==============================================================*/
/*	Each shot against each of the other side's					*/
/*==============================================================*/
void pshl_pshl_check( void )
{
	PLAYER_WORK *w1, *w2 ;

	w1 = Hitck_chain_top[0] ;
	if( w1 ){
		do {
			if( w1->in_screen ){
				w2 = Hitck_chain_top[0] ;
				if( w2 ){
					do {
						if( w2->in_screen && w1 != w2 && w1->master_id != w2->master_id && ( w1->muteki_flag == 0 || w2->muteki_flag == 0 )
						 && w1->be_flag == 1 && w2->be_flag == 1 && w1->routine_0 == 1 && w2->routine_0 == 1
						 && w1->pat_tbl_ptr->head != 0 && w2->pat_tbl_ptr->head ){
							HIT_BOX *box1 = &w1->head_tbl_ptr[w1->pat_tbl_ptr->head] ;
							HIT_BOX *box2 = &w2->head_tbl_ptr[w2->pat_tbl_ptr->head] ;

							if( hit_range_ck2( w1, w2, box1, box2 ) == 1 ) pshl_vs_sub( w1, w2 ) ;
						}
					} while( ( w2 = w2->work_next ) ) ;
				}
			}
		} while( ( w1 = w1->work_next ) ) ;
	}
}

/*==============================================================*/
/*	Two shots met: one that sends shots back turns the other	*/
/*	round to its own side; otherwise both are hit				*/
/*==============================================================*/
static void pshl_vs_sub( PLAYER_WORK *w1, PLAYER_WORK *w2 )
{
	PLAYER_WORK *pw, *em ;

	if( w1->shell_vs_refrect < 0 || w2->shell_vs_refrect < 0 ){
		if( w1->shell_vs_refrect < 0 && w2->shell_vs_refrect < 0 ) ;	/* both: they only clash */
		else if( w1->shell_vs_refrect < 0 ){
			if( w2->shell_vs_refrect == 1 ){
				pw = w1->master_add ;
				em = pw->vs_player ;
				pw->pl_shl_cnt ++ ;
				pw->atemi_bonus = -1 ;
				em->pl_shl_cnt -- ;
				pw->pl_shl_adrs = w2 ;
				if( em->pl_shl_adrs == w2 ) em->pl_shl_adrs = NULL ;
				w2->be_flag = 1 ;
				w2->shell_vs_refrect = 0 ;
				w2->routine_0 = 1 ;
				w2->routine_1 = 0 ;
				w2->routine_2 = 0 ;
				w2->routine_3 = 0 ;
				w2->rate_x = -( w2->rate_x * 15 / 10 ) ;
				w2->rate_gx = -w2->rate_gx ;
				w2->master_id = w1->master_id ;
				w2->chr_dir = w1->chr_dir ;
				w2->reflect_flag = 1 ;
				w2->oricom_flag = w1->oricom_flag ;
				if( pw->pl_type == PL_RUGAL ) CpSnd_pl_vo_Req( pw, 43 ) ;
				else pl_setoff_sd( w1 ) ;
				pshl_damage( w1 ) ;
				return ;
			}
		} else if( w2->shell_vs_refrect < 0 ){
			if( w1->shell_vs_refrect == 1 ){
				pw = w2->master_add ;
				em = pw->vs_player ;
				em->pl_shl_cnt -- ;
				pw->atemi_bonus = -1 ;
				pw->pl_shl_cnt ++ ;
				pw->pl_shl_adrs = w1 ;
				if( em->pl_shl_adrs == w1 ) em->pl_shl_adrs = NULL ;
				w1->be_flag = 1 ;
				w1->shell_vs_refrect = 0 ;
				w1->routine_0 = 1 ;
				w1->routine_1 = 0 ;
				w1->routine_2 = 0 ;
				w1->routine_3 = 0 ;
				w1->rate_x = -( w1->rate_x * 15 / 10 ) ;
				w1->rate_gx = -w1->rate_gx ;
				w1->master_id = w2->master_id ;
				w1->chr_dir = w2->chr_dir ;
				w1->reflect_flag = 1 ;
				w1->oricom_flag = w2->oricom_flag ;
				if( pw->pl_type == PL_RUGAL ) CpSnd_pl_vo_Req( pw, 43 ) ;
				else pl_setoff_sd( w2 ) ;
				pshl_damage( w2 ) ;
				return ;
			}
		} else {
			return ;
		}
	}
	pshl_damage( w1 ) ;
	pshl_damage( w2 ) ;
	pl_setoff_sd( w1 ) ;
}

/*==============================================================*/
/*	A shot's hit counted: it ends after its last				*/
/*==============================================================*/
static void pshl_damage( PLAYER_WORK *w )
{
	w->be_flag ++ ;
	if( w->shell_no_death == 0 ){
		w->routine_0 = 1 ;
		w->routine_1 = 1 ;
		w->routine_2 = 0 ;
		w->routine_3 = 0 ;
		w->hit_flag = -2 ;
		if( -- w->damage_new < 0 || w->shot_one_hit != 0 ){
			w->damage_new = -1 ;
			w->routine_0 = 2 ;
			w->routine_1 = 0 ;
			w->shot_one_hit = 0 ;
		}
	} else {
		w->hit_flag = -3 ;
		w->no_hit_flag = 1 ;
	}
}

/*==============================================================*/
/*	Each shot against the other side's fighter					*/
/*==============================================================*/
void pshl_pl_check( void )
{
	PLAYER_WORK *w, *em ;

	w = Hitck_chain_top[0] ;
	if( w ){
		do {
			if( w->in_screen && w->be_flag == 1 && w->no_hit_flag == 0 && w->routine_0 == 1 ){
				if( w->master_id != 0 ) em = &player_work[0] ;
				else em = &player_work[1] ;
				if( em->master_id != w->master_id && vs_no_hit_ck( em ) == 1 && w->code_ptr->atck_no ){
					w->atari_ok_bit = 0 ;
					pl_ck_sub( w, em ) ;
					if( w->atari_ok_bit ) pshl_pl_hit( w, em ) ;
				}
			}
		} while( ( w = w->work_next ) ) ;
	}
}

/*==============================================================*/
/*	Shot w hits fighter em										*/
/*==============================================================*/
static void pshl_pl_hit( PLAYER_WORK *w, PLAYER_WORK *em )
{
	PLAYER_WORK *pw = em->vs_player ;
#ifndef CVS2_REV2
	Sint32 unk[2] ;	/* not used: the arcade's frame has it */
#endif

	dm_data_set( w, em ) ;
	if( em->pl_id == 0 ) gp_at_checker( pw, em, &hit_st0 ) ;
	else gp_at_checker( pw, em, &hit_st1 ) ;
	w->be_flag ++ ;
	if( w->shell_no_death == 0 ){
		w->routine_0 = 1 ;
		w->routine_1 = 1 ;
		w->routine_2 = 0 ;
		w->routine_3 = 0 ;
		if( -- w->damage_new < 0 ){
			w->routine_0 = 2 ;
			w->routine_1 = 0 ;
		}
	} else {
		if( em->guard_buff == 0 ){
			if( em->pl_blk_flag == 1 ) w->hit_flag = -2 ;
			else if( em->pl_blk_flag != -1 ) w->hit_flag = 1 ;
			else w->hit_flag = -1 ;
		} else w->hit_flag = -1 ;
		w->no_hit_flag = 1 ;
	}
}

/*==============================================================*/
/*	w1's push box against w2's: w2 is pushed by the one whose	*/
/*	kabe_flag is set, or both half way						*/
/*==============================================================*/
static void oshi_check( PLAYER_WORK *w1, PLAYER_WORK *w2 )
{
	HIT_BOX range1, range2 ;
	Uint8 hit1, hit2 ;
	Sint16 p1, len, size ;	/* size: the two boxes' half sizes together */
	Uint8 neg_flag ;

	hit1 = w1->pat_tbl_ptr->oshi ;
	hit2 = w2->pat_tbl_ptr->oshi ;
	range1 = w1->oshi_tbl_ptr[hit1] ;
	range2 = w2->oshi_tbl_ptr[hit2] ;
	if( hit1 == 0 || hit2 == 0 ) return ;
	if( w1->catch_flag != 0 || w2->catch_flag ) return ;
	if( w1->routine_0 == 1 && w1->routine_1 == 2 && w1->routine_2 == 3 ) return ;
	if( w2->routine_0 == 1 && w2->routine_1 == 2 && w2->routine_2 == 3 ) return ;
	p1 = w1->xyz.y.w.h + range1.atari_dy ;
	len = w2->xyz.y.w.h + range2.atari_dy ;
	len -= p1 ;
	if( len < 0 ) len = -len ;
	size = range1.atari_ly + range2.atari_ly ;
	len -= size ;
	if( len >= 0 ) return ;
	p1 = range1.atari_dx ;
	if( w1->chr_dir != 0 ) p1 = -p1 ;
	p1 += w1->xyz.x.w.h ;
	len = range2.atari_dx ;
	if( w2->chr_dir ) len = -len ;
	len += w2->xyz.x.w.h ;
	len -= p1 ;
	if( len < 0 ){
		len = -len ;
		neg_flag = 1 ;
	} else {
		neg_flag = 0 ;
	}
	size = range1.atari_lx + range2.atari_lx ;
	len -= size ;
	if( len > 0 ) return ;
	w1->pl_oshi_flag = 1 ;
	w2->pl_oshi_flag = 1 ;
	if( w1->kabe_flag != 0 ){
		if( w2->kabe_flag == 0 ) kabe_oshi_set( w1, w2, -len ) ;
		else kabe_oshi_set( w2, w1, -len ) ;
	} else if( w2->kabe_flag != 0 ){
		kabe_oshi_set( w2, w1, -len ) ;
	} else {
		oshi_set( w1, w2, -len, neg_flag ) ;
	}
}

/*==============================================================*/
/*	w2 pushed by len, the way w1's kabe_flag says					*/
/*==============================================================*/
static void kabe_oshi_set( PLAYER_WORK *w1, PLAYER_WORK *w2, Sint16 len )
{
	if( w1->kabe_flag == 1 ) w2->xyz.x.w.h += len ;
	else w2->xyz.x.w.h -= len ;
}

/*==============================================================*/
/*	Both pushed half of len apart; dir is 1 when w2 is on w1's	*/
/*	left															*/
/*==============================================================*/
static void oshi_set( PLAYER_WORK *w1, PLAYER_WORK *w2, Sint16 len, Uint8 dir )
{
	Sint16 m1, m2 ;

	len = len / 2 ;
	m2 = len ;
	m1 = -m2 ;
	if( dir == 1 && w1->xyz.x.w.h >= w2->xyz.x.w.h ){
		m1 = -m1 ;
		m2 = -m2 ;
	}
	w1->xyz.x.w.h += m1 ;
	w2->xyz.x.w.h += m2 ;
}

/*==============================================================*/
/*	1 when box at of at_w's meets box dm of dm_w's; where they	*/
/*	are is kept in dm_w's hit_mark_x0 to hit_mark_y1					*/
/*==============================================================*/
int hit_range_ck( PLAYER_WORK *at_w, PLAYER_WORK *dm_w, HIT_BOX *atck, HIT_BOX *range )
{
	Sint16 d0, d1 ;
	Uint16 len ;

	d0 = atck->atari_dx ;
	if( at_w->chr_dir ) d0 = -d0 ;
	d1 = range->atari_dx ;
	if( dm_w->chr_dir ) d1 = -d1 ;
	d0 += at_w->xyz.x.w.h ;
	d1 += dm_w->xyz.x.w.h ;
	dm_w->hit_mark_x0 = d0 ;
	dm_w->hit_mark_x1 = d1 ;
	len = d1 - d0 ;
	if( ( Sint16 )len < 0 ) len = -len ;
	if( ( Uint16 )( atck->atari_lx + range->atari_lx ) >= len ){
		d0 = atck->atari_dy + at_w->xyz.y.w.h ;
		d1 = range->atari_dy + dm_w->xyz.y.w.h ;
		dm_w->hit_mark_y0 = d0 ;
		dm_w->hit_mark_y1 = d1 ;
		d1 -= d0 ;
		len = d1 ;
		if( ( Sint16 )len < 0 ) len = -len ;
		if( ( Uint16 )( atck->atari_ly + range->atari_ly ) >= len ) return 1 ;
	}
	return 0 ;
}

/*==============================================================*/
/*	The same, without keeping where they met					*/
/*==============================================================*/
static int hit_range_ck2( register PLAYER_WORK *at_w, PLAYER_WORK *dm_w, HIT_BOX *range1, HIT_BOX *range2 )
{
	Sint16 d0, d1 ;
	Uint16 len ;

	d0 = range1->atari_dx ;
	if( at_w->chr_dir ) d0 = -d0 ;
	len = range2->atari_dx ;
	if( dm_w->chr_dir ) len = -len ;
	d0 += at_w->xyz.x.w.h ;
	len += dm_w->xyz.x.w.h ;
	len = len - d0 ;
	if( ( Sint16 )len < 0 ) len = -len ;
	/* each test made a Uint16 before it is tested */
	if( ( Uint16 )( range1->atari_lx + range2->atari_lx >= len ) ){
		d1 = range1->atari_dy + at_w->xyz.y.w.h ;
		len = range2->atari_dy + dm_w->xyz.y.w.h ;
		len = len - d1 ;
		if( ( Sint16 )len < 0 ) len = -len ;
		if( ( Uint16 )( range1->atari_ly + range2->atari_ly >= len ) ) return 1 ;
	}
	return 0 ;
}

/*==============================================================*/
/*	1 for an effect's work, 0 for a fighter's					*/
/*==============================================================*/
int at_shl_ck( PLAYER_WORK *w )
{
	if( w->chain_no != W_PL ) return 1 ;
	return 0 ;
}

/*==============================================================*/
/*	1 when w's attack no would beat the opponent: its damage	*/
/*	worked out as calc_main does									*/
/*==============================================================*/
int dm_die_ck( PLAYER_WORK *w, int no )
{
	PLAYER_WORK *em = w->vs_player ;
	HIT_DATA *hd = &w->atck_tbl_ptr[no] ;

	if( pl_has_next( em ) ) return 0 ;	/* a tag team's next is still to come: no kill to get ready for */
	if( hd->atck_pow & 128 ) return 0 ;
	if( Sys->game_status == PLAY_DEMO ) return 0 ;
	switch( Sys->life_type[w->pl_id] ){
	case 2 :
	case 3 :
	case 1 :
		return 0 ;
	case 0 :
		break ;
	}
	dm_buff = dm_pow_tbl[( hd->atck_pow & 127 ) * 32 + w->pl_nando] * 100 ;
	if( hd->waz_kind != WAZA_SUPER && dm_buff ){
		if( w->oricom_flag ){
			if( hd->waz_kind == WAZA_NORMAL ){
				dm_buff = dm_buff * ( 10 - em->dm_dm_cnt ) / 10 ;
				if( dm_buff <= 100 ) dm_buff = 100 ;
			} else {
				dm_buff = dm_buff * ( 10 - em->dm_dm_cnt ) / 10 ;
				if( dm_buff <= 100 ) dm_buff = 100 ;
			}
		} else if( em->dm_dm_cnt > 5 ){
			dm_buff = dm_buff * ( 29 - em->dm_dm_cnt ) / 24 ;
			if( dm_buff <= 100 ) dm_buff = 100 ;
		}
	}
	if( em->counter_flag ) dm_buff = dm_buff * 120 / 100 ;
	switch( w->gauge_type ){
	case 0 :
		if( w->sp_gauge >= PL_GAUGE_LV ){
			if( w->sp_gauge >= PL_GAUGE_LV * 2 ){
				if( w->sp_gauge == PL_GAUGE_LV * 3 ) dm_buff = dm_buff * 105 / 100 ;
				else dm_buff = dm_buff * 102 / 100 ;
			} else {
				dm_buff = dm_buff * 101 / 100 ;
			}
		}
		break ;
	case 1 :
		break ;
	case 2 :
		break ;
	case 3 :
		if( w->power_up_flag ) dm_buff = dm_buff * 115 / 100 ;
		break ;
	case 4 :
		if( w->power_up_flag ) dm_buff = dm_buff * 120 / 100 ;
		break ;
	case 5 :
		if( w->power_up_flag ){
			switch( hd->waz_kind ){
			case WAZA_NORMAL :
				dm_buff = dm_buff * 135 / 100 ;
				break ;
			case WAZA_SPECIAL :
				dm_buff = dm_buff * 130 / 100 ;
				break ;
			case WAZA_SUPER :
#ifndef CVS2_REV2
				dm_buff = dm_buff * 110 / 100 ;
#endif
				break ;
			}
		}
#ifdef CVS2_REV2
		if( hd->waz_kind == WAZA_SUPER ) dm_buff = dm_buff * 110 / 100 ;	/* the second version's, gauge or not */
#endif
		break ;
	case -1 :
		break ;
	}
	if( dm_buff ){
		if( em->gauge_type == 5 && em->power_up_flag ){
			dm_buff -= dm_buff / 8 ;
			if( dm_buff <= 100 ) dm_buff = 100 ;
		}
		atck_calc( w ) ;
		def_calc( em ) ;
		if( em->dam_type == -1 ) kezuri_calc( w, hd ) ;
	}
	if( em->damage_new < dm_buff ) return 1 ;
	return 0 ;
}
