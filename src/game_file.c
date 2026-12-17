/* The files of the scenes, the fighters' data, the country's texts and the team members: each read
   to its place in memory, now or asked for. */
#include "player.h"
#include "scr.h"

extern void *memcpy( void *s1, const void *s2, unsigned long n ) ;

/* a file to read, and where */
typedef struct FILE_REQ {
	Sint32	no ;
	Uint8	*adrs ;
} FILE_REQ ;

#ifdef TARGET_DC
/* each character's four data files: its pack, its tables, its hit boxes and its EM data */
static const Uint16 pl_file_tbl[PL_MAX] = {
	0xb0, 0xb4, 0xb8, 0xbc, 0xc0, 0xc4, 0xc8, 0xcc, 0xd0, 0xd4, 0xd8, 0xdc, 0xe0, 0xe4, 0xe8, 0xec,
	0xf0, 0xf4, 0xf8, 0xfc, 0x100, 0x104, 0x108, 0x10c, 0x110, 0x114, 0x118, 0x11c, 0x120, 0x124, 0x128, 0x12c,
	0x130, 0x134, 0x138, 0x13c, 0x140, 0x144, 0x148, 0x14c, 0x150, 0x154, 0x158, 0x15c, 0x160, 0x164, 0x168, 0x16c,
} ;
static const Uint16 pl_tbl_file_tbl[PL_MAX] = {
	0xb1, 0xb5, 0xb9, 0xbd, 0xc1, 0xc5, 0xc9, 0xcd, 0xd1, 0xd5, 0xd9, 0xdd, 0xe1, 0xe5, 0xe9, 0xed,
	0xf1, 0xf5, 0xf9, 0xfd, 0x101, 0x105, 0x109, 0x10d, 0x111, 0x115, 0x119, 0x11d, 0x121, 0x125, 0x129, 0x12d,
	0x131, 0x135, 0x139, 0x13d, 0x141, 0x145, 0x149, 0x14d, 0x151, 0x155, 0x159, 0x15d, 0x161, 0x165, 0x169, 0x16d,
} ;
static const Uint16 pl_hit_file_tbl[PL_MAX] = {
	0xb2, 0xb6, 0xba, 0xbe, 0xc2, 0xc6, 0xca, 0xce, 0xd2, 0xd6, 0xda, 0xde, 0xe2, 0xe6, 0xea, 0xee,
	0xf2, 0xf6, 0xfa, 0xfe, 0x102, 0x106, 0x10a, 0x10e, 0x112, 0x116, 0x11a, 0x11e, 0x122, 0x126, 0x12a, 0x12e,
	0x132, 0x136, 0x13a, 0x13e, 0x142, 0x146, 0x14a, 0x14e, 0x152, 0x156, 0x15a, 0x15e, 0x162, 0x166, 0x16a, 0x16e,
} ;
static const Uint16 em_file_tbl[PL_MAX] = {
	0xb3, 0xb7, 0xbb, 0xbf, 0xc3, 0xc7, 0xcb, 0xcf, 0xd3, 0xd7, 0xdb, 0xdf, 0xe3, 0xe7, 0xeb, 0xef,
	0xf3, 0xf7, 0xfb, 0xff, 0x103, 0x107, 0x10b, 0x10f, 0x113, 0x117, 0x11b, 0x11f, 0x123, 0x127, 0x12b, 0x12f,
	0x133, 0x137, 0x13b, 0x13f, 0x143, 0x147, 0x14b, 0x14f, 0x153, 0x157, 0x15b, 0x15f, 0x163, 0x167, 0x16b, 0x16f,
} ;

