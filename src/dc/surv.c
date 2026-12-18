/* The home game's survival: the screen between its fights, with the faces beaten and the next,
   the fighters it picks, and its end, with the time and the score. */
#include "dc.h"
#include "scr.h"
#include "player.h"

/* a colour, without its alpha */
typedef struct SURV_COL {
	Float	r, g, b;
} SURV_COL;

extern void sel_item00_set( void ) ;
extern int player_face_type_check( int side, int groove ) ;	/* 1 for the S, N and K grooves, and for a side's edited one like them */
extern Sint8 Pl_color_set( int side, int no ) ;	/* a member's colour */
extern int sprintf( char *s, const char *format, ... ) ;
extern void *memset( void *s, int c, unsigned long n ) ;

void SurvivalDemoMain( void ) ;
void SurvivalClearDemo( void ) ;
void suv_stage_set( PLAYER_WORK *pl ) ;
void surv_team_fight_end( PLAYER_WORK *w, int match_won ) ;
extern void team_ratio_set( PLAYER_WORK *em, int n, int rnd ) ;
static void Dc13_model_set( void ) ;
static void Dc13_result_set( void ) ;
void dc13_mv( PLAYER_WORK *w ) ;
void dc13_mv00( PLAYER_WORK *w ) ;
void dc13_mv01( PLAYER_WORK *w ) ;
void dc13_mv02( PLAYER_WORK *w ) ;
void dc13_mv03( PLAYER_WORK *w ) ;
void dc13_mv04( PLAYER_WORK *w ) ;
static void dc13_mv08_mdl( PLAYER_WORK *w, PLAYER_WORK *pl ) ;
void dc13_mv08( PLAYER_WORK *w ) ;
void dc13_mv09( PLAYER_WORK *w ) ;
void dc13_mv0a( PLAYER_WORK *w ) ;
void dc13_mv0b( PLAYER_WORK *w ) ;
void dc13_mv0c( PLAYER_WORK *w ) ;
void dc13_mv0d( PLAYER_WORK *w ) ;

/* the characters a ten's fighters are picked from, and its last one's */
Sint8 surv_chr_tbl[40] = {
	0, 1, 2, 3, 4, 5, 6, 7, 8, 9,
	11, 12, 14, 16, 17, 18, 19, 20, 21, 23,
	24, 26, 27, 28, 29, 30, 32, 33, 34, 35,
	36, 37, 38, 39, 40, 41, 42, 43, 44, 47,
} ;
Sint8 surv_boss_tbl[8] = {
	15, 31, 13, 25, 22, 10, 45, 46,
} ;

/* the ratio match's fighters, in turn: 48 for each of four orders */
Sint8 surv_enemy_tbl[4 * 48] = {
	40, 36, 27, 33, 28, 12, 19, 15, 7, 41, 11, 23, 1, 21, 14, 25,
	26, 5, 24, 35, 39, 4, 29, 13, 3, 34, 2, 30, 6, 43, 32, 22,
	38, 8, 17, 44, 20, 0, 18, 10, 47, 42, 37, 31, 9, 16, 45, 46,
	35, 38, 7, 34, 11, 26, 32, 31, 27, 37, 28, 8, 17, 6, 30, 13,
	12, 29, 4, 40, 47, 24, 5, 25, 18, 33, 20, 14, 21, 9, 19, 10,
	36, 23, 1, 42, 2, 16, 3, 22, 39, 44, 41, 15, 43, 0, 46, 45,
	34, 11, 27, 5, 26, 47, 20, 35, 21, 2, 38, 4, 40, 1, 14, 36,
	17, 3, 18, 0, 24, 6, 19, 37, 28, 7, 39, 12, 29, 33, 16, 44,
	42, 32, 30, 8, 31, 9, 43, 10, 23, 13, 25, 41, 22, 15, 46, 45,
	33, 28, 7, 29, 12, 39, 2, 40, 6, 20, 36, 24, 35, 17, 30, 38,
	1, 18, 3, 16, 4, 21, 32, 41, 11, 27, 47, 26, 5, 34, 0, 42,
	44, 19, 14, 23, 15, 25, 13, 22, 8, 43, 9, 37, 10, 31, 45, 46,
} ;

Uint8 surv_lost ;
Sint8 surv_orig[3] = { 0, 1, 2 } ;
static Sint8 surv_gone_type[3], surv_gone_color[3], surv_gone_ratio[3] ;	/* each fallen member, by the slot it began in */
extern Sint8 mix_gr[2][3] ;	/* sel_side.c: each slot's groove, when mixed */
static Sint8 surv_gone_gr[3] ;
Sint16 surv_hp[3] ;
Sint8 surv_team ;	/* survival's ratio endless: your team, ratios and all, against a new random team each match */
Sint8 surv_table ;
#ifdef HOST_PORT
extern void host_log( const char *, ... ) ;
#endif
Sint8 surv_list[10] ;	/* the ten's fighters, in turn */
Sint8 surv_old[10] ;	/* the ten before */
Sint8 unk_8C26526C[10] ;
Sint8 req_flag ;	/* set once survival is over with a prize: the screen darkens behind it */
char surv_str[16] ;	/* the time, then the score, as digits */

/****************************************************************/
/*			Between survival's fights							*/
/****************************************************************/
void SurvivalDemoMain( void )
{
	PLAYER_WORK *pl ;

	switch( Sys->r_no_4 ){
	case 0:
		if( LoadBusyCheck() ) return ;
		screen_fade_set( -1, 16, SCREEN_WIPE_IN_A ) ;
		Palette_Init() ;
		Texture_Init() ;
		Work_init_all() ;
		camera_init( 0 ) ;
		bg_set( 0 ) ;
		light_set( 0 ) ;
		fog_init( 0 ) ;
		if( Sys->back_load_flag ){
			load_player_face( 3 - Sys->cs_player_flag ) ;
			scene_load( SCENE_SURVIVAL ) ;
			scene_load( SCENE_COMMON ) ;
			scene_file_req( SCENE_STAGE ) ;
			if( Sys->cs_player_flag & 1 ){
				load_req_player( &player_work[1], player_work[1].team_pl_type[0], 0 ) ;
				if( !player_work[0].surv_win_cnt ) load_req_player( &player_work[0], player_work[0].team_pl_type[0], 0 ) ;
			}
			if( Sys->cs_player_flag & 2 ){
				load_req_player( &player_work[0], player_work[0].team_pl_type[0], 0 ) ;
				if( !player_work[1].surv_win_cnt ) load_req_player( &player_work[1], player_work[1].team_pl_type[0], 0 ) ;
			}
		} else {
			scene_file_set( SCENE_SURVIVAL ) ;
			scene_load( SCENE_COMMON ) ;
		}
		stg_sound_load() ;
		Sys->r_no_4 ++ ;
		Sys->r_no_5 = 0 ;
		Sys->r_no_6 = 0 ;
		Sys->r_no_7 = 0 ;
		Sys->cnt_3 = 0 ;
		Sys->cnt_4 = 0 ;
		Sys->cnt_5 = 0 ;
		Sys->cnt_6 = 0 ;
		Sys->cnt_7 = 0 ;
		if( Sys->battle_type ){
			pl = ( Sys->entry_flag == 1 ) ? &player_work[0] : &player_work[1] ;
			if( pl->pl_demo_bit & 8 ){
				if( pl->my_stage_num % 10 == 0 ) Sys->cnt_7 = 1 ;
			} else pl->pl_demo_bit |= 8 ;
		}
		CpSnd_na_vo_Req( 123, 8 ) ;
		bgm_load( BGM_VS ) ;
		Dc13_model_set() ;
		break ;
	case 1:
		if( screen_fade_ck() ) break ;
		Sys->r_no_4 ++ ;
		Sys->cnt_3 = 600 ;
	case 2:
		if( Game_demo_cut() && !LoadBusyCheck() ) Sys->r_no_4 = 3 ;
		if( -- Sys->cnt_3 < 0 ) Sys->r_no_4 = 3 ;
		break ;
	case 3:
		screen_fade_set( 0, 32, SCREEN_WIPE_OUT_A ) ;
		Sys->r_no_4 ++ ;
		break ;
	case 4:
		if( screen_fade_ck() ) break ;
		pl = &player_work[0] ;
		pl->load_pl_type = pl->team_pl_type[pl->team_order[0]] ;
		pl->load_color = pl->team_color[pl->team_order[0]] ;
		pl->load_dm_rate = pl->team_ratio[pl->team_order[0]] ;
		pl = &player_work[1] ;
		pl->load_pl_type = pl->team_pl_type[pl->team_order[0]] ;
		pl->load_color = pl->team_color[pl->team_order[0]] ;
		pl->load_dm_rate = pl->team_ratio[pl->team_order[0]] ;
		Work_init_all() ;
		Sys->r_no_3 ++ ;
		Sys->r_no_4 = 0 ;
		sdStreamStopN() ;
	case 5:
	case 6:
		break ;
	}
	Work_move( 5 ) ;
	GameTransSet( scene_disp_e ) ;
}

/****************************************************************/
/*			Survival's end										*/
/****************************************************************/
void SurvivalClearDemo( void )
{
	PLAYER_WORK *pl ;

	pl = ( Sys->player_flag == 1 ) ? &player_work[0] : &player_work[1] ;
	switch( Sys->r_no_4 ){
	case 0:
		if( LoadBusyCheck() ) return ;
		req_flag = 0 ;
		if( Sys->entry_flag && !Sys->next_ending ){
			Work_init_all() ;
			Sys->r_no_3 = 0 ;
			Sys->r_no_4 = 0 ;
			Sys->r_no_5 = 0 ;
			Sys->cnt_3 = 0 ;
			Sys->cnt_4 = 0 ;
			Sys->cnt_5 = 0 ;
			Sys->no_attend_flag = 1 ;
			sdStreamStopN() ;
			break ;
		}
		Sys->r_no_4 ++ ;
		Sys->name_entry_off = 1 ;
		screen_fade_set( -1, 16, SCREEN_WIPE_IN_A ) ;
		Palette_Init() ;
		Texture_Init() ;
		Work_init_all() ;
		camera_init( 0 ) ;
		bg_set( 0 ) ;
		light_set( 0 ) ;
		fog_init( 0 ) ;
		stg_sound_load() ;
		if( Sys->back_load_flag ){
			scene_load( SCENE_SURVIVAL ) ;
			scene_load( SCENE_COMMON ) ;
			scene_file_req( SCENE_RESULT_1 ) ;
			scene_file_req( SCENE_RESULT_2 ) ;
		} else {
			scene_file_set( SCENE_SURVIVAL ) ;
			scene_load( SCENE_COMMON ) ;
		}
		Dc13_result_set() ;
		bgm_load( BGM_WIN5 ) ;
		if( Sys->battle_type != BATTLE_SINGLE && Sys->next_ending && !CS_Option_Work.point_free ){
			if( CS_Option_Work.secret_flag ) Sys->new_open |= 0x10 ;
			else {
				CS_Option_Work.point_free = 1 ;
				Sys->new_open &= ~0x10 ;
			}
		}
		break ;
	case 1:
		if( screen_fade_ck() ) break ;
		Sys->r_no_4 ++ ;
		Sys->cnt_3 = 600 ;
	case 2:
		if( Sys->cnt_6 ){
			Sys->r_no_4 ++ ;
			Sys->cnt_7 = 16 ;
		}
		break ;
	case 3:
		if( -- Sys->cnt_7 < 0 ){
			Sys->cnt_6 = 2 ;
			Sys->r_no_4 ++ ;
			if( Sys->next_ending || Sys->battle_type && pl->surv_win_cnt > 99 ) req_flag = 1 ;
		}
		break ;
	case 4:
		if( Clear_demo_cut() && !LoadBusyCheck() ) Sys->r_no_4 ++ ;
		break ;
	case 5:
		Work_init_all() ;
		Sys->r_no_2 = 5 ;
		Sys->r_no_3 = Sys->r_no_4 = 0 ;
		break ;
	}
	Work_move( 5 ) ;
	Work_move( 6 ) ;
	GameTransSet( scene_disp_c ) ;
}

/* the next fighter for pl's opponent: from the ratio match's order, or from a ten picked at random,
   with the stage */
/* a ratio run begins: nobody lost, everyone's vitality full */
void surv_team_start( void )
{
	surv_lost = 0 ;
	surv_orig[0] = 0 ;
	surv_orig[1] = 1 ;
	surv_orig[2] = 2 ;
	surv_hp[0] = surv_hp[1] = surv_hp[2] = 1000 ;
}

/* a fight of the ratio run ended: w, the person's side, keeps what is left of its member's vitality, and, in a match won, each member
   still in gets the bonus */
#ifdef HOST_PORT
extern int tag_left_vital( int side, int member ) ;	/* pl_main.c */
#endif
void surv_team_fight_end( PLAYER_WORK *w, int match_won )
{
	int i, now, slot, add ;

	if( w->pl_enemy_flag ) return ;
	slot = w->team_order[w->team_no] ;
	if( slot < 0 || slot > 2 ) return ;
	/* the fighter's vitality and bonus are added before the division: apart, each loses its fraction and a full one
	   came out at 999 of 1000 */
	now = ( w->damage_new + ( match_won ? w->recover_damage : 0 ) ) * 1000 / w->damage_max ;
	add = match_won ? w->recover_damage * 1000 / w->damage_max : 0 ;
	surv_hp[slot] = now > 1000 ? 1000 : now ;
#ifdef HOST_PORT
	for( i = 0 ; i < 3 ; i ++ ){	/* one tagged out keeps what it left with */
		if( i != slot && ( now = tag_left_vital( w->pl_id, i ) ) >= 0 ) surv_hp[i] = now ;
	}
#endif
	for( i = 0 ; i < 3 ; i ++ ){
		if( i == slot || w->team_pl_type[i] < 0 || ( surv_lost & ( 1 << surv_orig[i] ) ) ) continue ;
		surv_hp[i] += add ;
		if( surv_hp[i] > 1000 ) surv_hp[i] = 1000 ;
	}
#ifdef HOST_PORT
	host_log( "survival team: fight end, won match %d, stage %d, type %d, members %d, front %d, foes %d, hp %d %d %d, fallen %d", match_won,
		w->my_stage_num, Sys->battle_type, w->team_cnt, w->team_no, w->vs_player->team_cnt, surv_hp[0], surv_hp[1], surv_hp[2], surv_lost ) ;
#endif
}

#ifdef HOST_PORT
/* for tag's mid-fight KOs (pl_main.c): a member's carried vitality, -1 once fallen; and one falling */
int surv_member_hp( int slot )
{
	return slot >= 0 && slot < 3 && !( surv_lost & ( 1 << surv_orig[slot] ) ) ? surv_hp[slot] : -1 ;
}

void surv_member_fell( PLAYER_WORK *w )
{
	int slot = w->team_order[w->team_no] ;

	if( slot < 0 || slot > 2 ) return ;
	surv_lost |= 1 << surv_orig[slot] ;
	surv_hp[slot] = 0 ;
}
#endif

/* the ratio run's next match: the person's members still in, in their order, and a random team of one to three against them */
/* a random number for the ratio team: the game's byte one is too weak where the select calls it, with nothing yet to move it */
#ifdef HOST_PORT
extern unsigned int host_seed_salt ;	/* never the clock itself: netplay's sides must draw alike */
#endif
static Uint32 surv_rand( void )
{
	static Uint32 n ;

	n += Rnd() + Sys->game_timer ;
#ifdef HOST_PORT
	n += host_seed_salt ;
#endif
	n = n * 1103515245u + 12345u ;
	return n >> 16 ;
}

/* a ratio run's team before its next match: without those fallen. Not at the match's end: the win screen still counts the
   team that fought */
void surv_team_compact( PLAYER_WORK *pl )
{
	int i, k, s, cur, now ;
	Sint8 type[3], color[3], ratio[3], orig[3] ;
	Sint16 hp[3] ;
	Sint8 gr[3] ;

	if( !surv_lost ) return ;
	cur = pl->team_order[pl->team_no] ;
	now = 0 ;
	for( i = 0, k = 0 ; i < pl->team_cnt && i < 3 ; i ++ ){
		s = pl->team_order[i] ;
		if( s < 0 ) continue ;
		if( surv_lost & ( 1 << surv_orig[s] ) ){
			surv_gone_type[surv_orig[s]] = pl->team_pl_type[s] ;
			surv_gone_color[surv_orig[s]] = pl->team_color[s] ;
			surv_gone_ratio[surv_orig[s]] = pl->team_ratio[s] ;
			surv_gone_gr[surv_orig[s]] = mix_gr[pl->pl_id][s] ;
			continue ;
		}
		if( s == cur ) now = k ;
		type[k] = pl->team_pl_type[s] ;
		color[k] = pl->team_color[s] ;
		ratio[k] = pl->team_ratio[s] ;
		gr[k] = mix_gr[pl->pl_id][s] ;
		hp[k] = surv_hp[s] ;
		orig[k] = surv_orig[s] ;
		k ++ ;
	}
	/* the others read the team by its slots: the members still in take the first */
	for( i = 0 ; i < 3 ; i ++ ){
		pl->team_pl_type[i] = i < k ? type[i] : -1 ;
		pl->team_color[i] = i < k ? color[i] : -1 ;
		pl->team_ratio[i] = i < k ? ratio[i] : 0 ;
		pl->team_order[i] = i < k ? i : -1 ;
		surv_hp[i] = i < k ? hp[i] : 1000 ;
		if( i < k ) mix_gr[pl->pl_id][i] = gr[i] ;
		surv_orig[i] = i < k ? orig[i] : i ;
	}
	pl->team_cnt = k ;
	pl->team_no = now ;	/* the one who fought, where they are now */
}

