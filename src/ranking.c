/* The attract's ranking: the lines of a match kind's ranking drawn from the bottom up, a pause on
   the newest entries' five, then the wait and the end; and the rankings put back to their defaults. */
#include "system.h"
#include "work.h"
#include "scr.h"
#include "pl_work.h"
#include "rank.h"

extern void *memcpy( void *s1, const void *s2, unsigned long n ) ;
extern void sdStreamFadeOutN( Uint16 timer ) ;

extern RANK_DATA rank_def[8][11] ;	/* the rankings' defaults */

/* the name entry's letter for each ASCII character from the space; nothing reads it */
static Uint8 rank_chr_tbl[0x70] = {
	0x2a, 0x26, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x1b, 0x28, 0x1a, 0x2a,
	0x1c, 0x1d, 0x1e, 0x1f, 0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x27,
	0x2a, 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e,
	0x0f, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x2a, 0x2a, 0x2a, 0x2a, 0x2b,
	0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a,
	0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2c, 0x2a, 0x2a,
	0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2d, 0x2e, 0x2f, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a
} ;

static void rank_demo00( void ) ;
static Sint8 get_rankin( RANK_DATA *rd ) ;
static void rank_demo01( void ) ;
static void rank_demo02( void ) ;
static void rank_demo03( void ) ;

/****************************************************************/
/*			The attract's ranking, each frame by Sys->r_no_2	*/
/****************************************************************/
void Ranking_demo( void )
{
	static void ( *rank_demo_jmp[] )( void ) = {
		rank_demo00, rank_demo01, rank_demo02, rank_demo03,
	} ;

	rank_demo_jmp[Sys->r_no_2]() ;
	Work_move( 5 ) ;
	GameTransSet( scene_disp_e ) ;
}

/*--------------------------------------------------------------*/
/*			The scene's files, models and music; in the demo's	*/
/*			turn, its two fighters' files too					*/
/*--------------------------------------------------------------*/
static void rank_demo00( void )
{
	int i ;

	load_init() ;
	if( Sys->demo_loop_cnt & 1 ){
		play_demo_work_set() ;
		scene_file_req( SCENE_STAGE ) ;
		load_req_player( &player_work[0], player_work[0].load_pl_type, 0 ) ;
		load_req_player( &player_work[1], player_work[1].load_pl_type, 0 ) ;
		if( Sys->demo_init_load == 1 ){
			Sys->demo_init_load = 2 ;
			scene_file_req( SCENE_EFFECT ) ;
			scene_file_req( SCENE_TITLE_SPR ) ;
		}
	} else scene_file_req( SCENE_RANKING_2 ) ;
	Palette_Init() ;
	Texture_Init() ;
	Work_init_all() ;
	camera_init( 0 ) ;
	scene_load( SCENE_RANKING ) ;
	scene_load( SCENE_COMMON ) ;
	Sys->r_no_2 ++ ;
	Sys->r_no_3 = Sys->r_no_4 = Sys->r_no_5 = Sys->r_no_6 = Sys->r_no_7 = 0 ;
	Sys->cnt_0 = 180 ;
	Sys->cnt_3 = 0 ;
	Sys->cnt_4 = 0 ;
	Sys->cnt_5 = 10 ;
	Sys->cnt_6 = 10 ;
	Dm08_set() ;
	for( i = 0 ; i < 8 ; i ++ ) RankingWork[i][10].rankin = 0 ;
	for( i = 0 ; i < 8 ; i ++ ) RatioRankWork[i][10].rankin = 0 ;
#ifdef TARGET_DC
	bgm_load( BGM_RANK ) ;
#else
	bgm_req( BGM_RANK ) ;
#endif
}

/*--------------------------------------------------------------*/
/*			The place of the lowest new entry, counted from the	*/
/*			last, rd; 0 for none								*/
/*--------------------------------------------------------------*/
static Sint8 get_rankin( RANK_DATA *rd )
{
	int i ;

	for( i = 10 ; i > 0 ; i -- ){
		if( rd->rankin ) return i ;
		rd -- ;
	}
	return 0 ;
}