#else
/* each character's data file */
static const Uint16 pl_file_tbl[PL_MAX] = {
	0x7b, 0x7c, 0x7d, 0x7e, 0x7f, 0x80, 0x81, 0x82, 0x83, 0x84, 0x85, 0x86, 0x87, 0x88, 0x89, 0x8a,
	0x8b, 0x8c, 0x8d, 0x8e, 0x8f, 0x90, 0x91, 0x92, 0x93, 0x94, 0x95, 0x96, 0x97, 0x98, 0x99, 0x9a,
	0x9b, 0x9c, 0x9d, 0x9e, 0x9f, 0xa0, 0xa1, 0xa2, 0xa3, 0xa4, 0xa5, 0xa6, 0xa7, 0xa8, 0xa9, 0xaa,
} ;
#endif



#ifdef TARGET_DC
/* scene 0's two files, by stage_type */
Sint16 scene0_file_tbl[22] = {
	0x170, 0x171, 0x172, 0x173, 0x175, 0x176, 0x178, 0x179,
	0x17a, 0x17b, 0x17d, 0x17e, 0x180, 0x181, 0x182, 0x183,
	0x185, 0x186, 0x187, 0x188, 0x189, 0x18a,
} ;
/* where each scene's two files go, from SCENE_BUFF */
Sint32 scene_ofs_tbl[136] = {
	0x500000, 0x5e0000, 0x572000, 0x6f8000, 0x560000, 0x6ac000,
	0x224000, 0x200000, 0x2f1000, 0x2c0000, 0x4d4000, 0x4ba000,
	0x7c0000, 0x200000, 0x0, 0x0, 0x3da000, 0x360000,
	0x0, 0x0, 0x59b000, 0x572000, 0x59a000, 0x708000,
	0x21f000, 0x200000, 0x297000, 0x235000, 0x2f2000, 0x2ae000,
	0x37d000, 0x30d000, 0x3e2000, 0x396000, 0x74c000, 0x6f8000,
	0x74c000, 0x6f8000, 0x500000, 0x5e0000, 0x500000, 0x5e0000,
	0x0, 0x0, 0x410000, 0x400000, 0x4ba000, 0x400000,
	0x4ba000, 0x400000, 0x4ba000, 0x400000, 0x4ba000, 0x400000,
	0x4ba000, 0x400000, 0x4ba000, 0x400000, 0x4ba000, 0x400000,
	0x4ba000, 0x400000, 0x4ba000, 0x400000, 0x500000, 0x5e0000,
	0x4ba000, 0x400000, 0x500000, 0x5e0000, 0x5ac000, 0x0,
	0x500000, 0x5e0000, 0x500000, 0x5e0000, 0x500000, 0x5e0000,
	0x500000, 0x5e0000, 0x500000, 0x5e0000, 0x500000, 0x5e0000,
	0x500000, 0x5e0000, 0x500000, 0x5e0000, 0x500000, 0x5e0000,
	0x500000, 0x5e0000, 0x500000, 0x5e0000, 0x44e000, 0x400000,
	0x374000, 0x300000, 0x7c0000, 0x5e0000, 0x500000, 0x5e0000,
	0x3c2000, 0x3c0000, 0x500000, 0x5e0000, 0x500000, 0x5e0000,
	0x500000, 0x5e0000, 0x500000, 0x5e0000, 0x268000, 0x200000,
	0x268000, 0x200000, 0x268000, 0x200000, 0x268000, 0x200000,
	0x268000, 0x200000, 0x3b8000, 0x39d000, 0x2d5000, 0x29f000,
	0x5e0000, 0x0, 0x5e0000, 0x0, 0x5f0000, 0x0,
	0x5e0000, 0x0, 0x5e0000, 0x0,
} ;
/* each scene's two files */
Sint16 scene_file_tbl[136] = {
	0x0, 0x0, 0x198, 0x199, 0xb, 0xc, 0x18b, 0x18c, 0x18e, 0x18f, 0x191, 0x192,
	0x194, 0x195, 0x19a, 0x19b, 0x19d, 0x19e, 0x1a0, 0x1a1, 0x1a2, 0x1a3, 0x1a4, 0x1a5,
	0x1a6, 0x1a7, 0x1a8, 0x1a9, 0x1aa, 0x1ab, 0x1ac, 0x1ad, 0x1ae, 0x1af, 0x1b0, 0x1b1,
	0x1b0, 0x1b1, 0x1b2, 0x1b3, 0x1b4, 0x1b5, 0x1b6, 0x1b7, 0x1b8, 0x1b9, 0x1ba, 0x1bb,
	0x1bd, 0x1be, 0x1bf, 0x1c0, 0x1c1, 0x1c2, 0x1c3, 0x1c4, 0x1c5, 0x1c6, 0x1c7, 0x1c8,
	0x1c9, 0x1ca, 0x1cb, 0x1cc, 0x1ce, 0x1cf, 0x1d0, 0x1d1, 0x1a6, 0x1a7, 0x9, 0x0,
	0x1d2, 0x1d3, 0x1d4, 0x1d5, 0x1d6, 0x1d7, 0x1d8, 0x1d9, 0x1da, 0x1db, 0x1dc, 0x1dd,
	0x1de, 0x1df, 0x1e0, 0x1e1, 0x1e2, 0x1e3, 0x1e4, 0x1e5, 0x1e6, 0x1e7, 0x1e9, 0x1ea,
	0x1eb, 0x1ec, 0x1ee, 0x1ef, 0x1f1, 0x1f2, 0x1f3, 0x1f4, 0x1f5, 0x1f6, 0x1e6, 0x1e7,
	0x1e6, 0x1e7, 0x1e6, 0x1e7, 0x1f7, 0x1f8, 0x1f9, 0x1fa, 0x1fb, 0x1fc, 0x1fd, 0x1fe,
	0x1ff, 0x200, 0x201, 0x202, 0x203, 0x204, 0xab, 0x0, 0xac, 0x0, 0xad, 0x0,
	0xae, 0x0, 0xaf, 0x0,
} ;
#else
/* scene 0's two files, by stage_type: in Japan, and elsewhere */
Sint16 scene0_file_jpn[22] = {
	0xab, 0xac, 0xad, 0xae, 0xb0, 0xb1, 0xb3, 0xb4,
	0xb5, 0xb6, 0xb8, 0xb9, 0xbb, 0xbc, 0xbd, 0xbe,
	0xc0, 0xc1, 0xc2, 0xc3, 0xc4, 0xc5,
} ;
Sint16 scene0_file_etc[22] = {
	0xab, 0xac, 0xad, 0xaf, 0xb0, 0xb2, 0xb3, 0xb4,
	0xb5, 0xb7, 0xb8, 0xba, 0xbb, 0xbc, 0xbd, 0xbf,
	0xc0, 0xc1, 0xc2, 0xc3, 0xc4, 0xc5,
} ;
/* where each scene's two files go, from SCENE_BUFF: on the US disc the Dreamcast's places */
#ifdef TARGET_US
Sint32 scene_ofs_tbl[72] = {
	0x500000, 0x5e0000, 0x572000, 0x6f8000, 0x560000, 0x6ac000,
	0x224000, 0x200000, 0x2f1000, 0x2c0000, 0x4d4000, 0x4ba000,
	0x7c0000, 0x200000, 0x0, 0x0, 0x3da000, 0x360000,
	0x0, 0x0, 0x59b000, 0x572000, 0x59a000, 0x708000,
	0x21f000, 0x200000, 0x297000, 0x235000, 0x2f2000, 0x2ae000,
	0x37d000, 0x30d000, 0x3e2000, 0x396000, 0x74c000, 0x6f8000,
	0x74c000, 0x6f8000, 0x500000, 0x5e0000, 0x500000, 0x5e0000,
	0x0, 0x0, 0x410000, 0x400000, 0x4ba000, 0x400000,
	0x4ba000, 0x400000, 0x4ba000, 0x400000, 0x4ba000, 0x400000,
	0x4ba000, 0x400000, 0x4ba000, 0x400000, 0x4ba000, 0x400000,
	0x4ba000, 0x400000, 0x4ba000, 0x400000, 0x500000, 0x5e0000,
	0x4ba000, 0x400000, 0x500000, 0x5e0000, 0x5ac000, 0x0,
} ;
#else
Sint32 scene_ofs_tbl[72] = {
	0x500000, 0x5e0000, 0x572000, 0x6f8000, 0x560000, 0x6ac000,
	0x224000, 0x200000, 0x2b1000, 0x280000, 0x49b000, 0x481000,
	0x7c0000, 0x200000, 0x0, 0x0, 0x2fa000, 0x280000,
	0x0, 0x0, 0x59b000, 0x572000, 0x59a000, 0x708000,
	0x21f000, 0x200000, 0x297000, 0x235000, 0x2f2000, 0x2ae000,
	0x37d000, 0x30d000, 0x3e2000, 0x396000, 0x74c000, 0x6f8000,
	0x74c000, 0x6f8000, 0x500000, 0x5e0000, 0x500000, 0x5e0000,
	0x0, 0x0, 0x330000, 0x320000, 0x560000, 0x6ac000,
	0x500000, 0x5e0000, 0x500000, 0x5e0000, 0x500000, 0x5e0000,
	0x500000, 0x5e0000, 0x500000, 0x5e0000, 0x500000, 0x5e0000,
	0x500000, 0x5e0000, 0x500000, 0x5e0000, 0x500000, 0x5e0000,
	0x572000, 0x6f8000, 0x500000, 0x5e0000, 0x5ac000, 0x0,
} ;
#endif
/* each scene's two files: in Japan, and elsewhere */
Sint16 scene_file_jpn[72] = {
	0x0, 0x0, 0xd2, 0xd3, 0xb, 0xc, 0xc6, 0xc7, 0xc9, 0xca, 0xcc, 0xcd,
	0xcf, 0xd0, 0xd4, 0xd5, 0xd7, 0xd8, 0xda, 0xdb, 0xdc, 0xdd, 0xde, 0xdf,
	0xe0, 0xe1, 0xe2, 0xe3, 0xe4, 0xe5, 0xe6, 0xe7, 0xe8, 0xe9, 0xea, 0xeb,
	0xea, 0xeb, 0xec, 0xed, 0xee, 0xef, 0xf0, 0xf1, 0xf2, 0xf3, 0xf4, 0xf5,
	0xf7, 0xf8, 0xf9, 0xfa, 0xfb, 0xfc, 0xfd, 0xfe, 0xff, 0x100, 0x101, 0x102,
	0x103, 0x104, 0x105, 0x106, 0x108, 0x109, 0x10a, 0x10b, 0xe0, 0xe1, 0x9, 0x0,
} ;
Sint16 scene_file_etc[72] = {
	0x0, 0x0, 0xd2, 0xd3, 0xb, 0xc, 0xc6, 0xc8, 0xc9, 0xcb, 0xcc, 0xce,
	0xcf, 0xd1, 0xd4, 0xd6, 0xd7, 0xd9, 0xda, 0xdb, 0xdc, 0xdd, 0xde, 0xdf,
	0xe0, 0xe1, 0xe2, 0xe3, 0xe4, 0xe5, 0xe6, 0xe7, 0xe8, 0xe9, 0xea, 0xeb,
	0xea, 0xeb, 0xec, 0xed, 0xee, 0xef, 0xf0, 0xf1, 0xf2, 0xf3, 0xf4, 0xf6,
	0xf7, 0xf8, 0xf9, 0xfa, 0xfb, 0xfc, 0xfd, 0xfe, 0xff, 0x100, 0x101, 0x102,
	0x103, 0x104, 0x105, 0x107, 0x108, 0x109, 0x10a, 0x10b, 0xe0, 0xe1, 0xa, 0x0,
} ;
#endif

