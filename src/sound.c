/* The sound requests: the sound driver and its packs, each pack's sounds with their volume and pan,
   the songs streamed from the ROM with their volume and fades, and the packs read for each scene. */
#include "system.h"
#include "work.h"
#include "pl_work.h"
#ifdef TARGET_DC
#include "adx.h"
#endif

/* Shinobi / Kamui */
extern Sint32 nlsndInit( void *driver, Sint32 mode ) ;
extern Sint32 nlsndPackLoad( void *pack, Sint32 port ) ;
extern Sint32 nlsndPackFree( Sint32 port ) ;
extern Sint32 nlsndSystemControl( Uint16 pack, Uint32 command, Sint32 param ) ;
extern Sint32 nlsndControlChange( Uint32 pack, Uint32 midich, Uint32 command, Sint32 param ) ;
extern Sint32 nlsndSeqRequest( Uint32 request ) ;
extern Sint32 nlsndGetPackInfo( Uint32 port, Uint32 command ) ;
#ifdef TARGET_DC
extern Sint32 nlsndStreamInit( Sint16 mono, Sint16 stereo, Sint16 mode ) ;
#else
extern int s3lInit( int mono, int stereo, int quad ) ;
extern int s3lSetStereoPort( int p, Uint32 start, int loop ) ;
extern int s3lSetVolume( int p, int vol ) ;
extern int s3lStartPort( int p ) ;
extern int s3lStopPort( int p ) ;
extern void s3lIntr( void ) ;
extern int nlaCheckWaitROMDMA( void ) ;
#endif

#define SND_ALL_SOUND_OFF	0x0100a0
#define SND_ALL_SE_OFF		0x0300a0
#define SND_STEREO_SW		0x0800a0
#define SND_MONO_SW		0x0900a0
#define SND_PORT_SOUND_OFF	0x1100a0
#define SND_SONG_VOLUME		0x04a0
#define SND_SE_VOLUME		0x10a0
#define SND_MIDICH_VOLUME	0x0007b0
#define SND_MIDICH_PAN		0x000ab0
#define SND_MIDICH_VOLUME2	0x0027b0
#define SND_MIDICH_PAN2		0x002ab0

#define SND_DRIVER_ADRS	( ( void * )RAM_ADRS( 0x0c500000 ) )	/* where the driver is read to */
#define SND_PACK_ADRS	( ( void * )RAM_ADRS( 0x0ce00000 ) )	/* and the packs */
#define SND_PACK_ADRS2	( ( void * )RAM_ADRS( 0x0ce80000 ) )	/* the second player's pack */

#ifdef TARGET_DC
#define SND_INIT_MODE	0	/* nlsndInit's mode */
#define SND_SYS_FILE	0x22c	/* the common pack's file */
#define SND_PL_FILE	0x23e	/* the characters' packs' first file */
#define S3L_SONG	2	/* the stream the songs use */
#else
#define SND_INIT_MODE	0x200
#define SND_SYS_FILE	0x12f
#define SND_PL_FILE	0x141
#define S3L_SONG	3
#endif

/* a part of a song: the stream played, and for how long */
typedef struct SONG_DATA {
	Uint16	stream ;	/* 000: its file, 0 none */
	Uint8	loop ;		/* 002: 1 to loop it */
	Uint8	vol ;		/* 003: its volume */
	Uint32	time ;		/* 004 */
} SONG_DATA ;

/* a pack of sounds */
typedef struct PACK_WORK {
	const SE_DATA	*tbl ;	/* 000: its sounds */
	Sint32	file ;		/* 004: its file */
	Float	spd ;		/* 008: its fade */
	Float	vol ;		/* 00c: its volume */
	Uint8	vol_now ;	/* 010: the volume last set */
	Uint8	vol_max ;	/* 011 */
	Sint8	load ;		/* 012: what loading it returned */
} PACK_WORK ;

#ifdef HOST_PORT
extern void host_log( const char *, ... ) ;
#endif
void sound_dummy( void *adrs ) ;
void sound_unlock( void ) ;
void se_vol_set( int port, Uint8 vol, int pack ) ;
void sdStrVolumeSetN( Uint8 vol ) ;
void stereo_set( int flag ) ;
void snd_work_init( void ) ;
void s3l_init( void ) ;
void s3l_fade_move( void ) ;
void se_fade_move( int pack ) ;
const SE_DATA *se_tbl_get( Uint8 pack, Uint8 port ) ;