/* the team as the versus screen shows it: those still in, then the fallen, who are greyed. Their way ends in surv_team_compact */
void surv_team_view( PLAYER_WORK *pl )
{
	int o, k = pl->team_cnt ;

	for( o = 0 ; o < 3 && k < 3 ; o ++ ){
		if( !( surv_lost & ( 1 << o ) ) ) continue ;
		pl->team_pl_type[k] = surv_gone_type[o] ;
		pl->team_color[k] = surv_gone_color[o] ;
		pl->team_ratio[k] = surv_gone_ratio[o] ;
		mix_gr[pl->pl_id][k] = surv_gone_gr[o] ;
		pl->team_order[k] = k ;
		surv_orig[k] = o ;
		surv_hp[k] = 0 ;
		k ++ ;
	}
	pl->team_cnt = k ;
}

/* the ratio run's team as it began, for its ranking entry: each member by the slot it began in, the fallen from surv_gone_type, 48 after
   the last */
void surv_run_team( PLAYER_WORK *pl, Sint8 *out )
{
	int o, s, n = 0 ;

	for( o = 0 ; o < 3 ; o ++ ){
		Sint8 type = -1 ;

		for( s = 0 ; s < pl->team_cnt && s < 3 ; s ++ ){
			if( surv_orig[s] == o && pl->team_pl_type[s] >= 0 ) type = pl->team_pl_type[s] ;
		}
		if( type < 0 && ( surv_lost & ( 1 << o ) ) ) type = surv_gone_type[o] ;
		if( type >= 0 ) out[n ++] = type ;
	}
	while( n < 4 ) out[n ++] = 48 ;
}

/* the member in this slot has fallen: for the screens that grey them */
int surv_fallen( PLAYER_WORK *pl, int slot )
{
	return surv_team && !pl->pl_enemy_flag && slot >= 0 && slot < 3 && ( surv_lost & ( 1 << surv_orig[slot] ) ) ;
}

static void surv_team_next( PLAYER_WORK *pl )
{
	PLAYER_WORK *em = pl->vs_player ;
	int i, j, n, old, chr, flag ;

	n = Sys->battle_type == BATTLE_3ON3 ? 3 : 1 + surv_rand() % 3 ;
	for( i = 0 ; i < n ; i ++ ){
		do {
			chr = surv_chr_tbl[surv_rand() % 40] ;
			flag = 0 ;
			for( j = 0 ; j < i ; j ++ ){
				if( em->team_pl_type[j] == chr ) flag = 1 ;
			}
		} while( flag ) ;
		em->team_pl_type[i] = chr ;
		em->team_order[i] = i ;
	}
	for( ; i < 3 ; i ++ ){
		em->team_pl_type[i] = -1 ;
		em->team_order[i] = -1 ;
	}
	em->team_cnt = n ;
	em->groove = surv_rand() % 6 ;
	em->snk_groove = player_face_type_check( em->pl_id, em->groove ) ;
	team_ratio_set( em, n, surv_rand() % 3 ) ;
	if( Sys->battle_type == BATTLE_3ON3 ) for( i = 0 ; i < 3 ; i ++ ) em->team_ratio[i] = 1 ;	/* as the arcade's 3 on 3 */
	for( i = 0 ; i < 3 ; i ++ ) em->team_color[i] = i < n ? Pl_color_set( em->pl_id, i ) : -1 ;
	old = stage_type ;
	do {
		stage_type = surv_rand() % 7 ;
	} while( stage_type == old ) ;
#ifdef HOST_PORT
	host_log( "survival team: match %d, table %d, type %d, members %d (slots %d %d %d, order %d %d %d), fallen %d, foes %d: %d %d %d", pl->my_stage_num + 1,
		surv_table, Sys->battle_type, pl->team_cnt, pl->team_pl_type[0], pl->team_pl_type[1], pl->team_pl_type[2], pl->team_order[0],
		pl->team_order[1], pl->team_order[2], surv_lost, em->team_cnt, em->team_pl_type[0], em->team_pl_type[1], em->team_pl_type[2] ) ;
#endif
}

void suv_stage_set( PLAYER_WORK *pl )
{
	PLAYER_WORK *em ;
	int old, chr ;
	int i, j, flag ;

	if( surv_team ){
		surv_team_next( pl ) ;
		return ;
	}
	em = pl->vs_player ;
	if( Sys->battle_type == BATTLE_RATIO ){
		old = stage_type ;
		do {
			stage_type = Rnd() % 7 ;
		} while( stage_type == old ) ;
		chr = surv_enemy_tbl[( pl->cpu_tbl_type & 3 ) * 48 + pl->my_stage_num % 48] ;
	} else {
		if( pl->my_stage_num == 50 ) pl->my_stage_num = 0 ;
		if( pl->my_stage_num % 10 == 0 ){
			if( pl->my_stage_num ){
				for( i = 0 ; i < 10 ; i ++ ) surv_old[i] = surv_list[i] ;
			}
			for( i = 0 ; i < 9 ; i ++ ){
				chr = surv_chr_tbl[Rnd() % 40] ;
				while( 1 ){
					flag = 0 ;
					for( j = 0 ; j < i ; j ++ ){
						if( surv_list[j] == chr ) flag = 1 ;
					}
					if( !flag ) break ;
					chr = surv_chr_tbl[Rnd() % 40] ;
				}
				surv_list[i] = chr ;
			}
			if( pl->my_stage_num == 40 ) surv_list[9] = ( Rnd() & 1 ) ? 45 : 46 ;
			else surv_list[9] = surv_boss_tbl[Rnd() % 6] ;
		}
		chr = surv_list[pl->my_stage_num % 10] ;
		old = stage_type ;
		while( 1 ){
			stage_type = Rnd() % 7 ;
			if( stage_type != old ) break ;
		}
	}
	switch( chr ){
	case 15:
	case 31:
		stage_type = 8 ;
		break ;
	case 45:
	case 46:
		stage_type = 9 ;
		break ;
	}
	em->team_cnt = 1 ;
	em->groove = Rnd() % 6 ;
	em->snk_groove = player_face_type_check( em->pl_id, em->groove ) ;
	em->team_pl_type[0] = chr ;
	em->team_order[0] = 0 ;
	em->team_color[0] = Pl_color_set( em->pl_id, 0 ) ;
	em->team_ratio[0] = 1 ;
	for( i = 1 ; i < 3 ; i ++ ){
		em->team_pl_type[i] = -1 ;
		em->team_order[i] = -1 ;
		em->team_color[i] = -1 ;
		em->team_ratio[i] = -1 ;
	}
	if( 0 ) em->team_pl_type[0] = surv_chr_tbl[0] ;	/* left out of the build */
}

/* the screen's works: the grid of faces, or the ten's */
static void Dc13_model_set( void )
{
	/* each: its model, kind, type, type0, place, rate_y and size */
	static Uint8 ratio_tbl[] = {
		0, 0, 0, 0, 0, 0, 0, 0,
		6, 1, 0, 0, 0, 0, 1, 0,
		6, 1, 0, 1, 1, 0, 1, 0,
		6, 1, 0, 2, 2, 0, 1, 0,
		6, 1, 0, 3, 3, 0, 1, 0,
		6, 1, 0, 4, 4, 0, 1, 0,
		6, 1, 0, 5, 5, 0, 1, 0,
		6, 1, 1, 0, 6, 0, 1, 0,
		6, 1, 1, 1, 7, 0, 1, 0,
		6, 1, 1, 2, 8, 0, 1, 0,
		6, 1, 1, 3, 9, 0, 1, 0,
		6, 1, 1, 4, 10, 0, 1, 0,
		6, 1, 1, 5, 11, 0, 1, 0,
		6, 1, 2, 0, 12, 0, 1, 0,
		6, 1, 2, 1, 13, 0, 1, 0,
		6, 1, 2, 2, 14, 0, 1, 0,
		6, 1, 2, 3, 15, 0, 1, 0,
		6, 1, 2, 4, 16, 0, 1, 0,
		6, 1, 2, 5, 17, 0, 1, 0,
		6, 1, 3, 0, 18, 0, 1, 0,
		6, 1, 3, 1, 19, 0, 1, 0,
		6, 1, 3, 2, 20, 0, 1, 0,
		6, 1, 3, 3, 21, 0, 1, 0,
		6, 1, 3, 4, 22, 0, 1, 0,
		6, 1, 3, 5, 23, 0, 1, 0,
		6, 1, 4, 0, 24, 0, 1, 0,
		6, 1, 4, 1, 25, 0, 1, 0,
		6, 1, 4, 2, 26, 0, 1, 0,
		6, 1, 4, 3, 27, 0, 1, 0,
		6, 1, 4, 4, 28, 0, 1, 0,
		6, 1, 4, 5, 29, 0, 1, 0,
		6, 1, 5, 0, 30, 0, 1, 0,
		6, 1, 5, 1, 31, 0, 1, 0,
		6, 1, 5, 2, 32, 0, 1, 0,
		6, 1, 5, 3, 33, 0, 1, 0,
		6, 1, 5, 4, 34, 0, 1, 0,
		6, 1, 5, 5, 35, 0, 1, 0,
		6, 1, 6, 0, 36, 0, 1, 0,
		6, 1, 6, 1, 37, 0, 1, 0,
		6, 1, 6, 2, 38, 0, 1, 0,
		6, 1, 6, 3, 39, 0, 1, 0,
		6, 1, 6, 4, 40, 0, 1, 0,
		6, 1, 6, 5, 41, 0, 1, 0,
		6, 1, 7, 0, 42, 0, 1, 0,
		6, 1, 7, 1, 43, 0, 1, 0,
		6, 1, 7, 2, 44, 0, 1, 0,
		6, 1, 7, 3, 45, 0, 1, 0,
		6, 1, 7, 4, 46, 0, 1, 0,
		6, 1, 7, 5, 47, 0, 1, 0,
		14, 1, 0, 0, 48, 0, 0, 0,
		15, 1, 1, 1, 49, 0, 0, 0,
		16, 1, 2, 2, 50, 0, 0, 0,
		17, 1, 3, 3, 51, 0, 0, 0,
		18, 1, 4, 4, 52, 0, 0, 0,
		19, 1, 5, 5, 53, 0, 0, 0,
		20, 1, 6, 6, 54, 0, 0, 0,
		21, 1, 7, 7, 55, 0, 0, 0,
		1, 2, 0, 0, 56, 0, 0, 0,
		2, 2, 1, 0, 69, 0, 0, 0,
		3, 2, 2, 0, 57, 0, 0, 0,
		4, 2, 3, 0, 58, 0, 0, 0,
		5, 2, 4, 0, 58, 0, 0, 0,
		12, 3, 0, 0, 0, 0, 0, 0,
		13, 3, 1, 0, 0, 0, 0, 0,
	} ;
	static Uint8 ten_tbl[] = {
		22, 0, 0, 0, 0, 0, 0, 0,
		1, 2, 0, 0, 56, 0, 0, 0,
		2, 2, 1, 0, 69, 0, 0, 0,
		3, 2, 2, 0, 57, 0, 0, 0,
		4, 2, 3, 0, 58, 0, 0, 0,
		5, 2, 4, 0, 58, 0, 0, 0,
		6, 4, 0, 0, 59, 0, 1, 0,
		6, 4, 0, 0, 60, 1, 1, 0,
		6, 4, 0, 0, 61, 2, 1, 0,
		6, 4, 1, 0, 62, 3, 1, 0,
		6, 4, 1, 0, 63, 4, 1, 0,
		6, 4, 1, 0, 64, 5, 1, 0,
		6, 4, 2, 0, 65, 6, 1, 0,
		6, 4, 2, 0, 66, 7, 1, 0,
		6, 4, 2, 0, 67, 8, 1, 0,
		6, 4, 2, 0, 68, 9, 1, 0,
		9, 4, 0, 1, 59, 0, 1, 0,
		9, 4, 0, 1, 60, 1, 1, 0,
		9, 4, 0, 1, 61, 2, 1, 0,
		9, 4, 1, 1, 62, 3, 1, 0,
		9, 4, 1, 1, 63, 4, 1, 0,
		9, 4, 1, 1, 64, 5, 1, 0,
		9, 4, 2, 1, 65, 6, 1, 0,
		9, 4, 2, 1, 66, 7, 1, 0,
		9, 4, 2, 1, 67, 8, 1, 0,
		9, 4, 2, 1, 68, 9, 1, 0,
		23, 4, 0, 0, 70, 0, 0, 0,
		24, 4, 0, 0, 71, 1, 0, 0,
		25, 4, 0, 0, 72, 2, 0, 0,
		26, 4, 1, 0, 73, 3, 0, 0,
		27, 4, 1, 0, 74, 4, 0, 0,
		28, 4, 1, 0, 75, 5, 0, 0,
		29, 4, 2, 0, 76, 6, 0, 0,
		30, 4, 2, 0, 77, 7, 0, 0,
		31, 4, 2, 0, 78, 8, 0, 0,
		32, 4, 2, 0, 79, 9, 0, 0,
		12, 3, 0, 0, 59, 0, 0, 0,
		13, 3, 1, 0, 59, 0, 0, 0,
	} ;
	PLAYER_WORK *w ;
	Uint8 *p ;
	int i, max ;

	sel_item00_set() ;
	if( Sys->battle_type == BATTLE_RATIO ){
		p = ratio_tbl ;
		max = 64 ;
	} else {
		p = ten_tbl ;
		max = 38 ;
	}
	for( i = 0 ; i < max ; i ++, p ++ ){
		if( ( w = Pull_work( NULL, 5, 0 ) ) == NULL ) return ;
		w->jmp_addr = dc13_mv ;
		w->in_screen = 1 ;
		w->routine_3 = *p ++ ;
		w->obj_no = w->routine_3 ;
		w->obj = scene_head->obj[w->routine_3] ;
		w->id = *p ++ ;
		w->type = *p ++ ;
		w->type0 = *p ++ ;
		w->rate_x = *p ++ ;
		w->rate_y = *p ++ ;
		w->rate_gx = *p ++ ;
		w->ef_w = ( Sys->entry_flag == 1 ) ? &player_work[0] : &player_work[1] ;
	}
}

/* survival's end's works: the time and the score in digits, and the rest */
static void Dc13_result_set( void )
{
	static Uint8 end_tbl[] = {
		33, 0, 0, 0, 0, 0, 0, 0,
		34, 12, 0, 0, 80, 0, 0, 0,
		37, 12, 0, 0, 81, 0, 0, 0,
		40, 12, 0, 0, 82, 0, 0, 0,
		35, 8, 0, 0, 1, 0, 0, 0,
		36, 8, 1, 1, 1, 0, 0, 0,
		38, 8, 0, 2, 0, 0, 0, 0,
		38, 8, 1, 3, 0, 0, 0, 0,
		41, 9, 0, 0, 0, 0, 0, 0,
		41, 9, 1, 0, 0, 0, 0, 0,
		41, 9, 2, 0, 0, 0, 0, 0,
		51, 9, 3, 0, 0, 0, 0, 0,
		52, 9, 4, 0, 0, 0, 0, 0,
		39, 9, 5, 0, 0, 0, 0, 0,
		71, 11, 0, 0, 0, 0, 0, 0,
		73, 10, 0, 0, 0, 0, 0, 0,
		74, 10, 1, 0, 0, 0, 0, 0,
		75, 11, 2, 0, 0, 0, 0, 0,
		72, 11, 1, 0, 0, 0, 0, 0,
	} ;
	PLAYER_WORK *w, *pl ;
	Uint8 *p ;
	int i, h, m, cs, time, num ;
	Sint16 no ;
	char *str ;
	int flag ;

	pl = ( Sys->player_flag == 1 ) ? &player_work[0] : &player_work[1] ;
	Sys->cnt_4 = pl->surv_win_cnt ;
	Sys->cnt_5 = 0 ;
	Sys->cnt_6 = 0 ;
	sel_item00_set() ;
	time = Sys->game_play_time ;
	h = time / 3600 ;
	m = ( time - h * 3600 ) / 60 ;
	cs = time - h * 3600 - m * 60 ;
	cs = cs / 60.0f * 100.0f ;
	if( h > 99 ){
		h = 99 ;
		m = 59 ;
		cs = 99 ;
	}
	sprintf( surv_str, "%03d%02d%02d", h, m, cs ) ;
	for( i = 0 ; i < 9 ; i ++ ){
		if( ( w = Pull_work( NULL, 5, 0 ) ) == NULL ) return ;
		w->jmp_addr = dc13_mv ;
		w->in_screen = 1 ;
		w->id = 0 ;
		w->type = i ;
		w->draw_type |= OBJ_POS ;
		w->pos.z = -9.22f ;
		w->obj_no = no = i + 53 ;
		w->obj = scene_head->obj[no] ;
		if( i < 7 ){
			w->draw_type |= OBJ_UV_SCROLL ;
			w->scroll_u = ( surv_str[i] - '0' ) * 0.09375f ;
		}
	}
	memset( surv_str, 0, sizeof( surv_str ) ) ;
	sprintf( surv_str, "%08d", pl->gp_point ) ;
	flag = 0 ;
	str = &surv_str[0] ;
	for( i = 0 ; i < 9 ; i ++ ){
		if( ( w = Pull_work( NULL, 5, 0 ) ) == NULL ) return ;
		w->jmp_addr = dc13_mv ;
		w->in_screen = 1 ;
		w->id = 0 ;
		w->type = i ;
		w->draw_type |= OBJ_POS ;
		w->pos.z = -9.3f ;
		w->obj_no = no = i + 62 ;
		w->obj = scene_head->obj[no] ;
		switch( i ){
		case 0:
			if( str[0] != '-' ) w->in_screen = 0 ;
			break ;
		case 8:
			break ;
		default:
			w->draw_type |= OBJ_UV_SCROLL ;
			if( !flag ){
				if( surv_str[i] - '0' ) flag = 1 ;
				else w->in_screen = 0 ;
			}
			w->scroll_u = ( surv_str[i] - '0' ) * 0.0546875f ;
			break ;
		}
	}
	p = end_tbl ;
	num = 19 ;	/* its rows */
	for( i = 0 ; i < num ; i ++, p ++ ){
		if( ( w = Pull_work( NULL, 5, 1 ) ) == NULL ) return ;
		w->jmp_addr = dc13_mv ;
		w->in_screen = 1 ;
		w->routine_3 = *p ++ ;
		w->id = *p ++ ;
		w->type = *p ++ ;
		w->type0 = *p ++ ;
		w->rate_x = *p ++ ;
		w->rate_y = *p ++ ;
		w->rate_gx = *p ++ ;
		if( w->id != 13 ){
			w->obj_no = w->routine_3 ;
			w->obj = scene_head->obj[w->routine_3] ;
		} else w->in_screen = 0 ;
		w->ef_w = pl ;
	}
	if( ( w = Pull_work( NULL, 5, 1 ) ) == NULL ) return ;
	w->jmp_addr = dc13_mv ;
	w->in_screen = 1 ;
	w->id = 13 ;
	w->draw_type = OBJ_POS | OBJ_TRNSL | OBJ_FADE | OBJ_BOX_R ;
	w->pos.z = -8.9f ;
	w->col.a = 0.5f ;
	w->col.r = 0.0f ;
	w->col.g = 0.0f ;
	w->col.b = 0.0f ;
}

