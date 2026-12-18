/* The options' ranking shown: five places of the chosen ranking at a time, each with its groove,
   its name, its team and its score, wins or time, and the marks beside them. */
#include "dc.h"
#include "scr.h"
#include "player.h"

extern int sprintf( char *s, const char *fmt, ... ) ;
extern char *strcpy( char *s1, const char *s2 ) ;
extern char *strcat( char *s1, const char *s2 ) ;

extern void host_rank_caption( int table, Float y ) ;	/* surv.c */
extern Sint8 pl_name_code[][8] ;	/* each character's name, coded */
extern char *letter_tbl[] ;	/* the name entry's letters, by letter number */

void his_rank_init( void ) ;
void his_rank_move( void ) ;
static void hr_scr( void ) ;
static void hr_put00( void ) ;
static void hr_put01( void ) ;
static void hr_put02( void ) ;
static void hr_put_rank( int x, int y, int line ) ;
static void hr_put_name( int x, int y, int line ) ;
static void hr_put_groove( int x, int y, int line ) ;
static void hr_put_gp00( int x, int y, int line ) ;
static void hr_put_gp01( int x, int y, int line ) ;
static void hr_put_wins( int x, int y, int line ) ;
static void hr_put_time( int x, int y, int line ) ;
static void hr_put_plname00( int x, int y, int line ) ;
static void hr_put_plname02( int x, int y, int line ) ;
static void hr_put_ticker( int x, int y, int line ) ;
static void hr_work_set( void ) ;
static void hr_work_move( PLAYER_WORK *w ) ;
static void hr_work_mov00( PLAYER_WORK *w ) ;
static void hr_work_mov01( PLAYER_WORK *w ) ;
static void hr_work_mov02( PLAYER_WORK *w ) ;
static void hr_work_mov03( PLAYER_WORK *w ) ;
static void hr_boss_check( PLAYER_WORK *w ) ;

/* the grooves' letters */
static char *groove_str[8] = { "  C", "  A", "  P", "  S", "  N", "  K", "EX1", "EX2" } ;

/* the ranking shown: the page's (6 and 7 survival's, 8 the ratio match's) */
static RANK_DATA *hr_tbl( void )
{
	return Sys->cnt_7 >= 8 ? RatioRankWork[Sys->cnt_7 - 8] : RankingWork[Sys->cnt_7] ;
}

/* the ranking of the groove chosen on its page, from its top */
void his_rank_init( void )
{
	int kind ;

	if( Sys->cnt_2 == 0 ) kind = Sys->cnt_1 ;
	else if( Sys->cnt_2 == 1 ) kind = op_free + 3 ;
	else if( Sys->cnt_2 == 2 ) kind = Sys->cnt_4 + 6 ;	/* 8 on: the team runs' */
	Sys->cnt_6 = 0 ;
	Sys->cnt_7 = kind ;
	Sys->cnt_5 = 0 ;
}

void his_rank_move( void )
{
	static void ( *disp_tbl[16] )( void ) = {
		hr_put00, hr_put00, hr_put00,
		hr_put01, hr_put01, hr_put01,
		hr_put02, hr_put02, hr_put02,
		hr_put02, hr_put02, hr_put02, hr_put02, hr_put02, hr_put02, hr_put02,
	} ;

	if( !Sys->cnt_5 && !Sys->cnt_2 ){
		Sys->cnt_5 = 1 ;
		hr_work_set() ;
	}
	hr_scr() ;
	disp_tbl[Sys->cnt_7]() ;
	if( Sys->cnt_7 >= 8 ) host_rank_caption( Sys->cnt_7 - 8, 84.0f ) ;
}

/* up and down move the five places shown */
static void hr_scr( void )
{
	Uint16 sw ;

	sw = op_swdata() ;
	if( sw & KEY_UP && Sys->cnt_6 > 0 ){
		cs_snd_cur( 0 ) ;
		Sys->cnt_6 -- ;
	}else if( sw & KEY_DOWN && Sys->cnt_6 < 5 ){
		cs_snd_cur( 0 ) ;
		Sys->cnt_6 ++ ;
	}
}