/*--------------------------------------------------------------*/
/*			A line every 32 frames from the bottom up; a pause	*/
/*			on the five lines that hold the newest entry		*/
/*--------------------------------------------------------------*/
static void rank_demo01( void )
{
	RANK_DATA *rd ;
	int no ;
	int i ;

#ifdef TARGET_DC
	if( !( Sys->demo_loop_cnt & 1 ) ) rd = &RankingWork[Sys->demo_rank_type][10] ;
	else rd = &RankingWork[Sys->demo_rank_type + 3][10] ;
#else
	if( !( Sys->demo_loop_cnt & 1 ) ) rd = &RankingWork[Sys->battle_type][10] ;
	else rd = &RankingWork[Sys->battle_type + 3][10] ;
#endif
	if( !Sys->r_no_5 ){
		Sys->cnt_3 -- ;
		if( Sys->cnt_3 == 15 ) Sys->cnt_6 -- ;
		if( Sys->cnt_3 <= 0 ){
			Sys->cnt_3 = 32 ;
			if( Sys->cnt_5 > 0 ) Set_rank_name( Sys->cnt_5 ) ;
			Sys->cnt_5 -- ;
			no = get_rankin( rd ) ;
			no = no / 5 * 5 ;
			if( Sys->cnt_5 == no - 3 ){
				Sys->r_no_5 = 1 ;
				Sys->cnt_4 = 120 ;
				SetGroove( rd, no ) ;
				rd -= 10 - no ;
				for( i = 0 ; i < 5 ; i ++ , rd ++ ) rd->rankin = 0 ;
			}
			if( Sys->cnt_5 == -3 ) Sys->r_no_5 = -1 ;
		}
	} else {
		if( -- Sys->cnt_4 < 0 ){
			if( Sys->r_no_5 >= 0 ) Sys->r_no_5 = 0 ;
			else {
				Sys->r_no_2 ++ ;
				Sys->cnt_0 = 780 ;
			}
			Sys->cnt_4 = 0 ;
		}
	}
}

/*--------------------------------------------------------------*/
/*			The wait, the music fading for its last second		*/
/*--------------------------------------------------------------*/
static void rank_demo02( void )
{
	if( -- Sys->cnt_0 == 0 ) Sys->r_no_2 ++ ;
	if( Sys->cnt_0 == 60 ) sdStreamFadeOutN( 30 ) ;
}

/*--------------------------------------------------------------*/
/*			The end: the attract's next scene, and the next		*/
/*			match kind's ranking for the next time				*/
/*--------------------------------------------------------------*/
static void rank_demo03( void )
{
#ifdef CVS2_REV2
	static Sint8 kind_tbl[] = { 0, 2, 1, } ;	/* the match kinds in the ranking's turn */
#endif

	sdStreamStopN() ;
	Work_init_all() ;
	Sys->r_no_1 ++ ;
	Sys->r_no_2 = Sys->r_no_3 = Sys->r_no_4 = Sys->r_no_5 = Sys->r_no_6 = Sys->r_no_7 = 0 ;
	Sys->demo_loop_cnt ++ ;
	if( !( Sys->demo_loop_cnt & 1 ) ){
#ifdef CVS2_REV2
		Sys->demo_rank_cnt ++ ;
		if( Sys->demo_rank_cnt > 2 ) Sys->demo_rank_cnt = 0 ;
		Sys->demo_rank_type = kind_tbl[Sys->demo_rank_cnt] ;
#else
		Sys->demo_rank_type ++ ;
		if( Sys->demo_rank_type > 2 ) Sys->demo_rank_type = 0 ;
#endif
	}
}

/****************************************************************/
/*			The rankings put back to their defaults				*/
/****************************************************************/
void Rank_work_init( void )
{
	int ctr ;

	for( ctr = 0 ; ctr < 8 ; ctr ++ ) memcpy( RankingWork[ctr], rank_def[ctr], sizeof( RankingWork[0] ) ) ;
	for( ctr = 0 ; ctr < 8 ; ctr ++ ) memcpy( RatioRankWork[ctr], rank_def[6], sizeof( RatioRankWork[0] ) ) ;
}
