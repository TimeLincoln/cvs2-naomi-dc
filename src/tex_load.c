/* The loading of files into memory: the players' data, the scenes' models and textures, and the
   textures asked for, sent from the vertical blank. */
#include "system.h"
#include "nl.h"
#include "work.h"
#include "scr.h"
#include "pl_work.h"
#include "select.h"

extern void *memcpy( void *s1, const void *s2, unsigned long n ) ;

#define SCENE_BUFF	RAM_ADRS( 0x0c500000 )	/* where most scenes' files go from */
#define FACE_L_ADRS	RAM_ADRS( 0x0c730000 )	/* the big faces' file */
#ifdef CVS2_REV2
#define FACE_S_ADRS	RAM_ADRS( 0x0c816000 )	/* the small faces' file */
#define SCENE22_ADRS0	RAM_ADRS( 0x0c610000 )	/* scene 22's two files, when they go elsewhere */
#define SCENE22_ADRS1	RAM_ADRS( 0x0c600000 )
#else
#define FACE_S_ADRS	RAM_ADRS( 0x0c7dd000 )
#define SCENE22_ADRS0	RAM_ADRS( 0x0c5b0000 )
#define SCENE22_ADRS1	RAM_ADRS( 0x0c5a0000 )
#endif
#ifdef TARGET_DC
#define FILE_SCENE34	0x1a6	/* the first of scene 34's files */
#else
#define FILE_SCENE34	0xe0
#endif
#define DATA_ADRS( top, n )	( ( Uint8 * )( top ) + ( top )[n] )	/* part n of a table of offsets */

static void scene4_load( const Sint32 *ofs ) ;
static void scene5_load( const Sint32 *ofs ) ;
static void scene6_load( const Sint32 *ofs ) ;
static void scene1_load( const Sint32 *ofs ) ;
static void scene7_load( void ) ;
static void scene8_load( const Sint32 *ofs ) ;
static void scene9_load( void ) ;
static void scene21_load( void ) ;
static void scene23_load( const Sint32 *ofs ) ;
static void scene32_load( const Sint32 *ofs ) ;
static void scene33_load( const Sint32 *ofs ) ;
#ifdef TARGET_DC
static void scene45_load( const Sint32 *ofs ) ;
static void scene49_load( const Sint32 *ofs ) ;
#endif
#ifdef TARGET_DC
extern int surv_fallen( PLAYER_WORK *pl, int slot ) ;
static void face_grey( void *adrs, Uint32 size ) ;
#endif
static void scene_obj_load( Sint32 tex, const Sint32 *ofs, SCENE_HEAD **head ) ;
static void scene_obj_set( Sint32 tex, const Sint32 *ofs, SCENE_HEAD **head ) ;
static void scene_spr_load( Sint32 tex, const Sint32 *ofs ) ;
static void scene_spr_set( Sint32 tex, NLthd *thd ) ;
static void pic_unpack( void *adrs, int no, int part, Uint32 size ) ;
static void face_l_unpack( void *adrs, int no ) ;
static void face_s_unpack( void *adrs, int no ) ;
static void face_s_send( int side ) ;
static void face_l_send( int side ) ;
static void team_tex_send( void ) ;
static void stage_tex_send( void ) ;


/****************************************************************/
/*			File no at adrs, a table of textures whose places	*/
/*			are from its start, ended by one below 1			*/
/****************************************************************/
Uint32 file_load_reloc( Sint32 no, void *adrs )
{
	NLthd *thd = adrs ;
	Uint32 size ;
	int i ;

	size = file_load( no, adrs, 1 ) ;
	for( i = 0 ; ( Sint32 )thd[i].address > 0 ; i ++ ){
		thd[i].address = ( Uint8 * )thd[i].address + ( Sint32 )adrs ;
	}
	return size ;
}

/****************************************************************/
/*			File no at adrs, as it is; never called				*/
/****************************************************************/
void file_load_raw( Sint32 no, void *adrs )
{
	Uint32 size ;

	size = file_load( no, adrs, 1 ) ;	/* its size, never read */
}

/****************************************************************/
/*			Move a model file's pointers from where it was		*/
/*			built to where it was loaded, with its textures'	*/
/*			data at adrs										*/
/****************************************************************/
void obj_file_reloc( void *data, Uint8 *adrs )
{
	Sint32 *p = data ;
	SCENE_HEAD *of ;
	Sint32 ofs ;
	NLthd *thd ;
	Sint32 *tbl ;
	int i ;

	ofs = p[0] - ( Sint32 )data - 16 ;	/* the file was built to sit at p[0] - 16 */
	p[0] -= ofs ;
	p[2] -= ofs ;
	of = data ;
	tbl = ( Sint32 * )p[0] ;
	for( i = 0 ; i < of->cnt ; i ++ ) tbl[i] -= ofs ;
	thd = of->thd ;
	ofs = ( Sint32 )thd->address - ( Sint32 )adrs ;
	while( thd->width ){
		thd->address = ( Uint8 * )thd->address - ofs ;
		thd ++ ;
	}
}

