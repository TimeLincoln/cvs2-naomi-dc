/* Each side's entry during a game: the messages of an empty side (insert coin, press start), joining
   in, the continue count, the name entry for the rankings and the game over. */
#include "player.h"
#include "naomi.h"
#include "key.h"

#define NAME_SPACE	42	/* the letter numbers of the name entry's special letters */
#define NAME_CURSOR	43
#define NAME_BS		48
#define NAME_END	49
#define NAME_LETTERS	50

extern void rank_data_set( PLAYER_WORK *pl_w ) ;	/* the side's game as a ranking entry */
extern void sort_score( PLAYER_WORK *pl_w ) ;	/* it goes in the score's ranking */
extern void sort_win( PLAYER_WORK *pl_w ) ;	/* and in the wins' */
#ifdef TARGET_DC
extern void sort_survival( PLAYER_WORK *pl_w ) ;	/* the side's game in survival's ranking */
#endif

static void pl_over_main( PLAYER_WORK *pl_w ) ;
static void pl_wait( PLAYER_WORK *pl_w ) ;
static void pl_move( PLAYER_WORK *pl_w ) ;
static void pl_move00( PLAYER_WORK *pl_w ) ;
static void pl_move01( PLAYER_WORK *pl_w ) ;
static void pl_move02( PLAYER_WORK *pl_w ) ;
static void pl_continue( PLAYER_WORK *pl_w ) ;
static void pl_entry( PLAYER_WORK *pl_w ) ;
static void pl_entry_init( PLAYER_WORK *pl_w ) ;
static void pl_entry_mv( PLAYER_WORK *pl_w ) ;
static Sint8 name_time_limit( PLAYER_WORK *pl_w ) ;
static void ne_flash_sub( PLAYER_WORK *pl_w ) ;
static void ne_flash_reset( PLAYER_WORK *pl_w ) ;
static void ne_to_end( PLAYER_WORK *pl_w ) ;
static void rename_sub( PLAYER_WORK *pl_w ) ;
static void rename_sub2( PLAYER_WORK *pl_w, Sint8 no ) ;
static void slang_check( PLAYER_WORK *pl_w ) ;
static void pl_entry_mv00( PLAYER_WORK *pl_w ) ;
static void pl_entry_mv01( PLAYER_WORK *pl_w ) ;
static void pl_entry_mv02( PLAYER_WORK *pl_w ) ;
static void pl_entry_mv03( PLAYER_WORK *pl_w ) ;
static void pl_over( PLAYER_WORK *pl_w ) ;
static void to_continue_init( PLAYER_WORK *pl_w ) ;
static void to_attend_sub( PLAYER_WORK *pl_w ) ;
static void to_continue_sub( PLAYER_WORK *pl_w ) ;
static void to_over_sub( PLAYER_WORK *pl_w ) ;

/* the name entry's letters, by letter number */
char *letter_tbl[] = {
	"A", "B", "C", "D", "E", "F", "G", "H", "I", "J", "K", "L", "M",
	"N", "O", "P", "Q", "R", "S", "T", "U", "V", "W", "X", "Y", "Z",
	".", ",", "0", "1", "2", "3", "4", "5", "6", "7", "8", "9",
	"!", "?", "-", "&", " ", "_", "^Z", "^B", "^C", "@", "^L", "^K",
} ;
/* the ranks' letters: first, second, third, the others */
static char *ord_tbl[] = { "^F", "^G", "^H", "^I", } ;

/* names the entry won't take: the first NAME_NG_DEF become a default name, the rest one of
   slang_rename_tbl */
#ifdef CVS2_REV2
#define NAME_NG_DEF	17
#define NAME_NG_NUM	21
#else
#define NAME_NG_DEF	16
#define NAME_NG_NUM	20
#endif
static Sint8 name_ng_tbl[NAME_NG_NUM][3] = {
	{  0,  7, 14 }, { 18,  4, 23 }, {  7,  8, 21 }, {  5, 20,  2 }, {  5, 20, 10 },
	{  0, 18, 18 }, {  0, 20, 12 }, {  3,  8,  4 }, {  4, 19,  0 }, {  8, 17,  0 },
	{ 14, 18,  8 }, { 15,  4,  4 }, { 15,  8, 18 }, { 15, 11, 14 }, { 42, 42, 42 },
	{  0,  0,  0 },
#ifdef CVS2_REV2
	{ 23, 23, 23 },
#endif
	{ 34, 34, 34 }, { 10,  0, 22 }, { 10, 10, 10 }, { 19, 11,  3 },
} ;
static Sint8 slang_rename_tbl[4][3] = {
	{ 12, 13, 17 }, { 19, 11,  3 }, {  7, 17, 18 }, { 10,  0, 22 },
} ;


/****************************************************************/
/*			A letter number's first character					*/
/****************************************************************/
char letter_get( Sint8 no )
{
	return *letter_tbl[no] ;
}

/****************************************************************/
/*			Both sides' entries, each frame						*/
/****************************************************************/
void PlOverMove( void )
{
	Sys->cont_condition = 0 ;
	if( Sys->event_flag ) return ;
	pl_over_main( &player_work[0] ) ;
	pl_over_main( &player_work[1] ) ;
}

