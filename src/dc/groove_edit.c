/* The home game's groove edit: two grooves of its own, each a gauge and the system's and sub system's
   abilities bought with points, saved, loaded, and checked against the network game's limit; and the
   pages' works: titles, choices, marks and moves, each run by gr_edit_move. */
#include "dc.h"
#include "scr.h"
#include "player.h"
#include "call.h"
#include "font.h"

extern char *strcpy( char *s1, const char *s2 ) ;
extern unsigned long strlen( const char *s ) ;
extern int sprintf( char *s, const char *format, ... ) ;
extern void spr_window_set( VEC3 pos, VEC2 cen ) ;	/* the warnings' window */
extern void demo_exit_sub( void ) ;
extern void sel_item00_set( void ) ;	/* the select's background */

/* the pages' works, at the end */
void gr_menu_set01( void ) ;
void gr_menu_set02( void ) ;
void gr_menu_set03( void ) ;
void gr_menu_set04( void ) ;


void GrooveEditMain( void ) ;
static void groove_edit00( void ) ;
static void groove_edit00_sub( void ) ;
static void groove_edit01( void ) ;
static void groove_edit02( void ) ;
static void mode_edit( void ) ;
static void mode_edit_0000( void ) ;
static void mode_edit_0001( void ) ;
static void mode_edit_0002( void ) ;
static void mode_edit_0003( void ) ;
static void mode_edit_0004( void ) ;
static void mode_edit_0005( void ) ;
static void subsystem_check( void ) ;
static void mode_edit_0006( void ) ;
static void mode_edit_0007( void ) ;
static void ge_window_set( void ) ;
static void ge_warning_disp( char **msg ) ;
static void mode_edit_0008( void ) ;
static void mode_edit_0009( void ) ;
static void mode_save( void ) ;
static void mode_load( void ) ;
static void groove_edit03( void ) ;
static void groove_edit04( void ) ;
static void groove_edit05( void ) ;
static void copy_gr_sub( Sint8 no ) ;
static void copy_groove_work( Sint8 no ) ;
static void restore_gr_sub( Sint8 from, Sint8 to ) ;
static void restore_groove_work( Sint8 no ) ;
static void restore_groove_work2( Sint16 from, Sint8 to ) ;
static void copy_buff_to_buff( Sint8 from, Sint8 to ) ;
static Sint8 possibility_buy_goods( Sint8 page, Sint8 dir ) ;
static void groove_money_limit_ck( void ) ;
int ex_usable_check( EDIT_GROOVE *gr ) ;
void gr_edit_move( PLAYER_WORK *w ) ;
void ge_model_000( PLAYER_WORK *w ) ;
void ge_model_001( PLAYER_WORK *w ) ;
void ge_model_002( PLAYER_WORK *w ) ;
void ge_model_003( PLAYER_WORK *w ) ;
static int ex_sel_dead_check( PLAYER_WORK *w ) ;
void ge_model_004( PLAYER_WORK *w ) ;
void ge_model_005( PLAYER_WORK *w ) ;
void ge_model_006( PLAYER_WORK *w ) ;
void ge_model_007( PLAYER_WORK *w ) ;
static int edit_dead_check( PLAYER_WORK *w ) ;
void ge_model_008( PLAYER_WORK *w ) ;
void ge_model_009( PLAYER_WORK *w ) ;
static void ge_model_009_sub( PLAYER_WORK *w ) ;
static void ge_model_009_flash( PLAYER_WORK *w ) ;
void ge_model_010( PLAYER_WORK *w ) ;
void ge_model_011( PLAYER_WORK *w ) ;
static void ge_model_012_sub( PLAYER_WORK *w ) ;
void ge_model_012( PLAYER_WORK *w ) ;
static void ge_model_013_sub( PLAYER_WORK *w ) ;
void ge_model_013( PLAYER_WORK *w ) ;
void ge_model_014( PLAYER_WORK *w ) ;
void ge_model_015( PLAYER_WORK *w ) ;
void ge_model_016( PLAYER_WORK *w ) ;
static void ge_model_017_sub( PLAYER_WORK *w ) ;
void ge_model_018( PLAYER_WORK *w ) ;
void ge_model_019( PLAYER_WORK *w ) ;
void ge_model_020( PLAYER_WORK *w ) ;
static void ge_model_020_sub( PLAYER_WORK *w ) ;
static void ge_mes_disp( Sint8 page ) ;
static void gr_menu_set00( void ) ;

/* the edit's works' places and sizes */
VEC3 edit_pos[16] = {
	{ 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f }, { 0.0f, 0.0f, -39.27f }, { 0.0f, 0.0f, -9.9175f },
	{ 0.0f, 0.0f, -9.92f }, { 0.0f, 0.0f, -113.2f }, { 0.0f, 0.0f, -9.955f }, { 0.0f, 0.0f, -9.96f },
	{ 0.0f, 0.0f, -14.01f }, { 0.0f, -3.0f, -14.051f }, { 0.0f, 0.0f, -113.4f }, { 0.0f, 0.0f, -113.9f },
	{ 0.0f, 0.0f, -14.0f }, { 0.0f, 0.0f, -11.1f }, { 0.0f, 0.0f, -113.0f }, { 0.0f, 0.0f, -9.935f },
} ;

/* the points each gauge, system ability and sub system ability costs */
static Sint16 gauge_cost[7] = { 1800, 2200, 800, 1600, 1200, 1000, 0 } ;
static Sint16 system_cost[6] = { 1600, 1400, 800, 700, 1000, 1000 } ;
static Sint16 sub_cost[10] = { 200, 300, 400, 600, 400, 300, 500, 600, 200, 300 } ;
static Sint16 *edit_cost[3] = { gauge_cost, system_cost, sub_cost } ;

/* each page's choices, before its three moves */
static Sint8 ge_018_ge[4] = { 7, 6, 10, 0 } ;

static char *edit_str[] = {
	"\x81\x40",
	"\x81\x40",
	/* the gauges: the super combo level gauge (C) */
	"\x83\x58\x81\x5b\x83\x70\x81\x5b\x83\x52\x83\x93\x83\x7b\x83\x8c\x83\x78\x83\x8b\x83\x51\x81\x5b\x83\x57\x09",
	/* the original combo gauge (A) */
	"\x83\x49\x83\x8a\x83\x57\x83\x69\x83\x8b\x83\x52\x83\x93\x83\x7b\x83\x51\x81\x5b\x83\x57",
	/* the super combo gauge (P) */
	"\x83\x58\x81\x5b\x83\x70\x81\x5b\x83\x52\x83\x93\x83\x7b\x83\x51\x81\x5b\x83\x57",
	/* the extra gauge (S) */
	"\x83\x47\x83\x4c\x83\x58\x83\x67\x83\x89\x83\x51\x81\x5b\x83\x57",
	/* the advanced power gauge (N) */
	"\x83\x41\x83\x68\x83\x94\x83\x40\x83\x93\x83\x58\x83\x67\x83\x70\x83\x8f\x81\x5b\x83\x51\x81\x5b\x83\x57",
	/* the rage gauge (K) */
	"\x93\x7b\x82\xe8\x83\x51\x81\x5b\x83\x57",
	/* no gauge */
	"\x47\x52\x4f\x4f\x56\x45\x83\x51\x81\x5b\x83\x57\x96\xb3\x82\xb5",
	/* back to the menu, to the sub system, to the system */
	"\x83\x81\x83\x6a\x83\x85\x81\x5b\x82\xc9\x96\xdf\x82\xe8\x82\xdc\x82\xb7",
	"\x83\x54\x83\x75\x83\x56\x83\x58\x83\x65\x83\x80\x91\x49\x91\xf0\x82\xc9\x8d\x73\x82\xab\x82\xdc\x82\xb7",
	"\x83\x56\x83\x58\x83\x65\x83\x80\x91\x49\x91\xf0\x82\xc9\x8d\x73\x82\xab\x82\xdc\x82\xb7",
	/* the system: blocking, just defence, chain combos, air chain combos */
	"\x83\x75\x83\x8d\x83\x62\x83\x4c\x83\x93\x83\x4f\x89\xc2\x94\x5c",
	"\x83\x57\x83\x83\x83\x58\x83\x67\x83\x66\x83\x42\x83\x74\x83\x46\x83\x93\x83\x58\x89\xc2\x94\x5c",
	"\x83\x60\x83\x46\x81\x5b\x83\x93\x83\x52\x83\x93\x83\x7b\x89\xc2\x94\x5c",
	"\x8b\xf3\x92\x86\x83\x60\x83\x46\x81\x5b\x83\x93\x83\x52\x83\x93\x83\x7b\x89\xc2\x94\x5c",
	/* specials cancelled by supers, any normal cancelled by specials and supers */
	"\x95\x4b\x8e\x45\x8b\x5a\x82\xf0\x83\x58\x81\x5b\x83\x70\x81\x5b\x83\x52\x83\x93\x83\x7b\x82\xc5\x83\x4c\x83\x83\x83\x93\x83\x5a\x83\x8b\x89\xc2\x94\x5c",
	"\x82\xc7\x82\xcc\x92\xca\x8f\xed\x8b\x5a\x82\xe0\x95\x4b\x8e\x45\x8b\x5a\xa5\x83\x58\x81\x5b\x83\x70\x81\x5b\x83\x52\x83\x93\x83\x7b\x82\xc5\x83\x4c\x83\x83\x83\x93\x83\x5a\x83\x8b\x89\xc2\x94\x5c",
	/* to the gauges */
	"\x83\x51\x81\x5b\x83\x57\x91\x49\x91\xf0\x82\xc9\x8d\x73\x82\xab\x82\xdc\x82\xb7",
	/* the sub system: step, run, roll, dodge */
	"\x83\x58\x83\x65\x83\x62\x83\x76\x89\xc2\x94\x5c",
	"\x91\x96\x82\xe8\x89\xc2\x94\x5c",
	"\x89\xf1\x82\xe8\x8d\x9e\x82\xdd\x89\xc2\x94\x5c",
	"\x94\xf0\x82\xaf\x89\xc2\x94\x5c",
	/* guard cancel attack and move, air guard, small jump, late get up, down recovery */
	"\x83\x4b\x81\x5b\x83\x68\x83\x4c\x83\x83\x83\x93\x83\x5a\x83\x8b\x8d\x55\x8c\x82\x89\xc2\x94\x5c",
	"\x83\x4b\x81\x5b\x83\x68\x83\x4c\x83\x83\x83\x93\x83\x5a\x83\x8b\x88\xda\x93\xae\x89\xc2\x94\x5c",
	"\x8b\xf3\x92\x86\x83\x4b\x81\x5b\x83\x68\x89\xc2\x94\x5c",
	"\x8f\xac\x83\x57\x83\x83\x83\x93\x83\x76\x89\xc2\x94\x5c",
	"\x8e\x9e\x8a\xd4\x8d\xb7\x8b\x4e\x82\xab\x82\xa0\x82\xaa\x82\xe8\x89\xc2\x94\x5c",
	"\x83\x5f\x83\x45\x83\x93\x89\xf1\x94\xf0\x89\xc2\x94\x5c",
	/* the points are over the limit: it can't be used in a network game; go on? */
	"\x8c\xbb\x8d\xdd\x82\xcc\x83\x7c\x83\x43\x83\x93\x83\x67\x82\xaa\x8f\xe3\x8c\xc0\x92\x6c\x82\xf0\x92\xb4\x82\xa6\x82\xc4\x82\xa2\x82\xdc\x82\xb7\x81\x42",
	"\x82\xb1\x82\xcc\x82\xdc\x82\xdc\x82\xc5\x82\xcd\x81\x41\x92\xca\x90\x4d\x91\xce\x90\xed\x82\xc9\x8e\x67\x97\x70\x82\xb7\x82\xe9\x82\xb1\x82\xc6\x82\xaa",
	"\x8f\x6f\x97\x88\x82\xdc\x82\xb9\x82\xf1\x81\x42\x82\xbb\x82\xea\x82\xc5\x82\xe0\x82\xe6\x82\xeb\x82\xb5\x82\xa2\x82\xc5\x82\xb7\x82\xa9\x81\x48",
	/* the points are over the limit: bring the total to 4000 or less */
	"\x8c\xbb\x8d\xdd\x82\xcc\x83\x7c\x83\x43\x83\x93\x83\x67\x82\xaa\x8f\xe3\x8c\xc0\x92\x6c\x82\xf0\x92\xb4\x82\xa6\x82\xc4\x82\xa2\x82\xdc\x82\xb7\x81\x42",
	"\x8d\x87\x8c\x76\x82\xaa\x34\x30\x30\x30\x83\x7c\x83\x43\x83\x93\x83\x67\x88\xc8\x89\xba\x82\xc9\x82\xc8\x82\xe9\x82\xe6\x82\xa4\x82\xc9",
	"\x90\xdd\x92\xe8\x82\xb5\x82\xc4\x89\xba\x82\xb3\x82\xa2\x81\x42",
	/* the data was changed: back to the menu without saving? */
	"\x83\x66\x81\x5b\x83\x5e\x82\xaa\x8d\x58\x90\x56\x82\xb3\x82\xea\x82\xc4\x82\xa2\x82\xdc\x82\xb7\x81\x42",
	"\x83\x5a\x81\x5b\x83\x75\x82\xf0\x82\xb9\x82\xb8\x82\xc9\x83\x81\x83\x6a\x83\x85\x81\x5b\x82\xc9\x96\xdf\x82\xe8\x82\xdc\x82\xb7\x82\xaa",
	"\x82\xe6\x82\xeb\x82\xb5\x82\xa2\x82\xc5\x82\xb7\x82\xa9\x81\x48",
	/* saving to another place than the EX.GROOVE edited: go on? */
	"\x83\x47\x83\x66\x83\x42\x83\x62\x83\x67\x82\xb5\x82\xbd\x45\x58\x2e\x47\x52\x4f\x4f\x56\x45\x82\xc6\x82\xcd\x88\xe1\x82\xa4\x8f\xea\x8f\x8a\x82\xc9",
	"\x83\x5a\x81\x5b\x83\x75\x82\xb5\x82\xe6\x82\xa4\x82\xc6\x82\xb5\x82\xc4\x82\xa2\x82\xdc\x82\xb7\x81\x42",
	"\x82\xe6\x82\xeb\x82\xb5\x82\xa2\x82\xc5\x82\xb7\x82\xa9\x81\x48",
} ;