/* the places of the faces and digits, and their sizes */
VEC3 dc13_pos00[83] = {
	{ -7.4779f, 11.6357f, -9.05f },	/* 0 */
	{ -5.7798f, 11.6357f, -9.05f },	/* 1 */
	{ -4.0817f, 11.6357f, -9.05f },	/* 2 */
	{ -2.3836f, 11.6357f, -9.05f },	/* 3 */
	{ -0.6885f, 11.6357f, -9.05f },	/* 4 */
	{ 1.0126f, 11.6357f, -9.05f },	/* 5 */
	{ -6.6249f, 10.7797f, -9.05f },	/* 6 */
	{ -4.9268f, 10.7797f, -9.05f },	/* 7 */
	{ -3.2287f, 10.7797f, -9.05f },	/* 8 */
	{ -1.5306f, 10.7797f, -9.05f },	/* 9 */
	{ 0.1675f, 10.7797f, -9.05f },	/* 10 */
	{ 1.8656f, 10.7797f, -9.05f },	/* 11 */
	{ -5.7716f, 9.9247f, -9.05f },	/* 12 */
	{ -4.0735f, 9.9247f, -9.05f },	/* 13 */
	{ -2.3754f, 9.9247f, -9.05f },	/* 14 */
	{ -0.6773f, 9.9247f, -9.05f },	/* 15 */
	{ 1.0208f, 9.9247f, -9.05f },	/* 16 */
	{ 2.7189f, 9.9247f, -9.05f },	/* 17 */
	{ -4.9286f, 9.0779f, -9.05f },	/* 18 */
	{ -3.2205f, 9.0779f, -9.05f },	/* 19 */
	{ -1.5224f, 9.0779f, -9.05f },	/* 20 */
	{ 0.1757f, 9.0779f, -9.05f },	/* 21 */
	{ 1.8739f, 9.0779f, -9.05f },	/* 22 */
	{ 3.572f, 9.0779f, -9.05f },	/* 23 */
	{ -4.0651f, -11.7783f, -9.05f },	/* 24 */
	{ -2.367f, -11.7783f, -9.05f },	/* 25 */
	{ -0.6689f, -11.7783f, -9.05f },	/* 26 */
	{ 1.0292f, -11.7783f, -9.05f },	/* 27 */
	{ 2.7273f, -11.7783f, -9.05f },	/* 28 */
	{ 4.4254f, -11.7783f, -9.05f },	/* 29 */
	{ -3.2122f, -12.624f, -9.05f },	/* 30 */
	{ -1.5141f, -12.624f, -9.05f },	/* 31 */
	{ 0.184f, -12.624f, -9.05f },	/* 32 */
	{ 1.8821f, -12.624f, -9.05f },	/* 33 */
	{ 3.5803f, -12.624f, -9.05f },	/* 34 */
	{ 5.2784f, -12.624f, -9.05f },	/* 35 */
	{ -2.3591f, -13.4799f, -9.05f },	/* 36 */
	{ -0.661f, -13.4799f, -9.05f },	/* 37 */
	{ 1.0371f, -13.4799f, -9.05f },	/* 38 */
	{ 2.7352f, -13.4799f, -9.05f },	/* 39 */
	{ 4.4333f, -13.4799f, -9.05f },	/* 40 */
	{ 6.1314f, -13.4799f, -9.05f },	/* 41 */
	{ -1.5064f, -14.3365f, -9.05f },	/* 42 */
	{ 0.1917f, -14.3365f, -9.05f },	/* 43 */
	{ 1.8898f, -14.3365f, -9.05f },	/* 44 */
	{ 3.5879f, -14.3365f, -9.05f },	/* 45 */
	{ 5.286f, -14.3365f, -9.05f },	/* 46 */
	{ 6.9841f, -14.3365f, -9.05f },	/* 47 */
	{ -3.252f, 11.792f, -9.05f },	/* 48 */
	{ -2.404f, 10.944f, -9.05f },	/* 49 */
	{ -1.536f, 10.076f, -9.05f },	/* 50 */
	{ -0.688f, 9.224f, -9.05f },	/* 51 */
	{ 0.164f, -11.632f, -9.05f },	/* 52 */
	{ 1.02f, -12.492f, -9.05f },	/* 53 */
	{ 1.868f, -13.344f, -9.05f },	/* 54 */
	{ 2.754f, -14.23f, -9.05f },	/* 55 */
	{ -16.0f, 0.0f, 0.0f },	/* 56 */
	{ 4.0f, 0.0f, 0.0f },	/* 57 */
	{ 8.0f, 0.0f, 0.0f },	/* 58 */
	{ -6.7353f, 13.3517f, -9.05f },	/* 59 */
	{ -3.3403f, 13.3517f, -9.05f },	/* 60 */
	{ 0.0547f, 13.3517f, -9.05f },	/* 61 */
	{ -5.0403f, 11.6563f, -9.05f },	/* 62 */
	{ -1.6423f, 11.6563f, -9.05f },	/* 63 */
	{ 1.7547f, 11.6563f, -9.05f },	/* 64 */
	{ -3.3443f, 9.9613f, -9.05f },	/* 65 */
	{ 0.0527f, 9.9613f, -9.05f },	/* 66 */
	{ 3.4537f, 9.9613f, -9.05f },	/* 67 */
	{ 6.8387f, 9.9613f, -9.05f },	/* 68 */
	{ 5.0f, 0.0f, 0.0f },	/* 69 */
	{ -6.7653f, 13.3517f, -9.05f },	/* 70 */
	{ -3.3573f, 13.3517f, -9.05f },	/* 71 */
	{ 0.0427f, 13.3517f, -9.05f },	/* 72 */
	{ -5.0693f, 11.6563f, -9.05f },	/* 73 */
	{ -1.6543f, 11.6563f, -9.05f },	/* 74 */
	{ 1.7437f, 11.6563f, -9.05f },	/* 75 */
	{ -3.3733f, 9.9613f, -9.05f },	/* 76 */
	{ 0.0497f, 9.9613f, -9.05f },	/* 77 */
	{ 3.4577f, 9.9613f, -9.05f },	/* 78 */
	{ 6.8717f, 9.9613f, -9.05f },	/* 79 */
	{ 0.0f, 0.0f, -9.12f },	/* 80 */
	{ 0.0f, 0.0f, -9.15f },	/* 81 */
	{ 0.0f, 0.0f, -9.4f },	/* 82 */
} ;
VEC3 surv_scale[3] = {
	{ 1.0f, 1.0f, 1.0f },
	{ 0.503f, 0.503f, 1.0f },
	{ 0.0f, 1.8e+02f, 0.0f },
} ;

/* survival's works, by id */
void dc13_mv( PLAYER_WORK *w )
{
	static void ( *surv_obj_jmp[] )( PLAYER_WORK *w ) = {
		dc13_mv00, dc13_mv01, dc13_mv02, dc13_mv03, dc13_mv04, dc13_mv00, dc13_mv00, dc13_mv00,
		dc13_mv08, dc13_mv09, dc13_mv0a, dc13_mv0b, dc13_mv0c, dc13_mv0d,
	} ;

	/* a model's bytes: id its routine (surv_obj_jmp), type and type0 its own from the table, dir its row of flash colours */
	surv_obj_jmp[w->id]( w ) ;
}

/* nothing */
void dc13_mv00( PLAYER_WORK *w )
{
}

/* a face of the grid (rate_x its place): grey once beaten, dropped in turn by type */
void dc13_mv01( PLAYER_WORK *w )
{
	static Sint16 drop_tbl[] = { 48, 32, 16, 0, 0, 16, 32, 48, 0 } ;
	PLAYER_WORK *pl ;
	int n ;

	pl = w->ef_w ;
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->pos = dc13_pos00[w->rate_x] ;
		w->scale = surv_scale[w->rate_gx] ;
		if( w->type < 4 ) w->spd.y = ( w->pos.y + -10.0f - w->pos.y ) / 60.0f ;
		else w->spd.y = ( w->pos.y + 10.0f - w->pos.y ) / 60.0f ;
		w->timer0 = 60 ;
		w->timer1 = drop_tbl[w->type] ;
		w->draw_type |= OBJ_POS | OBJ_SCALE | OBJ_FADE ;
		if( w->rate_x >= pl->my_stage_num ) w->col.r = w->col.g = w->col.b = 1.0f ;
		else w->col.r = w->col.g = w->col.b = 0.6f ;
		if( !w->rate_gx ) break ;
		/* the last two places show picture 76 until they are reached */
		if( w->rate_x == 46 && pl->my_stage_num < 46 ){
			w->routine_3 = 76 ;
			w->obj_no = w->routine_3 ;
			w->obj = scene_head->obj[w->routine_3] ;
			break ;
		}
		if( w->rate_x == 47 && pl->my_stage_num < 47 ) w->routine_3 = 76 ;
		else {
			w->draw_type |= OBJ_UV_SCROLL ;
			n = surv_enemy_tbl[( pl->cpu_tbl_type & 3 ) * 48 + w->rate_x] % 16 % 4 ;
			w->scroll_u = n * 0.25f ;
			n = surv_enemy_tbl[( pl->cpu_tbl_type & 3 ) * 48 + w->rate_x] % 16 / 4 ;
			w->scroll_v = n * 0.25f ;
			w->routine_3 = surv_enemy_tbl[( pl->cpu_tbl_type & 3 ) * 48 + w->rate_x] / 16 + 6 ;
			w->obj_no = w->routine_3 ;
			w->obj = scene_head->obj[w->routine_3] ;
			break ;
		}
		w->obj_no = w->routine_3 ;
		w->obj = scene_head->obj[w->routine_3] ;
		break ;
	case 1:
		if( -- w->timer1 < 0 ) w->routine_0 ++ ;
		break ;
	case 2:
		w->pos.y += w->spd.y ;
		if( -- w->timer0 <= 0 ) w->routine_0 ++ ;
		break ;
	case 3:
		break ;
	}
}

/* a name slid in from the side (type its line); the third is the next fighter's */
void dc13_mv02( PLAYER_WORK *w )
{
	static Sint16 wait_tbl[] = { 108, 123, 123, 123, 123 } ;
	static Sint16 time_tbl[] = { 30, 15, 15, 15, 15 } ;
	PLAYER_WORK *pl ;
	int n ;

	pl = w->ef_w ;
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->pos = dc13_pos00[w->rate_x] ;
		w->timer0 = time_tbl[w->type] ;
		w->spd.x = ( 0.0f - w->pos.x ) / w->timer0 ;
		w->timer1 = wait_tbl[w->type] ;
		w->draw_type |= OBJ_POS ;
		if( w->type != 2 ) break ;
		else {
			w->draw_type |= OBJ_UV_SCROLL ;
			if( Sys->battle_type == BATTLE_RATIO ){
				n = sel_name_tbl[surv_enemy_tbl[( pl->cpu_tbl_type & 3 ) * 48 + pl->my_stage_num % 48]] % 16 ;
				w->scroll_v = n * 0.0625f ;
				n = sel_name_tbl[surv_enemy_tbl[( pl->cpu_tbl_type & 3 ) * 48 + pl->my_stage_num % 48]] / 16 ;
			} else {
				n = sel_name_tbl[surv_list[pl->my_stage_num % 10]] % 16 ;
				w->scroll_v = n * 0.0625f ;
				n = sel_name_tbl[surv_list[pl->my_stage_num % 10]] / 16 ;
			}
			w->scroll_u = n * 0.33203125f ;
			break ;
		}
	case 1:
		if( Sys->cnt_7 ) break ;
		if( -- w->timer1 < 0 ) w->routine_0 ++ ;
		break ;
	case 2:
		w->pos.x += w->spd.x ;
		if( -- w->timer0 <= 0 ) w->routine_0 ++ ;
		break ;
	case 3:
		break ;
	}
}

/* the cursor on the next face, shown late and pulsing */
void dc13_mv03( PLAYER_WORK *w )
{
	PLAYER_WORK *pl ;

	pl = w->ef_w ;
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 0 ;
		w->draw_type |= OBJ_POS | OBJ_SCALE ;
		w->timer1 = 138 ;
		w->timer0 = 30 ;
		w->spd.x = 1.0f / 30.0f ;
		w->col.r = w->col.g = w->col.b = 0.0f ;
		break ;
	case 1:
		if( -- w->timer1 >= 0 ) break ;
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		if( Sys->battle_type == BATTLE_RATIO ){
			w->pos = dc13_pos00[pl->my_stage_num % 48] ;
			w->scale = surv_scale[1] ;
			if( pl->my_stage_num / 24 ) w->pos.y += 10.0f ;
			else w->pos.y -= 10.0f ;
		} else {
			w->pos = dc13_pos00[59 + pl->my_stage_num % 10] ;
			w->scale = surv_scale[0] ;
			w->pos.y -= 13.0f ;
		}
		if( w->type ){
			w->draw_type |= OBJ_FADE ;
			w->pos.z = -8.955f ;
		} else w->pos.z = -8.95f ;
		break ;
	case 2:
		if( -- w->timer0 < 0 ){
			w->timer0 = 30 ;
			w->spd.x = -w->spd.x ;
		} else {
			w->col.r = w->col.r + w->spd.x ;
			w->col.g = w->col.b = w->col.r ;
		}
		break ;
	}
}

/* a face of the ten (rate_y its place), dropped in turn by type; turned over to the ten before
   while Sys's cnt_7 is set */
void dc13_mv04( PLAYER_WORK *w )
{
	static Sint16 drop4_tbl[] = { 32, 16, 0 } ;
	PLAYER_WORK *pl ;
	Sint8 chr ;
	int n ;

	pl = w->ef_w ;
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->pos = dc13_pos00[w->rate_x] ;
		w->spd.y = ( w->pos.y + -13.0f - w->pos.y ) / 60.0f ;
		w->timer0 = 60 ;
		w->timer1 = drop4_tbl[w->type] ;
		w->draw_type |= OBJ_POS | OBJ_FADE ;
		w->col.r = w->col.g = w->col.b = 1.0f ;
		if( w->rate_y < pl->my_stage_num % 10 && w->rate_gx ) w->col.r = w->col.g = w->col.b = 0.6f ;
		w->draw_type |= OBJ_ROT_Y ;
		if( !w->type0 ) w->rot.y = 0.0f ;
		else w->rot.y = 180.0f ;
		if( !w->rate_gx ) break ;
		w->draw_type |= OBJ_UV_SCROLL ;
		if( !Sys->cnt_7 ) chr = surv_list[w->rate_y] ;
		else if( !w->type0 ) chr = surv_old[w->rate_y] ;
		else chr = surv_list[w->rate_y] ;
		n = chr % 16 % 4 ;
		w->scroll_u = n * 0.25f ;
		n = chr % 16 / 4 ;
		w->scroll_v = n * 0.25f ;
		if( !w->type0 ) w->routine_3 = chr / 16 + 6 ;
		else w->routine_3 = chr / 16 + 9 ;
		w->obj_no = w->routine_3 ;
		w->obj = scene_head->obj[w->routine_3] ;
		break ;
	case 1:
		if( -- w->timer1 < 0 ) w->routine_0 ++ ;
		break ;
	case 2:
		w->pos.y += w->spd.y ;
		if( -- w->timer0 <= 0 ) w->routine_0 ++ ;
		break ;
	case 3:
		if( Sys->cnt_7 ){
			w->routine_0 ++ ;
			w->timer0 = 32 ;
			w->timer1 = w->rate_y * 4 ;
			w->spd.y = 180.0f / w->timer0 ;
		} else w->routine_0 = 6 ;
		break ;
	case 4:
		if( -- w->timer1 < 0 ) w->routine_0 ++ ;
		break ;
	case 5:
		w->rot.y += w->spd.y ;
		if( -- w->timer0 > 0 ) break ;
		if( w->rot.y >= 360.0f ) w->rot.y = 0.0f ;
		w->routine_0 ++ ;
		Sys->cnt_7 = 0 ;
		break ;
	case 6:
		break ;
	}
}