/* the volume for each of 128 steps */
static Sint32 vol_tbl[128] = {
	0x00, 0x01, 0x02, 0x04, 0x0a, 0x0f, 0x14, 0x19, 0x1d, 0x21, 0x25, 0x28, 0x2b, 0x2e, 0x30, 0x32,
	0x34, 0x36, 0x38, 0x3a, 0x3c, 0x3e, 0x40, 0x42, 0x44, 0x45, 0x46, 0x48, 0x49, 0x4a, 0x4b, 0x4c,
	0x4d, 0x4e, 0x4f, 0x50, 0x51, 0x52, 0x53, 0x54, 0x55, 0x56, 0x57, 0x58, 0x59, 0x5a, 0x5b, 0x5c,
	0x5d, 0x5e, 0x5f, 0x5f, 0x60, 0x60, 0x61, 0x61, 0x62, 0x62, 0x63, 0x63, 0x64, 0x64, 0x65, 0x65,
	0x66, 0x66, 0x67, 0x67, 0x68, 0x68, 0x69, 0x69, 0x6a, 0x6a, 0x6b, 0x6b, 0x6c, 0x6c, 0x6d, 0x6d,
	0x6e, 0x6e, 0x6f, 0x6f, 0x70, 0x70, 0x71, 0x71, 0x72, 0x72, 0x73, 0x73, 0x74, 0x74, 0x75, 0x75,
	0x76, 0x76, 0x76, 0x77, 0x77, 0x77, 0x78, 0x78, 0x78, 0x79, 0x79, 0x79, 0x7a, 0x7a, 0x7a, 0x7b,
	0x7b, 0x7b, 0x7c, 0x7c, 0x7c, 0x7d, 0x7d, 0x7d, 0x7e, 0x7e, 0x7e, 0x7e, 0x7f, 0x7f, 0x7f, 0x7f
} ;

/* the pan for each of 16 places across the screen */
#ifdef TARGET_DC
static Sint32 pan_tbl[16] = { -16, -11, -8, -6, -4, -3, -2, -1, 1, 2, 3, 4, 6, 8, 11, 16 } ;
#else
static Sint32 pan_tbl[16] = { -64, -32, -15, -10, -8, -6, -4, -1, 1, 4, 6, 8, 10, 15, 32, 63 } ;
#endif

#ifdef TARGET_DC
/* the stream's volume for each of 128 steps, in tenths of a decibel */
static Sint32 adx_vol_tbl[128] = {
	-999, -491, -470, -450, -445, -422, -410, -400, -395, -390, -385, -380, -375, -370, -360, -355,
	-350, -346, -342, -338, -334, -330, -326, -322, -318, -315, -312, -309, -306, -303, -300, -297,
	-294, -291, -288, -285, -282, -279, -276, -273, -270, -267, -264, -261, -258, -255, -252, -249,
	-246, -242, -238, -234, -230, -226, -222, -218, -214, -210, -206, -202, -198, -194, -190, -186,
	-182, -178, -174, -170, -166, -162, -158, -154, -150, -147, -144, -141, -138, -135, -132, -129,
	-126, -123, -120, -117, -114, -111, -108, -105, -102, -109, -106, -103, -100, -97, -94, -91,
	-88, -85, -83, -80, -77, -74, -71, -68, -65, -62, -59, -56, -53, -50, -47, -44,
	-40, -37, -34, -31, -28, -25, -22, -19, -16, -13, -11, -8, -5, -3, -1, 0
} ;

static Sint32 adx_pan_tbl[16] = { -4, -3, -2, -2, -1, -1, 0, 0, 0, 0, 1, 1, 2, 2, 3, 4 } ;	/* unused */

static Uint8 stereo_flag = 1 ;

/* each song number's stream */
static Sint32 song_tbl[48] = {
	537, 538, 539, 540, 541, 542, 543, 544, 545, 546, 547, 548,
	519, 518, 521, 522, 520, 549, 550, 551, 552, 553, 529, 523,
	527, 528, 525, 526, 524, 555, 530, 531, 532, 535, 533, 534,
	536, 554, 538, 541, 538, 541, 538, 541, 538, 541, 538, 541
} ;

#else
static Uint8 stereo_flag = 1 ;
static Uint8 snd_dummy_0 = 0 ;
static Uint8 song_idx = 0 ;	/* the part of the song playing */
static Uint32 song_time = 0 ;	/* its length */
static Uint32 song_start = 0 ;	/* the timer when it started */
static SONG_DATA *song_p = NULL ;	/* the song playing */
static Uint8 song_no = 0xff ;	/* its number, 0xff none */
static Uint8 song_no2 = 0xff ;

