/* The system: main() and its frame loop, the start-up of the libraries and the screen, the
   controls read each vertical blank (the JAMMA I/O board's, or on the Dreamcast the pads) and the
   loading of files (from the ROM, or the disc); on the arcade the backup data and the coin and
   credit display, on the Dreamcast the disc's door, the reset keys and the options. */
#include "work.h"
#include "scr.h"
#ifdef TARGET_DC
#include "adx.h"
#endif

/* SHC's built-ins, as its umachine.h and smachine.h name them */
#define get_fpscr()	_builtin_get_fpscr()
#define set_fpscr( cr )	_builtin_set_fpscr( cr )
#define set_imask( mask )	_builtin_set_imask( mask )
#define get_imask()	_builtin_get_imask()

extern void *memcpy( void *s1, const void *s2, unsigned long n ) ;
extern void *memset( void *s, int c, unsigned long n ) ;
extern int sprintf( char *s, const char *format, ... ) ;

#ifdef TARGET_DC
/* the game's other Dreamcast modules */
extern void GameTransReset( void ) ;
extern void Work_init_all_all( void ) ;	/* every work's buffer cleared and its lists emptied */
extern void sound_init( void ) ;
extern void sound_vsync( void ) ;
extern void stereo_set( int stereo ) ;
extern void sdStreamStopN( void ) ;
extern void sound_all_off( void ) ;
extern void Vib_stop( void ) ;
extern void vms_main( int a ) ;
extern int kbd_reset_ck( void ) ;	/* the network game's reset */
extern int net_exit_ck( void ) ;	/* the network game has closed */
extern void nwInit_WorkSoftReset( void ) ;
extern void net_info_init( void ) ;
extern Sint32 net_close( Sint32 hn ) ;	/* the line closed: -2 while it is still busy */
extern Sint32 net_finish( void ) ;

extern Sint32 net_hn ;	/* the network's handle */
extern Uint8 net_exit_flag ;	/* set while the network game closes: no reset */

void system_init( void ) ;
void sys_data_load( void ) ;
void gd_door_ck( void ) ;
void exit_wait( void ) ;
void system_exit( void ) ;
void system_init2( void ) ;
Sint32 VBlankInIrq( void ) ;
void CS_SoftReset( int trans ) ;
void load_init( void ) ;
void load_main( void ) ;
static void pad_read( void ) ;
static void gd_err_func( void *obj, Sint32 err ) ;
static Sint32 file_read( const FILE_DATA *file, void *adrs ) ;

/* the disc: the library's own handle, a drive request is out, the console's settings' work, and
   gdFs's work for 8 open files and a directory of 1024 */
static GDFS gd_sys_hn ;
static Sint32 gd_drv_req ;
static void *cfg_work ;
static Uint8 unk_8C258E0C[0x14] ;	/* unused */
static Uint8 gdfs_work[0x13a0] ;
static Uint8 gdfs_dirbuf[0xb034] ;
extern EDIT_GROOVE edit_groove_def ;
extern Uint32 chr_open_def[2] ;
extern Uint32 col_open_def[2] ;
extern Uint16 col_edit_pal_def[PL_MAX][16] ;
extern Sint8 pl_name_code[PL_MAX][8] ;
extern char quick_msg_def[6][16] ;
#else
/* the peripheral library's receive and send buffers, and the timer's seconds */
static Uint8 peri_recv_buff[0xc020] ;
static Uint8 peri_send_buff[0xc020] ;
static Sint32 play_sec ;	/* the seconds towards the next minute of book.play_time */
static Uint32 tmr_last ;	/* the timer's count at the last second */

static void pad_read( int side ) ;
static void jamma_read( void ) ;
static Uint16 jamma_key_get( Uint16 sw ) ;
static int backup_init( void ) ;
static void sys_set_init( void ) ;
static void load_speed_set( void ) ;
#endif

#ifdef TARGET_DC
static const char version[] = "1000" ;
const char *sys_version = version ;	/* the game's version, as the network game sends it */
#endif

static Uint16 lever_tbl[8] = {
	KEY_DOWN, KEY_DOWN | KEY_RIGHT, KEY_RIGHT, KEY_UP | KEY_RIGHT, KEY_UP, KEY_UP | KEY_LEFT, KEY_LEFT, KEY_DOWN | KEY_LEFT
} ;

#ifdef TARGET_DC
/****************************************************************/
/*			The program: the set-up, then the frame loop that	*/
/*			runs the game's tasks once each vertical blank		*/
/****************************************************************/
void main( void )
{
	int cr ;

	cr = get_fpscr() ;
	cr &= ~3 ;	/* round to nearest */
	set_fpscr( cr ) ;
	Sys = &SystemWork ;
	system_init() ;
	system_init2() ;
	sys_data_load() ;
	nlWaitVSync() ;
	CS_System_Init() ;
	while( 1 ){
		nlWaitVSync() ;
		nlSysMetricsCpuPowerStart() ;
		CS_key_repeat( &Psw[0] ) ;
		CS_key_repeat( &Psw[1] ) ;
		SysTransReset2() ;
		gd_door_ck() ;
		if( CS_ResetReq == 1 && !Sys->vm_busy_flag ){
			Vib_stop() ;
			sdStreamStopN() ;
			sound_all_off() ;
			nlWaitVSync() ;
			exit_wait() ;
			system_exit() ;
		}
		sound_vsync() ;
		sys_trans_flag = 0 ;
		vsync_flag = 0 ;
		vsync_count = 0 ;
		System_Main() ;
		vms_main( 1 ) ;
		GameTrans() ;
		sys_trans_flag = 1 ;
		SysTrans2() ;
		vsync_wait() ;
		load_main() ;
	}
}
#else
/****************************************************************/
/*			The program: the set-up, then the frame loop that	*/
/*			runs the game's tasks once each vertical blank		*/
/****************************************************************/
void main( void )
{
	int cr ;

	cr = get_fpscr() ;
	cr &= ~3 ;	/* round to nearest */
	set_fpscr( cr ) ;
	Sys = &SystemWork ;
	system_init( 0 ) ;
	sys_data_load() ;
	warning_disp() ;
	jamma_err_init() ;
	CS_System_Init() ;
	while( 1 ){
		nlWaitVSync() ;
		nlSysMetricsCpuPowerStart() ;
		CS_key_repeat( &Psw[0] ) ;
		CS_key_repeat( &Psw[1] ) ;
		nlSetBorderColor( 0 ) ;
		SysTransReset2() ;
		credit_str_set() ;
		book_coin_ck() ;
		jamma_err_ck() ;
		sound_vsync() ;
		sys_trans_flag = 0 ;
		vsync_flag = 0 ;
		vsync_count = 0 ;
		System_Main() ;
		play_time_ck() ;
		GameTrans() ;
		sys_trans_flag = 1 ;
		SysTrans2() ;
		vsync_wait() ;
		load_main() ;
	}
}
#endif

#ifdef TARGET_DC
/*==============================================================*/
/*			The ports' peripherals, and the pads of ports A		*/
/*			and B as each side's keys							*/
/*==============================================================*/
static void pad_read( void )
{
	Uint32 i ;
	int side ;
	Uint32 on ;
	Uint16 sw ;
	int dir ;
	Float x, y ;
	Sint32 ang ;

	pdExecPeripheralServer() ;
	port_peri[0] = pdGetPeripheral( PDD_PORT_A0 ) ;
	port_peri[1] = pdGetPeripheral( PDD_PORT_B0 ) ;
	port_peri[2] = pdGetPeripheral( PDD_PORT_C0 ) ;
	port_peri[3] = pdGetPeripheral( PDD_PORT_D0 ) ;
	for( i = 0 ; i < 4 ; i ++ ){
		CS_PadInfo[i].old = CS_PadInfo[i].now ;
		CS_PadInfo[i].now = ( port_peri[i]->info->type & PDD_DEVTYPE_CONTROLLER ) ? 1 : 0 ;
		CS_PadInfo[i].six_button = 0 ;
		if( port_peri[i]->support & ( PDD_DGT_TC | PDD_DGT_TZ ) ) CS_PadInfo[i].six_button = 1 ;
	}
	for( side = 0 ; side < 2 ; side ++ ){
		if( port_peri[side]->info->type & PDD_DEVTYPE_CONTROLLER ){
			Psw[side].old = Psw[side].new ;
			Psw[side].trg_l = port_peri[side]->l ;
			Psw[side].trg_r = port_peri[side]->r ;
			Psw[side].a_x = port_peri[side]->x1 ;
			Psw[side].a_y = port_peri[side]->y1 ;
			on = port_peri[side]->on ;
			sw = 0 ;
			if( on & PDD_DGT_KU ) sw = KEY_UP ;
			if( on & PDD_DGT_KD ) sw |= KEY_DOWN ;
			if( on & PDD_DGT_KL ) sw |= KEY_LEFT ;
			if( on & PDD_DGT_KR ) sw |= KEY_RIGHT ;
			if( !sw ){
				x = Psw[side].a_x ;
				y = Psw[side].a_y ;
				if( x * x + y * y > 6400.0f ){
					ang = nlArcTan2( x, y ) ;
					dir = ( Uint8 )( ( Uint16 )( ang + 0x1000 ) / 0x2000 ) & 7 ;
					sw |= lever_tbl[dir] ;
				}
			}
			if( on & PDD_DGT_ST ) sw |= KEY_START ;
			if( on & PDD_DGT_TX ) sw |= KEY_LP ;
			if( on & PDD_DGT_TY ) sw |= KEY_MP ;
			if( on & PDD_DGT_TL ) sw |= KEY_HP ;
			if( on & PDD_DGT_TA ) sw |= KEY_LK ;
			if( on & PDD_DGT_TB ) sw |= KEY_MK ;
			if( on & PDD_DGT_TR ) sw |= KEY_HK ;
			if( on & PDD_DGT_TZ ) sw |= KEY_HP ;
			if( on & PDD_DGT_TC ) sw |= KEY_HK ;
			Psw[side].new = sw ;
		} else {
			Psw[side].new = 0 ;
			Psw[side].trg_l = 0 ;
			Psw[side].trg_r = 0 ;
			Psw[side].a_x = 0 ;
			Psw[side].a_y = 0 ;
		}
		Psw[side].on = ~Psw[side].old & Psw[side].new ;
		Psw[side].off = Psw[side].old & ~Psw[side].new ;
	}
}
#else
/*==============================================================*/
/*			A Dreamcast pad's buttons and stick, as the			*/
/*			game's keys											*/
/*==============================================================*/
static void pad_read( int side )
{
	Uint32 on ;
	Uint16 sw ;
	Sint32 dir ;
	Float x, y ;
	Sint32 ang ;

	if( rom_dma_flag ) return ;
	if( conf_vms_mode != 2 ) return ;
	if( !side ) pad_peri[side] = pdGetPeripheral( PDD_PORT_B0 ) ;
	else pad_peri[side] = pdGetPeripheral( PDD_PORT_C0 ) ;
	if( pad_peri[side]->info->type & PDD_DEVTYPE_CONTROLLER ){
		Psw[side].trg_l = pad_peri[side]->l ;
		Psw[side].trg_r = pad_peri[side]->r ;
		Psw[side].a_x = pad_peri[side]->x1 ;
		Psw[side].a_y = pad_peri[side]->y1 ;
		on = pad_peri[side]->on ;
		if( Psw[side].new & KEY_LEVER ) sw = Psw[side].new ;
		else {
			sw = 0 ;
			if( on & PDD_DGT_KU ) sw = KEY_UP ;
			if( on & PDD_DGT_KD ) sw |= KEY_DOWN ;
			if( on & PDD_DGT_KL ) sw |= KEY_LEFT ;
			if( on & PDD_DGT_KR ) sw |= KEY_RIGHT ;
			if( !sw ){
				x = Psw[side].a_x ;
				y = Psw[side].a_y ;
				if( x * x + y * y > 6400.0f ){
					ang = nlArcTan2( x, y ) ;
					dir = ( Uint16 )( ang + 0x1000 ) / 0x2000 & 7 ;
					sw |= lever_tbl[dir] ;
				}
			}
			sw |= Psw[side].new & ( KEY_BUTTON | KEY_START ) ;
		}
		if( on & PDD_DGT_ST ) sw |= KEY_START ;
		if( on & PDD_DGT_TX ) sw |= KEY_LP ;
		if( on & PDD_DGT_TY ) sw |= KEY_MP ;
		if( on & PDD_DGT_TL ) sw |= KEY_HP ;
		if( on & PDD_DGT_TA ) sw |= KEY_LK ;
		if( on & PDD_DGT_TB ) sw |= KEY_MK ;
		if( on & PDD_DGT_TR ) sw |= KEY_HK ;
		if( on & PDD_DGT_TZ ) sw |= KEY_HP ;
		if( on & PDD_DGT_TC ) sw |= KEY_HK ;
		Psw[side].new = sw ;
	}
}
#endif

#ifndef TARGET_DC
/*==============================================================*/
/* read the switches of the I/O boards: with one board both sides are on it, with two each has its own */
static void jamma_read( void )
{
	char *in ;
	char *sw ;
	char *analog ;
	char *sw2 ;
	char *analog2 ;
	char c, hi, lo ;
	Uint16 sys, sys2 ;
	SW_WORK *kw ;
	int *ack ;	/* the second board's offsets */

	in = ( char * )&nlaInput6149[5] ;
	kw = &board_sw ;
	c = *in ;
	kw->old = kw->new ;
	kw->new = ~( Uint8 )c & 0xff ;
	kw->on = ~kw->old & kw->new ;
	kw->off = kw->old & ~kw->new ;
	if( !jamma_cnt ) return ;
	sw = ( in = nlaJAMMAInput[0] ) + 512 ;
	sw += nlaJAMMAAcknowledgeIndex[1][NLA_JAMMA_COMMAND_SWITCH_READ] ;
	analog = sw ;
	analog += nlaJAMMAAcknowledgeIndex[1][NLA_JAMMA_COMMAND_ANALOG_READ] ;
	if( jamma_cnt == 1 ){
		if( *analog == NLA_JAMMA_REPORT_OK ){
			Psw[0].a_x = 0 ;
			Psw[0].a_y = 0 ;
			Psw[0].a_y ;
			Psw[1].a_x = 0 ;
			Psw[1].a_y = 0 ;
		}
		if( *sw == NLA_JAMMA_REPORT_OK ){
			sw ++ ;
			c = *sw ++ ;
			sys_sw.old = sys_sw.new ;
			sys_sw.new = ( Uint8 )c ;
			sys_sw.on = ~sys_sw.old & sys_sw.new ;
			sys_sw.off = sys_sw.old & ~sys_sw.new ;
			hi = *sw ++ ;
			lo = *sw ++ ;
			if( 0 ) Psw[0].old = Psw[0].new ;	/* left out of the build */
			Psw[0].old = Psw[0].new ;
			Psw[0].new = jamma_key_get( ( ( Uint16 )hi << 8 & 0xff00 ) + ( Uint8 )lo ) ;
			pad_read( 0 ) ;
			Psw[0].on = ~Psw[0].old & Psw[0].new ;
			Psw[0].off = Psw[0].old & ~Psw[0].new ;
			hi = *sw ++ ;
			lo = *sw ;
			Psw[1].old = Psw[1].new ;
			Psw[1].new = jamma_key_get( ( ( Uint16 )hi << 8 & 0xff00 ) + ( Uint8 )lo ) ;
			pad_read( 1 ) ;
			Psw[1].on = ~Psw[1].old & Psw[1].new ;
			Psw[1].off = Psw[1].old & ~Psw[1].new ;
		} else {
			sys_sw.old = sys_sw.new ;
			sys_sw.on = ~sys_sw.old & sys_sw.new ;
			sys_sw.off = sys_sw.old & ~sys_sw.new ;
			Psw[0].old = Psw[0].new ;
			Psw[0].on = ~Psw[0].old & Psw[0].new ;
			Psw[0].off = Psw[0].old & ~Psw[0].new ;
			Psw[1].old = Psw[1].new ;
			Psw[1].on = ~Psw[1].old & Psw[1].new ;
			Psw[1].off = Psw[1].old & ~Psw[1].new ;
		}
	} else {
		sw2 = in + 1024 ;
		ack = nlaJAMMAAcknowledgeIndex[2] ;
		sw2 += ack[NLA_JAMMA_COMMAND_SWITCH_READ] ;
		analog2 = sw2 ;
		analog2 += ack[NLA_JAMMA_COMMAND_ANALOG_READ] ;
		if( *analog2 == NLA_JAMMA_REPORT_OK ){
			Psw[0].a_x = 0 ;
			Psw[0].a_y = 0 ;
		}
		if( *sw2 == NLA_JAMMA_REPORT_OK ){
			sw2 ++ ;
			c = *sw2 ++ ;
			sys = ( Uint8 )c ;
			hi = *sw2 ++ ;
			lo = *sw2 ;
			Psw[0].old = Psw[0].new ;
			Psw[0].new = jamma_key_get( ( ( Uint16 )hi << 8 & 0xff00 ) + ( Uint8 )lo ) ;
			pad_read( 0 ) ;
			Psw[0].on = ~Psw[0].old & Psw[0].new ;
			Psw[0].off = Psw[0].old & ~Psw[0].new ;
		} else {
			sys = 0 ;
			Psw[0].old = Psw[0].new ;
			Psw[0].on = ~Psw[0].old & Psw[0].new ;
			Psw[0].off = Psw[0].old & ~Psw[0].new ;
		}
		if( *analog == NLA_JAMMA_REPORT_OK ){
			Psw[1].a_x = 0 ;
			Psw[1].a_y = 0 ;
		}
		if( *sw == NLA_JAMMA_REPORT_OK ){
			sw ++ ;
			c = *sw ++ ;
			sys2 = ( Uint8 )c ;
			hi = *sw ++ ;
			lo = *sw ;
			Psw[1].old = Psw[1].new ;
			Psw[1].new = jamma_key_get( ( ( Uint16 )hi << 8 & 0xff00 ) + ( Uint8 )lo ) ;
			pad_read( 1 ) ;
			Psw[1].on = ~Psw[1].old & Psw[1].new ;
			Psw[1].off = Psw[1].old & ~Psw[1].new ;
		} else {
			sys2 = 0 ;
			Psw[1].old = Psw[1].new ;
			Psw[1].on = ~Psw[1].old & Psw[1].new ;
			Psw[1].off = Psw[1].old & ~Psw[1].new ;
		}
		sys |= sys2 ;
		sys_sw.old = sys_sw.new ;
		sys_sw.new = sys ;
		sys_sw.on = ~sys_sw.old & sys_sw.new ;
		sys_sw.off = sys_sw.old & ~sys_sw.new ;
	}
}