/****************************************************************/
/*			A scene's files read, and its data set				*/
/****************************************************************/
void scene_file_set( int no )
{
	scene_file_load( no ) ;
	scene_load( no ) ;
}

/*==============================================================*/
/*	The fighter's bank: its side's, or with tag its member's	*/
/*==============================================================*/
int pl_bank( PLAYER_WORK *pl )
{
#if defined( HOST_PORT ) && defined( TARGET_DC )
	if( host_tag && Sys->battle_type != BATTLE_SINGLE && pl->team_no >= 0 && pl->team_no < 3 ){
		int m = pl->team_order[pl->team_no] ;

		if( m > 0 && m < 3 ) return pl->pl_id + 2 * m ;
	}
#endif
	return pl->pl_id ;
}

/* its bank's memory, its PL_ADRS and its first palette line */
void pl_bank_set( PLAYER_WORK *pl )
{
	int b = pl_bank( pl ) ;

	pl->table_bin = &pl_table_bin[b] ;
	pl->obj_color = b < 2 ? b * 8 : 16 + 8 * ( b - 2 ) ;
}

static Uint8 *pl_bank_ram( PLAYER_WORK *pl )
{
#if defined( HOST_PORT ) && defined( TARGET_DC )
	if( pl_bank( pl ) >= 2 ) return host_tag_bank( pl_bank( pl ) - 2 ) ;
#endif
	return ( Uint8 * )RAM_ADRS( 0x0c700000 ) + pl->pl_id * 0x180000 ;
}