/*==============================================================*/
static void pl_over_main( PLAYER_WORK *pl_w )
{
	static void ( *pl_over_jmp[] )( PLAYER_WORK *pl_w ) = {
		pl_wait, pl_move, pl_continue, pl_entry, pl_over,
	} ;

	pl_over_jmp[pl_w->pl_r_no_0]( pl_w ) ;
}

/*==============================================================*/
/*			An empty side: what it takes to join in				*/
/*==============================================================*/
static void pl_wait( PLAYER_WORK *pl_w )
{
	int cur_x ;

	if( Sys->next_ending ) return ;
	if( Sys->no_attend_flag ) return ;
	if( Sys->here_busy_flag ) return ;
#ifdef TARGET_DC
	if( CS_Pause_Work.pause_flag ) return ;
#endif
	if( Sys->r_no_2 == 5 ) return ;
#ifdef TARGET_DC
	if( Sys->cs_mode_flag == HOME_VERSUS ) return ;
	if( Sys->cs_mode_flag == HOME_TRAINING ) return ;
	if( Sys->here_disable ){
		int x1 ;

		if( Sys->here_disable <= 0 ) return ;
		if( pl_w->pl_id == 1 ) x1 = 408 ;
		else x1 = 50 ;
		if( Sys->cs_mode_flag == HOME_SURVIVAL && surv_team ) ;	/* a ratio run: nothing over the team's faces */
		else if( Sys->cs_mode_flag == HOME_SURVIVAL ) GTrPrint( x1, Sys->pit_y, 9, "SURVIVAL MODE" ) ;
		else GTrPrint( x1, Sys->pit_y, 9, "NO CHALLENGER" ) ;
		return ;
	}
#else
	if( Sys->here_disable ){
		int x1 ;

		if( pl_w->pl_id == 1 ) x1 = 408 ;
		else x1 = 50 ;

		GTrPrint( x1, Sys->pit_y, 9, "NO CHALLENGER" ) ;
		return ;
	}
#endif
	if( pl_w->pl_cnt0 == 0 ){
		pl_w->pl_cnt0 = 40 ;
		pl_w->pl_cnt1 ++ ;
		pl_w->pl_cnt1 &= 3 ;
	}
	pl_w->pl_cnt0 -- ;
#ifdef TARGET_DC
	if( pl_w->pl_id == 1 ) cur_x = 373 ;
	else cur_x = 15 ;
	GTrPrint( cur_x, Sys->pit_y, 9, "PRESS START BUTTON" ) ;
	if( Psw[pl_w->pl_id & 1].new & KEY_START ){
		to_game_init( pl_w ) ;
		to_attend_sub( pl_w ) ;
	}
#else
	if( credit_conf->CoinFlag == NLA_FREEPLAY ){
		if( pl_w->pl_id == 1 ) cur_x = 436 ;
		else cur_x = 78 ;
		GTrPrint( cur_x, Sys->pit_y, 9, "FREE PLAY" ) ;
	} else if( pl_w->pl_cnt1 & 1 ){
		if( pl_w->pl_id == 1 ) cur_x = 373 ;
		else cur_x = 15 ;
		if( credit_info.Player[pl_w->pl_id].Status == NLA_CREDIT_ENOUGH ){
			GTrPrint( cur_x, Sys->pit_y, 9, "PRESS START BUTTON" ) ;
		} else if( credit_info.Player[pl_w->pl_id].Status == NLA_CREDIT_MORE ){
			int i = 0 ;

			if( credit_conf->ChuteType ){
				if( pl_w->pl_id == 1 ) i = 1 ;
			}
			if( credit_info.Player[i].Credit && ( pl_w->pl_cnt1 & 2 ) ){
				GTrPrint( cur_x, Sys->pit_y, 9, "%d CREDITS TO START", credit_info.Sequence[NLA_SEQUENCE_START] ) ;
			} else {
				GTrPrint( cur_x, Sys->pit_y, 9, "INSERT MORE COIN(S)" ) ;
			}
		} else {
			if( pl_w->pl_id == 1 ) cur_x = 408 ;
			else cur_x = 50 ;
			GTrPrint( cur_x, Sys->pit_y, 9, "INSERT COIN(S)" ) ;
		}
	} else {
		char *s ;

		if( pl_w->pl_id == 1 ) cur_x = 408 ;
		else cur_x = 50 ;
		s = credit_str1 ;
		if( credit_conf->ChuteType ){
			if( pl_w->pl_id == 1 ) s = credit_str2 ;
		}
		GTrPrint( cur_x, Sys->pit_y, 9, "%s", s ) ;
	}
	if( Psw[pl_w->pl_id & 1].new & KEY_START ){
		if( credit_enough_ck( pl_w->pl_id, 0 ) ){
			to_game_init( pl_w ) ;
			to_attend_sub( pl_w ) ;
		}
	}
#endif
}

/*--------------------------------------------------------------*/
static void pl_move( PLAYER_WORK *pl_w )
{
	static void ( *pl_move_jmp[] )( PLAYER_WORK *pl_w ) = {
		pl_move00, pl_move01, pl_move02,
	} ;

	pl_move_jmp[pl_w->pl_r_no_1]( pl_w ) ;
}

