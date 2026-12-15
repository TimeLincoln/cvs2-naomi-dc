/* The memory card at the Dreamcast's start-up, one scene a step: the game's file loaded from the
   card that has it, or made on a card with room, and the messages for each case. */
#include "work.h"

/* the font's text (the font module) */
extern void nfInit( int mode ) ;
extern void font_col_set( Uint32 col ) ;
extern void font_print( Float x, Float y, Float z, const char *str ) ;

/* the memory cards (the vms module): each returns -1 while the cards are busy, else a bit for
   each card (its port times 2 and its slot) */
extern int vms_check_sys_file( void ) ;	/* the cards with the game's file */
extern int vms_check_unit( void ) ;	/* the cards in the ports */
extern int vms_check_free_12( void ) ;	/* the cards with room for it */
extern int vms_sys_load( int port ) ;	/* 0 once loaded */
extern int vms_sys_save( int port ) ;	/* 0 once saved */

/* the bits of both slots of card c's port */
#define PORT_BIT( c )	( ( 1 << ( c ) ) | ( 1 << ( ( c ) ^ 1 ) ) )

extern char *strcpy( char *s1, const char *s2 ) ;
extern char *strcat( char *s1, const char *s2 ) ;

void auto_load( void ) ;
void load_msg_disp( Float x, Float y ) ;
void block_msg_disp( int x, int y ) ;
void port_msg_disp( int x, int y ) ;
void vms_boot_init( void ) ;
void vms_boot_file_ck( void ) ;
void vms_boot_unit_ck( void ) ;
void vms_boot_free_ck( void ) ;
void vms_boot_loading( void ) ;
void vms_boot_loaded( void ) ;
void vms_boot_load_err( void ) ;
void vms_boot_make_ask( void ) ;
void vms_boot_no_card( void ) ;
void vms_boot_no_room( void ) ;
void vms_boot_making( void ) ;
void vms_boot_made( void ) ;
void vms_boot_make_err( void ) ;
void vms_boot_load_end( void ) ;
void vms_boot_load_end2( void ) ;
void vms_boot_skip( void ) ;

/****************************************************************/
/*			The card at start-up: its scene's step				*/
/****************************************************************/
void auto_load( void )
{
	static void ( *vms_boot_jmp[] )( void ) = {
		vms_boot_init, vms_boot_file_ck, vms_boot_unit_ck, vms_boot_free_ck,
		vms_boot_loading, vms_boot_loaded, vms_boot_load_err, vms_boot_make_ask,
		vms_boot_no_card, vms_boot_no_room, vms_boot_making, vms_boot_made,
		vms_boot_make_err, vms_boot_load_end, vms_boot_load_end2, vms_boot_skip
	} ;

	vms_boot_jmp[Sys->r_no_2]() ;
}

/****************************************************************/
/*			"Loading the file..."								*/
/****************************************************************/
void load_msg_disp( Float x, Float y )
{
	font_col_set( FONT_WHITE ) ;
	font_print( x, y, 11.91f, "オートロード中です…" ) ;
}

/****************************************************************/
/*			"A card with 12 blocks free is needed to save"		*/
/****************************************************************/
void block_msg_disp( int x, int y )
{
	font_col_set( FONT_WHITE ) ;
	font_print( x, y, 11.91f, "セーブを行うには　　ブロックの" ) ;
	font_col_set( FONT_YELLOW ) ;
#ifdef HOST_PORT
	if( host_english ){	/* the English patch's line has the blank for the number at its start */
		font_print( x, y, 11.91f, "１２" ) ;
	} else
#endif
	font_print( x + 160, y, 11.91f, "１２" ) ;
	font_col_set( FONT_WHITE ) ;
	font_print( x, y + 32, 11.91f, "空きがあるメモリーカードが必要です" ) ;
}

/****************************************************************/
/*			"The card in port A1 is used"						*/
/****************************************************************/
void port_msg_disp( int x, int y )
{
	char str[24] ;

	switch( Sys->auto_drive >> 1 ){
	case 0 :
		strcpy( str, "Ａ" ) ;
		break ;
	case 1 :
		strcpy( str, "Ｂ" ) ;
		break ;
	case 2 :
		strcpy( str, "Ｃ" ) ;
		break ;
	case 3 :
		strcpy( str, "Ｄ" ) ;
		break ;
	}
	if( Sys->auto_drive & 1 ) strcat( str, "２" ) ;
	else strcat( str, "１" ) ;
	font_col_set( FONT_WHITE ) ;
	font_print( x, y, 11.91f, "ポート　　のメモリーカードを使用します" ) ;
	font_col_set( FONT_YELLOW ) ;
#ifdef HOST_PORT
	if( host_english ){	/* the port's letter, in the English patch's line */
		font_print( x + 40, y, 11.91f, str ) ;
		return ;
	}
#endif
	font_print( x + 60, y, 11.91f, str ) ;
}

/****************************************************************/
/****************************************************************/
void vms_boot_init( void )
{
	Sys->auto_load_ok = 0 ;
	Sys->auto_check_out = 0 ;
	nfInit( 0 ) ;
	Sys->r_no_2 = 1 ;
}