#ifdef TARGET_DC
/****************************************************************/
/*			A fighter's four data files read, and its data set	*/
/****************************************************************/
void pl_data_load( PLAYER_WORK *pl )
{
	Uint8 *adrs ;
	int no ;

	pl->ram_adrs = ( Sint32 * )( adrs = pl_bank_ram( pl ) ) ;
	no = pl->load_pl_type ;
	pl->pl_type = no ;
	pl->chain_no = W_PL ;
	pl_bank_set( pl ) ;
	file_load( pl_file_tbl[no], adrs, 1 ) ;
	file_load( pl_tbl_file_tbl[no], adrs + 0x150000, 1 ) ;
	file_load( pl_hit_file_tbl[no], adrs + 0x15a000, 1 ) ;
	file_load( em_file_tbl[no], adrs + 0x167000, 1 ) ;
	pl_data_set( pl ) ;
}

/****************************************************************/
/*			Character no's data files asked for, to the side's	*/
/*			place or, with mode 1, to 0x0c500000				*/
/****************************************************************/
void load_req_player( PLAYER_WORK *pl, int no, int mode )
{
	register Uint8 *adrs ;

	pl->chain_no = W_PL ;
	if( mode == 1 ) adrs = ( Uint8 * )RAM_ADRS( 0x0c500000 ) ;	/* the bank changes in pl_data_copy: the one fallen is still drawn */
	else {
		pl->ram_adrs = ( Sint32 * )( adrs = pl_bank_ram( pl ) ) ;
		pl_bank_set( pl ) ;
	}
	LoadBinReq( pl_file_tbl[no], adrs ) ;
	LoadBinReq( pl_tbl_file_tbl[no], adrs + 0x150000 ) ;
	LoadBinReq( pl_hit_file_tbl[no], adrs + 0x15a000 ) ;
	LoadBinReq( em_file_tbl[no], adrs + 0x167000 ) ;
}