/*==============================================================*/
/*			The I/O board's bits as the game's keys				*/
/*==============================================================*/
static Uint16 jamma_key_get( Uint16 sw )
{
	Uint16 key ;

	key = 0 ;
	if( sw & 0x8000 ) key = KEY_START ;
	if( sw & 0x4000 ) key |= KEY_SERVICE ;
	if( sw & 0x2000 ) key |= KEY_UP ;
	if( sw & 0x1000 ) key |= KEY_DOWN ;
	if( sw & 0x0800 ) key |= KEY_LEFT ;
	if( sw & 0x0400 ) key |= KEY_RIGHT ;
	if( sw & 0x0200 ) key |= KEY_LP ;
	if( sw & 0x0100 ) key |= KEY_MP ;
	if( sw & 0x0080 ) key |= KEY_HP ;
	if( sw & 0x0040 ) key |= KEY_LK ;
	if( sw & 0x0020 ) key |= KEY_MK ;
	if( sw & 0x0010 ) key |= KEY_HK ;
	return key ;
}
#endif

/****************************************************************/
/*			A held key repeats: after 36 frames it is given		*/
/*			again every 6										*/
/****************************************************************/
void CS_key_repeat( SW_WORK *kw )
{
	kw->repeat = 0 ;
	if( kw->old == kw->new ){
		kw->repeat_count ++ ;
		if( kw->repeat_count > 30 ){
			if( kw->repeat_count > 35 ){
				kw->repeat_count = 30 ;
				kw->repeat = kw->new ;
			}
		}
	} else kw->repeat_count = 0 ;
}

#ifdef TARGET_DC
/****************************************************************/
/*			Before the way out: the screen cleared, and a		*/
/*			network game given up to 30 seconds to close		*/
/****************************************************************/
void exit_wait( void )
{
	int i ;

	GameTransReset() ;
	SysTransReset2() ;
	screen_init() ;
	Work_init_all_all() ;
	bg_set( 0 ) ;
	Texture_Init() ;
	Palette_Init() ;
	if( Sys->cs_mode_flag == HOME_NETWORK ){
		i = 1800 ;
		while( -- i ){
			if( net_exit_ck() ) i = 1 ;
			nlWaitVSync() ;
		}
	}
}

/****************************************************************/
/*			Shut the libraries down and go back to the			*/
/*			console's own menu									*/
/****************************************************************/
void system_exit( void )
{
	net_close( net_hn ) ;
	net_finish() ;
	syStartGlobalDestructor() ;
	if( adxt != ( ADXT )-1 ) ADXT_Finish() ;
	if( adxf != ( ADXF )-1 ) ADXF_Finish() ;
	syCfgExit() ;
	gdFsFinish() ;
	pdExitPeripheral() ;
	pdKbdExit() ;
	nlExitSystem() ;
	syMallocFinish() ;
	syHwFinish() ;
	set_imask( 15 ) ;
	syBtExit() ;
}

/****************************************************************/
/*			Shut the libraries down (Sega's sg_dpldr calls it)	*/
/****************************************************************/
void sbExitSystem( void )
{
	net_close( net_hn ) ;
	net_finish() ;
	syStartGlobalDestructor() ;
	if( adxt != ( ADXT )-1 ) ADXT_Finish() ;
	if( adxf != ( ADXF )-1 ) ADXF_Finish() ;
	syCfgExit() ;
	gdFsFinish() ;
	pdExitPeripheral() ;
	pdKbdExit() ;
	nlExitSystem() ;
	syMallocFinish() ;
	syHwFinish() ;
	set_imask( 15 ) ;
}
#endif

/****************************************************************/
/*			The vertical blank: count the frame, (on the		*/
/*			Dreamcast) run the music stream and read the		*/
/*			controls											*/
/****************************************************************/
Sint32 VBlankInIrq( void )
{
	Sys->system_timer ++ ;
	vsync_count ++ ;
	if( SystemSleep ) SystemSleep -- ;
#ifdef TARGET_DC
	ADXT_ExecServer() ;
	pad_read() ;
#else
	if( !rom_dma_flag ) pdExecPeripheralServer() ;
	jamma_read() ;
#endif
	return 0 ;
}

#ifdef TARGET_DC
/****************************************************************/
/*			Set the system up: the hardware, the libraries,		*/
/*			the screen for the cable, the controls, the disc,	*/
/*			the console's settings, the clock and timer, the	*/
/*			interrupts, the card, the sound and the network		*/
/****************************************************************/
void system_init( void )
{
	Float work[129] ;
	int i ;
	Sint32 ret ;

	set_imask( 14 ) ;
	nlSetIntrStack( _ISTACK_END ) ;
	syHwInit() ;
	syMallocInit( ( void * )RAM_ADRS( 0x0c484020 ), 0x4800 ) ;
	switch( syCblCheck() ){
	case SYE_CBL_VGA :
		nlInitLibraryDC( 0, 0x80, 1 ) ;
		break ;
	case SYE_CBL_NTSC :
		nlInitLibraryDC( 9, 0x80, 1 ) ;
		break ;
	case SYE_CBL_PAL :
		nlInitLibraryDC( 19, 0x80, 1 ) ;
		break ;
	}
	nlSysSetTextureSize( 0x100000 ) ;
	set_imask( 14 ) ;
	syHwInit2() ;
	pdInitPeripheral( 0, peri_recv_buff, peri_send_buff ) ;
	pdKbdInit() ;
	set_imask( 0 ) ;
	nlSysMetricsInit() ;
	syStartGlobalConstructor() ;
	nlSysUseLatency2V() ;
	nlSysSetDirectListTypeLatency2V( 0 ) ;
	nlSysSetVertexBufferBaseAddress( ( void * )VERTEX_BUFF_ADRS ) ;
	nlSysCreatePunchBuffer( 0x10000 ) ;
	nlCreateVertexBuffer( 0, 0x4000, 0x24000, 0x4000 ) ;
	nlInitPrint() ;
	nlPrnIndentOn() ;
	nlSetBackColor( 0, 0, 0 ) ;
	nlSetBorderColor( 0 ) ;
	nlInitCommonTexture( common_tex_work, 0xc00, 0x1000 ) ;
	nlInitSprite( sprite_work, 0xc00, 0x1000 ) ;
	nlInitPalette( palette_work, 64 ) ;
	nlSpriteSetImaginaryScreenSize( 640.0f, 480.0f ) ;
	nlPaletteDirectMode( 1 ) ;
	nlSetPaletteMode( 0 ) ;
	nlInitMatrix( matrix_stack, 64 ) ;
	nlMatrixMode( 3 ) ;
	nlUnitMatrix() ;
	nlPerspective( 0x1d28, 1.3333334f, 0.3f, 12000.0f ) ;
	nlMatrixMode( 1 ) ;
	for( i = 0 ; i < 129 ; i ++ ) work[i] = 0.0f ;
	nlFogTableColor( 0x101010 ) ;
	nlFogDensity( 0xff09 ) ;
	adxt = ( ADXT )-1 ;
	adxf = ( ADXF )-1 ;
	ADXT_Init() ;
	for( i = 0x100 ; i > 0 ; i -- ){
		ret = gdFsInit( 8, gdfs_work, 0x400, gdfs_dirbuf ) ;
		if( ret == GDD_ERR_TRAYOPEND || ret == GDD_ERR_UNITATTENT ) system_exit() ;
		else if( ret == GDD_ERR_OK ) break ;
	}
	if( !i ) system_exit() ;
	gdFsEntryErrFuncAll( gd_err_func, NULL ) ;
	cfg_work = ( void * )CFG_WORK_ADRS ;
	syCfgInit( cfg_work ) ;
	syRtcInit() ;
	syTmrGenSetClock( 4 ) ;
	syTmrGenStart() ;
	nlObjPutInit() ;
	nlObjPutInitTexture() ;
	nlObjPutMvSetIntensity( 0xff ) ;
	nlObjPutMvSetMode( 2 ) ;
	nlDispStripInit() ;
	nlInitInterruptDC() ;
	nlSetIntrFunction( 1, VBlankInIrq ) ;
	nlSetIntrFunction( 0, vblank_func ) ;
	nlLightInit() ;
	nlLightMode( 0 ) ;
	nlLightSwitch( 0, 1 ) ;
	vms_init() ;
	sound_init() ;
	memset( &load_w, 0, sizeof( LOAD_CTRL ) ) ;
	net_info_init() ;
}
#else
/****************************************************************/
/*			The start-up: the hardware, the libraries, the		*/
/*			screen, the I/O boards, the backup data and the		*/
/*			sound; a bad backup or boot ROM stops here			*/
/****************************************************************/
void system_init( int test )
{
	Float work[129] ;
	int i ;
	volatile int wait ;
	int backup_err, eeprom_err ;

	set_imask( 14 ) ;
	syHwInit_NAOMI() ;
	nlaGetBootFlag() ;
	sys_flag = nlaGetSystemFlag() ;
	if( sys_flag->DisplayMode == NLA_DISPLAY_31K ) nlInitLibrary( 0, 0x80, 1 ) ;
	else nlInitLibrary( 9, 0x80, 1 ) ;
	nlSysSetTextureSize( 0x300000 ) ;
	set_imask( 14 ) ;
	syHwInit2() ;
	set_imask( 0 ) ;
	nlSysMetricsInit() ;
	nlSysUseLatency2V() ;
	nlSysSetDirectListTypeLatency2V( 0 ) ;
	nlSysSetVertexBufferBaseAddress( ( void * )VERTEX_BUFF_ADRS ) ;
	nlSysCreatePunchBuffer( 0x10000 ) ;
	nlCreateVertexBuffer( 0, 0x4000, 0x24000, 0x4000 ) ;
	nlSysSetTimeOutCount( 10, 0 ) ;
	nlInitPrint() ;
	nlPrnIndentOn() ;
	nlSetBackColor( 0, 0, 0 ) ;
	nlSetBorderColor( 0 ) ;
	nlInitCommonTexture( common_tex_work, 0xc00, 0x1000 ) ;
	nlInitSprite( sprite_work, 0xc00, 0x1000 ) ;
	nlInitPalette( palette_work, 64 ) ;
	nlSpriteSetImaginaryScreenSize( 640.0f, 480.0f ) ;
	nlPaletteDirectMode( 1 ) ;
	nlSetPaletteMode( 0 ) ;
	nlInitMatrix( matrix_stack, 64 ) ;
	nlMatrixMode( 3 ) ;
	nlUnitMatrix() ;
	nlPerspective( 0x1d28, 1.3333334f, 0.3f, 12000.0f ) ;
	nlMatrixMode( 1 ) ;
	for( i = 0 ; i < 129 ; i ++ ) work[i] = 0.0f ;
	nlFogTableColor( 0x101010 ) ;
	nlFogDensity( 0xff09 ) ;
	nlSetFontSize( 16, 16 ) ;
	if( !test ){
		nlLocate( 12, 14 ) ;
		nlPrintf( "LOADING GAME NOW...\n" ) ;
	} else {
		nlLocate( 8, 10 ) ;
		nlPrintf( "LOADING GAME TEST NOW...\n" ) ;
	}
	nlWaitVSync() ;
	wait = 2000000 ;
	while( wait -- ) ;
	nlSetFontSize( 8, 8 ) ;
	set_imask( 14 ) ;
	pdInitPeripheral( 0, peri_recv_buff, peri_send_buff ) ;
	nlaInitSystem() ;
	nlaJAMMAInit() ;
	nlaJAMMACreditInit() ;
	jamma_cnt = nlaJAMMANodes ;
	if( !jamma_cnt ) jamma_err = 1 ;
	else {
		jamma_err = 0 ;
		nlaJAMMASetPrimaryNode( 1 ) ;
		if( jamma_cnt >= 2 ){
			if( nlaJAMMAInfo[1].Switch[0] < 1 || nlaJAMMAInfo[1].Switch[1] < 12 || nlaJAMMAInfo[1].Coin < 2 ) jamma_err = 2 ;
			if( nlaJAMMAInfo[2].Switch[0] < 2 || nlaJAMMAInfo[2].Switch[1] < 12 || nlaJAMMAInfo[2].Coin < 2 ) jamma_err = 2 ;
		} else if( nlaJAMMAInfo[1].Switch[0] < 2 || nlaJAMMAInfo[1].Switch[1] < 12 || nlaJAMMAInfo[1].Coin < 2 ) jamma_err = 2 ;
	}
	set_imask( 0 ) ;
	if( test ) nlaInTestMode() ;
	nlaROMTypeSet( 1, 0 ) ;
	credit_conf = nlaGetCreditConf() ;
	nlaGetCreditData( &credit_info ) ;
	backup_err = backup_init() ;
	eeprom_err = sys_set_load() ;
	if( backup_err || eeprom_err ){
		nlSetFontSize( 16, 16 ) ;
		nlLocate( 2, 16 ) ;
		if( backup_err && eeprom_err ) nlPrintf( "BACKUP RAM AND EEPROM ERROR.\n" ) ;
		else if( backup_err ) nlPrintf( "BACKUP RAM ERROR.\n" ) ;
		else nlPrintf( "EEPROM ERROR.\n" ) ;
		nlWaitVSync() ;
		wait = 2000000 ;
		while( wait -- ) ;
		while( 1 ) ;
	}
	nlSetFontSize( 16, 16 ) ;
	if( !nlaCheckReleaseBootROM() ){
		nlLocate( 16, 14 ) ;
		nlPrintf( "WARNNING !!\n" ) ;
		nlLocate( 2, 16 ) ;
		nlPrintf( "THIS BOOT ROM IS NOT A REGULAR ROM.\n" ) ;
		nlWaitVSync() ;
		wait = 2000000 ;
		while( wait -- ) ;
		while( 1 ) ;
	}
	nlDispStripInit() ;
	nlInitInterrupt() ;
	nlSetIntrFunction( 1, VBlankInIrq ) ;
	nlSetIntrFunction( 0, vblank_func ) ;
	wait = 2000000 ;
	while( wait -- ) ;
	sound_init() ;
	syTmrGenSetClock( 4 ) ;
	syTmrGenStart() ;
	vms_init() ;
	nlObjPutInit() ;
	nlObjPutInitTexture() ;
	nlObjPutMvSetIntensity( 0xff ) ;
	nlObjPutMvSetMode( 2 ) ;
	nlLightInit() ;
	nlLightMode( 0 ) ;
	nlLightSwitch( 0, 1 ) ;
	nlObjPutMvInit( 0x80 ) ;
	nlObjPutMvSetMode( 1 ) ;
	load_speed_set() ;
	play_sec = 0 ;
	tmr_last = 0 ;
}
#endif

#ifdef TARGET_DC
/****************************************************************/
/****************************************************************/
void system_init2( void )
{
	unk_8C3328F8 = 0 ;
}