/****************************************************************/
/*			Set up a fighter's data: the parts of its file,		*/
/*			its palettes, and its unpacked character data		*/
/****************************************************************/
void pl_data_set( PLAYER_WORK *pl )
{
	Sint32 *dat = pl->ram_adrs ;
	int no = pl->load_pl_type ;
	PL_ADRS *pa = pl->table_bin ;
#ifdef TARGET_DC
	Uint8 *chr ;
#else
	Sint32 *chr ;
	Sint16 *src ;
#endif
	Sint32 *tbl ;
	Uint32 *a, *b ;
	int i, n ;

#ifdef CVS2_REV2
	net_patch_overlay_tbl( dat, no ) ;
#ifdef TARGET_DC
	net_patch_overlay_tbl( dat, no ) ;
#endif
#endif
	pa->bin_bin = DATA_ADRS( dat, 0 ) ;
	pa->bin_trs = DATA_ADRS( dat, 1 ) ;
	pa->bin_plt = DATA_ADRS( dat, 2 ) ;
	pa->bin_eff = NULL ;
	pa->bin_snd = DATA_ADRS( dat, 3 ) ;
	if( pl->pl_color > 7 ){
		cpsprpltset( pa->bin_plt, pl->obj_color, 6 ) ;
		cpsprpltset( Sys->edit_pal, pl->obj_color, 1 ) ;
	} else {
		cpsprpltset( pa->bin_plt + pl->pl_color * 192, pl->obj_color, 6 ) ;
	}
#ifdef TARGET_DC
	/* the character data is read whole, 0x180000 bytes for each side */
	chr = ( Uint8 * )pl->ram_adrs ;	/* its bank's */
	pa->bin_tbl = chr + 0x150000 ;
	pa->bin_hit = chr + 0x15a000 ;
	tbl = ( Sint32 * )( chr + 0x167000 ) ;
#else
	/* the character data is unpacked 0x150000 bytes on */
	src = ( Sint16 * )DATA_ADRS( ( Sint32 * )CHAR_LZ_ADRS, no ) ;
	lz_unpack16( src, ( Uint16 * )( chr = dat + 0x150000 / 4 ) ) ;
	pa->bin_tbl = DATA_ADRS( chr, 0 ) ;
	pa->bin_hit = DATA_ADRS( chr, 1 ) ;
	tbl = ( Sint32 * )DATA_ADRS( chr, 2 ) ;
#endif
	pa->bin_tem = ( Uint8 * )tbl ;
	pa->bin_emt = DATA_ADRS( tbl, 0 ) ;
	pa->bin_ema = DATA_ADRS( tbl, 1 ) ;
	pa->bin_emy = DATA_ADRS( tbl, 2 ) ;
	pa->bin_eme = DATA_ADRS( tbl, 3 ) ;
	pa->bin_emr = DATA_ADRS( tbl, 4 ) ;
	pa->bin_eml = DATA_ADRS( tbl, 5 ) ;
	pa->bin_em0 = DATA_ADRS( tbl, 6 ) ;
	pa->bin_em1 = DATA_ADRS( tbl, 7 ) ;
#ifdef TARGET_DC
	if( Sys->cs_mode_flag == HOME_SURVIVAL && !surv_team && ( Sys->cs_player_flag & pl->pl_flag ) && player_work[pl->pl_id].surv_win_cnt ) return ;
#endif
	a = ( Uint32 * )pa->bin_bin ;
	b = ( Uint32 * )pa->bin_trs ;
	n = a[0] >> 2 ;
	for( i = 0 ; i < n ; i ++ ) a[i] += ( Uint32 )a ;
	n = b[0] >> 2 ;
	for( i = 0 ; i < n ; i ++ ) b[i] += ( Uint32 )b ;
	i = pl->table_bin - pl_table_bin ;
	char_data[i].data = pl->ram_adrs ;
	char_data[i].part = ( Uint8 ** )pl->table_bin->bin_bin ;
	char_data[i].spr = ( Sint16 ** )pl->table_bin->bin_trs ;
	char_data[i].cache = char_cache + i * 0x300 ;
	if( i >= 2 ){	/* these banks' strip textures, out of the way of the rest */
		n = char_tex_top ;
		char_tex_top = 0xe00 + ( i - 2 ) * 48 ;
		char_init( &char_data[i] ) ;
		char_tex_top = n ;
	}
	char_data_set( &char_data[i], ( Uint8 ** )a, ( Sint16 ** )b ) ;
}

/****************************************************************/
/*			The files of scene no, read now						*/
/****************************************************************/
void scene_file_load( int no )
{
	const Sint16 *file ;
	const Sint32 *ofs ;

#ifdef TARGET_DC
	file = &scene_file_tbl[no * 2] ;
#else
	if( !Sys->country_flag ) file = &scene_file_jpn[no * 2] ;
	else file = &scene_file_etc[no * 2] ;
#endif
	ofs = &scene_ofs_tbl[no * 2] ;
	switch( no ){
	case 0 :
#ifdef TARGET_DC
		file_load( scene0_file_tbl[stage_type * 2], ( void * )RAM_ADRS( 0x0ca00000 ), 1 ) ;
		file_load( scene0_file_tbl[( int )( stage_type * 2 + 1 )], ( void * )RAM_ADRS( 0x0cae0000 ), 1 ) ;
#else
		if( !Sys->country_flag ){
			file_load( scene0_file_jpn[stage_type * 2], ( void * )RAM_ADRS( 0x0ca00000 ), 1 ) ;
			file_load( scene0_file_jpn[( int )( stage_type * 2 + 1 )], ( void * )RAM_ADRS( 0x0cae0000 ), 1 ) ;
		}
		else {
			file_load( scene0_file_etc[stage_type * 2], ( void * )RAM_ADRS( 0x0ca00000 ), 1 ) ;
			file_load( scene0_file_etc[( int )( stage_type * 2 + 1 )], ( void * )RAM_ADRS( 0x0cae0000 ), 1 ) ;
		}
#endif
		break ;
	case 3 :
		file_load( file[0], ( void * )( SCENE_BUFF + ofs[0] ), 1 ) ;
		file_load( file[1], ( void * )( SCENE_BUFF + ofs[1] ), 1 ) ;
		file_load( FILE_DM00FAC, ( void * )FACE_L_ADRS, 1 ) ;
		break ;
	case 4 :
		file_load( file[0], ( void * )( SCENE_BUFF + ofs[0] ), 1 ) ;
		file_load( file[1], ( void * )( SCENE_BUFF + ofs[1] ), 1 ) ;
		file_load( FILE_DM01FAC, ( void * )FACE_S_ADRS, 1 ) ;
		break ;
	case 7 :
	case 9 :
	case 21 :
		break ;
	case 34 :
		file_load( FILE_SCENE34 + 0, ( void * )RAM_ADRS( 0x0c71f000 ), 1 ) ;
		file_load( FILE_SCENE34 + 1, ( void * )RAM_ADRS( 0x0c700000 ), 1 ) ;
		file_load( FILE_SCENE34 + 2, ( void * )RAM_ADRS( 0x0c797000 ), 1 ) ;
		file_load( FILE_SCENE34 + 3, ( void * )RAM_ADRS( 0x0c735000 ), 1 ) ;
		file_load( FILE_SCENE34 + 4, ( void * )RAM_ADRS( 0x0c7f2000 ), 1 ) ;
		file_load( FILE_SCENE34 + 5, ( void * )RAM_ADRS( 0x0c7ae000 ), 1 ) ;
		file_load( FILE_SCENE34 + 6, ( void * )RAM_ADRS( 0x0c87d000 ), 1 ) ;
		file_load( FILE_SCENE34 + 7, ( void * )RAM_ADRS( 0x0c80d000 ), 1 ) ;
		file_load( FILE_SCENE34 + 8, ( void * )RAM_ADRS( 0x0c8e2000 ), 1 ) ;
		file_load( FILE_SCENE34 + 9, ( void * )RAM_ADRS( 0x0c896000 ), 1 ) ;
		file_load( FILE_SCENE34 + 10, ( void * )RAM_ADRS( 0x0cc4c000 ), 1 ) ;
		file_load( FILE_SCENE34 + 11, ( void * )RAM_ADRS( 0x0cbf8000 ), 1 ) ;
		break ;
#ifdef TARGET_DC
	case 1 :
		if( Sys->monitor_type != 0 ){	/* on a television, not a VGA box */
			file_load( FILE_DM40POL, ( void * )( SCENE_BUFF + ofs[0] ), 1 ) ;
			file_load( FILE_DM04TEX, ( void * )( SCENE_BUFF + ofs[1] ), 1 ) ;
		}
		else {
			file_load( file[0], ( void * )( SCENE_BUFF + ofs[0] ), 1 ) ;
			file_load( file[1], ( void * )( SCENE_BUFF + ofs[1] ), 1 ) ;
		}
		break ;
	case 8 :
		file_load( file[0], ( void * )( SCENE_BUFF + ofs[0] ), 1 ) ;
		file_load( file[1], ( void * )( SCENE_BUFF + ofs[1] ), 1 ) ;
		break ;
#elif defined( TARGET_US )
	case 1 :
	case 8 :
		file_load( file[0], ( void * )( SCENE_BUFF + ofs[0] ), 1 ) ;
		file_load( file[1], ( void * )( SCENE_BUFF + ofs[1] ), 1 ) ;
		break ;
#else
	case 1 :
	case 8 :
		if( Sys->back_load_flag ){
			file_load( file[0], ( void * )RAM_ADRS( 0x0c57a000 ), 1 ) ;
			file_load( file[1], ( void * )SCENE_BUFF, 1 ) ;
		}
		else {
			file_load( file[0], ( void * )( SCENE_BUFF + ofs[0] ), 1 ) ;
			file_load( file[1], ( void * )( SCENE_BUFF + ofs[1] ), 1 ) ;
		}
		break ;
#endif
	case 22 :
		if( Sys->back_load_flag ){
			file_load( file[0], ( void * )SCENE22_ADRS0, 1 ) ;
			file_load( file[1], ( void * )SCENE22_ADRS1, 1 ) ;
		}
		else {
			file_load( file[0], ( void * )( SCENE_BUFF + ofs[0] ), 1 ) ;
			file_load( file[1], ( void * )( SCENE_BUFF + ofs[1] ), 1 ) ;
		}
		break ;
	case 2 :
	case 5 :
	case 6 :
	case 10 :
	case 11 :
	case 12 :
	case 13 :
	case 14 :
	case 15 :
	case 16 :
	case 17 :
	case 18 :
	case 19 :
	case 20 :
	case 23 :
	case 24 :
	case 25 :
	case 26 :
	case 27 :
	case 28 :
	case 29 :
	case 30 :
	case 31 :
	case 32 :
	case 33 :
		file_load( file[0], ( void * )( SCENE_BUFF + ofs[0] ), 1 ) ;
		file_load( file[1], ( void * )( SCENE_BUFF + ofs[1] ), 1 ) ;
		break ;
	case 35 :
		file_load( file[0], ( void * )( SCENE_BUFF + ofs[0] ), 1 ) ;
		break ;
#ifdef TARGET_DC
	case 36 :
	case 37 :
	case 38 :
	case 39 :
	case 40 :
	case 41 :
	case 42 :
	case 43 :
	case 44 :
	case 46 :
	case 47 :
	case 48 :
	case 49 :
	case 50 :
	case 51 :
	case 52 :
	case 56 :
	case 57 :
	case 58 :
	case 59 :
	case 60 :
	case 61 :
	case 62 :
		file_load( file[0], ( void * )( SCENE_BUFF + ofs[0] ), 1 ) ;
		file_load( file[1], ( void * )( SCENE_BUFF + ofs[1] ), 1 ) ;
		break ;
	case 45 :
		file_load( file[0], ( void * )( SCENE_BUFF + ofs[0] ), 1 ) ;
		file_load( file[1], ( void * )( SCENE_BUFF + ofs[1] ), 1 ) ;
		stage_file_load() ;
		break ;
	case 63 :
	case 64 :
	case 65 :
	case 66 :
	case 67 :
		file_load( file[0], ( void * )( SCENE_BUFF + ofs[0] ), 1 ) ;
		break ;
#endif
	default :
		for( ;; ) ;	/* no such scene */
	}
}

