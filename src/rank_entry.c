/* A side's game as a ranking entry, and the entry put in its place in the score's ranking of its
   match kind and in the wins' ranking, the entries below it moved down. On the Dreamcast, a game
   played with other settings than the first is marked, and kept out of the rankings, and the
   survival has rankings of its own. */
#include "system.h"
#include "work.h"
#include "pl_work.h"

static int ex_option_ck( PLAYER_WORK *pl_w ) ;
#ifdef TARGET_DC
static int sv_rank_ck( PLAYER_WORK *pl_w, RANK_DATA *rd ) ;
#ifdef HOST_PORT
extern void host_log( const char *, ... ) ;
#endif
#endif

/****************************************************************/
/*			The side's game as its ranking entry				*/
/****************************************************************/
void rank_data_set( PLAYER_WORK *pl_w )
{
	pl_w->rank.score = pl_w->gp_point ;
	pl_w->rank.ending = 0 ;
	if( Sys->next_ending ){
		pl_w->rank.score = pl_w->gp_point ;	/* stored again */
		if( Sys->ending_type ) pl_w->rank.ending = ( Sys->ending_type - 1 >> 1 ) + 1 ;
		if( !Sys->one_coin_flag ) pl_w->rank.ending |= 0x80 ;
	}
	pl_w->rank.default_flag = 0 ;
#ifdef TARGET_DC
	/* any setting not at its default marks the entry */
	if( Sys->nando0 != option_def.nando ) pl_w->rank.default_flag = 1 ;
	else {
		if( Sys->timer_type != option_def.timer_level ){ pl_w->rank.default_flag = 1 ; return ; }
		if( Sys->damage_level == option_def.damage_level ) return ;
		else pl_w->rank.default_flag = 1 ;
	}
#endif
}

/****************************************************************/
/*			The entry in the score's ranking, at its place		*/
/****************************************************************/
void sort_score( PLAYER_WORK *pl_w )
{
	RANK_DATA *rd ;
	RANK_DATA *up ;
	int rank ;

	rank = pl_w->pl_sc_rank ;
#ifdef TARGET_DC
	if( !Sys->battle_type ) up = rd = &RankingWork[0][rank] ;
	else if( Sys->battle_type == BATTLE_SINGLE ) up = rd = &RankingWork[1][rank] ;
	else up = rd = &RankingWork[2][rank] ;
	up -- ;
#else
	rd = &RankingWork[Sys->battle_type][rank] ;
	up = rd - 1 ;
#endif
	if( !ex_option_ck( pl_w ) ){
		do {
			if( up->score > pl_w->rank.score ) break ;
			*rd = *up ;
			rd = up ;
			up -- ;
		} while( -- rank ) ;
		rd->score = pl_w->rank.score ;
		rd->ending = pl_w->rank.ending ;
		rd->wins = pl_w->rank.wins ;
		rd->groove = pl_w->rank.groove ;
		rd->pl_type[0] = pl_w->rank.pl_type[0] ;
		rd->pl_type[1] = pl_w->rank.pl_type[1] ;
		rd->pl_type[2] = pl_w->rank.pl_type[2] ;
		rd->pl_type[3] = pl_w->rank.pl_type[3] ;
		rd->name[0] = 2 ;
		rd->name[1] = 0 ;
		rd->name[2] = 15 ;
		rd->name[3] = 42 ;
#ifdef TARGET_DC
		rd->default_flag = pl_w->rank.default_flag ;
#endif
	}
	pl_w->pl_sc_rank = rank ;
}

/****************************************************************/
/*			The entry in the wins' ranking, at its place		*/
/****************************************************************/
void sort_win( PLAYER_WORK *pl_w )
{
	RANK_DATA *rd ;
	RANK_DATA *up ;
	int rank ;

	rank = pl_w->pl_vs_rank ;
#ifdef TARGET_DC
	if( !Sys->battle_type ) up = rd = &RankingWork[3][rank] ;
	else if( Sys->battle_type == BATTLE_SINGLE ) up = rd = &RankingWork[4][rank] ;
	else up = rd = &RankingWork[5][rank] ;
	up -- ;
#else
	rd = &RankingWork[3][rank] ;
	up = rd - 1 ;
#endif
	if( !ex_option_ck( pl_w ) ){
		do {
			if( up->wins > pl_w->rank.wins ) break ;
			*rd = *up ;
			rd = up ;
			up -- ;
		} while( -- rank ) ;
		rd->score = pl_w->rank.score ;
		rd->ending = 0 ;
		rd->wins = pl_w->rank.wins ;
		rd->groove = pl_w->rank.groove ;
		rd->pl_type[0] = pl_w->rank.pl_type[0] ;
		rd->pl_type[1] = pl_w->rank.pl_type[1] ;
		rd->pl_type[2] = pl_w->rank.pl_type[2] ;
		rd->pl_type[3] = pl_w->rank.pl_type[3] ;
		rd->name[0] = 2 ;
		rd->name[1] = 14 ;
		rd->name[2] = 12 ;
		rd->name[3] = 42 ;
#ifdef TARGET_DC
		rd->default_flag = pl_w->rank.default_flag ;
#endif
	}
	pl_w->pl_vs_rank = rank ;
}