/*==============================================================*/
static void pl_move00( PLAYER_WORK *pl_w )
{
	pl_w->pl_r_no_1 ++ ;
}

/*--------------------------------------------------------------*/
static void pl_move01( PLAYER_WORK *pl_w )
{
	if( !( ( Sys->entry_flag | Sys->sanka_flag ) & pl_w->pl_flag ) || Sys->next_ending ) pl_w->pl_r_no_1 ++ ;
}

/*==============================================================*/
/*			The side has lost: its ranking entry made, then a	*/
/*			continue or the name entry							*/
/*==============================================================*/
static void pl_move02( PLAYER_WORK *pl_w )
{
	int i ;

	if( !Sys->event_flag ){
		for( i = 0 ; i < 4 ; i ++ ) pl_w->rank.pl_type[i] = 48 ;
		for( i = 0 ; i < pl_w->team_cnt ; i ++ ) pl_w->rank.pl_type[i] = pl_w->team_pl_type[i] ;
#ifdef TARGET_DC
		{
			extern void surv_run_team( PLAYER_WORK *pl, Sint8 *out ) ;

			if( surv_team && !pl_w->pl_enemy_flag ) surv_run_team( pl_w, pl_w->rank.pl_type ) ;	/* the ratio run's whole team */
		}
#endif
		pl_w->rank.score = pl_w->gp_point ;
		pl_w->rank.wins = pl_w->win_cnt ;
		pl_w->rank.groove = pl_w->groove ;
		pl_w->rank.play_time = Sys->game_play_time ;
#ifdef TARGET_DC
		pl_w->rank.sv_wins = pl_w->surv_win_cnt ;
#endif
		if( !Sys->boss_mode_flag && ( Sys->continue_on || Sys->next_ending ) && !Sys->vs_flag ){
			to_continue_sub( pl_w ) ;
#ifndef TARGET_DC
			if( !credit_conf->ChuteType ){
				pl_w->cont_credit = credit_info.Player[0].Credit ;
				pl_w->cont_remain = credit_info.Player[0].Remain ;
			} else {
				pl_w->cont_credit = credit_info.Player[pl_w->pl_id].Credit ;
				pl_w->cont_remain = credit_info.Player[pl_w->pl_id].Remain ;
			}
#endif
		} else to_over_sub( pl_w ) ;
	} else to_over_sub( pl_w ) ;
}

/*==============================================================*/
/*			The continue count									*/
/*==============================================================*/
static void pl_continue( PLAYER_WORK *pl_w )
{
	int cur_x ;
#ifndef TARGET_DC
	Uint32 credit, remain ;
#endif

	Sys->cont_condition += pl_w->pl_flag ;
	if( !Sys->next_ending ){
		if( Sys->no_attend_flag ) return ;
		if( Sys->here_busy_flag ) return ;
#ifdef TARGET_DC
		if( CS_Pause_Work.pause_flag ) return ;
#endif
		if( pl_w->pl_id == 1 ) cur_x = 429 ;
		else cur_x = 71 ;
		pl_w->pl_cnt1 -- ;
		if( pl_w->pl_cnt1 == 0 ){
			pl_w->pl_cnt1 = 120 ;
			pl_w->pl_cnt0 -- ;
		}
		if( pl_w->pl_cnt0 == 0 ) goto end ;
		GTrPrint( cur_x, Sys->pit_y, 9, "CONTINUE %1d", pl_w->pl_cnt0 - 1 ) ;
		if( Psw[pl_w->pl_id & 1].new & KEY_START ){
#ifdef TARGET_DC
			to_continue_init( pl_w ) ;
			to_attend_sub( pl_w ) ;
			CpSnd_na_vo_Req( 124, 8 ) ;
			CpSnd_cm_sd_Req( 146, 8 ) ;
			CpSnd_na_vo_Req( ( Uint16 )Rnd() % 3 + 125, 8 ) ;
			CpSnd_sl_vo_Req( 7, 8, 0 ) ;
			sdStreamStopN() ;
#else
			if( credit_enough_ck( pl_w->pl_id, 1 ) ){
				to_continue_init( pl_w ) ;
				to_attend_sub( pl_w ) ;
				CpSnd_na_vo_Req( 124, 8 ) ;
				CpSnd_cm_sd_Req( 146, 8 ) ;
				CpSnd_na_vo_Req( Rnd() % 3 + 125, 8 ) ;
				CpSnd_sl_vo_Req( 7, 8, 0 ) ;
				sdStreamStopN() ;
			}
#endif
		}
#ifndef TARGET_DC
		/* a coin starts the count again */
		if( !credit_conf->ChuteType ){
			credit = credit_info.Player[0].Credit ;
			remain = credit_info.Player[0].Remain ;
		}
		else {
			credit = credit_info.Player[pl_w->pl_id].Credit ;
			remain = credit_info.Player[pl_w->pl_id].Remain ;
		}
		if( pl_w->cont_credit != credit || pl_w->cont_remain != remain ){
			pl_w->cont_credit = credit ;
			pl_w->cont_remain = remain ;
			pl_w->pl_cnt0 = 10 ;
			pl_w->pl_cnt1 = 120 ;
		}
#endif
		if( pl_w->pl_cnt0 <= 8 && pl_w->pl_cnt0 != 0 && pl_w->pl_r_no_0 == ENTRY_CONT ){
			if( Psw[pl_w->pl_id & 1].on & KEY_BUTTON ) pl_w->pl_cnt0 -- ;
		}
		if( pl_w->pl_cnt0 != 0 ) return ;
	}
end:
	Sys->cont_condition -= pl_w->pl_flag ;
	to_over_sub( pl_w ) ;
}