/* the face on a card of the end (type its side), of the fighter timer1 beat */
static void dc13_mv08_mdl( PLAYER_WORK *w, PLAYER_WORK *pl )
{
	static Uint8 face_model_tbl[6] = { 35, 36, 77, 79, 78, 80 } ;
	int chr, n ;

	if( !w->rate_x ) return ;
	if( w->timer1 >= 0 ){
		w->in_screen = 1 ;
		if( Sys->battle_type == BATTLE_RATIO ) chr = surv_enemy_tbl[( pl->cpu_tbl_type & 3 ) * 48 + w->timer1 % 48] ;
		else chr = surv_list[w->timer1 % 10] ;
		n = chr % 16 % 4 ;
		w->scroll_u = n * 0.25f ;
		n = chr % 16 / 4 ;
		w->scroll_v = n * 0.25f ;
		w->routine_3 = face_model_tbl[w->type + chr / 16 * 2] ;
		w->obj_no = ( Uint8 )w->routine_3 ;	/* the model read back unsigned */
		w->obj = scene_head->obj[( Uint8 )w->routine_3] ;
	} else w->in_screen = 0 ;
}

/* a card of the end, turned over once for each fighter beaten (type0 3 counts them) */
void dc13_mv08( PLAYER_WORK *w )
{
	static VEC3 card_pos = { 3.5618f, -1.0381f, -9.0f } ;
	PLAYER_WORK *pl ;

	pl = w->ef_w ;
	switch( w->routine_0 ){
	case 0:
		if( !Sys->cnt_3 ) break ;
		if( Sys->battle_type ) Sys->cnt_5 = Sys->cnt_4 ;
		else if( Sys->cnt_4 ){
			w->routine_0 ++ ;
			w->draw_type |= OBJ_POS | OBJ_ROT_Y | OBJ_SCALE ;
			if( !w->type ){
				w->timer1 = 0 ;
				w->rot.y = 180.0f ;
			} else {
				w->timer1 = -1 ;
				w->rot.y = 0.0f ;
			}
			if( w->rate_x ){
				w->draw_type |= OBJ_UV_SCROLL ;
				dc13_mv08_mdl( w, pl ) ;
			}
			w->timer0 = 10 ;
			w->scale.x = w->scale.y = w->scale.z = 1.0f ;
			w->pos = card_pos ;
			break ;
		}
		Sys->cnt_6 = 1 ;
		Push_work( w ) ;
		break ;
	case 1:
		if( -- w->timer0 >= 0 ) break ;
		w->routine_0 ++ ;
		w->timer0 = 8 ;
		w->spd.y = 180.0f / w->timer0 ;
		break ;
	case 2:
		w->rot.y += w->spd.y ;
		if( -- w->timer0 > 0 ) break ;
		if( w->rot.y >= 360.0f ) w->rot.y = 0.0f ;
		if( w->type0 == 3 ) Sys->cnt_5 ++ ;
		if( Sys->cnt_5 >= Sys->cnt_4 - 1 ){
			if( w->type0 == 3 ) Sys->cnt_5 = Sys->cnt_4 ;
			w->routine_0 ++ ;
			w->timer0 = 16 ;
			w->spd.x = -0.0625f ;
			break ;
		}
		w->routine_0 = w->timer0 = 1 ;
		if( !w->rate_x ) break ;
		if( w->rot.y < 180.0f ) break ;
		w->timer1 += 2 ;
		dc13_mv08_mdl( w, pl ) ;
		break ;
	case 3:
		w->scale.x += w->spd.x ;
		w->scale.y += w->spd.x ;
		if( -- w->timer0 <= 0 ){
			Sys->cnt_6 = 1 ;
			Push_work( w ) ;
		}
		break ;
	}
}

/* a digit of the count of fighters beaten (type which), slid down once the cards are done */
void dc13_mv09( PLAYER_WORK *w )
{
	static Float cnt_z_tbl[6] = { -9.02f, -9.02f, -9.02f, -9.02f, -9.02f, -9.08f } ;
	int n ;

	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->draw_type |= OBJ_POS ;
		if( w->type == 1 ) w->pos.x = -1.868f ;
		if( w->type == 2 ) w->pos.x = -3.736f ;
		w->pos.z = cnt_z_tbl[w->type] ;
		w->timer0 = 20 ;
		w->spd.y = ( w->pos.y + -3.5f - w->pos.y ) / 20.0f ;
		break ;
	case 1:
		if( !Sys->cnt_6 ) break ;
		w->routine_0 ++ ;
	case 2:
		w->pos.y += w->spd.y ;
		if( -- w->timer0 <= 0 ) w->routine_0 ++ ;
		break ;
	case 3:
		break ;
	}
	switch( w->type ){
	case 0:
		n = Sys->cnt_5 % 10 ;
		w->obj_no = n + 41 ;
		w->obj = scene_head->obj[( Sint16 )( n + 41 )] ;	/* the index is the short value stored */
		break ;
	case 1:
		if( Sys->cnt_5 < 10 ) w->in_screen = 0 ;
		else w->in_screen = 1 ;
		n = Sys->cnt_5 % 100 / 10 ;
		w->obj_no = n + 41 ;
		w->obj = scene_head->obj[( Sint16 )( n + 41 )] ;	/* the index is the short value stored */
		break ;
	case 2:
		if( Sys->cnt_5 < 100 ) w->in_screen = 0 ;
		else w->in_screen = 1 ;
		n = Sys->cnt_5 / 100 ;
		w->obj_no = n + 41 ;
		w->obj = scene_head->obj[( Sint16 )( n + 41 )] ;	/* the index is the short value stored */
		break ;
	case 4:
		if( Sys->cnt_5 < 2 ) w->in_screen = 0 ;
		else w->in_screen = 1 ;
		break ;
	}
}

/* a bar slid in from above or below (type) once the count is down, when survival gave a prize */
void dc13_mv0a( PLAYER_WORK *w )
{
	PLAYER_WORK *pl ;

	pl = w->ef_w ;
	if( !Sys->battle_type && !Sys->next_ending || Sys->battle_type && pl->surv_win_cnt <= 99 ){
		Push_work( w ) ;
		return ;
	}
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 0 ;
		w->draw_type |= OBJ_POS ;
		w->timer0 = 10 ;
		w->pos.y = ( w->type ) ? -8.0f : 8.0f ;
		w->pos.z = -8.85f ;
		w->spd.y = -8.0f / w->timer0 ;
		if( w->type ) w->spd.y = -w->spd.y ;
		break ;
	case 1:
		if( Sys->cnt_6 != 2 ) break ;
		w->in_screen = 1 ;
		w->pos.y += w->spd.y ;
		if( -- w->timer0 <= 0 ) w->routine_0 ++ ;
		break ;
	case 2:
		break ;
	}
}

/* the prize's message (type 0) and its frame (1): shown, then flashing through colours */
void dc13_mv0b( PLAYER_WORK *w )
{
	static SURV_COL flash_col_tbl[6] = {
		{ 1.0f, 1.0f, 0.5f }, { 1.0f, 0.2f, 0.0f }, { 1.0f, 1.0f, 0.5f },
		{ 0.0f, 0.7f, 1.0f }, { 1.0f, 1.0f, 0.5f }, { 0.2f, 0.85f, 0.2f },
	} ;
	static SURV_COL frame_col_tbl[2] = { { 1.0f, 1.0f, 1.0f }, { 0.0f, 0.0f, 0.0f } } ;
	PLAYER_WORK *pl ;

	pl = w->ef_w ;
	if( !Sys->battle_type && !Sys->next_ending || Sys->battle_type && pl->surv_win_cnt <= 99 ){
		Push_work( w ) ;
		return ;
	}
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 0 ;
		w->draw_type |= OBJ_POS | OBJ_SCALE ;
		w->draw_type |= OBJ_FADE ;
		w->col.r = w->col.g = w->col.b = 1.0f ;
		w->dir = 0 ;
		w->timer0 = 32 ;
		w->timer1 = ( w->type ) ? 52 : 20 ;
		w->pos.z = ( !w->type ) ? 0.0f : -8.79f ;
		w->spd.z = -8.8f / w->timer0 ;
		w->acc.z = -1.0f / w->timer0 ;
		w->scale.x = w->scale.y = w->scale.z = 1.0f ;
		break ;
	case 1:
		if( Sys->cnt_6 != 2 ) break ;
		if( -- w->timer1 > 0 ) break ;
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		break ;
	case 2:
		if( !w->type ) w->pos.z += w->spd.z ;
		else if( w->type == 1 ) w->scale.z += w->acc.z ;
		if( -- w->timer0 > 0 ) break ;
		w->routine_0 ++ ;
		if( w->type == 1 ) Push_work( w ) ;
		break ;
	case 3:
		if( !w->type ){
			w->timer0 = 20 ;
			w->spd.x = ( flash_col_tbl[w->dir].r - w->col.r ) / w->timer0 ;
			w->spd.y = ( flash_col_tbl[w->dir].g - w->col.g ) / w->timer0 ;
			w->spd.z = ( flash_col_tbl[w->dir].b - w->col.b ) / w->timer0 ;
		} else {
			w->timer0 = 20 ;
			w->acc.x = ( frame_col_tbl[w->dir & 1].r - w->col.r ) / w->timer0 ;
			w->acc.y = ( frame_col_tbl[w->dir & 1].g - w->col.g ) / w->timer0 ;
			w->acc.z = ( frame_col_tbl[w->dir & 1].b - w->col.b ) / w->timer0 ;
		}
		w->routine_0 ++ ;
	case 4:
		if( !w->type ){
			w->col.r += w->spd.x ;
			w->col.g += w->spd.y ;
			w->col.b += w->spd.z ;
		} else {
			w->col.r += w->acc.x ;
			w->col.g += w->acc.y ;
			w->col.b += w->acc.z ;
		}
		if( -- w->timer0 > 0 ) break ;
		w->routine_0 = 3 ;
		w->dir = ( w->dir + 1 ) % 6 ;
		break ;
	}
}

/* a work placed at dc13_pos00[rate_x] */
void dc13_mv0c( PLAYER_WORK *w )
{
	if( w->routine_0 == 0 ){
		w->routine_0 ++ ;
		w->draw_type |= OBJ_POS ;
		w->pos = dc13_pos00[w->rate_x] ;
	}
}

/* the screen darkened behind the prize */
void dc13_mv0d( PLAYER_WORK *w )
{
	if( w->routine_0 == 0 ){
		w->in_screen = 0 ;
		if( req_flag ){
			w->routine_0 ++ ;
			w->in_screen = 1 ;
			w->draw_type = OBJ_POS | OBJ_TRNSL | OBJ_FADE | OBJ_BOX_R ;
			w->pos.z = -8.9f ;
			w->col.a = 0.5f ;
			w->col.r = 0.0f ;
			w->col.g = 0.0f ;
			w->col.b = 0.0f ;
		}
	}
}

#ifdef HOST_PORT
/* ---------------------------------------------------------------- */
/*  Groove Survival's draft: after each fight won, three cards are   */
/*  offered (the engine is port/sys/groove_run.c). The screen is     */
/*  drawn on the select's backdrop, in the game's own font.          */
/* ---------------------------------------------------------------- */
#include "groove_run.h"
#include "font.h"
#include "key.h"

extern void win_box_disp( NLVERTEX01 *vt ) ;	/* a box from corner vt[0] to vt[1], in vt[0]'s colour */
extern void font_scale_set( Float s ) ;
extern unsigned long strlen( const char *s ) ;
extern int shot_ok_ck( void ) ;
extern int shot_ng_ck( void ) ;
extern Uint16 op_swdata( void ) ;
extern void cs_snd_cur( int side ) ;
extern void cs_snd_ok( int side ) ;
extern void menu_se_ng( int side ) ;
extern void cs_snd_can( int side ) ;
extern unsigned long long host_clock_us( void ) ;
extern void host_log( const char *fmt, ... ) ;

void groove_run_begin( void ) ;
void groove_run_end( void ) ;
int groove_draft_main( void ) ;

Sint8 gd_run ;		/* a Groove Survival run goes: the menu's decide set it */
Sint8 gd_pending ;	/* a fight was won, and its draft is still to show */
static Sint8 gd_state ;	/* 0 none, 1 fading in, 2 choosing, 3 fading out */
static GR_OFFER gd_offer ;
static GR_CONTEXT gd_ctx ;
static Sint8 gd_cur ;	/* the card the cursor is on */
#define SNAKE_FRAMES ( 3 * 60 )	/* a snake draft's turn */
#define PICK_FRAMES ( 30 * 60 )	/* a pick between fights, rerolls and all */
static Sint16 gd_clock ;	/* frames left to choose: then the card under the cursor is taken */
static Sint16 gd_wait ;	/* frames before the cursor moves again */
static Sint16 gd_msg ;	/* frames the "not enough GP" line has left */
static Sint8 gd_picked ;	/* the card taken, -1 for none (a skip) */
Sint16 gd_wins ;	/* the matches the run has won: s_play.c counts them */

/* the person's side */
static PLAYER_WORK *gd_player( void )
{
	return Sys->entry_flag == 1 ? &player_work[0] : &player_work[1] ;
}

/* a run begins: the cards are empty, and a seed of the clock's */
void groove_run_begin( void )
{
	gd_run = 1 ;
	gd_wins = 0 ;
	gd_pending = 0 ;
	gd_state = 0 ;
	gr_run_start( host_seed_salt ^ ( Uint32 )Sys->game_timer * 2654435761u, -1, 0 ) ;
}

/* a Groove Survival run, if one went, ends (at the mode menu, so no card reaches another mode) */
void groove_run_end( void )
{
	if( gd_run ) gr_run_end() ;
	gd_run = 0 ;
	gd_pending = 0 ;
	gd_state = 0 ;
}

/* a ratio run's front member for the next match: the one who fought goes on (team_no, where the team's order has them), or the first
   still in if that one has fallen; -1 for none */
static int gd_front_slot( PLAYER_WORK *pl )
{
	int i, s ;

	s = pl->team_no >= 0 && pl->team_no < 3 ? pl->team_order[pl->team_no] : -1 ;
	if( s >= 0 && s < 3 && !surv_fallen( pl, s ) ) return s ;
	for( i = 0 ; i < 3 ; i ++ ){
		s = pl->team_order[i] ;
		if( s >= 0 && s < 3 && !surv_fallen( pl, s ) ) return s ;
	}
	return -1 ;
}

/* the offer's context, from the person's fighter and, in a ratio run, its team */
extern int ex_bank_filled( int k ) ;	/* groove_edit.c */
extern void ex_bank_take( int side, int k ) ;
extern Sint8 ex_pick[2] ;	/* sel_side.c */

/* a groove card: the side's groove from the next fight on, the meter it had kept emptied */
static void gd_groove( PLAYER_WORK *pl, int n )
{
	if( n < 6 ) pl->groove = n ;
	else {
		ex_bank_take( pl->pl_id, n - 6 ) ;
		ex_pick[pl->pl_id] = n - 6 ;
		pl->groove = 6 + pl->pl_id ;
	}
#ifdef CVS2_REV2
	pl->snk_groove = player_face_type_check( pl->pl_id, pl->groove ) ;
#else
	pl->snk_groove = player_face_type_check( pl->groove ) ;
#endif
	pl->keep_sp_gauge = 0 ;
}

extern int groove_mix_active( PLAYER_WORK *w ) ;

extern Sint8 mix_gr[2][3] ;
extern unsigned ex_bank_bits( int k, int *gauge ) ;	/* groove_edit.c */

/* the run's place for a fighter's cards: a ratio team's by the slot it began in, another team's by its slot */
int gd_fighter_slot( PLAYER_WORK *w )
{
	int s = w->team_no >= 0 && w->team_no < 3 ? w->team_order[w->team_no] : 0 ;

	if( s < 0 || s > 2 ) return 0 ;
	return surv_team ? surv_orig[s] : s ;
}

