/* The home game's mode menu, the system's task 3: the modes on its grid, the kinds of team and the
   network's choice, each mode started, and the sides' decide and cancel buttons; and its works: the
   frame, the grid, the covers and the cursor, the pieces that follow the cursor and the picture of the
   mode it is on, and a mode's choices slid in and out beside it as they open. */
#include "../../ports/port/include/cvs_fonts.h"
#include "dc.h"
#include "scr.h"
#include "player.h"
#include "call.h"
#include "shinobi.h"

extern void *memset( void *s, int c, unsigned long n ) ;
#ifdef HOST_PORT
#include "font.h"
extern void *host_temp_alloc( unsigned long size ) ;
extern void *host_kept( const void *key ) ;
extern void host_temp_free( void *p ) ;
extern void host_log( const char *fmt, ... ) ;
extern char *strcpy( char *s1, const char *s2 ) ;
#endif
extern int CS_SoftResetCheck( int game ) ;
extern void CS_PauseInit( void ) ;
extern void nfInit( int mode ) ;
extern void sdStreamStopN( void ) ;
extern void dc00_mes_disp( void ) ;	/* the mode's help */
extern void spr_window_set( VEC3 pos, VEC2 cen ) ;	/* the warnings' window */
extern void scene_file_set( int no ) ;
extern void sel_item00_set( void ) ;
extern void sdStreamFadeOutN( Uint16 timer ) ;
extern void GameEntrance( int pl_bit ) ;	/* the home attract's: a side starts a game */
extern void TrainingInit( void ) ;
extern void ReplayModeMain( void ) ;
extern void ColorEditModeMain( void ) ;
extern void GrooveEditMain( void ) ;
extern void NetworkModeMain( void ) ;
void cs_menu_003( PLAYER_WORK *w ) ;
void cs_menu_004( PLAYER_WORK *w ) ;
void cs_menu_005( PLAYER_WORK *w ) ;
void cs_menu_006( PLAYER_WORK *w ) ;
void cs_menu_007( PLAYER_WORK *w ) ;
void menu_model_set00( void ) ;
void menu_model_set01( void ) ;

extern Uint8 rp_from_end ;

void MainMenu( void ) ;
void cs_main_menu00( void ) ;
void cs_main_menu01( void ) ;
void cs_main_menu02( void ) ;
void cs_main_menu03( void ) ;
void cs_main_menu31( void ) ;
void cs_main_menu04( void ) ;
void cs_main_menu05( void ) ;
void cs_main_menu06( void ) ;
void cs_main_menu08( void ) ;
void cs_main_menu09( void ) ;
static int mode_enable_sub( Sint8 type, Sint8 mode_no ) ;
static int mode_pad_enable_sub( void ) ;
static Sint8 cs_menu_in_check( void ) ;
static void mode_cover_set( void ) ;
Uint16 joy_ok_ck_sub( Sint8 side ) ;
int joy_ok_ck_each( Sint8 id ) ;
int joy_ok_ck( void ) ;
int joy_cancel_ck_each( Sint8 id ) ;
int joy_cancel_ck( void ) ;
void demo_exit_sub( void ) ;
int cancel_side_ck( void ) ;
void cs_menu_move( PLAYER_WORK *w ) ;
void cs_menu_000( PLAYER_WORK *w ) ;
void cs_menu_001( PLAYER_WORK *w ) ;
static void lozenge_reset( PLAYER_WORK *w ) ;
static void lozenge_sub( PLAYER_WORK *w ) ;
void cs_menu_002( PLAYER_WORK *w ) ;

/* the third survival choice's label is the arcade's ratio match label, moved to the others' right edge */
#define SURV_RATIO_DX	-4.0f
#define SURV_ALL_DY		5.3f	/* the labels' heights are in their models: each moved to its row */
#define SURV_INF_DY		8.1f
#define SURV_RATIO_DY	-25.9f

static Sint16 lever ;
static Sint8 cursor ;		/* the mode the cursor is on */
static Sint8 modemax ;		/* the modes on the menu */
static const Sint8 *modetbl ;	/* and which they are */

/* each mode's place on the grid */
VEC3 home_pos[9] = {
	{ -49.639f, 27.546f, -74.98f }, { -16.546f, 27.546f, -74.98f }, { 16.546f, 27.546f, -74.98f },
	{ -33.093f, 11.0f, -74.98f }, { 0.0f, 11.0f, -74.98f }, { 49.639f, -5.546f, -74.98f },
	{ 33.093f, 11.0f, -74.98f }, { -16.546f, -5.546f, -74.98f }, { 16.546f, -5.546f, -74.98f },
} ;

/* the cursor's place while a mode's choices are open, a table of one */
VEC3 home_sub_pos[1] = { { -32.65f, 10.6f, -74.98f } } ;

/* the modes left off the menu (none) and the menu's modes, without and with the grooves' edit */
static const Sint8 mode_skip[] = { -1 } ;
static const Sint8 mode_tbl_8[8] = { 0, 1, 2, 3, 5, 6, 7, 8 } ;
static const Sint8 mode_tbl_9[9] = { 0, 1, 2, 3, 4, 5, 6, 7, 8 } ;