/* the Capcom grooves' rankings: their scores */
static void hr_put00( void )
{
	Sint16 kind ;
	int i, y, line, top, first ;

	kind = Sys->cnt_7 ;
	top = Sys->cnt_6 ;
	first = top ;	/* set, and not used */
	for( i = 0, y = 112, line = top ; i < 5 ; i ++, y += 65, line ++ ){
		hr_put_groove( 248, y + 36, line ) ;
		hr_put_rank( 28, y + 20, line ) ;
		hr_put_name( 96, y + 11, line ) ;
		hr_put_gp00( 200, y + 8, line ) ;
		hr_put_plname00( 492, y, line ) ;
	}
}

/* the SNK grooves' rankings: their wins */
static void hr_put01( void )
{
	Sint16 kind ;
	int i, y, line, top, x, num ;

	x = 476 ;	/* the teams' column */
	kind = Sys->cnt_7 ;
	top = Sys->cnt_6 ;
	num = 5 ;	/* the rows on a page */
	i = 0 ;
	line = top ;
	y = 112 ;
	while( i < num ){
		hr_put_groove( 268, y + 38, line ) ;
		hr_put_rank( 28, y + 20, line ) ;
		hr_put_name( 112, y + 11, line ) ;
		hr_put_wins( 268, y + 11, line ) ;
		hr_put_plname00( x, y, line ) ;
		i ++, y += 65, line ++ ;
	}
}

/* the EX grooves' rankings: their points, wins and times */
static void hr_put02( void )
{
	Sint16 kind ;
	int i, y, top ;

	kind = Sys->cnt_7 ;
	top = Sys->cnt_6 ;
	y = 112 ;
	for( i = 0 ; i < 5 ; i ++ ){
		hr_put_groove( 252, y + 38, top + i ) ;
		hr_put_rank( 28, y + 20, top + i ) ;
		hr_put_name( 104, y + 3, top + i ) ;
		hr_put_gp01( 416, y + 9, top + i ) ;
		if( Sys->cnt_7 >= 7 ) hr_put_wins( 228, y + 11, top + i ) ;
		else hr_put_wins( 252, y + 11, top + i ) ;
		hr_put_time( 416, y + 33, top + i ) ;
		if( Sys->cnt_7 >= 8 ) hr_put_ticker( 104, y + 38, top + i ) ;
		else hr_put_plname02( 104, y + 38, top + i ) ;
		y += 65 ;
	}
}

/* the place: 1st to 3rd, then 4th on */
static void hr_put_rank( int x, int y, int line )
{
	char buf[8] ;

	if( line < 3 ){
		if( line == 0 ) strcpy( buf, " 1st" ) ;
		else if( line == 1 ) strcpy( buf, " 2nd" ) ;
		else strcpy( buf, " 3rd" ) ;
	}else{
		sprintf( buf, "%2dth", line + 1 ) ;
	}
	GTrPrint( x - 16, y, 8, buf ) ;
}

/* the name entered, three letters */
static void hr_put_name( int x, int y, int line )
{
	RANK_DATA *rd ;
	int i ;

	rd = hr_tbl() ;
	rd = rd + line ;
	for( i = 0 ; i < 3 ; i ++ ){
		GTrPrint( x + i * 32, y, 14, "%s", letter_tbl[rd->name[i]] ) ;
	}
}

/* the groove played, in its colour */
static void hr_put_groove( int x, int y, register int line )
{
	static Sint8 col_tbl[8] = { 24, 25, 26, 27, 28, 29, 30, 30 } ;
	RANK_DATA *rd ;
	char buf[16] ;

	rd = &hr_tbl()[line] ;
	strcpy( buf, groove_str[rd->groove] ) ;
	GTrPrint( x, y, col_tbl[rd->groove], buf ) ;
	strcpy( buf, "-GROOVE" ) ;
	GTrPrint( x + 44, y, col_tbl[rd->groove], buf ) ;
}