/****************************************************************/
/*			The reset keys (A, B, X and Y held, START pressed)	*/
/*			or the network's: in the attract (game 0) ask for	*/
/*			the way out, in a game (1) go back to the attract	*/
/****************************************************************/
int CS_SoftResetCheck( int game )
{
	int ret ;
	SW_WORK *kw ;
	SW_WORK *last ;
	int i ;

	ret = 0 ;
	if( net_exit_flag ) goto end ;
	if( Sys->vm_busy_flag ) goto end ;
	for( kw = &Psw[0], last = &Psw[2] ; kw < last ; kw ++ ){
		if( ( ( kw->new & ( KEY_LK | KEY_MK | KEY_LP | KEY_MP ) ) == ( KEY_LK | KEY_MK | KEY_LP | KEY_MP )
			&& ( kw->on & KEY_START ) ) || kbd_reset_ck() ){
			ret = 1 ;
			switch( game ){
			case 0 :
				CS_ResetReq = 1 ;
				goto end ;
			case 1 :
				if( Sys->cs_mode_flag != HOME_NETWORK ) CS_SoftReset( 1 ) ;
				else {
					CS_SoftReset( 1 ) ;
					SystemSleep = 0 ;
					i = 1800 ;		/* half a minute for the network to let go */
					while( -- i ){
						if( net_exit_ck() ){
							SystemSleep = 30 ;
							GameTransReset() ;
							goto end ;
						}
						nlWaitVSync() ;
					}
					system_exit() ;
				}
				goto end ;
			}
		}
	next : ;	/* nothing jumps here */
	}
end:
	net_exit_flag = 0 ;
	return ret ;
}

/****************************************************************/
/*			Back to the attract: the tasks, the screen, the		*/
/*			loading, the sound and the pads' shaking stop		*/
/****************************************************************/
void CS_SoftReset( int trans )
{
	SystemSleep = 30 ;
	Sys->game_status = PLAY_DEMO ;
	Sys->r_no_0 = 1 ;
	Sys->r_no_1 = 0 ;
	Sys->r_no_2 = 0 ;
	Sys->r_no_3 = 0 ;
	Sys->r_no_4 = 0 ;
	Sys->r_no_5 = 0 ;
	Sys->r_no_6 = 0 ;
	Sys->r_no_7 = 0 ;
	Sys->next_demo_no = 5 ;
	Sys->demo_init_load = 0 ;
	Sys->demo_loop_cnt = 0 ;
	Sys->demo_rank_type = 0 ;
	Sys->demo_rank_cnt = 0 ;
	load_init() ;
	GameTransReset() ;
	SysTransReset2() ;
	screen_init() ;
	Work_init_all_all() ;
	bg_set( 0 ) ;
	CS_ConfigSet() ;
	sdStreamStopN() ;
	sound_all_off() ;
	Vib_stop() ;
	nwInit_WorkSoftReset() ;
	Texture_Init() ;
	Palette_Init() ;
}

/****************************************************************/
/*			The home options' defaults, and the console's		*/
/*			sound mode											*/
/****************************************************************/
void option_init( void )
{
	Sint32 mode ;

	CS_Option_Work = option_def ;
	CS_Adjust_X = 0.0f ;
	CS_Adjust_Y = 0.0f ;
	syCfgGetSoundMode( &mode ) ;
	CS_Option_Work.sound_type = mode ^ 1 ;
	if( CS_Option_Work.sound_type ) stereo_set( 1 ) ;
	else stereo_set( 0 ) ;
	CS_ConfigSet() ;
	memcpy( &CS_Groove_Work[0], &edit_groove_def, sizeof( CS_Groove_Work ) ) ;
	memcpy( &CS_Groove_Work[1], &edit_groove_def, sizeof( CS_Groove_Work ) ) ;
	memcpy( chr_open_bit, chr_open_def, sizeof( chr_open_bit ) ) ;
	memcpy( col_open_bit, col_open_def, sizeof( col_open_bit ) ) ;
	memcpy( EditColor, col_edit_pal_def, sizeof( EditColor ) ) ;
	memcpy( PlayerName, pl_name_code, sizeof( PlayerName ) ) ;
	memcpy( quick_msg, quick_msg_def, sizeof( quick_msg ) ) ;
}

/****************************************************************/
/*			The sound option to the console's settings and		*/
/*			the sound											*/
/****************************************************************/
void option_sound_set( void )
{
	Sint32 mode ;

	if( CS_Option_Work.sound_type ) mode = SYD_CFG_STEREO ;
	else mode = SYD_CFG_MONO ;
	syCfgSetSoundMode( mode ) ;
	if( CS_Option_Work.sound_type ) stereo_set( 1 ) ;
	else stereo_set( 0 ) ;
}

/****************************************************************/
/*			Move the picture to the option's screen position	*/
/****************************************************************/
void AdjustScreen( void )
{
	if( CS_Option_Work.adjust_x != CS_Adjust_X || CS_Option_Work.adjust_y != CS_Adjust_Y ){
		CS_Adjust_X = CS_Option_Work.adjust_x ;
		CS_Adjust_Y = CS_Option_Work.adjust_y ;
		nlSetWindowSize( 0.0f, 0.0f, 640.0f, 480.0f ) ;
		nlSetBackColor( 0, 0, 0 ) ;
		nlWaitVSync() ;
		nlSetWindowSize( 0.0f, 0.0f, 640.0f, 480.0f ) ;
		nlSetBackColor( 0, 0, 0 ) ;
		nlWaitVSync() ;
		nlSetWindowSize( CS_Adjust_X, CS_Adjust_Y, 640.0f, 480.0f ) ;
	}
}

/*==============================================================*/
/*			A disc error: an opened door or a changed disc		*/
/*			asks for the way out								*/
/*==============================================================*/
static void gd_err_func( void *obj, Sint32 err )
{
	if( err == GDD_ERR_TRAYOPEND || err == GDD_ERR_UNITATTENT ) CS_ResetReq = 1 ;
}

/****************************************************************/
/*			Each frame, ask the drive for its state or read		*/
/*			the answer: an open door or no disc asks for the	*/
/*			way out												*/
/****************************************************************/
void gd_door_ck( void )
{
	Sint32 ret ;

	if( !gd_drv_req ){
		ret = gdFsReqDrvStat() ;
		if( ret == GDD_ERR_OK ) gd_drv_req = 1 ;
		if( ret == GDD_ERR_TRAYOPEND || ret == GDD_ERR_UNITATTENT ) CS_ResetReq = 1 ;
	} else {
		gd_sys_hn = gdFsGetSysHn() ;
		ret = gdFsGetStat( gd_sys_hn ) ;
		if( ret != GDD_STAT_BUSY ) gd_drv_req = 0 ;
		ret = gdFsGetDrvStat() ;
		if( ret == GDD_DRVSTAT_OPEN || ret == GDD_DRVSTAT_NODISC ) CS_ResetReq = 1 ;
	}
}
#else
/****************************************************************/
/*			The test button: start the test menu's task			*/
/****************************************************************/
int test_sw_ck( void )
{
	int ret = 0 ;

	if( ( sys_sw.new & 0x80 ) || ( board_sw.new & 0x10 ) ){
		SystemSleep = 3 ;
		Sys->game_status = PLAY_TEST ;
		Sys->r_no_0 = 3 ;
		Sys->r_no_1 = 0 ;
		Sys->r_no_2 = 0 ;
		Sys->r_no_3 = 0 ;
		Sys->r_no_4 = 0 ;
		Sys->r_no_5 = 0 ;
		Sys->r_no_6 = 0 ;
		sdStreamStopN() ;
#ifdef TARGET_US
		sound_all_off() ;
#endif
		ret = 1 ;
	}
	return ret ;
}

/****************************************************************/
/*			Go to the boot ROM's test menu						*/
/****************************************************************/
void test_mode_jump( void )
{
	volatile int i ;

	nlSetFontSize( 16, 16 ) ;
	nlLocate( 8, 10 ) ;
	nlPrintColor( -1 ) ;
	nlSetBackColor( 0, 0, 0 ) ;
	nlPrintf( "LOADING TEST MODE NOW...\n" ) ;
	nlWaitVSync() ;
	nlWaitVSync() ;
	nlInitInterrupt() ;
	nlSetIntrFunction( 1, NULL ) ;
	i = 16500000 ;
	while( i -- ) ;
	nlaJumpTestMode() ;
}

/****************************************************************/
/* both start buttons and the first side's light punch held with the service switch clears the
   book-keeping */
void book_clear_ck( void )
{
	if( ( Psw[0].new & KEY_START ) && ( Psw[1].new & KEY_START )
	 && ( Psw[0].new & KEY_LP ) && ( board_sw.new & 0x20 ) ){
		book.coin_all = 0 ;
		book.service_all = 0 ;
		book.play_all = 0 ;
		book.coin = 0 ;
		book.service = 0 ;
		book.play = 0 ;
		book.play_time = 0 ;
		book_save = 1 ;
	}
}

/****************************************************************/
void book_count_clear( void )
{
	book.coin = 0 ;
	book.service = 0 ;
	book.play = 0 ;
	book.play_time = 0 ;
	book_save = 1 ;
}

/****************************************************************/
/*			Count a game played									*/
/****************************************************************/
void book_play_add( void )
{
	book.play ++ ;
	book.play_all ++ ;
	book_save = 1 ;
}

/****************************************************************/
/*			Count the coins and service credits put in since	*/
/*			the last frame, and save the book-keeping			*/
/****************************************************************/
void book_coin_ck( void )
{
	NLA_BACKUP_BANK bank ;

	nlaGetBackupData( &bank ) ;
	if( coin_old != bank.credit.TotalCoin ){
		book.coin += bank.credit.TotalCoin - coin_old ;
		book.coin_all += bank.credit.TotalCoin - coin_old ;
		coin_old = bank.credit.TotalCoin ;
		book_save = 1 ;
	}
	if( service_old != bank.credit.ServiceCredit ){
		book.service += bank.credit.ServiceCredit - service_old ;
		book.service_all += bank.credit.ServiceCredit - service_old ;
		service_old = bank.credit.ServiceCredit ;
		book_save = 1 ;
	}
	nlaUpdateSystemBackup() ;
	if( book_save ){
		nlaUpdateUserBackup() ;
		if( book_save == 1 ){
			if( credit_conf->CoinFlag != NLA_FREEPLAY ) CreditSd( 0 ) ;
		}
	}
	book_save = 0 ;
}

/*==============================================================*/
/*			The book-keeping in the backup memory: start it		*/
/*			again if it is new or not the game's; 1 if the		*/
/*			memory can't be used								*/
/*==============================================================*/
static int backup_init( void )
{
	NLA_BACKUP_BANK bank ;
	int ret ;

	book.id = 0 ;
	ret = nlaInitUserBackup( 32, ( char * )&book ) ;
	if( ret == -1 ) return 1 ;
	if( ret == 3 || book.id != BOOK_ID ){
		book.id = BOOK_ID ;
		book.coin_all = 0 ;
		book.service_all = 0 ;
		book.play_all = 0 ;
		book.coin = 0 ;
		book.service = 0 ;
		book.play = 0 ;
		book.play_time = 0 ;
		nlaUpdateUserBackup() ;
	}
	book_save = 0 ;
	nlaGetBackupData( &bank ) ;
	coin_old = bank.credit.TotalCoin ;
	service_old = bank.credit.ServiceCredit ;
	return 0 ;
}

/* the settings, copied a member at a time */
#define SYS_SET_COPY( dst, src )	\
	( dst )->id = ( src )->id ; ( dst )->country = ( src )->country ;	\
	( dst )->stereo = ( src )->stereo ; ( dst )->demo_sound_half = ( src )->demo_sound_half ;	\
	( dst )->cont_enable = ( src )->cont_enable ; ( dst )->difficulty = ( src )->difficulty ;	\
	( dst )->damage_level = ( src )->damage_level ; ( dst )->time_speed = ( src )->time_speed ;	\
	( dst )->game_speed = ( src )->game_speed ; ( dst )->vms_mode = ( src )->vms_mode ;	\
	( dst )->event_flag = ( src )->event_flag ; ( dst )->no_challenge_flag = ( src )->no_challenge_flag ;	\
	( dst )->battle_type = ( src )->battle_type ; ( dst )->pass_lv = ( src )->pass_lv ; ( dst )->unk_11 = ( src )->unk_11 ;

/* the settings out of sys_set */
#define CONF_SET()	\
	conf_country = sys_set.country ; conf_stereo = sys_set.stereo ;	\
	conf_demo_sound_half = sys_set.demo_sound_half ; conf_cont_enable = sys_set.cont_enable ;	\
	conf_difficulty = sys_set.difficulty ; conf_damage_level = sys_set.damage_level ;	\
	conf_time_speed = sys_set.time_speed ; conf_game_speed = sys_set.game_speed ;	\
	conf_vms_mode = sys_set.vms_mode ; conf_event_flag = sys_set.event_flag ;	\
	conf_no_challenge_flag = sys_set.no_challenge_flag ; conf_battle_type = sys_set.battle_type ;	\
	conf_pass_lv = sys_set.pass_lv ; unk_0C1D4351 = sys_set.unk_11 ;

static const SYS_SET sys_set_tbl[8] = {
	{ BOOK_ID, 0, 1, 0, 1, 1, 1, 1, 2 },
	{ BOOK_ID, 1, 1, 0, 1, 1, 1, 1, 2 },
	{ BOOK_ID, 2, 1, 0, 1, 1, 1, 1, 2 },
	{ BOOK_ID, 3, 1, 0, 1, 3, 1, 1, 2 },
	{ BOOK_ID, 4, 1, 0, 1, 1, 1, 1, 2 },
	{ BOOK_ID, 5, 1, 0, 1, 1, 1, 1, 2 },
	{ BOOK_ID, 6, 1, 0, 1, 1, 1, 1, 2 },
	{ BOOK_ID, 7, 1, 0, 1, 1, 1, 1, 2 },
} ;

/*==============================================================*/
/*			The settings of the country the board is set to		*/
/*==============================================================*/
static void sys_set_init( void )
{
	const SYS_SET *tbl = &sys_set_tbl[sys_flag->Country] ;

	SYS_SET_COPY( &sys_set, tbl )
	CONF_SET()
}

/****************************************************************/
void sys_set_get( SYS_SET *set )
{
	const SYS_SET *tbl = &sys_set_tbl[sys_flag->Country] ;

	SYS_SET_COPY( set, tbl )
}

/****************************************************************/
/*			Set the settings again, and wait with the			*/
/*			interrupts off while they are written				*/
/****************************************************************/
void sys_set_save( void )
{
	volatile int i ;
	int mask ;

	sys_set_init() ;
	mask = get_imask() ;
	set_imask( 14 ) ;
	nlaUpdateUserEEPROM() ;
	i = 20000000 ;
	while( i -- ) ;
	set_imask( mask ) ;
}

/****************************************************************/
/*			Read the settings from the EEPROM; start them		*/
/*			again if they are new, another game's or out of		*/
/*			range												*/
/****************************************************************/
int sys_set_load( void )
{
	int err ;
	int ret ;

	err = 0 ;
	sys_set.id = 0 ;
	ret = nlaInitUserEEPROM( 20, ( char * )&sys_set ) ;
	if( ret == 3 || sys_set.id != BOOK_ID || sys_set.country != sys_flag->Country ) err = 1 ;
	else {
		CONF_SET()
		if( conf_country < 0 || conf_country >= 5 ) err = 1 ;
		if( conf_stereo < 0 || conf_stereo >= 2 ) err = 1 ;
		if( conf_demo_sound_half < 0 || conf_demo_sound_half >= 2 ) err = 1 ;
		if( conf_cont_enable < 0 || conf_cont_enable >= 2 ) err = 1 ;
		if( conf_difficulty < 0 || conf_difficulty >= 8 ) err = 1 ;
		if( conf_damage_level < 0 || conf_damage_level >= 4 ) err = 1 ;
		if( conf_time_speed < 0 || conf_time_speed >= 4 ) err = 1 ;
		if( conf_game_speed < 0 || conf_game_speed >= 5 ) err = 1 ;
		if( conf_vms_mode < 0 || conf_vms_mode >= 3 ) err = 1 ;
		if( conf_event_flag < 0 || conf_event_flag >= 2 ) err = 1 ;
		if( conf_no_challenge_flag < 0 || conf_no_challenge_flag >= 2 ) err = 1 ;
		if( conf_battle_type < 0 || conf_battle_type >= 4 ) err = 1 ;
		if( conf_pass_lv < 0 || conf_pass_lv >= 4 ) err = 1 ;
	}
	if( err ) sys_set_save() ;
	return 0 ;
}