/* each song's two parts */
static SONG_DATA song_data[35][2] = {
	{ { 0x124, 1, 0x6b, 0x051719c0 }, { 0x124, 0, 0x6b, 0x051719c0 } },
	{ { 0x125, 1, 0x6b, 0x051719c0 }, { 0x125, 0, 0x6b, 0x051719c0 } },
	{ { 0x126, 1, 0x6b, 0x051719c0 }, { 0x126, 0, 0x6b, 0x051719c0 } },
	{ { 0x127, 1, 0x6b, 0x051719c0 }, { 0x127, 0, 0x6b, 0x051719c0 } },
	{ { 0x128, 1, 0x6b, 0x0514cfd0 }, { 0x128, 0, 0x6b, 0x0514cfd0 } },
	{ { 0x129, 1, 0x6b, 0x0514cfd0 }, { 0x129, 0, 0x6b, 0x0514cfd0 } },
	{ { 0x12a, 1, 0x6b, 0x0514cfd0 }, { 0x12a, 0, 0x6b, 0x0514cfd0 } },
	{ { 0x12b, 1, 0x6b, 0x0514cfd0 }, { 0x12b, 0, 0x6b, 0x0514cfd0 } },
	{ { 0x12c, 1, 0x6b, 0x0514cfd0 }, { 0x12c, 0, 0x6b, 0x0514cfd0 } },
	{ { 0x12d, 1, 0x6b, 0x0514cfd0 }, { 0x12d, 0, 0x6b, 0x0514cfd0 } },
	{ { 0x12e, 1, 0x6b, 0x0514cfd0 }, { 0x12e, 0, 0x6b, 0x0514cfd0 } },
	{ { 0x10d, 0, 0x6b, 0x0514cfd0 }, { 0x10d, 0, 0x6b, 0x0514cfd0 } },
	{ { 0x10c, 1, 0x6b, 0x0514cfd0 }, { 0x10c, 0, 0x6b, 0x0514cfd0 } },
	{ { 0x10f, 1, 0x6b, 0x0514cfd0 }, { 0x10f, 0, 0x6b, 0x0514cfd0 } },
	{ { 0x110, 1, 0x6b, 0x0514cfd0 }, { 0x110, 0, 0x6b, 0x0514cfd0 } },
	{ { 0x10e, 1, 0x6b, 0x0514cfd0 }, { 0x10e, 0, 0x6b, 0x0514cfd0 } },
	{ { 0x119, 1, 0x6b, 0x0514cfd0 }, { 0x119, 0, 0x6b, 0x0514cfd0 } },
	{ { 0x11a, 1, 0x6b, 0x0514cfd0 }, { 0x11a, 0, 0x6b, 0x0514cfd0 } },
	{ { 0x11b, 1, 0x6b, 0x0514cfd0 }, { 0x11b, 0, 0x6b, 0x0514cfd0 } },
	{ { 0x11c, 1, 0x6b, 0x0514cfd0 }, { 0x11c, 0, 0x6b, 0x0514cfd0 } },
	{ { 0x11d, 1, 0x6b, 0x0514cfd0 }, { 0x11d, 0, 0x6b, 0x0514cfd0 } },
	{ { 0x117, 1, 0x6b, 0x0514cfd0 }, { 0x117, 0, 0x6b, 0x0514cfd0 } },
	{ { 0x111, 1, 0x6b, 0x0514cfd0 }, { 0x111, 0, 0x6b, 0x0514cfd0 } },
	{ { 0x115, 0, 0x6b, 0x0514cfd0 }, { 0x115, 0, 0x6b, 0x0514cfd0 } },
	{ { 0x116, 1, 0x6b, 0x0514cfd0 }, { 0x116, 0, 0x6b, 0x0514cfd0 } },
	{ { 0x113, 0, 0x6b, 0x0514cfd0 }, { 0x113, 0, 0x6b, 0x0514cfd0 } },
	{ { 0x114, 0, 0x6b, 0x0514cfd0 }, { 0x114, 0, 0x6b, 0x0514cfd0 } },
	{ { 0x112, 0, 0x6b, 0x0514cfd0 }, { 0x112, 0, 0x6b, 0x0514cfd0 } },
	{ { 0x118, 1, 0x6b, 0x0514cfd0 }, { 0x118, 0, 0x6b, 0x0514cfd0 } },
	{ { 0x11e, 1, 0x6b, 0x0514cfd0 }, { 0x11e, 0, 0x6b, 0x0514cfd0 } },
	{ { 0x11f, 1, 0x6b, 0x0514cfd0 }, { 0x11f, 0, 0x6b, 0x0514cfd0 } },
	{ { 0x122, 1, 0x6b, 0x0514cfd0 }, { 0x122, 0, 0x6b, 0x0514cfd0 } },
	{ { 0x120, 1, 0x6b, 0x0514cfd0 }, { 0x120, 0, 0x6b, 0x0514cfd0 } },
	{ { 0x121, 1, 0x6b, 0x0514cfd0 }, { 0x121, 0, 0x6b, 0x0514cfd0 } },
	{ { 0x123, 0, 0x6b, 0x0514cfd0 }, { 0x123, 0, 0x6b, 0x0514cfd0 } }
} ;