/*==============================================================*/
/*			The name entry										*/
/*==============================================================*/
static void pl_entry( PLAYER_WORK *pl_w )
{
	static void ( *pl_entry_jmp[] )( PLAYER_WORK *pl_w ) = {
		pl_entry_init, pl_entry_mv,
	} ;

	if( Sys->r_no_2 != 5 ){
#ifdef TARGET_DC
		if( Sys->no_attend_flag || Sys->here_busy_flag || CS_Pause_Work.pause_flag ) return ;
#else
		if( Sys->no_attend_flag || Sys->here_busy_flag ) return ;
#endif
	}
	pl_entry_jmp[pl_w->pl_r_no_1]( pl_w ) ;
}

/*--------------------------------------------------------------*/
/*			The side's game goes in the rankings; a place in	*/
/*			one starts the name entry, else the game is over	*/
/*--------------------------------------------------------------*/
static void pl_entry_init( PLAYER_WORK *pl_w )
{
	Uint8 flag ;
	int i ;

#ifdef CVS2_REV2
	static Sint8 kind_tbl[] = { 0, 2, 1, } ;	/* Sys->demo_rank_cnt, by the match's kind */

#endif
	rank_data_set( pl_w ) ;
#ifdef TARGET_DC
	if( Sys->cs_mode_flag == HOME_SURVIVAL ){
		pl_w->pl_disp_rank = 10 ;
		sort_survival( pl_w ) ;
	} else {
		sort_score( pl_w ) ;
		sort_win( pl_w ) ;
		pl_w->pl_disp_rank = pl_w->pl_sc_rank ;
		if( pl_w->pl_vs_rank < pl_w->pl_sc_rank ) pl_w->pl_disp_rank = pl_w->pl_vs_rank ;
	}
#else
	sort_score( pl_w ) ;
	sort_win( pl_w ) ;
	pl_w->pl_disp_rank = pl_w->pl_sc_rank ;
	if( pl_w->pl_vs_rank < pl_w->pl_sc_rank ) pl_w->pl_disp_rank = pl_w->pl_vs_rank ;
#endif
	if( pl_w->pl_disp_rank < 10 ){
		for( i = 0 ; i < 3 ; i ++ ) pl_w->rank.name[i] = NAME_CURSOR ;
		pl_w->rank.name[3] = NAME_SPACE ;
		pl_w->pl_cnt0 = 3600 ;
		pl_w->pl_cnt1 = 2400 ;
		pl_w->pl_cnt2 = 0 ;
		pl_w->blink_timer = 40 ;
		pl_w->pl_r_no_2 = 0 ;
		pl_w->pl_r_no_3 = 1 ;
		pl_w->ne_dec_flag = 0 ;
	}
	pl_w->pl_r_no_1 ++ ;
	flag = 0 ;
#ifdef TARGET_DC
	if( Sys->cs_mode_flag != HOME_SURVIVAL ){
		flag = 0 ;
		pl_w->pl_disp_rank = pl_w->pl_sc_rank ;
		if( pl_w->pl_vs_rank < pl_w->pl_sc_rank ){
			flag = 1 ;
			pl_w->pl_disp_rank = pl_w->pl_vs_rank ;
		}
	}
#else
	pl_w->pl_disp_rank = pl_w->pl_sc_rank ;
	if( pl_w->pl_vs_rank < pl_w->pl_sc_rank ){
		flag = 1 ;
		pl_w->pl_disp_rank = pl_w->pl_vs_rank ;
	}
#endif
	if( pl_w->pl_disp_rank < 10 ){
		Sys->demo_loop_cnt = flag ;
		Sys->name_ent_flag |= pl_w->pl_flag ;
#ifdef TARGET_DC
		if( Sys->cs_mode_flag == HOME_ARCADE ) Sys->demo_rank_type = Sys->battle_type ;
		else Sys->demo_rank_type = 0 ;
		Sys->demo_rank_cnt = kind_tbl[Sys->demo_rank_type] ;
#endif
	} else {
		pl_w->pl_r_no_0 = ENTRY_OVER ;
		pl_w->pl_r_no_1 = 0 ;
		pl_w->pl_r_no_2 = 0 ;
		pl_w->pl_r_no_3 = 0 ;
		pl_w->pl_cnt0 = 200 ;
		pl_w->pl_cnt1 = 0 ;
		pl_w->pl_cnt2 = 0 ;
	}
}