/*==============================================================*/
/*			Print a list of messages, up to the one whose x		*/
/*			is below 0											*/
/*==============================================================*/
static void msg_disp( const MES_WORK *msg )
{
	while( msg->x >= 0 ){
		FontPut( msg, 0.9f ) ;
		msg ++ ;
	}
}

static const MES_WORK title_jpn[] = {
	{ 176, 128, 1, "     CAPCOM VS SNK 2" },
	{ 176, 160, 1, "MILLIONAIRE FIGHTING 2001" },
	{ 176, 192, 1, "       0 1 0 7 0 5" },
	{ 176, 224, 1, "        J A P A N" },
	{ -1 }
} ;

static const MES_WORK title_usa[] = {
	{ 176, 128, 2, "     CAPCOM VS SNK 2" },
	{ 176, 160, 2, "MARK OF THE MILLENNIUM 2001" },
#ifdef TARGET_US
	{ 176, 192, 2, "       0 1 0 8 0 4" },
#else
	{ 176, 192, 2, "       0 1 0 7 0 5" },
#endif
	{ 176, 224, 2, "          U S A" },
	{ -1 }
} ;

static const MES_WORK title_asia[] = {
	{ 176, 128, 5, "     CAPCOM VS SNK 2" },
	{ 176, 160, 5, "MARK OF THE MILLENNIUM 2001" },
#ifdef TARGET_US
	{ 176, 192, 5, "       0 1 0 8 0 4" },
#else
	{ 176, 192, 5, "       0 1 0 7 0 5" },
#endif
	{ 176, 224, 5, "         A S I A" },
	{ -1 }
} ;

static const MES_WORK title_euro[] = {
	{ 176, 128, 6, "     CAPCOM VS SNK 2" },
	{ 176, 160, 6, "MARK OF THE MILLENNIUM 2001" },
#ifdef TARGET_US
	{ 176, 192, 6, "       0 1 0 8 0 4" },
#else
	{ 176, 192, 6, "       0 1 0 7 0 5" },
#endif
	{ 176, 224, 6, "         E U R O" },
	{ -1 }
} ;

static const MES_WORK warning_jpn[] = {
	{ 272, 64, 1, "WARNING" },
	{ 64, 112, 1, "This game is for use in Japan only." },
	{ 64, 144, 1, "Sales, export or operation outside this" },
	{ 64, 176, 1, "country may be construed as " },
	{ 64, 208, 1, "copyright and trademark infringement " },
	{ 64, 240, 1, " and is strictly prohibited." },
	{ 64, 272, 1, "Violators are subject to severe penalties" },
	{ 64, 304, 1, "and will be prosecuted to the full extent " },
	{ 64, 336, 1, "of the law." },
	{ -1 }
} ;

static const MES_WORK warning_usa[] = {
	{ 272, 64, 2, "WARNING" },
	{ 64, 112, 2, "This game is for use in the United States of" },
	{ 64, 144, 2, "America and Canada only." },
	{ 64, 176, 2, "Sales, export or operation outside these" },
	{ 64, 208, 2, "countries may be construed as copyright and" },
	{ 64, 240, 2, "trademark infringement and is strictly" },
	{ 64, 272, 2, "prohibited." },
	{ 64, 304, 2, "Violators are subject to severe penalties" },
	{ 64, 336, 2, "and will be prosecuted to the full extent" },
	{ 64, 368, 2, "of the law." },
	{ -1 }
} ;

static const MES_WORK warning_euro[] = {
	{ 272, 64, 6, "WARNING" },
	{ 64, 112, 6, "This game is for use in the European " },
	{ 64, 144, 6, "countries only." },
	{ 64, 176, 6, "Sales, export or operation outside these" },
	{ 64, 208, 6, "countries may be construed as copyright and" },
	{ 64, 240, 6, "trademark infringement and is strictly" },
	{ 64, 272, 6, "prohibited." },
	{ 64, 304, 6, "Violators are subject to severe penalties" },
	{ 64, 336, 6, "and will be prosecuted to the full extent" },
	{ 64, 368, 6, "of the law." },
	{ -1 }
} ;

static const MES_WORK warning_asia[] = {
	{ 272, 64, 5, "WARNING" },
	{ 64, 112, 5, "This game is for use in the South-East Asia " },
	{ 64, 144, 5, " countries only." },
	{ 64, 176, 5, "Sales, export or operation outside these" },
	{ 64, 208, 5, "countries may be construed as copyright and" },
	{ 64, 240, 5, "trademark infringement and is strictly" },
	{ 64, 272, 5, "prohibited." },
	{ 64, 304, 5, "Violators are subject to severe penalties" },
	{ 64, 336, 5, "and will be prosecuted to the full extent" },
	{ 64, 368, 5, "of the law." },
	{ -1 }
} ;

static const MES_WORK *title_tbl[8] = {
	title_jpn, title_usa, title_euro, title_asia, title_jpn, title_jpn, title_jpn, title_jpn
} ;

static const MES_WORK *warning_tbl[8] = {
	warning_jpn, warning_usa, warning_euro, warning_asia, warning_jpn, warning_jpn, warning_jpn, warning_jpn
} ;

/* the build date as a number: never called, so SHC leaves it out and only its data is left */
static const char month_str[] = "JanFebMarAprMayJunJulAugSepOctNovDec" ;
#ifdef TARGET_US
static const char date_str[] = "Aug 03 2001" ;
#else
static const char date_str[] = "Jul 05 2001" ;
#endif
static char ver_str[12] ;

static void ver_str_set( void )
{
	int i ;

	for( i = 0 ; i < 11 ; i ++ ){
		if( month_str[i * 3] == date_str[0] && month_str[i * 3 + 1] == date_str[1]
		 && month_str[i * 3 + 2] == date_str[2] ) break ;
	}
	sprintf( ver_str, "%02d", i + 1 ) ;
}

/****************************************************************/
/*			The screens shown at start-up: the title and the	*/
/*			country's warning, each for three seconds or		*/
/*			until a button is pressed; an I/O board that is		*/
/*			missing or too small stops the game here			*/
/****************************************************************/
void warning_disp( void )
{
	const MES_WORK *msg ;
	int i ;

	Palette_Init() ;
	Texture_Init() ;
	if( !jamma_err ){
		nlWaitVSync() ;
		book_clear_ck() ;
		nlWaitVSync() ;
	}
	i = 180 ;
	msg = title_tbl[sys_flag->Country] ;
	do {
		if( test_sw_ck() ) test_mode_jump() ;
		msg_disp( msg ) ;
		nlWaitVSync() ;
		i -- ;
		if( Psw[0].new & KEY_BUTTON ) i = 0 ;
	} while( i ) ;
	if( jamma_err == 1 ){
		while( 1 ){
			if( test_sw_ck() ) test_mode_jump() ;
			nlSetFontSize( 16, 16 ) ;
			nlPrintColor( 0xffff0000 ) ;
			nlLocate( 18, 10 ) ;
			nlPrintf( "ERROR." ) ;
			nlLocate( 9, 12 ) ;
			nlPrintf( "JAMMA I/O BOARD NOT FOUND." ) ;
			nlWaitVSync() ;
		}
	}
	if( jamma_err == 2 ){
		while( 1 ){
			if( test_sw_ck() ) test_mode_jump() ;
			nlSetFontSize( 16, 16 ) ;
			nlPrintColor( 0xffff0000 ) ;
			nlLocate( 18, 10 ) ;
			nlPrintf( "ERROR." ) ;
			nlLocate( 6, 12 ) ;
			nlPrintf( "JAMMA I/O BOARD(S) DON'T HAVE\n" ) ;
			nlPrintf( "ENOUGH SWITCHES OR FUNCTIONS." ) ;
			nlWaitVSync() ;
		}
	}
	i = 180 ;
	msg = warning_tbl[sys_flag->Country] ;
	do {
		if( test_sw_ck() ) test_mode_jump() ;
		msg_disp( msg ) ;
		nlWaitVSync() ;
		i -- ;
		if( Psw[0].new & KEY_BUTTON ) i = 0 ;
	} while( i ) ;
}

/****************************************************************/
/*			The I/O boards' error counts, to watch for a bad	*/
/*			connection											*/
/****************************************************************/
void jamma_err_init( void )
{
	int i ;

	jamma_err_timer = 3600 ;
	for( i = 0 ; i < 8 ; i ++ ){
		jamma_err_cnt1[i] = nlaJAMMAAcknowError[1][i] ;
		if( jamma_cnt == 2 ) jamma_err_cnt2[i] = nlaJAMMAAcknowError[2][i] ;
	}
}

/****************************************************************/
/*			A minute after the start, too many new errors		*/
/*			stop the game with a message						*/
/****************************************************************/
void jamma_err_ck( void )
{
	int i ;
	int err ;

	if( !jamma_err_timer ) return ;
	jamma_err_timer -- ;
	if( jamma_err_timer ) return ;
	for( i = 0 ; i < 8 ; i ++ ){
		err = 0 ;
		if( nlaJAMMAAcknowError[1][i] - jamma_err_cnt1[i] > 720 ) err = 1 ;
		if( jamma_cnt == 2 ){
			if( nlaJAMMAAcknowError[2][i] - jamma_err_cnt2[i] > 720 ) err = 1 ;
		}
		if( err ){
			nlSetBackColor( 0, 0, 0 ) ;
			for( ;; ){
				if( test_sw_ck() ) test_mode_jump() ;
				nlSetFontSize( 16, 16 ) ;
				nlPrintColor( 0xffff0000 ) ;
				nlLocate( 18, 10 ) ;
				nlPrintf( "ERROR." ) ;
				nlLocate( 11, 12 ) ;
				nlPrintf( " JAMMA I/O BOARD(S)\n" ) ;
				nlPrintf( "BAD CONNECTION ERROR." ) ;
				nlWaitVSync() ;
			}
		}
	}
}

/****************************************************************/
/*			A side can start: in free play always, which		*/
/*			counts a game, else when it has the credits			*/
/****************************************************************/
Sint8 credit_enough_ck( int side, int cont )
{
	int ret = 0 ;

	if( credit_conf->CoinFlag == NLA_FREEPLAY ){
		ret = 1 ;
		ret <<= side ;
		book_play_add() ;
	} else if( nlaCheckCreditEnough( side, cont ) ) ret = 1 << side ;
	return ret ;
}

/****************************************************************/
/*			The credit display: "CREDIT(S) n" and the coins		*/
/*			towards the next credit, for each side that has		*/
/*			its own credits; nothing in free play				*/
/****************************************************************/
void credit_str_set( void )
{
	char *s ;

	nlaGetCreditData( &credit_info ) ;
	if( credit_conf->CoinFlag != NLA_FREEPLAY ){
		s = credit_str1 ;
		s += sprintf( s, "CREDIT(S) " ) ;
		if( !credit_info.Player[0].Credit ){
			if( credit_info.Player[0].BaseRate != 1 ){
				if( credit_info.Player[0].Remain ) s += sprintf( s, "%1d/%1d", credit_info.Player[0].Remain, credit_info.Player[0].BaseRate ) ;
				else s += sprintf( s, "0/%1d", credit_info.Player[0].BaseRate ) ;
			} else s += sprintf( s, "0" ) ;
		} else {
			s += sprintf( s, "%1d ", credit_info.Player[0].Credit ) ;
			if( credit_info.Player[0].BaseRate != 1 && credit_info.Player[0].Remain ){
				s += sprintf( s, "%1d/%1d", credit_info.Player[0].Remain, credit_info.Player[0].BaseRate ) ;
			}
		}
		*s = 0 ;
		if( !credit_conf->ChuteType ) return ;
		s = credit_str2 ;
		s += sprintf( s, "CREDIT(S) " ) ;
		if( !credit_info.Player[1].Credit ){
			if( credit_info.Player[1].BaseRate != 1 ){
				if( credit_info.Player[1].Remain ) s += sprintf( s, "%1d/%1d", credit_info.Player[1].Remain, credit_info.Player[1].BaseRate ) ;
				else s += sprintf( s, "0/%1d", credit_info.Player[1].BaseRate ) ;
			} else s += sprintf( s, "0" ) ;
		} else {
			s += sprintf( s, "%1d ", credit_info.Player[1].Credit ) ;
			if( credit_info.Player[1].BaseRate != 1 && credit_info.Player[1].Remain ){
				s += sprintf( s, "%1d/%1d", credit_info.Player[1].Remain, credit_info.Player[1].BaseRate ) ;
			}
		}
		*s = 0 ;
	}
}

static Uint32 tmr_now ;	/* the timer's count this frame */

/****************************************************************/
/*			The time the game has run, from the timer: a		*/
/*			minute in the book-keeping every 60 seconds			*/
/****************************************************************/
void play_time_ck( void )
{
	tmr_now = syTmrGenGetCount() ;
	if( tmr_now - tmr_last >= 0xbebc ){
		tmr_last = tmr_now ;
		play_sec ++ ;
		if( play_sec >= 60 ){
			play_sec = 0 ;
			book.play_time ++ ;
			book_save = -1 ;
		}
	}
}

/****************************************************************/
Sint8 conf_pass_lv_get( Sint8 no )
{
	Sint8 ret ;

	ret = conf_pass_lv ;
	return ret ;
}
#endif