/* the help of each page's choices */
static char **edit_help[3][13] = {
	{
		&edit_str[2], &edit_str[3], &edit_str[4], &edit_str[5], &edit_str[6], &edit_str[7], &edit_str[8],
		&edit_str[9], &edit_str[10], &edit_str[11], &edit_str[0], &edit_str[0], &edit_str[0],
	}, {
		&edit_str[12], &edit_str[13], &edit_str[14], &edit_str[15], &edit_str[16], &edit_str[17], &edit_str[9],
		&edit_str[18], &edit_str[10], &edit_str[0], &edit_str[0], &edit_str[0], &edit_str[0],
	}, {
		&edit_str[19], &edit_str[20], &edit_str[21], &edit_str[22], &edit_str[23], &edit_str[24], &edit_str[25],
		&edit_str[26], &edit_str[27], &edit_str[28], &edit_str[9], &edit_str[11], &edit_str[18],
	},
} ;

/* the warnings, three lines each */
static char **edit_msg[4] = { &edit_str[29], &edit_str[32], &edit_str[35], &edit_str[38] } ;

Sint8 mc_id ;			/* the groove edited, 0 or 1 */
Sint8 ge_no ;	/* the page's choice the cursor is on */
Sint8 edit_back ;	/* set once the background is set */
Sint16 ge_money[2] ;	/* each groove's points */
Sint8 ge_gauge[2] ;		/* each groove's gauge, 6 none */
Sint8 ge_sys0_buff[4][7] ;	/* each groove's system abilities, 0 each it has, and its gauge; [2] and [3] a copy */
Sint8 ge_sys1_buff[4][10] ;	/* and its sub system's */
Sint8 ge_buyable ;	/* set when the edit changed */
Sint8 old_ge_r_no ;		/* the step the warning goes back to */
Sint8 edit_yes ;		/* the warning's choice: 0 yes */
EDIT_GROOVE edit_old[2] ;	/* the grooves as they were read */

/****************************************************************/
/*			The groove edit, each frame							*/
/****************************************************************/
void GrooveEditMain( void )
{
	static void ( *groove_edit_jmp[] )( void ) = {
		groove_edit00, groove_edit01, groove_edit02, groove_edit03, groove_edit04, groove_edit05,
	} ;

	groove_edit_jmp[Sys->r_no_3]() ;
	Work_move( 5 ) ;
	Work_move( 3 ) ;
	GameTransSet( scene_disp_c ) ;
}

#ifdef HOST_PORT
/****************************************************************/
/*			Eight EX grooves									*/
/*	CS_Groove_Work's two places are a window onto them: the		*/
/*	editor shows a pair at a time, and on the select screen		*/
/*	side s's pick is put in place s, so two sides may take any	*/
/*	two of the eight											*/
/****************************************************************/
#define EX_GROOVES	8
extern void host_ex_bank_load( void *bank, int size ) ;
extern void host_ex_bank_save( const void *bank, int size ) ;
extern void host_font_load( void ) ;
extern void host_box( Float x0, Float y0, Float x1, Float y1, Float z, Uint32 col ) ;
extern Float host_outline_text( Float x, Float y, Float z, const char *str, Float height, Uint32 argb ) ;
extern EDIT_GROOVE edit_groove_def ;

static EDIT_GROOVE ex_bank[EX_GROOVES] ;
static Sint8 ex_ready ;
static Sint8 ex_page ;		/* the pair the editor shows */
static Sint8 ex_last ;		/* the groove last edited */

/* read, the first time from the card's two */
void ex_bank_open( void )
{
	int i ;

	if( ex_ready ) return ;
	ex_ready = 1 ;
	for( i = 0 ; i < EX_GROOVES ; i ++ ) ex_bank[i] = edit_groove_def ;
	ex_bank[0] = CS_Groove_Work[0] ;
	ex_bank[1] = CS_Groove_Work[1] ;
	host_ex_bank_load( ex_bank, sizeof( ex_bank ) ) ;
}

/* whether the select lists groove k: the first two always, the others once something is in them */
int ex_bank_listed( int k )
{
	ex_bank_open() ;
	return k < 2 || ex_bank[k].point != 0 || ex_bank[k].gauge != 6 ;
}

/* whether groove k has anything in it, for the draft's cards */
int ex_bank_filled( int k )
{
	ex_bank_open() ;
	return ex_bank[k].point != 0 || ex_bank[k].gauge != 6 ;
}

/* groove k's abilities in ed_ability's bits, and its gauge (-1 none), for the draft's cards */
unsigned ex_bank_bits( int k, int *gauge )
{
	const EDIT_GROOVE *g = &ex_bank[k] ;

	ex_bank_open() ;
	*gauge = g->gauge == 6 ? -1 : g->gauge ;
	return ( Uint16 )( g->block | g->just << 1 | g->chain << 2 | g->air_chain << 3 | g->sp_cancel << 4 | g->nm_cancel << 5 | g->step << 6
		| g->run << 7 | g->roll << 8 | g->dodge << 9 | g->gc_attack << 10 | g->gc_move << 11 | g->air_guard << 12
		| g->small_jump << 13 | g->late_up << 14 | g->down_recover << 15 ) ;
}

/* a side's edited groove made of abilities (ed_ability's bits) and a gauge (6 none), for a replay's members */
void ex_set( int side, unsigned bits, int gauge )
{
	EDIT_GROOVE *g = &CS_Groove_Work[side] ;

	g->block = bits & 1 ;			g->just = bits >> 1 & 1 ;		g->chain = bits >> 2 & 1 ;		g->air_chain = bits >> 3 & 1 ;
	g->sp_cancel = bits >> 4 & 1 ;	g->nm_cancel = bits >> 5 & 1 ;	g->step = bits >> 6 & 1 ;		g->run = bits >> 7 & 1 ;
	g->roll = bits >> 8 & 1 ;		g->dodge = bits >> 9 & 1 ;		g->gc_attack = bits >> 10 & 1 ;	g->gc_move = bits >> 11 & 1 ;
	g->air_guard = bits >> 12 & 1 ;	g->small_jump = bits >> 13 & 1 ;	g->late_up = bits >> 14 & 1 ;	g->down_recover = bits >> 15 & 1 ;
	g->gauge = gauge ;
#ifdef CVS2_REV2
	Sys->ed_ability[0][side] = Sys->ed_ability[1][side] = bits ;
	Sys->ed_gauge[0][side] = Sys->ed_gauge[1][side] = gauge ;
#else
	Sys->ed_ability[side] = bits ;
	Sys->ed_gauge[side] = gauge ;
#endif
}

/* what the memory card's system file keeps in place i */
const EDIT_GROOVE *ex_card_groove( int i )
{
	return ex_ready ? &ex_bank[i] : &CS_Groove_Work[i] ;
}

/* the editor's Save and Load know only the card's two places: for a later pair the card keeps the first two as they
   are, and a load is the slot as last saved */
const EDIT_GROOVE *ex_card_save_groove( int i )
{
	return ex_ready && ex_page != 0 ? &ex_bank[i] : &CS_Groove_Work[i] ;
}

void ex_card_loaded( int i )
{
	if( ex_ready && ex_page != 0 ) CS_Groove_Work[i] = ex_bank[ex_page * 2 + i] ;
}

/* a slot the editor saved, kept in the file at once */
static void ex_keep( int i )
{
	ex_bank[ex_page * 2 + i] = CS_Groove_Work[i] ;
	host_ex_bank_save( ex_bank, sizeof( ex_bank ) ) ;
}

/* side takes groove k: into its place, with the abilities the fight reads */
void ex_bank_take( int side, int k )
{
	EDIT_GROOVE *g = &CS_Groove_Work[side] ;
	Sint16 bits ;

	*g = ex_bank[k] ;
	bits = g->block | g->just << 1 | g->chain << 2 | g->air_chain << 3 | g->sp_cancel << 4 | g->nm_cancel << 5 | g->step << 6
		| g->run << 7 | g->roll << 8 | g->dodge << 9 | g->gc_attack << 10 | g->gc_move << 11 | g->air_guard << 12
		| g->small_jump << 13 | g->late_up << 14 | g->down_recover << 15 ;
#ifdef CVS2_REV2
	Sys->ed_ability[0][side] = Sys->ed_ability[1][side] = bits ;
	Sys->ed_gauge[0][side] = Sys->ed_gauge[1][side] = g->gauge ;
#else
	Sys->ed_ability[side] = bits ;
	Sys->ed_gauge[side] = g->gauge ;
#endif
}

/* "EXn-GROOVE" centred on cx, its capitals' top at y */
void ex_label( int k, Float cx, Float y, Float z, Float height, Uint32 argb )
{
	char s[16] ;

	sprintf( s, "EX%d-GROOVE", k + 1 ) ;
	host_outline_text( cx - host_outline_text( 0.0f, 0.0f, 0.0f, s, height, 0 ) / 2.0f, y, z, s, height, argb ) ;
}

/* the select's entry for a groove a fighter, and its name over a side */
void mix_label( Float cx, Float y, Float z, Float height, Uint32 argb )
{
	host_outline_text( cx - host_outline_text( 0.0f, 0.0f, 0.0f, "GROOVE RMX", height, 0 ) / 2.0f, y, z, "GROOVE RMX", height, argb ) ;
}

/* the editor's pair back into the bank, and to the file */
static void ex_commit( void )
{
	restore_groove_work( 2 ) ;
	ex_bank[ex_page * 2] = CS_Groove_Work[0] ;
	ex_bank[ex_page * 2 + 1] = CS_Groove_Work[1] ;
	host_ex_bank_save( ex_bank, sizeof( ex_bank ) ) ;
}

/* a pair of the bank into the editor */
static void ex_show( int page )
{
	ex_page = page ;
	CS_Groove_Work[0] = ex_bank[page * 2] ;
	CS_Groove_Work[1] = ex_bank[page * 2 + 1] ;
	copy_groove_work( 2 ) ;
	edit_old[0] = CS_Groove_Work[0] ;
	edit_old[1] = CS_Groove_Work[1] ;
}

/* the picker's cursor through all eight, the editor's pair following it */
static void ex_move( int step )
{
	int k = ( ex_page * 2 + mc_id + step + EX_GROOVES ) % EX_GROOVES ;

	if( k / 2 != ex_page ){
		ex_commit() ;
		ex_show( k / 2 ) ;
	}
	mc_id = k & 1 ;
	/* a save onto another groove copies the last edited there, when it is on this page */
	Sys->r_no_6 = ex_last / 2 == ex_page ? ex_last & 1 : mc_id ;
}

/* the picker: all eight in one list */
static void ex_list_disp( void )
{
	int k, cur = ex_page * 2 + mc_id ;

	host_box( 126.0f, 90.0f, 514.0f, 414.0f, 3.3f, 0xffffffff ) ;
	host_box( 128.0f, 92.0f, 512.0f, 412.0f, 3.2f, 0xff000000 ) ;
	for( k = 0 ; k < EX_GROOVES ; k ++ ){
		Float y = 102.0f + 39.0f * k ;

		if( k == cur ) host_box( 134.0f, y - 7.0f, 506.0f, y + 26.0f, 3.1f, 0xffff3000 ) ;
		ex_label( k, 320.0f, y, 3.0f, 21.0f, k == cur ? 0 : 0xff808080 ) ;
	}
}
#endif

/* started once the files are read */
static void groove_edit00( void )
{
	if( LoadBusyCheck() ) return ;
	Sys->r_no_3 ++ ;
	Sys->r_no_4 = 0 ;
	Sys->r_no_5 = 0 ;
	mc_id = 0 ;
	Sys->r_no_6 = mc_id ;
	edit_back = 0 ;
	groove_edit00_sub() ;
#ifdef HOST_PORT
	ex_bank_open() ;
	ex_last = 0 ;
	ex_show( 0 ) ;
#else
	copy_groove_work( 2 ) ;
	edit_old[0] = CS_Groove_Work[0] ;
	edit_old[1] = CS_Groove_Work[1] ;
#endif
}

static void groove_edit00_sub( void )
{
	Palette_Init() ;
	Texture_Init() ;
	Work_init_all() ;
	load_init() ;
	camera_init( 3 ) ;
	bg_set( 0 ) ;
	fog_init( 0 ) ;
	light_set( 0 ) ;
	nfInit( 0 ) ;
	scene_file_set( SCENE_GROOVE_EDIT ) ;
	scene_file_set( SCENE_COMMON ) ;
#ifdef HOST_PORT
	host_font_load() ;	/* the EX grooves' names */
#endif
}