/****************************************************************/
/*			The files of scene no, queued						*/
/****************************************************************/
void scene_file_req( int no )
{
	const Sint16 *file ;
	const Sint32 *ofs ;

#ifdef TARGET_DC
	file = &scene_file_tbl[no * 2] ;
#else
	if( !Sys->country_flag ) file = &scene_file_jpn[no * 2] ;
	else file = &scene_file_etc[no * 2] ;
#endif
	ofs = &scene_ofs_tbl[no * 2] ;
	switch( no ){
	case 0 :
#ifdef TARGET_DC
		LoadBinReq( scene0_file_tbl[stage_type * 2], ( void * )RAM_ADRS( 0x0ca00000 ) ) ;
		LoadBinReq( scene0_file_tbl[( int )( stage_type * 2 + 1 )], ( void * )RAM_ADRS( 0x0cae0000 ) ) ;
#else
		if( !Sys->country_flag ){
			LoadBinReq( scene0_file_jpn[stage_type * 2], ( void * )RAM_ADRS( 0x0ca00000 ) ) ;
			LoadBinReq( scene0_file_jpn[( int )( stage_type * 2 + 1 )], ( void * )RAM_ADRS( 0x0cae0000 ) ) ;
		}
		else {
			LoadBinReq( scene0_file_etc[stage_type * 2], ( void * )RAM_ADRS( 0x0ca00000 ) ) ;
			LoadBinReq( scene0_file_etc[( int )( stage_type * 2 + 1 )], ( void * )RAM_ADRS( 0x0cae0000 ) ) ;
		}
#endif
		break ;
	case 3 :
		LoadBinReq( file[0], ( void * )( SCENE_BUFF + ofs[0] ) ) ;
		LoadBinReq( file[1], ( void * )( SCENE_BUFF + ofs[1] ) ) ;
		LoadBinReq( FILE_DM00FAC, ( void * )FACE_L_ADRS ) ;
		break ;
	case 4 :
		LoadBinReq( file[0], ( void * )( SCENE_BUFF + ofs[0] ) ) ;
		LoadBinReq( file[1], ( void * )( SCENE_BUFF + ofs[1] ) ) ;
		LoadBinReq( FILE_DM01FAC, ( void * )FACE_S_ADRS ) ;
		break ;
	case 7 :
	case 9 :
	case 21 :
		break ;
	case 34 :
		LoadBinReq( FILE_SCENE34 + 0, ( void * )RAM_ADRS( 0x0c71f000 ) ) ;
		LoadBinReq( FILE_SCENE34 + 1, ( void * )RAM_ADRS( 0x0c700000 ) ) ;
		LoadBinReq( FILE_SCENE34 + 2, ( void * )RAM_ADRS( 0x0c797000 ) ) ;
		LoadBinReq( FILE_SCENE34 + 3, ( void * )RAM_ADRS( 0x0c735000 ) ) ;
		LoadBinReq( FILE_SCENE34 + 4, ( void * )RAM_ADRS( 0x0c7f2000 ) ) ;
		LoadBinReq( FILE_SCENE34 + 5, ( void * )RAM_ADRS( 0x0c7ae000 ) ) ;
		LoadBinReq( FILE_SCENE34 + 6, ( void * )RAM_ADRS( 0x0c87d000 ) ) ;
		LoadBinReq( FILE_SCENE34 + 7, ( void * )RAM_ADRS( 0x0c80d000 ) ) ;
		LoadBinReq( FILE_SCENE34 + 8, ( void * )RAM_ADRS( 0x0c8e2000 ) ) ;
		LoadBinReq( FILE_SCENE34 + 9, ( void * )RAM_ADRS( 0x0c896000 ) ) ;
		break ;
#ifdef TARGET_DC
	case 1 :
		if( Sys->monitor_type != 0 ){	/* on a television, not a VGA box */
			LoadBinReq( FILE_DM40POL, ( void * )( SCENE_BUFF + ofs[0] ) ) ;
			LoadBinReq( FILE_DM04TEX, ( void * )( SCENE_BUFF + ofs[1] ) ) ;
		}
		else {
			LoadBinReq( file[0], ( void * )( SCENE_BUFF + ofs[0] ) ) ;
			LoadBinReq( file[1], ( void * )( SCENE_BUFF + ofs[1] ) ) ;
		}
		break ;
	case 8 :
		LoadBinReq( file[0], ( void * )RAM_ADRS( 0x0c5da000 ) ) ;
		LoadBinReq( file[1], ( void * )RAM_ADRS( 0x0c560000 ) ) ;
		break ;
	case 22 :
		LoadBinReq( file[0], ( void * )SCENE22_ADRS0 ) ;
		LoadBinReq( file[1], ( void * )SCENE22_ADRS1 ) ;
		break ;
#elif defined( TARGET_US )
	case 1 :
	case 8 :
		LoadBinReq( file[0], ( void * )RAM_ADRS( 0x0c5da000 ) ) ;
		LoadBinReq( file[1], ( void * )RAM_ADRS( 0x0c560000 ) ) ;
		break ;
	case 22 :
		LoadBinReq( file[0], ( void * )SCENE22_ADRS0 ) ;
		LoadBinReq( file[1], ( void * )SCENE22_ADRS1 ) ;
		break ;
#else
	case 1 :
	case 8 :
		if( Sys->back_load_flag ){
			LoadBinReq( file[0], ( void * )RAM_ADRS( 0x0c57a000 ) ) ;
			LoadBinReq( file[1], ( void * )SCENE_BUFF ) ;
		}
		else {
			LoadBinReq( file[0], ( void * )( SCENE_BUFF + ofs[0] ) ) ;
			LoadBinReq( file[1], ( void * )( SCENE_BUFF + ofs[1] ) ) ;
		}
		break ;
	case 22 :
		if( Sys->back_load_flag ){
			LoadBinReq( file[0], ( void * )SCENE22_ADRS0 ) ;
			LoadBinReq( file[1], ( void * )SCENE22_ADRS1 ) ;
		}
		else {
			LoadBinReq( file[0], ( void * )( SCENE_BUFF + ofs[0] ) ) ;
			LoadBinReq( file[1], ( void * )( SCENE_BUFF + ofs[1] ) ) ;
		}
		break ;
#endif
	case 2 :
	case 5 :
	case 6 :
	case 10 :
	case 11 :
	case 12 :
	case 13 :
	case 14 :
	case 15 :
	case 16 :
	case 17 :
	case 18 :
	case 19 :
	case 20 :
	case 23 :
	case 24 :
	case 25 :
	case 26 :
	case 27 :
	case 28 :
	case 29 :
	case 30 :
	case 31 :
	case 32 :
	case 33 :
		LoadBinReq( file[0], ( void * )( SCENE_BUFF + ofs[0] ) ) ;
		LoadBinReq( file[1], ( void * )( SCENE_BUFF + ofs[1] ) ) ;
		break ;
	case 35 :
		LoadBinReq( file[0], ( void * )( SCENE_BUFF + ofs[0] ) ) ;
		break ;
#ifdef TARGET_DC
	case 36 :
	case 37 :
	case 38 :
	case 39 :
	case 40 :
	case 41 :
	case 42 :
	case 43 :
	case 44 :
	case 46 :
	case 47 :
	case 48 :
	case 49 :
	case 50 :
	case 51 :
	case 52 :
	case 56 :
	case 57 :
	case 58 :
	case 59 :
	case 60 :
	case 61 :
	case 62 :
		LoadBinReq( file[0], ( void * )( SCENE_BUFF + ofs[0] ) ) ;
		LoadBinReq( file[1], ( void * )( SCENE_BUFF + ofs[1] ) ) ;
		break ;
	case 45 :	/* read at once, with the stage's file */
		file_load( file[0], ( void * )( SCENE_BUFF + ofs[0] ), 1 ) ;
		file_load( file[1], ( void * )( SCENE_BUFF + ofs[1] ), 1 ) ;
		stage_file_load() ;
		break ;
	case 63 :
	case 64 :
	case 65 :
	case 66 :
	case 67 :
		LoadBinReq( file[0], ( void * )( SCENE_BUFF + ofs[0] ) ) ;
		break ;
#endif
	default :
		for( ;; ) ;	/* no such scene */
	}
}