/* each song number's, 0 none */
static SONG_DATA *song_tbl[48] = {
	song_data[0], song_data[1], song_data[2], song_data[3], song_data[4], song_data[5],
	song_data[6], song_data[7], song_data[8], song_data[9], song_data[10], NULL,
	song_data[11], song_data[12], song_data[13], song_data[14], song_data[15], song_data[16],
	song_data[17], song_data[18], song_data[19], song_data[20], song_data[21], song_data[22],
	song_data[23], song_data[24], song_data[25], song_data[26], song_data[27], NULL,
	song_data[28], song_data[29], song_data[30], song_data[31], song_data[32], song_data[33],
	song_data[34], NULL, NULL, NULL, NULL, NULL,
	NULL, NULL, NULL, NULL, NULL, NULL
} ;
#endif

/* the file of each stage's pack, then the scenes' */
static Uint16 snd_file_tbl[20] = {
#ifdef TARGET_DC
	0x234, 0x235, 0x236, 0x237, 0x238, 0x239, 0x23a, 0x23b, 0x23c, 0x23d,
	0x23d, 0x23d, 0x22e, 0x22d, 0x22f, 0x230, 0x231, 0x232, 0x233, 0x23d
#else
	0x137, 0x138, 0x139, 0x13a, 0x13b, 0x13c, 0x13d, 0x13e, 0x13f, 0x140,
	0x140, 0x140, 0x131, 0x130, 0x132, 0x133, 0x134, 0x135, 0x136, 0x140
#endif
} ;
static Uint8 snd_dummy_1 = 0 ;
static Uint8 snd_dummy_2 = 127 ;
static Uint32 snd_dummy_3 = 0 ;

static PACK_WORK pack_w[8] ;
static Uint8 snd_lock ;	/* set while the packs are being read: no sound starts */
static Uint8 s3l_max[4] ;	/* each stream's loudest; the songs use the last */
static Uint8 s3l_now[4] ;	/* the volume last set */
static Float s3l_vol[4] ;
static Float s3l_spd[4] ;	/* the fade */
static Uint32 snd_log[21] ;	/* unused */


/****************************************************************/
/*			Does nothing										*/
/****************************************************************/
void sound_dummy( void *adrs )
{
}

/****************************************************************/
/*			The driver and the common pack read and started		*/
/****************************************************************/
void sound_init( void )
{
	file_load( FILE_AICADRV, SND_DRIVER_ADRS, 1 ) ;
	sound_dummy( SND_DRIVER_ADRS ) ;
	nlsndInit( SND_DRIVER_ADRS, SND_INIT_MODE ) ;
	file_load( SND_SYS_FILE, SND_PACK_ADRS, 1 ) ;
	pack_w[1].load = nlsndPackLoad( SND_PACK_ADRS, 1 ) ;
	snd_work_init() ;
	sound_unlock() ;
	s3l_init() ;
#ifndef TARGET_DC
	stereo_set( conf_stereo ? 1 : 0 ) ;
#endif
}

/****************************************************************/
/*			No sound starts until sound_unlock					*/
/****************************************************************/
void sound_lock( void )
{
	snd_lock = 1 ;
}

/****************************************************************/
void sound_unlock( void )
{
	snd_lock = 0 ;
}

/****************************************************************/
/*			Sound no of the pack in code's low four bits, on	*/
/*			the port in its high four, with its pan and volume;	*/
/*			pan the place of a 0xfe pan, side added to the		*/
/*			command when it is not below 0						*/
/****************************************************************/
void sound_req( Uint32 code, Uint32 no, int pan, int side )
{
	const SE_DATA *tbl ;
	Uint8 port, cmd, sno, bank, ch, vol, sp, next ;

#ifndef TARGET_DC
	if( !Sys->demo_sound && Sys->game_status == PLAY_DEMO ) return ;
#endif
	if( snd_lock ) return ;
	if( no > 0xa0 ) return ;
	port = ( code & 0xf0 ) >> 4 ;
	code &= 15 ;
	tbl = se_tbl_get( code, port ) ;
	while( 1 ){
		cmd = tbl[no][SE_CMD] ;
		sno = tbl[no][SE_NO] ;
		bank = tbl[no][SE_BANK] ;
		ch = tbl[no][SE_CH] ;
		vol = tbl[no][SE_VOL] ;
		sp = tbl[no][SE_PAN] ;
		next = tbl[no][SE_NEXT] ;
		if( sp != 0xff ){
			if( side < 0 ) side = 0 ;
			if( sp == 0xfe ) nlsndControlChange( port, ch, SND_MIDICH_PAN2, pan_tbl[pan] ) ;
			else {
				sp &= 15 ;
				nlsndControlChange( port, ch, SND_MIDICH_PAN2, pan_tbl[sp] ) ;
			}
		}
		else if( side < 0 ){
			side = 0 ;
			nlsndControlChange( port, ch, SND_MIDICH_PAN2, pan_tbl[pan] ) ;
		}
		if( vol != 0xff ) se_vol_set( port, vol_tbl[vol & 127], code ) ;
		else {
#ifndef TARGET_DC
			if( Sys->demo_sound == 2 && Sys->game_status == PLAY_DEMO ) ;	/* an empty test of the demo's sound */
#endif
			se_vol_set( port, vol_tbl[127], code ) ;
		}
		nlsndSeqRequest( ( bank << 16 ) + ( sno << 8 ) + cmd + side ) ;
		if( ( no = next ) == 0xff ) break ;
	}
}