/*--------------------------------------------------------------*/
/*			The name entry's frame: the place and the name		*/
/*--------------------------------------------------------------*/
static void pl_entry_mv( PLAYER_WORK *pl_w )
{
	static void ( *pl_entry_jp[] )( PLAYER_WORK *pl_w ) = {
		pl_entry_mv00, pl_entry_mv00, pl_entry_mv00, pl_entry_mv01, pl_entry_mv02, pl_entry_mv03,
	} ;
	int cur_x ;
	Uint8 ten_w, one_w ;
	int i ;

	if( Sys->name_entry_off ) return ;
	pl_entry_jp[pl_w->pl_r_no_2]( pl_w ) ;
	if( pl_w->pl_id == 1 ) cur_x = 429 ;
	else cur_x = 71 ;
	ten_w = ( pl_w->pl_disp_rank + 1 ) / 10 ;
	one_w = ( pl_w->pl_disp_rank + 1 ) - ten_w * 10 ;
	if( ten_w ) GTrPrint( cur_x, Sys->pit_y, 9, "%s", letter_tbl[ten_w + 28] ) ;
	else GTrPrint( cur_x, Sys->pit_y, 9, "%s", letter_tbl[NAME_SPACE] ) ;
	cur_x += 16 ;
	GTrPrint( cur_x, Sys->pit_y, 9, "%s", letter_tbl[one_w + 28] ) ;
	cur_x += 16 ;
	if( pl_w->pl_disp_rank < 3 ) GTrPrint( cur_x, Sys->pit_y, 9, "%s", ord_tbl[pl_w->pl_disp_rank] ) ;
	else GTrPrint( cur_x, Sys->pit_y, 9, "%s", ord_tbl[3] ) ;
	cur_x += 32 ;
	for( i = 0 ; i < 4 ; i ++ ){
		if( pl_w->pl_r_no_2 == 5 ){
			if( pl_w->pl_r_no_3 ) GTrPrint( cur_x + i * 16, Sys->pit_y, 9, "%s", letter_tbl[pl_w->rank.name[i]] ) ;
			else GTrPrint( cur_x + i * 16, Sys->pit_y, 10, "%s", letter_tbl[pl_w->rank.name[i]] ) ;
		} else if( i != pl_w->pl_r_no_2 || pl_w->pl_r_no_3 ){
			GTrPrint( cur_x + i * 16, Sys->pit_y, 9, "%s", letter_tbl[pl_w->rank.name[i]] ) ;
#ifdef CVS2_REV2
		} else if( pl_w->rank.name[i] == NAME_CURSOR ){
			GTrPrint( cur_x + i * 16, Sys->pit_y, 9, "%s", letter_tbl[NAME_SPACE] ) ;
#endif
		} else {
			GTrPrint( cur_x + i * 16, Sys->pit_y, 9, "%s", letter_tbl[NAME_CURSOR] ) ;
		}
	}
}

/*==============================================================*/
/*			Start ends the name entry, and so does time; the	*/
/*			places left are blank								*/
/*==============================================================*/
static Sint8 name_time_limit( PLAYER_WORK *pl_w )
{
	int i ;

	if( Psw[pl_w->pl_id & 1].on & KEY_START ){
		pl_w->pl_cnt1 = 1 ;
		pl_w->pl_cnt0 = 1 ;
		CpSnd_cm_sd_Req( 146, 8 ) ;
	}
	pl_w->pl_cnt0 -- ;
	pl_w->pl_cnt1 -- ;
	if( pl_w->pl_cnt0 <= 0 || pl_w->pl_cnt1 <= 0 ){
		for( i = pl_w->pl_r_no_2 ; i < 3 ; i ++ ) pl_w->rank.name[i] = NAME_SPACE ;
		pl_entry_mv02( pl_w ) ;
		return 1 ;
	}
	return 0 ;
}

/*==============================================================*/
static void ne_flash_sub( PLAYER_WORK *pl_w )
{
	pl_w->blink_timer -- ;
	if( pl_w->blink_timer <= 0 ){
		pl_w->pl_r_no_3 ^= 1 ;
		if( pl_w->pl_r_no_2 == 5 ) pl_w->blink_timer = 1 ;
		else if( pl_w->pl_r_no_3 ) pl_w->blink_timer = 40 ;
		else pl_w->blink_timer = 20 ;
	}
}

/*==============================================================*/
static void ne_flash_reset( PLAYER_WORK *pl_w )
{
	pl_w->blink_timer = 40 ;
	pl_w->pl_r_no_3 = 1 ;
}