/****************************************************************/
/*			Scene no's models and textures, from its files		*/
/****************************************************************/
void scene_load( int no )
{
	const Sint32 *ofs ;

	ofs = &scene_ofs_tbl[no * 2] ;
	switch( no ){
	case 0 :
		scene_obj_load( 0x810, ofs, &stage_head ) ;
		break ;
	case 2 :
		scene_obj_load( 0x850, ofs, &effect_head ) ;
		break ;
	case 1 :
		scene1_load( ofs ) ;
		break ;
	case 4 :
		scene4_load( ofs ) ;
		break ;
	case 5 :
		scene5_load( ofs ) ;
		break ;
	case 6 :
		scene6_load( ofs ) ;
		break ;
	case 7 :
		scene7_load() ;
		break ;
	case 8 :
#ifndef CVS2_REV2
		if( Sys->back_load_flag ) memcpy( ( void * )RAM_ADRS( 0x0c780000 ), ( void * )RAM_ADRS( 0x0c500000 ), 0xa0000 ) ;
#endif
		scene8_load( ofs ) ;
		break ;
	case 9 :
		scene9_load() ;
		break ;
	case 11 :
		scene_obj_load( 0x8b0, ofs, &common_head ) ;
		break ;
	case 21 :
		scene21_load() ;
		break ;
	case 22 :
#ifndef CVS2_REV2
		if( Sys->back_load_flag ) memcpy( ( void * )RAM_ADRS( 0x0c820000 ), ( void * )RAM_ADRS( 0x0c5a0000 ), 0x90000 ) ;
#endif
		scene_obj_load( 0x8f0, ofs, &cont_head ) ;
		break ;
	case 23 :
		scene23_load( ofs ) ;
		break ;
	case 32 :
		scene32_load( ofs ) ;
		break ;
	case 33 :
		scene33_load( ofs ) ;
		break ;
	case 34 :
		break ;
	case 3 : case 10 : case 12 : case 13 : case 14 : case 15 : case 16 : case 17 : case 18 :
	case 19 : case 20 : case 24 : case 25 : case 26 : case 27 : case 28 : case 29 : case 30 :
	case 31 :
		scene_obj_load( 0x890, ofs, &scene_head ) ;
		break ;
	case 35 :
		scene_spr_load( 0x870, ofs ) ;
		break ;
#ifdef TARGET_DC
	case 36 : case 37 : case 38 : case 39 : case 40 : case 41 : case 42 : case 43 : case 44 :
	case 46 : case 47 : case 48 : case 50 : case 51 : case 52 : case 56 : case 57 : case 58 :
	case 59 : case 60 : case 62 :
		scene_obj_load( 0x890, ofs, &scene_head ) ;
		break ;
	case 45 :
		scene45_load( ofs ) ;
		break ;
	case 49 :
		scene49_load( ofs ) ;
		break ;
	case 61 :
		scene_obj_load( 0x8d0, ofs, &join_head ) ;
		break ;
	case 63 : case 64 : case 65 : case 66 : case 67 :
		scene_spr_load( 0x870, ofs ) ;
		break ;
#endif
	default :
		for( ;; ) ;	/* no such scene */
	}
}