#ifdef TARGET_DC
/****************************************************************/
/*			Song no's stream started							*/
/****************************************************************/
void song_req( Uint8 no )
{
	if( Sys->no_bgm_flag ) return ;
	if( snd_lock ) return ;
	ADXT_StartFname( adxt, stream_tbl[song_tbl[no]].name ) ;
	ADXT_Pause( adxt, 0 ) ;
	sdStrVolumeSetN( s3l_max[S3L_SONG] = 127 ) ;
}

/****************************************************************/
/*			The song held or let go, and silenced				*/
/****************************************************************/
void stream_pause( Uint8 flag )
{
	if( adxt != ( ADXT )-1 && adxt != NULL ) ADXT_Pause( adxt, flag ) ;
	sdStrVolumeSetN( 0 ) ;
	s3l_now[S3L_SONG] = 0 ;
	s3l_vol[S3L_SONG] = 127.0f ;
	s3l_spd[S3L_SONG] = 0.0f ;
}

#else
/****************************************************************/
/*			Song no, and its stream started						*/
/****************************************************************/
void song_req( Uint8 no )
{
	SONG_DATA *sd ;

	if( Sys->no_bgm_flag ) return ;
	if( snd_lock ) return ;
	if( !Sys->demo_sound && Sys->game_status == PLAY_DEMO ) return ;
	sdStreamStopN() ;
	song_p = song_tbl[no] ;
	if( song_p == NULL ) return ;
	song_idx = 0 ;
	song_time = song_p->time ;
	song_start = syTmrGetCount() ;
	sd = &song_p[song_idx] ;
	if( song_no != no ){
		if( sd->stream ) s3lSetStereoPort( 0, stream_tbl[sd->stream].adrs, sd->loop == 1 ) ;
		song_no2 = song_no = no ;
	}
	if( song_p[song_idx].stream != 0 ) s3lStartPort( 0 ) ;
	sdStrVolumeSetN( s3l_max[S3L_SONG] = song_p[song_idx].vol ) ;
}

/****************************************************************/
/*			Does nothing										*/
/****************************************************************/
void stream_dummy( void )
{
}

#endif
/****************************************************************/
void sound_all_off( void )
{
	nlsndSystemControl( 0, SND_ALL_SOUND_OFF, 0 ) ;
}

/****************************************************************/
void port_sound_off( Uint8 port )
{
	nlsndSystemControl( port, SND_PORT_SOUND_OFF, 0 ) ;
}

/****************************************************************/
void se_all_off( void )
{
	nlsndSystemControl( 0, SND_ALL_SE_OFF, 0 ) ;
}

/****************************************************************/
/*			The song's stream stopped							*/
/****************************************************************/
void sdStreamStopN( void )
{
#ifdef TARGET_DC
	ADXT_Stop( adxt ) ;
#else
	if( song_p ){
		s3lStopPort( 0 ) ;
		song_p = NULL ;
		song_no = 0xff ;
	}
#endif
}

/****************************************************************/
/*			A port's volume set, and pack's taken from it		*/
/****************************************************************/
void se_vol_set( int port, Uint8 vol, int pack )
{
#ifndef TARGET_DC
	if( Sys->demo_sound == 2 && Sys->game_status == PLAY_DEMO && vol >= 32 ) vol -= 32 ;
#endif
	nlsndControlChange( port, 16, SND_MIDICH_VOLUME2, vol & 127 ) ;
	pack_w[pack].vol_now = nlsndGetPackInfo( port, SND_SE_VOLUME ) ;
	pack_w[pack].vol = nlsndGetPackInfo( port, SND_SE_VOLUME ) ;
	pack_w[pack].vol_max = nlsndGetPackInfo( port, SND_SE_VOLUME ) ;
	pack_w[pack].spd = 0.0f ;
}

/****************************************************************/
/*			The volume of sound no and the sounds with it		*/
/****************************************************************/
void se_vol_req( int code, Uint32 no, Uint8 vol )
{
	const SE_DATA *tbl ;
	const Uint8 *se ;
	Uint8 ch, next ;
	Uint8 port ;

#ifndef TARGET_DC
	if( Sys->demo_sound == 2 && Sys->game_status == PLAY_DEMO && vol >= 32 ) vol -= 32 ;
#endif
	if( snd_lock ) return ;
	if( no > 0x90 ) return ;
	port = ( code & 0xf0 ) >> 4 ;
	code &= 15 ;
	tbl = se_tbl_get( code, port ) ;
	while( 1 ){
		se = tbl[no] ;
		ch = se[SE_CH] ;
		next = se[SE_NEXT] ;
		nlsndControlChange( code, ch, SND_MIDICH_VOLUME, vol_tbl[vol & 127] ) ;
		if( ( no = next ) == 0xff ) break ;
	}
}