/* the modes' help, two lines each */
static char *home_msg[33] = {
	/* arcade: the usual fight with the CPU, which may be joined */
	"\x92\xca\x8f\xed\x82\xcc\x82\x62\x82\x6f\x82\x74\x91\xce\x90\xed\x82\xaa\x8e\x6e\x82\xdc\x82\xe8\x82\xdc\x82\xb7\x81\x42",
	"\x93\x72\x92\x86\x97\x90\x93\xfc\x89\xc2\x94\x5c\x82\xc5\x82\xb7\x81\x42",
	/* survival: how many CPU fighters a vitality beats */
	"\x8c\xc0\x82\xe7\x82\xea\x82\xbd\x91\xcc\x97\xcd\x82\xc5\x81\x41\x82\x62\x82\x6f\x82\x74\x83\x4c\x83\x83\x83\x89\x83\x4e\x83\x5e\x81\x5b\x82\xf0",
	"\x82\xc7\x82\xea\x82\xbe\x82\xaf\x93\x7c\x82\xb9\x82\xe9\x82\xa9\x8b\xa3\x82\xa4\x83\x82\x81\x5b\x83\x68\x82\xc5\x82\xb7\x81\x42",
	/* versus: two players, its replays may be saved */
	"\x82\x51\x90\x6c\x91\xce\x90\xed\x90\xea\x97\x70\x83\x82\x81\x5b\x83\x68\x82\xc5\x82\xb7\x81\x42",
	"\x83\x8a\x83\x76\x83\x8c\x83\x43\x83\x74\x83\x40\x83\x43\x83\x8b\x82\xcc\x95\xdb\x91\xb6\x82\xe0\x8d\x73\x82\xa6\x82\xdc\x82\xb7\x81\x42",
	/* training */
	"\x95\x4b\x8e\x45\x8b\x5a\x82\xe2\x98\x41\x91\xb1\x8b\x5a\x82\xc8\x82\xc7\x82\xf0",
	"\x97\xfb\x8f\x4b\x82\xc5\x82\xab\x82\xe9\x83\x82\x81\x5b\x83\x68\x82\xc5\x82\xb7\x81\x42",
	/* the grooves' edit */
	"\x83\x51\x81\x5b\x83\x57\x82\xe2\x83\x56\x83\x58\x83\x65\x83\x80\x81\x41\x83\x54\x83\x75\x83\x56\x83\x58\x83\x65\x83\x80\x82\xf0",
	"\x8e\xa9\x97\x52\x82\xc9\x83\x4a\x83\x58\x83\x5e\x83\x7d\x83\x43\x83\x59\x82\xb7\x82\xe9\x82\xb1\x82\xc6\x82\xaa\x82\xc5\x82\xab\x82\xdc\x82\xb7\x81\x42",
	/* the network and the home page */
	"\x92\xca\x90\x4d\x91\xce\x90\xed\x81\x41\x83\x7a\x81\x5b\x83\x80\x83\x79\x81\x5b\x83\x57\x82\xc9",
	"\x88\xda\x93\xae\x82\xb5\x82\xdc\x82\xb7\x81\x42",
	/* the colours' and names' edit */
	"\x83\x4c\x83\x83\x83\x89\x83\x4e\x83\x5e\x81\x5b\x82\xcc\x83\x49\x83\x8a\x83\x57\x83\x69\x83\x8b\x83\x4a\x83\x89\x81\x5b\x82\xe2",
	"\x83\x49\x83\x8a\x83\x57\x83\x69\x83\x8b\x83\x6c\x81\x5b\x83\x80\x82\xf0\x8d\xec\x90\xac\x81\x45\x93\x6f\x98\x5e\x82\xb5\x82\xdc\x82\xb7\x81\x42",
	/* the replays saved in versus */
	"\x82\x75\x82\x72\x83\x82\x81\x5b\x83\x68\x82\xc5\x95\xdb\x91\xb6\x82\xb5\x82\xbd\x83\x8a\x83\x76\x83\x8c\x83\x43\x83\x74\x83\x40\x83\x43\x83\x8b\x82\xf0",
	"\x8a\xd3\x8f\xdc\x82\xb7\x82\xe9\x82\xb1\x82\xc6\x82\xaa\x82\xc5\x82\xab\x82\xdc\x82\xb7\x81\x42",
	/* options */
	"\x83\x51\x81\x5b\x83\x80\x82\xcc\x8a\x65\x8e\xed\x90\xdd\x92\xe8\x82\xf0\x95\xcf\x8d\x58\x89\xc2\x94\x5c\x82\xc5\x82\xb7\x81\x42",
	"\x81\x40",
	/* ratio: a team made by sharing out the ratio */
	"\x83\x8c\x83\x56\x83\x49\x82\xf0\x95\xaa\x94\x7a\x82\xb5\x82\xc4\x95\xd2\x90\xac\x82\xb5\x82\xbd\x83\x60\x81\x5b\x83\x80\x82\xc5\x93\xac\x82\xa2\x82\xdc\x82\xb7\x81\x42",
	"\x81\x40",
	/* single: one against one, by rounds */
	"\x82\x50\x91\xce\x82\x50\x82\xcc\x83\x89\x83\x45\x83\x93\x83\x68\x90\xa7\x82\xc5\x90\xed\x82\xa2\x82\xdc\x82\xb7\x81\x42",
	"\x81\x40",
	/* 3 on 3: teams with the ratio fixed */
	"\x83\x8c\x83\x56\x83\x49\x82\xf0\x8c\xc5\x92\xe8\x82\xb5\x82\xbd\x82\x52\x91\xce\x82\x52\x82\xcc\x83\x60\x81\x5b\x83\x80\x82\xc5\x93\xac\x82\xa2\x82\xdc\x82\xb7\x81\x42",
	"\x81\x40",
	/* survival: once against every fighter */
	"\x91\x53\x83\x4c\x83\x83\x83\x89\x83\x4e\x83\x5e\x81\x5b\x82\xc6\x82\x50\x89\xf1\x82\xb8\x82\xc2\x93\xac\x82\xa2\x82\xdc\x82\xb7\x81\x42",
	"\x81\x40",
	/* endless: until the vitality is gone */
	"\x91\xcc\x97\xcd\x82\xaa\x90\x73\x82\xab\x82\xe9\x82\xdc\x82\xc5\x96\xb3\x8c\xc0\x82\xc9\x93\xac\x82\xa2\x91\xb1\x82\xaf\x82\xdc\x82\xb7\x81\x42",
	"\x81\x40",
	/* the network: without a system file the data can't be saved */
	"\x83\x56\x83\x58\x83\x65\x83\x80\x83\x74\x83\x40\x83\x43\x83\x8b\x82\xaa\x96\xb3\x82\xa2\x8f\xea\x8d\x87\x81\x41",
	"\x8d\xec\x90\xac\x82\xb5\x82\xbd\x83\x66\x81\x5b\x83\x5e\x82\xf0\x95\xdb\x91\xb6\x82\xc5\x82\xab\x82\xdc\x82\xb9\x82\xf1\x81\x42",
	/* and data not saved may be lost; save? */
	"\x83\x6c\x83\x62\x83\x67\x83\x8f\x81\x5b\x83\x4e\x82\xc9\x93\xfc\x82\xe9\x82\xc6\x81\x41\x83\x5a\x81\x5b\x83\x75\x82\xb5\x82\xc4\x82\xa2\x82\xc8\x82\xa2",
	"\x83\x66\x81\x5b\x83\x5e\x82\xaa\x8e\xb8\x82\xed\x82\xea\x82\xe9\x82\xb1\x82\xc6\x82\xaa\x82\xa0\x82\xe8\x82\xdc\x82\xb7\x81\x42",
	"\x83\x5a\x81\x5b\x83\x75\x82\xb5\x82\xdc\x82\xb7\x82\xa9\x81\x48",
} ;

char **home_help[16] = {
	&home_msg[0], &home_msg[2], &home_msg[4], &home_msg[6], &home_msg[8], &home_msg[10], &home_msg[12],
	&home_msg[14], &home_msg[16], &home_msg[18], &home_msg[22], &home_msg[20], &home_msg[24], &home_msg[26],
	&home_msg[28], &home_msg[30],
} ;

/****************************************************************/
/*			The mode menu, each frame							*/
/****************************************************************/
void MainMenu( void )
{
	static void ( *cs_main_menu_jmp[] )( void ) = {
		cs_main_menu00, cs_main_menu01, cs_main_menu02, cs_main_menu03, cs_main_menu31,
		cs_main_menu04, cs_main_menu05, cs_main_menu06, cs_main_menu08, cs_main_menu09
	} ;

	if( !CS_SoftResetCheck( 1 ) ) cs_main_menu_jmp[Sys->r_no_1]() ;
	if( Sys->r_no_1 != 7 ){
		Work_move( 5 ) ;
		Work_move( 3 ) ;
		GameTransSet( scene_disp_c ) ;
	}
}

/* the mode each direction moves the cursor to, from each mode */
static Sint8 mode_up[9] = { 7, 8, 5, 0, 1, 6, 2, 3, 4 } ;
static Sint8 mode_down[9] = { 3, 4, 6, 7, 8, 2, 5, 0, 1 } ;
static Sint8 mode_right[9] = { 1, 2, 0, 4, 6, 7, 3, 8, 5 } ;
static Sint8 mode_left[9] = { 2, 0, 1, 6, 3, 8, 4, 5, 7 } ;

#ifdef HOST_PORT
/* SURVIVAL's and ARCADE's EX, as last left */
static Sint8 arcade_groove, surv_ex ;
void host_scene_sprites( int scene, int slot, int count ) ;
extern void host_font_load( void ) ;	/* surv.c: the ranking's letters, and text drawn with them */
extern Float host_font_width( const char *str, Float height ) ;
extern void host_font_text( Float x, Float y, Float z, const char *str, Float height, Uint32 argb ) ;
extern void groove_run_begin( void ) ;
extern void groove_run_end( void ) ;
extern void font_scale_set( Float s ) ;
#endif

#ifdef HOST_PORT
/* ARCADE's and VERSUS's setup screen: one row a choice, in place of their bars */
extern void host_font_load( void ) ;
extern void host_box( Float x0, Float y0, Float x1, Float y1, Float z, Uint32 col ) ;
#define SETUP_MODE( m )	( ( m ) == HOME_ARCADE || ( m ) == HOME_VERSUS || ( m ) == HOME_SURVIVAL || ( m ) == HOME_TRAINING )
static Sint8 vs_match ;		/* the choices last made, kept through the run: single, first to 3, 5, 10 */
static Sint8 vs_is_ex ;
static Sint8 team_kind[4] = { 0, 0, 2, 0 } ;	/* each mode's (ARCADE, VERSUS, SURVIVAL, TRAINING): ratio, 3 on 3, single, ratio tag, 3 on 3 tag */
static Sint8 surv_endless ;	/* SURVIVAL's type: 0 all (48 matches), 1 endless */
Sint8 setup_on ;			/* the screen is up (home_help.c draws nothing then) */
static void setup_open( void ) ;
static void setup_run( void ) ;
/* surv.c's: the screen's drawing and all its text (a literal here would take the place of one of the game's in the
   English patch's order) */
extern void host_setup_draw( int mode, int row, int team, int ex, int match, int dmg, int red ) ;
extern Float host_setup_row_y( int mode, int row ) ;
static void setup_draw( void ) ;
static const Sint8 vs_first_to[3] = { 3, 5, 10 } ;
int vs_set_to ;			/* the wins the running set needs, 0 for single matches */
int vs_set_wins[2] ;
int vs_set_winner ;		/* a side + 1 once the set is won */

/* a VERSUS match is over: side won it (-1: a draw) */
void vs_set_count( int side )
{
	if( !vs_set_to || vs_set_winner || side < 0 || side > 1 ) return ;
	if( ++ vs_set_wins[side] >= vs_set_to ) vs_set_winner = side + 1 ;
	else vs_ex_lost( side ^ 1 ) ;
}
#endif

/* the menu started, with its music */
void cs_main_menu00( void )
{
#ifdef HOST_PORT
	vs_set_to = vs_set_winner = vs_set_wins[0] = vs_set_wins[1] = 0 ;
	gr_run_end() ;
#endif
#ifdef HOST_PORT
	groove_run_end() ;	/* a run of cards ends at the menu, so no card reaches another mode */
#endif
	Sys->r_no_1 = 1 ;
	Sys->cnt_7 = 1 ;
}