#else
/****************************************************************/
/*			A fighter's data file read, and its data set		*/
/****************************************************************/
void pl_data_load( PLAYER_WORK *pl )
{
	Sint32 *adrs ;
	int no ;

	pl->ram_adrs = adrs = ( Sint32 * )pl_bank_ram( pl ) ;
	no = pl->load_pl_type ;
	pl->pl_type = no ;
	pl->chain_no = W_PL ;
	pl_bank_set( pl ) ;
	file_load( pl_file_tbl[no], adrs, 1 ) ;
	pl_data_set( pl ) ;
}

/****************************************************************/
/*			Character no's data file asked for, to the side's	*/
/*			place or, with mode 1, to 0x0c500000				*/
/****************************************************************/
void load_req_player( PLAYER_WORK *pl, int no, int mode )
{
	Uint8 *adrs ;

	pl->chain_no = W_PL ;
	if( mode == 1 ) adrs = ( Uint8 * )RAM_ADRS( 0x0c500000 ) ;	/* the bank changes in pl_data_copy: the one fallen is still drawn */
	else {
		pl->ram_adrs = ( Sint32 * )( adrs = pl_bank_ram( pl ) ) ;
		pl_bank_set( pl ) ;
	}
	LoadBinReq( pl_file_tbl[no], adrs ) ;
}