/*--------------------------------------------------------------*/
/*			Set if the entry is kept out of the rankings: never	*/
/*--------------------------------------------------------------*/
#ifdef TARGET_DC
/*--------------------------------------------------------------*/
/*			Set if the game was played with other settings		*/
/*			than the first, and the entry marked so				*/
/*--------------------------------------------------------------*/
static int ex_option_ck( PLAYER_WORK *pl_w )
{
	if( Sys->life_type[0] != option_def.vital_mode_1p ) goto ng ;
	if( Sys->guard_type[0] != option_def.dummy_guard_1p ) goto ng ;
	if( Sys->super_type[0] != option_def.gauge_mode_1p ) goto ng ;
	if( Sys->guard_gauge_mode[0] != option_def.guard_gauge_mode_1p ) goto ng ;
	if( Sys->life_type[1] != option_def.vital_mode_2p ) goto ng ;
	if( Sys->guard_type[1] != option_def.dummy_guard_2p ) goto ng ;
	if( Sys->super_type[1] != option_def.gauge_mode_2p ) goto ng ;
	if( Sys->guard_gauge_mode[1] != option_def.guard_gauge_mode_2p ) goto ng ;
	return 0 ;
ng :
	pl_w->rank.default_flag = 1 ;
	return 1 ;
}

/****************************************************************/
/*			The entry in survival's ranking, at its place		*/
/****************************************************************/
void sort_survival( PLAYER_WORK *pl_w )
{
	RANK_DATA *rd ;
	RANK_DATA *up ;
	int rank ;

	if( Sys->cs_mode_flag != HOME_SURVIVAL ) return ;
	rank = pl_w->pl_disp_rank ;
	if( surv_team ) up = rd = &RatioRankWork[surv_table][rank] ;	/* each team run's own ranking */
	else if( !Sys->battle_type ) up = rd = &RankingWork[6][rank] ;
	else if( Sys->battle_type == BATTLE_SINGLE ) up = rd = &RankingWork[7][rank] ;
	up -- ;
	if( sv_rank_ck( pl_w, up ) && !ex_option_ck( pl_w ) ){
		do {
			if( !sv_rank_ck( pl_w, up ) ) break ;
			*rd = *up ;
			rd = up ;
			up -- ;
		} while( -- rank ) ;
		rd->score = pl_w->rank.score ;
		rd->ending = pl_w->rank.ending ;
		rd->wins = pl_w->rank.wins ;
		rd->groove = pl_w->rank.groove ;
		rd->pl_type[0] = pl_w->rank.pl_type[0] ;
		rd->pl_type[1] = pl_w->rank.pl_type[1] ;
		rd->pl_type[2] = pl_w->rank.pl_type[2] ;
		rd->pl_type[3] = pl_w->rank.pl_type[3] ;
		rd->play_time = pl_w->rank.play_time ;
		rd->default_flag = pl_w->rank.default_flag ;
		rd->sv_wins = pl_w->rank.sv_wins ;
		rd->name[0] = 2 ;
		rd->name[1] = 0 ;
		rd->name[2] = 15 ;
		rd->name[3] = 42 ;
	}
	pl_w->pl_disp_rank = rank ;
#ifdef HOST_PORT
	if( surv_team ) host_log( "survival team: ranking table %d, place %d, wins %d", surv_table, rank, pl_w->rank.sv_wins ) ;
#endif
}

/*--------------------------------------------------------------*/
/*			Set if the side's survival beats the entry rd: more	*/
/*			wins, or as many in less time, or in as much time	*/
/*			with a higher score									*/
/*--------------------------------------------------------------*/
static int sv_rank_ck( PLAYER_WORK *pl_w, RANK_DATA *rd )
{
	if( pl_w->rank.sv_wins > rd->sv_wins ) goto ok ;
	if( pl_w->rank.sv_wins < rd->sv_wins ) goto ng ;
	if( pl_w->rank.play_time < rd->play_time ) goto ok ;
	if( pl_w->rank.play_time > rd->play_time ) goto ng ;
	if( pl_w->rank.score <= rd->score ) goto ng ;
ok :
	return 1 ;
ng :
	return 0 ;
}
#else
/*--------------------------------------------------------------*/
/*			Set if the entry is kept out of the rankings: never	*/
/*--------------------------------------------------------------*/
static int ex_option_ck( PLAYER_WORK *pl_w )
{
#ifndef TARGET_US
	pl_w->rank.default_flag = 0 ;
#endif
	return 0 ;
}
#endif