/* the menu set up: its modes, its works, and the cursor on the mode last played */
void cs_main_menu01( void )
{
	int i ;

	Sys->r_no_1 = 2 ;
	Sys->cnt_0 = 40 ;
	Sys->r_no_4 = 0 ;
	Sys->r_no_5 = 0 ;
	Sys->cnt_1 = 0 ;
	Sys->cnt_2 = 0 ;
	Sys->cnt_3 = 0 ;
	Sys->cnt_4 = 0 ;
	Sys->cs_mode_flag = HOME_ARCADE ;
	surv_team = 0 ;
	Sys->start_char[0] = -1 ;
	Sys->start_char[1] = -1 ;
	rp_from_end = 0 ;
	lever = 0 ;
	cursor = 0 ;
	if( OPTION_OPEN( secret_flag ) ){
		modemax = 9 ;
		modetbl = mode_tbl_9 ;
	} else {
		modemax = 8 ;
		modetbl = mode_tbl_8 ;
	}
	for( i = 0 ; i < modemax ; i ++ ){
		if( modetbl[i] == Sys->cs_mode_flag ) break ;
		cursor ++ ;
	}
	mode_enable_sub( 0, cursor ) ;
	Palette_Init() ;
	Texture_Init() ;
	Work_init_all() ;
	Replay_stop() ;
	CS_ConfigSet() ;
	CS_PauseInit() ;
	nfInit( 0 ) ;
	load_init() ;
	camera_init( 4 ) ;
	bg_set( 0 ) ;
	fog_init( 0 ) ;
	light_set( 0 ) ;
	scene_file_set( SCENE_HOME_MENU ) ;
	scene_file_set( SCENE_COMMON ) ;
	sel_item00_set() ;
	menu_model_set00() ;
#ifdef HOST_PORT
	setup_on = 0 ;
	host_tag = 0 ;
	host_dmg = 4 ;
	host_red = 0 ;
#endif
	mode_cover_set() ;
	screen_fade_set( -1, Sys->cnt_0, SCREEN_FADE_IN ) ;
}

/* the fade in, and the music started again */
void cs_main_menu02( void )
{
	if( -- Sys->cnt_0 == 0 ){
		if( Sys->cnt_7 ){
			sdStreamStopN() ;
			bgm_load( BGM_MENU ) ;
		}
		Sys->r_no_1 = 3 ;
		Sys->r_no_2 = 0 ;
	}
}

/* the cursor moved over the modes, and one chosen: those with choices open them */
void cs_main_menu03( void )
{
	Uint16 sw ;
	Sint8 side ;

	Rnd() ;
	dc00_mes_disp() ;
	mode_pad_enable_sub() ;
	Sys->r_no_4 = 0 ;
	if( Sys->cnt_3 == 0 ){
		Sys->cnt_4 = 0 ;
		if( ( sw = ( Psw[0].repeat | Psw[1].repeat | Psw[0].on | Psw[1].on ) & KEY_LEVER ) ){
			Sys->cnt_3 = 8 ;
			CpSnd_cm_sd_Req( 0x90, 8 ) ;
			if( sw & KEY_UP ){
				cursor = mode_up[cursor] ;
				Sys->r_no_4 = mode_enable_sub( 0, cursor ) ;
			}
			if( sw & KEY_DOWN ){
				cursor = mode_down[cursor] ;
				Sys->r_no_4 = mode_enable_sub( 1, cursor ) ;
			}
			if( sw & KEY_LEFT ){
				cursor = mode_left[cursor] ;
				Sys->r_no_4 = mode_enable_sub( 2, cursor ) ;
			}
			if( sw & KEY_RIGHT ){
				cursor = mode_right[cursor] ;
				Sys->r_no_4 = mode_enable_sub( 3, cursor ) ;
			}
		}
		if( joy_cancel_ck() ){
			Sys->r_no_1 = 5 ;
			Sys->cnt_0 = 90 ;
			CpSnd_cm_sd_Req( 0x93, 8 ) ;
			return ;
		}
		side = cs_menu_in_check() ;
		if( !side ) return ;
		if( Sys->r_no_4 ){
			CpSnd_cm_sd_Req( 0x94, 8 ) ;
			return ;
		}
		switch( Sys->cs_mode_flag ){
		case HOME_ARCADE: case HOME_VERSUS: case HOME_SURVIVAL:
#ifdef HOST_PORT
		case HOME_TRAINING:
#endif
			Sys->r_no_1 = 4 ;
			CpSnd_cm_sd_Req( 0x92, 8 ) ;
			Sys->cnt_1 = 1 ;
			Sys->battle_type = 0 ;
			Sys->cnt_3 = 30 ;
			Sys->cnt_4 = 1 ;
#ifdef HOST_PORT
			if( SETUP_MODE( Sys->cs_mode_flag ) ){
				setup_open() ;
				break ;
			}
#endif
			menu_model_set01() ;
			break ;
		case HOME_NETWORK:
			if( side & 2 ){
				CpSnd_cm_sd_Req( 0x94, 8 ) ;
				break ;
			}
			Sys->r_no_1 = 4 ;
			CpSnd_cm_sd_Req( 0x92, 8 ) ;
			Sys->cnt_1 = 1 ;
			Sys->cnt_3 = 30 ;
			Sys->cnt_4 = 1 ;
			Sys->cnt_5 = 0 ;
			break ;
		case HOME_COLOR_EDIT: case HOME_GROOVE_EDIT:
			Sys->r_no_1 = 4 ;
			CpSnd_cm_sd_Req( 0x92, 8 ) ;
			Sys->cnt_1 = 1 ;
			Sys->cnt_3 = 30 ;
			Sys->cnt_4 = 1 ;
			Sys->cnt_5 = 1 ;
			break ;
		default:
			CpSnd_cm_sd_Req( 0x92, 8 ) ;
			Sys->r_no_1 = 6 ;
			Sys->cnt_0 = 60 ;
			Sys->cs_player_flag = side ;
			break ;
		}
	} else {
		Sys->cnt_3 -- ;
	}
}

/* a mode's choices: the kind of team, or the network's choice, and the mode started */
void cs_main_menu31( void )
{
	Uint16 key ;
	VEC3 pos ;
	VEC2 cen ;
	Sint8 flag, side ;

	Rnd() ;
#ifdef HOST_PORT
	if( setup_on ){
		setup_run() ;
		return ;
	}
#endif
	dc00_mes_disp() ;
	if( mode_pad_enable_sub() ){
		Sys->r_no_1 = 3 ;
		Sys->cnt_3 = 30 ;
		Sys->cnt_1 = 0 ;
		return ;
	}
	Sys->r_no_4 = 0 ;
	flag = 0 ;
	key = Psw[0].repeat | Psw[1].repeat | Psw[0].on | Psw[1].on ;
	if( Sys->cnt_3 == 0 ){
		Sys->cnt_4 = 1 ;
#ifdef HOST_PORT
#endif
		if( joy_cancel_ck() ){
			Sys->r_no_1 = 3 ;
			switch( Sys->cs_mode_flag ){
			case HOME_NETWORK: case HOME_COLOR_EDIT: case HOME_GROOVE_EDIT:
				Sys->cnt_3 = 0 ;
				break ;
			default:
				Sys->cnt_3 = 30 ;
				break ;
			}
			Sys->cnt_1 = 0 ;
			CpSnd_cm_sd_Req( 0x93, 8 ) ;
			return ;
		}
		switch( Sys->cs_mode_flag ){
		case HOME_ARCADE: case HOME_VERSUS:
			if( key & ( KEY_UP | KEY_DOWN ) ){
				Sys->cnt_3 = 8 ;
				CpSnd_cm_sd_Req( 0x90, 8 ) ;
				if( key & KEY_UP ) Sys->battle_type -- ;
				if( key & KEY_DOWN ) Sys->battle_type ++ ;
				Sys->battle_type = ( Sys->battle_type + 3 ) % 3 ;
				flag = 1 ;
			}
			break ;
		case HOME_SURVIVAL:
			if( key & ( KEY_UP | KEY_DOWN ) ){
				Sys->cnt_3 = 8 ;
				CpSnd_cm_sd_Req( 0x90, 8 ) ;
				if( key & KEY_UP ) Sys->battle_type -- ;
				if( key & KEY_DOWN ) Sys->battle_type ++ ;
				Sys->battle_type = ( Sys->battle_type + 3 ) % 3 ;	/* all, endless, and endless with a ratio team */
				flag = 1 ;
			}
			break ;
		case HOME_NETWORK:
			if( key & ( KEY_LEFT | KEY_RIGHT ) ){
				Sys->cnt_3 = 8 ;
				CpSnd_cm_sd_Req( 0x90, 8 ) ;
				if( key & KEY_LEFT ) Sys->cnt_5 -- ;
				if( key & KEY_RIGHT ) Sys->cnt_5 ++ ;
				Sys->cnt_5 &= 1 ;
				flag = 1 ;
			}
			break ;
		}
		if( !flag ){
			side = cs_menu_in_check() ;
			if( side ){
				if( Sys->cs_mode_flag == HOME_NETWORK ){
					Sys->cs_player_flag = 1 ;
					CpSnd_cm_sd_Req( 0x92, 8 ) ;
					if( Sys->cnt_5 ){
						Sys->r_no_1 = 6 ;
						Sys->cnt_0 = 60 ;
					} else {
						Sys->r_no_1 = 8 ;
						Sys->cnt_0 = 31 ;
						screen_fade_set( -1, 30, SCREEN_FADE_OUT ) ;
					}
				} else {
					CpSnd_cm_sd_Req( 0x92, 8 ) ;
					Sys->r_no_1 = 6 ;
					Sys->cnt_0 = 60 ;
					Sys->cs_player_flag = side ;
				}
			}
		}
	} else {
		Sys->cnt_3 -- ;
	}
	switch( Sys->cs_mode_flag ){
	case HOME_NETWORK: case HOME_COLOR_EDIT: case HOME_GROOVE_EDIT:
		pos.x = 95.0f ;
		pos.y = 105.0f ;
		pos.z = 9.7f ;
		cen.x = 315.0f ;
		cen.y = 210.0f ;
		spr_window_set( pos, cen ) ;
		break ;
	}
}