/****************************************************************/
/*			Scene 4: its models, and each team's small faces	*/
/****************************************************************/
static void scene4_load( const Sint32 *ofs )
{
	PLAYER_WORK *pl ;
	Uint8 *adrs ;
	int i ;

	cache_inv( ( void * )SCENE_BUFF, 0x200000 ) ;
	lz_unpack16( ( Sint16 * )( SCENE_BUFF + ofs[1] ), ( Uint16 * )SCENE_BUFF ) ;
	cache_purge( ( void * )SCENE_BUFF, 0x200000 ) ;
	adrs = ( Uint8 * )RAM_ADRS( 0x0c588000 ) ;
	pl = &player_work[0] ;
	for( i = 0 ; i < pl->team_cnt ; i ++ ){
		face_s_unpack( adrs, pl->team_pl_type[i] + pl->snk_groove * 48 ) ;
		adrs += 0x8000 ;
	}
	adrs = ( Uint8 * )RAM_ADRS( 0x0c5a0000 ) ;
	pl = &player_work[1] ;
	for( i = 0 ; i < pl->team_cnt ; i ++ ){
		face_s_unpack( adrs, pl->team_pl_type[i] + pl->snk_groove * 48 ) ;
		adrs += 0x8000 ;
	}
	scene_obj_set( 0x890, ofs, &scene_head ) ;
}

/****************************************************************/
/*			Scene 5: its models, and each team's pictures		*/
/****************************************************************/
static void scene5_load( const Sint32 *ofs )
{
	PLAYER_WORK *pl ;
	Uint8 *adrs ;
	int i ;

	cache_inv( ( void * )SCENE_BUFF, 0x200000 ) ;
	lz_unpack16( ( Sint16 * )( SCENE_BUFF + ofs[1] ), ( Uint16 * )SCENE_BUFF ) ;
	cache_purge( ( void * )SCENE_BUFF, 0x200000 ) ;
	adrs = ( Uint8 * )RAM_ADRS( 0x0c560000 ) ;
	pl = &player_work[0] ;
	for( i = 0 ; i < pl->team_cnt ; i ++ ){
		pic_unpack( adrs, pl->team_order[i], 0, 0x8000 ) ;
		adrs += 0x8000 ;
	}
	adrs = ( Uint8 * )RAM_ADRS( 0x0c578000 ) ;
	pl = &player_work[1] ;
	for( i = 0 ; i < pl->team_cnt ; i ++ ){
		pic_unpack( adrs, pl->team_order[i] + 3, 0, 0x8000 ) ;
		adrs += 0x8000 ;
	}
	scene_obj_set( 0x890, ofs, &scene_head ) ;
}

/****************************************************************/
/*			Scene 6: its models, and each team's pictures in	*/
/*			three places, the middle one for a team of one		*/
/****************************************************************/
static void scene6_load( const Sint32 *ofs )
{
	PLAYER_WORK *pl ;
	Uint8 *top ;
	Sint8 side ;

	cache_inv( ( void * )SCENE_BUFF, 0x200000 ) ;
	lz_unpack16( ( Sint16 * )( SCENE_BUFF + ofs[1] ), ( Uint16 * )SCENE_BUFF ) ;
	cache_purge( ( void * )SCENE_BUFF, 0x200000 ) ;
	top = ( Uint8 * )RAM_ADRS( 0x0c660000 ) ;
	for( side = 0 ; side < 2 ; side ++ ){
		pl = &player_work[side] ;
		switch( pl->team_cnt ){
		case 1 :
			pic_unpack( ( top + ( side * 3 + 1 ) * 0x8000 ), pl->team_order[0] + side * 3, 0, 0x8000 ) ;
			break ;
		case 2 :
			pic_unpack( ( top + side * 3 * 0x8000 ), pl->team_order[0] + side * 3, 0, 0x8000 ) ;
			pic_unpack( ( top + ( side * 3 + 2 ) * 0x8000 ), pl->team_order[1] + side * 3, 0, 0x8000 ) ;
			break ;
		case 3 :
			pic_unpack( ( top + side * 3 * 0x8000 ), pl->team_order[0] + side * 3, 0, 0x8000 ) ;
			pic_unpack( ( top + ( side * 3 + 1 ) * 0x8000 ), pl->team_order[1] + side * 3, 0, 0x8000 ) ;
			pic_unpack( ( top + ( side * 3 + 2 ) * 0x8000 ), pl->team_order[2] + side * 3, 0, 0x8000 ) ;
			break ;
		}
#ifdef TARGET_DC
		/* a ratio run's fallen members' pictures, in grey */
		if( surv_team ){
			int k, at ;

			for( k = 0 ; k < pl->team_cnt ; k ++ ){
				at = pl->team_cnt == 1 ? 1 : pl->team_cnt == 2 ? k * 2 : k ;
				if( surv_fallen( pl, pl->team_order[k] ) ) face_grey( top + ( side * 3 + at ) * 0x8000, 0x8000 ) ;
			}
		}
#endif
	}
	scene_obj_set( 0x890, ofs, &scene_head ) ;
}

/****************************************************************/
/*			Scene 1: its models, and each team's pictures		*/
/****************************************************************/
static void scene1_load( const Sint32 *ofs )
{
	PLAYER_WORK *pl ;
	Uint8 *adrs ;
	int i ;

	cache_inv( ( void * )SCENE_BUFF, 0x200000 ) ;
	lz_unpack16( ( Sint16 * )( SCENE_BUFF + ofs[1] ), ( Uint16 * )SCENE_BUFF ) ;
	cache_purge( ( void * )SCENE_BUFF, 0x200000 ) ;
	adrs = ( Uint8 * )RAM_ADRS( 0x0c540000 ) ;
	pl = &player_work[0] ;
	for( i = 0 ; i < pl->team_cnt ; i ++ ){
		pic_unpack( adrs, pl->team_order[i], 2, 0x2000 ) ;
		adrs += 0x2000 ;
	}
	adrs = ( Uint8 * )RAM_ADRS( 0x0c546000 ) ;
	pl = &player_work[1] ;
	for( i = 0 ; i < pl->team_cnt ; i ++ ){
		pic_unpack( adrs, pl->team_order[i] + 3, 2, 0x2000 ) ;
		adrs += 0x2000 ;
	}
	scene_obj_set( 0x890, ofs, &scene_head ) ;
}

/****************************************************************/
/*			Scene 7: models already in memory					*/
/****************************************************************/
static void scene7_load( void )
{
	int i ;

	cache_inv( ( void * )SCENE_BUFF, 0x200000 ) ;
	lz_unpack16( ( Sint16 * )COMMON_TEX_ADRS, ( Uint16 * )SCENE_BUFF ) ;
	cache_purge( ( void * )SCENE_BUFF, 0x200000 ) ;
	obj_file_reloc( ( void * )COMMON_OBJ_ADRS, ( Uint8 * )SCENE_BUFF ) ;
	nlSetCommonTextureOffset( 0x8b0 ) ;
	common_head = ( SCENE_HEAD * )COMMON_OBJ_ADRS ;
	for( i = 0 ; i < common_head->cnt ; i ++ ){
		if( nlObjPutLoadTexture( common_head->obj[i], common_head->thd ) ) while( 1 ) ;
	}
}