/****************************************************************/
/*			The stage's pack silenced							*/
/****************************************************************/
void stg_se_off( void )
{
	nlsndControlChange( 2, 14, SND_MIDICH_VOLUME, 0 ) ;
	nlsndControlChange( 2, 15, SND_MIDICH_VOLUME, 0 ) ;
	nlsndControlChange( 2, 16, SND_MIDICH_VOLUME, 0 ) ;
	pack_w[2].vol_now = 0 ;
	pack_w[2].vol = 0.0f ;
	pack_w[2].spd = 0.0f ;
}

/****************************************************************/
void song_vol_set( Uint8 vol )
{
	nlsndSystemControl( 0, SND_SONG_VOLUME, vol & 127 ) ;
}

/****************************************************************/
/*			A pack's volume, no louder than its own				*/
/****************************************************************/
void pack_vol_set( int pack, Uint8 vol )
{
#ifndef TARGET_DC
	if( Sys->demo_sound == 2 && vol >= 32 ) vol -= 32 ;
#endif
	if( vol > pack_w[pack].vol_max ) vol = pack_w[pack].vol_max ;
	nlsndControlChange( pack, 16, SND_MIDICH_VOLUME, vol ) ;
	pack_w[pack].vol_now = vol ;
	pack_w[pack].vol = vol ;
	pack_w[pack].spd = 0.0f ;
}

/****************************************************************/
/*			The song's volume, no louder than its own			*/
/****************************************************************/
void sdStrVolumeSetN( Uint8 vol )
{
	if( vol > s3l_max[S3L_SONG] ) vol = s3l_max[S3L_SONG] ;
#ifdef TARGET_DC
	ADXT_SetOutVol( adxt, adx_vol_tbl[vol & 127] ) ;
#else
	if( Sys->demo_sound == 2 && Sys->game_status == PLAY_DEMO && vol >= 32 ) vol -= 32 ;
	s3lSetVolume( 0, vol & 127 ) ;
#endif
	s3l_now[S3L_SONG] = vol ;
	s3l_vol[S3L_SONG] = vol ;
	s3l_spd[S3L_SONG] = 0.0f ;
}

/****************************************************************/
/*			Stereo if flag, else mono							*/
/****************************************************************/
void stereo_set( int flag )
{
	if( flag ){
		stereo_flag = 1 ;
		nlsndSystemControl( 0, SND_STEREO_SW, 0 ) ;
	}
	else {
		stereo_flag = 0 ;
		nlsndSystemControl( 0, SND_MONO_SW, 0 ) ;
	}
}

/****************************************************************/
/*			The pan of sound no and the sounds with it			*/
/****************************************************************/
void se_pan_req( Uint32 code, Uint32 no, int pan, int side )
{
	const SE_DATA *tbl ;
	const Uint8 *se ;
	Uint8 port, ch, sp, next ;

#ifndef TARGET_DC
	if( !Sys->demo_sound && Sys->game_status == PLAY_DEMO ) return ;
#endif
	if( snd_lock ) return ;
	if( no > 0x90 ) return ;
	port = ( code & 0xf0 ) >> 4 ;
	code &= 15 ;
	tbl = se_tbl_get( code, port ) ;
	while( 1 ){
		se = tbl[no] ;
		ch = se[SE_CH] ;
		sp = se[SE_PAN] ;
		next = se[SE_NEXT] ;
		if( sp != 0xff ){
			if( sp == 0xfe ) nlsndControlChange( code, ch, SND_MIDICH_PAN, pan_tbl[pan] ) ;
			else {
				sp &= 15 ;
				nlsndControlChange( code, ch, SND_MIDICH_PAN, pan_tbl[sp] ) ;
			}
		}
		if( ( no = next ) == 0xff ) break ;
	}
}

/****************************************************************/
/*			Each frame: the stream, and the fades				*/
/****************************************************************/
void sound_vsync( void )
{
#ifdef TARGET_DC
	if( CS_Pause_Work.pause_flag ) return ;
#else
	s3lIntr() ;
	while( !nlaCheckWaitROMDMA() ) ;
#endif
	s3l_fade_move() ;
	se_fade_move( 1 ) ;
	se_fade_move( 3 ) ;
	se_fade_move( 4 ) ;
}

/****************************************************************/
/*			The song faded out over timer frames				*/
/****************************************************************/
void sdStreamFadeOutN( Uint16 timer )
{
	Float spd ;

	s3l_spd[S3L_SONG] = -( ( spd = s3l_vol[S3L_SONG] / timer ) != 0.0f ? spd : 1.0f ) ;
}