/* cancelled: the fade out, and back to the title */
void cs_main_menu04( void )
{
	if( Sys->cnt_0 == 31 ){
		screen_fade_set( -1, 30, SCREEN_FADE_OUT ) ;
		sdStreamFadeOutN( 60 ) ;
	}
	if( -- Sys->cnt_0 == 0 ){
		Sys->game_status = PLAY_DEMO ;
		Sys->r_no_0 = 1 ;
		Sys->r_no_1 = Sys->r_no_2 = Sys->r_no_3 = Sys->r_no_4 = Sys->r_no_5 = Sys->r_no_6
			= Sys->r_no_7 = 0 ;
		Sys->cnt_0 = Sys->cnt_1 = Sys->cnt_2 = Sys->cnt_3 = Sys->cnt_4 = Sys->cnt_5 = Sys->cnt_6
			= Sys->cnt_7 = 0 ;
		Sys->next_demo_no = 5 ;
	}
}

/* decided: the fade out, and the mode chosen started */
void cs_main_menu05( void )
{
	int mode ;
#ifdef HOST_PORT
	static int surv_three ;	/* a survival team run under 3 on 3's rules */
#endif

	if( Sys->cnt_0 == 31 ){
		screen_fade_set( -1, 30, SCREEN_FADE_OUT ) ;
		mode = Sys->cs_mode_flag ;
		if( mode == HOME_ARCADE || mode == HOME_SURVIVAL || mode == HOME_VERSUS || mode == HOME_TRAINING ) sdStreamFadeOutN( 60 ) ;
	}
#ifdef HOST_PORT
	if( setup_on && Sys->cnt_0 > 1 ) setup_draw() ;	/* stays up while the screen fades */
	if( Sys->cnt_0 == 1 && Sys->cs_mode_flag == HOME_VERSUS && vs_draft_main() ) return ;	/* EX: the cards first */
#endif
	if( -- Sys->cnt_0 == 0 ){
		Sys->r_no_1 = 7 ;
		Sys->r_no_2 = Sys->r_no_3 = Sys->r_no_4 = Sys->r_no_5 = Sys->r_no_6 = Sys->r_no_7 = 0 ;
		Sys->cnt_7 = 0 ;
		Sys->player_flag = Sys->cs_player_flag ;
		memset( &SystemWork.stage, 0, 0x100 ) ;
		surv_team = 0 ;
#ifdef HOST_PORT
		setup_on = 0 ;
		surv_three = 0 ;
		if( Sys->cs_mode_flag == HOME_SURVIVAL ){	/* the screen's team and type, as the run's kind */
			int team = Sys->battle_type ;

			if( team >= 3 ){
				host_tag = 1 ;
				team -= 3 ;
			}
			if( team == 2 ) Sys->battle_type = surv_endless ? BATTLE_SINGLE : 0 ;	/* one fighter: the game's endless, or all */
			else {
				surv_three = team == 1 ;
				surv_table = ( surv_endless ? 0 : 4 ) + surv_three * 2 + host_tag ;
				Sys->battle_type = 2 ;	/* a team run, below */
			}
			host_log( "survival: team %d, tag %d, endless %d, battle type %d, team run table %d", team, host_tag, surv_endless, Sys->battle_type,
				Sys->battle_type == 2 ? surv_table : -1 ) ;
		} else if( SETUP_MODE( Sys->cs_mode_flag ) && Sys->battle_type >= 3 ){
			host_tag = 1 ;
			Sys->battle_type -= 3 ;	/* ratio and 3 on 3, as the game's own */
		}
#endif
		switch( Sys->cs_mode_flag ){
		case HOME_ARCADE:
			if( Sys->battle_type == 1 ) Sys->battle_type = 2 ;
			else if( Sys->battle_type == 2 ) Sys->battle_type = 1 ;
			GameEntrance( Sys->cs_player_flag ) ;
			break ;
		case HOME_SURVIVAL:
			if( Sys->battle_type == 2 ){	/* the ratio team's: the arcade's ratio match rules, with endless's fighters */
				surv_team = 1 ;
				surv_team_start() ;
#ifdef HOST_PORT
				Sys->battle_type = surv_three ? BATTLE_3ON3 : 0 ;
#else
				Sys->battle_type = 0 ;
#endif
			}
			Sys->here_disable = 1 ;
			Sys->continue_on = 0 ;
			GameEntrance( Sys->cs_player_flag ) ;
			break ;
		case HOME_VERSUS:
			if( Sys->battle_type == 1 ) Sys->battle_type = 2 ;
			else if( Sys->battle_type == 2 ) Sys->battle_type = 1 ;
			Sys->here_disable = 1 ;
			Sys->event_flag = 1 ;
			Sys->continue_on = 0 ;
			sdStreamStopN() ;
#ifdef HOST_PORT
			vs_set_to = vs_match ? vs_first_to[vs_match - 1] : 0 ;
			vs_set_winner = vs_set_wins[0] = vs_set_wins[1] = 0 ;
#endif
			GameEntrance( 3 ) ;
			break ;
		case HOME_TRAINING:
			TrainingInit() ;
			Sys->here_disable = 1 ;
			Sys->continue_on = 0 ;
			Sys->timer_type = 3 ;
#ifdef HOST_PORT	/* the team chosen on the setup screen, in the game's numbering */
			if( Sys->battle_type == 1 ) Sys->battle_type = 2 ;
			else if( Sys->battle_type == 2 ) Sys->battle_type = 1 ;
#else
			Sys->battle_type = 0 ;
#endif
			GameEntrance( Sys->cs_player_flag ) ;
			break ;
		case HOME_COLOR_EDIT:
			CS_GameConfigSet() ;
			Player_work_init( 0 ) ;
			Player_work_init( 1 ) ;
			to_game_init( &player_work[0] ) ;
			to_game_init( &player_work[1] ) ;
			break ;
		case HOME_REPLAY:
			break ;
		case HOME_NETWORK:
			Sys->demo_init_load = 0 ;
			break ;
		case HOME_GROOVE_EDIT:
			break ;
		case HOME_OPTION:
			break ;
		}
	}
}

/* the modes that run in the menu's task */
void cs_main_menu06( void )
{
	switch( Sys->cs_mode_flag ){
	case HOME_ARCADE: case HOME_SURVIVAL: case HOME_VERSUS: case HOME_TRAINING:
		break ;
	case HOME_REPLAY:
		ReplayModeMain() ;
		break ;
	case HOME_COLOR_EDIT:
		ColorEditModeMain() ;
		break ;
	case HOME_GROOVE_EDIT:
		GrooveEditMain() ;
		break ;
	case HOME_NETWORK:
		NetworkModeMain() ;
		break ;
	case HOME_OPTION:
		OptionModeMain() ;
		break ;
	}
}

/* the network: the fade out, then its start */
void cs_main_menu08( void )
{
	Sys->cnt_0 -- ;
	if( Sys->cnt_0 <= 0 ){
		Sys->r_no_1 = 9 ;
		memory_card_move_init() ;
	}
}

void cs_main_menu09( void )
{
	if( memory_card_move( CARD_SYS | CARD_SAVE ) ){
		Sys->r_no_1 = 6 ;
		Sys->cnt_0 = 2 ;
	}
}

/* the cursor put on a mode: versus needs both pads and the network the first, a mode off the menu is
   passed over in the way it moved, and one not found gives the menu's first */
static int mode_enable_sub( Sint8 type, Sint8 mode_no )
{
	static Sint8 *move_tbl[4] = { mode_up, mode_down, mode_left, mode_right } ;
	Sint8 i, j, n, k, save_mode ;
	Sint8 *skip ;

	if( mode_no == 2 && ( !CS_PadInfo[0].now || !CS_PadInfo[1].now ) ) mode_no = 1 ;
	if( mode_no == 5 && !CS_PadInfo[0].now ) mode_no = 8 ;
	save_mode = mode_no ;
	for( i = 0 ; i < modemax ; i ++ ){
		if( mode_no == modetbl[i] ) goto found ;
	}
	i = n = 0 ;
	skip = mode_skip ;
	while( skip[i] != -1 ){
		if( skip[i] == mode_no ){
			mode_no = move_tbl[type][mode_no] ;
			i = 0 ;
			n ++ ;
			if( n >= 3 ){
				mode_no = save_mode ;
				break ;
			}
		} else {
			i ++ ;
		}
	}
	for( k = 0 ; k < 3 ; k ++ ){
		for( j = 0 ; j < modemax ; j ++ ){
			if( mode_no == modetbl[j] ) goto found ;
		}
		mode_no = move_tbl[type][mode_no] ;
	}
	mode_no = modetbl[0] ;
found :
	Sys->cs_mode_flag = mode_no ;
	cursor = mode_no ;
	return 0 ;
}