/****************************************************************/
/*			Scene 8: its models, and one side's pictures from	*/
/*			the member that fights first						*/
/****************************************************************/
static void scene8_load( const Sint32 *ofs )
{
	PLAYER_WORK *pl ;
	int side ;
	Uint8 *adrs ;
	int i, j ;

	cache_inv( ( void * )SCENE_BUFF, 0x200000 ) ;
	lz_unpack16( ( Sint16 * )( SCENE_BUFF + ofs[1] ), ( Uint16 * )SCENE_BUFF ) ;
	cache_purge( ( void * )SCENE_BUFF, 0x200000 ) ;
	adrs = ( Uint8 * )RAM_ADRS( 0x0c5b0000 ) ;
	side = Sys->win_player & 1 ;
	pl = &player_work[side] ;
	j = pl->team_no ;
	for( i = 0 ; i < pl->team_cnt ; i ++ ){
		pic_unpack( adrs, pl->team_order[j] + side * 3, 1, 0x20000 ) ;
#ifdef TARGET_DC
		if( surv_team && surv_fallen( pl, pl->team_order[j] ) ) face_grey( adrs, 0x20000 ) ;	/* a ratio run's fallen member: grey */
#endif
		adrs += 0x20000 ;
		j ++ ;
		if( j >= pl->team_cnt ) j = 0 ;
	}
	scene_obj_set( 0x890, ofs, &scene_head ) ;
}

/****************************************************************/
/*			Scene 9: models already in memory					*/
/****************************************************************/
static void scene9_load( void )
{
	int i ;

	nlSetCommonTextureOffset( 0x910 ) ;
	fade_head = ( SCENE_HEAD * )FADE_OBJ_ADRS ;
	for( i = 0 ; i < fade_head->cnt ; i ++ ){
		if( nlObjPutLoadTexture( fade_head->obj[i], fade_head->thd ) ) while( 1 ) ;
	}
}

/****************************************************************/
/*			Scene 21: models already in memory					*/
/****************************************************************/
static void scene21_load( void )
{
	int i ;

	nlSetCommonTextureOffset( 0x8d0 ) ;
	join_head = ( SCENE_HEAD * )JOIN_OBJ_ADRS ;
	for( i = 0 ; i < join_head->cnt ; i ++ ){
		if( nlObjPutLoadTexture( join_head->obj[i], join_head->thd ) ) while( 1 ) ;
	}
}

/****************************************************************/
/*			Scene 23: its models, and one side's pictures		*/
/****************************************************************/
static void scene23_load( const Sint32 *ofs )
{
	PLAYER_WORK *pl ;
	int side ;
	Uint8 *adrs ;
	int i ;

	cache_inv( ( void * )SCENE_BUFF, 0x200000 ) ;
	lz_unpack16( ( Sint16 * )( SCENE_BUFF + ofs[1] ), ( Uint16 * )SCENE_BUFF ) ;
	cache_purge( ( void * )SCENE_BUFF, 0x200000 ) ;
	side = Sys->win_player & 1 ;
	pl = &player_work[side] ;
	adrs = ( Uint8 * )RAM_ADRS( 0x0c58a000 ) ;
	for( i = 0 ; i < pl->team_cnt ; i ++ ){
		pic_unpack( adrs, side * 3 + i, 3, 0x20000 ) ;
		adrs += 0x20000 ;
	}
	adrs = ( Uint8 * )RAM_ADRS( 0x0c5ea000 ) ;
	pic_unpack( adrs, side * 3, 0, 0x8000 ) ;
	scene_obj_set( 0x890, ofs, &scene_head ) ;
}

/****************************************************************/
/*			Scene 32: its models, and one side's pictures		*/
/****************************************************************/
static void scene32_load( const Sint32 *ofs )
{
	PLAYER_WORK *pl ;
	int side ;
	Uint8 *adrs ;
	int i ;

	cache_inv( ( void * )SCENE_BUFF, 0x200000 ) ;
	lz_unpack16( ( Sint16 * )( SCENE_BUFF + ofs[1] ), ( Uint16 * )SCENE_BUFF ) ;
	cache_purge( ( void * )SCENE_BUFF, 0x200000 ) ;
	adrs = ( Uint8 * )RAM_ADRS( 0x0c63e000 ) ;
	side = Sys->win_player & 1 ;
	pl = &player_work[side] ;
	for( i = 0 ; i < pl->team_cnt ; i ++ ){
		pic_unpack( adrs, pl->team_order[i] + side * 3, 0, 0x8000 ) ;
		adrs += 0x8000 ;
	}
	scene_obj_set( 0x890, ofs, &scene_head ) ;
}

/****************************************************************/
/*			Scene 33: its models, and the two sides' pictures	*/
/****************************************************************/
static void scene33_load( const Sint32 *ofs )
{
	Uint8 *adrs ;
	int side ;

	cache_inv( ( void * )SCENE_BUFF, 0x200000 ) ;
	lz_unpack16( ( Sint16 * )( SCENE_BUFF + ofs[1] ), ( Uint16 * )SCENE_BUFF ) ;
	cache_purge( ( void * )SCENE_BUFF, 0x200000 ) ;
	adrs = ( Uint8 * )RAM_ADRS( 0x0c508000 ) ;
	side = Sys->entry_flag == 1 ? 0 : 1 ;
	pic_unpack( adrs, side * 3, 2, 0x2000 ) ;
	side = Sys->entry_flag == 1 ? 1 : 0 ;
	pic_unpack( ( void * )RAM_ADRS( 0x0c50a000 ), side * 3, 2, 0x2000 ) ;
	scene_obj_set( 0x890, ofs, &scene_head ) ;
}

#ifdef TARGET_DC
/****************************************************************/
/*			Scene 45: its models, and the stage's pictures		*/
/*			from its file, four of them, by their palettes		*/
/****************************************************************/
static void scene45_load( const Sint32 *ofs )
{
	NLthd thd[2] = { { 256, 256, 0x500, NULL, 0 }, { -1, -1, -1, ( void * )-1, -1 } } ;
	Sint32 pal ;
	Sint32 *top ;
	Sint32 n ;
	int i ;

	scene_obj_load( 0x890, ofs, &scene_head ) ;
	top = ( Sint32 * )RAM_ADRS( 0x0cbac000 ) ;
	lz_unpack16( ( Sint16 * )RAM_ADRS( 0x0ca60000 ), ( Uint16 * )top ) ;
	cpsprpltset( ( Uint8 * )top + top[0], 0, 4 ) ;
	for( i = 0 ; i < 4 ; i ++ ){
		n = top[( i & 1 ) + 1] ;
		if( !n ) n = top[1] ;
		thd[0].address = ( Uint8 * )top + n ;
		pal = i ;
		nlSetCommonTextureOffset( i + 16 ) ;
		nlSpriteLoadTexture( thd, &pal ) ;
	}
}