#ifdef TARGET_DC
/****************************************************************/
/*			The data kept in memory from the start: the			*/
/*			system sprites and font, the common pictures and	*/
/*			models												*/
/****************************************************************/
void sys_data_load( void )
{
	file_load_reloc( FILE_DEBUG, sys_spr_thd ) ;
	file_load_reloc( FILE_FONT, sys_font_thd ) ;
	file_load( FILE_DM05TEX, ( void * )COMMON_TEX_ADRS, 1 ) ;
	file_load( FILE_DM05POL, ( void * )COMMON_OBJ_ADRS, 1 ) ;
	file_load( FILE_DM18TEX, ( void * )JOIN_TEX_ADRS, 1 ) ;
	file_load( FILE_DM18POL, ( void * )JOIN_OBJ_ADRS, 1 ) ;
	obj_file_reloc( ( void * )JOIN_OBJ_ADRS, ( Uint8 * )JOIN_TEX_ADRS ) ;
	file_load( FILE_DM07TEX, ( void * )FADE_TEX_ADRS, 1 ) ;
	file_load( FILE_DM07POL, ( void * )FADE_OBJ_ADRS, 1 ) ;
	obj_file_reloc( ( void * )FADE_OBJ_ADRS, ( Uint8 * )FADE_TEX_ADRS ) ;
	com_data_init() ;
}
#else
/* every file in the ROM, by number */
const FILE_DATA stream_tbl[369] = {
	{ 0x00800000, 0xf7e0 }, { 0x0080f7e0, 0x20020 },
	{ 0x0082f800, 0x20020 }, { 0x0084f820, 0x1940 },
	{ 0x00851160, 0xdd200 }, { 0x0092e360, 0x57620 },
	{ 0x00985980, 0x4da0 }, { 0x0098a720, 0x6460 },
	{ 0x00990b80, 0x42a0 }, { 0x00994e20, 0x2540 },
	{ 0x00997360, 0x25c0 }, { 0x00999920, 0x115c0 },
	{ 0x009aaee0, 0x4aea0 }, { 0x009f5d80, 0x34380 },
	{ 0x00a2a100, 0x1a3ea0 }, { 0x00bcdfa0, 0x15260 },
	{ 0x00be3200, 0x11580 }, { 0x00bf4780, 0x1a920 },
	{ 0x00c0f0a0, 0x12d80 }, { 0x00c21e20, 0x15aa0 },
	{ 0x00c378c0, 0x12160 }, { 0x00c49a20, 0x18380 },
	{ 0x00c61da0, 0x16680 }, { 0x00c78420, 0x15480 },
	{ 0x00c8d8a0, 0x13e00 }, { 0x00ca16a0, 0x19d80 },
	{ 0x00cbb420, 0x14480 }, { 0x00ccf8a0, 0x10a20 },
	{ 0x00ce02c0, 0x10ec0 }, { 0x00cf1180, 0x1ad60 },
	{ 0x00d0bee0, 0x11760 }, { 0x00d1d640, 0x112e0 },
	{ 0x00d2e920, 0xf2a0 }, { 0x00d3dbc0, 0x17c60 },
	{ 0x00d55820, 0x15120 }, { 0x00d6a940, 0x14980 },
	{ 0x00d7f2c0, 0x11f60 }, { 0x00d91220, 0x10b00 },
	{ 0x00da1d20, 0xee60 }, { 0x00db0b80, 0x17560 },
	{ 0x00dc80e0, 0x115c0 }, { 0x00dd96a0, 0x11ba0 },
	{ 0x00deb240, 0x12000 }, { 0x00dfd240, 0x15b20 },
	{ 0x00e12d60, 0xeac0 }, { 0x00e21820, 0x19020 },
	{ 0x00e3a840, 0x13280 }, { 0x00e4dac0, 0x168a0 },
	{ 0x00e64360, 0x15840 }, { 0x00e79ba0, 0x17560 },
	{ 0x00e91100, 0x15600 }, { 0x00ea6700, 0x19c00 },
	{ 0x00ec0300, 0x108e0 }, { 0x00ed0be0, 0x19220 },
	{ 0x00ee9e00, 0x16be0 }, { 0x00f009e0, 0x15de0 },
	{ 0x00f167c0, 0x11d60 }, { 0x00f28520, 0xefa0 },
	{ 0x00f374c0, 0x1a860 }, { 0x00f51d20, 0x14ca0 },
	{ 0x00f669c0, 0x15680 }, { 0x00f7c040, 0x118a0 },
	{ 0x00f8d8e0, 0x167c0 }, { 0x00fa40a0, 0x10a20 },
	{ 0x00fb4ac0, 0x123a0 }, { 0x00fc6e60, 0x12c40 },
	{ 0x00fd9aa0, 0x11620 }, { 0x00feb0c0, 0x11280 },
	{ 0x00ffc340, 0x10fe0 }, { 0x0100d320, 0x12da0 },
	{ 0x010200c0, 0x191c0 }, { 0x01039280, 0x105a0 },
	{ 0x01049820, 0xfe60 }, { 0x01059680, 0x109e0 },
	{ 0x0106a060, 0x10e60 }, { 0x0107aec0, 0xe000 },
	{ 0x01088ec0, 0x12e80 }, { 0x0109bd40, 0x12960 },
	{ 0x010ae6a0, 0x10e80 }, { 0x010bf520, 0xeae0 },
	{ 0x010ce000, 0xf020 }, { 0x010dd020, 0x10f80 },
	{ 0x010edfa0, 0xe460 }, { 0x010fc400, 0xe920 },
	{ 0x0110ad20, 0xfbc0 }, { 0x0111a8e0, 0x135c0 },
	{ 0x0112dea0, 0x10440 }, { 0x0113e2e0, 0x10860 },
	{ 0x0114eb40, 0x10880 }, { 0x0115f3c0, 0xc480 },
	{ 0x0116b840, 0xcf20 }, { 0x01178760, 0xd7c0 },
	{ 0x01185f20, 0xf0e0 }, { 0x01195000, 0xf060 },
	{ 0x011a4060, 0xee00 }, { 0x011b2e60, 0x11be0 },
	{ 0x011c4a40, 0xe7c0 }, { 0x011d3200, 0xfb40 },
	{ 0x011e2d40, 0xc1e0 }, { 0x011eef20, 0x127c0 },
	{ 0x012016e0, 0xe800 }, { 0x0120fee0, 0xcc40 },
	{ 0x0121cb20, 0x126e0 }, { 0x0122f200, 0xfce0 },
	{ 0x0123eee0, 0x108c0 }, { 0x0124f7a0, 0xc5e0 },
	{ 0x0125bd80, 0x14d20 }, { 0x01270aa0, 0x12b60 },
	{ 0x01283600, 0x1b580 }, { 0x0129eb80, 0x148e0 },
	{ 0x012b3460, 0x12940 }, { 0x012c5da0, 0x15480 },
	{ 0x012db220, 0x10b00 }, { 0x012ebd20, 0x13e80 },
	{ 0x012ffba0, 0xfda0 }, { 0x0130f940, 0x17c20 },
	{ 0x01327560, 0x10f80 }, { 0x013384e0, 0x117a0 },
	{ 0x01349c80, 0x10840 }, { 0x0135a4c0, 0x153a0 },
	{ 0x0136f860, 0xc120 }, { 0x0137b980, 0x167a0 },
	{ 0x01392120, 0x129a0 }, { 0x013a4ac0, 0xe49c0 },
	{ 0x01489480, 0xca680 }, { 0x01553b00, 0x11bc40 },
	{ 0x0166f740, 0x108ca0 }, { 0x017783e0, 0x108a20 },
	{ 0x01880e00, 0x12e760 }, { 0x019af560, 0x845a0 },
	{ 0x01a33b00, 0xff060 }, { 0x01b32b60, 0xcbc00 },
	{ 0x01bfe760, 0x9d5c0 }, { 0x01c9bd20, 0xd6340 },
	{ 0x01d72060, 0x124740 }, { 0x01e967a0, 0xd9ac0 },
	{ 0x01f70260, 0x105d60 }, { 0x02075fc0, 0x137f60 },
	{ 0x021adf20, 0xf6ee0 }, { 0x022a4e00, 0x100980 },
	{ 0x023a5780, 0xea4e0 }, { 0x0248fc60, 0xead00 },
	{ 0x0257a960, 0xe2260 }, { 0x0265cbc0, 0xe5720 },
	{ 0x027422e0, 0x963c0 }, { 0x027d86a0, 0x110e40 },
	{ 0x028e94e0, 0x113e60 }, { 0x029fd340, 0xf8ce0 },
	{ 0x02af6020, 0x132c40 }, { 0x02c28c60, 0xefba0 },
	{ 0x02d18800, 0x120100 }, { 0x02e38900, 0xa75e0 },
	{ 0x02edfee0, 0x96860 }, { 0x02f76740, 0xf3540 },
	{ 0x03069c80, 0xe1f20 }, { 0x0314bba0, 0x87d80 },
	{ 0x031d3920, 0xb9640 }, { 0x0328cf60, 0xb7cc0 },
	{ 0x03344c20, 0xeb300 }, { 0x0342ff20, 0xc7880 },
	{ 0x034f77a0, 0x11c300 }, { 0x03613aa0, 0xd1400 },
	{ 0x036e4ea0, 0x12c900 }, { 0x038117a0, 0xeafa0 },
	{ 0x038fc740, 0x138d60 }, { 0x03a354a0, 0xe1f20 },
	{ 0x03b173c0, 0x137fc0 }, { 0x03c4f380, 0x103ca0 },
	{ 0x03d53020, 0x123060 }, { 0x03e76080, 0x1358a0 },
	{ 0x03fab920, 0x12b680 }, { 0x040d6fa0, 0x42760 },
	{ 0x04119700, 0xcabc0 }, { 0x041e42c0, 0x5ccc0 },
	{ 0x04240f80, 0xbbee0 }, { 0x042fce60, 0xbbc80 },
	{ 0x043b8ae0, 0x23fc0 }, { 0x043dcaa0, 0xb6800 },
	{ 0x044932a0, 0xb6580 }, { 0x04549820, 0x2f040 },
	{ 0x04578860, 0xab600 }, { 0x04623e60, 0x53740 },
	{ 0x046775a0, 0xad200 }, { 0x047247a0, 0xad180 },
	{ 0x047d1920, 0x41520 }, { 0x04812e40, 0x77120 },
	{ 0x04889f60, 0x77de0 }, { 0x04901d40, 0x24fe0 },
	{ 0x04926d20, 0xb76c0 }, { 0x049de3e0, 0x3bb40 },
	{ 0x04a19f20, 0x83ca0 }, { 0x04a9dbc0, 0x846e0 },
	{ 0x04b222a0, 0x3f260 }, { 0x04b61500, 0x8d2a0 },
	{ 0x04bee7a0, 0x1fd80 }, { 0x04c0e520, 0xb9d00 },
	{ 0x04cc8220, 0xffa0 }, { 0x04cd81c0, 0x1c40 },
	{ 0x04cd9e00, 0xa7e0 }, { 0x04ce45e0, 0x22e20 },
	{ 0x04d07400, 0x1f4c0 }, { 0x04d268c0, 0x24b00 },
	{ 0x04d4b3c0, 0x30c80 }, { 0x04d7c040, 0x30f60 },
	{ 0x04dacfa0, 0x100a0 }, { 0x04dbd040, 0x18c40 },
	{ 0x04dd5c80, 0x19160 }, { 0x04deede0, 0x11d40 },
	{ 0x04e00b20, 0xbe700 }, { 0x04ebf220, 0xbe7a0 },
	{ 0x04f7d9c0, 0x262e0 }, { 0x04fa3ca0, 0xe8a0 },
	{ 0x04fb2540, 0xe00 }, { 0x04fb3340, 0x319c0 },
	{ 0x04fe4d00, 0x33f80 }, { 0x05018c80, 0x24ae0 },
	{ 0x0503d760, 0x78580 }, { 0x050b5ce0, 0x78de0 },
	{ 0x0512eac0, 0x8520 }, { 0x05136fe0, 0x2000 },
	{ 0x05138fe0, 0x10760 }, { 0x05149740, 0x28de0 },
	{ 0x05172520, 0x3b600 }, { 0x051adb20, 0xa5a0 },
	{ 0x051b80c0, 0x15440 }, { 0x051cd500, 0x1e560 },
	{ 0x051eba60, 0x16de0 }, { 0x05202840, 0x617c0 },
	{ 0x05264000, 0x1a2a0 }, { 0x0527e2a0, 0x43c60 },
	{ 0x052c1f00, 0x18700 }, { 0x052da600, 0x6fd00 },
	{ 0x0534a300, 0x20820 }, { 0x0536ab20, 0x4bae0 },
	{ 0x053b6600, 0x1d0a0 }, { 0x053d36a0, 0x53c60 },
	{ 0x05427300, 0x3a0 }, { 0x054276a0, 0x34000 },
	{ 0x0545b6a0, 0x960 }, { 0x0545c000, 0x32a0 },
	{ 0x0545f2a0, 0xa880 }, { 0x05469b20, 0x8000 },
	{ 0x05471b20, 0x79a40 }, { 0x054eb560, 0x5680 },
	{ 0x054f0be0, 0x1d460 }, { 0x0550e040, 0x2b460 },
	{ 0x055394a0, 0x2b480 }, { 0x05564920, 0x1240 },
	{ 0x05565b60, 0x21500 }, { 0x05587060, 0x7920 },
	{ 0x0558e980, 0x25ea0 }, { 0x055b4820, 0x37c0 },
	{ 0x055b7fe0, 0x37520 }, { 0x055ef500, 0x2660 },
	{ 0x055f1b60, 0x3e620 }, { 0x05630180, 0x1ac0 },
	{ 0x05631c40, 0x69540 }, { 0x0569b180, 0x4960 },
	{ 0x0569fae0, 0xb9760 }, { 0x05759240, 0x3460 },
	{ 0x0575c6a0, 0xaf8e0 }, { 0x0580bf80, 0xe40 },
	{ 0x0580cdc0, 0x90be0 }, { 0x0589d9a0, 0x90b20 },
	{ 0x0592e4c0, 0x14100 }, { 0x059425c0, 0x84c80 },
	{ 0x059c7240, 0x6780 }, { 0x059cd9c0, 0x55a0 },
	{ 0x059d2f60, 0x99540 }, { 0x05a6c4a0, 0x219a00 },
	{ 0x05c85ea0, 0x99540 }, { 0x05d1f3e0, 0xe5e40 },
	{ 0x05e05220, 0xe5e40 }, { 0x05eeb060, 0x569c0 },
	{ 0x05f41a20, 0xed40 }, { 0x05f50760, 0x20680 },
	{ 0x05f70de0, 0x20680 }, { 0x05f91460, 0x2aa80 },
	{ 0x05fbbee0, 0x9e640 }, { 0x0605a520, 0x569c0 },
	{ 0x060b0ee0, 0x76d40 }, { 0x06127c20, 0x9e640 },
	{ 0x061c6260, 0x99fc0 }, { 0x06260220, 0x99fc0 },
	{ 0x062fa1e0, 0x99fc0 }, { 0x063941a0, 0x99fc0 },
	{ 0x0642e160, 0x50c00 }, { 0x0647ed60, 0x50c00 },
	{ 0x064cf960, 0x133cc0 }, { 0x06603620, 0xca540 },
	{ 0x066cdb60, 0xda700 }, { 0x067a8260, 0x3fd2c0 },
	{ 0x06ba5520, 0x19da40 }, { 0x06d42f60, 0x1cc240 },
	{ 0x06f0f1a0, 0x1845c0 }, { 0x07093760, 0x1aa740 },
	{ 0x0723dea0, 0x1caa40 }, { 0x074088e0, 0x198e00 },
	{ 0x075a16e0, 0x14af40 }, { 0x076ec620, 0x133cc0 },
	{ 0x078202e0, 0x119700 }, { 0x079399e0, 0x1f23c0 },
	{ 0x07b2bda0, 0x1b0500 }, { 0x07cdc2a0, 0xaec80 },
	{ 0x07d8af20, 0x20760 }, { 0x07dab680, 0x16580 },
	{ 0x07dc1c00, 0x1c300 }, { 0x07dddf00, 0x37040 },
	{ 0x07e14f40, 0x1cfa0 }, { 0x07e31ee0, 0x28140 },
	{ 0x07e5a020, 0x168a0 }, { 0x07e708c0, 0xdd40 },
	{ 0x07e7e600, 0xb7c0 }, { 0x07e89dc0, 0x1f880 },
	{ 0x07ea9640, 0xb500 }, { 0x07eb4b40, 0x132e0 },
	{ 0x07ec7e20, 0x1f9c0 }, { 0x07ee77e0, 0x11100 },
	{ 0x07ef88e0, 0x140e0 }, { 0x07f0c9c0, 0x18200 },
	{ 0x07f24bc0, 0x1bc00 }, { 0x07f407c0, 0x60d00 },
	{ 0x07fa14c0, 0x6a1a0 }, { 0x0800b660, 0x63ca0 },
	{ 0x0806f300, 0x62fe0 }, { 0x080d22e0, 0x7b6a0 },
	{ 0x0814d980, 0x653e0 }, { 0x081b2d60, 0x78b60 },
	{ 0x0822b8c0, 0x62380 }, { 0x0828dc40, 0x56f60 },
	{ 0x082e4ba0, 0x5aca0 }, { 0x0833f840, 0x7b660 },
	{ 0x083baea0, 0x6fba0 }, { 0x0842aa40, 0x738c0 },
	{ 0x0849e300, 0x4b260 }, { 0x084e9560, 0x65a20 },
	{ 0x0854ef80, 0x7ed80 }, { 0x085cdd00, 0x7a0c0 },
	{ 0x08647dc0, 0x7e540 }, { 0x086c6300, 0x6a780 },
	{ 0x08730a80, 0x77680 }, { 0x087a8100, 0x7ce20 },
	{ 0x08824f20, 0x7d1a0 }, { 0x088a20c0, 0x78a40 },
	{ 0x0891ab00, 0x7ed20 }, { 0x08999820, 0x69220 },
	{ 0x08a02a40, 0x7bc80 }, { 0x08a7e6c0, 0x7c180 },
	{ 0x08afa840, 0x7e4a0 }, { 0x08b78ce0, 0x7eb40 },
	{ 0x08bf7820, 0x50020 }, { 0x08c47840, 0x68f40 },
	{ 0x08cb0780, 0x7bd80 }, { 0x08d2c500, 0x7aa20 },
	{ 0x08da6f20, 0x76240 }, { 0x08e1d160, 0x7b540 },
	{ 0x08e986a0, 0x40ae0 }, { 0x08ed9180, 0x67600 },
	{ 0x08f40780, 0x5eae0 }, { 0x08f9f260, 0x74800 },
	{ 0x09013a60, 0x77220 }, { 0x0908ac80, 0x6ed00 },
	{ 0x090f9980, 0x780a0 }, { 0x09171a20, 0x63aa0 },
	{ 0x091d54c0, 0x7de80 }, { 0x09253340, 0x55940 },
	{ 0x092a8c80, 0x6f6e0 }, { 0x09318360, 0x68e80 },
	{ 0x093811e0, 0x5a6e0 },
} ;
/* where a file is kept in memory from the start, with 1 for the Japanese version only and 2 for the
   others' */