#endif
/****************************************************************/
/*			The file load_req_player read to 0x0c500000 moved to	*/
/*			the side's place									*/
/****************************************************************/
void pl_data_copy( PLAYER_WORK *pl )
{
	pl->ram_adrs = ( Sint32 * )pl_bank_ram( pl ) ;
	pl_bank_set( pl ) ;
	memcpy( pl->ram_adrs, ( void * )RAM_ADRS( 0x0c500000 ), 0x180000 ) ;
}

/****************************************************************/
/*			The network's question file read (on the			*/
/*			Dreamcast)											*/
/****************************************************************/
void ask_file_load( void )
{
#ifdef TARGET_DC
	file_load( FILE_ASK, ( void * )RAM_ADRS( 0x0c8e0000 ), 1 ) ;
#endif
}

#ifdef TARGET_DC
/****************************************************************/
/*			The messages' files, 5 and 6: read now or asked for	*/
/****************************************************************/
void country_file_load( void )
{
	file_load( FILE_MESJ_WIN, ( void * )RAM_ADRS( 0x0c800000 ), 1 ) ;
}

/****************************************************************/
void country_file_req( void )
{
#ifdef HOST_PORT
	/* the English patch's win quotes are in two files: the first 25 fighters' in the first, the rest in the
	   second, read for the winner's fighter */
	if( host_english ){
		PLAYER_WORK *w = Sys->stage_clr_flag & 1 ? &player_work[0] : &player_work[1] ;

		LoadBinReq( w->pl_type >= 25 ? FILE_MESE_WIN : FILE_MESJ_WIN, ( void * )RAM_ADRS( 0x0c500000 ) ) ;
		return ;
	}
#endif
	LoadBinReq( FILE_MESJ_WIN, ( void * )RAM_ADRS( 0x0c500000 ) ) ;
}

/****************************************************************/
void country_file2_load( void )
{
	file_load( FILE_MESJ_DM, ( void * )RAM_ADRS( 0x0c9d8000 ), 1 ) ;
}

/****************************************************************/
void country_file2_req( void )
{
	LoadBinReq( FILE_MESJ_DM, ( void * )RAM_ADRS( 0x0c6d8000 ) ) ;
}

/****************************************************************/
/*			The stage's picture read							*/
/****************************************************************/
void stage_file_load( void )
{
	file_load( Sys->pic_no + 123, ( void * )RAM_ADRS( 0x0ca60000 ), 1 ) ;
}

#elif defined( TARGET_US )
/****************************************************************/
/*			Files picked by the country: 5 in Japan, 7			*/
/*			elsewhere, and 6 or 8; read now or asked for, at	*/
/*			the Dreamcast's places								*/
/****************************************************************/
void country_file_load( void )
{
	void *adrs ;

	adrs = ( void * )RAM_ADRS( 0x0c800000 ) ;
	if( !Sys->country_flag ) file_load( FILE_MESJ_WIN, adrs, 1 ) ;
	else file_load( FILE_MESE_WIN, adrs, 1 ) ;
}

/****************************************************************/
void country_file_req( void )
{
	void *adrs ;

	adrs = ( void * )RAM_ADRS( 0x0c500000 ) ;
	if( !Sys->country_flag ) LoadBinReq( FILE_MESJ_WIN, adrs ) ;
	else LoadBinReq( FILE_MESE_WIN, adrs ) ;
}