/* 1 if the mode can't be played with the pads in: the cursor goes to the mode that can */
static int mode_pad_enable_sub( void )
{
	if( Sys->cs_mode_flag == HOME_VERSUS && ( !CS_PadInfo[0].now || !CS_PadInfo[1].now ) ){
		cursor = Sys->cs_mode_flag = HOME_SURVIVAL ;
		Sys->cnt_1 = 0 ;
		return 1 ;
	}
	if( Sys->cs_mode_flag == HOME_NETWORK && !CS_PadInfo[0].now ){
		cursor = Sys->cs_mode_flag = HOME_OPTION ;
		Sys->cnt_1 = 0 ;
		return 1 ;
	}
	return 0 ;
}

/* the side that decided, a bit, by its decide button or start */
static Sint8 cs_menu_in_check( void )
{
	Sint8 side ;

	side = 0 ;
	if( joy_ok_ck_each( 0 ) || ( Psw[0].on & KEY_START ) ) side = 1 ;
	else if( joy_ok_ck_each( 1 ) || ( Psw[1].on & KEY_START ) ) side = 2 ;
	return side ;
}

/* the menu's works: the modes' frame, and one for each mode left off */
static void mode_cover_set( void )
{
	PLAYER_WORK *w ;
	Sint8 i ;

	i = 0 ;
	if( !OPTION_OPEN( secret_flag ) ){
		if( ( w = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
		w->jmp_addr = cs_menu_move ;
		w->in_screen = 0 ;
		w->rate_x = 2 ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		w->id = 0 ;
		w->type0 = 4 ;
		w->pos = home_pos[4] ;
		w->pos.z = -74.99f ;
		w->rot = op_p3_tbl[1] ;
		w->col = op_argb_tbl[0] ;
		w->scale = op_p3_tbl[1] ;
		w->draw_type = OBJ_POS ;
	}
	for( ; mode_skip[i] != -1 ; i ++ ){
		if( ( w = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
		w->jmp_addr = cs_menu_move ;
		w->in_screen = 0 ;
		w->rate_x = 2 ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		w->id = 0 ;
		w->type0 = mode_skip[i] ;
		w->pos = home_pos[mode_skip[i]] ;
		w->pos.z = -74.99f ;
		w->rot = op_p3_tbl[1] ;
		w->col = op_argb_tbl[0] ;
		w->scale = op_p3_tbl[1] ;
		w->draw_type = OBJ_POS ;
	}
}

/* a side's decide button: its light kick, and its heavy kick on a pad with C and Z */
Uint16 joy_ok_ck_sub( Sint8 side )
{
	Uint16 sw ;

	sw = KEY_LK ;
	if( port_peri[side]->support & ( PDD_DGT_TC | PDD_DGT_TZ ) ) sw = KEY_LK | KEY_HK ;
	return sw ;
}

/* a side pressed its decide button */
int joy_ok_ck_each( Sint8 id )
{
	if( !( Psw[id].on & joy_ok_ck_sub( id ) ) ) return 0 ;
	return 1 ;
}

/* either side did */
int joy_ok_ck( void )
{
	if( !joy_ok_ck_each( 0 ) && !joy_ok_ck_each( 1 ) ) return 0 ;
	return 1 ;
}

/* a side pressed its cancel button, its medium kick */
int joy_cancel_ck_each( Sint8 id )
{
	if( !( Psw[id].on & KEY_MK ) ) return 0 ;
	return 1 ;
}

/* either side did */
int joy_cancel_ck( void )
{
	if( !joy_cancel_ck_each( 0 ) && !joy_cancel_ck_each( 1 ) ) return 0 ;
	return 1 ;
}

/* back to the mode menu, from a mode */
void demo_exit_sub( void )
{
	Sys->game_status = PLAY_TEST ;
	Sys->r_no_0 = 3 ;
	Sys->r_no_1 = 1 ;
	Sys->r_no_2 = Sys->r_no_3 = Sys->r_no_4 = Sys->r_no_5 = Sys->r_no_6 = Sys->r_no_7 = 0 ;
	Sys->cnt_0 = Sys->cnt_1 = Sys->cnt_2 = Sys->cnt_3 = Sys->cnt_4 = Sys->cnt_5 = Sys->cnt_6
		= Sys->cnt_7 = 0 ;
}

/* a side that may cancel (player_flag) did */
int cancel_side_ck( void )
{
	int ret ;

	ret = 0 ;
	if( Sys->player_flag & 1 ) ret |= joy_cancel_ck_each( 0 ) ;
	if( Sys->player_flag & 2 ) ret |= joy_cancel_ck_each( 1 ) ;
	return ret ;
}

/* the menu's works, by id */
void cs_menu_move( PLAYER_WORK *w )
{
	static void ( *home_obj_jmp[] )( PLAYER_WORK *w ) = {
		cs_menu_000, cs_menu_001, cs_menu_002, cs_menu_003, cs_menu_004, cs_menu_005, cs_menu_006, cs_menu_007,
	} ;

	/* a model's bytes: id its routine (home_obj_jmp), type0 the mode or choice it stands for */
	home_obj_jmp[w->id]( w ) ;
}

/* the modes' frame, grey while a mode's choices are open */
void cs_menu_000( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		w->draw_type |= OBJ_FADE ;
	case 1:
		if( Sys->cnt_4 ) w->col = op_argb_tbl[5] ;
		else w->col = op_argb_tbl[0] ;
		break ;
	}
}

/* the cursor: on its mode, blinking, and stretched open over a mode's choices */
void cs_menu_001( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		w->draw_type |= OBJ_SCALE | OBJ_FADE ;
		lozenge_reset( w ) ;
	case 1:
		if( Sys->cnt_1 ){
			switch( Sys->cs_mode_flag ){
			case HOME_ARCADE: case HOME_SURVIVAL: case HOME_VERSUS:
				w->routine_0 ++ ;
				w->pos = home_sub_pos[0] ;
				w->scale.x = 1.0f ;
				w->scale.y = 0.0f ;
				w->timer0 = 30 ;
				w->acc.y = 1.0f / w->timer0 ;
				break ;
			case HOME_NETWORK: case HOME_COLOR_EDIT: case HOME_GROOVE_EDIT:
				w->routine_0 = 5 ;
				w->scale.y = 1.0f ;
				lozenge_reset( w ) ;
				w->pos = home_pos[Sys->cs_mode_flag] ;
				break ;
			}
			break ;
		}
		w->pos = home_pos[Sys->cs_mode_flag] ;
		w->type0 = Sys->cs_mode_flag ;
		lozenge_sub( w ) ;
		break ;
	case 2:
		w->timer0 -- ;
		if( w->timer0 < 0 ){
			w->routine_0 ++ ;
			w->scale.y = 1.0f ;
		} else {
			w->scale.y = w->scale.y + w->acc.y ;
		}
		break ;
	case 3:
		if( Sys->cnt_1 == 0 ){
			w->routine_0 ++ ;
			w->timer0 = 30 ;
			break ;
		}
		lozenge_sub( w ) ;
		break ;
	case 4:
		w->timer0 -- ;
		if( w->timer0 < 0 ){
			w->routine_0 = 1 ;
			w->scale.y = 1.0f ;
			lozenge_reset( w ) ;
			w->pos = home_pos[Sys->cs_mode_flag] ;
		} else {
			w->scale.y = w->scale.y - w->acc.y ;
		}
		break ;
	case 5:
		if( Sys->cnt_1 == 0 ) w->routine_0 = 1 ;
		break ;
	}
}

/* the cursor's blink started: dark, at its size, and its steps over sixty frames */
static void lozenge_reset( PLAYER_WORK *w )
{
	w->timer1 = 60 ;
	w->col.r = 0.0f ;
	w->col.g = 0.0f ;
	w->col.b = 0.0f ;
	w->scale.x = 1.0f ;
	w->scale.y = 1.0f ;
	w->scale.z = 1.0f ;
	w->spd.x = 0.15f / w->timer1 ;
	w->spd.z = 1.0f / w->timer1 ;
}

/* the cursor's blink: it grows and lights, then shrinks and darkens */
static void lozenge_sub( PLAYER_WORK *w )
{
	w->timer1 -- ;
	if( w->timer1 <= 0 ){
		w->timer1 = 60 ;
		w->spd.x = -w->spd.x ;
		w->spd.z = -w->spd.z ;
	} else {
		if( w->routine_0 <= 1 ){
			w->scale.x = w->scale.x + w->spd.x ;
			w->scale.y = w->scale.x ;
		}
		w->col.r = w->col.r + w->spd.z ;
		w->col.g = w->col.b = w->col.r ;
	}
}

/* a piece that follows the work in master_add, in front of it */
void cs_menu_002( PLAYER_WORK *w )
{
	PLAYER_WORK *pl ;

	pl = w->master_add ;
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		w->pos.z = -74.97f ;
		w->draw_type |= OBJ_SCALE | OBJ_FADE ;
	case 1:
		w->col = pl->col ;
		w->pos.x = pl->pos.x ;
		w->pos.y = pl->pos.y ;
		w->scale.x = pl->scale.x ;
		w->scale.y = pl->scale.y ;
		break ;
	}
}

/* a piece that follows the work in master_add, in front of it, scaled */
void cs_menu_003( PLAYER_WORK *w )
{
	PLAYER_WORK *pl ;

	pl = w->master_add ;
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		w->pos.z = -74.96f ;
		w->draw_type |= OBJ_SCALE ;
	case 1:
		w->col = pl->col ;
		w->pos.x = pl->pos.x ;
		w->pos.y = pl->pos.y ;
		w->scale.x = pl->scale.x ;
		w->scale.y = pl->scale.y ;
		break ;
	}
}