/****************************************************************/
/*			Scene 49: its picture, by the side, and its models	*/
/****************************************************************/
static void scene49_load( const Sint32 *ofs )
{
	Uint8 *adrs ;
	int side ;

	cache_inv( ( void * )SCENE_BUFF, 0x100000 ) ;
	lz_unpack16( ( Sint16 * )( SCENE_BUFF + ofs[1] ), ( Uint16 * )SCENE_BUFF ) ;
	cache_purge( ( void * )SCENE_BUFF, 0x100000 ) ;
	adrs = ( Uint8 * )RAM_ADRS( 0x0c5a0000 ) ;
	side = Sys->cs_player_flag & 1 ? 1 : 0 ;
	if( Sys->next_ending || !Sys->entry_flag ) side ^= 1 ;
	pic_unpack( adrs, side * 3, 1, 0x20000 ) ;
	scene_obj_set( 0x890, ofs, &scene_head ) ;
}
#endif

/****************************************************************/
/*			A scene's models from its second file, with their	*/
/*			textures from tex on								*/
/****************************************************************/
static void scene_obj_load( Sint32 tex, const Sint32 *ofs, SCENE_HEAD **head )
{
	cache_inv( ( void * )SCENE_BUFF, 0x200000 ) ;
	lz_unpack16( ( Sint16 * )( SCENE_BUFF + ofs[1] ), ( Uint16 * )SCENE_BUFF ) ;
	cache_purge( ( void * )SCENE_BUFF, 0x200000 ) ;
	scene_obj_set( tex, ofs, head ) ;
}

/****************************************************************/
/*			A scene's models set up from its first file, and	*/
/*			their textures loaded								*/
/****************************************************************/
static void scene_obj_set( Sint32 tex, const Sint32 *ofs, SCENE_HEAD **head )
{
	int i ;

	obj_file_reloc( ( void * )( SCENE_BUFF + ofs[0] ), ( Uint8 * )SCENE_BUFF ) ;
	nlSetCommonTextureOffset( tex ) ;
	*head = ( SCENE_HEAD * )( SCENE_BUFF + ofs[0] ) ;
	for( i = 0 ; i < ( *head )->cnt ; i ++ ){
		if( nlObjPutLoadTexture( ( *head )->obj[i], ( *head )->thd ) ) while( 1 ) ;
	}
}

/****************************************************************/
/*			A scene's sprites, from its first file				*/
/****************************************************************/
static void scene_spr_load( Sint32 tex, const Sint32 *ofs )
{
	cache_inv( ( void * )SCENE_BUFF, 0x200000 ) ;
	lz_unpack16( ( Sint16 * )( SCENE_BUFF + ofs[0] ), ( Uint16 * )SCENE_BUFF ) ;
	cache_purge( ( void * )SCENE_BUFF, 0x200000 ) ;
	scene_spr_set( tex, ( NLthd * )SCENE_BUFF ) ;
}

/****************************************************************/
/*			A table of sprite textures moved to where it is,	*/
/*			and loaded from tex on								*/
/****************************************************************/
static void scene_spr_set( Sint32 tex, NLthd *thd )
{
	NLthd *p ;

	for( p = thd ; ( Sint32 )p->address > 0 ; p ++ ){
		p->address = ( Uint8 * )p->address + ( Sint32 )thd ;
	}
	nlSetCommonTextureOffset( tex ) ;
	nlSpriteLoadTexture( thd, NULL ) ;
}

/****************************************************************/
/*			Part of picture file no, unpacked to adrs			*/
/****************************************************************/
static void pic_unpack( void *adrs, int no, int part, Uint32 size )
{
	Sint32 *file = ( Sint32 * )( RAM_ADRS( 0x0cc18000 ) + no * 0x1c000 ) ;
	Sint16 *src = ( Sint16 * )DATA_ADRS( file, part ) ;

	cache_inv( adrs, size ) ;
	lz_unpack16( ( Sint16 * )src, adrs ) ;
	cache_purge( adrs, size ) ;
}

#ifdef TARGET_DC
/****************************************************************/
/*			A picture made grey: its 16-bit texels' colours	*/
/*			become their weighted mean, a little darker. The	*/
/*			texels' format is read from them: the ones with		*/
/*			their top bit set, and the top nibble all ones,		*/
/*			are 4444; those with their top bit set 1555; any	*/
/*			other left as it is								*/
/****************************************************************/
static void face_grey( void *adrs, Uint32 size )
{
	Uint16 *p = ( Uint16 * )adrs ;
	Uint32 n = size / 2, i, top = 0, nib = 0 ;
	int r, g, b, y, fmt ;

	for( i = 0 ; i < n ; i ++ ){
		if( p[i] & 0x8000 ){
			top ++ ;
			if( ( p[i] >> 12 ) == 15 ) nib ++ ;
		}
	}
	if( top < n / 4 ) fmt = 0 ;			/* too few opaque: not these formats */
	else if( nib * 100 >= top * 95 ) fmt = 2 ;	/* 4444 */
	else fmt = 1 ;				/* 1555 */
	if( !fmt ) return ;
	for( i = 0 ; i < n ; i ++ ){
		if( fmt == 1 ){
			if( !( p[i] & 0x8000 ) ) continue ;
			r = p[i] >> 10 & 31 ;
			g = p[i] >> 5 & 31 ;
			b = p[i] & 31 ;
			y = ( r * 30 + g * 59 + b * 11 ) * 7 / 1000 ;
			p[i] = 0x8000 | y << 10 | y << 5 | y ;
		} else {
			if( !( p[i] >> 12 ) ) continue ;
			r = p[i] >> 8 & 15 ;
			g = p[i] >> 4 & 15 ;
			b = p[i] & 15 ;
			y = ( r * 30 + g * 59 + b * 11 ) * 7 / 1000 ;
			p[i] = ( p[i] & 0xf000 ) | y << 8 | y << 4 | y ;
		}
	}
	cache_purge( adrs, size ) ;
}
#endif

/****************************************************************/
/*			Big face no, unpacked to adrs						*/
/****************************************************************/
static void face_l_unpack( void *adrs, int no )
{
	Uint8 *src = ( Uint8 * )FACE_L_ADRS ;

	src += ( ( Sint32 * )src )[no] ;	/* the file starts with its faces' offsets */
	cache_inv( adrs, 0x20000 ) ;
	lz_unpack16( ( Sint16 * )src, adrs ) ;
	cache_purge( adrs, 0x20000 ) ;
}

/****************************************************************/
/*			Small face no, unpacked to adrs						*/
/****************************************************************/
static void face_s_unpack( void *adrs, int no )
{
	Uint8 *src = ( Uint8 * )FACE_S_ADRS ;

	src += ( ( Sint32 * )src )[no] ;	/* the file starts with its faces' offsets */
	cache_inv( adrs, 0x8000 ) ;
	lz_unpack16( ( Sint16 * )src, adrs ) ;
	cache_purge( adrs, 0x8000 ) ;
}

/****************************************************************/
/*			Send the textures asked for in reload_flag			*/
/****************************************************************/
void tex_req_send( void )
{
	nlSetCommonTextureOffset( 0 ) ;
	switch( reload_flag ){
	case 1 :
		face_s_send( 0 ) ;
		break ;
	case 2 :
		face_s_send( 1 ) ;
		break ;
	case 3 :
		face_s_send( 0 ) ;
		reload_flag = 2 ;
		return ;
	case 5 :
		face_l_send( 0 ) ;
		break ;
	case 6 :
		face_l_send( 1 ) ;
		break ;
	case 7 :
		face_l_send( 0 ) ;
		reload_flag = 6 ;
		return ;
	case 8 :
		team_tex_send() ;
		break ;
	case 9 :
		stage_tex_send() ;
		break ;
	case 0 :
	case 4 :
		break ;
	}
	reload_flag = 0 ;
}