/* the score, in thousands, a letter at a time */
static void hr_put_gp00( int x, int y, int line )
{
	RANK_DATA *rd ;
	Sint16 whole, frac ;
	char buf[16], str[16] ;
	int i ;

	rd = hr_tbl() ;
	whole = rd[line].score / 1000 ;
	frac = rd[line].score % 1000 ;
	sprintf( buf, "%4d", whole ) ;
	sprintf( str, "%03d", frac ) ;
	strcat( buf, "." ) ;
	strcat( buf, str ) ;
	for( i = 0 ; i < 16 ; i ++ ){
		if( buf[i] == 0 ) break ;
		GTrPrint( x + i * 24, y, 13, "%c", buf[i] ) ;
	}
}

/* the groove points, in thousands, which may be below 0 */
static void hr_put_gp01( int x, int y, int line )
{
	RANK_DATA *rd ;
	Sint32 v ;
	Sint16 whole, frac ;
	char str[16], buf[16] ;

	rd = hr_tbl() ;
	v = rd[line].score ;
	if( v < 0 ) v = -v ;
	whole = v / 1000 ;
	frac = v % 1000 ;
	if( whole > 9999 ) whole = 9999 ;
	if( rd[line].score < 0 ){
		if( whole > 999 ) whole = 999 ;
		whole = -whole ;
		if( whole == 0 && frac ) sprintf( buf, "  -0.%03d", frac ) ;
		else sprintf( buf, "% 4d.%03d", whole, frac ) ;
	}else sprintf( buf, "% 4d.%03d", whole, frac ) ;
	sprintf( str, "GP   " ) ;
	strcat( str, buf ) ;
	GTrPrint( x, y, 8, str ) ;
}

/* the wins, or all the fights cleared */
static void hr_put_wins( int x, int y, int line )
{
	RANK_DATA *rd ;
	int v, i, wx ;
	char buf[16] ;

	rd = hr_tbl() ;
	if( Sys->cnt_7 >= 6 ){
		v = rd[line].sv_wins ;
		if( v >= 999 ) v = 999 ;
	}else{
		v = rd[line].wins ;
		if( v >= 99 ) v = 99 ;
	}
	if( ( Sys->cnt_7 == 6 || Sys->cnt_7 >= 12 ) && v >= 48 ){	/* the all tables' */
		strcpy( buf, "ALL CLEAR" ) ;
		for( i = 0 ; i < 16 ; i ++ ){
			if( buf[i] == 0 ) break ;
			GTrPrint( x + i * 22 - 40, y, 13, "%c", buf[i] ) ;
		}
	}else{
		if( Sys->cnt_7 >= 7 ){
			sprintf( buf, "%3d", v ) ;
			wx = x + 24 ;
		}else{
			sprintf( buf, "%2d", v ) ;
			wx = x ;
		}
		for( i = 0 ; i < 16 ; i ++ ){
			if( buf[i] == 0 ) break ;
			GTrPrint( x + i * 24, y, 13, "%c", buf[i] ) ;
		}
		if( v <= 1 ) GTrPrint( wx + 64, y + 8, 8, "WIN" ) ;
		else GTrPrint( wx + 64, y + 8, 8, "WINS" ) ;
	}
}

/* the time played: minutes, seconds and hundredths */
static void hr_put_time( int x, int y, int line )
{
	RANK_DATA *rd ;
	Sint32 t, min, sec, cs ;
	char buf[16], str[16] ;

	rd = hr_tbl() ;
	t = rd[line].play_time ;
	min = t / 3600 ;
	sec = ( t - min * 3600 ) / 60 ;
	t = t - min * 3600 - sec * 60 ;
	cs = ( Float )t / 60.0f * 100.0f ;
	if( min > 99 ){
		min = 99 ;
		sec = 59 ;
		cs = 99 ;
	}
	sprintf( buf, "TIME " ) ;
	sprintf( str, "%02d'", min ) ;
	strcat( buf, str ) ;
	sprintf( str, "%02d\"", sec ) ;
	strcat( buf, str ) ;
	sprintf( str, "%02d", cs ) ;
	strcat( buf, str ) ;
	GTrPrint( x, y, 8, buf ) ;
}