/* a remixed team's members, for a card that goes to one of them */
static struct {
	Sint8 type ;	/* the character */
	Sint8 slot ;	/* its slot in the team now, -1 fallen */
	Sint8 key ;		/* its cards' place */
	Sint8 ok ;		/* the card would change something */
	Sint8 groove, gauge ;	/* as it is now */
	Uint16 has ;
} gd_f[3] ;
static Sint8 gd_fn, gd_fcur ;

/* a card for one member only, when the team is remixed */
static int gd_single( const GR_CARD *c )
{
	PLAYER_WORK *pl = gd_player() ;

	return groove_mix_active( pl ) && ( surv_team || pl->team_cnt > 1 )
		&& ( c->kind == GRK_SYSTEM || c->kind == GRK_SUB || c->kind == GRK_GAUGE || c->kind == GRK_GROOVE ) ;
}

/* the context as member n of gd_f has it, and its cards chosen */
static GR_CONTEXT gd_member( int n )
{
	static const Uint16 bits[6] = { 0x5540, 0x8540, 0x6041, 0x6680, 0xad80, 0xa082 } ;	/* pl_ism_set's, the six */
	GR_CONTEXT c = gd_ctx ;
	int side = gd_player()->pl_id, g, gauge ;
	unsigned own ;

	g = gd_f[n].slot >= 0 ? mix_gr[side][gd_f[n].slot] : 0 ;
	if( g < 6 ){
		own = bits[g] ;
		gauge = g ;
	} else own = ex_bank_bits( g - 6, &gauge ) ;
	if( gd_f[n].type == PL_MORRIGAN ) own |= 4 ;
	c.owned = own ;
	c.gauge_type = gauge ;
	c.groove = g ;
	gr_fighter( gd_f[n].key ) ;
	return c ;
}

static void gd_members( const GR_CARD *card )
{
	PLAYER_WORK *pl = gd_player() ;
	int k, s, n = surv_team ? 3 : pl->team_cnt ;
	GR_CONTEXT c ;

	gd_fn = 0 ;
	for( k = 0 ; k < n && k < 3 ; k ++ ){
		if( surv_team ){
			if( surv_lost & ( 1 << k ) ){
				gd_f[gd_fn].type = surv_gone_type[k] ;
				gd_f[gd_fn].slot = -1 ;
			} else {
				for( s = 0 ; s < 3 ; s ++ ) if( pl->team_pl_type[s] >= 0 && surv_orig[s] == k ) break ;
				if( s == 3 ) continue ;
				gd_f[gd_fn].type = pl->team_pl_type[s] ;
				gd_f[gd_fn].slot = s ;
			}
		} else {
			gd_f[gd_fn].type = pl->team_pl_type[k] ;
			gd_f[gd_fn].slot = k ;
		}
		gd_f[gd_fn].key = k ;
		gd_fn ++ ;
	}
	for( k = 0 ; k < gd_fn ; k ++ ){
		c = gd_member( k ) ;
		gd_f[k].ok = gd_f[k].slot >= 0 && gr_effective( card, &c ) ;
		gd_f[k].groove = c.groove ;
		gd_f[k].gauge = gr_gauge() >= 0 ? gr_gauge() : c.gauge_type ;
		gd_f[k].has = gr_abilities_with( c.owned ) ;
	}
	gr_fighter( 0 ) ;
}

/* whether a card of the offer can be taken */
static int gd_ok( const GR_CARD *c )
{
	int k ;

	if( !gd_single( c ) ) return gr_effective( c, &gd_ctx ) ;
	gd_members( c ) ;
	for( k = 0 ; k < gd_fn ; k ++ ) if( gd_f[k].ok ) return 1 ;
	return 0 ;
}

static void gd_context_set( void )
{
	PLAYER_WORK *pl = gd_player() ;
	int i, s, slot ;

	gd_ctx.mode = surv_team ? GRM_RATIO : Sys->cs_mode_flag == HOME_SURVIVAL && Sys->battle_type ? GRM_ENDLESS : GRM_ALL ;
	/* the arcade's matches each start at full vitality, and its single match heals nothing between rounds either */
	gd_ctx.no_front_heal = Sys->cs_mode_flag == HOME_ARCADE ;
	gd_ctx.no_round_heal = Sys->cs_mode_flag == HOME_ARCADE && Sys->battle_type == BATTLE_SINGLE ;
	gd_ctx.gauge_type = gr_gauge() >= 0 ? gr_gauge() : gr_seen_gauge() ;	/* the held one, the card's or the groove's */
	slot = surv_team ? gd_front_slot( pl ) : -1 ;
	gd_ctx.vit_max = gr_seen_vit( slot ) > 0 ? gr_seen_vit( slot ) : pl->damage_max ;	/* the fight's, as the fighter is cleared by now */
	gd_ctx.guard_max = gr_seen_guard( slot ) > 0 ? gr_seen_guard( slot ) : pl->guard_max ;
	gd_ctx.fallen = 0 ;
	gd_ctx.front_hurt = 0 ;
	gd_ctx.abilities = 1 ;
	/* the grooves a card may change to: the six, and the EX grooves saved with something in them */
	gd_ctx.grooves = 0x3f ;
	if( Sys->edit_groove_flag ) for( i = 0 ; i < 8 ; i ++ ) if( ex_bank_filled( i ) ) gd_ctx.grooves |= 1u << ( 6 + i ) ;
	gd_ctx.groove = pl->groove < 6 ? pl->groove : 6 + ex_pick[pl->pl_id] ;
	gd_ctx.owned = gr_seen_owned() ;
	gd_ctx.ability_due = gd_wins > 0 && gd_wins % 5 == 0 ;	/* one is sure after every 5th fight won */
	if( surv_team ){
		for( i = 0 ; i < 3 ; i ++ ) if( surv_lost & ( 1 << i ) ) gd_ctx.fallen ++ ;
		s = gd_front_slot( pl ) ;
		if( s >= 0 ) gd_ctx.front_hurt = surv_hp[s] < 1000 ;
	} else if( Sys->cs_mode_flag == HOME_SURVIVAL ) gd_ctx.front_hurt = pl->keep_damage_new < gd_ctx.vit_max ;	/* the fighter's own maximum is cleared by now */
	host_log( "groove draft: %s, vitality %d of %d, carried %d, front slot %d, surv_hp %d %d %d, front_hurt %d, fallen %d",
		surv_team ? "ratio" : "single", pl->damage_new, pl->damage_max, pl->keep_damage_new, surv_team ? gd_front_slot( pl ) : -1,
		surv_hp[0], surv_hp[1], surv_hp[2], gd_ctx.front_hurt, gd_ctx.fallen ) ;
}

/* a ratio run's fallen return, everyone at full vitality: those already taken out of the team come back last */
static void gd_revive( PLAYER_WORK *pl )
{
	int o, s, k, present ;

	for( o = 0 ; o < 3 ; o ++ ){
		if( !( surv_lost & ( 1 << o ) ) ) continue;
		for( s = 0, present = 0 ; s < 3 ; s ++ ) if( pl->team_pl_type[s] >= 0 && surv_orig[s] == o ) present = 1 ;
		if( present ) continue ;
		k = pl->team_cnt ;
		if( k >= 3 ) break ;
		pl->team_pl_type[k] = surv_gone_type[o] ;
		pl->team_color[k] = surv_gone_color[o] ;
		pl->team_ratio[k] = surv_gone_ratio[o] ;
		mix_gr[pl->pl_id][k] = surv_gone_gr[o] ;
		pl->team_order[k] = k ;
		surv_orig[k] = o ;
		pl->team_cnt ++ ;
	}
	surv_lost = 0 ;
	for( o = 0 ; o < 3 ; o ++ ) surv_hp[o] = 1000 ;
}

/* the front member is at full vitality */
static void gd_heal_front( PLAYER_WORK *pl )
{
	int s ;

	if( !surv_team ){
		pl->keep_damage_new = gd_ctx.vit_max ;
		return ;
	}
	s = gd_front_slot( pl ) ;
	if( s >= 0 ) surv_hp[s] = 1000 ;
}

/* a card taken: the engine counts it; what it does to the team is done here */
static void gd_take( const GR_CARD *c )
{
	PLAYER_WORK *pl = gd_player() ;

	if( gd_single( c ) ){	/* to the member chosen */
		GR_CONTEXT one ;
		int s ;

		gd_members( c ) ;
		if( gd_fcur < 0 || gd_fcur >= gd_fn || !gd_f[gd_fcur].ok ) return ;
		s = gd_f[gd_fcur].slot ;
		one = gd_member( gd_fcur ) ;
		gr_target( gd_f[gd_fcur].key ) ;
		if( gr_pick( c, &one ) && c->kind == GRK_GROOVE ) mix_gr[pl->pl_id][s] = c->a ;
		gr_target( -1 ) ;
		gr_fighter( 0 ) ;
		return ;
	}
	if( gr_pick( c, &gd_ctx ) && gr_card_pay( c ) ) gd_player()->gp_point += gr_card_pay( c ) ;
	if( c->kind == GRK_GROOVE ) gd_groove( pl, c->a ) ;
	else if( c->kind == GRK_REVIVE ) gd_revive( pl ) ;
	else if( c->kind == GRK_HEAL_FRONT ) gd_heal_front( pl ) ;
}

/* the first card that can be taken, a penalty only when there is nothing else, or 0 */
static Sint8 gd_first( void )
{
	Sint8 i ;

	for( i = 0 ; i < GR_OFFER_SIZE ; i ++ ) if( gd_offer.card[i].kind != GRK_PENALTY && gd_ok( &gd_offer.card[i] ) ) return i ;
	for( i = 0 ; i < GR_OFFER_SIZE ; i ++ ) if( gd_ok( &gd_offer.card[i] ) ) return i ;
	return 0 ;
}

/* The ranking screen's letters (its first texture: '!' to 'Z', white with a black shadow, nine to a row), for text in the
   game's own style. Each glyph's box in the texture: left, right, top, bottom; a capital is 21 high */
#define LETTER_SLOT	3040
#define LETTER_CAP	21.0f
extern void host_scene_sprites( int scene, int slot, int count ) ;
extern void host_scene_sprite( int scene, int texture, int slot ) ;
static const Uint8 letter_tbl['Z' - '!' + 1][4] = {
	{ 9, 19, 3, 25 }, { 34, 44, 4, 13 }, { 60, 81, 5, 25 }, { 91, 108, 3, 26 }, { 118, 137, 5, 26 }, { 146, 163, 4, 25 },
	{ 174, 179, 4, 13 }, { 205, 215, 2, 27 }, { 233, 244, 2, 27 }, { 4, 14, 33, 44 }, { 34, 51, 34, 51 }, { 62, 68, 45, 53 },
	{ 91, 106, 40, 45 }, { 119, 125, 46, 52 }, { 147, 162, 32, 53 }, { 174, 191, 32, 53 }, { 205, 216, 32, 53 }, { 230, 248, 32, 53 },
	{ 6, 23, 60, 81 }, { 34, 51, 60, 81 }, { 62, 80, 60, 81 }, { 90, 107, 59, 81 }, { 119, 135, 60, 81 }, { 147, 164, 60, 81 },
	{ 174, 191, 60, 81 }, { 207, 214, 67, 80 }, { 234, 242, 67, 82 }, { 5, 23, 91, 107 }, { 33, 51, 94, 104 }, { 62, 80, 91, 107 },
	{ 92, 107, 87, 110 }, { 116, 138, 89, 108 }, { 146, 162, 88, 109 }, { 174, 192, 88, 109 }, { 203, 220, 88, 109 }, { 229, 247, 88, 109 },
	{ 4, 23, 116, 137 }, { 34, 53, 116, 137 }, { 62, 79, 116, 137 }, { 89, 109, 116, 137 }, { 121, 133, 116, 137 }, { 148, 161, 116, 137 },
	{ 174, 193, 116, 137 }, { 203, 219, 116, 137 }, { 227, 251, 116, 137 }, { 4, 25, 144, 165 }, { 35, 51, 144, 165 }, { 62, 81, 144, 165 },
	{ 90, 107, 144, 167 }, { 118, 136, 144, 165 }, { 147, 164, 144, 165 }, { 174, 192, 144, 165 }, { 202, 220, 144, 165 }, { 231, 247, 144, 165 },
	{ 4, 27, 172, 193 }, { 33, 52, 172, 193 }, { 65, 81, 172, 193 }, { 89, 108, 172, 193 },
} ;

/* and the same characters in the home menu's tile style, built from the menu's words and these (port/nl/nl_tex.c) */
#define MENU_LETTER_SLOT	3042
#define OUTLINE_LETTER_SLOT	3044	/* the same letters, white with a black border */
extern int nl_menu_font( int dst, int light, int rank, const Uint8 ( *rank_box )[4], Uint8 ( *box )[4] ) ;
extern int nl_menu_font_scale( void ) ;	/* how much larger the texture is than its boxes */
static Uint8 menu_letter_tbl['Z' - '!' + 1][4] ;
static Sint8 menu_letters ;	/* built */