/****************************************************************/
/*			A card with the game's file: load it				*/
/****************************************************************/
void vms_boot_file_ck( void )
{
	int bit ;
	int i ;

	load_msg_disp( 220.0f, 230.0f ) ;
	bit = vms_check_sys_file() ;
	if( bit == -1 ) return ;
	if( bit ){
		for( i = 0 ; i < 8 ; i ++ ){
			if( ( bit >> i ) & 1 ) break ;
		}
		Sys->auto_drive = i ;
		Sys->r_no_2 = 4 ;
	} else Sys->r_no_2 = 2 ;
}

/****************************************************************/
/*			Else the first card in the ports					*/
/****************************************************************/
void vms_boot_unit_ck( void )
{
	int bit ;
	int i ;

	load_msg_disp( 220.0f, 230.0f ) ;
	bit = vms_check_unit() ;
	if( bit == -1 ) return ;
	if( bit ){
		for( i = 0 ; i < 8 ; i ++ ){
			if( ( bit >> i ) & 1 ) break ;
		}
		Sys->auto_drive = i ;
		Sys->card_bit = bit ;
		Sys->r_no_2 = 3 ;
	} else {
		Sys->cnt_0 = 1800 ;
		Sys->r_no_2 = 8 ;
	}
}

/****************************************************************/
/*			It has room for the file: ask to make it			*/
/****************************************************************/
void vms_boot_free_ck( void )
{
	int bit ;
	int i ;

	load_msg_disp( 220.0f, 230.0f ) ;
	bit = vms_check_free_12() ;
	if( bit == -1 ) return ;
	if( bit ){
		for( i = 0 ; i < 8 ; i ++ ){
			if( ( bit >> i ) & 1 ) break ;
		}
		if( Sys->auto_drive == i ) Sys->r_no_2 = 7 ;
		else {
			Sys->cnt_0 = 1800 ;
			Sys->r_no_2 = 9 ;
		}
	} else {
		Sys->cnt_0 = 1800 ;
		Sys->r_no_2 = 9 ;
	}
}

/****************************************************************/
/****************************************************************/
void vms_boot_loading( void )
{
	int ret ;

	load_msg_disp( 220.0f, 216.0f ) ;
	port_msg_disp( 120, 248 ) ;
	if( ( ret = vms_sys_load( Sys->auto_drive ) ) == -1 ) return ;
	if( !ret ){
		Sys->unk_4f = 0 ;
		Sys->r_no_2 = 13 ;
	} else {
		Sys->unk_4f = 0 ;
		Sys->cnt_0 = 1800 ;
		Sys->r_no_2 = 6 ;
	}
}

/****************************************************************/
/*			"Loaded", for a while; then on to the attract		*/
/****************************************************************/
void vms_boot_loaded( void )
{
	font_col_set( FONT_WHITE ) ;
	font_print( 220.0f, 216.0f, 11.91f, "オートロードしました" ) ;
	port_msg_disp( 120, 248 ) ;
	Sys->cnt_0 -- ;
	if( !Sys->cnt_0 ){
		Sys->auto_load_ok = 1 ;
		Sys->r_no_1 = 11 ;
		Sys->r_no_2 = 0 ;
		CS_ConfigSet() ;
	}
}

/****************************************************************/
/*			"It would not load": START plays without saving		*/
/****************************************************************/
void vms_boot_load_err( void )
{
	font_col_set( FONT_WHITE ) ;
	font_print( 100.0f, 160.0f, 11.91f, "正しくロードできませんでした" ) ;
	block_msg_disp( 100, 192 ) ;
	font_col_set( FONT_WHITE ) ;
	font_print( 100.0f, 256.0f, 11.91f, "スタートボタンを押すとゲームを開始できますが" ) ;
	font_print( 100.0f, 288.0f, 11.91f, "ゲームの内容はオートセーブされません" ) ;
	demo_insert_disp() ;
	if( ( Psw[0].on & KEY_START ) || ( Psw[1].on & KEY_START ) || !Sys->cnt_0 ){
		Sys->r_no_1 = 11 ;
		Sys->r_no_2 = 0 ;
	}
	Sys->cnt_0 -- ;
}

/****************************************************************/
/*			"START makes the file", until the card changes		*/
/****************************************************************/
void vms_boot_make_ask( void )
{
	int bit ;

	block_msg_disp( 110, 174 ) ;
	font_col_set( FONT_WHITE ) ;
	font_print( 110.0f, 238.0f, 11.91f, "スタートボタンを押すとファイルを作成します" ) ;
	port_msg_disp( 110, 270 ) ;
	demo_insert_disp() ;
	bit = vms_check_unit() ;
	if( bit == -1 ) return ;
	if( ( bit & PORT_BIT( Sys->auto_drive ) ) != ( Sys->card_bit & PORT_BIT( Sys->auto_drive ) ) ){
		Sys->r_no_2 = 1 ;
		return ;
	}
	if( ( Psw[0].on & KEY_START ) || ( Psw[1].on & KEY_START ) ) Sys->r_no_2 = 10 ;
}