/* the mode's picture, from the modes' texture, three across, at the cursor; full size while the
   cursor blinks, and opened with it */
void cs_menu_004( PLAYER_WORK *w )
{
	PLAYER_WORK *pl ;
	Sint16 x, y ;

	pl = w->master_add ;
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		w->pos.z = -74.95f ;
		w->draw_type |= OBJ_SCALE | OBJ_UV_SCROLL ;
	case 1:
		w->pos.x = pl->pos.x ;
		w->pos.y = pl->pos.y ;
		x = Sys->cs_mode_flag % 3 ;
		y = Sys->cs_mode_flag / 3 ;
		w->scroll_u = x * 85.0f / 256.0f ;
		w->scroll_v = y * 55.0f / 256.0f ;
		if( pl->routine_0 <= 1 ) w->scale = op_p3_tbl[1] ;
		else {
			w->scale.x = pl->scale.x ;
			w->scale.y = pl->scale.y ;
		}
		break ;
	}
}

/* a choice of a mode (type0): slid in from the right, lit while chosen, and slid out once the
   choices close */
void cs_menu_005( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		w->draw_type |= OBJ_TRNSL ;
		w->col.a = 1.0f ;
		w->acc = w->pos ;
		w->acc.x = 0.0f ;
		w->timer0 = 30 ;
		dm09_sp_calc_ss( &w->spd, &w->acc, dm09_dist_calc( w->pos, w->acc ), w->timer0 ) ;
		if( Sys->battle_type != w->type0 ){
			w->col.r = 0.5f ;
			w->col.a = 1.0f ;
		}
	case 1:
		w->timer0 -- ;
		if( w->timer0 < 0 ){
			w->routine_0 ++ ;
			w->timer0 = 30 ;
			w->acc.x = 1.0f / w->timer0 ;
			break ;
		}
		dm09_pos_add( &w->pos, &w->spd, &w->acc ) ;
		break ;
	case 2:
#ifdef HOST_PORT
		if( Sys->cnt_1 == 0
 ){
#else
		if( Sys->cnt_1 == 0 ){
#endif
			w->routine_0 ++ ;
			w->acc = w->pos ;
			w->acc.x = 150.0f ;
			w->timer0 = 30 ;
			dm09_sp_calc_as( &w->spd, &w->acc, dm09_dist_calc( w->pos, w->acc ), w->timer0 ) ;
		} else {
			if( Sys->battle_type == w->type0 ){
				if( w->routine_1 == 0 ){
					w->routine_1 ++ ;
					w->col.r = 1.0f ;
					w->col.a = 1.0f ;
					w->timer0 = 30 ;
					w->acc.x = -1.0f / w->timer0 ;
				}
				w->timer0 -- ;
				if( w->timer0 <= 0 ){
					w->timer0 = 30 ;
					w->acc.x = -w->acc.x ;
				} else {
					w->col.a = w->col.a + w->acc.x ;
				}
			} else {
				w->routine_1 = 0 ;
				w->col.r = 0.5f ;
				w->col.a = 1.0f ;
			}
		}
		break ;
	case 3:
		w->timer0 -- ;
		if( w->timer0 < 0 ){
			w->routine_0 ++ ;
			w->in_screen = 0 ;
			break ;
		}
		dm09_pos_add( &w->pos, &w->spd, &w->acc ) ;
		break ;
	case 4:
		w->routine_0 ++ ;
		break ;
	case 5:
		Push_work( w ) ;
		break ;
	}
#ifdef HOST_PORT
	if( w->in_screen ){
	}
#endif
}

/* a choice's name, on the choice in master_add: white while chosen, grey while not */
void cs_menu_006( PLAYER_WORK *w )
{
	PLAYER_WORK *pl ;

	pl = w->master_add ;
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		w->draw_type |= OBJ_FADE ;
	case 1:
		if( pl->routine_0 >= 4 ){
			w->routine_0 ++ ;
			w->in_screen = 0 ;
		} else {
			w->pos.x = pl->pos.x + ( w->type == 1 ? SURV_RATIO_DX : 0.0f ) ;
			if( Sys->battle_type == w->type0 ) w->col = op_argb_tbl[0] ;
			else w->col.r = w->col.g = w->col.b = 0.6f ;
		}
		break ;
	case 2:
		Push_work( w ) ;
		break ;
	}
}

/* a cover on a mode (type0) that needs pads: the network's the first, versus's (type 0) both */
void cs_menu_007( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 0 ;
		w->draw_type |= OBJ_FADE ;
		w->pos = home_pos[w->type0] ;
		w->pos.z = -74.99f ;
	case 1:
		if( Sys->cnt_4 ) w->col = op_argb_tbl[5] ;
		else w->col = op_argb_tbl[0] ;
		if( w->type ){
			if( !CS_PadInfo[0].now ) w->in_screen = 1 ;
			else w->in_screen = 0 ;
		} else if( !CS_PadInfo[0].now || !CS_PadInfo[1].now ) w->in_screen = 1 ;
		else w->in_screen = 0 ;
		break ;
	case 2:
		break ;
	}
}

/* a work of the menu: its kind (cs_menu_move's), model, type, sub_type and place */
typedef struct HOME_OBJ_DATA {
	Sint8	kind;
	Sint8	model;
	Sint8	type;
	Sint8	sub_type;
	Sint8	pos;
} HOME_OBJ_DATA;

/* the menu's works: its frame and grid, the covers on versus and the network, then the cursor and
   the three pieces that follow it */