/* the team's characters, one to three of them */
static void hr_put_plname00( int x, int y, int line )
{
	RANK_DATA *rd ;
	Sint16 n ;
	char buf[24] ;

	rd = hr_tbl() ;
	rd = rd + line ;
	for( n = 0 ; n < 4 ; n ++ ){
		if( rd->pl_type[n] == 48 ) break ;
	}
	switch( n ){
	case 1:
		no2code( pl_name_code[rd->pl_type[0]], buf ) ;
		GTrPrint( x, y + 21, 8, buf ) ;
		break ;
	case 2:
		no2code( pl_name_code[rd->pl_type[0]], buf ) ;
		GTrPrint( x, y + 8, 8, buf ) ;
		no2code( pl_name_code[rd->pl_type[1]], buf ) ;
		GTrPrint( x, y + 32, 8, buf ) ;
		break ;
	case 3:
		no2code( pl_name_code[rd->pl_type[0]], buf ) ;
		GTrPrint( x, y + 1, 8, buf ) ;
		no2code( pl_name_code[rd->pl_type[1]], buf ) ;
		GTrPrint( x, y + 21, 8, buf ) ;
		no2code( pl_name_code[rd->pl_type[2]], buf ) ;
		GTrPrint( x, y + 41, 8, buf ) ;
		break ;
	}
}

/* the first character's name */
static void hr_put_plname02( int x, int y, int line )
{
	register RANK_DATA *rd ;
	char buf[24] ;

	rd = hr_tbl() ;
	rd += line ;
	no2code( pl_name_code[rd->pl_type[0]], buf ) ;
	GTrPrint( x, y, 8, buf ) ;
}

/* the ratio table's team: every member's name, going by like a ticker in the room the one name has (ten letters, a step each tenth of a second or so) */
static void hr_put_ticker( int x, int y, int line )
{
	enum { ROOM = 10 } ;
	RANK_DATA *rd ;
	char buf[24], text[96], win[ROOM + 1] ;
	int n, len, off, i ;

	rd = hr_tbl() ;
	rd += line ;
	text[0] = 0 ;
	for( n = 0 ; n < 3 && rd->pl_type[n] != 48 ; n ++ ){
		no2code( pl_name_code[rd->pl_type[n]], buf ) ;
		if( n ) strcat( text, "/" ) ;
		strcat( text, buf ) ;
	}
	len = strlen( text ) ;
	if( len <= ROOM ){	/* it fits: kept still */
		GTrPrint( x, y, 8, "%s", text ) ;
		return ;
	}
	strcat( text, "/" ) ;	/* the name after the last, the first again, with the same mark between */
	len += 1 ;
	off = ( tmr_micro_get() / 140000 ) % len ;
	for( i = 0 ; i < ROOM ; i ++ ) win[i] = text[( off + i ) % len] ;
	win[ROOM] = 0 ;
	GTrPrint( x, y, 8, "%s", win ) ;
}