/****************************************************************/
void country_file2_load( void )
{
	void *adrs ;

	adrs = ( void * )RAM_ADRS( 0x0c9d8000 ) ;
	if( !Sys->country_flag ) file_load( FILE_MESJ_DM, adrs, 1 ) ;
	else file_load( FILE_MESE_DM, adrs, 1 ) ;
}

/****************************************************************/
void country_file2_req( void )
{
	void *adrs ;

	adrs = ( void * )RAM_ADRS( 0x0c6d8000 ) ;
	if( !Sys->country_flag ) LoadBinReq( FILE_MESJ_DM, adrs ) ;
	else LoadBinReq( FILE_MESE_DM, adrs ) ;
}

#else
/****************************************************************/
/*			Files picked by the country: 5 in Japan, 7			*/
/*			elsewhere, and 6 or 8; read now or asked for		*/
/****************************************************************/
void country_file_load( void )
{
	void *adrs ;

	if( Sys->back_load_flag ) adrs = ( void * )RAM_ADRS( 0x0c630000 ) ;
	else adrs = ( void * )RAM_ADRS( 0x0c8b0000 ) ;
	if( Sys->country_flag == 0 ) file_load( FILE_MESJ_WIN, adrs, 1 ) ;
	else file_load( FILE_MESE_WIN, adrs, 1 ) ;
}

/****************************************************************/
void country_file_req( void )
{
	void *adrs ;

	if( Sys->back_load_flag ) adrs = ( void * )RAM_ADRS( 0x0c630000 ) ;
	else adrs = ( void * )RAM_ADRS( 0x0c8b0000 ) ;
	if( Sys->country_flag == 0 ) LoadBinReq( FILE_MESJ_WIN, adrs ) ;
	else LoadBinReq( FILE_MESE_WIN, adrs ) ;
}

/****************************************************************/
void country_file2_load( void )
{
	void *adrs ;

	if( Sys->back_load_flag ) adrs = ( void * )RAM_ADRS( 0x0c630000 ) ;
	else adrs = ( void * )RAM_ADRS( 0x0c8b0000 ) ;
	if( Sys->country_flag == 0 ) file_load( FILE_MESJ_DM, adrs, 1 ) ;
	else file_load( FILE_MESE_DM, adrs, 1 ) ;
}

/****************************************************************/
void country_file2_req( void )
{
	void *adrs ;

	if( Sys->back_load_flag ) adrs = ( void * )RAM_ADRS( 0x0c630000 ) ;
	else adrs = ( void * )RAM_ADRS( 0x0c8b0000 ) ;
	if( Sys->country_flag == 0 ) LoadBinReq( FILE_MESJ_DM, adrs ) ;
	else LoadBinReq( FILE_MESE_DM, adrs ) ;
}

#endif
/****************************************************************/
/*			A member's file, less 15: by its colour, and six	*/
/*			characters have others for the second side			*/
/****************************************************************/
int demo_face_lr_check( int no, int side, int col )
{
	int file = no ;

	if( col > 0 ) file += 48 ;
	if( side ){
		if( col < 0 ){
			if( no == 8 ) file = 48 ;
			if( no == 9 ) file = 49 ;
			if( no == 18 ) file = 50 ;
			if( no == 25 ) file = 51 ;
			if( no == 35 ) file = 52 ;
			if( no == 47 ) file = 53 ;
		}
		else {
			if( no == 8 ) file = col + 96 ;
			if( no == 9 ) file = col + 98 ;
			if( no == 18 ) file = col + 100 ;
			if( no == 25 ) file = col + 102 ;
			if( no == 35 ) file = col + 104 ;
			if( no == 47 ) file = col + 106 ;
		}
	}
	return file ;
}