void menu_model_set00( void )
{
	static VEC3 home_obj_pos[3] = {
		{ 0.0f, 0.0f, 0.0f }, { 0.0f, -1.0f, -14.0f }, { 0.0f, 0.0f, -112.5f },
	} ;
	static HOME_OBJ_DATA home_obj_data[4] = {
		{ 0, 0, 0, 0, 2 }, { 0, 1, 0, 0, 1 }, { 7, 14, 0, 2, 0 }, { 7, 14, 1, 5, 0 },
	} ;
	PLAYER_WORK *w, *cur ;
	int i, n ;

	for( i = 0 ; i < sizeof( home_obj_data ) / sizeof( home_obj_data[0] ) ; i = i + 1 ){
		if( ( w = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
		w->jmp_addr = cs_menu_move ;
		w->in_screen = 0 ;
		w->rate_x = home_obj_data[i].model ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		w->id = home_obj_data[i].kind ;
		w->type = home_obj_data[i].type ;
		w->type0 = home_obj_data[i].sub_type ;
		w->pos = home_obj_pos[home_obj_data[i].pos] ;
		w->rot = op_p3_tbl[1] ;
		w->col = op_argb_tbl[0] ;
		w->draw_type |= OBJ_POS ;
		w->timer1 = w->timer0 = 0 ;
		w->dir = 0 ;
	}
	if( ( cur = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
	cur->jmp_addr = cs_menu_move ;
	cur->in_screen = 0 ;
	cur->rate_x = 3 ;
	cur->obj_no = cur->rate_x ;
	cur->obj = scene_head->obj[( Sint16 )cur->rate_x] ;
	cur->id = 1 ;
	cur->type = 0 ;
	cur->type0 = 0 ;
	cur->pos = home_pos[Sys->cs_mode_flag] ;
	cur->rot = op_p3_tbl[1] ;
	cur->col = op_argb_tbl[0] ;
	cur->scale = op_p3_tbl[1] ;
	cur->draw_type |= OBJ_POS | OBJ_SCALE ;
	cur->timer1 = cur->timer0 = 0 ;
	cur->dir = 0 ;
	n = 2 ;
	for( i = 4 ; i < 7 ; i ++ ){
		if( ( w = Pull_work( cur, 3, 2 ) ) == NULL ) return ;
		w->jmp_addr = cs_menu_move ;
		w->in_screen = 0 ;
		w->rate_x = i ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		w->id = n ;
		w->type = 0 ;
		w->type0 = 0 ;
		w->pos = cur->pos ;
		w->rot = op_p3_tbl[1] ;
		w->col = op_argb_tbl[0] ;
		w->scale = op_p3_tbl[1] ;
		if( 0 ) w->scale = op_p3_tbl[1] ;	/* left out of the build */
		w->draw_type |= OBJ_POS ;
		w->timer1 = w->timer0 = 0 ;
		w->dir = 0 ;
		w->master_add = cur ;
		n = n + 1 ;
	}
}

/* a mode's choices, each with its name: survival's two, and the three kinds of team */
void menu_model_set01( void )
{
	static Sint8 home_sub_type[3] = { 0, 2, 1 } ;
	static VEC3 home_sub_pos3[3] = {
		{ 150.0f, 13.0f, -74.985f }, { 150.0f, -13.0f, -74.985f }, { 150.0f, 0.0f, -74.985f },
	} ;
	/* survival's three choices, top to bottom (the arcade's rows) */
	static VEC3 home_sub_pos3s[3] = {
		{ 150.0f, 13.0f, -74.985f }, { 150.0f, 0.0f, -74.985f }, { 150.0f, -13.0f, -74.985f },
	} ;
	PLAYER_WORK *w, *nw ;
	int i, max, model ;

	if( Sys->cs_mode_flag == HOME_SURVIVAL ){
		max = 3 ;
		model = 11 ;
	} else {
		max = 3 ;
		model = 8 ;
	}
	for( i = 0 ; i < max ; i ++ ){
		if( ( w = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
		w->jmp_addr = cs_menu_move ;
		w->in_screen = 0 ;
		w->draw_type |= OBJ_POS | OBJ_FADE ;
		w->rate_x = 7 ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		w->id = 5 ;
		if( Sys->cs_mode_flag == HOME_SURVIVAL ){
			w->pos = home_sub_pos3s[i] ;
			w->type0 = i ;
		} else {
			w->pos = home_sub_pos3[i] ;
			w->type0 = home_sub_type[i] ;
		}
		w->rot = op_p3_tbl[1] ;
		w->col.r = 1.0f ;
		w->col.g = 0.168f ;
		w->col.b = 0.0f ;
#ifdef HOST_PORT
#endif
		if( ( nw = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
		nw->jmp_addr = cs_menu_move ;
		nw->in_screen = 0 ;
		nw->rate_x = Sys->cs_mode_flag == HOME_SURVIVAL && i == 2 ? 8 : model + i ;	/* the third is the arcade's ratio match label */
		nw->obj_no = nw->rate_x ;
		nw->obj = scene_head->obj[( Sint16 )nw->rate_x] ;
		nw->id = 6 ;
		if( Sys->cs_mode_flag == HOME_SURVIVAL ) nw->type0 = i ;
		else nw->type0 = home_sub_type[i] ;
		nw->pos = op_p3_tbl[0] ;
		if( Sys->cs_mode_flag == HOME_SURVIVAL && i < 2 ) nw->pos.y = i ? SURV_INF_DY : SURV_ALL_DY ;
		nw->rot = op_p3_tbl[1] ;
		nw->col = op_argb_tbl[0] ;
		nw->scale = op_p3_tbl[1] ;
		nw->draw_type = OBJ_POS ;
		nw->master_add = w ;
		if( i == 2 && Sys->cs_mode_flag == HOME_SURVIVAL ){
			nw->type = 1 ;
			nw->pos.y = SURV_RATIO_DY ;
		}
	}
}

#ifdef HOST_PORT
/* A screen's sprite textures (its first count), read from the disc into a temporary buffer and kept in spare texture
   slots from slot: the Groove Edit scene's labels for the EX after SURVIVAL, and the ranking's letters (surv.c) */
#define EX_SLOT	3000
extern int nl_tex_offset ;
static void scene_sprites( int scene, int first, int slot, int count )
{
	const Sint16 *file = &scene_file_tbl[scene * 2] ;
	Uint32 size0 = stream_tbl[file[0]].size, size1 = stream_tbl[file[1]].size ;
	Uint8 *comp = ( Uint8 * )host_temp_alloc( size1 + 4096 ), *buf = ( Uint8 * )host_temp_alloc( 0x500000 + size0 + 4096 ) ;
	SCENE_HEAD *head ;
	int i, was = nl_tex_offset ;

	if( comp != NULL && buf != NULL ){
		file_load( file[1], comp, 1 ) ;
		lz_unpack16( ( Sint16 * )comp, ( Uint16 * )buf ) ;
		file_load( file[0], buf + 0x500000, 1 ) ;
		obj_file_reloc( buf + 0x500000, buf ) ;
		head = ( SCENE_HEAD * )( buf + 0x500000 ) ;
		nlSetCommonTextureOffset( slot ) ;
		for( i = 0 ; i < count && head->thd[first + i].width ; i ++ ){
			nlSpriteLoadTextureOnce( head->thd + first, NULL, i ) ;
		}
		nlSetCommonTextureOffset( was ) ;
	}
	host_temp_free( comp ) ;
	host_temp_free( buf ) ;
}

void host_scene_sprites( int scene, int slot, int count )
{
	scene_sprites( scene, 0, slot, count ) ;
}

/* one texture of a screen's, by its number */
void host_scene_sprite( int scene, int texture, int slot )
{
	scene_sprites( scene, texture, slot, 1 ) ;
}

/* a lettering style's texture made, from the screens' textures (port/nl/cvs_fonts.c) */
void host_style_load( int style )
{
	extern void host_style_build( int style, void ( *read )( int scene, int texture, int slot ) ) ;

	host_style_build( style, host_scene_sprite ) ;
}

/* ---- the setup screen ---- */
enum { ROW_TEAM, ROW_EX, ROW_MATCH, ROW_DMG, ROW_RED, ROW_START, ROW_EXIT } ;
static Sint8 setup_red ;	/* the RED HEALTH row's choice */
static Sint8 setup_dmg = 4 ;	/* the DAMAGE row's choice: quarters from 1 to 20, then 21 for 2 HIT and 22 for 1 HIT */
static Sint8 setup_row ;
static PLAYER_WORK *setup_hid[64] ;	/* the mode menu's works, put out of sight while the screen is up */
static int setup_hid_n ;

static int setup_mode_index( void )
{
	return Sys->cs_mode_flag == HOME_ARCADE ? 0 : Sys->cs_mode_flag == HOME_VERSUS ? 1 : Sys->cs_mode_flag == HOME_SURVIVAL ? 2 : 3 ;
}

static int setup_has( int mode, int row )
{
	if( row == ROW_MATCH ) return mode == 1 || mode == 2 ;	/* VERSUS's match, SURVIVAL's type */
	return row == ROW_TEAM || row == ROW_DMG || row >= ROW_START || mode != 3 ;	/* TRAINING has only the team and the damage */
}

static Sint8 *setup_ex( int mode )
{
	return mode == 1 ? &vs_is_ex : mode == 2 ? &surv_ex : &arcade_groove ;
}

/* a model of another screen's scene, loaded into a buffer of its own (*keep, one a scene) with its
   textures at slot, for a screen to show beside its own */
#define BORROW_SIZE	0x100000	/* host_kept's place: the textures (under 0xc0000 for the scenes borrowed), then the models */
#define BORROW_OBJ	0x0c0000
void *host_borrow( Uint8 **keep, int scene, int no, int slot )
{
	const Sint16 *file = &scene_file_tbl[scene * 2] ;
	SCENE_HEAD *head ;
	Uint8 *buf = *keep, *comp ;
	int was = nl_tex_offset ;

	if( buf == NULL ){
		comp = ( Uint8 * )host_temp_alloc( stream_tbl[file[1]].size + 4096 ) ;
		buf = ( Uint8 * )host_kept( keep ) ;
		if( comp == NULL || buf == NULL || stream_tbl[file[0]].size > BORROW_SIZE - BORROW_OBJ ) return NULL ;
		file_load( file[1], comp, 1 ) ;
		lz_unpack16( ( Sint16 * )comp, ( Uint16 * )buf ) ;
		file_load( file[0], buf + BORROW_OBJ, 1 ) ;
		obj_file_reloc( buf + BORROW_OBJ, buf ) ;
		host_temp_free( comp ) ;
		*keep = buf ;
	}
	head = ( SCENE_HEAD * )( buf + BORROW_OBJ ) ;
	nlSetCommonTextureOffset( slot ) ;
	nlObjPutLoadTexture( head->obj[no], head->thd ) ;
	nlSetCommonTextureOffset( was ) ;
	return head->obj[no] ;
}

/* the cursor: Groove Edit's mark (its model 24), moving as ge_model_010 moves it there: it turns in to its row from
   far off, then spins */
#define CURSOR_MODEL	24
#define CURSOR_SLOT		3100
/* the screen's layers, by distance (2D's z is one): the background, then the panel (106) and the row's bar (105), this
   cursor where ge_model_010 has it (100), and the text (1.2) */
#define CURSOR_NEAR		1.0f
#define CURSOR_Z		( -100.0f * CURSOR_NEAR )
#define CURSOR_CX		72.5f	/* its middle on the screen, clear of the bar's end and the label */
#define CURSOR_CY		251.5f	/* the height the menu's camera looks at, as the cursor is measured */
#define CURSOR_UNIT		( 318.7f / 100.0f / CURSOR_NEAR )	/* the screen's pixels a unit at that depth */
static PLAYER_WORK *setup_mark ;

static Float setup_mark_y( void )
{
	return ( CURSOR_CY - ( host_setup_row_y( setup_mode_index(), setup_row ) + 9.0f ) ) / CURSOR_UNIT ;
}

static void setup_mark_move( PLAYER_WORK *w )
{
	w->in_screen = setup_row < ROW_START ;	/* the list's only */
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->draw_type |= OBJ_ROT_X | OBJ_ROT_Y | OBJ_SCALE | OBJ_POS ;
		w->scale.x = w->scale.y = 0.95f * CURSOR_NEAR ;
		w->scale.z = CURSOR_NEAR ;
		w->rot.x = w->rot.y = 360.0f ;
		w->timer0 = 10 ;
		w->acc.x = w->acc.y = 36.0f ;
		w->pos.x = 50.0f * CURSOR_NEAR ;
		w->pos.y = 30.0f * CURSOR_NEAR ;
		w->pos.z = 150.0f * CURSOR_NEAR ;
		w->spd.x = ( ( CURSOR_CX - 320.0f ) / CURSOR_UNIT - w->pos.x ) / 10.0f ;
		w->spd.y = ( setup_mark_y() - w->pos.y ) / 10.0f ;
		w->spd.z = ( CURSOR_Z - w->pos.z ) / 10.0f ;
	case 1:
		if( -- w->timer0 < 0 ){
			w->routine_0 ++ ;
			w->rot.x = w->rot.y = 0.0f ;
			w->timer1 = 0 ;
			break ;
		}
		w->rot.x -= w->acc.x ;
		w->rot.y -= w->acc.y ;
		w->pos.x += w->spd.x ;
		w->pos.y += w->spd.y ;
		w->pos.z += w->spd.z ;
		break ;
	case 2:
		w->timer1 += 4 ;
		if( w->timer1 > 360 ) w->timer1 = 0 ;
		w->rot.x = w->timer1 * 2 ;
		w->rot.y = w->timer1 ;
		w->pos.x = ( CURSOR_CX - 320.0f ) / CURSOR_UNIT ;
		w->pos.y = setup_mark_y() ;
		break ;
	}
}

static void setup_mark_open( void )
{
	PLAYER_WORK *w ;
	static Uint8 *keep ;
	void *obj = host_borrow( &keep, SCENE_GROOVE_EDIT, CURSOR_MODEL, CURSOR_SLOT ) ;

	setup_mark = NULL ;
	if( obj == NULL || ( w = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
	w->jmp_addr = setup_mark_move ;
	w->in_screen = 0 ;
	w->obj_no = CURSOR_MODEL ;
	w->obj = obj ;
	w->col = op_argb_tbl[0] ;
	setup_mark = w ;
}

static void setup_open( void )
{
	setup_on = 1 ;
	setup_row = setup_has( setup_mode_index(), ROW_TEAM ) ? ROW_TEAM : ROW_START ;
	setup_hid_n = 0 ;
	Sys->battle_type = team_kind[setup_mode_index()] ;
	host_font_load() ;
	setup_mark_open() ;
}

static void setup_show( void )
{
	while( setup_hid_n ) setup_hid[-- setup_hid_n]->in_screen = 1 ;
}

static void setup_draw( void )
{
	int mode = setup_mode_index() ;

	host_setup_draw( mode, setup_row, team_kind[mode], *setup_ex( mode ), mode == 2 ? surv_endless : vs_match, setup_dmg, setup_red ) ;
}

static void setup_leave( void )
{
	setup_on = 0 ;
	if( setup_mark ) Push_work( setup_mark ) ;
	setup_mark = NULL ;
	setup_show() ;
	Sys->r_no_1 = 3 ;
	Sys->cnt_3 = 30 ;
	Sys->cnt_1 = 0 ;
}

static int setup_out ;	/* EXIT taken: the frames left of the fade out */

static void setup_run( void )
{
	int mode = setup_mode_index(), d, count ;
	Uint16 key = Psw[0].repeat | Psw[1].repeat | Psw[0].on | Psw[1].on ;
	PLAYER_WORK *w ;
	Sint8 side ;

	if( setup_out ){	/* leaving as the option screens do: the fade out, then the mode menu afresh, fading in */
		setup_draw() ;
		if( -- setup_out ) return ;
		setup_on = 0 ;
		setup_mark = NULL ;
		setup_hid_n = 0 ;
		Work_chain_init( 5 ) ;
		Work_chain_init( 3 ) ;
		demo_exit_sub() ;
		return ;
	}
	for( w = Work_chain_top[3] ; w ; w = w->work_next ){	/* all but the menu's frame, with its help box */
		if( w->in_screen && w != setup_mark && setup_hid_n < 64 && !( w->id == 0 && w->obj_no == 1 ) ){
			w->in_screen = 0 ;
			setup_hid[setup_hid_n ++] = w ;
		}
	}
	Sys->r_no_4 = 0 ;
	if( mode_pad_enable_sub() ){	/* VERSUS with a pad gone */
		setup_leave() ;
		return ;
	}
	setup_draw() ;
	if( Sys->cnt_3 ){
		Sys->cnt_3 -- ;
		return ;
	}
	if( joy_cancel_ck() ){	/* cancel puts the cursor on EXIT, as on the Groove Edit screens */
		if( setup_row != ROW_EXIT ){
			CpSnd_cm_sd_Req( 0x93, 8 ) ;
			setup_row = ROW_EXIT ;
			Sys->cnt_3 = 8 ;
		}
		return ;
	}
	if( key & ( KEY_UP | KEY_DOWN ) ){
		Sys->cnt_3 = 8 ;
		CpSnd_cm_sd_Req( 0x90, 8 ) ;
		if( setup_row == ROW_EXIT ) setup_row = ROW_START ;
		do setup_row = ( setup_row + ( key & KEY_UP ? 5 : 1 ) ) % 6 ;	/* START and EXIT are one stop */
		while( !setup_has( mode, setup_row ) ) ;
		return ;
	}
	if( ( key & ( KEY_LEFT | KEY_RIGHT ) ) && setup_row >= ROW_START ){
		Sys->cnt_3 = 8 ;
		CpSnd_cm_sd_Req( 0x90, 8 ) ;
		setup_row = setup_row == ROW_START ? ROW_EXIT : ROW_START ;
		return ;
	}
	if( ( key & ( KEY_LEFT | KEY_RIGHT ) ) && setup_row < ROW_START ){
		d = key & KEY_LEFT ? -1 : 1 ;
		count = 5 ;
		Sys->cnt_3 = 8 ;
		CpSnd_cm_sd_Req( 0x90, 8 ) ;
		if( setup_row == ROW_TEAM ){
			do team_kind[mode] = ( team_kind[mode] + d + count ) % count ;
			while( mode == 3 && ( team_kind[mode] == 1 || team_kind[mode] == 2 ) ) ;	/* TRAINING: single, or a tag team */
		}
		else if( setup_row == ROW_RED ) setup_red ^= 1 ;
		else if( setup_row == ROW_DMG ) setup_dmg = ( setup_dmg - 1 + d + 22 ) % 22 + 1 ;	/* by a quarter from 0.25 to 5, then 2 HIT and 1 HIT, round */
		else if( setup_row == ROW_MATCH && mode == 2 ) surv_endless ^= 1 ;
		else if( setup_row == ROW_MATCH ) vs_match = ( vs_match + d + 4 ) % 4 ;
		else *setup_ex( mode ) ^= 1 ;
		Sys->battle_type = team_kind[mode] ;
		return ;
	}
	if( !( side = cs_menu_in_check() ) ) return ;
	CpSnd_cm_sd_Req( setup_row == ROW_EXIT ? 0x93 : 0x92, 8 ) ;
	if( setup_row == ROW_EXIT ){
		setup_out = 31 ;
		screen_fade_set( -1, 30, SCREEN_FADE_OUT ) ;
		return ;
	}
	Sys->battle_type = team_kind[mode] ;
	host_dmg = setup_dmg ;
	host_red = mode == 3 ? 0 : setup_red ;	/* not in training, which keeps everyone full */
	Sys->r_no_1 = 6 ;
	Sys->cnt_0 = 60 ;
	Sys->cs_player_flag = side ;
	if( mode == 1 && vs_is_ex ) vs_ex_begin() ;
	else if( mode == 0 && arcade_groove ) groove_run_begin() ;
	else if( mode == 2 && surv_ex ) groove_run_begin() ;
	else if( mode == 1 ) gr_run_end() ;
	else groove_run_end() ;
}
#endif