/* four marks for each of the five places */
static void hr_work_set( void )
{
	static Uint8 obj_tbl[4] = { 0x1a, 0x1c, 0x20, 0x21 } ;
	static Sint16 pos_x[4] = { 410, 290, 410, 290 } ;
	static Sint16 pos_y[5] = { 340, 160, -30, -230, -420 } ;
	PLAYER_WORK *w ;
	int i, j ;

	for( i = 0 ; i < 4 ; i ++ ){
		for( j = 0 ; j < 5 ; j ++ ){
			if( ( w = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
			w->jmp_addr = hr_work_move ;
			w->id = i ;
			w->rate_gx = j ;
			w->draw_type = OBJ_POS ;
			w->pos.x = pos_x[i] ;
			w->pos.y = pos_y[j] ;
			if( i / 2 == 0 ) w->pos.z = -929.0f ;
			else w->pos.z = -928.99f ;
			w->type0 = obj_tbl[i] ;
			w->obj_no = w->type0 ;
			w->obj = scene_head->obj[w->type0] ;
			w->timer0 = 0 ;
			w->rate_gy = 0 ;
			w->in_screen = 0 ;
		}
	}
}

static void hr_work_move( PLAYER_WORK *w )
{
	static void ( *mark_tbl[4] )( PLAYER_WORK *w ) = {
		hr_work_mov00, hr_work_mov01, hr_work_mov02, hr_work_mov03,
	} ;

	if( Sys->r_no_6 < 6 ){
		Push_work( w ) ;
		return ;
	}
	/* a mark's bytes: id its routine (mark_tbl), type0 its first model */
	mark_tbl[w->id]( w ) ;
}

/* the place's mark, of the kind it was won with */
static void hr_work_mov00( PLAYER_WORK *w )
{
	hr_boss_check( w ) ;
	w->obj_no = w->type0 + w->rate_gy ;
	w->obj = scene_head->obj[( Sint16 )( w->type0 + w->rate_gy )] ;
}

/* shown while the place is marked */
static void hr_work_mov01( PLAYER_WORK *w )
{
	RANK_DATA *rd ;
	int i ;
	int n ;

	rd = hr_tbl() ;
	i = Sys->cnt_6 ;
	rd += i + w->rate_gx ;
	n = rd->ending & 0x80 ;
	if( n ) w->in_screen = 1 ;
	else w->in_screen = 0 ;
}

/* a glow behind the place's mark, its colour of the mark's kind */
static void hr_work_mov02( PLAYER_WORK *w )
{
	Float col[2][3] = { { 0.0f, 0.235f, 1.0f }, { 1.0f, 0.168f, 0.0f } } ;
	int n ;
	Float f ;

	hr_boss_check( w ) ;
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->draw_type |= OBJ_SCALE | OBJ_FADE ;
		w->timer0 = 0 ;
		w->scale.z = 1.0f ;
		break ;
	default:
		w->timer0 = ( w->timer0 + 1 ) % 64 ;
		if( w->timer0 > 32 ) n = 64 - w->timer0 ;
		else n = w->timer0 ;
		f = n / 32.0f ;
		w->col.r = col[w->rate_gy][0] * f ;
		w->col.g = col[w->rate_gy][1] * f ;
		w->col.b = col[w->rate_gy][2] * f ;
		if( w->rate_gy ){
			f = 0.2f * f + 1.0f ;
			w->scale.x = w->scale.y = f ;
		}else{
			w->scale.x = w->scale.y = 1.0f ;
		}
		break ;
	}
}

/* the mark blinking, now and then */
static void hr_work_mov03( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		if( -- w->timer0 > 0 ) break ;
		w->routine_0 ++ ;
		w->timer1 = 4 ;
		break ;
	case 1:
		if( -- w->timer1 <= 0 ){
			w->routine_0 -- ;
			w->timer0 = 64 ;
			w->in_screen = 0 ;
		}
		if( w->timer1 % 2 ){
			w->in_screen = 1 ;
			hr_work_mov01( w ) ;
		}else{
			w->in_screen = 0 ;
		}
		break ;
	}
}

/* the place's kind of mark: shown if it has one */
static void hr_boss_check( PLAYER_WORK *w )
{
	RANK_DATA *rd ;
	int i ;
	Sint16 n ;

	rd = hr_tbl() ;
	i = Sys->cnt_6 ;
	rd += i + w->rate_gx ;
	n = rd->ending & 0x7f ;
	if( n ){
		w->rate_gy = n - 1 ;
		w->in_screen = 1 ;
	}else{
		w->in_screen = 0 ;
	}
}

/* 1 if the ranking can scroll up (dir 0) or down */
Sint8 hr_scr_ok_check( Sint8 dir )
{
	if( dir ){
		if( Sys->cnt_6 != 5 ) goto ok ;
	}else{
		if( Sys->cnt_6 != 0 ) goto ok ;
	}
	return 0 ;
ok:
	return 1 ;
}