/****************************************************************/
/*			"No card": START plays without saving				*/
/****************************************************************/
void vms_boot_no_card( void )
{
	int bit ;

	font_col_set( FONT_WHITE ) ;
	font_print( 100.0f, 160.0f, 11.91f, "メモリーカードがささっていません" ) ;
	block_msg_disp( 100, 192 ) ;
	font_col_set( FONT_WHITE ) ;
	font_print( 100.0f, 256.0f, 11.91f, "スタートボタンを押すとゲームを開始できますが" ) ;
	font_print( 100.0f, 288.0f, 11.91f, "ゲームの内容はオートセーブされません" ) ;
	demo_insert_disp() ;
	if( ( bit = vms_check_unit() ) == -1 ) return ;
	if( bit ) Sys->r_no_2 = 1 ;
	else {
		if( ( Psw[0].on & KEY_START ) || ( Psw[1].on & KEY_START ) || !Sys->cnt_0 ){
			Sys->r_no_1 = 11 ;
			Sys->r_no_2 = 0 ;
		}
		Sys->cnt_0 -- ;
	}
}

/****************************************************************/
/*			"Not enough free blocks": START plays without saving	*/
/****************************************************************/
void vms_boot_no_room( void )
{
	int bit ;

	font_col_set( FONT_WHITE ) ;
	font_print( 100.0f, 160.0f, 11.91f, "空きブロックが不足しています" ) ;
	block_msg_disp( 100, 192 ) ;
	font_col_set( FONT_WHITE ) ;
	font_print( 100.0f, 256.0f, 11.91f, "スタートボタンを押すとゲームを開始できますが" ) ;
	font_print( 100.0f, 288.0f, 11.91f, "ゲームの内容はオートセーブされません" ) ;
	demo_insert_disp() ;
	if( ( bit = vms_check_unit() ) == -1 ) return ;
	if( ( bit & PORT_BIT( Sys->auto_drive ) ) != ( Sys->card_bit & PORT_BIT( Sys->auto_drive ) ) ) Sys->r_no_2 = 1 ;
	else {
		if( ( Psw[0].on & KEY_START ) || ( Psw[1].on & KEY_START ) || !Sys->cnt_0 ){
			Sys->r_no_1 = 11 ;
			Sys->r_no_2 = 0 ;
		}
		Sys->cnt_0 -- ;
	}
}

/****************************************************************/
/*			"Making the file: don't switch off or pull the card"	*/
/****************************************************************/
void vms_boot_making( void )
{
	int ret ;

	font_col_set( FONT_WHITE ) ;
	font_print( 110.0f, 152.0f, 11.91f, "ファイルを作成中です…電源を切ったり" ) ;
	font_print( 110.0f, 188.0f, 11.91f, "メモリーカードを抜いたりしないでください" ) ;
	port_msg_disp( 110, 224 ) ;
	if( ( ret = vms_sys_save( Sys->auto_drive ) ) == -1 ) return ;
	if( !ret ){
		Sys->cnt_0 = 60 ;
		Sys->r_no_2 = 11 ;
	} else {
		Sys->cnt_0 = 60 ;
		Sys->r_no_2 = 12 ;
	}
}

/****************************************************************/
/*			"Made", for a second; then on to the attract		*/
/****************************************************************/
void vms_boot_made( void )
{
	font_col_set( FONT_WHITE ) ;
	font_print( 220.0f, 230.0f, 11.91f, "ファイルを作成しました" ) ;
	Sys->cnt_0 -- ;
	if( !Sys->cnt_0 ){
		Sys->auto_load_ok = 1 ;
		Sys->r_no_1 = 11 ;
		Sys->r_no_2 = 0 ;
	}
}

/****************************************************************/
/*			"It could not be made": START tries again			*/
/****************************************************************/
void vms_boot_make_err( void )
{
	font_col_set( FONT_WHITE ) ;
	font_print( 100.0f, 188.0f, 11.91f, "ファイルの作成に失敗しました" ) ;
	font_print( 100.0f, 220.0f, 11.91f, "メモリーカードの接続を確認してください" ) ;
	font_print( 100.0f, 252.0f, 11.91f, "スタートボタンを押すともう一度作成します" ) ;
	demo_insert_disp() ;
	if( ( Psw[0].on & KEY_START ) || ( Psw[1].on & KEY_START ) ) Sys->r_no_2 = 1 ;
}

/****************************************************************/
/****************************************************************/
void vms_boot_load_end( void )
{
	load_msg_disp( 220.0f, 216.0f ) ;
	port_msg_disp( 120, 248 ) ;
	Sys->cnt_0 = 120 ;
	Sys->r_no_2 = 5 ;
}

/****************************************************************/
/****************************************************************/
void vms_boot_load_end2( void )
{
	load_msg_disp( 220.0f, 216.0f ) ;
	port_msg_disp( 120, 248 ) ;
	Sys->cnt_0 = 120 ;
	Sys->r_no_2 = 5 ;
}

/****************************************************************/
/****************************************************************/
void vms_boot_skip( void )
{
	Sys->unk_4f = 0 ;
	Sys->cnt_0 = 120 ;
	Sys->r_no_2 = 5 ;
}