/* the menu: edit, save or load a groove, or leave */
static void groove_edit01( void )
{
	Uint16 sw ;

	switch( Sys->r_no_4 ){
	case 0:
		Sys->r_no_4 ++ ;
		Sys->cnt_0 = 30 ;
		screen_fade_set( -1, Sys->cnt_0, SCREEN_FADE_IN ) ;
		Sys->cnt_3 = 0 ;
		gr_menu_set00() ;
		break ;
	case 1:
		Sys->cnt_0 -- ;
		if( Sys->cnt_0 > 0 ) break ;
		Sys->r_no_4 ++ ;
		Sys->cnt_0 = 0 ;
	case 2:
		if( shot_ng_ck_no_snd() ){
			if( Sys->r_no_5 != 3 ){
				cs_snd_can( 0 ) ;
				Sys->r_no_5 = 3 ;
			}
		} else if( shot_ok_ck() ){
			switch( Sys->r_no_5 ){
			case 0:
			case 1:
			case 2:
				gr_menu_set01() ;
				Sys->r_no_4 = 3 ;
				Sys->cnt_0 = 8 ;
				return ;
				break ;
			case 3:
				Sys->cnt_0 = 1 ;
				Sys->r_no_4 = 8 ;
				return ;
			}
		} else if( !Sys->cnt_0 ){
			sw = op_swdata() ;
			if( sw & ( KEY_UP | KEY_DOWN ) ){
				Sys->cnt_0 = 8 ;
				cs_snd_cur( 0 ) ;
				if( sw & KEY_UP ) Sys->r_no_5 -- ;
				if( sw & KEY_DOWN ) Sys->r_no_5 ++ ;
				Sys->r_no_5 = ( Sys->r_no_5 + 4 ) % 4 ;
			}
		} else Sys->cnt_0 -- ;
		break ;
	case 3:
		if( shot_ng_ck() ){
			Sys->r_no_4 = 2 ;
			return ;
		}
		if( shot_ok_ck() ){
			if( Sys->r_no_5 == 1 ){
				if( ( ge_money[0] > 4000 || ge_money[1] > 4000 ) && !OPTION_OPEN( point_free ) ) Sys->r_no_4 = 5 ;
				else if( Sys->r_no_6 != mc_id ){
					Sys->r_no_4 = 4 ;
					edit_yes = 1 ;
				} else Sys->r_no_4 = 6 ;
			} else Sys->r_no_4 = 6 ;
		} else if( !Sys->cnt_0 ){
			sw = op_swdata() ;
			if( sw & ( KEY_UP | KEY_DOWN ) ){
				Sys->cnt_0 = 8 ;
				cs_snd_cur( 0 ) ;
#ifdef HOST_PORT
				ex_move( sw & KEY_UP ? -1 : 1 ) ;
#else
				if( sw & KEY_UP ) mc_id -- ;
				if( sw & KEY_DOWN ) mc_id ++ ;
				mc_id &= 1 ;
#endif
			}
		} else Sys->cnt_0 -- ;
		break ;
	case 4:
		if( shot_ok_ck() ){
			if( edit_yes ) Sys->r_no_4 = 2 ;
			else Sys->r_no_4 = 6 ;
		} else if( shot_ng_ck_no_snd() ){
			cs_snd_can( 0 ) ;
			Sys->r_no_4 = 2 ;
		} else {
			sw = op_swdata() ;
			if( 0 ) sw = 6 ;	/* left out of the build */
			if( sw & ( KEY_LEFT | KEY_RIGHT ) ){
				cs_snd_cur( 0 ) ;
				if( sw & KEY_LEFT ) edit_yes -- ;
				if( sw & KEY_RIGHT ) edit_yes ++ ;
				edit_yes &= 1 ;
			}
		}
		ge_warning_disp( edit_msg[3] ) ;
		yes_no_disp_yu( edit_yes, 292 ) ;
		break ;
	case 5:
		if( shot_ok_ck_no_snd() || shot_ng_ck_no_snd() ){
			cs_snd_can( 0 ) ;
			Sys->r_no_4 = 2 ;
		}
		ge_warning_disp( edit_msg[1] ) ;
		break ;
	case 7:
		Sys->cnt_0 -- ;
		if( Sys->cnt_0 > 0 ) break ;
		Sys->cnt_3 = 1 ;
		Sys->r_no_3 = 2 ;
		Sys->r_no_4 = 0 ;
		Sys->cnt_1 = 0 ;
		break ;
	case 6:
		Sys->r_no_4 ++ ;
		Sys->cnt_0 = 21 ;
		screen_fade_set( -1, 20, SCREEN_FADE_OUT ) ;
		break ;
	case 8:
		Sys->cnt_0 -- ;
		if( Sys->cnt_0 > 0 ) break ;
		Sys->r_no_3 = 3 ;
		Sys->r_no_4 = 0 ;
		break ;
	}
}

/* the menu's choice: edit, save or load */
static void groove_edit02( void )
{
	static void ( *edit_mode_jmp[] )( void ) = { mode_edit, mode_save, mode_load } ;

	edit_mode_jmp[Sys->r_no_5]() ;
}

/* the edit's pages */
static void mode_edit( void )
{
	static void ( *edit_page_jmp[] )( void ) = {
		mode_edit_0000, mode_edit_0001, mode_edit_0002, mode_edit_0003, mode_edit_0004, mode_edit_0005,
		mode_edit_0006, mode_edit_0007, mode_edit_0008, mode_edit_0009,
	} ;

	edit_page_jmp[Sys->r_no_4]() ;
#ifdef HOST_PORT
	if( Sys->r_no_4 >= 1 && Sys->r_no_4 <= 6 ){
		char s[8] ;

		sprintf( s, "EX%d", ex_page * 2 + mc_id + 1 ) ;
		host_outline_text( 566.0f, 36.0f, 3.0f, s, 22.0f, 0 ) ;
	}
#endif
}

/* the gauges' page */
static void mode_edit_0000( void )
{
	Sys->r_no_6 = mc_id ;
#ifdef HOST_PORT
	ex_last = ex_page * 2 + mc_id ;
#endif
	if( Sys->cnt_1 ) Sys->cnt_1 -- ;
	else {
		Sys->r_no_4 ++ ;
		Sys->cnt_1 = 21 ;
		screen_fade_set( -1, Sys->cnt_1, SCREEN_FADE_IN ) ;
		Sys->cnt_3 = 0 ;
		if( ge_gauge[mc_id] < 0 ) ge_gauge[mc_id] = 6 ;
		ge_no = 0 ;
		gr_menu_set02() ;
	}
}

static void mode_edit_0001( void )
{
	Uint16 sw ;

	ge_mes_disp( 0 ) ;
	if( Sys->cnt_1 ){
		Sys->cnt_1 -- ;
		return ;
	}
	if( shot_ng_ck_no_snd() ){
		if( ge_no == ge_gauge[mc_id] ){
			cs_snd_can( 0 ) ;
			ge_money[mc_id] -= gauge_cost[ge_no] ;
			groove_money_limit_ck() ;
			ge_gauge[mc_id] = 6 ;
			return ;
		}
		if( ge_no == 7 ) return ;
		ge_no = 7 ;
		cs_snd_can( 0 ) ;
		return ;
	}
	if( shot_ok_ck() ){
		switch( ge_no ){
		case 7:
			old_ge_r_no = Sys->r_no_4 ;
			Sys->r_no_4 = 6 ;
			break ;
		case 8:
			Sys->r_no_4 = 4 ;
			Sys->cnt_1 = 21 ;
			screen_fade_set( -1, 20, SCREEN_FADE_OUT ) ;
			break ;
		case 9:
			Sys->r_no_4 = 2 ;
			Sys->cnt_1 = 21 ;
			screen_fade_set( -1, 20, SCREEN_FADE_OUT ) ;
			break ;
		default:
			if( ( ge_buyable = possibility_buy_goods( 0, 0 ) ) ) ge_gauge[mc_id] = ge_no ;
			break ;
		}
		return ;
	}
	if( !Sys->cnt_0 ){
		sw = op_swdata() ;
		if( sw & ( KEY_UP | KEY_DOWN ) ){
			if( ge_no > 7 ) return ;
			Sys->cnt_0 = 8 ;
			cs_snd_cur( 0 ) ;
			if( sw & KEY_UP ) ge_no -- ;
			if( sw & KEY_DOWN ) ge_no ++ ;
			ge_no = ( ge_no + 8 ) % 8 ;
			ge_buyable = 1 ;
		} else if( sw & KEY_LEFT ){
			switch( ge_no ){
			case 7:
				cs_snd_cur2( 0 ) ;
				ge_no = 8 ;
				break ;
			case 8:
				cs_snd_cur2( 0 ) ;
				ge_no = 9 ;
				break ;
			case 9:
				cs_snd_cur2( 0 ) ;
				ge_no = 7 ;
				break ;
			}
		} else if( sw & KEY_RIGHT ){
			switch( ge_no ){
			case 7:
				cs_snd_cur2( 0 ) ;
				ge_no = 9 ;
				break ;
			case 8:
				cs_snd_cur2( 0 ) ;
				ge_no = 7 ;
				break ;
			case 9:
				cs_snd_cur2( 0 ) ;
				ge_no = 8 ;
				break ;
			}
		}
	} else Sys->cnt_0 -- ;
}

/* the system's page */
static void mode_edit_0002( void )
{
	if( Sys->cnt_1 ){
		Sys->cnt_1 -- ;
		return ;
	}
	Sys->r_no_4 ++ ;
	Sys->cnt_1 = 21 ;
	screen_fade_set( -1, Sys->cnt_1, SCREEN_FADE_IN ) ;
	ge_no = 0 ;
	gr_menu_set03() ;
}

static void mode_edit_0003( void )
{
	Uint16 sw ;

	ge_mes_disp( 1 ) ;
	if( Sys->cnt_1 ){
		Sys->cnt_1 -- ;
		return ;
	}
	if( shot_ng_ck_no_snd() ){
		if( ge_no == 6 ) return ;
		ge_no = 6 ;
		cs_snd_can( 0 ) ;
		return ;
	}
	if( shot_ok_ck_no_snd() ){
		switch( ge_no ){
		case 6:
			cs_snd_ok( 0 ) ;
			old_ge_r_no = Sys->r_no_4 ;
			Sys->r_no_4 = 6 ;
			break ;
		case 7:
			cs_snd_ok( 0 ) ;
			Sys->r_no_4 = 0 ;
			Sys->cnt_1 = 21 ;
			screen_fade_set( -1, 20, SCREEN_FADE_OUT ) ;
			break ;
		case 8:
			cs_snd_ok( 0 ) ;
			Sys->r_no_4 = 4 ;
			Sys->cnt_1 = 21 ;
			screen_fade_set( -1, 20, SCREEN_FADE_OUT ) ;
			break ;
		default:
			if( ge_sys0_buff[mc_id][ge_no] ){
				if( ( ge_buyable = possibility_buy_goods( 1, -1 ) ) ) ge_sys0_buff[mc_id][ge_no] -- ;
			} else {
				if( ( ge_buyable = possibility_buy_goods( 1, 1 ) ) ) ge_sys0_buff[mc_id][ge_no] ++ ;
			}
			ge_sys0_buff[mc_id][ge_no] &= 1 ;
			break ;
		}
		return ;
	}
	if( !Sys->cnt_0 ){
		sw = op_swdata() ;
		if( sw & ( KEY_UP | KEY_DOWN ) ){
			if( ge_no > 6 ) return ;
			Sys->cnt_0 = 8 ;
			cs_snd_cur( 0 ) ;
			if( sw & KEY_UP ) ge_no -- ;
			if( sw & KEY_DOWN ) ge_no ++ ;
			ge_no = ( ge_no + 7 ) % 7 ;
			ge_buyable = 1 ;
		} else if( sw & ( KEY_LEFT | KEY_RIGHT ) ){
			if( ge_no >= 6 ){
				if( sw & KEY_LEFT ){
					cs_snd_cur2( 0 ) ;
					switch( ge_no ){
					case 6:
						ge_no = 7 ;
						break ;
					case 7:
						ge_no = 8 ;
						break ;
					case 8:
						ge_no = 6 ;
						break ;
					}
				} else if( sw & KEY_RIGHT ){
					cs_snd_cur2( 0 ) ;
					switch( ge_no ){
					case 6:
						ge_no = 8 ;
						break ;
					case 7:
						ge_no = 6 ;
						break ;
					case 8:
						ge_no = 7 ;
						break ;
					}
				}
			} else {
				if( sw & KEY_LEFT ){
					if( ( ge_buyable = possibility_buy_goods( 1, -1 ) ) ) ge_sys0_buff[mc_id][ge_no] -- ;
				}
				if( sw & KEY_RIGHT ){
					if( ( ge_buyable = possibility_buy_goods( 1, 1 ) ) ) ge_sys0_buff[mc_id][ge_no] ++ ;
				}
				ge_sys0_buff[mc_id][ge_no] &= 1 ;
			}
		}
	} else Sys->cnt_0 -- ;
}

/* the sub system's page */
static void mode_edit_0004( void )
{
	if( Sys->cnt_1 ){
		Sys->cnt_1 -- ;
		return ;
	}
	Sys->r_no_4 ++ ;
	Sys->cnt_1 = 21 ;
	screen_fade_set( -1, Sys->cnt_1, SCREEN_FADE_IN ) ;
	Sys->cnt_3 = 0 ;
	ge_no = 0 ;
	gr_menu_set04() ;
}

static void mode_edit_0005( void )
{
	Uint16 sw ;

	ge_mes_disp( 2 ) ;
	if( Sys->cnt_1 ){
		Sys->cnt_1 -- ;
		return ;
	}
	if( shot_ng_ck_no_snd() ){
		if( ge_no != 10 ){
			cs_snd_can( 0 ) ;
			ge_no = 10 ;
		}
		return ;
	}
	if( shot_ok_ck_no_snd() ){
		switch( ge_no ){
		case 10:
			cs_snd_ok( 0 ) ;
			old_ge_r_no = Sys->r_no_4 ;
			Sys->r_no_4 = 6 ;
			break ;
		case 11:
			cs_snd_ok( 0 ) ;
			Sys->r_no_4 = 2 ;
			Sys->cnt_1 = 21 ;
			screen_fade_set( -1, 20, SCREEN_FADE_OUT ) ;
			break ;
		case 12:
			cs_snd_ok( 0 ) ;
			Sys->r_no_4 = 0 ;
			Sys->cnt_1 = 21 ;
			screen_fade_set( -1, 20, SCREEN_FADE_OUT ) ;
			break ;
		default:
			if( ge_sys1_buff[mc_id][ge_no] ){
				if( ( ge_buyable = possibility_buy_goods( 2, -1 ) ) ) ge_sys1_buff[mc_id][ge_no] -- ;
			} else {
				if( ( ge_buyable = possibility_buy_goods( 2, 1 ) ) ) ge_sys1_buff[mc_id][ge_no] ++ ;
			}
			ge_sys1_buff[mc_id][ge_no] &= 1 ;
			subsystem_check() ;
			break ;
		}
		return ;
	}
	if( !Sys->cnt_0 ){
		sw = op_swdata() ;
		if( sw & ( KEY_UP | KEY_DOWN ) ){
			if( ge_no > 10 ) return ;
			Sys->cnt_0 = 8 ;
			cs_snd_cur( 0 ) ;
			if( sw & KEY_UP ) ge_no -- ;
			if( sw & KEY_DOWN ) ge_no ++ ;
			ge_no = ( ge_no + 11 ) % 11 ;
			ge_buyable = 1 ;
		} else if( sw & ( KEY_LEFT | KEY_RIGHT ) ){
			if( ge_no >= 10 ){
				if( sw & KEY_LEFT ){
					cs_snd_cur2( 0 ) ;
					switch( ge_no ){
					case 10:
						ge_no = 11 ;
						break ;
					case 11:
						ge_no = 12 ;
						break ;
					case 12:
						ge_no = 10 ;
						break ;
					}
				} else if( sw & KEY_RIGHT ){
					cs_snd_cur2( 0 ) ;
					switch( ge_no ){
					case 10:
						ge_no = 12 ;
						break ;
					case 11:
						ge_no = 10 ;
						break ;
					case 12:
						ge_no = 11 ;
						break ;
					}
				}
				return ;
			}
			if( sw & KEY_LEFT ){
				if( ( ge_buyable = possibility_buy_goods( 2, -1 ) ) ) ge_sys1_buff[mc_id][ge_no] -- ;
			}
			if( sw & KEY_RIGHT ){
				if( ( ge_buyable = possibility_buy_goods( 2, 1 ) ) ) ge_sys1_buff[mc_id][ge_no] ++ ;
			}
			ge_sys1_buff[mc_id][ge_no] &= 1 ;
			subsystem_check() ;
		}
	} else Sys->cnt_0 -- ;
}