/* the staff credits' letters (white with a black outline), with lower case; the same kind of table, to 'z' */
#define CREDIT_SLOT	3043
#define CREDIT_TEXTURE	14	/* the credits scene's */
static const Uint8 credit_tbl['z' - '!' + 1][4] = {
	{ 149, 160, 197, 218 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 5, 23, 226, 247 },
	{ 66, 73, 198, 208 }, { 204, 217, 196, 221 }, { 232, 245, 196, 221 }, { 0, 0, 0, 0 }, { 117, 135, 227, 245 }, { 38, 46, 210, 219 },
	{ 88, 109, 232, 239 }, { 10, 18, 210, 217 }, { 34, 50, 225, 248 }, { 201, 219, 142, 163 }, { 232, 244, 142, 163 }, { 4, 23, 170, 191 },
	{ 32, 51, 170, 191 }, { 60, 78, 170, 191 }, { 89, 108, 170, 191 }, { 116, 135, 170, 191 }, { 145, 162, 170, 191 }, { 172, 191, 170, 191 },
	{ 200, 218, 170, 191 }, { 93, 103, 202, 216 }, { 121, 130, 202, 218 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
	{ 174, 190, 197, 218 }, { 170, 199, 225, 247 }, { 4, 22, 2, 23 }, { 32, 51, 2, 23 }, { 60, 78, 2, 23 }, { 88, 107, 2, 23 },
	{ 116, 136, 2, 23 }, { 144, 163, 2, 23 }, { 173, 191, 2, 23 }, { 199, 220, 2, 23 }, { 231, 244, 2, 23 }, { 5, 19, 30, 51 },
	{ 31, 51, 30, 51 }, { 61, 78, 30, 51 }, { 85, 110, 30, 51 }, { 115, 136, 30, 51 }, { 145, 163, 30, 51 }, { 172, 191, 30, 51 },
	{ 201, 219, 30, 53 }, { 228, 247, 30, 51 }, { 5, 23, 58, 79 }, { 32, 51, 58, 79 }, { 60, 79, 58, 79 }, { 89, 107, 58, 79 },
	{ 115, 138, 58, 79 }, { 144, 163, 58, 79 }, { 173, 190, 58, 79 }, { 200, 219, 58, 79 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
	{ 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 60, 81, 238, 245 }, { 0, 0, 0, 0 }, { 230, 246, 62, 79 }, { 6, 22, 86, 107 },
	{ 34, 50, 90, 107 }, { 61, 78, 86, 107 }, { 90, 106, 90, 107 }, { 119, 133, 86, 107 }, { 145, 163, 90, 111 }, { 173, 190, 86, 107 },
	{ 204, 216, 86, 107 }, { 231, 244, 86, 111 }, { 5, 22, 114, 135 }, { 36, 48, 114, 135 }, { 57, 81, 118, 135 }, { 89, 106, 118, 135 },
	{ 118, 133, 118, 135 }, { 144, 163, 118, 139 }, { 173, 190, 118, 139 }, { 202, 216, 119, 135 }, { 230, 246, 118, 135 }, { 8, 19, 143, 163 },
	{ 34, 50, 147, 163 }, { 62, 78, 147, 163 }, { 87, 108, 147, 163 }, { 117, 135, 147, 163 }, { 145, 162, 147, 167 }, { 173, 190, 147, 163 },
} ;

void host_font_load( void )
{
	host_scene_sprite( SCENE_CREDIT, CREDIT_TEXTURE, CREDIT_SLOT ) ;
	host_scene_sprites( SCENE_RANKING, LETTER_SLOT, 1 ) ;
	menu_letters = nl_menu_font( MENU_LETTER_SLOT, OUTLINE_LETTER_SLOT, LETTER_SLOT, letter_tbl, menu_letter_tbl ) ;
}

/* a line in the menu's style, from its left x and its capitals' top y; height is the capitals' black body (11 in the
   texture), argb 0 for white, else the outline's colour. Returns the line's width; z 0 to only measure */
static Float slab_text( Sint32 slot, Float x, Float y, Float z, const char *str, Float height, Uint32 argb )
{
	Float k = height / 11.0f, at = x ;
	NLsprarg spr ;
	const Uint8 *g ;
	char ch ;

	if( !menu_letters ) return 0.0f ;
	memset( &spr, 0, sizeof spr ) ;
	spr.sprno = slot ;
	spr.z = z ;
	spr.trnsl = 1.0f ;
	spr.listType = -1 ;
	spr.attr = NLSPR_DISP_LT | NLSPR_BILINEAR | ( argb ? 0x20000 : 0 ) ;
	spr.base_color = ( Sint32 )argb ;
	for( ; *str ; str ++ ){
		ch = *str >= 'a' && *str <= 'z' ? *str - ( 'a' - 'A' ) : *str ;
		if( ch < '!' || ch > 'Z' || menu_letter_tbl[ch - '!'][1] == 0 ){
			at += 6.0f * k ;
			continue ;
		}
		g = menu_letter_tbl[ch - '!'] ;
		if( z != 0.0f ){
			spr.u0 = g[0] / 256.0f ;
			spr.u1 = g[1] / 256.0f ;
			spr.v0 = g[2] / 128.0f ;
			spr.v1 = g[3] / 128.0f ;
			spr.zm_x = k * ( g[1] - g[0] ) / ( 256.0f * nl_menu_font_scale() ) ;
			spr.zm_y = k * ( g[3] - g[2] ) / ( 128.0f * nl_menu_font_scale() ) ;
			spr.x = at - 2.0f * k ;
			spr.y = y - 3.0f * k ;
			nlSprPut( &spr ) ;
		}
		at += ( g[1] - g[0] - 4 + 2 ) * k ;
	}
	return at - x ;
}

Float host_menu_font_text( Float x, Float y, Float z, const char *str, Float height, Uint32 argb )
{
	return slab_text( MENU_LETTER_SLOT, x, y, z, str, height, argb ) ;
}

/* the ranking's letters with a black border all round: from the left x and the capitals' top y, height the capitals'
   pixels, argb 0 for white, else their colour. Returns the width; z 0 to only measure */
Float host_outline_text( Float x, Float y, Float z, const char *str, Float height, Uint32 argb )
{
	return slab_text( OUTLINE_LETTER_SLOT, x, y, z, str, height * 11.0f / 13.0f, argb ) ;	/* slab_text counts a capital as 11 of its 13 */
}

/* a glyph, or NULL for a space and what the texture hasn't (lower case is drawn as capitals) */
static const Uint8 *letter( char ch )
{
	if( ch >= 'a' && ch <= 'z' ) ch -= 'a' - 'A' ;
	return ch >= '!' && ch <= 'Z' ? letter_tbl[ch - '!'] : NULL ;
}

/* the width of a line with capitals height pixels high */
Float host_font_width( const char *str, Float height )
{
	Float w = 0.0f ;
	const Uint8 *g ;

	for( ; *str ; str ++ ) w += ( g = letter( *str ) ) != NULL ? g[1] - g[0] : 10 ;
	return w * height / LETTER_CAP ;
}

/* a line of a grid font from its left x and its capitals' top y; argb 0 for white, else the letters' colour (the shadow
   or outline stays black). The rows are 28 apart, their capitals' tops cap down each. Returns the width; z 0 only
   measures */
static Float grid_text( int slot, const Uint8 ( *tbl )[4], char last, int cap, Float x, Float y, Float z, const char *str,
	Float height, Uint32 argb )
{
	Float k = height / LETTER_CAP, at = x ;
	NLsprarg spr ;
	const Uint8 *g ;
	char ch ;

	memset( &spr, 0, sizeof spr ) ;
	spr.sprno = slot ;
	spr.z = z ;
	spr.trnsl = 1.0f ;
	spr.listType = -1 ;
	spr.attr = NLSPR_DISP_LT | NLSPR_BILINEAR | ( argb ? 0x20000 : 0 ) ;
	spr.base_color = ( Sint32 )argb ;
	for( ; *str ; str ++ ){
		ch = *str ;
		if( ch > last && ch >= 'a' && ch <= 'z' ) ch -= 'a' - 'A' ;
		g = ch >= '!' && ch <= last ? tbl[ch - '!'] : NULL ;
		if( g == NULL || g[1] == 0 ){
			at += 10.0f * k ;
			continue ;
		}
		if( z != 0.0f ){
			spr.u0 = g[0] / 256.0f ;
			spr.u1 = g[1] / 256.0f ;
			spr.v0 = g[2] / 256.0f ;
			spr.v1 = g[3] / 256.0f ;
			spr.zm_x = k * ( g[1] - g[0] ) / 256.0f ;
			spr.zm_y = k * ( g[3] - g[2] ) / 256.0f ;
			spr.x = at ;
			spr.y = y + k * ( g[2] - ( g[2] / 28 * 28 + cap ) ) ;
			nlSprPut( &spr ) ;
		}
		at += k * ( g[1] - g[0] ) ;
	}
	return at - x ;
}

/* the ranking's letters */
void host_font_text( Float x, Float y, Float z, const char *str, Float height, Uint32 argb )
{
	grid_text( LETTER_SLOT, letter_tbl, 'Z', 4, x, y, z, str, height, argb ) ;
}

/* the credits'; returns the width, z 0 only measuring */
Float host_credit_font_text( Float x, Float y, Float z, const char *str, Float height, Uint32 argb )
{
	return grid_text( CREDIT_SLOT, credit_tbl, 'z', 2, x, y, z, str, height, argb ) ;
}

#include "../../ports/port/include/cvs_fonts.h"

/* a centred line with a black edge, white unless argb tints it, made smaller where it would be wider than most */
extern int joy_ok_ck_each( Sint8 id ) ;
extern void host_style_load( int style ) ;	/* home_menu.c */
extern float host_style_text( int style, float x, float y, float z, const char *str, float height, unsigned argb ) ;
extern float host_style_width( int style, const char *str, float height ) ;
static Float gd_lift ;	/* how far the card being drawn stands in front of the others */
static void gd_text( int style, Float cx, Float y, const char *s, Float height, Float most, Uint32 argb )
{
	static const Sint8 round[8][2] = { { -1, -1 }, { 0, -1 }, { 1, -1 }, { -1, 0 }, { 1, 0 }, { -1, 1 }, { 0, 1 }, { 1, 1 } } ;
	Float w = host_style_width( style, s, height ), h = height, edge, x ;
	int i ;

	if( w > most ){
		h = height * most / w ;
		y += ( height - h ) / 2.0f ;
		w = most ;
	}
	x = cx - w / 2.0f ;
	edge = h > 26.0f ? 2.0f : 1.5f ;
	for( i = 0 ; i < 8 ; i ++ )
		host_style_text( style, x + round[i][0] * edge, y + round[i][1] * edge, 3.01f - gd_lift, s, h, 0xff000000u ) ;
	host_style_text( style, x, y, 3.0f - gd_lift, s, h, argb ? argb : 0xffffffffu ) ;
}

/* the text lines in the option screens' letters */
static void gd_line( Float cx, Float y, const char *s, Float height, Float most, Uint32 argb )
{
	gd_text( CVS_FONT_OPTION, cx, y, s, height, most, argb ) ;
}

/* a card's title, centred, in the ranking's letters (their black edge is their own) */
static void gd_title( Float cx, Float y, const char *s, Float height, Float most, Uint32 argb )
{
	Float w = host_font_width( s, height ), h = height ;

	if( w > most ){
		h = height * most / w ;
		y += ( height - h ) / 2.0f ;
		w = most ;
	}
	host_font_text( cx - w / 2.0f, y, 3.0f - gd_lift, s, h, argb ) ;
}

/* a box of one colour (ARGB) */
static void gd_box( Float x0, Float y0, Float x1, Float y1, Float z, Uint32 col )
{
	NLVERTEX01 vt[2] ;

	vt[0].x = x0 ;
	vt[0].y = y0 ;
	vt[1].x = x1 ;
	vt[1].y = y1 ;
	vt[0].z = vt[1].z = z - gd_lift ;
	vt[0].col = vt[1].col = col ;
	win_box_disp( vt ) ;
}

/* a plain box, for the other files */
void host_box( Float x0, Float y0, Float x1, Float y1, Float z, Uint32 col )
{
	gd_box( x0, y0, x1, y1, z, col ) ;
}

/* ---- the mode setup screen (home_menu.c runs it) ---- */
/* the slanted white lettering with its black edge (surv.c), from the left x or centred on cx */
static void setup_word( Float x, Float y, const char *s, Float height, Uint32 argb )
{
	host_font_text( x, y, 1.2f, s, height, argb ) ;
}

static void setup_text( Float cx, Float y, const char *s, Float height, Uint32 argb )
{
	setup_word( cx - host_font_width( s, height ) / 2.0f, y, s, height, argb ) ;
}

/* a team run's ranking table named, on the ranking pages, which have no art for them */
void host_rank_caption( int table, Float y )
{
	static const char *const team[4] = { "RATIO", "RATIO TAG", "3 ON 3", "3 ON 3 TAG" } ;
	char buf[40] ;

	sprintf( buf, "%s  %s", team[table & 3], table < 4 ? "ENDLESS" : "ALL" ) ;
	host_font_load() ;
	setup_text( 320.0f, y, buf, 20.0f, 0xffffc800u ) ;
}

/* a line of the help box's, in the menus' own font, its letters narrowed when it is longer than the box holds */
static void setup_help( const char *str, Float y )
{
	int n = ( int )strlen( str ) ;
	Float s = n > 52 ? 52.0f / n : 1.0f ;
	char buf[96] ;

	if( n == 0 ) return ;
	strcpy( buf, str ) ;
	font_col_set( FONT_WHITE ) ;
	font_scale_set( s ) ;
	font_print( 320 - n / 2 * 10 * s, y, 1.2f, buf ) ;
	font_scale_set( 1.0f ) ;
}

/* a row's text top: the settings from the top, START and EXIT side by side at the panel's foot */
/* the rows shown: the team and the damage in every mode, the EX but in training, the match in VERSUS and SURVIVAL */
static int setup_shown( int mode, int row )
{
	if( row == 1 ) return mode != 3 ;
	if( row == 2 ) return mode == 1 || mode == 2 ;
	if( row == 4 ) return mode != 3 ;
	return 1 ;
}

/* the settings list is a window of SETUP_VIS rows that follows the cursor, so START and EXIT stay in the panel at its foot
   however many rows there are: SETUP_FOOT is the first of those two */
#define SETUP_FOOT	5
#define SETUP_VIS	5
static int setup_top ;	/* the first row of the window, counted among the rows shown */

static int setup_pos( int mode, int row )
{
	int i, n = 0 ;

	for( i = 0 ; i < row ; i ++ ) if( setup_shown( mode, i ) ) n ++ ;
	return n ;
}

static void setup_scroll( int mode, int cur )
{
	int count = setup_pos( mode, SETUP_FOOT ) ;

	if( cur < SETUP_FOOT ){
		int p = setup_pos( mode, cur ) ;

		if( p < setup_top ) setup_top = p ;
		if( p > setup_top + SETUP_VIS - 1 ) setup_top = p - SETUP_VIS + 1 ;
	}
	if( setup_top > count - SETUP_VIS ) setup_top = count - SETUP_VIS ;
	if( setup_top < 0 ) setup_top = 0 ;
}

Float host_setup_row_y( int mode, int row )
{
	if( row >= SETUP_FOOT ) return 300.0f ;
	return 98.0f + ( setup_pos( mode, row ) - setup_top ) * 40.0f ;
}

#define SETUP_FOOT_X( row )	( ( row ) == SETUP_FOOT ? 250.0f : 420.0f )	/* START's and EXIT's middles */

/* the screen: mode 0 ARCADE, 1 VERSUS, 2 SURVIVAL, 3 TRAINING; row the cursor's (team, ex, match, start, exit) */
void host_setup_draw( int mode, int setup_row, int team_kind, int ex_on, int vs_match, int dmg, int red_on )
{
	static const char *const team[5] = { "RATIO", "3 ON 3", "SINGLE", "RATIO TAG", "3 ON 3 TAG" } ;
	static const char *const type[2] = { "ALL", "ENDLESS" } ;
	static const char *const title[4] = { "ARCADE", "VS", "SURVIVAL", "TRAINING" } ;
	static const char *const ex[2] = { "OFF", "ON" } ;
	static const char *const match[4] = { "SINGLE", "FT3", "FT5", "FT10" } ;
	static const char *const label[7] = { "TEAM", "EX", "MATCH", "DAMAGE", "RED HEALTH", "START", "EXIT" } ;
	/* the help, for the row under the cursor and the choice it shows: the game's own lines where it has them (home_help,
	   in the English patch's words), the EX and set menus' before this screen, and the tag line for tag */
	static const char *tag_help[2] = { "", "MK+HP or MP+HK to tag." } ;	/* under the team's own line */
	/* EX's describes the row, on or off alike */
	static const char *const ex_help[2] = { "Earn bonuses along your journey.", "" } ;
	static const char *const vs_ex_help[2] = { "Start with 3 bonus snake draft.", "Loser gets a bonus after each fight in a set." } ;
	static const char *const match_help[4][2] = {
		{ "Defeat the other player in a match.", "" },
		{ "First to win 3 rounds wins.", "" },
		{ "First to win 5 rounds wins.", "" },
		{ "First to win 10 rounds wins.", "" } } ;
	static const char *const exit_help[2] = { "Back to the mode select.", "" } ;
	static const char *const red_help[2] = { "", "" } ;	/* the red health row's: left for its words to be set */
	static const char *const dmg_help[2] = { "", "" } ;	/* the damage row's: left for its words to be set */
	extern char **home_help[] ;	/* home_menu.c */
	const char *const *help ;
	int row, i, n ;
	Float y ;

	/* the title over its white rule, and the panel */
	host_box( 0.0f, 0.0f, 640.0f, 66.0f, 1.9f, 0x80000000u ) ;
	setup_text( 320.0f, 30.0f, title[mode], 30.0f, 0xffffffffu ) ;
	host_box( 0.0f, 66.0f, 640.0f, 69.0f, 1.8f, 0xffe8e8e8u ) ;
	host_box( 52.0f, 80.0f, 588.0f, 336.0f, 106.0f, 0x90200800u ) ;
	setup_scroll( mode, setup_row ) ;
	if( setup_top > 0 ) for( i = 0 ; i < 6 ; i ++ ) host_box( 320.0f - i * 2.0f - 1.0f, 90.0f - i, 320.0f + i * 2.0f + 1.0f, 91.0f - i, 1.2f, 0xff707070u ) ;	/* more above */
	if( setup_top + SETUP_VIS < setup_pos( mode, SETUP_FOOT ) ) for( i = 0 ; i < 6 ; i ++ ) host_box( 320.0f - i * 2.0f - 1.0f, 286.0f + i, 320.0f + i * 2.0f + 1.0f, 287.0f + i, 1.2f, 0xff707070u ) ;	/* and below */
	for( row = 0 ; row < 7 ; row ++ ){
		int here = row == setup_row ;
		Uint32 name = here ? 0xffffffffu : 0xff707070u, lit = 0xffffc800u, off = here ? 0xffffffffu : 0xff707070u ;

		if( !setup_shown( mode, row ) ) continue ;
		if( row < SETUP_FOOT && ( setup_pos( mode, row ) < setup_top || setup_pos( mode, row ) >= setup_top + SETUP_VIS ) ) continue ;	/* out of the window */
		y = host_setup_row_y( mode, row ) ;
		if( here && row < SETUP_FOOT ) host_box( 50.0f, y - 9.0f, 591.0f, y + 27.0f, 105.0f, 0xfff02800u ) ;	/* START and EXIT only light */
		if( row >= SETUP_FOOT ) setup_text( SETUP_FOOT_X( row ), y, label[row], 19.0f, name ) ;
		else setup_word( 95.0f, y, mode == 2 && row == 2 ? "TYPE" : label[row], 19.0f, name ) ;
		if( row == 0 || row == 2 || row == 3 ){	/* one choice shown, between its arrows */
			if( row == 3 ){	/* the multiplier, by its quarters: 0.25X to 5.00X */
				char mult[12] ;

				if( dmg > 20 ) sprintf( mult, "%d HIT", 23 - dmg ) ;
				else sprintf( mult, "%d.%02dX", dmg / 4, dmg % 4 * 25 ) ;
				setup_text( 466.0f, y, mult, 19.0f, lit ) ;
			}
			else setup_text( 466.0f, y, row == 2 ? ( mode == 2 ? type[vs_match] : match[vs_match] ) : mode == 3 && !team_kind ? team[2] : team[team_kind], 19.0f, lit ) ;
			for( i = 0 ; i < 6 ; i ++ ){	/* the arrows either side of the one shown */
				host_box( 356.0f + i * 2.0f, y + 10.0f - i - 1.0f, 358.0f + i * 2.0f, y + 10.0f + i + 1.0f, 1.2f, off ) ;
				host_box( 574.0f - i * 2.0f, y + 10.0f - i - 1.0f, 576.0f - i * 2.0f, y + 10.0f + i + 1.0f, 1.2f, off ) ;
			}
		}
		if( row == 1 || row == 4 ){	/* both, about the values' middle: ON before OFF */
			Float x = 466.0f + ( host_font_width( ex[0], 19.0f ) + 30.0f + host_font_width( ex[1], 19.0f ) ) / 2.0f ;

			for( i = 0 ; i < 2 ; i ++ ){
				x -= host_font_width( ex[i], 19.0f ) ;
				setup_word( x, y, ex[i], 19.0f, ( row == 1 ? ex_on : red_on ) == i ? lit : off ) ;
				x -= 30.0f ;
			}
		}
	}
	if( setup_row == 0 ){
		if( mode == 3 && !team_kind ) help = ( const char *const * )home_help[11] ;
		else if( team_kind < 3 ) help = ( const char *const * )home_help[9 + team_kind] ;
		else {
			tag_help[0] = home_help[9 + team_kind - 3][0] ;
			help = tag_help ;
		}
	} else if( setup_row == 1 ) help = mode == 1 ? vs_ex_help : ex_help ;
	else if( setup_row == 2 ) help = mode == 2 ? ( const char *const * )home_help[12 + vs_match] : match_help[vs_match] ;
	else if( setup_row == 3 ) help = dmg_help ;
	else if( setup_row == 4 ) help = red_help ;
	else if( setup_row == 5 ) help = ( const char *const * )home_help[Sys->cs_mode_flag] ;	/* the mode's own */
	else help = exit_help ;
	/* one line is centred: the game's one-line helps have a blank second, of spaces of either width */
	{
		const unsigned char *c = ( const unsigned char * )help[1] ;

		while( *c && ( *c <= ' ' || ( c[0] == 0x81 && c[1] == 0x40 ) ) ) c += *c == 0x81 ? 2 : 1 ;
		n = *c != 0 ;
	}
	setup_help( help[0], n ? 378.0f : 392.0f ) ;
	if( n ) setup_help( help[1], 406.0f ) ;
}

#define GD_UNIT 0.0282f	/* a screen pixel in the scene, at the faces' depth */

/* the abilities of a mask, a line each, from y down */
static void gd_names( Float cx, Float y, Float step, Float height, Float most, unsigned mask, Uint32 argb )
{
	int k ;

	if( !mask ){
		gd_line( cx, y, "NONE", height, most, argb ) ;
		return ;
	}
	for( k = 0 ; k < GR_ABILITIES ; k ++ ){
		if( !( mask >> k & 1 ) ) continue ;
		gd_line( cx, y, gr_ability_name( k ), height, most, argb ) ;
		y += step ;
	}
}

static const char gd_letters[] = "CAPSNK" ;

static void gd_groove_name( char *out, int g )
{
	if( g < 6 ) sprintf( out, "%c-GROOVE", gd_letters[g] ) ;
	else sprintf( out, "EX%d-GROOVE", g - 5 ) ;
}

/* ---- the pick of a member: the card at the top, the team's cards below, each under its portrait ---- */
#define PICK_Y 252.0f		/* the members' cards' top edge, where the portraits sit */

static Float gd_pick_x( int k )
{
	return 128.0f + 192.0f * ( k + ( 3 - gd_fn ) / 2.0f ) ;
}

static void gd_pick_disp( void )
{
	const GR_CARD *c = &gd_offer.card[gd_picked] ;
	char title[GR_FACE_LEN], value[GR_FACE_LEN], l1[GR_FACE_LEN], l2[GR_FACE_LEN], buf[32] ;
	Uint32 edge = 0xff000000 | gr_card_colour( c ) ;
	Float x ;
	int k ;

	gd_line( 120.0f, 30.0f, "CHOOSE A", 24.0f, 190.0f, 0 ) ;
	gd_line( 120.0f, 60.0f, "FIGHTER", 24.0f, 190.0f, 0 ) ;
	sprintf( buf, "%d", ( gd_clock + 59 ) / 60 ) ;
	gd_line( 600.0f, 30.0f, buf, 30.0f, 60.0f, gd_clock <= 180 ? 0xffff4040 : 0 ) ;
	/* the card being given */
	gr_card_face( c, title, value, l1, l2 ) ;
	gd_box( 226.0f, 24.0f, 414.0f, 204.0f, 3.3f, edge ) ;
	gd_box( 230.0f, 28.0f, 410.0f, 200.0f, 3.2f, 0xf0181008 ) ;
	gd_box( 230.0f, 28.0f, 410.0f, 52.0f, 3.1f, edge ) ;
	gd_title( 320.0f, 33.0f, title, 15.0f, 170.0f, 0 ) ;
	if( c->kind == GRK_SYSTEM || c->kind == GRK_SUB ) gd_names( 320.0f, 58.0f, 17.0f, 12.0f, 170.0f, gr_card_mask( c ), 0 ) ;
	else {
		if( c->kind == GRK_GROOVE ) gd_groove_name( buf, c->a ) ;
		else sprintf( buf, "%c-GAUGE", gd_letters[c->a] ) ;
		gd_line( 320.0f, 104.0f, buf, 24.0f, 170.0f, 0 ) ;
	}
	/* and the team, with what it would replace */
	for( k = 0 ; k < gd_fn ; k ++ ){
		int sel = k == gd_fcur, ok = gd_f[k].ok ;
		Uint32 ink = ok ? 0 : 0xff808080 ;

		x = gd_pick_x( k ) ;
		if( sel ) gd_box( x - 95.0f, PICK_Y - 7.0f, x + 95.0f, 441.0f, 12.2f, 0xffffffff ) ;
		gd_box( x - 92.0f, PICK_Y - 4.0f, x + 92.0f, 438.0f, 12.1f, ok ? edge : 0xff505050 ) ;
		gd_box( x - 88.0f, PICK_Y, x + 88.0f, 434.0f, 12.0f, sel ? 0xf0181008 : 0xe0100c08 ) ;
		if( gd_f[k].slot < 0 ){
			gd_line( x, PICK_Y + 80.0f, "FALLEN", 20.0f, 164.0f, 0xffff4040 ) ;
			continue ;
		}
		gd_line( x, PICK_Y + 40.0f, c->kind == GRK_SYSTEM ? "SYSTEM" : c->kind == GRK_SUB ? "SUB SYSTEM" : c->kind == GRK_GAUGE ? "GAUGE" : "GROOVE",
			13.0f, 164.0f, ok ? 0xffffd040 : 0xff808080 ) ;
		{	/* its groove's badge, on the portrait's top corner: the right one for 1P, the left for 2P */
			static const Uint32 badge[6] = { 0xff26ff00, 0xff00d2ff, 0xff00ffbf, 0xffc36dff, 0xfffaff19, 0xffff0c0c } ;
			int g = gd_f[k].groove ;

			if( g < 6 ) sprintf( buf, "%c", gd_letters[g] ) ;
			else sprintf( buf, "%d", g - 5 ) ;
			gd_line( gd_player()->pl_id ? x - 28.0f : x + 28.0f, PICK_Y - 38.0f, buf, 20.0f, 24.0f, g < 6 ? badge[g] : 0xffffffff ) ;
		}
		if( c->kind == GRK_SYSTEM ) gd_names( x, PICK_Y + 60.0f, 15.0f, 11.0f, 164.0f, gd_f[k].has & 0x3f, ink ) ;
		else if( c->kind == GRK_SUB ) gd_names( x, PICK_Y + 60.0f, 15.0f, 11.0f, 164.0f, gd_f[k].has & 0xffc0, ink ) ;
		else {
			if( c->kind == GRK_GROOVE ) gd_groove_name( buf, gd_f[k].groove ) ;
			else if( gd_f[k].gauge >= 0 ) sprintf( buf, "%c-GAUGE", gd_letters[gd_f[k].gauge] ) ;
			else strcpy( buf, "NONE" ) ;
			gd_line( x, PICK_Y + 70.0f, buf, 18.0f, 164.0f, ink ) ;
		}
	}
	gd_box( 40.0f, 446.0f, 600.0f, 472.0f, 3.2f, 0xb0000000 ) ;
	gd_line( 320.0f, 452.0f, "A  GIVE     B  BACK", 15.0f, 540.0f, 0 ) ;
}

/* the portraits, the survival screen's faces: each one and a black one a little larger behind it for its border */
static PLAYER_WORK *gd_face[3][2] ;

/* the survival screen's two files go where the next fight's stage may already be: what is there is kept aside */
#define GD_UNDER	( ( Uint8 * )RAM_ADRS( 0x0cae0000 ) )
#define GD_UNDER_SIZE	0x320000
extern void *host_temp_alloc( unsigned int size ) ;	/* groove_run.c */
extern void host_temp_free( void *p ) ;
static void *gd_under ;

static void gd_face_keep( PLAYER_WORK *w )
{
}

static void gd_faces_new( void )
{
	PLAYER_WORK *w ;
	int k, b ;

	for( k = 0 ; k < 3 ; k ++ ) for( b = 0 ; b < 2 ; b ++ ){
		gd_face[k][b] = NULL ;
		if( ( w = Pull_work( NULL, 5, 1 ) ) == NULL ) continue ;
		w->jmp_addr = gd_face_keep ;
		w->in_screen = 0 ;
		gd_face[k][b] = w ;
	}
}

/* given back once the screen is over: their models are the survival screen's, gone with it */
static void gd_faces_free( void )
{
	int k, b ;

	for( k = 0 ; k < 3 ; k ++ ) for( b = 0 ; b < 2 ; b ++ ){
		if( gd_face[k][b] ) Push_work( gd_face[k][b] ) ;
		gd_face[k][b] = NULL ;
	}
}

static void gd_faces_show( int on )
{
	PLAYER_WORK *w ;
	int k, b, chr ;
	Float size ;

	for( k = 0 ; k < 3 ; k ++ ) for( b = 0 ; b < 2 ; b ++ ){
		if( ( w = gd_face[k][b] ) == NULL ) continue ;
		w->in_screen = on && k < gd_fn ;
		if( !w->in_screen ) continue ;
		chr = gd_f[k].type ;
		w->obj_no = chr / 16 + 6 ;
		w->obj = scene_head->obj[chr / 16 + 6] ;
		w->draw_type = OBJ_POS | OBJ_SCALE | OBJ_FADE | OBJ_UV_SCROLL ;
		w->scroll_u = ( chr % 16 % 4 ) * 0.25f ;
		w->scroll_v = ( chr % 16 / 4 ) * 0.25f ;
		size = b ? 1.12f : 1.0f ;
		w->scale.x = surv_scale[1].x * size ;
		w->scale.y = surv_scale[1].y * size ;
		w->scale.z = surv_scale[1].z ;
		w->col.a = 1.0f ;
		w->col.r = w->col.g = w->col.b = b ? 0.0f : gd_f[k].slot < 0 || !gd_f[k].ok ? 0.45f : 1.0f ;
		w->pos.x = ( gd_pick_x( k ) - 320.0f ) * GD_UNIT ;
		w->pos.y = ( 246.0f - PICK_Y ) * GD_UNIT ;
		w->pos.z = b ? -9.06f : -9.05f ;
	}
}

/* one card: a framed box in its colour, its title on a band, the value large, and what it does */
static void gd_card_disp( int n, Float x0 )
{
	char title[GR_FACE_LEN], value[GR_FACE_LEN], l1[GR_FACE_LEN], l2[GR_FACE_LEN], now[GR_FACE_LEN], then[GR_FACE_LEN] ;
	const GR_CARD *c = &gd_offer.card[n] ;
	Float x1 = x0 + 176.0f, y0 = 104.0f, y1 = 354.0f, cx = x0 + 88.0f ;
	Uint32 rgb = gr_card_colour( c ), edge ;
	int ok = gd_ok( c ), sel = n == gd_cur && gd_state == 2 ;
	Uint32 ink = c->kind == GRK_PENALTY ? 0xffffff00 : 0 ;	/* a penalty's lettering is all yellow */

	gr_card_face( c, title, value, l1, l2 ) ;
	if( !ok ) rgb = 0x707070 ;
	edge = 0xff000000 | rgb ;
	if( sel ){
		gd_box( x0 - 7.0f, y0 - 7.0f, x1 + 7.0f, y1 + 7.0f, 3.4f, 0xffffffff ) ;
		gd_box( x0 - 4.0f, y0 - 4.0f, x1 + 4.0f, y1 + 4.0f, 3.3f, edge ) ;
	} else gd_box( x0 - 4.0f, y0 - 4.0f, x1 + 4.0f, y1 + 4.0f, 3.3f, edge ) ;
	gd_box( x0, y0, x1, y1, 3.2f, sel ? 0xf0181008 : 0xe0100c08 ) ;
	gd_box( x0, y0, x1, y0 + 36.0f, 3.1f, 0xff000000 | ( ok ? rgb : 0x505050 ) ) ;
	gd_title( cx, y0 + 9.0f, title, 19.0f, 166.0f, ink ) ;
	if( value[0] ) gd_line( cx, y0 + 48.0f, value, 38.0f, 166.0f, ink ) ;
	if( c->kind == GRK_SYSTEM || c->kind == GRK_SUB ) gd_names( cx, y0 + 46.0f, 21.0f, 14.0f, 164.0f, gr_card_mask( c ), ok ? 0 : 0xff909090 ) ;
	gd_line( cx, y0 + 102.0f, l1, 16.0f, 164.0f, ink ) ;
	if( l2[0] ) gd_line( cx, y0 + 126.0f, l2, 16.0f, 164.0f, ink ) ;
	if( gr_card_change( c, &gd_ctx, now, then ) ){	/* a percentage card: what the stat is now, and what it becomes */
		gd_box( x0 + 12.0f, y0 + 160.0f, x1 - 12.0f, y0 + 162.0f, 3.0f, edge ) ;
		gd_line( cx, y0 + 172.0f, now, 18.0f, 164.0f, ink ) ;
		gd_line( cx, y0 + 198.0f, then, 18.0f, 164.0f, 0xffffff00 ) ;
	}
	if( !ok ) gd_line( cx, y0 + 224.0f, "NO EFFECT NOW", 15.0f, 164.0f, 0xffff4040 ) ;
}

/* the whole screen's text and cards, once a frame */
static void gd_disp( void )
{
	PLAYER_WORK *pl = gd_player() ;
	char buf[64] ;
	Float x ;
	int i ;

	if( gd_state == 4 || gd_state == 3 && gd_picked >= 0 && gd_single( &gd_offer.card[gd_picked] ) ){
		gd_pick_disp() ;
		return ;
	}
	gd_line( 320.0f, 30.0f, "CHOOSE A CARD", 30.0f, 560.0f, 0 ) ;
	sprintf( buf, "%d", ( gd_clock + 59 ) / 60 ) ;
	gd_line( 600.0f, 30.0f, buf, 30.0f, 60.0f, gd_clock <= 180 ? 0xffff4040 : 0 ) ;
	sprintf( buf, "FIGHTS WON %d", gd_wins ) ;
	gd_line( 320.0f, 74.0f, buf, 18.0f, 560.0f, 0 ) ;
	for( i = 0, x = 42.0f ; i < GR_OFFER_SIZE ; i ++, x += 190.0f ) gd_card_disp( i, x ) ;
	/* a translucent black bar behind the lines below, for their reading on the fire */
	gd_box( 40.0f, 368.0f, 600.0f, 434.0f, 3.2f, 0xb0000000 ) ;
	/* the score as the game shows it: the thousands, a point, then three digits (854.633) */
	sprintf( buf, "GP %s%d.%03d", pl->gp_point < 0 ? "-" : "", ( int )( ( pl->gp_point < 0 ? -pl->gp_point : pl->gp_point ) / 1000 ),
		( int )( ( pl->gp_point < 0 ? -pl->gp_point : pl->gp_point ) % 1000 ) ) ;
	gd_line( 320.0f, 376.0f, buf, 19.0f, 540.0f, 0 ) ;
	if( gd_msg > 0 ){
		gd_line( 320.0f, 406.0f, "NOT ENOUGH GP TO REROLL", 18.0f, 540.0f, 0xffff4040 ) ;
	} else {
		sprintf( buf, "A  PICK     B  SKIP     X  REROLL  -%d GP", GR_REROLL_COST / 1000 ) ;
		gd_line( 320.0f, 406.0f, buf, 18.0f, 540.0f, 0 ) ;
	}
}

/* the draft's keys: the buttons are the Dreamcast's X, light punch, for a reroll */
static int gd_reroll_ck( void )
{
	if( ( Sys->cs_player_flag & 1 ) && ( Psw[0].on & KEY_LP ) ) return 1 ;
	if( ( Sys->cs_player_flag & 2 ) && ( Psw[1].on & KEY_LP ) ) return 1 ;
	return 0 ;
}

/* The draft, run in place of the fight's next screen while a card is to be taken: nonzero while it holds the frame */
extern void host_log( const char *fmt, ... ) ;

/* what the draft did, for the log: each offer's cards as their faces read, and what was done with them */
static void gd_log( const char *what, int n )
{
	char title[GR_FACE_LEN], value[GR_FACE_LEN], l1[GR_FACE_LEN], l2[GR_FACE_LEN] ;
	int i ;

	host_log( "draft: %s %d, fights won %d, gp %d", what, n, gd_wins, ( int )gd_player()->gp_point ) ;
	for( i = 0 ; i < GR_OFFER_SIZE ; i ++ ){
		gr_card_face( &gd_offer.card[i], title, value, l1, l2 ) ;
		host_log( "draft:   card %d: %s %s %s %s", i, title, value, l1, l2 ) ;
	}
}

int groove_draft_main( void )
{
	PLAYER_WORK *pl ;
	Uint16 sw ;

	if( gd_state == 0 ){
		if( !gd_pending ) return 0 ;
		if( !gr_active() || Sys->cs_mode_flag != HOME_SURVIVAL && Sys->cs_mode_flag != HOME_ARCADE ){
			gd_pending = 0 ;
			return 0 ;
		}
		if( LoadBusyCheck() ) return 1 ;
		gd_context_set() ;
		gr_offer( &gd_offer, &gd_ctx ) ;
		gd_log( "offer", 0 ) ;
		gd_cur = gd_first() ;
		gd_wait = 0 ;
		gd_msg = 0 ;
		gd_picked = -1 ;
		gd_clock = PICK_FRAMES ;
		screen_fade_set( -1, 16, SCREEN_WIPE_IN_A ) ;
		Palette_Init() ;
		Texture_Init() ;
		Work_init_all() ;
		camera_init( 0 ) ;
		bg_set( 0 ) ;
		light_set( 0 ) ;
		fog_init( 0 ) ;
		nfInit( 0 ) ;	/* the font: the fight leaves it off, and its letters have no textures until it starts */
		scene_load( SCENE_COMMON ) ;
		sel_item00_set() ;
		if( groove_mix_active( gd_player() ) ){	/* the pick screen's portraits */
			if( ( gd_under = host_temp_alloc( GD_UNDER_SIZE ) ) != NULL ){
				memcpy( gd_under, GD_UNDER, GD_UNDER_SIZE ) ;
				scene_file_set( SCENE_SURVIVAL ) ;
				gd_faces_new() ;
			} else memset( gd_face, 0, sizeof gd_face ) ;
		} else memset( gd_face, 0, sizeof gd_face ) ;
		host_font_load() ;
		host_style_load( CVS_FONT_OPTION ) ;
		gd_state = 1 ;
	}
	switch( gd_state ){
	case 1 :
		if( screen_fade_ck() ) break ;
		gd_state = 2 ;
	case 2 :
		pl = gd_player() ;
		if( gd_msg > 0 ) gd_msg -- ;
		if( -- gd_clock <= 0 ){	/* out of time: the card under the cursor, or the first that does something */
			if( !gd_ok( &gd_offer.card[gd_cur] ) ) gd_cur = gd_first() ;
			gd_picked = gd_ok( &gd_offer.card[gd_cur] ) ? gd_cur : -1 ;
			if( gd_picked >= 0 && gd_single( &gd_offer.card[gd_picked] ) ){	/* the first member it would change */
				gd_members( &gd_offer.card[gd_picked] ) ;
				for( gd_fcur = 0 ; gd_fcur < gd_fn - 1 && !gd_f[gd_fcur].ok ; gd_fcur ++ ) ;
			}
			gd_state = 3 ;
			screen_fade_set( 0, 24, SCREEN_WIPE_OUT_A ) ;
		} else if( shot_ng_ck() ){
			gd_picked = -1 ;
			gd_state = 3 ;
			screen_fade_set( 0, 24, SCREEN_WIPE_OUT_A ) ;
		} else if( shot_ok_ck() ){
			if( gd_ok( &gd_offer.card[gd_cur] ) ){
				gd_picked = gd_cur ;	/* taken once faded out: its effect would redraw the cards' values on the way */
				if( gd_single( &gd_offer.card[gd_cur] ) ){	/* whose first */
					gd_members( &gd_offer.card[gd_cur] ) ;
					for( gd_fcur = 0 ; gd_fcur < gd_fn - 1 && !gd_f[gd_fcur].ok ; gd_fcur ++ ) ;
					gd_faces_show( 1 ) ;
					cs_snd_ok( 0 ) ;
					gd_state = 4 ;
					break ;
				}
				gd_state = 3 ;
				screen_fade_set( 0, 24, SCREEN_WIPE_OUT_A ) ;
			} else menu_se_ng( 0 ) ;
		} else if( gd_reroll_ck() ){
			int score = pl->gp_point ;

			if( gr_reroll( &gd_offer, &gd_ctx, &score ) ){
				pl->gp_point = score ;
				gd_log( "rerolled", 0 ) ;
				gd_cur = gd_first() ;
				cs_snd_ok( 0 ) ;
			} else {
				menu_se_ng( 0 ) ;
				gd_msg = 90 ;
			}
		} else if( gd_wait > 0 ) gd_wait -- ;
		else {
			sw = op_swdata() ;
			if( sw & ( KEY_LEFT | KEY_RIGHT ) ){
				gd_wait = 8 ;
				cs_snd_cur( 0 ) ;
				if( sw & KEY_LEFT ) gd_cur = ( gd_cur + GR_OFFER_SIZE - 1 ) % GR_OFFER_SIZE ;
				if( sw & KEY_RIGHT ) gd_cur = ( gd_cur + 1 ) % GR_OFFER_SIZE ;
			}
		}
		break ;
	case 4 :
		if( -- gd_clock <= 0 || shot_ok_ck() ){
			gd_state = 3 ;
			screen_fade_set( 0, 24, SCREEN_WIPE_OUT_A ) ;
		} else if( shot_ng_ck() ){
			gd_faces_show( 0 ) ;
			gd_picked = -1 ;
			gd_state = 2 ;
		} else if( gd_wait > 0 ) gd_wait -- ;
		else {
			sw = op_swdata() ;
			if( sw & ( KEY_LEFT | KEY_RIGHT ) ){
				int n = gd_fcur ;

				do n = ( n + ( sw & KEY_LEFT ? gd_fn - 1 : 1 ) ) % gd_fn ; while( !gd_f[n].ok && n != gd_fcur ) ;
				if( n != gd_fcur ) cs_snd_cur( 0 ) ;
				gd_fcur = n ;
				gd_wait = 8 ;
			}
		}
		break ;
	case 3 :
		if( screen_fade_ck() ) break ;
		gd_log( "closed, picked card", gd_picked ) ;	/* -1: skipped */
		if( gd_picked >= 0 ) gd_take( &gd_offer.card[gd_picked] ) ;
		gd_faces_free() ;
		if( gd_under ){
			memcpy( GD_UNDER, gd_under, GD_UNDER_SIZE ) ;
			host_temp_free( gd_under ) ;
			gd_under = NULL ;
			scene_load( SCENE_COMMON ) ;
		}
		gd_state = 0 ;
		gd_pending = 0 ;
		return 0 ;
	}
	gd_disp() ;
	Work_move( 5 ) ;
	GameTransSet( scene_disp_e ) ;
	return 1 ;
}

/* ---- EX VERSUS's draft: a snake draft of three cards a side before the first match, and a set's loser takes one more
   after each match lost. The cards and their effects are the runs' (groove_run.c, a run a side) ---- */
extern int vs_set_to, vs_set_wins[2] ;	/* home_menu.c */
static Sint8 vd_pending ;	/* 0 none, 1 the draft, 2 the loser's choice */
static Sint8 vd_loser, vd_state, vd_cur, vd_wait ;
static Sint16 vd_hold, vd_clock ;

void vs_ex_begin( void )
{
	gr_vs_start( host_seed_salt ^ ( Uint32 )Sys->game_timer * 2654435761u ) ;
	vd_pending = 1 ;
	vd_loser = -1 ;
	vd_state = 0 ;
}

/* a match of a set was lost */
void vs_ex_lost( int side )
{
	if( !gr_versus() ) return ;
	vd_pending = 2 ;
	vd_loser = side ;
	vd_state = 0 ;
}

/* the first card from n on, round the table, that the side to pick may take */
static Sint8 vd_free( int n )
{
	int i, count = gr_vs_count() ;

	for( i = 0 ; i < count ; i ++ ) if( gr_vs_ok( ( n + i ) % count ) ) return ( n + i ) % count ;
	return n ;
}

static void vd_card_disp( int n, Float x0, Float y0, Float k, Float tall, int sel, int change )
{
	static const char *const who[2] = { "PLAYER 1", "PLAYER 2" } ;
	char title[GR_FACE_LEN], value[GR_FACE_LEN], l1[GR_FACE_LEN], l2[GR_FACE_LEN], now[GR_FACE_LEN], then[GR_FACE_LEN] ;
	const GR_CARD *c = gr_vs_card( n ) ;
	Float x1 = x0 + 142.0f * k, y1 = y0 + tall * k, cx = x0 + 71.0f * k, most = 134.0f * k ;
	int taken = gr_vs_taken( n ), turn = gr_vs_turn() ;
	int ok = taken || turn < 0 || gr_vs_ok( n ) ;
	Uint32 rgb = ok ? gr_card_colour( c ) : 0x707070, edge ;

	gr_card_face( c, title, value, l1, l2 ) ;
	edge = 0xff000000 | rgb ;
	if( sel ) gd_box( x0 - 6.0f, y0 - 6.0f, x1 + 6.0f, y1 + 6.0f, 3.4f, 0xffffffff ) ;
	gd_box( x0 - 3.0f, y0 - 3.0f, x1 + 3.0f, y1 + 3.0f, 3.3f, edge ) ;
	gd_box( x0, y0, x1, y1, 3.2f, taken ? 0xff303030 : 0xf8181008 ) ;
	gd_box( x0, y0, x1, y0 + 28.0f * k, 3.1f, edge ) ;
	gd_title( cx, y0 + 7.0f * k, title, 16.0f * k, most, 0 ) ;
	if( value[0] ) gd_line( cx, y0 + 34.0f * k, value, 26.0f * k, most, 0 ) ;
	if( c->kind == GRK_SYSTEM || c->kind == GRK_SUB ) gd_names( cx, y0 + 32.0f * k, 12.0f * k, 9.0f * k, most, gr_card_mask( c ), 0 ) ;
	gd_line( cx, y0 + 66.0f * k, l1, 13.0f * k, most, 0 ) ;
	if( l2[0] ) gd_line( cx, y0 + 83.0f * k, l2, 13.0f * k, most, 0 ) ;
	if( change && gr_vs_change( n, now, then ) ){	/* what the stat is now for the side to pick, and what it becomes */
		gd_box( x0 + 10.0f * k, y0 + 101.0f * k, x1 - 10.0f * k, y0 + 101.0f * k + 2.0f, 3.0f, edge ) ;
		gd_line( cx, y0 + 108.0f * k, now, 15.0f * k, most, 0 ) ;
		gd_line( cx, y0 + 127.0f * k, then, 15.0f * k, most, 0xffffff00 ) ;
	}
	if( taken ) gd_title( cx, y0 + ( tall - 30.0f ) * k, who[taken - 1], 17.0f * k, most, taken == 1 ? 0xffff4040 : 0xff40a0ff ) ;
}

#define ZOOM_FRAMES 5	/* the draft's card under the cursor comes forward this fast */

/* the draft's card under the cursor: raised, a quarter larger, with what it changes; kept on the screen */
static void vd_card_zoom( int n, Float x0, Float y0 )
{
	static int last = -1, frame ;
	char now[GR_FACE_LEN], then[GR_FACE_LEN] ;
	Float t, k, tall, x, y ;

	if( n != last ){
		last = n ;
		frame = 0 ;
	}
	if( frame < ZOOM_FRAMES ) frame ++ ;
	t = ( Float )frame / ZOOM_FRAMES ;
	k = 1.0f + 0.25f * t ;
	tall = 154.0f + ( gr_vs_change( n, now, then ) ? 16.0f * t : 0.0f ) ;
	x = x0 + 71.0f - 71.0f * k ;
	y = y0 + 77.0f - tall * k / 2.0f - 4.0f * t ;
	x = x < 10.0f ? 10.0f : x > 630.0f - 142.0f * k ? 630.0f - 142.0f * k : x ;
	y = y < 56.0f ? 56.0f : y > 404.0f - tall * k ? 404.0f - tall * k : y ;
	gd_lift = 0.7f ;
	vd_card_disp( n, x, y, k, tall, 1, frame >= 3 ) ;
	gd_lift = 0.0f ;
}

static void vd_disp( void )
{
	char buf[64] ;
	int turn = gr_vs_turn(), count = gr_vs_count(), i ;

	if( turn < 0 ) sprintf( buf, "READY" ) ;
	else if( vd_loser >= 0 ) sprintf( buf, "PLAYER %d TAKES A CARD", turn + 1 ) ;
	else sprintf( buf, "PLAYER %d PICKS", turn + 1 ) ;
	gd_line( 320.0f, 24.0f, buf, 28.0f, 560.0f, turn == 0 ? 0xffff4040 : turn == 1 ? 0xff40a0ff : 0 ) ;
	if( turn >= 0 ){
		sprintf( buf, "%d", ( vd_clock + 59 ) / 60 ) ;
		gd_line( 604.0f, 24.0f, buf, 28.0f, 50.0f, vd_clock <= 180 && count <= GR_OFFER_SIZE || vd_clock <= 60 ? 0xffff4040 : 0 ) ;
	}
	for( i = 0 ; i < count ; i ++ ){
		Float x = 22.0f + ( i % 4 ) * 151.0f, y = 66.0f + ( i / 4 ) * 170.0f ;
		int sel = i == vd_cur && vd_state == 2 && turn >= 0 ;

		if( count <= GR_OFFER_SIZE ) vd_card_disp( i, 97.0f + i * 151.0f, 140.0f, 1.0f, 166.0f, sel, 1 ) ;
		else if( !sel ) vd_card_disp( i, x, y, 1.0f, 154.0f, 0, 0 ) ;
		else vd_card_zoom( i, x, y ) ;
	}
	gd_box( 40.0f, 408.0f, 600.0f, 440.0f, 3.2f, 0xb0000000 ) ;
	if( vs_set_to ) sprintf( buf, "FIRST TO %d   %d - %d", vs_set_to, vs_set_wins[0], vs_set_wins[1] ) ;
	else sprintf( buf, "THREE CARDS EACH" ) ;
	gd_line( 320.0f, 415.0f, buf, 18.0f, 540.0f, 0 ) ;
}

/* The draft, run in place of the next screen while cards are to be taken: nonzero while it holds the frame */
int vs_draft_main( void )
{
	int turn ;
	Uint16 sw ;

	if( vd_state == 0 ){
		if( !vd_pending ) return 0 ;
		if( !gr_versus() ){
			vd_pending = 0 ;
			return 0 ;
		}
		if( LoadBusyCheck() ) return 1 ;
		gr_vs_deal( vd_loser ) ;
		vd_cur = vd_free( 0 ) ;
		vd_wait = 0 ;
		vd_hold = 0 ;
		vd_clock = gr_vs_count() > GR_OFFER_SIZE ? SNAKE_FRAMES : PICK_FRAMES ;
		screen_fade_set( -1, 16, SCREEN_FADE_IN ) ;
		Palette_Init() ;
		Texture_Init() ;
		Work_init_all() ;
		camera_init( 0 ) ;
		bg_set( 0 ) ;
		light_set( 0 ) ;
		fog_init( 0 ) ;
		nfInit( 0 ) ;
		scene_file_set( SCENE_COMMON ) ;	/* from the menu it isn't in memory yet; the wipe draws from it */
		sel_item00_set() ;
		host_font_load() ;
		host_style_load( CVS_FONT_OPTION ) ;
		vd_state = 1 ;
	}
	switch( vd_state ){
	case 1 :
		if( screen_fade_ck() ) break ;
		vd_state = 2 ;
	case 2 :
		turn = gr_vs_turn() ;
		if( turn < 0 ){		/* the last pick shown a moment */
			if( ++ vd_hold >= 90 ){
				vd_state = 3 ;
				screen_fade_set( -1, 24, SCREEN_FADE_OUT ) ;
			}
			break ;
		}
		if( -- vd_clock <= 0 ){	/* out of time: the card under the cursor, or the first the side may take */
			int i, took = gr_vs_take( vd_cur ) ;

			for( i = 0 ; !took && i < gr_vs_count() ; i ++ ) took = gr_vs_take( i ) ;
			if( took ){
				cs_snd_ok( 0 ) ;
				vd_cur = vd_free( vd_cur ) ;
				vd_wait = 16 ;
				vd_clock = gr_vs_count() > GR_OFFER_SIZE ? SNAKE_FRAMES : PICK_FRAMES ;
				break ;
			}
			vd_clock = 1 ;
		}
		if( vd_wait > 0 ){
			vd_wait -- ;
			break ;
		}
		/* each side picks with its own pad */
		if( joy_ok_ck_each( turn ) ){
			if( gr_vs_take( vd_cur ) ){
				cs_snd_ok( 0 ) ;
				vd_cur = vd_free( vd_cur ) ;
				vd_wait = 16 ;
				vd_clock = gr_vs_count() > GR_OFFER_SIZE ? SNAKE_FRAMES : PICK_FRAMES ;
			} else menu_se_ng( 0 ) ;
			break ;
		}
		sw = Psw[turn].on | Psw[turn].repeat ;
		if( sw & ( KEY_LEFT | KEY_RIGHT | KEY_UP | KEY_DOWN ) ){
			int count = gr_vs_count() ;
			int step = sw & KEY_LEFT ? count - 1 : sw & KEY_RIGHT ? 1 : count > GR_OFFER_SIZE ? 4 : 0 ;

			if( step ){
				vd_wait = 8 ;
				cs_snd_cur( 0 ) ;
				vd_cur = ( vd_cur + step ) % count ;
			}
		}
		break ;
	case 3 :
		if( screen_fade_ck() ) break ;
		vd_state = 0 ;
		vd_pending = 0 ;
		return 0 ;
	}
	vd_disp() ;
	Work_move( 5 ) ;
	GameTransSet( scene_disp_e ) ;
	return 1 ;
}
#endif
