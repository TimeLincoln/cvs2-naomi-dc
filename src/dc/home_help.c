/* The home game's mode menu: the help under it, two lines for the mode or the choice the cursor is
   on, and the warnings over the modes that save to a system file. */
#include "dc.h"
#include "font.h"

extern char *strcpy( char *s1, const char *s2 ) ;
extern unsigned long strlen( const char *s ) ;
extern void font_col_set( Uint32 col ) ;

void dc00_mes_disp( void ) ;
#ifdef HOST_PORT
extern const char *const surv_kind_name[2] ;	/* home_menu.c's */
extern Sint8 surv_step, vs_step ;
extern void font_scale_set( Float s ) ;
#endif

/* the ratio endless choice's help: the Japanese, and in the English patch's language (the patch has no line for it); kept here,
   not in home_menu's literals, which the patch's text is matched to */
static char *surv_team_help[2] = {
	"\x83\x8c\x83\x56\x83\x49\x83\x60\x81\x5b\x83\x80\x82\xc5\x81\x41\x96\xb3\x8c\xc0\x82\xc9\x90\xed\x82\xa2\x91\xb1\x82\xaf\x82\xdc\x82\xb7\x81\x42",
	"\x81\x40",	/* one line: the second is a full-width space */
} ;
#ifdef HOST_PORT
static char *surv_team_help_en[2] = { "Fight endless ratio teams.", "" } ;
#endif

#ifdef HOST_PORT
/* the stacked menus' own help, where they have none from the game: VERSUS's steps (VERSUS or EX, single match or set,
   the set's length), Arcade EX and Survival EX in their menus of two */
static const char *const vs_help[3][3][2] = {
	{ { "Defeat the other player in a match.", "" },
	  { "Defeat the other player in a match, Start with 3", "bonuses. Loser gets a bonus after each fight in a set." } },
	{ { "Fight one on one, round by round.", "A single round match" },
	  { "Defeat the other player in a match.", "First to win the set number of rounds wins the match." } },
	{ { "First to win 3 rounds wins.", "" }, { "First to win 5 rounds wins.", "" }, { "First to win 10 rounds wins.", "" } },
} ;
static const char *const arcade_ex_help[2] = { "Fight with a team you pick and earn bonuses", "along your journey." } ;
static const char *const surv_ex_help[2] = { "See how many you can defeat,", "earn bonuses along your journey." } ;

/* a line centred, its letters narrowed when it is longer than the box holds */
static void help_line( const char *str, Float y )
{
	int n = ( int )strlen( str ) ;
	Float s = n > 52 ? 52.0f / n : 1.0f ;
	char buf[80] ;

	if( n == 0 ) return ;
	strcpy( buf, str ) ;
	font_scale_set( s ) ;
	font_print( 320 - n / 2 * 10 * s, y, 11.91f, buf ) ;
	font_scale_set( 1.0f ) ;
}

static void help_two( const char *const *mes )
{
	help_line( mes[0], 378.0f ) ;
	help_line( mes[1], 406.0f ) ;
}
#endif

/* the help, each line centred */
void dc00_mes_disp( void )
{
	char buf[80] ;
	char **mes ;

	font_col_set( FONT_WHITE ) ;
	if( Sys->cnt_1 != 0 && Sys->cnt_4 != 0 ){
		switch( Sys->cs_mode_flag ){
		case HOME_SURVIVAL :
			mes = Sys->battle_type == 2 ? surv_team_help : home_help[12 + Sys->battle_type] ;
#ifdef HOST_PORT
			if( Sys->battle_type == 2 && host_english ) mes = surv_team_help_en ;
#endif
			break ;
		case HOME_ARCADE :
		case HOME_VERSUS :
			mes = home_help[9 + Sys->battle_type] ;
			break ;
		case HOME_COLOR_EDIT :
		case HOME_GROOVE_EDIT :
			if( Sys->cnt_4 ){
				mes = home_help[14] ;
				strcpy( buf, mes[0] ) ;
				font_print( 320 - ( int )strlen( buf ) / 2 * 10, 180.0f, 9.7f, buf ) ;
				strcpy( buf, mes[1] ) ;
				font_print( 320 - ( int )strlen( buf ) / 2 * 10, 208.0f, 9.7f, buf ) ;
			}
			mes = home_help[Sys->cs_mode_flag] ;
			break ;
		case HOME_NETWORK :
			if( Sys->cnt_4 ){
				mes = home_help[15] ;
				strcpy( buf, mes[0] ) ;
				font_print( 320 - ( int )strlen( buf ) / 2 * 10, 150.0f, 9.7f, buf ) ;
				strcpy( buf, mes[1] ) ;
				font_print( 320 - ( int )strlen( buf ) / 2 * 10, 178.0f, 9.7f, buf ) ;
				strcpy( buf, mes[2] ) ;
				font_print( 320 - ( int )strlen( buf ) / 2 * 10, 206.0f, 9.7f, buf ) ;
				yes_no_disp_yu( Sys->cnt_5, 0x106 ) ;
			}
			mes = home_help[Sys->cs_mode_flag] ;
			break ;
		}
	} else mes = home_help[Sys->cs_mode_flag] ;
#ifdef HOST_PORT
	if( Sys->cnt_1 != 0 && Sys->cnt_4 != 0 ){
		if( Sys->cs_mode_flag == HOME_VERSUS && vs_step < 3 ){
			help_two( vs_help[vs_step][Sys->battle_type] ) ;
			return ;
		}
		if( Sys->cs_mode_flag == HOME_ARCADE && surv_step == 0 && Sys->battle_type == 1 ){
			help_two( arcade_ex_help ) ;
			return ;
		}
		if( Sys->cs_mode_flag == HOME_SURVIVAL && surv_step == 0 && Sys->battle_type == 1 ){
			help_two( surv_ex_help ) ;	/* both lines: the name is on the bar */
			return ;
		}
	}
	if( Sys->cs_mode_flag == HOME_SURVIVAL && Sys->cnt_1 != 0 && Sys->cnt_4 != 0 ){
		/* Groove Survival's menus: the type in capitals on the first line, then one line of help */
		strcpy( buf, surv_kind_name[surv_step == 0 ? Sys->battle_type : surv_groove] ) ;
		font_print( 320 - ( int )strlen( buf ) / 2 * 10, 378.0f, 11.91f, buf ) ;
		if( surv_step == 0 ) strcpy( buf, home_help[1][1] ) ;
		else strcpy( buf, mes[0] ) ;
		font_print( 320 - ( int )strlen( buf ) / 2 * 10, 406.0f, 11.91f, buf ) ;
		return ;
	}
#endif
	strcpy( buf, mes[0] ) ;
	font_print( 320 - ( int )strlen( buf ) / 2 * 10, 378.0f, 11.91f, buf ) ;
	strcpy( buf, mes[1] ) ;
	font_print( 320 - ( int )strlen( buf ) / 2 * 10, 406.0f, 11.91f, buf ) ;
}