/* the step and the run, and the roll and the dodge, can't both be had: the other one is let go */
static void subsystem_check( void )
{
	switch( ge_no ){
	case 0:
		if( !ge_sys1_buff[mc_id][0] && !ge_sys1_buff[mc_id][1] ){
			ge_sys1_buff[mc_id][1] = 1 ;
			ge_money[mc_id] -= sub_cost[1] ;
		}
		break ;
	case 1:
		if( !ge_sys1_buff[mc_id][0] && !ge_sys1_buff[mc_id][1] ){
			ge_sys1_buff[mc_id][0] = 1 ;
			ge_money[mc_id] -= sub_cost[0] ;
		}
		break ;
	case 2:
		if( !ge_sys1_buff[mc_id][2] && !ge_sys1_buff[mc_id][3] ){
			ge_sys1_buff[mc_id][3] = 1 ;
			ge_money[mc_id] -= sub_cost[3] ;
		}
		break ;
	case 3:
		if( !ge_sys1_buff[mc_id][2] && !ge_sys1_buff[mc_id][3] ){
			ge_sys1_buff[mc_id][2] = 1 ;
			ge_money[mc_id] -= sub_cost[2] ;
		}
		break ;
	}
	groove_money_limit_ck() ;
}

/* back to the menu: warned first when the points are over the network game's limit */
static void mode_edit_0006( void )
{
	if( ge_money[mc_id] > 4000 ){
		edit_yes = 1 ;
		Sys->r_no_4 = 7 ;
	} else Sys->r_no_4 = 8 ;
}

static void mode_edit_0007( void )
{
	char str[128] ;
	char **msg ;

	font_scale_set( 1.0f ) ;
	if( CS_Groove_Work[mc_id].point_free ){
		if( shot_ok_ck() ){
			if( edit_yes ) Sys->r_no_4 = old_ge_r_no ;
			else Sys->r_no_4 = 8 ;
		} else {
			Uint16 sw ;

			sw = op_swdata() ;
			if( sw & ( KEY_LEFT | KEY_RIGHT ) ){
				if( sw & KEY_LEFT ) edit_yes -- ;
				if( sw & KEY_RIGHT ) edit_yes ++ ;
				edit_yes &= 1 ;
			}
		}
		yes_no_disp_yu( edit_yes, 298 ) ;
		msg = edit_msg[0] ;
	} else {
		msg = edit_msg[1] ;
		if( shot_ok_ck_no_snd() || shot_ng_ck_no_snd() ) Sys->r_no_4 = old_ge_r_no ;
	}
	ge_warning_disp( msg ) ;
}

/* the warnings' window */
static void ge_window_set( void )
{
	VEC3 pos ;
	VEC2 cen ;

	pos.x = 110.0f ;
	pos.y = 110.0f ;
	pos.z = 9.7f ;
	cen.x = 320.0f ;
	cen.y = 240.0f ;
	spr_window_set( pos, cen ) ;
}

/* a warning's three lines, each centred */
static void ge_warning_disp( char **msg )
{
	char str[128] ;

	font_scale_set( 1.0f ) ;
	font_col_set( FONT_WHITE ) ;
	strcpy( str, msg[0] ) ;
	font_print( 320 - ( int )strlen( str ) / 2 * 10, 180.0f, 9.7f, str ) ;
	strcpy( str, msg[1] ) ;
	font_print( 320 - ( int )strlen( str ) / 2 * 10, 208.0f, 9.7f, str ) ;
	strcpy( str, msg[2] ) ;
	font_print( 320 - ( int )strlen( str ) / 2 * 10, 236.0f, 9.7f, str ) ;
	ge_window_set() ;
}

/* the pages left for the menu */
static void mode_edit_0008( void )
{
	Sys->r_no_4 ++ ;
	Sys->cnt_1 = 21 ;
	screen_fade_set( -1, 20, SCREEN_FADE_OUT ) ;
}

static void mode_edit_0009( void )
{
	Sys->cnt_1 -- ;
	if( Sys->cnt_1 > 0 ) return ;
	Sys->r_no_3 = 1 ;
	Sys->cnt_3 = 1 ;
	Sys->r_no_4 = 0 ;
}

/* a groove saved to the memory card */
static void mode_save( void )
{
	switch( Sys->r_no_4 ){
	case 0:
		Sys->r_no_4 ++ ;
		if( Sys->r_no_6 != mc_id ){
			copy_buff_to_buff( mc_id, mc_id + 2 ) ;
			restore_groove_work2( Sys->r_no_6, mc_id ) ;
		} else restore_groove_work( mc_id ) ;
		memory_card_move_init() ;
		break ;
	case 1:
		if( !memory_card_move( CARD_GROOVE | CARD_SAVE ) ) break ;
		else {
			Sys->r_no_4 ++ ;
			if( mc_w.result > 0 ){
#ifdef HOST_PORT
				ex_keep( mc_id ) ;
#endif
				copy_groove_work( mc_id ) ;
				edit_old[mc_id] = CS_Groove_Work[mc_id] ;
			} else if( Sys->r_no_6 != mc_id ) copy_buff_to_buff( mc_id + 2, mc_id ) ;
			break ;
		}
	case 2:
		Sys->r_no_4 ++ ;
		groove_edit00_sub() ;
		break ;
	case 3:
		if( LoadBusyCheck() ) break ;
		else {
			Sys->r_no_3 = 1 ;
			Sys->r_no_4 = 0 ;
			edit_back = 0 ;
			break ;
		}
	}
}

/* a groove loaded from the memory card */
static void mode_load( void )
{
	switch( Sys->r_no_4 ){
	case 0:
		Sys->r_no_4 ++ ;
		memory_card_move_init() ;
	case 1:
		if( !memory_card_move( CARD_GROOVE | CARD_LOAD ) ) break ;
		else {
			Sys->r_no_4 ++ ;
			if( mc_w.result > 0 ){
				copy_groove_work( mc_id ) ;
				edit_old[mc_id] = CS_Groove_Work[mc_id] ;
			}
			break ;
		}
	case 2:
		Sys->r_no_4 ++ ;
		groove_edit00_sub() ;
		break ;
	case 3:
		if( LoadBusyCheck() ) break ;
		else {
			Sys->r_no_4 ++ ;
			Sys->r_no_3 = 1 ;
			Sys->r_no_4 = 0 ;
			edit_back = 0 ;
			break ;
		}
	}
}

/* leaving: warned first if a groove changed since it was read */
static void groove_edit03( void )
{
	char str[128] ;
	Sint8 flag ;
	Sint8 i ;
	Uint16 sw ;

	switch( Sys->r_no_4 ){
	case 0:
		for( flag = 0, i = 0 ; i < 2 ; i ++ ){
			if( CS_Groove_Work[i].gauge != edit_old[i].gauge ){
				flag = 1 ;
				break ;
			}
			if( CS_Groove_Work[i].block != edit_old[i].block ){
				flag = 1 ;
				break ;
			}
			if( CS_Groove_Work[i].just != edit_old[i].just ){
				flag = 1 ;
				break ;
			}
			if( CS_Groove_Work[i].chain != edit_old[i].chain ){
				flag = 1 ;
				break ;
			}
			if( CS_Groove_Work[i].air_chain != edit_old[i].air_chain ){
				flag = 1 ;
				break ;
			}
			if( CS_Groove_Work[i].sp_cancel != edit_old[i].sp_cancel ){
				flag = 1 ;
				break ;
			}
			if( CS_Groove_Work[i].nm_cancel != edit_old[i].nm_cancel ){
				flag = 1 ;
				break ;
			}
			if( CS_Groove_Work[i].step != edit_old[i].step ){
				flag = 1 ;
				break ;
			}
			if( CS_Groove_Work[i].run != edit_old[i].run ){
				flag = 1 ;
				break ;
			}
			if( CS_Groove_Work[i].roll != edit_old[i].roll ){
				flag = 1 ;
				break ;
			}
			if( CS_Groove_Work[i].dodge != edit_old[i].dodge ){
				flag = 1 ;
				break ;
			}
			if( CS_Groove_Work[i].gc_attack != edit_old[i].gc_attack ){
				flag = 1 ;
				break ;
			}
			if( CS_Groove_Work[i].gc_move != edit_old[i].gc_move ){
				flag = 1 ;
				break ;
			}
			if( CS_Groove_Work[i].air_guard != edit_old[i].air_guard ){
				flag = 1 ;
				break ;
			}
			if( CS_Groove_Work[i].small_jump != edit_old[i].small_jump ){
				flag = 1 ;
				break ;
			}
			if( CS_Groove_Work[i].late_up != edit_old[i].late_up ){
				flag = 1 ;
				break ;
			}
			if( CS_Groove_Work[i].down_recover != edit_old[i].down_recover ){
				flag = 1 ;
				break ;
			}
		}
		if( flag ){
			Sys->r_no_4 ++ ;
			edit_yes = 1 ;
			if( 0 ) edit_yes = 1 ;	/* left out of the build */
			if( 0 ) edit_yes = 2 ;	/* left out of the build */
		} else Sys->r_no_4 = 2 ;
		break ;
	case 1:
		font_scale_set( 1.0f ) ;
		if( shot_ok_ck() ){
			if( edit_yes ){
				Sys->r_no_3 = 1 ;
				Sys->r_no_4 = 2 ;
				Sys->cnt_0 = 0 ;
			} else Sys->r_no_4 ++ ;
		} else {
			sw = op_swdata() ;
			if( sw & ( KEY_LEFT | KEY_RIGHT ) ){
				if( sw & KEY_LEFT ) edit_yes -- ;
				if( sw & KEY_RIGHT ) edit_yes ++ ;
				edit_yes &= 1 ;
			}
		}
		yes_no_disp_yu( edit_yes, 298 ) ;
		ge_warning_disp( edit_msg[2] ) ;
		break ;
	case 2:
		Sys->r_no_3 = 4 ;
		Sys->cnt_0 = 60 ;
		Sys->r_no_4 = 0 ;
		break ;
	}
}

static void groove_edit04( void )
{
	if( Sys->cnt_0 == 31 ){
		screen_fade_set( -1, 30, SCREEN_FADE_OUT ) ;
		Sys->r_no_3 = 5 ;
	}
	Sys->cnt_0 -- ;
}

/* back to the mode menu */
static void groove_edit05( void )
{
	Sys->cnt_0 -- ;
	if( Sys->cnt_0 > 0 ) return ;
	Sys->r_no_1 = 0 ;
	Work_chain_init( 5 ) ;
#ifdef HOST_PORT
	ex_commit() ;
	ex_show( 0 ) ;	/* the two places as the card has them */
#else
	restore_groove_work( 2 ) ;
#endif
	demo_exit_sub() ;
}

/* a groove read into the edit */
static void copy_gr_sub( Sint8 no )
{
	ge_gauge[no] = CS_Groove_Work[no].gauge ;
	ge_money[no] = CS_Groove_Work[no].point ;
	ge_sys0_buff[no][0] = CS_Groove_Work[no].block ^ 1 ;
	ge_sys0_buff[no][1] = CS_Groove_Work[no].just ^ 1 ;
	ge_sys0_buff[no][2] = CS_Groove_Work[no].chain ^ 1 ;
	ge_sys0_buff[no][3] = CS_Groove_Work[no].air_chain ^ 1 ;
	ge_sys0_buff[no][4] = CS_Groove_Work[no].sp_cancel ^ 1 ;
	ge_sys0_buff[no][5] = CS_Groove_Work[no].nm_cancel ^ 1 ;
	ge_sys0_buff[no][6] = CS_Groove_Work[no].gauge ;
	ge_sys1_buff[no][0] = CS_Groove_Work[no].step ^ 1 ;
	ge_sys1_buff[no][1] = CS_Groove_Work[no].run ^ 1 ;
	ge_sys1_buff[no][2] = CS_Groove_Work[no].roll ^ 1 ;
	ge_sys1_buff[no][3] = CS_Groove_Work[no].dodge ^ 1 ;
	ge_sys1_buff[no][4] = CS_Groove_Work[no].gc_attack ^ 1 ;
	ge_sys1_buff[no][5] = CS_Groove_Work[no].gc_move ^ 1 ;
	ge_sys1_buff[no][6] = CS_Groove_Work[no].air_guard ^ 1 ;
	ge_sys1_buff[no][7] = CS_Groove_Work[no].small_jump ^ 1 ;
	ge_sys1_buff[no][8] = CS_Groove_Work[no].late_up ^ 1 ;
	ge_sys1_buff[no][9] = CS_Groove_Work[no].down_recover ^ 1 ;
	if( CS_Option_Work.point_free ) CS_Groove_Work[no].point_free = 1 ;
	else CS_Groove_Work[no].point_free = 0 ;
}

/* a groove, or with 2 both */
static void copy_groove_work( Sint8 no )
{
	ge_buyable = 1 ;
	switch( no ){
	case 0:
	case 1:
		copy_gr_sub( no ) ;
		break ;
	case 2:
		copy_gr_sub( 0 ) ;
		copy_gr_sub( 1 ) ;
		break ;
	}
}