/****************************************************************/
/*			A side's small face, as its next texture			*/
/****************************************************************/
static void face_s_send( int side )
{
	PLAYER_WORK *pl = &player_work[side] ;
	int no ;

	no = pl->pl_type + pl->snk_groove * 48 ;
	if( no >= 96 ) return ;
	if( pl->pl_id == 1 ){
		if( pl->pl_type == PL_VEGA ) no = pl->snk_groove + 96 ;
		if( pl->pl_type == PL_SAGAT ) no = pl->snk_groove + 98 ;
		if( pl->pl_type == PL_TERRY ) no = pl->snk_groove + 100 ;
		if( pl->pl_type == PL_RUGAL ) no = pl->snk_groove + 102 ;
		if( pl->pl_type == PL_EAGLE ) no = pl->snk_groove + 104 ;
		if( pl->pl_type == PL_ROLENTO ) no = pl->snk_groove + 106 ;
	}
	if( SelectWork.now_sel_no[side] >= 3 ) return ;
	face_s_unpack( ( void * )SCENE_BUFF, no ) ;
	no = side * 3 + SelectWork.now_sel_no[side] + 5 ;
	nlCommonTextureReloadA( 0x890 + no, ( Uint32 * )SCENE_BUFF ) ;
}

/****************************************************************/
/*			A side's big face									*/
/****************************************************************/
static void face_l_send( int side )
{
	PLAYER_WORK *pl = &player_work[side] ;
	int no = 6 ;

	if( ( Sys->sanka_flag | Sys->entry_flag ) & pl->pl_flag ){
		if( pl->groove <= 5 ) no = pl->groove ;
	}
	face_l_unpack( ( void * )SCENE_BUFF, no ) ;
	no = side + 4 ;
	nlCommonTextureReloadA( 0x890 + no, ( Uint32 * )SCENE_BUFF ) ;
}

/****************************************************************/
/*			The pictures of the teams' members still to fight	*/
/****************************************************************/
static void team_tex_send( void )
{
	PLAYER_WORK *pl ;
	Uint32 *adrs = ( Uint32 * )SCENE_BUFF ;
	int i, n ;

	n = 2 ;
	if( Sys->win_player ){
		pl = &player_work[0] ;
		for( i = pl->team_no ; i < pl->team_cnt ; i ++ ){
			pic_unpack( adrs, pl->team_order[i], 2, 0x2000 ) ;
			nlCommonTextureReloadA( 0x890 + n, adrs ) ;
			n ++ ;
		}
	}
	n = 5 ;
	if( Sys->win_player != 1 ){
		pl = &player_work[1] ;
		for( i = pl->team_no ; i < pl->team_cnt ; i ++ ){
			pic_unpack( adrs, pl->team_order[i] + 3, 2, 0x2000 ) ;
			nlCommonTextureReloadA( 0x890 + n, adrs ) ;
			n ++ ;
		}
	}
}

#if defined( HOST_PORT ) && defined( TARGET_DC )
/****************************************************************/
/*			A tag team's pictures in the fight's top bar,		*/
/*			after a swap or a knockout: the one fighting in the	*/
/*			large place, then those waiting, then the beaten,	*/
/*			in grey. Its own buffer: the scene's data is in		*/
/*			SCENE_BUFF during a fight							*/
/****************************************************************/
/* a 64 by 64 picture's texel at x, y: the texels are twiddled, x's bits in the even places, y's in the odd */
static int face_at( int x, int y )
{
	int n = 0, b ;

	for( b = 0 ; b < 6 ; b ++ ) n |= ( ( x >> b & 1 ) << ( b * 2 ) ) | ( ( y >> b & 1 ) << ( b * 2 + 1 ) ) ;
	return n ;
}

/* a waiting member's picture as a level: its rows from the bottom up of the part that shows, in colour as far as its
   vitality, red as far as its red health's ceiling, the rest grey. Thousandths; red under the vitality is none */
#define FACE_SHOWN	64	/* the whole picture, the bar covering the foot of it: the fill runs the full height */
static void face_level( Uint16 *p, int hp, int red )
{
	int x, y, r, g, b, k, line_hp, line_red ;

	if( hp < 0 ) return ;
	if( red < hp ) red = hp ;
	line_hp = FACE_SHOWN - FACE_SHOWN * hp / 1000 ;
	line_red = FACE_SHOWN - FACE_SHOWN * red / 1000 ;
	for( y = 0 ; y < FACE_SHOWN && y < line_hp ; y ++ ){
		for( x = 0 ; x < 64 ; x ++ ){
			k = face_at( x, y ) ;
			r = p[k] >> 11 ;
			g = p[k] >> 6 & 31 ;
			b = p[k] & 31 ;
			g = ( r * 30 + g * 59 + b * 11 ) * 7 / 1000 ;
			if( y < line_red ) p[k] = g << 11 | g << 6 | g ;
			else p[k] = ( g + 8 > 31 ? 31 : g + 8 ) << 11 | ( g / 3 ) << 6 | g / 3 ;
		}
	}
}

void tag_faces_send( PLAYER_WORK *pl )
{
	static Uint32 buf[0x2000 / 4] __attribute__(( aligned( 32 ) )) ;
	int i, j ;

	nlSetCommonTextureOffset( 0 ) ;
	for( i = 0 ; i < pl->team_cnt && i < 3 ; i ++ ){
		j = ( pl->team_no + i ) % pl->team_cnt ;
		pic_unpack( buf, pl->team_order[j] + pl->pl_id * 3, 2, 0x2000 ) ;
		if( j < pl->team_no ){	/* 565, with no alpha: face_grey's formats don't fit */
			Uint16 *p = ( Uint16 * )buf ;
			int k, y ;

			for( k = 0 ; k < 0x2000 / 2 ; k ++ ){
				y = ( ( p[k] >> 11 ) * 30 + ( p[k] >> 6 & 31 ) * 59 + ( p[k] & 31 ) * 11 ) * 7 / 1000 ;
				p[k] = y << 11 | y << 6 | y ;
			}
		} else if( i > 0 ){
			extern int tag_left_vital( int side, int member ) ;	/* pl_main.c */
			extern int tag_left_red( int side, int member ) ;

			face_level( ( Uint16 * )buf, tag_left_vital( pl->pl_id, pl->team_order[j] ), tag_left_red( pl->pl_id, pl->team_order[j] ) ) ;
		}
		nlCommonTextureReloadA( 0x890 + 2 + pl->pl_id * 3 + i, buf ) ;
	}
}
#endif

/****************************************************************/
/*			The stage's picture									*/
/****************************************************************/
static void stage_tex_send( void )
{
	Uint32 *adrs = ( Uint32 * )SCENE_BUFF ;

	pic_unpack( adrs, Sys->pic_no, 0, 0x8000 ) ;
	nlCommonTextureReloadA( 0x89c, adrs ) ;
}

/*==============================================================*/
/*	End of File.												*/
/*==============================================================*/
/* "tex_load.c" End of File	*/