/****************************************************************/
/*			The song faded in over time frames					*/
/****************************************************************/
void s3l_fade_in_set( Uint16 time )
{
	Float spd ;

	s3l_spd[S3L_SONG] = ( spd = ( s3l_max[S3L_SONG] - s3l_vol[S3L_SONG] ) / time ) != 0.0f ? spd : 1.0f ;
}

/****************************************************************/
/*			A pack faded out over time frames					*/
/****************************************************************/
void fade_out_set( int time, int pack )
{
	Float spd ;

	pack_w[pack].spd = -( ( spd = pack_w[pack].vol / time ) != 0.0f ? spd : 1.0f ) ;
}

/****************************************************************/
/*			A pack faded in over time frames					*/
/****************************************************************/
void fade_in_set( int time, int pack )
{
	Float spd ;

	pack_w[pack].spd = ( spd = ( pack_w[pack].vol_max - pack_w[pack].vol ) / time ) != 0.0f ? spd : 1.0f ;
}

/****************************************************************/
/*			The two players' packs read, the second's only		*/
/*			when it is another character's						*/
/****************************************************************/
void pl_sound_load( void )
{
	PLAYER_WORK *pl ;

	nlsndPackFree( 4 ) ;
	nlsndPackFree( 3 ) ;
	pl = &player_work[0] ;
	pack_w[3].file = pl->pl_type + SND_PL_FILE ;
	file_load( pack_w[3].file, SND_PACK_ADRS, 1 ) ;
	pack_w[3].load = nlsndPackLoad( SND_PACK_ADRS, 3 ) ;
	pack_w[3].tbl = pl_se_tbl[pl->pl_type] ;
	pack_w[4].tbl = pl_se_tbl[pl->pl_type] ;
	pl = &player_work[1] ;
	if( pack_w[3].file != pl->pl_type + SND_PL_FILE ){
		pack_w[4].file = pl->pl_type + SND_PL_FILE ;
		file_load( pack_w[4].file, SND_PACK_ADRS2, 1 ) ;
		pack_w[4].load = nlsndPackLoad( SND_PACK_ADRS2, 4 ) ;
		pack_w[4].tbl = pl_se_tbl[pl->pl_type] ;
	}
#ifdef HOST_PORT
	host_log( "sound: fighters' packs for %d and %d: loaded %d %d, %d KB free", player_work[0].pl_type, pl->pl_type, pack_w[3].load,
		pack_w[3].file == pl->pl_type + SND_PL_FILE ? 0 : pack_w[4].load, ( int )nlsndRemainMem() >> 10 ) ;
#endif
	snd_lock = 0 ;
}

/****************************************************************/
/*			The stage's pack read								*/
/****************************************************************/
void stg_sound_load( void )
{
	PACK_WORK *pw ;

	nlsndPackFree( 4 ) ;
	nlsndPackFree( 3 ) ;
	nlsndPackFree( 2 ) ;
	pw = &pack_w[2] ;
	pw->file = snd_file_tbl[stage_type] ;
	file_load( pw->file, SND_PACK_ADRS, 1 ) ;
	pw->load = nlsndPackLoad( SND_PACK_ADRS, 2 ) ;
	pw->tbl = scene_se_tbl[stage_type] ;
	snd_lock = 0 ;
}

/****************************************************************/
/*			The scenes' packs read in place of the players'		*/
/****************************************************************/
void ex_sound_load( void )
{
	PACK_WORK *pw ;

	nlsndPackFree( 4 ) ;
	nlsndPackFree( 3 ) ;
	pw = &pack_w[3] ;
	pw->file = snd_file_tbl[12] ;
	file_load( pw->file, SND_PACK_ADRS, 1 ) ;
	pw->load = nlsndPackLoad( SND_PACK_ADRS, 3 ) ;
	pw->tbl = scene_se_tbl[12] ;
	snd_lock = 0 ;
}

/****************************************************************/
void ex_sound_load2( void )
{
	PACK_WORK *pw ;

	nlsndPackFree( 4 ) ;
	nlsndPackFree( 3 ) ;
	pw = &pack_w[3] ;
	pw->file = snd_file_tbl[13] ;
	file_load( pw->file, SND_PACK_ADRS, 1 ) ;
	pw->load = nlsndPackLoad( SND_PACK_ADRS, 3 ) ;
	pw->tbl = scene_se_tbl[13] ;
	snd_lock = 0 ;
}

/****************************************************************/
/*			The opening's pack									*/
/****************************************************************/
void op_sound_load( void )
{
	PACK_WORK *pw ;

	nlsndPackFree( 4 ) ;
	nlsndPackFree( 3 ) ;
	pw = &pack_w[3] ;
	pw->file = snd_file_tbl[14] ;
	file_load( pw->file, SND_PACK_ADRS, 1 ) ;
	pw->load = nlsndPackLoad( SND_PACK_ADRS, 3 ) ;
	pw->tbl = scene_se_tbl[14] ;
	snd_lock = 0 ;
}