#ifdef CVS2_REV2
/****************************************************************/
/*			The files of the sides' team members listed, by the	*/
/*			sides' bits, in the order of their numbers			*/
/****************************************************************/
static int sort_player_face( int side, FILE_REQ *req )
{
	PLAYER_WORK *w ;
	FILE_REQ tmp ;
	int i, j, n ;

	n = 0 ;
	if( side & 1 ){
		w = &player_work[0] ;
		for( i = 0 ; i < w->team_cnt ; i ++ ){
			req[n].no = demo_face_lr_check( w->team_pl_type[i], 0, w->snk_groove ) ;
			req[n].adrs = ( Uint8 * )RAM_ADRS( 0x0cc18000 ) + i * 0x1c000 ;
			n ++ ;
		}
	}
	if( side & 2 ){
		w = &player_work[1] ;
		for( i = 0 ; i < w->team_cnt ; i ++ ){
			req[n].no = demo_face_lr_check( w->team_pl_type[i], 1, w->snk_groove ) ;
			req[n].adrs = ( Uint8 * )RAM_ADRS( 0x0cc18000 ) + ( i + 3 ) * 0x1c000 ;
			n ++ ;
		}
	}
	for( i = 0 ; i < n ; i ++ ){
		for( j = i + 1 ; j < n ; j ++ ){
			if( req[i].no > req[j].no ){
				tmp = req[i] ;
				req[i] = req[j] ;
				req[j] = tmp ;
			}
		}
	}
	return n ;
}

/****************************************************************/
/*			The files of the sides' team members read, by the	*/
/*			sides' bits											*/
/****************************************************************/
void load_player_face( int side )
{
	FILE_REQ req[6], *p ;
	int i, n ;

	p = req ;
	n = sort_player_face( side, p ) ;
	for( i = 0 ; i < n ; i ++ ){
		file_load( p->no + 15, p->adrs, 1 ) ;
		p ++ ;
	}
}

/****************************************************************/
/*			The same, asked for									*/
/****************************************************************/
void load_req_player_face( int side )
{
	FILE_REQ req[6], *p ;
	int i, n ;

	p = req ;
	n = sort_player_face( side, p ) ;
	for( i = 0 ; i < n ; i ++ ){
		LoadBinReq( p->no + 15, p->adrs ) ;
		p ++ ;
	}
}

/****************************************************************/
/*			A side's member no's file asked for					*/
/****************************************************************/
void load_req_player_face_once( PLAYER_WORK *pl, int no )
{
	LoadBinReq( demo_face_lr_check( pl->team_pl_type[no], pl->pl_id, pl->snk_groove ) + 15,
		( Uint8 * )RAM_ADRS( 0x0cc18000 ) + ( pl->pl_id * 3 + no ) * 0x1c000 ) ;
}
#else
/****************************************************************/
/*			The files of the sides' team members read, by the	*/
/*			sides' bits, in the order of their numbers			*/
/****************************************************************/
void load_player_face( int side )
{
	FILE_REQ req[6], tmp, *p ;
	PLAYER_WORK *w ;
	int i, j, n ;

	p = req ;
	n = 0 ;
	if( side & 1 ){
		w = &player_work[0] ;
		for( i = 0 ; i < w->team_cnt ; i ++ ){
			p[n].no = demo_face_lr_check( w->team_pl_type[i], 0, w->snk_groove ) ;
			p[n].adrs = ( Uint8 * )RAM_ADRS( 0x0cc18000 ) + i * 0x1c000 ;
			n ++ ;
		}
	}
	if( side & 2 ){
		w = &player_work[1] ;
		for( i = 0 ; i < w->team_cnt ; i ++ ){
			p[n].no = demo_face_lr_check( w->team_pl_type[i], 1, w->snk_groove ) ;
			p[n].adrs = ( Uint8 * )RAM_ADRS( 0x0cc18000 ) + ( i + 3 ) * 0x1c000 ;
			n ++ ;
		}
	}
	for( i = 0 ; i < n ; i ++ ){
		for( j = i + 1 ; j < n ; j ++ ){
			if( p[i].no > p[j].no ){
				tmp = p[i] ;
				p[i] = p[j] ;
				p[j] = tmp ;
			}
		}
	}
	for( i = 0 ; i < n ; i ++ ) file_load( p[i].no + 15, p[i].adrs, 1 ) ;
}
#endif