/*==============================================================*/
static void ne_to_end( PLAYER_WORK *pl_w )
{
	Sint8 i ;

	pl_w->pl_r_no_2 = 5 ;
	pl_w->pl_cnt0 = 120 ;
	pl_w->pl_cnt1 = 40 ;
	pl_w->blink_timer = 1 ;
	Sys->name_ent_flag &= ~pl_w->pl_flag ;
	for( i = 0 ; i < 3 ; i ++ ){
#ifdef CVS2_REV2
		if( pl_w->rank.name[i] == NAME_END || !( pl_w->ne_dec_flag & 1 << i ) ){
#else
		if( pl_w->rank.name[i] == NAME_CURSOR || pl_w->rank.name[i] == NAME_END || !( pl_w->ne_dec_flag & 1 << i ) ){
#endif
			pl_w->rank.name[i] = NAME_SPACE ;
		}
	}
	pl_w->rank.name[3] = NAME_SPACE ;
}

/*==============================================================*/
static void rename_sub( PLAYER_WORK *pl_w )
{
	if( Rnd() & 1 ){
		pl_w->rank.name[0] = 2 ;
		pl_w->rank.name[1] = 0 ;
		pl_w->rank.name[2] = 15 ;
	} else {
		pl_w->rank.name[0] = 2 ;
		pl_w->rank.name[1] = 14 ;
		pl_w->rank.name[2] = 12 ;
	}
	pl_w->rank.name[3] = NAME_SPACE ;
	pl_w->ne_dec_flag = 7 ;
}

/*==============================================================*/
static void rename_sub2( PLAYER_WORK *pl_w, Sint8 no )
{
	Sint8 i ;

	for( i = 0 ; i < 3 ; i ++ ) pl_w->rank.name[i] = slang_rename_tbl[no - NAME_NG_DEF][i] ;
	pl_w->rank.name[3] = NAME_SPACE ;
	pl_w->ne_dec_flag = 7 ;
}

/*==============================================================*/
static void slang_check( PLAYER_WORK *pl_w )
{
	Sint8 i, j, slang_cnt ;

	for( i = 0 ; i < NAME_NG_NUM ; i ++ ){
		slang_cnt = 0 ;
		if( i >= NAME_NG_DEF ){
			for( j = 0 ; j < 3 ; j ++ ){
				if( name_ng_tbl[i][j] == pl_w->rank.name[j] ) slang_cnt ++ ;
				else break ;
			}
			if( slang_cnt == 3 ){
				rename_sub2( pl_w, i ) ;
				return ;
			}
		} else {
			for( j = 0 ; j < 3 ; j ++ ){
				if( name_ng_tbl[i][j] == pl_w->rank.name[j] ) slang_cnt ++ ;
				else break ;
			}
			if( slang_cnt == 3 ){
				rename_sub( pl_w ) ;
				return ;
			}
		}
	}
}

/*==============================================================*/
/*			Picking the three letters							*/
/*==============================================================*/
static void pl_entry_mv00( PLAYER_WORK *pl_w )
{
	if( name_time_limit( pl_w ) ) return ;
	if( Psw[pl_w->pl_id & 1].on & KEY_BUTTON ){
		pl_w->pl_cnt1 += 300 ;
		ne_flash_reset( pl_w ) ;
		if( pl_w->pl_cnt2 == NAME_BS ){
			pl_w->rank.name[pl_w->pl_r_no_2] = NAME_CURSOR ;
			pl_w->pl_r_no_2 -- ;
			if( pl_w->pl_r_no_2 < 0 ){
				pl_w->pl_r_no_2 = 0 ;
				pl_w->rank.name[pl_w->pl_r_no_2] = 0 ;
			}
			pl_w->ne_dec_flag ^= 1 << pl_w->pl_r_no_2 ;
			pl_w->pl_cnt2 = pl_w->rank.name[pl_w->pl_r_no_2] ;
			CpSnd_cm_sd_Req( 156, 8 ) ;
		} else if( pl_w->pl_cnt2 == NAME_END ){
			CpSnd_cm_sd_Req( 146, 8 ) ;
			pl_entry_mv02( pl_w ) ;
		} else {
			CpSnd_cm_sd_Req( 155, 8 ) ;
#ifndef CVS2_REV2
			if( pl_w->rank.name[pl_w->pl_r_no_2] == NAME_CURSOR ) pl_w->rank.name[pl_w->pl_r_no_2] = 0 ;
#endif
			pl_w->ne_dec_flag |= 1 << pl_w->pl_r_no_2 ;
			pl_w->pl_r_no_2 ++ ;
			if( pl_w->pl_r_no_2 == 3 ){
				pl_w->rank.name[3] = NAME_END ;
				pl_w->pl_cnt2 = 0 ;
			}
		}
	} else {
		if( ( Psw[pl_w->pl_id & 1].on & ( KEY_UP | KEY_DOWN ) ) || ( Psw[pl_w->pl_id & 1].repeat & ( KEY_UP | KEY_DOWN ) ) ){
			ne_flash_reset( pl_w ) ;
		} else {
			ne_flash_sub( pl_w ) ;
		}
		if( Psw[pl_w->pl_id & 1].on == KEY_DOWN || Psw[pl_w->pl_id & 1].repeat == KEY_DOWN ){
			CpSnd_cm_sd_Req( 154, 8 ) ;
			pl_w->pl_cnt2 ++ ;
#ifndef CVS2_REV2
			if( pl_w->pl_cnt2 == NAME_CURSOR ) pl_w->pl_cnt2 ++ ;
#endif
			pl_w->pl_cnt2 = ( pl_w->pl_cnt2 + NAME_LETTERS ) % NAME_LETTERS ;
		}
		if( Psw[pl_w->pl_id & 1].on == KEY_UP || Psw[pl_w->pl_id & 1].repeat == KEY_UP ){
			CpSnd_cm_sd_Req( 154, 8 ) ;
			pl_w->pl_cnt2 -- ;
#ifndef CVS2_REV2
			if( pl_w->pl_cnt2 == NAME_CURSOR ) pl_w->pl_cnt2 -- ;
#endif
			pl_w->pl_cnt2 = ( pl_w->pl_cnt2 + NAME_LETTERS ) % NAME_LETTERS ;
		}
		pl_w->rank.name[pl_w->pl_r_no_2] = pl_w->pl_cnt2 ;
	}
}

/*==============================================================*/
/*			The last place: back space or end					*/
/*==============================================================*/
static void pl_entry_mv01( PLAYER_WORK *pl_w )
{
	if( name_time_limit( pl_w ) ) return ;
	if( Psw[pl_w->pl_id & 1].on & KEY_BUTTON ){
		ne_flash_reset( pl_w ) ;
		if( pl_w->pl_cnt2 ){
			pl_w->pl_cnt1 += 300 ;
			pl_w->rank.name[pl_w->pl_r_no_2] = NAME_SPACE ;
			pl_w->pl_r_no_2 -- ;
			pl_w->pl_cnt2 = pl_w->rank.name[pl_w->pl_r_no_2] ;
			pl_w->ne_dec_flag ^= 1 << pl_w->pl_r_no_2 ;
			CpSnd_cm_sd_Req( 156, 8 ) ;
		} else {
			slang_check( pl_w ) ;
			ne_to_end( pl_w ) ;
			CpSnd_cm_sd_Req( 146, 8 ) ;
		}
	} else {
		if( ( Psw[pl_w->pl_id & 1].on & ( KEY_UP | KEY_DOWN ) ) || ( Psw[pl_w->pl_id & 1].repeat & ( KEY_UP | KEY_DOWN ) ) ){
			ne_flash_reset( pl_w ) ;
		} else {
			ne_flash_sub( pl_w ) ;
		}
		if( Psw[pl_w->pl_id & 1].on == KEY_DOWN || Psw[pl_w->pl_id & 1].repeat == KEY_DOWN ){
			CpSnd_cm_sd_Req( 154, 8 ) ;
			pl_w->pl_cnt2 ++ ;
		}
		if( Psw[pl_w->pl_id & 1].on == KEY_UP || Psw[pl_w->pl_id & 1].repeat == KEY_UP ){
			CpSnd_cm_sd_Req( 154, 8 ) ;
			pl_w->pl_cnt2 -- ;
		}
		pl_w->pl_cnt2 &= 1 ;
		pl_w->rank.name[3] = NAME_END - pl_w->pl_cnt2 ;
	}
}

/*==============================================================*/
static void pl_entry_mv02( PLAYER_WORK *pl_w )
{
	if( pl_w->ne_dec_flag ) slang_check( pl_w ) ;
	else rename_sub( pl_w ) ;
	ne_to_end( pl_w ) ;
}

/*==============================================================*/
/*			The name shown done; then it goes in the			*/
/*			rankings											*/
/*==============================================================*/
static void pl_entry_mv03( PLAYER_WORK *pl_w )
{
	Sint8 i ;
	Sint32 type ;

	pl_w->pl_cnt0 -- ;
	if( pl_w->pl_cnt0 == 0 ){
		pl_w->pl_r_no_0 = ENTRY_OVER ;
		pl_w->pl_r_no_1 = 0 ;
		pl_w->pl_r_no_2 = 0 ;
		pl_w->pl_r_no_3 = 0 ;
		pl_w->pl_cnt0 = 60 ;
		pl_w->pl_cnt1 = 0 ;
		pl_w->pl_cnt2 = 0 ;
		for( i = 0 ; i < 4 ; i ++ ){
			if( pl_w->rank.name[i] == NAME_END || pl_w->rank.name[i] == NAME_BS ) pl_w->rank.name[i] = NAME_SPACE ;
			type = Sys->battle_type ;
#ifdef TARGET_DC
			if( Sys->cs_mode_flag != HOME_SURVIVAL ){
				if( pl_w->pl_sc_rank < 10 ){
					RankingWork[type][pl_w->pl_sc_rank].name[0] = pl_w->rank.name[0] ;
					RankingWork[type][pl_w->pl_sc_rank].name[1] = pl_w->rank.name[1] ;
					RankingWork[type][pl_w->pl_sc_rank].name[2] = pl_w->rank.name[2] ;
					RankingWork[type][pl_w->pl_sc_rank].rankin = 1 ;
				}
				if( pl_w->pl_vs_rank < 10 ){
					RankingWork[type + 3][pl_w->pl_vs_rank].name[0] = pl_w->rank.name[0] ;
					RankingWork[type + 3][pl_w->pl_vs_rank].name[1] = pl_w->rank.name[1] ;
					RankingWork[type + 3][pl_w->pl_vs_rank].name[2] = pl_w->rank.name[2] ;
					RankingWork[type + 3][pl_w->pl_vs_rank].rankin = 1 ;
				}
			} else {
				/* survival's ranking */
				RANK_DATA *rd = surv_team ? &RatioRankWork[surv_table][pl_w->pl_disp_rank] : &RankingWork[type + 6][pl_w->pl_disp_rank] ;

				rd->name[0] = pl_w->rank.name[0] ;
				rd->name[1] = pl_w->rank.name[1] ;
				rd->name[2] = pl_w->rank.name[2] ;
				rd->rankin = 1 ;
			}
#else
			if( pl_w->pl_sc_rank < 10 ){
				RankingWork[type][pl_w->pl_sc_rank].name[0] = pl_w->rank.name[0] ;
				RankingWork[type][pl_w->pl_sc_rank].name[1] = pl_w->rank.name[1] ;
				RankingWork[type][pl_w->pl_sc_rank].name[2] = pl_w->rank.name[2] ;
				RankingWork[type][pl_w->pl_sc_rank].rankin = 1 ;
			}
			if( pl_w->pl_vs_rank < 10 ){
				RankingWork[type + 3][pl_w->pl_vs_rank].name[0] = pl_w->rank.name[0] ;
				RankingWork[type + 3][pl_w->pl_vs_rank].name[1] = pl_w->rank.name[1] ;
				RankingWork[type + 3][pl_w->pl_vs_rank].name[2] = pl_w->rank.name[2] ;
				RankingWork[type + 3][pl_w->pl_vs_rank].rankin = 1 ;
			}
#endif
		}
	} else {
		if( pl_w->pl_cnt1 ) pl_w->pl_cnt1 -- ;
		if( pl_w->pl_cnt1 > 0 ) ne_flash_sub( pl_w ) ;
		else ne_flash_reset( pl_w ) ;
	}
}

/*--------------------------------------------------------------*/
static void pl_over( PLAYER_WORK *pl_w )
{
	int x ;

	if( pl_w->pl_id == 1 ) x = 436 ;
	else x = 78 ;
	GTrPrint( x, Sys->pit_y, 9, "GAME OVER" ) ;
	pl_w->pl_cnt0 -- ;
	if( !pl_w->pl_cnt0 || ( Psw[pl_w->pl_id & 1].new & KEY_START ) ){
		pl_w->pl_r_no_0 = ENTRY_WAIT ;
		pl_w->pl_r_no_1 = 0 ;
		pl_w->pl_cnt0 = 0 ;
		pl_w->pl_cnt1 = 0 ;
		to_game_init( pl_w ) ;
		Sys->player_flag -= pl_w->pl_flag ;
	}
}

/****************************************************************/
/*			A side's entry, as it starts the game				*/
/****************************************************************/
void to_game_init( PLAYER_WORK *pl_w )
{
	pl_w->code_flag = 0 ;
	pl_w->cont_cnt = 0 ;
	pl_w->pl_turbo_speed = 1 ;
	pl_w->pl_sc_rank = 10 ;
	pl_w->pl_vs_rank = 10 ;
	pl_w->vs_record[0] = 0 ;
	pl_w->vs_record[1] = 0 ;
	pl_w->vs_record[2] = 0 ;
	pl_w->score = 0 ;
	pl_w->gp_point = 100000 ;
	pl_w->win_cnt = 0 ;
	pl_w->pl_demo_bit = 0 ;
	pl_w->my_stage_num = 0 ;
	pl_w->first_atck_cnt = 0 ;
	pl_w->provoke_cnt = 0 ;
	pl_w->boss_ng_flag = 0 ;
#ifdef TARGET_DC
	pl_w->surv_win_cnt = 0 ;
#endif
	Sys->sp_com_cnt[pl_w->pl_id] = 0 ;
	Sys->charisma_cnt[pl_w->pl_id] = 0 ;
	Sys->sp_kcom_cnt[pl_w->pl_id] = 0 ;
	Sys->sp_em_cnt[pl_w->pl_id] = 0 ;
	BossModeCk( pl_w ) ;
}

/*==============================================================*/
static void to_continue_init( PLAYER_WORK *pl_w )
{
	if( ++ pl_w->cont_cnt > 9 ) pl_w->cont_cnt = 9 ;
	pl_w->rank.wins = 0 ;
	pl_w->gp_point = pl_w->cont_gp_point ;
	pl_w->win_cnt = 0 ;
#ifdef TARGET_DC
	pl_w->surv_win_cnt = 0 ;
#endif
	cont_nando( pl_w ) ;
}

/*==============================================================*/
/*			The side joins the game								*/
/*==============================================================*/
static void to_attend_sub( PLAYER_WORK *pl_w )
{
	Sys->player_flag |= pl_w->pl_flag ;
	Sys->sanka_flag |= pl_w->pl_flag ;
	Sys->one_coin_flag = 1 ;
	Sys->here_r_no = 0 ;
	Sys->here_busy_flag = 1 ;
	pl_w->pl_r_no_0 = ENTRY_PLAY ;
	pl_w->pl_r_no_1 = 0 ;
}

/*==============================================================*/
static void to_continue_sub( PLAYER_WORK *pl_w )
{
	pl_w->pl_r_no_0 = ENTRY_CONT ;
	pl_w->pl_r_no_1 = 0 ;
	pl_w->pl_cnt0 = 10 ;
	pl_w->pl_cnt1 = 80 ;
}

/*==============================================================*/
static void to_over_sub( PLAYER_WORK *pl_w )
{
	pl_w->pl_r_no_0 = ENTRY_NAME ;
	pl_w->pl_r_no_1 = 0 ;
	pl_w->cont_cnt = 0 ;
	pl_w->pl_sc_rank = 10 ;
	pl_w->pl_vs_rank = 10 ;
}