/* the edit written back to a groove */
static void restore_gr_sub( Sint8 from, Sint8 to )
{
	CS_Groove_Work[to].gauge = ge_gauge[from] ;
	CS_Groove_Work[to].point = ge_money[from] ;
	CS_Groove_Work[to].block = ge_sys0_buff[from][0] ^ 1 ;
	CS_Groove_Work[to].just = ge_sys0_buff[from][1] ^ 1 ;
	CS_Groove_Work[to].chain = ge_sys0_buff[from][2] ^ 1 ;
	CS_Groove_Work[to].air_chain = ge_sys0_buff[from][3] ^ 1 ;
	CS_Groove_Work[to].sp_cancel = ge_sys0_buff[from][4] ^ 1 ;
	CS_Groove_Work[to].nm_cancel = ge_sys0_buff[from][5] ^ 1 ;
	CS_Groove_Work[to].step = ge_sys1_buff[from][0] ^ 1 ;
	CS_Groove_Work[to].run = ge_sys1_buff[from][1] ^ 1 ;
	CS_Groove_Work[to].roll = ge_sys1_buff[from][2] ^ 1 ;
	CS_Groove_Work[to].dodge = ge_sys1_buff[from][3] ^ 1 ;
	CS_Groove_Work[to].gc_attack = ge_sys1_buff[from][4] ^ 1 ;
	CS_Groove_Work[to].gc_move = ge_sys1_buff[from][5] ^ 1 ;
	CS_Groove_Work[to].air_guard = ge_sys1_buff[from][6] ^ 1 ;
	CS_Groove_Work[to].small_jump = ge_sys1_buff[from][7] ^ 1 ;
	CS_Groove_Work[to].late_up = ge_sys1_buff[from][8] ^ 1 ;
	CS_Groove_Work[to].down_recover = ge_sys1_buff[from][9] ^ 1 ;
	if( CS_Option_Work.point_free ) CS_Groove_Work[to].point_free = 1 ;
	else CS_Groove_Work[to].point_free = 0 ;
}

/* a groove's edit written back, or with 2 both */
static void restore_groove_work( Sint8 no )
{
	ge_buyable = 1 ;
	switch( no ){
	case 0:
	case 1:
		restore_gr_sub( no, no ) ;
		break ;
	case 2:
		restore_gr_sub( 0, 0 ) ;
		restore_gr_sub( 1, 1 ) ;
		break ;
	}
}

static void restore_groove_work2( Sint16 from, Sint8 to )
{
	ge_buyable = 1 ;
	restore_gr_sub( from, to ) ;
}

/* a groove's abilities copied to another's */
static void copy_buff_to_buff( Sint8 from, Sint8 to )
{
	int i ;

	for( i = 0 ; i < 7 ; i ++ ) ge_sys0_buff[to][i] = ge_sys0_buff[from][i] ;
	for( i = 0 ; i < 10 ; i ++ ) ge_sys1_buff[to][i] = ge_sys1_buff[from][i] ;
}

/* the choice the cursor is on bought, or let go, on a page: 1 if done */
static Sint8 possibility_buy_goods( Sint8 page, Sint8 dir )
{
	Sint16 *cost ;
	Sint16 point ;
	Sint8 flag ;
	Sint8 done ;

	done = 0 ;
	cost = &edit_cost[page][ge_no] ;
	switch( page ){
	case 0:
		flag = ge_no ;
		break ;
	case 1:
		flag = ge_sys0_buff[mc_id][ge_no] + dir ;
		flag &= 1 ;
		break ;
	case 2:
		flag = ge_sys1_buff[mc_id][ge_no] + dir ;
		flag &= 1 ;
		break ;
	}
	point = ge_money[mc_id] + *cost ;
	if( !page ){
		if( ge_no == ge_gauge[mc_id] ){
			ge_money[mc_id] -= gauge_cost[ge_gauge[mc_id]] ;
			ge_gauge[mc_id] = 6 ;
		} else {
			ge_money[mc_id] = point ;
			if( ge_gauge[mc_id] >= 0 ) ge_money[mc_id] -= gauge_cost[ge_gauge[mc_id]] ;
			done = 1 ;
		}
	} else {
		if( !flag ) ge_money[mc_id] = point ;
		else ge_money[mc_id] -= *cost ;
		done = 1 ;
		if( 0 ) done = 1 ;	/* left out of the build */
	}
	if( done ){
		if( page ) cs_snd_cur2( 0 ) ;
		else cs_snd_ok( 0 ) ;
	}
	groove_money_limit_ck() ;
	return done ;
}

/* the points kept from 0 to 29999 */
static void groove_money_limit_ck( void )
{
	if( ge_money[mc_id] > 30000 ) ge_money[mc_id] = 29999 ;
	else if( ge_money[mc_id] < 0 ) ge_money[mc_id] = 0 ;
}

/* 1 when a groove's points let it be used in a network game */
int ex_usable_check( EDIT_GROOVE *gr )
{
	if( gr->point > 4000 ) return 0 ;
	return 1 ;
}

/****************************************************************/
/*			The edit's works									*/
/****************************************************************/
void gr_edit_move( PLAYER_WORK *w )
{
	static void ( *edit_obj_jmp[] )( PLAYER_WORK *w ) = {
		ge_model_000, ge_model_001, ge_model_002, ge_model_003, ge_model_004, ge_model_005, ge_model_006, ge_model_007,
		ge_model_008, ge_model_009, ge_model_010, ge_model_011, ge_model_012, ge_model_013, ge_model_014, ge_model_015,
		ge_model_016, ge_model_016, ge_model_018, ge_model_019, ge_model_020,
	} ;

	edit_obj_jmp[MENU_WK( w )->type]( w ) ;
}