static const Uint32 file_ram_tbl[369] = {
	0, 0, 0, 0, 0, 0x0d000001, 0x0d058001, 0x0d000002,
	0x0d058002, 0, 0, 0x0d05d000, 0x0d06f000, 0x0d0ba000, 0x0d0ef000, 0,
	0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0x0d293000, 0x0d29e001,
	0x0d29e002, 0x0d2c1000, 0x0d2e6001, 0x0d2e6002, 0x0d317000, 0x0d328001, 0x0d328002, 0x0d342000,
	0x0d354001, 0x0d354002, 0x0d413000, 0x0d43a000, 0, 0, 0, 0x0d449000,
	0x0d46e001, 0x0d46e002, 0, 0, 0x0d4e7000, 0x0d4f8000, 0x0d521000, 0x0d55d000,
	0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0x0d568000, 0x0d586000, 0, 0, 0x0d5da000, 0x0d5db000,
	0, 0, 0x0d5df000, 0x0d659000, 0x0d65f000, 0x0d67d001, 0x0d67d002, 0x0d6a9000,
	0x0d6ab000, 0x0d6cd000, 0x0d6d5000, 0x0d6fb000, 0x0d6ff000, 0x0d737000, 0x0d73a000, 0x0d779000,
	0x0d77b000, 0x0d7e5000, 0x0d7ea000, 0x0d8a4000, 0x0d8a8000, 0x0d958000, 0x0d959001, 0x0d959002,
	0x0d9ea000, 0x0d9ff000, 0x0da84000, 0x0da8b000, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0x0da91000,
	0x0db40000, 0x0db61000, 0x0db78000, 0x0db95000, 0x0dbcd000, 0x0dbea000, 0x0dc13000, 0x0dc2a000,
	0x0dc38000, 0x0dc44000, 0x0dc64000, 0x0dc70000, 0x0dc84000, 0x0dca4000, 0x0dcb6000, 0x0dccb000,
	0x0dce4000, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0,
	0,
} ;

/****************************************************************/
/*			The data kept in memory from the start: the			*/
/*			common pictures, models and fonts, and the files		*/
/*			file_ram_tbl keeps for the country					*/
/****************************************************************/
void sys_data_load( void )
{
	const Uint32 *ram ;
	int i ;
	Uint32 skip ;

	rom_dma_flag = 1 ;
	cache_inv( ( void * )CHAR_LZ_ADRS, 0xd0000 ) ;
	nlaReadROMDMA( 0x240000, ( char * )CHAR_LZ_ADRS, 0xd0000, 0 ) ;
	cache_purge( ( void * )CHAR_LZ_ADRS, 0xd0000 ) ;
	file_load_reloc( FILE_FONT, ( void * )SYS_FONT_ADRS ) ;
	file_load_reloc( FILE_DEBUG, ( void * )SYS_SPR_ADRS ) ;
	if( !conf_country ) file_load( 0xd5, ( void * )COMMON_TEX_ADRS, 1 ) ;
	else file_load( 0xd6, ( void * )COMMON_TEX_ADRS, 1 ) ;
	file_load( 0xd4, ( void * )COMMON_OBJ_ADRS, 1 ) ;
	file_load( 0xf1, ( void * )JOIN_TEX_ADRS, 1 ) ;
	file_load( 0xf0, ( void * )JOIN_OBJ_ADRS, 1 ) ;
	obj_file_reloc( ( void * )JOIN_OBJ_ADRS, ( Uint8 * )JOIN_TEX_ADRS ) ;
	file_load( 0xdb, ( void * )FADE_TEX_ADRS, 1 ) ;
	file_load( 0xda, ( void * )FADE_OBJ_ADRS, 1 ) ;
	obj_file_reloc( ( void * )FADE_OBJ_ADRS, ( Uint8 * )FADE_TEX_ADRS ) ;
	com_data_init() ;
	ram = file_ram_tbl ;
	skip = conf_country ? 1 : 2 ;
	for( i = 0 ; i < 369 ; i ++, ram ++ ){
		if( *ram ){
			if( !( *ram & skip ) ) file_load( i, ( void * )( *ram & 0x0ffffffc ), 2 ) ;
		}
	}
	rom_dma_flag = 0 ;
}
#endif