/****************************************************************/
/*			Scene pack no										*/
/****************************************************************/
void scene_sound_load( Sint8 no )
{
	PACK_WORK *pw ;

	nlsndPackFree( 4 ) ;
	nlsndPackFree( 3 ) ;
	pw = &pack_w[3] ;
	pw->file = snd_file_tbl[15 + no] ;
	file_load( pw->file, SND_PACK_ADRS, 1 ) ;
	pw->load = nlsndPackLoad( SND_PACK_ADRS, 3 ) ;
	pw->tbl = scene_se_tbl[15 + no] ;
	snd_lock = 0 ;
}

#ifdef TARGET_DC
/****************************************************************/
/*			1 when the song's stream has failed					*/
/****************************************************************/
int stream_err_ck( void )
{
	Sint32 err ;

	if( adxt ){
		err = ADXT_GetErrCode( adxt ) ;
		if( err == -1 ) return 1 ;
	}
	return 0 ;
}

#elif defined( TARGET_US )
/****************************************************************/
/*			No stream to fail									*/
/****************************************************************/
int stream_err_ck( void )
{
	return 0 ;
}

#endif
/****************************************************************/
/*			Every pack and stream at full volume				*/
/****************************************************************/
void snd_work_init( void )
{
	int i ;

	for( i = 0 ; i < 8 ; i ++ ){
		pack_w[i].file = 0 ;
		pack_w[i].vol = 127.0f ;
		pack_w[i].spd = 0.0f ;
		pack_w[i].vol_max = 127 ;
		pack_w[i].vol_now = 127 ;
	}
	for( i = 0 ; i < 4 ; i ++ ){
		s3l_max[i] = 127 ;
		s3l_now[i] = 127 ;
		s3l_vol[i] = 0.0f ;
		s3l_spd[i] = 0.0f ;
	}
}

/****************************************************************/
/*			The stream library started, the song silent			*/
/****************************************************************/
void s3l_init( void )
{
#ifdef TARGET_DC
	adxt = NULL ;
	nlsndStreamInit( 0, 1, 0 ) ;
	if( ( adxt = ADXT_Create( 2, adxt_work, 0x458c4 ) ) != NULL ) ADXT_SetAutoRcvr( adxt, 1 ) ;
#else
	s3lInit( 0, 1, 0 ) ;
	s3l_max[S3L_SONG] = 127 ;
	s3l_now[S3L_SONG] = 127 ;
	s3l_vol[S3L_SONG] = 0.0f ;
	s3l_spd[S3L_SONG] = 0.0f ;
#endif
}

/****************************************************************/
/*			Each frame: the song's fade							*/
/****************************************************************/
void s3l_fade_move( void )
{
	Float vol ;

	vol = s3l_vol[S3L_SONG] + s3l_spd[S3L_SONG] ;
	if( vol < 0.0f ){
		vol = 0.0f ;
		s3l_spd[S3L_SONG] = vol ;
	}
	if( s3l_max[S3L_SONG] < ( Uint8 )vol ){
		vol = s3l_max[S3L_SONG] ;
		s3l_spd[S3L_SONG] = 0.0f ;
	}
#ifdef TARGET_DC
	if( ( Uint8 )vol != s3l_now[S3L_SONG] ) ADXT_SetOutVol( adxt, adx_vol_tbl[( int )vol] ) ;
#else
	if( ( Uint8 )vol != s3l_now[S3L_SONG] ) s3lSetVolume( 0, ( Uint8 )vol & 127 ) ;
#endif
	s3l_now[S3L_SONG] = vol ;
	s3l_vol[S3L_SONG] = vol ;
}

/****************************************************************/
/*			Each frame: a pack's fade							*/
/****************************************************************/
void se_fade_move( int pack )
{
	Float vol ;

	vol = pack_w[pack].vol + pack_w[pack].spd ;
	if( vol < 0.0f ){
		pack_w[pack].spd = vol = 0.0f ;
	}
	if( pack_w[pack].vol_max < ( Uint8 )vol ){
		vol = pack_w[pack].vol_max ;
		pack_w[pack].spd = 0.0f ;
	}
	if( ( Uint8 )vol != pack_w[pack].vol_now ) nlsndControlChange( pack, 16, SND_MIDICH_VOLUME, ( Uint8 )vol & 127 ) ;
	pack_w[pack].vol_now = vol ;
	pack_w[pack].vol = vol ;
}

/****************************************************************/
/*			The sounds of a pack: the common pack's, or the		*/
/*			ones read to port									*/
/****************************************************************/
const SE_DATA *se_tbl_get( Uint8 pack, Uint8 port )
{
	const SE_DATA *tbl ;

	if( pack == 1 ){
#ifdef TARGET_DC
		tbl = sys_se_tbl ;
#else
		if( Sys->country_flag ) tbl = sys_se_tbl ;
		else tbl = sys_se_tbl ;
#endif
	}
	else tbl = pack_w[port].tbl ;
	return tbl ;
}