/* shown until the menu is done */
void ge_model_000( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 1 ;
	case 1:
		op_dead_check( w ) ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* a choice of the menu (item), lit while the cursor is on it */
void ge_model_001( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		MENU_WK( w )->no = Sys->r_no_5 ;
		if( MENU_WK( w )->item == Sys->r_no_5 ) w->col = op_argb_tbl[7] ;
		else w->col = op_argb_tbl[5] ;
	case 1:
		if( op_dead_check( w ) ) break ;
		if( MENU_WK( w )->no == Sys->r_no_5 ) break ;
		w->routine_0 ++ ;
		w->timer0 = 6 ;
		MENU_WK( w )->no = Sys->r_no_5 ;
		break ;
	case 2:
		if( op_dead_check( w ) ) break ;
		w->timer0 -- ;
		if( w->timer0 > 0 ) break ;
		w->routine_0 = 1 ;
		if( MENU_WK( w )->item == Sys->r_no_5 ) w->col = op_argb_tbl[7] ;
		else w->col = op_argb_tbl[5] ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* the menu's cursor */
void ge_model_002( PLAYER_WORK *w )
{
	static Float pos_y[4] = { 0.0f, -30.0f, -60.0f, -90.0f } ;

	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		MENU_WK( w )->no = Sys->r_no_5 ;
		w->pos.x = 0.0f ;
		w->pos.y = pos_y[Sys->r_no_5] ;
		w->pos.z = 0.0f ;
	case 1:
		if( op_dead_check( w ) ) break ;
		if( MENU_WK( w )->no == Sys->r_no_5 ) break ;
		w->routine_0 ++ ;
		w->timer0 = 6 ;
		MENU_WK( w )->no = Sys->r_no_5 ;
		break ;
	case 2:
		if( op_dead_check( w ) ) break ;
		w->timer0 -- ;
		if( w->timer0 > 0 ) break ;
		w->routine_0 = 1 ;
		w->pos.y = pos_y[Sys->r_no_5] ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* the menu's choice spun in beside it, then turning */
void ge_model_003( PLAYER_WORK *w )
{
	static Float pos_y[4] = { 35.0f, 9.0f, -18.0f, -44.0f } ;

	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		w->draw_type |= OBJ_ROT_X | OBJ_ROT_Y ;
		w->rot.x = 360.0f ;
		w->rot.y = 360.0f ;
		w->timer0 = 10 ;
		w->acc.x = w->rot.x / w->timer0 ;
		w->acc.y = w->rot.y / w->timer0 ;
		w->pos.x = 50.0f ;
		w->pos.y = 30.0f ;
		w->pos.z = 150.0f ;
		w->spd.x = -70.0f ;
		w->spd.y = pos_y[Sys->r_no_5] ;
		w->spd.z = -100.0f ;
		w->spd.x = ( w->spd.x - w->pos.x ) / w->timer0 ;
		w->spd.y = ( w->spd.y - w->pos.y ) / w->timer0 ;
		w->spd.z = ( w->spd.z - w->pos.z ) / w->timer0 ;
	case 1:
		if( op_dead_check( w ) ) break ;
		w->timer0 -- ;
		if( w->timer0 < 0 ){
			w->routine_0 ++ ;
			w->rot.x = w->rot.y = 0.0f ;
			w->timer1 = 0 ;
			w->pos.z = -100.0f ;
			break ;
		}
		w->rot.x = w->rot.x - w->acc.x ;
		w->rot.y = w->rot.y - w->acc.y ;
		w->pos.x = w->pos.x + w->spd.x ;
		w->pos.y = w->pos.y + w->spd.y ;
		w->pos.z = w->pos.z + w->spd.z ;
		break ;
	case 2:
		if( op_dead_check( w ) ) break ;
		w->timer1 += 4 ;
		if( w->timer1 > 360 ) w->timer1 = 0 ;
		w->rot.x = w->timer1 * 2 ;
		w->rot.y = w->timer1 ;
		w->pos.y = pos_y[Sys->r_no_5] ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* 1, with the work ended, once the menu has left the choice of groove */
static int ex_sel_dead_check( PLAYER_WORK *w )
{
	if( Sys->r_no_4 != 3 ){
		w->routine_0 = 99 ;
		w->in_screen = 0 ;
		return 1 ;
	}
	return 0 ;
}

/* a groove to choose (item), lit while the cursor is on it */
void ge_model_004( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		MENU_WK( w )->no = mc_id ;
		if( MENU_WK( w )->item == mc_id ) w->col = op_argb_tbl[7] ;
		else w->col = op_argb_tbl[5] ;
	case 1:
		if( ex_sel_dead_check( w ) ) break ;
		if( MENU_WK( w )->no == mc_id ) break ;
		w->routine_0 ++ ;
		w->timer0 = 6 ;
		MENU_WK( w )->no = mc_id ;
		break ;
	case 2:
		if( ex_sel_dead_check( w ) ) break ;
		w->timer0 -- ;
		if( w->timer0 > 0 ) break ;
		w->routine_0 = 1 ;
		if( MENU_WK( w )->item == mc_id ) w->col = op_argb_tbl[7] ;
		else w->col = op_argb_tbl[5] ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
#ifdef HOST_PORT	/* the picker's rows, box and cursor are drawn as one list of the eight instead */
	if( w->rate_x == 11 || w->rate_x == 12 ){
		w->in_screen = 0 ;
		if( w->rate_x == 11 && w->routine_0 != 99 ) ex_list_disp() ;
	}
#endif
}

/* the grooves' cursor */
void ge_model_005( PLAYER_WORK *w )
{
	static Float pos_y[2] = { 0.0f, -3.5f } ;

	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		MENU_WK( w )->no = mc_id ;
		w->pos.y = pos_y[mc_id] ;
	case 1:
		if( ex_sel_dead_check( w ) ) break ;
		if( MENU_WK( w )->no == mc_id ) break ;
		w->routine_0 ++ ;
		w->timer0 = 6 ;
		MENU_WK( w )->no = mc_id ;
		break ;
	case 2:
		if( ex_sel_dead_check( w ) ) break ;
		w->timer0 -- ;
		if( w->timer0 > 0 ) break ;
		w->routine_0 = 1 ;
		w->pos.y = pos_y[mc_id] ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
#ifdef HOST_PORT
	w->in_screen = 0 ;
#endif
}

/* the groove chosen spun in beside them, then turning */
void ge_model_006( PLAYER_WORK *w )
{
	static Float pos_y[2] = { -1.2f, -4.5f } ;

	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		w->draw_type |= OBJ_ROT_X | OBJ_ROT_Y ;
		w->rot.x = 360.0f ;
		w->rot.y = 360.0f ;
		w->timer0 = 10 ;
		w->acc.x = w->rot.x / w->timer0 ;
		w->acc.y = w->rot.y / w->timer0 ;
		w->pos.x = 50.0f ;
		w->pos.y = 30.0f ;
		w->pos.z = 150.0f ;
		w->spd.x = -6.5f ;
		w->spd.y = pos_y[mc_id] ;
		w->spd.z = -13.0f ;
		w->spd.x = ( w->spd.x - w->pos.x ) / w->timer0 ;
		w->spd.y = ( w->spd.y - w->pos.y ) / w->timer0 ;
		w->spd.z = ( w->spd.z - w->pos.z ) / w->timer0 ;
	case 1:
		if( ex_sel_dead_check( w ) ) break ;
		w->timer0 -- ;
		if( w->timer0 < 0 ){
			w->routine_0 ++ ;
			w->rot.x = w->rot.y = 0.0f ;
			w->timer1 = 0 ;
			w->pos.z = -13.0f ;
			break ;
		}
		w->rot.x = w->rot.x - w->acc.x ;
		w->rot.y = w->rot.y - w->acc.y ;
		w->pos.x = w->pos.x + w->spd.x ;
		w->pos.y = w->pos.y + w->spd.y ;
		w->pos.z = w->pos.z + w->spd.z ;
		break ;
	case 2:
		if( ex_sel_dead_check( w ) ) break ;
		w->timer1 += 4 ;
		if( w->timer1 > 360 ) w->timer1 = 0 ;
		w->rot.x = w->timer1 * 2 ;
		w->rot.y = w->timer1 ;
		w->pos.y = pos_y[mc_id] ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
#ifdef HOST_PORT
	w->in_screen = 0 ;
#endif
}

/* shown while the grooves are chosen */
void ge_model_007( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 1 ;
	case 1:
		ex_sel_dead_check( w ) ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
#ifdef HOST_PORT
	w->in_screen = 0 ;
#endif
}

/* 1, with the work ended, once the menu is done or has gone to one of the page's ends, the steps rate_gx and rate_gy */
static int edit_dead_check( PLAYER_WORK *w )
{
	if( op_dead_check( w ) ) return 1 ;
	if( Sys->r_no_4 == ( Sint8 )w->rate_gx || Sys->r_no_4 == ( Sint8 )w->rate_gy ){	/* steps, Sint8 like r_no_4 */
		w->routine_0 = 99 ;
		w->in_screen = 0 ;
		return 1 ;
	}
	return 0 ;
}

/* shown while its page is */
void ge_model_008( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 1 ;
	case 1:
		edit_dead_check( w ) ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* the page's cursor (timer2 the page): on a choice, or on the moves under them */
void ge_model_009( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		MENU_WK( w )->no = ge_no ;
		w->draw_type |= OBJ_SCALE | OBJ_TRNSL ;
		w->scale.x = 1.0f ;
		w->col.a = 1.0f ;
		w->rate_y = 0 ;
		if( !w->utimer ) w->scale.y = 0.95f ;
		else w->scale.y = 1.0f ;
		w->scale.z = 1.0f ;
		ge_model_009_sub( w ) ;
	case 1:
		if( edit_dead_check( w ) ) break ;
		if( MENU_WK( w )->no != ge_no ){
			w->routine_0 ++ ;
			w->timer0 = 6 ;
			MENU_WK( w )->no = ge_no ;
			break ;
		}
		ge_model_009_flash( w ) ;
		break ;
	case 2:
		if( edit_dead_check( w ) ) break ;
		w->timer0 -- ;
		if( w->timer0 > 0 ) break ;
		w->routine_0 = 1 ;
		ge_model_009_sub( w ) ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* the cursor's model, size and place for the choice it is on */
static void ge_model_009_sub( PLAYER_WORK *w )
{
	static VEC2 pos_tbl[3][13] = {
		{
			{ 0.0f, 7.7f }, { 0.0f, -4.08f }, { 0.0f, -15.87f }, { 0.0f, -27.65f }, { 0.0f, -39.43f },
			{ 0.0f, -51.22f }, { 0.0f, -63.0f }, { 2.7777f, 2.05f }, { 0.0f, 0.0f }, { 8.54f, 0.0f },
			{ 0.0f, 0.0f }, { 0.0f, 0.0f }, { 0.0f, 0.0f },
		}, {
			{ 0.0f, 0.0f }, { 0.0f, -12.5f }, { 0.0f, -25.0f }, { 0.0f, -37.5f }, { 0.0f, -50.0f },
			{ 0.0f, -62.5f }, { 2.7777f, 2.05f }, { 0.0f, 0.0f }, { 8.54f, 0.0f }, { 0.0f, 0.0f },
			{ 0.0f, 0.0f }, { 0.0f, 0.0f }, { 0.0f, 0.0f },
		}, {
			{ 0.0f, 0.0f }, { 0.0f, -7.76f }, { 0.0f, -15.52f }, { 0.0f, -23.28f }, { 0.0f, -31.04f },
			{ 0.0f, -38.8f }, { 0.0f, -46.56f }, { 0.0f, -54.32f }, { 0.0f, -62.08f }, { 0.0f, -69.84f },
			{ 2.7777f, 2.05f }, { 0.0f, 0.0f }, { 8.54f, 0.0f },
		},
	} ;
	Sint8 n ;

	if( ge_no >= ge_018_ge[w->utimer] ) n = ge_no - ge_018_ge[w->utimer] + 1 ;
	else n = 0 ;
	if( n ){
		if( w->rate_x != 17 ){
			w->rate_x = 17 ;
			w->obj_no = w->rate_x ;
			w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		}
		if( n == 1 ){
			w->scale.x = 0.65f ;
			w->scale.y = 1.5f ;
		} else {
			w->scale.x = 1.0f ;
			w->scale.y = 1.0f ;
		}
		w->pos.z = 0.0f ;
	} else {
		switch( w->utimer ){
		case 0:
		case 1:
			if( w->rate_x != 23 ){
				w->rate_x = 23 ;
				w->obj_no = w->rate_x ;
				w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
			}
			w->pos.z = -113.4f ;
			break ;
		case 2:
			if( w->rate_x != 37 ){
				w->rate_x = 37 ;
				w->obj_no = w->rate_x ;
				w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
			}
			w->pos.z = -113.0f ;
			break ;
		}
		w->scale.x = 1.0f ;
		if( !w->utimer ) w->scale.y = 0.95f ;
		else w->scale.y = 1.0f ;
		w->col.a = 1.0f ;
	}
	w->pos.x = pos_tbl[w->utimer][ge_no].x ;
	w->pos.y = pos_tbl[w->utimer][ge_no].y ;
}

/* the cursor flashed while on the moves: slowly once its page is chosen */
static void ge_model_009_flash( PLAYER_WORK *w )
{
	static Sint8 sel_step[4] = { 1, 3, 5, 0 } ;
	int time ;

	if( ge_no >= ge_018_ge[w->utimer] ){
		w->rate_y ++ ;
		if( Sys->r_no_4 != sel_step[w->utimer] ) time = 10 ;
		else time = 30 ;
		if( w->rate_y < time ) w->col.a = nlSin( DEG_ANG( 180.0f / time * w->rate_y ) ) ;
		else w->rate_y = 0 ;
	} else w->rate_y = 0 ;
}

/* the page's title spun in, then turning */
void ge_model_010( PLAYER_WORK *w )
{
	static Float to_tbl[3][2] = { { -75.0f, -100.0f }, { -79.5f, -100.0f }, { -71.0f, -90.0f } } ;
	static Float y_tbl[3][13] = {
		{ 46.2f, 35.83f, 25.47f, 15.1f, 4.73f, -5.63f, -16.0f, 100.0f, 100.0f, 100.0f, 0.0f, 0.0f, 0.0f },
		{ 41.8f, 31.0f, 19.8f, 8.8f, -2.0f, -13.0f, 100.0f, 100.0f, 100.0f, 0.0f, 0.0f, 0.0f, 0.0f },
		{ 42.2f, 36.0f, 29.8f, 23.6f, 17.4f, 11.2f, 5.0f, -1.2f, -7.4f, -13.6f, 100.0f, 100.0f, 100.0f },
	} ;

	Float s ;	/* the size, by the kind of page */

	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		w->draw_type |= OBJ_ROT_X | OBJ_ROT_Y ;
		switch( w->utimer ){
		case 0:
			w->draw_type |= OBJ_SCALE ;
			s = 0.95f ;
			w->scale.y = w->scale.x = s ;
			break ;
		case 1:
			w->draw_type |= OBJ_SCALE ;
			s = 0.8f ;
			w->scale.y = w->scale.x = s ;
			break ;
		case 2:
			s = 1.0f ;
			w->scale.y = w->scale.x = s ;
			break ;
		}
		w->rot.x = 360.0f ;
		w->rot.y = 360.0f ;
		w->timer0 = 10 ;
		w->acc.x = w->rot.x / w->timer0 ;
		w->acc.y = w->rot.y / w->timer0 ;
		w->pos.x = 50.0f ;
		w->pos.y = 30.0f ;
		w->pos.z = 150.0f ;
		w->spd.x = to_tbl[w->utimer][0] ;
		w->spd.y = y_tbl[w->utimer][ge_no] ;
		w->spd.z = to_tbl[w->utimer][1] ;
		w->spd.x = ( w->spd.x - w->pos.x ) / w->timer0 ;
		w->spd.y = ( w->spd.y - w->pos.y ) / w->timer0 ;
		w->spd.z = ( w->spd.z - w->pos.z ) / w->timer0 ;
	case 1:
		if( edit_dead_check( w ) ) break ;
		w->timer0 -- ;
		if( w->timer0 < 0 ){
			w->routine_0 ++ ;
			w->rot.x = w->rot.y = 0.0f ;
			w->timer1 = 0 ;
			break ;
		}
		w->rot.x = w->rot.x - w->acc.x ;
		w->rot.y = w->rot.y - w->acc.y ;
		w->pos.x = w->pos.x + w->spd.x ;
		w->pos.y = w->pos.y + w->spd.y ;
		w->pos.z = w->pos.z + w->spd.z ;
		break ;
	case 2:
		if( edit_dead_check( w ) ) break ;
		w->timer1 += 4 ;
		if( w->timer1 > 360 ) w->timer1 = 0 ;
		w->rot.x = w->timer1 * 2 ;
		w->rot.y = w->timer1 ;
		w->pos.y = y_tbl[w->utimer][ge_no] ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* a choice of a page (item): lit under the cursor; on the gauges', the gauge had shown too */
void ge_model_011( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		MENU_WK( w )->no = ge_no ;
		w->routine_1 = 0 ;
		if( MENU_WK( w )->item == ge_no ) w->col = op_argb_tbl[7] ;
		else w->col = op_argb_tbl[5] ;
		switch( w->utimer ){
		case 0:
			if( MENU_WK( w )->item == 9 ) w->pos.x = 8.54f ;
			break ;
		case 1:
			if( MENU_WK( w )->item == 8 ) w->pos.x = 8.54f ;
			break ;
		case 2:
			if( MENU_WK( w )->item == 12 ) w->pos.x = 8.54f ;
			break ;
		}
	case 1:
		if( edit_dead_check( w ) ) break ;
		if( MENU_WK( w )->no != ge_no ){
			w->routine_0 ++ ;
			w->timer0 = 6 ;
			MENU_WK( w )->no = ge_no ;
			break ;
		}
		if( !w->utimer ){
			if( MENU_WK( w )->item == ge_no ){
				if( ge_gauge[mc_id] == MENU_WK( w )->item ) op_item_flash_sub( w ) ;
				else w->col = op_argb_tbl[7] ;
			} else if( ge_gauge[mc_id] == MENU_WK( w )->item ) w->col = op_argb_tbl[8] ;
			else w->col = op_argb_tbl[5] ;
		}
		break ;
	case 2:
		if( edit_dead_check( w ) ) break ;
		w->timer0 -- ;
		if( w->timer0 > 0 ) break ;
		w->routine_0 = 1 ;
		if( !w->utimer ){
			if( MENU_WK( w )->item == ge_no ){
				if( ge_gauge[mc_id] == MENU_WK( w )->item ) op_item_flash_sub( w ) ;
				else w->col = op_argb_tbl[7] ;
			} else if( ge_gauge[mc_id] == MENU_WK( w )->item ) w->col = op_argb_tbl[8] ;
			else w->col = op_argb_tbl[5] ;
		} else if( MENU_WK( w )->item == ge_no ) w->col = op_argb_tbl[7] ;
		else w->col = op_argb_tbl[5] ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* a system ability's on or off (unk_00) for its choice (item): lit under the cursor, and as had */
static void ge_model_012_sub( PLAYER_WORK *w )
{
	if( MENU_WK( w )->item == ge_no ){
		if( ge_sys0_buff[mc_id][ge_no] == MENU_WK( w )->no ) op_item_flash_sub( w ) ;
		else w->col = op_argb_tbl[7] ;
	} else if( ge_sys0_buff[mc_id][MENU_WK( w )->item] == MENU_WK( w )->no ) w->col = op_argb_tbl[8] ;
	else w->col = op_argb_tbl[5] ;
}

void ge_model_012( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		MENU_WK( w )->sub = ge_no ;
		w->routine_1 = 0 ;
		w->timer1 = 0 ;
	case 1:
		if( edit_dead_check( w ) ) break ;
		if( ( Sint8 )MENU_WK( w )->sub != ge_no ){	/* the cursor it last saw */
			w->routine_0 ++ ;
			w->timer0 = 6 ;
			MENU_WK( w )->sub = ge_no ;
			break ;
		}
		ge_model_012_sub( w ) ;
		break ;
	case 2:
		if( edit_dead_check( w ) ) break ;
		w->timer0 -- ;
		if( w->timer0 > 0 ) break ;
		w->routine_0 = 1 ;
		w->routine_1 = 0 ;
		ge_model_012_sub( w ) ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* a sub system ability's on or off, the same */
static void ge_model_013_sub( PLAYER_WORK *w )
{
	if( MENU_WK( w )->item == ge_no ){
		if( ge_sys1_buff[mc_id][ge_no] == MENU_WK( w )->no ) op_item_flash_sub( w ) ;
		else w->col = op_argb_tbl[7] ;
	} else if( ge_sys1_buff[mc_id][MENU_WK( w )->item] == MENU_WK( w )->no ) w->col = op_argb_tbl[8] ;
	else w->col = op_argb_tbl[5] ;
}

void ge_model_013( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		MENU_WK( w )->sub = ge_no ;
		w->routine_1 = 0 ;
		w->timer1 = 0 ;
	case 1:
		if( edit_dead_check( w ) ) break ;
		if( ( Sint8 )MENU_WK( w )->sub != ge_no ){	/* the cursor it last saw */
			w->routine_0 ++ ;
			w->timer0 = 6 ;
			MENU_WK( w )->sub = ge_no ;
			break ;
		}
		ge_model_013_sub( w ) ;
		break ;
	case 2:
		if( edit_dead_check( w ) ) break ;
		w->timer0 -- ;
		if( w->timer0 > 0 ) break ;
		w->routine_0 = 1 ;
		w->routine_1 = 0 ;
		ge_model_013_sub( w ) ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* a sub system ability's mark, opened while it is had */
void ge_model_014( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		MENU_WK( w )->sub = ge_no ;
		w->draw_type |= OBJ_SCALE ;
		w->scale.x = 1.0f ;
		w->scale.y = 0.0f ;
		w->scale.z = 1.0f ;
	case 1:
		if( edit_dead_check( w ) ) break ;
		if( ge_sys1_buff[mc_id][MENU_WK( w )->item] ) break ;
		else {
			w->routine_0 ++ ;
			w->timer0 = 10 ;
			w->spd.y = 1.0f / w->timer0 ;
			break ;
		}
	case 2:
		if( edit_dead_check( w ) ) break ;
		w->timer0 -- ;
		if( w->timer0 < 0 ){
			w->routine_0 ++ ;
			break ;
		}
		w->scale.y = w->scale.y + w->spd.y ;
		break ;
	case 3:
		if( edit_dead_check( w ) ) break ;
		if( ge_sys1_buff[mc_id][MENU_WK( w )->item] ){
			w->routine_0 ++ ;
			w->timer0 = 10 ;
			w->spd.y = -1.0f / w->timer0 ;
		}
		break ;
	case 4:
		if( edit_dead_check( w ) ) break ;
		w->timer0 -- ;
		if( w->timer0 < 0 ){
			w->routine_0 = 1 ;
			break ;
		}
		w->scale.y = w->scale.y + w->spd.y ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* a gauge (item): lit under the cursor, and marked while it is the groove's */
void ge_model_015( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		MENU_WK( w )->no = ge_no ;
		if( MENU_WK( w )->item == ge_no ) w->col = op_argb_tbl[7] ;
		else if( ge_gauge[mc_id] == MENU_WK( w )->item ) w->col = op_argb_tbl[13] ;
		else w->col = op_argb_tbl[5] ;
	case 1:
		if( edit_dead_check( w ) ) break ;
		if( MENU_WK( w )->no == ge_no ) break ;
		w->routine_0 ++ ;
		w->timer0 = 6 ;
		MENU_WK( w )->no = ge_no ;
		break ;
	case 2:
		if( edit_dead_check( w ) ) break ;
		w->timer0 -- ;
		if( w->timer0 > 0 ) break ;
		w->routine_0 = 1 ;
		if( MENU_WK( w )->item == ge_no ) w->col = op_argb_tbl[7] ;
		else if( ge_gauge[mc_id] == MENU_WK( w )->item ) w->col = op_argb_tbl[13] ;
		else w->col = op_argb_tbl[5] ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* a gauge's picture, shown under the cursor; with kind 17 it moves */
void ge_model_016( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 0 ;
		MENU_WK( w )->no = ge_no ;
		if( MENU_WK( w )->item == ge_no ) w->in_screen = 1 ;
		else w->in_screen = 0 ;
		w->timer1 = 0 ;
	case 1:
		if( edit_dead_check( w ) ) break ;
		if( MENU_WK( w )->no != ge_no ){
			w->routine_0 ++ ;
			w->timer0 = 6 ;
			MENU_WK( w )->no = ge_no ;
		}
		if( MENU_WK( w )->type == 17 ) ge_model_017_sub( w ) ;
		break ;
	case 2:
		if( edit_dead_check( w ) ) break ;
		w->timer0 -- ;
		if( w->timer0 <= 0 ){
			w->routine_0 = 1 ;
			if( MENU_WK( w )->item == ge_no ) w->in_screen = 1 ;
			else w->in_screen = 0 ;
		}
		if( MENU_WK( w )->type == 17 ) ge_model_017_sub( w ) ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

static void ge_model_017_sub( PLAYER_WORK *w )
{
	static Sint16 anim_tbl[6] = { 0, 1, 2, 3, 4, 5 } ;

	Sint16 no ;

	if( ++ w->timer1 >= 48 ) w->timer1 = 0 ;
	else {
		no = stg_mdlmove_calc( anim_tbl, 48, w->timer1, 6 ) ;
		w->obj_no = no = no + w->rate_x ;
		w->obj = scene_head->obj[no] ;
	}
}

/* the moves under a page's choices, lit while the cursor is on one */
void ge_model_018( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 1 ;
	case 1:
		if( edit_dead_check( w ) ) break ;
		if( ge_no >= ge_018_ge[w->utimer] ) w->col = op_argb_tbl[7] ;
		else w->col = op_argb_tbl[5] ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* a move's arrow (model 18 or 19), lit while the cursor is on its move */
void ge_model_019( PLAYER_WORK *w )
{
	Float a ;
	Sint8 max ;

	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->routine_3 = 1 ;
		w->in_screen = 1 ;
		w->draw_type |= OBJ_TRNSL ;
		w->spd.x = w->pos.x ;
	case 1:
		if( edit_dead_check( w ) ) break ;
		max = ge_018_ge[w->utimer] ;
		if( ge_no >= max ){
			a = w->col.a ;
			w->col = op_argb_tbl[7] ;
			w->col.a = a ;
			if( w->rate_x == 18 ){
				if( ge_no == max + 1 ) w->routine_3 = 0 ;
				else w->routine_3 = 1 ;
			} else if( ge_no == max + 2 ) w->routine_3 = 0 ;
			else w->routine_3 = 1 ;
		} else {
			a = w->col.a ;
			w->col = op_argb_tbl[5] ;
			w->col.a = a ;
			w->routine_3 = 1 ;
		}
		arrow_flash_move2( w, w->rate_x - 18 ) ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* the groove's points out of 4000, slid in */
void ge_model_020( PLAYER_WORK *w )
{
	char str[80] ;
	float y ;

	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		w->acc = w->pos ;
		w->pos.x = 12.0f ;
		w->timer0 = 30 ;
		dm09_sp_calc_us( &w->spd, &w->acc, dm09_dist_calc( w->pos, w->acc ), w->timer0 ) ;
		ge_model_020_sub( w ) ;
	case 1:
		if( edit_dead_check( w ) ) break ;
		w->timer0 -- ;
		if( w->timer0 < 0 ){
			w->routine_0 ++ ;
			break ;
		}
		dm09_pos_add( &w->pos, &w->spd, &w->acc ) ;
		break ;
	case 2:
		if( edit_dead_check( w ) ) break ;
		ge_model_020_sub( w ) ;
		font_scale_set( 1.2f ) ;
		font_col_set( FONT_GREY ) ;
		y = 334.0f ;
		font_print( 470.0f, y, 11.0f, "/" ) ;
		sprintf( str, "%4d", 4000 ) ;
		font_print( 490.0f, y, 11.0f, str ) ;
		sprintf( str, "%4d", ge_money[mc_id] ) ;
		if( ge_money[mc_id] > 4000 ) font_col_set( FONT_RED ) ;
		font_print( 410.0f, y, 11.0f, str ) ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

static void ge_model_020_sub( PLAYER_WORK *w )
{
	w->col.r = 1.0f ;
	w->col.g = 0.784f ;
	w->col.b = 0.0f ;
}

/* the help of the choice the cursor is on, and its cost */
static void ge_mes_disp( Sint8 page )
{
	char **help ;
	char str[128] ;
	Sint8 kind ;

	font_col_set( FONT_WHITE ) ;
	font_scale_set( 1.0f ) ;
	help = edit_help[page][ge_no] ;
	strcpy( str, *help ) ;
	font_print( 320 - ( int )strlen( str ) / 2 * 10, 368.0f, 11.91f, str ) ;
	switch( Sys->r_no_4 ){
	case 1:
		if( ge_no >= 7 ) return ;
		kind = 0 ;
		break ;
	case 3:
		if( ge_no >= 6 ) return ;
		kind = 1 ;
		break ;
	case 5:
		if( ge_no >= 10 ) return ;
		kind = 2 ;
		break ;
	default:
		return ;
	}
	sprintf( str, "%4d", edit_cost[kind][ge_no] ) ;
	font_print( 280 - ( int )strlen( str ) / 2 * 10, 396.0f, 11.91f, str ) ;
	font_print( 280 - ( int )strlen( str ) / 2 * 10, 396.0f, 11.91f, "     Points" ) ;
}

/* the menu's works */
static void gr_menu_set00( void )
{
	/* the model, the kind and the colour */
	static struct {
		Sint32	model;
		Sint8	kind;
		Sint8	col;
	} obj_tbl[4] = { { 7, 2, 0 }, { 8, 3, 0 }, { 0, 0, 0 }, { 2, 0, 3 } } ;
	/* the choices: the model and the choice */
	static struct {
		Sint32	model;
		Sint8	no;
	} menu_tbl[4] = { { 3, 0 }, { 4, 1 }, { 5, 2 }, { 6, 3 } } ;
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < sizeof( obj_tbl ) / sizeof( obj_tbl[0] ) ; i ++ ){
		if( ( w = Pull_work( NULL, 5, 0 ) ) == NULL ) return ;
		w->jmp_addr = gr_edit_move ;
		w->in_screen = 0 ;
		w->rate_x = obj_tbl[i].model ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		MENU_WK( w )->type = obj_tbl[i].kind ;
		if( w->rate_x == 2 ) w->pos = edit_pos[5] ;
		else w->pos = edit_pos[0] ;
		w->rot = edit_pos[1] ;
		w->col = op_argb_tbl[obj_tbl[i].col] ;
		w->draw_type |= OBJ_POS | OBJ_FADE ;
		if( w->col.a != 1.0f ) w->draw_type |= OBJ_TRNSL ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
		MENU_WK( w )->item = 0 ;
	}
	for( i = 0 ; i < sizeof( menu_tbl ) / sizeof( menu_tbl[0] ) ; i ++ ){
		if( ( w = Pull_work( NULL, 5, 0 ) ) == NULL ) return ;
		w->jmp_addr = gr_edit_move ;
		w->draw_type = OBJ_POS | OBJ_FADE ;
		w->in_screen = 0 ;
		w->rate_x = menu_tbl[i].model ;
		MENU_WK( w )->item = menu_tbl[i].no ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		MENU_WK( w )->type = 1 ;
		w->pos = edit_pos[0] ;
		w->rot = edit_pos[1] ;
		if( MENU_WK( w )->item == Sys->r_no_5 ) w->col = op_argb_tbl[7] ;
		else w->col = op_argb_tbl[5] ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
	}
	if( !edit_back ){
		sel_item00_set() ;
		edit_back = 1 ;
	}
}

/* the mode's page: its pieces, and the choices of what to edit */
void gr_menu_set01( void )
{
	/* the model, the kind, the colour and the place */
	static struct {
		Sint32	model;
		Sint8	kind;
		Sint8	col;
		Sint8	pos;
	} mode_tbl[4] = { { 13, 5, 0, 8 }, { 14, 6, 0, 0 }, { 9, 7, 0, 9 }, { 10, 7, 0, 0 } } ;
	/* the choices: the model and the choice */
	static struct {
		Sint32	model;
		Sint8	no;
	} mode_menu_tbl[2] = { { 11, 0 }, { 12, 1 } } ;
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < sizeof( mode_tbl ) / sizeof( mode_tbl[0] ) ; i ++ ){
		if( ( w = Pull_work( NULL, 5, 0 ) ) == NULL ) return ;
		w->jmp_addr = gr_edit_move ;
		w->in_screen = 0 ;
		w->rate_x = mode_tbl[i].model ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		MENU_WK( w )->type = mode_tbl[i].kind ;
		w->pos = edit_pos[mode_tbl[i].pos] ;
		w->rot = edit_pos[1] ;
		w->col = op_argb_tbl[mode_tbl[i].col] ;
		w->draw_type |= OBJ_POS | OBJ_FADE ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
		MENU_WK( w )->item = 0 ;
	}
	for( i = 0 ; i < sizeof( mode_menu_tbl ) / sizeof( mode_menu_tbl[0] ) ; i ++ ){
		if( ( w = Pull_work( NULL, 5, 0 ) ) == NULL ) return ;
		w->jmp_addr = gr_edit_move ;
		w->draw_type = OBJ_POS | OBJ_FADE ;
		w->in_screen = 0 ;
		w->rate_x = mode_menu_tbl[i].model ;
		MENU_WK( w )->item = mode_menu_tbl[i].no ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		MENU_WK( w )->type = 4 ;
		w->pos = edit_pos[0] ;
		w->rot = edit_pos[1] ;
		if( MENU_WK( w )->item == Sys->r_no_5 ) w->col = op_argb_tbl[7] ;
		else w->col = op_argb_tbl[5] ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
	}
}

/* the gauge's page: its pieces, the gauges to choose from and each one's parts */
void gr_menu_set02( void )
{
	/* the model, the kind and the colour */
	static struct {
		Sint32	model;
		Sint8	kind;
		Sint8	col;
	} gauge_tbl[10] = {
		{ 23, 9, 0 }, { 24, 10, 0 }, { 26, 8, 3 }, { 62, 8, 0 }, { 1, 8, 0 },
		{ 18, 19, 0 }, { 19, 19, 0 }, { 18, 18, 0 }, { 19, 18, 0 }, { 15, 20, 0 },
	} ;
	/* the gauges: the model and the gauge */
	static struct {
		Sint32	model;
		Sint8	no;
	} gauge_menu_tbl[10] = {
		{ 63, 0 }, { 64, 1 }, { 65, 2 }, { 66, 3 }, { 67, 4 },
		{ 68, 5 }, { 69, 6 }, { 16, 7 }, { 22, 8 }, { 21, 9 },
	} ;
	/* the gauges' parts: the model, the kind and the gauge */
	static struct {
		Sint32	model;
		Sint8	kind;
		Sint8	no;
	} gauge_part_tbl[9] = {
		{ 70, 15, 0 }, { 71, 15, 1 }, { 72, 15, 2 }, { 73, 15, 3 }, { 74, 15, 4 },
		{ 75, 16, 4 }, { 76, 16, 4 }, { 77, 15, 5 }, { 78, 17, 5 },
	} ;
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < sizeof( gauge_tbl ) / sizeof( gauge_tbl[0] ) ; i ++ ){
		if( ( w = Pull_work( NULL, 5, 0 ) ) == NULL ) return ;
		w->jmp_addr = gr_edit_move ;
		w->in_screen = 0 ;
		w->rate_x = gauge_tbl[i].model ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		MENU_WK( w )->type = gauge_tbl[i].kind ;
		switch( w->rate_x ){
		case 1:
			w->pos = edit_pos[12] ;
			break ;
		case 15:
			w->pos = edit_pos[13] ;
			break ;
		case 23:
			w->pos = edit_pos[10] ;
			break ;
		case 26:
			w->pos = edit_pos[11] ;
			break ;
		default:
			w->pos = edit_pos[0] ;
			break ;
		}
		w->rot = edit_pos[1] ;
		w->col = op_argb_tbl[gauge_tbl[i].col] ;
		w->draw_type |= OBJ_POS | OBJ_FADE ;
		if( w->col.a != 1.0f ) w->draw_type |= OBJ_TRNSL ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
		w->utimer = 0 ;
		w->rate_gx = 3 ;
		w->rate_gy = 5 ;
	}
	for( i = 0 ; i < sizeof( gauge_menu_tbl ) / sizeof( gauge_menu_tbl[0] ) ; i ++ ){
		if( ( w = Pull_work( NULL, 5, 0 ) ) == NULL ) return ;
		w->jmp_addr = gr_edit_move ;
		w->draw_type = OBJ_POS | OBJ_FADE ;
		w->in_screen = 0 ;
		w->rate_x = gauge_menu_tbl[i].model ;
		MENU_WK( w )->item = gauge_menu_tbl[i].no ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		MENU_WK( w )->type = 11 ;
		w->pos = edit_pos[0] ;
		w->rot = edit_pos[1] ;
		if( MENU_WK( w )->item == ge_gauge[mc_id] ) w->col = op_argb_tbl[7] ;
		else w->col = op_argb_tbl[5] ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
		w->utimer = 0 ;
		w->rate_gx = 3 ;
		w->rate_gy = 5 ;
	}
	for( i = 0 ; i < sizeof( gauge_part_tbl ) / sizeof( gauge_part_tbl[0] ) ; i ++ ){
		if( ( w = Pull_work( NULL, 5, 0 ) ) == NULL ) return ;
		w->jmp_addr = gr_edit_move ;
		w->draw_type = OBJ_POS | OBJ_FADE ;
		w->in_screen = 0 ;
		w->rate_x = gauge_part_tbl[i].model ;
		MENU_WK( w )->item = gauge_part_tbl[i].no ;
		MENU_WK( w )->type = gauge_part_tbl[i].kind ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		switch( w->rate_x ){
		case 74:
			w->pos = edit_pos[6] ;
			break ;
		case 75:
			w->pos = edit_pos[15] ;
			break ;
		case 76:
			w->pos = edit_pos[3] ;
			break ;
		case 77:
			w->pos = edit_pos[7] ;
			break ;
		case 78:
			w->pos = edit_pos[4] ;
			break ;
		default:
			w->pos = edit_pos[0] ;
			break ;
		}
		w->rot = edit_pos[1] ;
		if( MENU_WK( w )->item == ge_gauge[mc_id] ) w->col = op_argb_tbl[7] ;
		else w->col = op_argb_tbl[5] ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
		w->utimer = 0 ;
		w->rate_gx = 3 ;
		w->rate_gy = 5 ;
	}
}

/* the system's page: its pieces, the abilities and their marks, on or off */
void gr_menu_set03( void )
{
	/* the model, the kind and the colour */
	static struct {
		Sint32	model;
		Sint8	kind;
		Sint8	col;
	} system_tbl[10] = {
		{ 23, 9, 0 }, { 24, 10, 0 }, { 26, 8, 3 }, { 25, 8, 0 }, { 1, 8, 0 },
		{ 18, 19, 0 }, { 19, 19, 0 }, { 18, 18, 0 }, { 19, 18, 0 }, { 15, 20, 0 },
	} ;
	/* the abilities: the model and the choice */
	static struct {
		Sint32	model;
		Sint8	no;
	} system_menu_tbl[9] = {
		{ 27, 0 }, { 28, 1 }, { 29, 2 }, { 30, 3 }, { 31, 4 },
		{ 32, 5 }, { 16, 6 }, { 20, 7 }, { 22, 8 },
	} ;
	/* the marks: the model, on or off, and the ability */
	static struct {
		Sint32	model;
		Sint8	on;
		Sint8	no;
	} system_mark_tbl[12] = {
		{ 34, 0, 0 }, { 35, 1, 0 }, { 34, 0, 1 }, { 35, 1, 1 }, { 34, 0, 2 }, { 35, 1, 2 },
		{ 34, 0, 3 }, { 35, 1, 3 }, { 34, 0, 4 }, { 35, 1, 4 }, { 34, 0, 5 }, { 35, 1, 5 },
	} ;
	static Float system_mark_y[12] = {
		0.0f, 0.0f, -12.5f, -12.5f, -25.0f, -25.0f, -37.5f, -37.5f, -50.0f, -50.0f, -62.5f, -62.5f,
	} ;
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < sizeof( system_tbl ) / sizeof( system_tbl[0] ) ; i ++ ){
		if( ( w = Pull_work( NULL, 5, 0 ) ) == NULL ) return ;
		w->jmp_addr = gr_edit_move ;
		w->in_screen = 0 ;
		w->rate_x = system_tbl[i].model ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		MENU_WK( w )->type = system_tbl[i].kind ;
		switch( w->rate_x ){
		case 1:
			w->pos = edit_pos[12] ;
			break ;
		case 15:
			w->pos = edit_pos[13] ;
			break ;
		case 23:
			w->pos = edit_pos[10] ;
			break ;
		case 26:
			w->pos = edit_pos[11] ;
			break ;
		default:
			w->pos = edit_pos[0] ;
			break ;
		}
		w->rot = edit_pos[1] ;
		w->col = op_argb_tbl[system_tbl[i].col] ;
		w->draw_type |= OBJ_POS | OBJ_FADE ;
		if( w->col.a != 1.0f ) w->draw_type |= OBJ_TRNSL ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
		w->utimer = 1 ;
		w->rate_gx = 1 ;
		w->rate_gy = 5 ;
	}
	for( i = 0 ; i < sizeof( system_menu_tbl ) / sizeof( system_menu_tbl[0] ) ; i ++ ){
		if( ( w = Pull_work( NULL, 5, 0 ) ) == NULL ) return ;
		w->jmp_addr = gr_edit_move ;
		w->draw_type = OBJ_POS | OBJ_FADE ;
		w->in_screen = 0 ;
		w->rate_x = system_menu_tbl[i].model ;
		MENU_WK( w )->item = system_menu_tbl[i].no ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		MENU_WK( w )->type = 11 ;
		w->pos = edit_pos[0] ;
		w->rot = edit_pos[1] ;
		if( MENU_WK( w )->item == 0 ) w->col = op_argb_tbl[7] ;
		else w->col = op_argb_tbl[5] ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
		w->utimer = 1 ;
		w->rate_gx = 1 ;
		w->rate_gy = 5 ;
	}
	for( i = 0 ; i < sizeof( system_mark_tbl ) / sizeof( system_mark_tbl[0] ) ; i ++ ){
		if( ( w = Pull_work( NULL, 5, 0 ) ) == NULL ) return ;
		w->jmp_addr = gr_edit_move ;
		w->draw_type = OBJ_POS | OBJ_FADE ;
		w->in_screen = 0 ;
		w->rate_x = system_mark_tbl[i].model ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		MENU_WK( w )->no = system_mark_tbl[i].on ;
		MENU_WK( w )->item = system_mark_tbl[i].no ;
		MENU_WK( w )->type = 12 ;
		w->pos.x = 0.0f ;
		w->pos.y = system_mark_y[i] ;
		w->pos.z = 0.0f ;
		w->rot = edit_pos[1] ;
		if( MENU_WK( w )->item == 0 ) w->col = op_argb_tbl[7] ;
		else w->col = op_argb_tbl[5] ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
		w->utimer = 1 ;
		w->rate_gx = 1 ;
		w->rate_gy = 5 ;
	}
}

/* the sub system's page: its pieces, the abilities, their marks and the moves they give */
void gr_menu_set04( void )
{
	/* the model, the kind and the colour */
	static struct {
		Sint32	model;
		Sint8	kind;
		Sint8	col;
	} sub_tbl[11] = {
		{ 37, 9, 0 }, { 38, 10, 0 }, { 26, 8, 3 }, { 36, 8, 0 }, { 39, 8, 0 }, { 1, 8, 0 },
		{ 18, 19, 0 }, { 19, 19, 0 }, { 18, 18, 0 }, { 19, 18, 0 }, { 15, 20, 0 },
	} ;
	/* the abilities: the model and the choice */
	static struct {
		Sint32	model;
		Sint8	no;
	} sub_menu_tbl[13] = {
		{ 50, 0 }, { 51, 1 }, { 52, 2 }, { 53, 3 }, { 54, 4 }, { 55, 5 }, { 56, 6 },
		{ 57, 7 }, { 58, 8 }, { 59, 9 }, { 16, 10 }, { 21, 11 }, { 20, 12 },
	} ;
	/* the marks: the model, on or off, and the ability */
	static struct {
		Sint32	model;
		Sint8	on;
		Sint8	no;
	} sub_mark_tbl[20] = {
		{ 60, 0, 0 }, { 61, 1, 0 }, { 60, 0, 1 }, { 61, 1, 1 }, { 60, 0, 2 },
		{ 61, 1, 2 }, { 60, 0, 3 }, { 61, 1, 3 }, { 60, 0, 4 }, { 61, 1, 4 },
		{ 60, 0, 5 }, { 61, 1, 5 }, { 60, 0, 6 }, { 61, 1, 6 }, { 60, 0, 7 },
		{ 61, 1, 7 }, { 60, 0, 8 }, { 61, 1, 8 }, { 60, 0, 9 }, { 61, 1, 9 },
	} ;
	static Float sub_mark_y[20] = {
		0.0f, 0.0f, -7.55f, -7.55f, -15.1f, -15.1f, -22.65f, -22.65f, -30.2f, -30.2f,
		-37.75f, -37.75f, -45.3f, -45.3f, -52.85f, -52.85f, -60.4f, -60.4f, -67.95f, -67.95f,
	} ;
	/* the moves: the model and the ability */
	static struct {
		Sint32	model;
		Sint8	no;
	} sub_move_tbl[10] = {
		{ 43, 0 }, { 47, 1 }, { 45, 2 }, { 42, 3 }, { 41, 4 },
		{ 48, 5 }, { 40, 6 }, { 44, 7 }, { 49, 8 }, { 46, 9 },
	} ;
	static VEC2 sub_move_pos[10] = {
		{ 28.597f, 20.898f }, { 33.314f, 16.182f }, { 28.597f, 2.034f }, { 23.881f, -2.682f },
		{ 23.881f, 6.75f }, { 33.314f, 6.75f }, { 23.881f, 16.182f }, { 28.597f, 11.466f },
		{ 33.314f, -2.682f }, { 28.597f, -7.398f },
	} ;
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < sizeof( sub_tbl ) / sizeof( sub_tbl[0] ) ; i ++ ){
		if( ( w = Pull_work( NULL, 5, 0 ) ) == NULL ) return ;
		w->jmp_addr = gr_edit_move ;
		w->in_screen = 0 ;
		w->rate_x = sub_tbl[i].model ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		MENU_WK( w )->type = sub_tbl[i].kind ;
		switch( w->rate_x ){
		case 1:
			w->pos = edit_pos[12] ;
			break ;
		case 15:
			w->pos = edit_pos[13] ;
			break ;
		case 26:
			w->pos = edit_pos[11] ;
			break ;
		case 37:
			w->pos = edit_pos[14] ;
			break ;
		case 39:
			w->pos = edit_pos[2] ;
			break ;
		default:
			w->pos = edit_pos[0] ;
			break ;
		}
		w->rot = edit_pos[1] ;
		w->col = op_argb_tbl[sub_tbl[i].col] ;
		w->draw_type |= OBJ_POS | OBJ_FADE ;
		if( w->col.a != 1.0f ) w->draw_type |= OBJ_TRNSL ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
		w->utimer = 2 ;
		w->rate_gx = 1 ;
		w->rate_gy = 3 ;
	}
	for( i = 0 ; i < sizeof( sub_menu_tbl ) / sizeof( sub_menu_tbl[0] ) ; i ++ ){
		if( ( w = Pull_work( NULL, 5, 0 ) ) == NULL ) return ;
		w->jmp_addr = gr_edit_move ;
		w->draw_type = OBJ_POS | OBJ_FADE ;
		w->in_screen = 0 ;
		w->rate_x = sub_menu_tbl[i].model ;
		MENU_WK( w )->item = sub_menu_tbl[i].no ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		MENU_WK( w )->type = 11 ;
		w->pos = edit_pos[0] ;
		w->rot = edit_pos[1] ;
		if( MENU_WK( w )->item == 0 ) w->col = op_argb_tbl[7] ;
		else w->col = op_argb_tbl[5] ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
		w->utimer = 2 ;
		w->rate_gx = 1 ;
		w->rate_gy = 3 ;
	}
	for( i = 0 ; i < sizeof( sub_mark_tbl ) / sizeof( sub_mark_tbl[0] ) ; i ++ ){
		if( ( w = Pull_work( NULL, 5, 0 ) ) == NULL ) return ;
		w->jmp_addr = gr_edit_move ;
		w->draw_type = OBJ_POS | OBJ_FADE ;
		w->in_screen = 0 ;
		w->rate_x = sub_mark_tbl[i].model ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		MENU_WK( w )->no = sub_mark_tbl[i].on ;
		MENU_WK( w )->item = sub_mark_tbl[i].no ;
		MENU_WK( w )->type = 13 ;
		w->pos.x = 0.0f ;
		w->pos.y = sub_mark_y[i] ;
		w->pos.z = 0.0f ;
		w->rot = edit_pos[1] ;
		if( MENU_WK( w )->item == 0 ) w->col = op_argb_tbl[7] ;
		else w->col = op_argb_tbl[5] ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
		w->utimer = 2 ;
		w->rate_gx = 1 ;
		w->rate_gy = 3 ;
	}
	for( i = 0 ; i < sizeof( sub_move_tbl ) / sizeof( sub_move_tbl[0] ) ; i ++ ){
		if( ( w = Pull_work( NULL, 5, 0 ) ) == NULL ) return ;
		w->jmp_addr = gr_edit_move ;
		w->draw_type = OBJ_POS | OBJ_FADE ;
		w->in_screen = 0 ;
		w->rate_x = sub_move_tbl[i].model ;
		MENU_WK( w )->item = sub_move_tbl[i].no ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		MENU_WK( w )->type = 14 ;
		w->pos.x = sub_move_pos[i].x ;
		w->pos.y = sub_move_pos[i].y ;
		w->pos.z = -39.24f ;
		w->rot = edit_pos[1] ;
		w->col = op_argb_tbl[0] ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
		w->utimer = 2 ;
		w->rate_gx = 1 ;
		w->rate_gy = 3 ;
	}
}