#ifdef TARGET_DC
/* every file on the disc, by number: its size and name */
#ifdef HOST_PORT
FILE_DATA stream_tbl[623] = {	/* the host's English patch renames some (port/dc/dc_eng.c) */
#else
const FILE_DATA stream_tbl[623] = {
#endif
	{ 0xf7e0, "AICADRV.BIN" }, { 0x20020, "FONT.BIN" },
	{ 0x20020, "FONT_E.BIN" }, { 0x1940, "DEBUG.BIN" },
	{ 0xdd200, "S20RM04.BIN" }, { 0x57600, "MESJ_WIN.BIN" },
	{ 0x4da0, "MESJ_DM.BIN" }, { 0x6460, "MESE_WIN.BIN" },
	{ 0x42a0, "MESE_DM.BIN" }, { 0x2540, "SPR_TTL.BIN" },
	{ 0x25c0, "SPR_TTLE.BIN" }, { 0x115c0, "EFCTPOL.BIN" },
	{ 0x4aea0, "EFCTTEX.BIN" }, { 0x34380, "DM00FAC.BIN" },
	{ 0x1a3ea0, "DM01FAC.BIN" }, { 0x15260, "PL00_FAC.BIN" },
	{ 0x11580, "PL01_FAC.BIN" }, { 0x1a920, "PL02_FAC.BIN" },
	{ 0x12d80, "PL03_FAC.BIN" }, { 0x15aa0, "PL04_FAC.BIN" },
	{ 0x12160, "PL05_FAC.BIN" }, { 0x18380, "PL06_FAC.BIN" },
	{ 0x16680, "PL07_FAC.BIN" }, { 0x15480, "PL08_FAC.BIN" },
	{ 0x13e00, "PL09_FAC.BIN" }, { 0x19d80, "PL0A_FAC.BIN" },
	{ 0x14480, "PL0B_FAC.BIN" }, { 0x10a20, "PL0C_FAC.BIN" },
	{ 0x10ec0, "PL0D_FAC.BIN" }, { 0x1ad60, "PL0E_FAC.BIN" },
	{ 0x11760, "PL0F_FAC.BIN" }, { 0x112e0, "PL10_FAC.BIN" },
	{ 0xf2a0, "PL11_FAC.BIN" }, { 0x17c60, "PL12_FAC.BIN" },
	{ 0x15120, "PL13_FAC.BIN" }, { 0x14980, "PL14_FAC.BIN" },
	{ 0x11f60, "PL15_FAC.BIN" }, { 0x10b00, "PL16_FAC.BIN" },
	{ 0xee60, "PL17_FAC.BIN" }, { 0x17560, "PL18_FAC.BIN" },
	{ 0x115c0, "PL19_FAC.BIN" }, { 0x11ba0, "PL1A_FAC.BIN" },
	{ 0x12000, "PL1B_FAC.BIN" }, { 0x15b20, "PL1C_FAC.BIN" },
	{ 0xeac0, "PL1D_FAC.BIN" }, { 0x19020, "PL1E_FAC.BIN" },
	{ 0x13280, "PL1F_FAC.BIN" }, { 0x168a0, "PL20_FAC.BIN" },
	{ 0x15840, "PL21_FAC.BIN" }, { 0x17560, "PL22_FAC.BIN" },
	{ 0x15600, "PL23_FAC.BIN" }, { 0x19c00, "PL24_FAC.BIN" },
	{ 0x108e0, "PL25_FAC.BIN" }, { 0x19220, "PL26_FAC.BIN" },
	{ 0x16be0, "PL27_FAC.BIN" }, { 0x15de0, "PL28_FAC.BIN" },
	{ 0x11d60, "PL29_FAC.BIN" }, { 0xefa0, "PL2A_FAC.BIN" },
	{ 0x1a860, "PL2B_FAC.BIN" }, { 0x14ca0, "PL2C_FAC.BIN" },
	{ 0x15680, "PL2D_FAC.BIN" }, { 0x118a0, "PL2E_FAC.BIN" },
	{ 0x167c0, "PL2F_FAC.BIN" }, { 0x10a20, "PL30_FAC.BIN" },
	{ 0x123a0, "PL31_FAC.BIN" }, { 0x12c40, "PL32_FAC.BIN" },
	{ 0x11620, "PL33_FAC.BIN" }, { 0x11280, "PL34_FAC.BIN" },
	{ 0x10fe0, "PL35_FAC.BIN" }, { 0x12da0, "PL36_FAC.BIN" },
	{ 0x191c0, "PL37_FAC.BIN" }, { 0x105a0, "PL38_FAC.BIN" },
	{ 0xfe60, "PL39_FAC.BIN" }, { 0x109e0, "PL3A_FAC.BIN" },
	{ 0x10e60, "PL3B_FAC.BIN" }, { 0xe000, "PL3C_FAC.BIN" },
	{ 0x12e80, "PL3D_FAC.BIN" }, { 0x12960, "PL3E_FAC.BIN" },
	{ 0x10e80, "PL3F_FAC.BIN" }, { 0xeae0, "PL40_FAC.BIN" },
	{ 0xf020, "PL41_FAC.BIN" }, { 0x10f80, "PL42_FAC.BIN" },
	{ 0xe460, "PL43_FAC.BIN" }, { 0xe920, "PL44_FAC.BIN" },
	{ 0xfbc0, "PL45_FAC.BIN" }, { 0x135c0, "PL46_FAC.BIN" },
	{ 0x10440, "PL47_FAC.BIN" }, { 0x10860, "PL48_FAC.BIN" },
	{ 0x10880, "PL49_FAC.BIN" }, { 0xc480, "PL4A_FAC.BIN" },
	{ 0xcf20, "PL4B_FAC.BIN" }, { 0xd7c0, "PL4C_FAC.BIN" },
	{ 0xf0e0, "PL4D_FAC.BIN" }, { 0xf060, "PL4E_FAC.BIN" },
	{ 0xee00, "PL4F_FAC.BIN" }, { 0x11be0, "PL50_FAC.BIN" },
	{ 0xe7c0, "PL51_FAC.BIN" }, { 0xfb40, "PL52_FAC.BIN" },
	{ 0xc1e0, "PL53_FAC.BIN" }, { 0x127c0, "PL54_FAC.BIN" },
	{ 0xe800, "PL55_FAC.BIN" }, { 0xcc40, "PL56_FAC.BIN" },
	{ 0x126e0, "PL57_FAC.BIN" }, { 0xfce0, "PL58_FAC.BIN" },
	{ 0x108c0, "PL59_FAC.BIN" }, { 0xc5e0, "PL5A_FAC.BIN" },
	{ 0x14d20, "PL5B_FAC.BIN" }, { 0x12b60, "PL5C_FAC.BIN" },
	{ 0x1b580, "PL5D_FAC.BIN" }, { 0x148e0, "PL5E_FAC.BIN" },
	{ 0x12940, "PL5F_FAC.BIN" }, { 0x15480, "PL60_FAC.BIN" },
	{ 0x10b00, "PL61_FAC.BIN" }, { 0x13e80, "PL62_FAC.BIN" },
	{ 0xfda0, "PL63_FAC.BIN" }, { 0x17c20, "PL64_FAC.BIN" },
	{ 0x10f80, "PL65_FAC.BIN" }, { 0x117a0, "PL66_FAC.BIN" },
	{ 0x10840, "PL67_FAC.BIN" }, { 0x153a0, "PL68_FAC.BIN" },
	{ 0xc120, "PL69_FAC.BIN" }, { 0x167a0, "PL6A_FAC.BIN" },
	{ 0x129a0, "PL6B_FAC.BIN" }, { 0xa80, "EDIT_P00.BIN" },
	{ 0xa60, "EDIT_P01.BIN" }, { 0x9c0, "EDIT_P02.BIN" },
	{ 0xe20, "EDIT_P03.BIN" }, { 0x16a0, "EDIT_P04.BIN" },
	{ 0xf20, "EDIT_P05.BIN" }, { 0x1180, "EDIT_P06.BIN" },
	{ 0x1000, "EDIT_P07.BIN" }, { 0xc40, "EDIT_P08.BIN" },
	{ 0xcc0, "EDIT_P09.BIN" }, { 0xc60, "EDIT_P0A.BIN" },
	{ 0x9e0, "EDIT_P0B.BIN" }, { 0x980, "EDIT_P0C.BIN" },
	{ 0xb20, "EDIT_P0D.BIN" }, { 0xbe0, "EDIT_P0E.BIN" },
	{ 0xa40, "EDIT_P0F.BIN" }, { 0x920, "EDIT_P10.BIN" },
	{ 0xba0, "EDIT_P11.BIN" }, { 0xd00, "EDIT_P12.BIN" },
	{ 0xae0, "EDIT_P13.BIN" }, { 0x960, "EDIT_P14.BIN" },
	{ 0xa20, "EDIT_P15.BIN" }, { 0xba0, "EDIT_P16.BIN" },
	{ 0xbe0, "EDIT_P17.BIN" }, { 0xe60, "EDIT_P18.BIN" },
	{ 0xbc0, "EDIT_P19.BIN" }, { 0xd00, "EDIT_P1A.BIN" },
	{ 0x9a0, "EDIT_P1B.BIN" }, { 0x7e0, "EDIT_P1C.BIN" },
	{ 0x920, "EDIT_P1D.BIN" }, { 0x8a0, "EDIT_P1E.BIN" },
	{ 0xa00, "EDIT_P1F.BIN" }, { 0x1160, "EDIT_P20.BIN" },
	{ 0xd20, "EDIT_P21.BIN" }, { 0xa40, "EDIT_P22.BIN" },
	{ 0xb20, "EDIT_P23.BIN" }, { 0x920, "EDIT_P24.BIN" },
	{ 0xa20, "EDIT_P25.BIN" }, { 0x7a0, "EDIT_P26.BIN" },
	{ 0x16e0, "EDIT_P27.BIN" }, { 0xc00, "EDIT_P28.BIN" },
	{ 0x920, "EDIT_P29.BIN" }, { 0x8e0, "EDIT_P2A.BIN" },
	{ 0xd80, "EDIT_P2B.BIN" }, { 0xd20, "EDIT_P2C.BIN" },
	{ 0xae0, "EDIT_P2D.BIN" }, { 0xbc0, "EDIT_P2E.BIN" },
	{ 0xc40, "EDIT_P2F.BIN" }, { 0x42c0, "SPR_ACC.BIN" },
	{ 0x4c00, "SPR_ADX.BIN" }, { 0xc60, "SPR_TRN.BIN" },
	{ 0x136a0, "SPR_FSH.BIN" }, { 0x2b820, "SPR_PAL.BIN" },
	{ 0xe49c0, "PL00PAK.BIN" }, { 0x6540, "PL00_TBL.BIN" },
	{ 0x2fe0, "PL00_HIT.BIN" }, { 0x25a0, "EM00_DAT.BIN" },
	{ 0xca680, "PL01PAK.BIN" }, { 0x65e0, "PL01_TBL.BIN" },
	{ 0x3360, "PL01_HIT.BIN" }, { 0x1400, "EM01_DAT.BIN" },
	{ 0x11bc40, "PL02PAK.BIN" }, { 0x7ba0, "PL02_TBL.BIN" },
	{ 0x30a0, "PL02_HIT.BIN" }, { 0x2300, "EM02_DAT.BIN" },
	{ 0x108ca0, "PL03PAK.BIN" }, { 0x5940, "PL03_TBL.BIN" },
	{ 0x3c20, "PL03_HIT.BIN" }, { 0x1aa0, "EM03_DAT.BIN" },
	{ 0x108a20, "PL04PAK.BIN" }, { 0x6080, "PL04_TBL.BIN" },
	{ 0x7a00, "PL04_HIT.BIN" }, { 0x18e0, "EM04_DAT.BIN" },
	{ 0x12e760, "PL05PAK.BIN" }, { 0x87e0, "PL05_TBL.BIN" },
	{ 0x4fe0, "PL05_HIT.BIN" }, { 0xa00, "EM05_DAT.BIN" },
	{ 0x845a0, "PL06PAK.BIN" }, { 0x56c0, "PL06_TBL.BIN" },
	{ 0x37a0, "PL06_HIT.BIN" }, { 0xb60, "EM06_DAT.BIN" },
	{ 0xff060, "PL07PAK.BIN" }, { 0x8880, "PL07_TBL.BIN" },
	{ 0x3a80, "PL07_HIT.BIN" }, { 0x11c0, "EM07_DAT.BIN" },
	{ 0xcbc00, "PL08PAK.BIN" }, { 0x9f60, "PL08_TBL.BIN" },
	{ 0x6bc0, "PL08_HIT.BIN" }, { 0x1020, "EM08_DAT.BIN" },
	{ 0x9d5c0, "PL09PAK.BIN" }, { 0x64a0, "PL09_TBL.BIN" },
	{ 0x47a0, "PL09_HIT.BIN" }, { 0x1e40, "EM09_DAT.BIN" },
	{ 0xd6340, "PL0APAK.BIN" }, { 0x62e0, "PL0A_TBL.BIN" },
	{ 0x3480, "PL0A_HIT.BIN" }, { 0x1220, "EM0A_DAT.BIN" },
	{ 0x124740, "PL0BPAK.BIN" }, { 0x9100, "PL0B_TBL.BIN" },
	{ 0x3640, "PL0B_HIT.BIN" }, { 0xca0, "EM0B_DAT.BIN" },
	{ 0xd9ac0, "PL0CPAK.BIN" }, { 0x6da0, "PL0C_TBL.BIN" },
	{ 0x5e00, "PL0C_HIT.BIN" }, { 0x14e0, "EM0C_DAT.BIN" },
	{ 0x105d60, "PL0DPAK.BIN" }, { 0x6fe0, "PL0D_TBL.BIN" },
	{ 0x56a0, "PL0D_HIT.BIN" }, { 0x1da0, "EM0D_DAT.BIN" },
	{ 0x137f60, "PL0EPAK.BIN" }, { 0x70a0, "PL0E_TBL.BIN" },
	{ 0x4220, "PL0E_HIT.BIN" }, { 0x1ec0, "EM0E_DAT.BIN" },
	{ 0xf6ee0, "PL0FPAK.BIN" }, { 0x6fc0, "PL0F_TBL.BIN" },
	{ 0x34c0, "PL0F_HIT.BIN" }, { 0x1260, "EM0F_DAT.BIN" },
	{ 0x100980, "PL10PAK.BIN" }, { 0x8480, "PL10_TBL.BIN" },
	{ 0x3fe0, "PL10_HIT.BIN" }, { 0xd00, "EM10_DAT.BIN" },
	{ 0xea4e0, "PL11PAK.BIN" }, { 0x69c0, "PL11_TBL.BIN" },
	{ 0x4dc0, "PL11_HIT.BIN" }, { 0x1180, "EM11_DAT.BIN" },
	{ 0xead00, "PL12PAK.BIN" }, { 0x6480, "PL12_TBL.BIN" },
	{ 0x2520, "PL12_HIT.BIN" }, { 0xa40, "EM12_DAT.BIN" },
	{ 0xe2260, "PL13PAK.BIN" }, { 0x79e0, "PL13_TBL.BIN" },
	{ 0x2e60, "PL13_HIT.BIN" }, { 0x1d80, "EM13_DAT.BIN" },
	{ 0xe5720, "PL14PAK.BIN" }, { 0x7f00, "PL14_TBL.BIN" },
	{ 0x3280, "PL14_HIT.BIN" }, { 0x980, "EM14_DAT.BIN" },
	{ 0x963c0, "PL15PAK.BIN" }, { 0x78c0, "PL15_TBL.BIN" },
	{ 0x2f40, "PL15_HIT.BIN" }, { 0x12c0, "EM15_DAT.BIN" },
	{ 0x110e40, "PL16PAK.BIN" }, { 0x6640, "PL16_TBL.BIN" },
	{ 0x57a0, "PL16_HIT.BIN" }, { 0x1480, "EM16_DAT.BIN" },
	{ 0x113e60, "PL17PAK.BIN" }, { 0x9080, "PL17_TBL.BIN" },
	{ 0x5240, "PL17_HIT.BIN" }, { 0x1340, "EM17_DAT.BIN" },
	{ 0xf8ce0, "PL18PAK.BIN" }, { 0x7360, "PL18_TBL.BIN" },
	{ 0x5e00, "PL18_HIT.BIN" }, { 0x11c0, "EM18_DAT.BIN" },
	{ 0x132c40, "PL19PAK.BIN" }, { 0x8660, "PL19_TBL.BIN" },
	{ 0x6340, "PL19_HIT.BIN" }, { 0xf40, "EM19_DAT.BIN" },
	{ 0xefba0, "PL1APAK.BIN" }, { 0x9100, "PL1A_TBL.BIN" },
	{ 0xb2a0, "PL1A_HIT.BIN" }, { 0x9e0, "EM1A_DAT.BIN" },
	{ 0x120100, "PL1BPAK.BIN" }, { 0x7460, "PL1B_TBL.BIN" },
	{ 0x7260, "PL1B_HIT.BIN" }, { 0x1180, "EM1B_DAT.BIN" },
	{ 0xa75e0, "PL1CPAK.BIN" }, { 0x7760, "PL1C_TBL.BIN" },
	{ 0x43c0, "PL1C_HIT.BIN" }, { 0x1200, "EM1C_DAT.BIN" },
	{ 0x96860, "PL1DPAK.BIN" }, { 0x8a80, "PL1D_TBL.BIN" },
	{ 0x3760, "PL1D_HIT.BIN" }, { 0x1220, "EM1D_DAT.BIN" },
	{ 0xf3540, "PL1EPAK.BIN" }, { 0x6880, "PL1E_TBL.BIN" },
	{ 0x37c0, "PL1E_HIT.BIN" }, { 0x11e0, "EM1E_DAT.BIN" },
	{ 0xe1f20, "PL1FPAK.BIN" }, { 0x6ca0, "PL1F_TBL.BIN" },
	{ 0x4fe0, "PL1F_HIT.BIN" }, { 0x1140, "EM1F_DAT.BIN" },
	{ 0x87d80, "PL20PAK.BIN" }, { 0x61e0, "PL20_TBL.BIN" },
	{ 0x2ea0, "PL20_HIT.BIN" }, { 0xcc0, "EM20_DAT.BIN" },
	{ 0xb9640, "PL21PAK.BIN" }, { 0x5c40, "PL21_TBL.BIN" },
	{ 0x2500, "PL21_HIT.BIN" }, { 0x10a0, "EM21_DAT.BIN" },
	{ 0xb7cc0, "PL22PAK.BIN" }, { 0x5740, "PL22_TBL.BIN" },
	{ 0x3de0, "PL22_HIT.BIN" }, { 0x1120, "EM22_DAT.BIN" },
	{ 0xeb300, "PL23PAK.BIN" }, { 0x6c80, "PL23_TBL.BIN" },
	{ 0x3fe0, "PL23_HIT.BIN" }, { 0x12c0, "EM23_DAT.BIN" },
	{ 0xc7880, "PL24PAK.BIN" }, { 0x6e20, "PL24_TBL.BIN" },
	{ 0x6920, "PL24_HIT.BIN" }, { 0x1260, "EM24_DAT.BIN" },
	{ 0x11c300, "PL25PAK.BIN" }, { 0x86c0, "PL25_TBL.BIN" },
	{ 0x31c0, "PL25_HIT.BIN" }, { 0x12e0, "EM25_DAT.BIN" },
	{ 0xd1400, "PL26PAK.BIN" }, { 0x7680, "PL26_TBL.BIN" },
	{ 0x3f60, "PL26_HIT.BIN" }, { 0x11e0, "EM26_DAT.BIN" },
	{ 0x12c900, "PL27PAK.BIN" }, { 0x7ca0, "PL27_TBL.BIN" },
	{ 0x3520, "PL27_HIT.BIN" }, { 0x1100, "EM27_DAT.BIN" },
	{ 0xeafa0, "PL28PAK.BIN" }, { 0x62c0, "PL28_TBL.BIN" },
	{ 0x4860, "PL28_HIT.BIN" }, { 0xf20, "EM28_DAT.BIN" },
	{ 0x138d60, "PL29PAK.BIN" }, { 0x8640, "PL29_TBL.BIN" },
	{ 0x3740, "PL29_HIT.BIN" }, { 0x1460, "EM29_DAT.BIN" },
	{ 0xe1f20, "PL2APAK.BIN" }, { 0x6be0, "PL2A_TBL.BIN" },
	{ 0x2300, "PL2A_HIT.BIN" }, { 0xe80, "EM2A_DAT.BIN" },
	{ 0x137fc0, "PL2BPAK.BIN" }, { 0x6e00, "PL2B_TBL.BIN" },
	{ 0x2240, "PL2B_HIT.BIN" }, { 0xf20, "EM2B_DAT.BIN" },
	{ 0x103ca0, "PL2CPAK.BIN" }, { 0x83a0, "PL2C_TBL.BIN" },
	{ 0x2de0, "PL2C_HIT.BIN" }, { 0x1240, "EM2C_DAT.BIN" },
	{ 0x123060, "PL2DPAK.BIN" }, { 0x71a0, "PL2D_TBL.BIN" },
	{ 0x5760, "PL2D_HIT.BIN" }, { 0x1d20, "EM2D_DAT.BIN" },
	{ 0x1358a0, "PL2EPAK.BIN" }, { 0x85c0, "PL2E_TBL.BIN" },
	{ 0x7420, "PL2E_HIT.BIN" }, { 0x1c80, "EM2E_DAT.BIN" },
	{ 0x12b680, "PL2FPAK.BIN" }, { 0x8140, "PL2F_TBL.BIN" },
	{ 0x47a0, "PL2F_HIT.BIN" }, { 0x13e0, "EM2F_DAT.BIN" },
	{ 0x42ea0, "STG00POL.BIN" }, { 0xcabc0, "STG00TEX.BIN" },
	{ 0x5d320, "STG01POL.BIN" }, { 0xbbee0, "STG01TEX.BIN" },
	{ 0xbbc80, "STGE1TEX.BIN" }, { 0x23fc0, "STG02POL.BIN" },
	{ 0xb6800, "STG02TEX.BIN" }, { 0xb6580, "STGE2TEX.BIN" },
	{ 0x2f120, "STG03POL.BIN" }, { 0xab600, "STG03TEX.BIN" },
	{ 0x54100, "STG04POL.BIN" }, { 0xad200, "STG04TEX.BIN" },
	{ 0xad180, "STGE4TEX.BIN" }, { 0x41520, "STG05POL.BIN" },
	{ 0x77120, "STG05TEX.BIN" }, { 0x77de0, "STGE5TEX.BIN" },
	{ 0x24fe0, "STG06POL.BIN" }, { 0xb6540, "STG06TEX.BIN" },
	{ 0x3bf20, "STG07POL.BIN" }, { 0x83ca0, "STG07TEX.BIN" },
	{ 0x846e0, "STGE7TEX.BIN" }, { 0x3f260, "STG08POL.BIN" },
	{ 0x8d2a0, "STG08TEX.BIN" }, { 0x1fd80, "STG09POL.BIN" },
	{ 0xb9d00, "STG09TEX.BIN" }, { 0xffa0, "STG0APOL.BIN" },
	{ 0x1c40, "STG0ATEX.BIN" }, { 0xa7e0, "DM00POL.BIN" },
	{ 0x22e20, "DM00TEX.BIN" }, { 0x1f4c0, "DM00ETEX.BIN" },
	{ 0x222a0, "DM01POL.BIN" }, { 0x30c80, "DM01TEX.BIN" },
	{ 0x30f60, "DM01ETEX.BIN" }, { 0x100a0, "DM02POL.BIN" },
	{ 0x18c40, "DM02TEX.BIN" }, { 0x19160, "DM02ETEX.BIN" },
	{ 0x11d40, "DM03POL.BIN" }, { 0xbe700, "DM03TEX.BIN" },
	{ 0xbe7a0, "DM03ETEX.BIN" }, { 0x26320, "DM40POL.BIN" },
	{ 0x262e0, "DM04POL.BIN" }, { 0xe8a0, "DM04TEX.BIN" },
	{ 0xe00, "DM05POL.BIN" }, { 0x319c0, "DM05TEX.BIN" },
	{ 0x33f80, "DM05ETEX.BIN" }, { 0x24ae0, "DM06POL.BIN" },
	{ 0x78580, "DM06TEX.BIN" }, { 0x78de0, "DM06ETEX.BIN" },
	{ 0x8520, "DM07POL.BIN" }, { 0x2000, "DM07TEX.BIN" },
	{ 0x10760, "DM08POL.BIN" }, { 0x28de0, "DM08TEX.BIN" },
	{ 0x3bf40, "DM09POL.BIN" }, { 0xa5a0, "DM09TEX.BIN" },
	{ 0x15440, "DM10POL.BIN" }, { 0x1e560, "DM10TEX.BIN" },
	{ 0x16de0, "DM11POL.BIN" }, { 0x5eac0, "DM11TEX.BIN" },
	{ 0x1a2a0, "DM12POL.BIN" }, { 0x43c60, "DM12TEX.BIN" },
	{ 0x18700, "DM13POL.BIN" }, { 0x6fd00, "DM13TEX.BIN" },
	{ 0x20820, "DM14POL.BIN" }, { 0x4bae0, "DM14TEX.BIN" },
	{ 0x1d0a0, "DM15POL.BIN" }, { 0x53c60, "DM15TEX.BIN" },
	{ 0x3a0, "DM16POL.BIN" }, { 0x34000, "DM16TEX.BIN" },
	{ 0x960, "DM17POL.BIN" }, { 0x32a0, "DM17TEX.BIN" },
	{ 0xa880, "DM18POL.BIN" }, { 0x8000, "DM18TEX.BIN" },
	{ 0x79a40, "DM19POL.BIN" }, { 0x5680, "DM19TEX.BIN" },
	{ 0x1d460, "DM20POL.BIN" }, { 0x2b460, "DM20TEX.BIN" },
	{ 0x2b480, "DM20ETEX.BIN" }, { 0x1240, "DM21POL.BIN" },
	{ 0x21500, "DM21TEX.BIN" }, { 0x7920, "DM22POL.BIN" },
	{ 0x25ea0, "DM22TEX.BIN" }, { 0x37e0, "DM23POL.BIN" },
	{ 0x37520, "DM23TEX.BIN" }, { 0x2660, "DM24POL.BIN" },
	{ 0x3a7e0, "DM24TEX.BIN" }, { 0x1ac0, "DM25POL.BIN" },
	{ 0x69540, "DM25TEX.BIN" }, { 0x4960, "DM26POL.BIN" },
	{ 0xb9760, "DM26TEX.BIN" }, { 0x3460, "DM27POL.BIN" },
	{ 0xaf8e0, "DM27TEX.BIN" }, { 0xe40, "DM28POL.BIN" },
	{ 0x90be0, "DM28TEX.BIN" }, { 0x90b20, "DM28ETEX.BIN" },
	{ 0x14380, "DM29POL.BIN" }, { 0x84c80, "DM29TEX.BIN" },
	{ 0x6780, "DM30POL.BIN" }, { 0x55a0, "DM30TEX.BIN" },
	{ 0x66e0, "DC00POL.BIN" }, { 0xdb80, "DC00TEX.BIN" },
	{ 0x4a20, "DC01POL.BIN" }, { 0x11f60, "DC01TEX.BIN" },
	{ 0x28e0, "DC02POL.BIN" }, { 0x11f60, "DC02TEX.BIN" },
	{ 0x1ac0, "DC03POL.BIN" }, { 0x11f40, "DC03TEX.BIN" },
	{ 0x1180, "DC04POL.BIN" }, { 0x12200, "DC04TEX.BIN" },
	{ 0x17a0, "DC05POL.BIN" }, { 0x1abe0, "DC05TEX.BIN" },
	{ 0x9f80, "DC06POL.BIN" }, { 0x42c0, "DC06TEX.BIN" },
	{ 0x45a0, "DC07POL.BIN" }, { 0x1ad20, "DC07TEX.BIN" },
	{ 0x3ae0, "DC08POL.BIN" }, { 0x16dc0, "DC08TEX.BIN" },
	{ 0xcde0, "DC09POL.BIN" }, { 0x4960, "DC09TEX.BIN" },
	{ 0x2f40, "DC10POL.BIN" }, { 0xa4e0, "DC10TEX.BIN" },
	{ 0xa320, "DC10ETEX.BIN" }, { 0x7c20, "DC11POL.BIN" },
	{ 0x4d080, "DC11TEX.BIN" }, { 0xf940, "DC12POL.BIN" },
	{ 0x73c40, "DC12TEX.BIN" }, { 0x73960, "DC12ETEX.BIN" },
	{ 0x33dc0, "DC13POL.BIN" }, { 0x56f40, "DC13TEX.BIN" },
	{ 0x565a0, "DC13ETEX.BIN" }, { 0xeec0, "DC14POL.BIN" },
	{ 0x13d80, "DC14TEX.BIN" }, { 0x1060, "DC15POL.BIN" },
	{ 0x1d00, "DC15TEX.BIN" }, { 0x1c20, "DC16POL.BIN" },
	{ 0xd240, "DC16TEX.BIN" }, { 0xe380, "DC20POL.BIN" },
	{ 0x38f60, "DC20TEX.BIN" }, { 0x36880, "DC21POL.BIN" },
	{ 0x67a40, "DC21TEX.BIN" }, { 0x5040, "DC22POL.BIN" },
	{ 0xeea0, "DC22TEX.BIN" }, { 0x5ec0, "DC23POL.BIN" },
	{ 0x10900, "DC23TEX.BIN" }, { 0x1b5a0, "DC24POL.BIN" },
	{ 0x286c0, "DC24TEX.BIN" }, { 0x29a0, "DC25POL.BIN" },
	{ 0x1aa60, "DC25TEX.BIN" }, { 0xc7300, "DC26POL.BIN" },
	{ 0x35be0, "DC26TEX.BIN" }, { 0x9dbc0, "ASK.BIN" },
	{ 0x159800, "ADX_GRV.BIN" }, { 0x25c6a0, "ADX_OPEN.BIN" },
	{ 0x159800, "ADX_RATO.BIN" }, { 0x205800, "ADX_SEL1.BIN" },
	{ 0x205800, "ADX_SEL2.BIN" }, { 0xc2800, "ADX_NAME.BIN" },
	{ 0x20a40, "ADX_NOIS.BIN" }, { 0x46bc0, "ADX_HER1.BIN" },
	{ 0x474e0, "ADX_HER2.BIN" }, { 0x5cd20, "ADX_OVER.BIN" },
	{ 0x164000, "ADX_RANK.BIN" }, { 0xc2800, "ADX_CONT.BIN" },
	{ 0x10a7e0, "ADX_FNAL.BIN" }, { 0xb5800, "ADX_DM01.BIN" },
	{ 0xb5800, "ADX_DM02.BIN" }, { 0x2b2000, "ADX_END1.BIN" },
	{ 0x1c5000, "ADX_END2.BIN" }, { 0x1e8800, "ADX_NEWS.BIN" },
	{ 0x8f7000, "ADX_ROLL.BIN" }, { 0x3a3000, "ADX_ST00.BIN" },
	{ 0x40a800, "ADX_ST01.BIN" }, { 0x369000, "ADX_ST02.BIN" },
	{ 0x3be800, "ADX_ST03.BIN" }, { 0x408800, "ADX_ST04.BIN" },
	{ 0x395800, "ADX_ST05.BIN" }, { 0x2e9000, "ADX_ST06.BIN" },
	{ 0x2b2000, "ADX_ST07.BIN" }, { 0x276800, "ADX_ST08.BIN" },
	{ 0x460800, "ADX_ST09.BIN" }, { 0x3c9800, "ADX_ST0A.BIN" },
	{ 0x2d7800, "ADX_ST0B.BIN" }, { 0x164000, "ADX_VS.BIN" },
	{ 0x159800, "ADX_WIN1.BIN" }, { 0x159800, "ADX_WIN2.BIN" },
	{ 0x159800, "ADX_WIN3.BIN" }, { 0x159800, "ADX_WIN4.BIN" },
	{ 0x159800, "ADX_WIN5.BIN" }, { 0xcb000, "ADX_MENU.BIN" },
	{ 0xae120, "SND_COMN.BIN" }, { 0x20760, "SND_CONT.BIN" },
	{ 0x16580, "SND_SELE.BIN" }, { 0x1c300, "SND_OPEN.BIN" },
	{ 0x37040, "SND_DM01.BIN" }, { 0x1cfa0, "SND_DM02.BIN" },
	{ 0x28140, "SND_END1.BIN" }, { 0x168a0, "SND_END2.BIN" },
	{ 0xdd40, "SND_ST00.BIN" }, { 0xb7c0, "SND_ST01.BIN" },
	{ 0x1f880, "SND_ST02.BIN" }, { 0xb500, "SND_ST03.BIN" },
	{ 0x132e0, "SND_ST04.BIN" }, { 0x1f9c0, "SND_ST05.BIN" },
	{ 0x11100, "SND_ST06.BIN" }, { 0x140e0, "SND_ST07.BIN" },
	{ 0x18200, "SND_ST08.BIN" }, { 0x1bc00, "SND_ST09.BIN" },
	{ 0x60d00, "SND_PL00.BIN" }, { 0x6a1a0, "SND_PL01.BIN" },
	{ 0x63ca0, "SND_PL02.BIN" }, { 0x62fe0, "SND_PL03.BIN" },
	{ 0x7b6a0, "SND_PL04.BIN" }, { 0x653e0, "SND_PL05.BIN" },
	{ 0x78b60, "SND_PL06.BIN" }, { 0x62380, "SND_PL07.BIN" },
	{ 0x56f60, "SND_PL08.BIN" }, { 0x5aca0, "SND_PL09.BIN" },
	{ 0x7b660, "SND_PL0A.BIN" }, { 0x6fba0, "SND_PL0B.BIN" },
	{ 0x738c0, "SND_PL0C.BIN" }, { 0x4b260, "SND_PL0D.BIN" },
	{ 0x65a20, "SND_PL0E.BIN" }, { 0x7ed80, "SND_PL0F.BIN" },
	{ 0x7a0c0, "SND_PL10.BIN" }, { 0x7e540, "SND_PL11.BIN" },
	{ 0x6a780, "SND_PL12.BIN" }, { 0x77680, "SND_PL13.BIN" },
	{ 0x7ce20, "SND_PL14.BIN" }, { 0x7d1a0, "SND_PL15.BIN" },
	{ 0x78a40, "SND_PL16.BIN" }, { 0x7ed20, "SND_PL17.BIN" },
	{ 0x69220, "SND_PL18.BIN" }, { 0x7bc80, "SND_PL19.BIN" },
	{ 0x7c180, "SND_PL1A.BIN" }, { 0x7e4a0, "SND_PL1B.BIN" },
	{ 0x7eb40, "SND_PL1C.BIN" }, { 0x50020, "SND_PL1D.BIN" },
	{ 0x68f40, "SND_PL1E.BIN" }, { 0x7bd80, "SND_PL1F.BIN" },
	{ 0x7aa20, "SND_PL20.BIN" }, { 0x76240, "SND_PL21.BIN" },
	{ 0x7b540, "SND_PL22.BIN" }, { 0x40ae0, "SND_PL23.BIN" },
	{ 0x67600, "SND_PL24.BIN" }, { 0x5eae0, "SND_PL25.BIN" },
	{ 0x74800, "SND_PL26.BIN" }, { 0x77220, "SND_PL27.BIN" },
	{ 0x6ed00, "SND_PL28.BIN" }, { 0x780a0, "SND_PL29.BIN" },
	{ 0x63aa0, "SND_PL2A.BIN" }, { 0x7de80, "SND_PL2B.BIN" },
	{ 0x55940, "SND_PL2C.BIN" }, { 0x6f6e0, "SND_PL2D.BIN" },
	{ 0x68e80, "SND_PL2E.BIN" }, { 0x5a6e0, "SND_PL2F.BIN" },
	{ 0xa00, "DCMDMCK.BIN" }
} ;
#endif

#ifdef TARGET_DC
/*==============================================================*/
/*			Read a file from the disc, again until it is read;	*/
/*			an open door or a read error asks for the way out	*/
/*			and stops there; returns its sectors				*/
/*==============================================================*/
static Sint32 file_read( const FILE_DATA *file, void *adrs )
{
	Sint32 nsct ;
	Sint32 time ;
	int i ;
	Sint32 ret ;
#ifdef HOST_PORT	/* a handle of its own: the queue's may be open in adxf (a tag reads a fighter's files mid-round), and
				   taking adxf left that one never closed, until none was left */
	ADXF adxf ;
#endif

retry :
	for( ; ; ){		/* a once-through block */
		gd_drv_req = 1 ;
		if( 0 ) gd_drv_req = 1 ;	/* left out of the build */
		adxf = ADXF_Open( file->name, NULL ) ;
		if( !adxf ) goto err ;
		nsct = ADXF_GetFsizeSct( adxf ) ;
		if( 0 ) nsct = ADXF_GetFsizeSct( adxf ) ;	/* left out of the build */
		ADXF_ReadNw32( adxf, nsct, adrs ) ;
		i = 0 ;
		time = 0 ;
		do {
			while( i ++ < 1 ) ;
			i = 0 ;
			time = time + 1 ;
			gd_drv_req = 0 ;
			ret = gdFsReqDrvStat() ;
			if( ret == GDD_ERR_TRAYOPEND || ret == GDD_ERR_UNITATTENT ) goto err ;
			if( ( ret = ADXF_GetStat( adxf ) ) == ADXF_STAT_READEND ) goto end ;
			if( ret == ADXF_STAT_ERROR ){
				ADXF_Stop( adxf ) ;
				ADXF_Close( adxf ) ;
				if( 0 ) ADXF_Close( adxf ) ;	/* left out of the build */
				if( 0 ) ADXF_Close( adxf ) ;	/* left out of the build */
				adxf = NULL ;
				goto err ;
			}
		} while( ret && time <= 18000000 ) ;
		ADXF_Close( adxf ) ;
		adxf = NULL ;
		break ;
	}
	goto retry ;
end:
	ADXF_Close( adxf ) ;
	return nsct ;
err:
	Vib_stop() ;
	sdStreamStopN() ;
	sound_all_off() ;
	nlWaitVSync() ;
	CS_ResetReq = 2 ;
	exit_wait() ;
	system_exit() ;
	while( 1 ) ;
}
#endif

#ifdef TARGET_DC
/****************************************************************/
/*			Read a file to adrs, and with a, make the cache		*/
/*			see it; returns its size							*/
/****************************************************************/
Uint32 file_load( Sint32 no, void *adrs, Sint32 a )
{
	const FILE_DATA *file ;

	file = &stream_tbl[no] ;
	cache_inv( adrs, file->size ) ;
	file_read( file, adrs ) ;
	if( a ) cache_purge( adrs, file->size ) ;
	return file->size ;
}
#else
/****************************************************************/
/*			Read a file to adrs, and with a, make the cache		*/
/*			see it; returns its size							*/
/****************************************************************/
Uint32 file_load( Sint32 no, void *adrs, Sint32 a )
{
	const FILE_DATA *file ;

	rom_dma_flag = 1 ;
	file = &stream_tbl[no] ;
	if( file_ram_tbl[0] && a != 2 ){
		memcpy( adrs, ( void * )( file_ram_tbl[0] & 0x0ffffffc ), file->size ) ;
		if( a ) cache_purge( adrs, file->size ) ;
		rom_dma_flag = 0 ;
		return file->size ;
	}
	cache_inv( adrs, file->size ) ;
	nlaReadROMDMA( file->adrs & 0x7fffffff, adrs, file->size, 0 ) ;
	if( a ) cache_purge( adrs, file->size ) ;
	rom_dma_flag = 0 ;
	return file->size ;
}
#endif

/****************************************************************/
/*			Put a file in the queue								*/
/****************************************************************/
void LoadBinReq( Uint32 no, void *adrs )
{
	LOAD_REQ *req ;

	req = &ld_req[load_w.put] ;
	req->no = no ;
	req->adrs = adrs ;
	load_w.put ++ ;
	load_w.put &= 31 ;
	load_w.flag = 1 ;
}

/****************************************************************/
Sint32 LoadBusyCheck( void )
{
	return load_w.flag ;
}

/****************************************************************/
/*			The file is in the queue							*/
/****************************************************************/
int LoadBusyCheckOnce( Uint32 no )
{
	LOAD_CTRL *ld = &load_w ;
	LOAD_REQ *req ;
	int i ;

	req = &ld_req[ld->get] ;
	for( i = ld->get ; i <= ld->put ; i ++ ){
		if( req->no == no ) return 1 ;
#ifdef CVS2_REV2
		req = &ld_req[( ld->get + i ) & 31] ;
#endif
	}
	return 0 ;
}

#ifndef TARGET_DC
/*==============================================================*/
/*			Time reads from the ROM and copies in memory, for	*/
/*			the queue's share of each frame						*/
/*==============================================================*/
static void load_speed_set( void )
{
	int i ;
	Sint32 time ;

	memset( &load_w, 0, sizeof( load_w ) ) ;
	time = 0 ;
	for( i = 0 ; i < 8 ; i ++ ){
		nlSysMetricsCpuPowerStart() ;
		cache_inv( ( void * )0x0c500000, 0x1000 ) ;
		nlaReadROMDMA( 0x1000000, ( char * )0x0c500000, 0x1000, 0 ) ;
		time += nlSysMetricsCpuPowerGet() ;
	}
	load_w.rom_speed = time / 8 ;
	time = 0 ;
	for( i = 0 ; i < 8 ; i ++ ){
		nlSysMetricsCpuPowerStart() ;
		memcpy( ( void * )0x0c500000, ( void * )0x0c502000, 0x2000 ) ;
		time += nlSysMetricsCpuPowerGet() ;
	}
	load_w.ram_speed = time / 8 ;
	rom_dma_flag = 0 ;
}
#endif

#ifdef TARGET_DC
/****************************************************************/
/*			Empty the queue, closing the file being read		*/
/****************************************************************/
void load_init( void )
{
	if( LoadBusyCheck() && adxf && adxf != ( ADXF )-1 ) ADXF_Close( adxf ) ;
	memset( &load_w, 0, sizeof( LOAD_CTRL ) ) ;
}
#else
/****************************************************************/
/*			Empty the queue										*/
/****************************************************************/
void load_init( void )
{
	LOAD_CTRL *ld = &load_w ;

	ld->get = 0 ;
	ld->put = 0 ;
	ld->step = 0 ;
	ld->flag = 0 ;
	ld->done = 0 ;
}
#endif

#ifdef TARGET_DC
/****************************************************************/
/*			Each frame, start the queue's first file or see		*/
/*			whether it is read									*/
/****************************************************************/
void load_main( void )
{
	LOAD_CTRL *ld = &load_w ;
	LOAD_REQ *req ;
	const FILE_DATA *file ;
	Sint32 stat ;
	Sint32 nsct ;

	if( ld->get == ld->put ) return ;
	switch( ld->step ){
	case 0 :
		ld->step ++ ;
		req = &ld_req[ld->get] ;
		file = &stream_tbl[req->no] ;
		adxf = ADXF_Open( file->name, NULL ) ;
		if( !adxf ){
			adxf = ( ADXF )-1 ;
			goto err ;
		}
		nsct = ( file->size + 0x7ff ) / 0x800 ;
		ADXF_ReadNw32( adxf, nsct, req->adrs ) ;
		stat = ADXF_GetStat( adxf ) ;
		ld->stat = stat ;
		if( !stat || stat == ADXF_STAT_ERROR ) goto err ;
		break ;
	case 1 :
		stat = ADXF_GetStat( adxf ) ;
		ld->stat = stat ;
		if( stat == ADXF_STAT_READEND ){
			ld->step = 0 ;
			ADXF_Stop( adxf ) ;
			ADXF_Close( adxf ) ;
			adxf = ( ADXF )-1 ;
			ld->get ++ ;
			ld->get &= 31 ;
			if( ld->get == ld->put ) ld->flag = 0 ;
			ld->retry = 0 ;
		}
		if( !stat || stat == ADXF_STAT_ERROR ) goto err ;
		break ;
	case 2 :
		ld->step = 0 ;
		ld->retry ++ ;
		break ;
	}
	return ;
err:
	ld->step = 2 ;
	if( adxf && adxf != ( ADXF )-1 ) ADXF_Close( adxf ) ;
	adxf = ( ADXF )-1 ;
}
#else
/****************************************************************/
/*			Each frame, read as much of the queue's first		*/
/*			file as the frame's spare time allows				*/
/****************************************************************/
void load_main( void )
{
	LOAD_REQ *req ;
	const FILE_DATA *file ;
	const Uint32 *ram ;
	Uint8 *dst ;
	Sint32 time ;
	Sint32 size ;
	int end ;
	LOAD_CTRL *ld = &load_w ;

	if( ld->get == ld->put ) return ;
	switch( ld->step ){
	case 0:
		ld->step ++ ;
		ld->done = 0 ;
		break ;
	case 1:
		req = &ld_req[ld->get] ;
		file = &stream_tbl[req->no & 0x7fff] ;
		ram = &file_ram_tbl[req->no & 0x7fff] ;
		end = 1 ;
		if( *ram && !( req->no & LOAD_ROM ) ){
			time = 15000 - nlSysMetricsCpuPowerGet() ;
			if( time < ld->ram_speed ) return ;
			time = time / ld->ram_speed * 0x2000 ;
			size = ( file->size + 31 ) / 32 * 32 - ld->done ;
			if( size > time ){
				size = time ;
				end = 0 ;
			}
			dst = req->adrs + ld->done ;
			memcpy( dst, ( Uint8 * )( *ram & 0x0ffffffc ) + ld->done, size ) ;
			ld->done += size ;
		} else {
			time = 15000 - nlSysMetricsCpuPowerGet() ;
			if( time < ld->rom_speed ) return ;
			time = time / ld->rom_speed * 0x1000 ;
			size = file->size - ld->done ;
			if( size > time ){
				size = time ;
				end = 0 ;
			}
			dst = req->adrs + ld->done ;
			cache_inv( dst, size ) ;
			nlaReadROMDMA( file->adrs + ld->done, ( char * )dst, size, 0 ) ;
			cache_inv( dst, size ) ;
			ld->done += size ;
		}
		if( end ){
			ld->step = 0 ;
			ld->get ++ ;
			ld->get &= 31 ;
			if( ld->get == ld->put ) ld->flag = 0 ;
		}
		break ;
	}
}
#endif
