/* The memory cards: what the backup library's callback finds on each card, the ports holding
   each of the game's files, and the card tasks that save and load them step by step. */
#include "system.h"
#include "work.h"
#include "pl_work.h"
#include "shinobi.h"
#include "vms.h"
#if defined( HOST_PORT ) && defined( TARGET_DC )	/* of the eight EX grooves (dc/groove_edit.c), the card has the first two */
extern const EDIT_GROOVE *ex_card_groove( int i ) ;
extern const EDIT_GROOVE *ex_card_save_groove( int i ) ;
extern void ex_card_loaded( int i ) ;
#define EX_CARD_GROOVE( i )	ex_card_groove( i )
#define EX_SAVE_GROOVE( i )	ex_card_save_groove( i )
#define EX_LOADED_GROOVE( i )	ex_card_loaded( i )
#else
#define EX_CARD_GROOVE( i )	( &CS_Groove_Work[i] )
#define EX_SAVE_GROOVE( i )	( &CS_Groove_Work[i] )
#define EX_LOADED_GROOVE( i )	( ( void )0 )
#endif

extern void *memset( void *d, int c, unsigned long n ) ;
extern void *memcpy( void *d, const void *s, unsigned long n ) ;
extern char *strcpy() ;

/* the buffer a file's image is made in and read into */
typedef struct BU_IMAGE {
	Uint8	unk_00[0x48];
	Sint32	size;		/* 048: the size of the data saved */
} BU_IMAGE ;
#define VMS_IMAGE	( ( BU_IMAGE * )RAM_ADRS( 0x0CE00000 ) )
#define VMS_RD_SIZE	0x3980

/* a replay as saved: its data and two sums, each followed by its complement */
typedef struct VMS_RD_FILE {
	Uint8	data[0x3976];
	Uint8	sum;		/* 3976 */
	Uint8	sum_n;		/* 3977 */
	Uint8	sum2;		/* 3978 */
	Uint8	sum2_n;		/* 3979 */
	Uint8	unk_397a[VMS_RD_SIZE - 0x397a];
} VMS_RD_FILE ;
#ifdef TARGET_DC
#define VMS_BUF	( ( Uint8 * )RAM_ADRS( 0x0CEE0000 ) )	/* every file's data on the Dreamcast */
#define VMS_RD_BUF	( ( VMS_RD_FILE * )VMS_BUF )
#else
#define VMS_RD_BUF	( ( VMS_RD_FILE * )RAM_ADRS( 0x0CEE0000 ) )
#endif

#ifdef TARGET_DC
/* the system file: the options, the rankings and the edits, then a check, two sums and their
   complements; all before the sums is coded */
typedef struct VMS_SYS_FILE {
	OPTION_WORK	option;		/* 0000 */
	RANK_DATA	rank[8][11];	/* 0080 */
	EDIT_GROOVE	groove[2];	/* 0b80: the edited grooves */
	Uint32	chr_bit[2];	/* 0ba8: chr_open_bit */
	Uint32	col_bit[2];	/* 0bb0: col_open_bit */
	Uint16	col[PL_MAX][16];	/* 0bb8: each character's edited colours */
	Sint8	col_name[PL_MAX][8];	/* 11b8: and their names */
	char	msg[6][16];	/* 1338: the quick messages */
	Sint32	ver;		/* 1398: VMS_SYS_VER */
	Uint8	sum;		/* 139c */
	Uint8	sum_n;
	Uint8	sum2;
	Uint8	sum2_n;
} VMS_SYS_FILE ;
#define VMS_SYS_BUF	( ( VMS_SYS_FILE * )VMS_BUF )
#ifdef HOST_PORT
extern void host_ratio_rank_load( void *table, int size ) ;
extern void host_ratio_rank_save( const void *table, int size ) ;
#endif
#define VMS_SYS_VER	30	/* the system file's version: a file of another is not read */
#define VMS_SYS_SIZE	sizeof( VMS_SYS_FILE )

/* the network file: the rivals met, the black lists and the lobby's settings */
typedef struct VMS_NET_FILE {
	Uint8	rec[0x640];	/* 000: CS_net_Tomodachi */
	Uint8	black_list[0x3c0];	/* 640: CS_net_BlackList */
	Uint8	black_list2[0x3c0];	/* a00: CS_net_BlackList2 */
	Sint8	dial_type;	/* dc0: CS_tone_pulse */
	Sint8	outside_flag;	/* dc1: CS_outside_flag */
	char	outside_no[16];	/* dc2: CS_outside_number */
	Uint8	unk_dd2[2];
} VMS_NET_FILE ;
#define VMS_NET_BUF	( ( VMS_NET_FILE * )VMS_BUF )
#define VMS_NET_SIZE	sizeof( VMS_NET_FILE )

/* the upload file: the console's serial number and the rankings' best scores as text */
typedef struct VMS_UPL_FILE {
	char	serial[64];	/* 000 */
	char	text[0x57c - 0x40];	/* 040: a line of 51 for each ranking sent */
	Sint32	unk_57c;	/* 57c */
} VMS_UPL_FILE ;
#define VMS_UPL_BUF	( ( VMS_UPL_FILE * )VMS_BUF )
#define VMS_UPL_SIZE	sizeof( VMS_UPL_FILE )
#endif

#define VMS_ERR_FILE	( -191 )	/* a file read that is not the game's: its size, version or sums are wrong */

/* each file's name on the card: the system file, the network file, the replays (twice), the system
   file again for the rest, the upload and download files */
static char vms_file_name[VMS_FILE_MAX][16] = {
	"CVS.S2___SYS", "CAP_MM__.NET", "CVS.S2___RD0", "CVS.S2___RD1",
	"CVS.S2___RD2", "CVS.S2___RD3", "CVS.S2___RD4", "CVS.S2___RD5",
	"CVS.S2___RD6", "CVS.S2___RD7", "CVS.S2___RD8", "CVS.S2___RD9",
	"CVS.S2___RD0", "CVS.S2___RD1", "CVS.S2___RD2", "CVS.S2___RD3",
	"CVS.S2___RD4", "CVS.S2___RD5", "CVS.S2___RD6", "CVS.S2___RD7",
	"CVS.S2___RD8", "CVS.S2___RD9", "CVS.S2___SYS", "CVS.S2___SYS",
	"CVS.S2___SYS", "CVS.S2___SYS", "CVS.S2___UPL", "CVS.S2___DNL",
} ;
/* the blocks the system file and the network file need */
#ifdef CVS2_REV2
static Sint32 vms_need_blocks[2] = { 12, 9 } ;
#else
static Sint32 vms_need_blocks[2] = { 12, 6 } ;
#endif
/* the card screen of each port */
static Sint32 vms_lcd_id[VMS_PORT_MAX] = { 1, 2, 7, 8, 13, 14, 19, 20 } ;
/* what the system file's bytes are coded with, by its sums */
static Uint8 vms_code_tbl[256] = {
	0xBD, 0x36, 0x0B, 0xD3, 0x39, 0x2F, 0xEC, 0xEB, 0x93, 0x48, 0x56, 0xF5, 0xF4, 0x46, 0xC8, 0xEE,
	0x92, 0x2C, 0x33, 0xB5, 0xBC, 0xA0, 0xA6, 0xE1, 0x9A, 0xF3, 0x66, 0x60, 0x0F, 0x3B, 0x10, 0x15,
	0x8C, 0x8E, 0x16, 0xFB, 0xA8, 0x6E, 0x3A, 0xD6, 0x80, 0x5E, 0x95, 0x6B, 0x49, 0x5A, 0xA3, 0xCE,
	0xD2, 0x69, 0x35, 0x29, 0x5B, 0x20, 0xE5, 0x01, 0x6C, 0xAD, 0x54, 0xD5, 0xE6, 0x6A, 0xEA, 0x09,
	0x94, 0xF2, 0x34, 0x7D, 0xB4, 0xD0, 0x52, 0xC7, 0xE0, 0x1B, 0x08, 0xA2, 0x43, 0x40, 0xCB, 0x6D,
	0xC3, 0x3F, 0xB1, 0x2A, 0xE7, 0x7B, 0xBF, 0x53, 0x87, 0xCC, 0x8F, 0xF7, 0x44, 0xA1, 0x8D, 0xB8,
	0x9D, 0x3D, 0x57, 0x0D, 0x2D, 0xDD, 0x84, 0x19, 0x1C, 0x27, 0x7F, 0x72, 0xED, 0x96, 0xE2, 0xAA,
	0x38, 0x64, 0x75, 0x51, 0x4F, 0x14, 0x5F, 0x7C, 0xFE, 0x02, 0x62, 0x41, 0x4E, 0x05, 0x76, 0xB3,
	0xDA, 0x0E, 0xBB, 0x1A, 0x0C, 0xF0, 0xE4, 0x90, 0x7E, 0x3C, 0x6F, 0x12, 0x2B, 0xB7, 0x67, 0xD4,
	0xDB, 0xD7, 0x77, 0x59, 0x47, 0x8A, 0x71, 0xA5, 0xFD, 0xF6, 0x04, 0x74, 0x4C, 0xFC, 0x9C, 0xA4,
	0x07, 0xA7, 0xC4, 0xBE, 0xC1, 0xC9, 0xB6, 0xEF, 0x45, 0x4B, 0xAE, 0x3E, 0x2E, 0x42, 0xD1, 0x88,
	0x73, 0x03, 0x25, 0x26, 0x97, 0xAB, 0x86, 0xFA, 0x82, 0x1D, 0xDE, 0xCF, 0x91, 0xE8, 0x0A, 0xB9,
	0x06, 0x1F, 0x85, 0x17, 0x9B, 0x31, 0xFF, 0xDF, 0x4D, 0xD9, 0xC6, 0x00, 0x13, 0x50, 0xD8, 0x23,
	0x1E, 0xAC, 0xE9, 0xF9, 0x32, 0xC0, 0x63, 0x68, 0xBA, 0x99, 0xCA, 0x78, 0x30, 0xDC, 0xF1, 0x21,
	0xB0, 0x9E, 0x5D, 0x89, 0x58, 0x81, 0x65, 0x22, 0x98, 0x61, 0x28, 0xC5, 0x7A, 0xAF, 0xB2, 0xE3,
	0x24, 0x37, 0x9F, 0x79, 0xF8, 0xC2, 0xA9, 0x5C, 0xCD, 0x8B, 0x83, 0x11, 0x70, 0x4A, 0x55, 0x18,
} ;
/* each file's name, comment and colours in the card's menu: the system file, the replays, the upload
   and download files and the network file */
#ifdef CVS2_REV2
static char vms_name_0[18] = "CVS.S 2 \xBC\xBD\xC3\xD1\xCC\xA7\xB2\xD9" ;
static char vms_comment_0[34] = "CAPCOM VS. SNK 2 \xBC\xBD\xC3\xD1\xCC\xA7\xB2\xD9      " ;
#else
static char vms_name_0[18] = "CVS.S 2 \xBE\xB0\xCC\xDE\xC3\xDE\xB0\xC0" ;
static char vms_comment_0[34] = "CAPCOM VS. SNK 2  \x83Z\x81[\x83u\x83" "f\x81[\x83^  " ;
#endif
static Uint8 vms_pal_0[16] = { 0x0C, 0x38, 0x31, 0x02, 0x16, 0x1A, 0x08, 0x1A, 0x08, 0x2D, 0x12, 0x04, 0x56, 0x2F, 0x54, 0x55 } ;
static char vms_name_1[18] = "CVS.S 2 REPLAY0 " ;
static char vms_comment_1[34] = "CAPCOM VS. SNK 2 \xD8\xCC\xDF\xDA\xB2\xCC\xA7\xB2\xD9 00  " ;
static Uint8 vms_pal_1[16] = { 0x0C, 0x38, 0x31, 0x02, 0x16, 0x1A, 0x08, 0x1A, 0x08, 0x2D, 0x12, 0x04, 0x56, 0x2F, 0x54, 0x56 } ;
static char vms_name_2[18] = "CVS.S 2 REPLAY1 " ;
static char vms_comment_2[34] = "CAPCOM VS. SNK 2 \xD8\xCC\xDF\xDA\xB2\xCC\xA7\xB2\xD9 01  " ;
static Uint8 vms_pal_2[16] = { 0x0C, 0x38, 0x31, 0x02, 0x16, 0x1A, 0x08, 0x1A, 0x08, 0x2D, 0x12, 0x04, 0x56, 0x2F, 0x54, 0x57 } ;
static char vms_name_3[18] = "CVS.S 2 REPLAY2 " ;
static char vms_comment_3[34] = "CAPCOM VS. SNK 2 \xD8\xCC\xDF\xDA\xB2\xCC\xA7\xB2\xD9 02  " ;
static Uint8 vms_pal_3[16] = { 0x0C, 0x38, 0x31, 0x02, 0x16, 0x1A, 0x08, 0x1A, 0x08, 0x2D, 0x12, 0x04, 0x56, 0x2F, 0x54, 0x58 } ;
static char vms_name_4[18] = "CVS.S 2 REPLAY3 " ;
static char vms_comment_4[34] = "CAPCOM VS. SNK 2 \xD8\xCC\xDF\xDA\xB2\xCC\xA7\xB2\xD9 03  " ;
static Uint8 vms_pal_4[16] = { 0x0C, 0x38, 0x31, 0x02, 0x16, 0x1A, 0x08, 0x1A, 0x08, 0x2D, 0x12, 0x04, 0x56, 0x2F, 0x54, 0x59 } ;
static char vms_name_5[18] = "CVS.S 2 REPLAY4 " ;
static char vms_comment_5[34] = "CAPCOM VS. SNK 2 \xD8\xCC\xDF\xDA\xB2\xCC\xA7\xB2\xD9 04  " ;
static Uint8 vms_pal_5[16] = { 0x0C, 0x38, 0x31, 0x02, 0x16, 0x1A, 0x08, 0x1A, 0x08, 0x2D, 0x12, 0x04, 0x56, 0x2F, 0x54, 0x5A } ;
static char vms_name_6[18] = "CVS.S 2 REPLAY5 " ;
static char vms_comment_6[34] = "CAPCOM VS. SNK 2 \xD8\xCC\xDF\xDA\xB2\xCC\xA7\xB2\xD9 05  " ;
static Uint8 vms_pal_6[16] = { 0x0C, 0x38, 0x31, 0x02, 0x16, 0x1A, 0x08, 0x1A, 0x08, 0x2D, 0x12, 0x04, 0x56, 0x2F, 0x54, 0x5B } ;
static char vms_name_7[18] = "CVS.S 2 REPLAY6 " ;
static char vms_comment_7[34] = "CAPCOM VS. SNK 2 \xD8\xCC\xDF\xDA\xB2\xCC\xA7\xB2\xD9 06  " ;
static Uint8 vms_pal_7[16] = { 0x0C, 0x38, 0x31, 0x02, 0x16, 0x1A, 0x08, 0x1A, 0x08, 0x2D, 0x12, 0x04, 0x56, 0x2F, 0x54, 0x5C } ;
static char vms_name_8[18] = "CVS.S 2 REPLAY7 " ;
static char vms_comment_8[34] = "CAPCOM VS. SNK 2 \xD8\xCC\xDF\xDA\xB2\xCC\xA7\xB2\xD9 07  " ;
static Uint8 vms_pal_8[16] = { 0x0C, 0x38, 0x31, 0x02, 0x16, 0x1A, 0x08, 0x1A, 0x08, 0x2D, 0x12, 0x04, 0x56, 0x2F, 0x54, 0x5D } ;
static char vms_name_9[18] = "CVS.S 2 REPLAY8 " ;
static char vms_comment_9[34] = "CAPCOM VS. SNK 2 \xD8\xCC\xDF\xDA\xB2\xCC\xA7\xB2\xD9 08  " ;
static Uint8 vms_pal_9[16] = { 0x0C, 0x38, 0x31, 0x02, 0x16, 0x1A, 0x08, 0x1A, 0x08, 0x2D, 0x12, 0x04, 0x56, 0x2F, 0x55, 0x54 } ;
static char vms_name_10[18] = "CVS.S 2 REPLAY9 " ;
static char vms_comment_10[34] = "CAPCOM VS. SNK 2 \xD8\xCC\xDF\xDA\xB2\xCC\xA7\xB2\xD9 09  " ;
static Uint8 vms_pal_10[16] = { 0x0C, 0x38, 0x31, 0x02, 0x16, 0x1A, 0x08, 0x1A, 0x08, 0x2D, 0x12, 0x04, 0x56, 0x2F, 0x55, 0x55 } ;
static char vms_name_11[18] = "CVS.S 2 UPLOAD  " ;
static char vms_comment_11[34] = "CAPCOM VS. SNK 2 \xB1\xAF\xCC\xDF\xDB\xB0\xC4\xDE\xCC\xA7\xB2\xD9  " ;
static Uint8 vms_pal_11[16] = { 0x0C, 0x38, 0x31, 0x02, 0x16, 0x1A, 0x08, 0x1A, 0x08, 0x2D, 0x12, 0x04, 0x56, 0x2F, 0x55, 0x56 } ;
static char vms_name_12[18] = "CVS.S 2 DNLOAD  " ;
static char vms_comment_12[34] = "CAPCOM VS. SNK 2 \xC0\xDE\xB3\xDD\xDB\xB0\xC4\xDE\xCC\xA7\xB2\xD9  " ;
static Uint8 vms_pal_12[16] = { 0x0C, 0x38, 0x31, 0x02, 0x16, 0x1A, 0x08, 0x1A, 0x08, 0x2D, 0x12, 0x04, 0x56, 0x2F, 0x55, 0x57 } ;
static char vms_name_13[18] = "CAP-MM__NET\xCC\xA7\xB2\xD9 " ;
static char vms_comment_13[34] = "\x83J\x83v\x83R\x83\x93 \xCF\xD9\xC1\xCF\xAF\xC1\xDD\xB8\xDE \xC8\xAF\xC4\xDC\xB0\xB8\xCC\xA7\xB2\xD9   " ;
static Uint8 vms_pal_13[16] = { 0x0C, 0x38, 0x14, 0x53, 0x3F, 0x4C, 0x22, 0x2E, 0x26, 0x29, 0x36, 0x02, 0x03, 0x4C, 0x55, 0x00 } ;
static char *vms_name_tbl[VMS_FILE_MAX] = {
	vms_name_0, vms_name_13, vms_name_1, vms_name_2, vms_name_3, vms_name_4, vms_name_5,
	vms_name_6, vms_name_7, vms_name_8, vms_name_9, vms_name_10, vms_name_1, vms_name_2,
	vms_name_3, vms_name_4, vms_name_5, vms_name_6, vms_name_7, vms_name_8, vms_name_9,
	vms_name_10, vms_name_0, vms_name_0, vms_name_0, vms_name_0, vms_name_11, vms_name_12,
} ;
static char *vms_comment_tbl[VMS_FILE_MAX] = {
	vms_comment_0, vms_comment_13, vms_comment_1, vms_comment_2, vms_comment_3, vms_comment_4, vms_comment_5,
	vms_comment_6, vms_comment_7, vms_comment_8, vms_comment_9, vms_comment_10, vms_comment_1, vms_comment_2,
	vms_comment_3, vms_comment_4, vms_comment_5, vms_comment_6, vms_comment_7, vms_comment_8, vms_comment_9,
	vms_comment_10, vms_comment_0, vms_comment_0, vms_comment_0, vms_comment_0, vms_comment_11, vms_comment_12,
} ;
static Uint8 *vms_pal_tbl[VMS_FILE_MAX] = {
	vms_pal_0, vms_pal_13, vms_pal_1, vms_pal_2, vms_pal_3, vms_pal_4, vms_pal_5,
	vms_pal_6, vms_pal_7, vms_pal_8, vms_pal_9, vms_pal_10, vms_pal_1, vms_pal_2,
	vms_pal_3, vms_pal_4, vms_pal_5, vms_pal_6, vms_pal_7, vms_pal_8, vms_pal_9,
	vms_pal_10, vms_pal_0, vms_pal_0, vms_pal_0, vms_pal_0, vms_pal_11, vms_pal_12,
} ;
static Uint8 vms_code_tbl2[256] = {
	0x76, 0xC6, 0x64, 0x6A, 0x9F, 0x81, 0x70, 0x4A, 0x39, 0x49, 0xB4, 0xC5, 0x11, 0x95, 0x65, 0x5A,
	0xB0, 0xA7, 0x87, 0xE3, 0xFD, 0xE1, 0x96, 0x9E, 0x08, 0x8F, 0x16, 0x8B, 0x27, 0x00, 0xAC, 0x3F,
	0x3B, 0x40, 0xE7, 0x2A, 0xB2, 0xD6, 0xCA, 0x1D, 0x13, 0xFC, 0xBE, 0xC7, 0x26, 0x22, 0xA1, 0xEF,
	0x0F, 0x28, 0x01, 0x75, 0x94, 0x99, 0x06, 0x0C, 0x45, 0x50, 0x91, 0xB6, 0xE9, 0x79, 0x47, 0x9C,
	0xD2, 0xAF, 0x20, 0xDB, 0x42, 0xA4, 0x5B, 0x66, 0x32, 0x57, 0x6C, 0xBC, 0xFF, 0x58, 0x7D, 0xC8,
	0x5F, 0x36, 0x17, 0x24, 0xE8, 0x1C, 0x7E, 0x05, 0x89, 0x9B, 0x4E, 0x54, 0x77, 0xFA, 0x93, 0x90,
	0x30, 0x84, 0x1E, 0x4F, 0x5D, 0xF9, 0xAA, 0xCB, 0x3E, 0x68, 0xC4, 0x59, 0x72, 0xB7, 0xEC, 0x03,
	0xD4, 0xD5, 0xD1, 0xED, 0x09, 0x7C, 0xAE, 0xCD, 0x14, 0x83, 0xE6, 0xDF, 0xBB, 0x21, 0x74, 0x48,
	0x82, 0xA2, 0x43, 0x37, 0x15, 0x6F, 0x2D, 0x6E, 0x3D, 0xF3, 0x3A, 0xDD, 0x62, 0x78, 0xB3, 0x33,
	0x0A, 0x9D, 0x44, 0x51, 0x2B, 0x63, 0x2F, 0xEB, 0xE5, 0xC0, 0xC2, 0x2C, 0x56, 0x80, 0xC3, 0x2E,
	0x1F, 0xB1, 0xA9, 0x07, 0xFE, 0x29, 0x67, 0xFB, 0x88, 0xF1, 0x98, 0x7A, 0xB9, 0xF2, 0x71, 0x4B,
	0xE4, 0xA6, 0xEA, 0x5C, 0xAB, 0xD0, 0x1B, 0x97, 0x1A, 0x55, 0xD9, 0xCE, 0x41, 0xF6, 0xAD, 0x5E,
	0x9A, 0xF4, 0xBD, 0x46, 0x8D, 0xA5, 0x34, 0x38, 0x8E, 0xD7, 0xF7, 0xCF, 0xF0, 0xBF, 0xCC, 0x0E,
	0x31, 0x7B, 0x3C, 0xA0, 0xA3, 0xB8, 0xE0, 0xEE, 0x4D, 0x7F, 0xE2, 0x52, 0x0B, 0x4C, 0xB5, 0x69,
	0x86, 0xDE, 0x25, 0xA8, 0x73, 0x8A, 0xD8, 0xD3, 0x53, 0x85, 0xC9, 0x6B, 0x92, 0x8C, 0x18, 0x6D,
	0xF8, 0x23, 0xC1, 0x10, 0x61, 0x0D, 0x35, 0xDC, 0xDA, 0x04, 0xF5, 0x02, 0x19, 0x60, 0x12, 0xBA,
} ;
/* the icons: sixteen colours and the picture of each kind of file */
static Uint8 vms_icon_pal[5][32] = {
	{ 0x20, 0xF4, 0x20, 0xF5, 0x30, 0xF6, 0x20, 0xF9, 0x20, 0xFB, 0x50, 0xF8, 0x20, 0xFF, 0x60, 0xFA, 0x40, 0xFF, 0x70, 0xFB, 0x70, 0xFF, 0x80, 0xFE, 0xB1, 0xFF, 0xD1, 0xFF, 0xF1, 0xFF, 0xF2, 0xFF },
	{ 0x0F, 0xF0, 0x1E, 0xF1, 0x3C, 0xF3, 0x5C, 0xF1, 0x4B, 0xF4, 0x7B, 0xF2, 0x5A, 0xF5, 0x8A, 0xF2, 0x69, 0xF6, 0x9A, 0xF2, 0xA9, 0xF3, 0xC9, 0xF3, 0xB4, 0xFB, 0xC3, 0xFC, 0xE1, 0xFE, 0xF0, 0xFF },
	{ 0x9F, 0xFC, 0x7F, 0xFB, 0x5F, 0xF8, 0x3F, 0xF6, 0x2F, 0xF4, 0xF1, 0xFF, 0xF2, 0xFF, 0xF2, 0xFF, 0xD1, 0xFF, 0xA1, 0xFF, 0x40, 0xF7, 0x20, 0xF4, 0x60, 0xFA, 0xFF, 0xFF, 0xBB, 0xFB, 0x00, 0xF0 },
	{ 0x78, 0xF5, 0x9A, 0xF0, 0x00, 0xFF, 0x44, 0xF5, 0xFF, 0xFF, 0xDD, 0xFD, 0x99, 0xF9, 0x77, 0xF7, 0x11, 0xF1, 0x00, 0xF0, 0x00, 0xF0, 0x00, 0xF0, 0x00, 0xF0, 0x00, 0xF0, 0x00, 0xF0, 0x00, 0xF0 },
	{ 0x44, 0xF5, 0x78, 0xF5, 0x9A, 0xF0, 0xF0, 0xFF, 0xFF, 0xFF, 0xDD, 0xFD, 0x99, 0xF9, 0x77, 0xF7, 0x11, 0xF1, 0x00, 0xF0, 0x00, 0xF0, 0x00, 0xF0, 0x00, 0xF0, 0x00, 0xF0, 0x00, 0xF0, 0x00, 0xF0 },
} ;
static Uint8 vms_icon_img[5][512] = {
	{
		0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66,
		0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66,
		0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x68, 0xA7,
		0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x68, 0xC9, 0x22,
		0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0xBD, 0x91, 0x06,
		0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x6E, 0xF7, 0x00, 0x66,
		0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x6C, 0xFF, 0x20, 0x06, 0x66,
		0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x68, 0x66, 0x6A, 0xEF, 0xE5, 0x00, 0x66, 0x66,
		0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0xB5, 0x05, 0xEF, 0xFE, 0x20, 0x28, 0x66, 0x66,
		0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0xDB, 0x00, 0x9F, 0xEF, 0xD0, 0x01, 0xAC, 0x14, 0x66,
		0x66, 0x66, 0x66, 0x66, 0x66, 0x68, 0xEF, 0x91, 0x0D, 0xFF, 0xFD, 0x00, 0x1C, 0xD0, 0x36, 0x66,
		0x66, 0x66, 0x66, 0x66, 0x68, 0xDF, 0xE2, 0x02, 0xEF, 0xFF, 0xC0, 0x01, 0xEE, 0x13, 0x66, 0x66,
		0x66, 0x66, 0x66, 0x66, 0xAF, 0xFF, 0x20, 0x5E, 0xFF, 0xFB, 0x00, 0x2E, 0xE1, 0x26, 0x66, 0x66,
		0x66, 0x66, 0x66, 0x6D, 0xFF, 0xFB, 0x09, 0xFF, 0xFF, 0xB0, 0x02, 0xEF, 0x50, 0x66, 0x66, 0x66,
		0x66, 0x66, 0x66, 0xEE, 0xFF, 0xC1, 0x9F, 0xFF, 0xFB, 0x00, 0x2E, 0xFC, 0x04, 0x66, 0x66, 0x66,
		0x66, 0x66, 0x6E, 0xFF, 0xFE, 0x5C, 0xFF, 0xFF, 0xC0, 0x05, 0xEF, 0xE0, 0x06, 0x66, 0x66, 0x66,
		0x66, 0x66, 0xEE, 0xFF, 0xFC, 0x9F, 0xFF, 0xFE, 0x10, 0x2E, 0xFF, 0x20, 0x66, 0x66, 0x66, 0x66,
		0x66, 0x6C, 0xFF, 0xFF, 0xFB, 0xFF, 0xFF, 0xF2, 0x02, 0xEF, 0xFC, 0x06, 0x66, 0x66, 0x66, 0x66,
		0x66, 0x6F, 0xFF, 0xFF, 0xFC, 0xFF, 0xFF, 0x90, 0x0E, 0xFF, 0xE1, 0x26, 0x66, 0x66, 0x66, 0x66,
		0x66, 0xCF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFC, 0x00, 0xDF, 0xFF, 0x50, 0x66, 0x66, 0x66, 0x66, 0x66,
		0x68, 0xFF, 0xFF, 0xFF, 0xEE, 0xEF, 0xE0, 0x0B, 0xFF, 0xFC, 0x04, 0x66, 0x66, 0x66, 0x66, 0x66,
		0x6A, 0xFF, 0xFF, 0xFF, 0xFD, 0xFF, 0x50, 0x5F, 0xFF, 0xF2, 0x16, 0x66, 0x66, 0x66, 0x66, 0x66,
		0x6B, 0xFF, 0xFF, 0xFF, 0xFC, 0xFD, 0x01, 0xEF, 0xEF, 0x90, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66,
		0x6B, 0xFF, 0xFF, 0xFF, 0xF9, 0xE1, 0x0D, 0xEF, 0xFD, 0x04, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66,
		0x6A, 0xFF, 0xFF, 0xFF, 0xF2, 0x70, 0x9F, 0xFF, 0xE1, 0x06, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66,
		0x66, 0xCF, 0xFF, 0xFF, 0xF7, 0x01, 0xEF, 0xFE, 0x20, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66,
		0x66, 0xBF, 0xFF, 0xFF, 0xFE, 0x1C, 0xFF, 0xE7, 0x06, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66,
		0x66, 0x6B, 0xFF, 0xFF, 0xFF, 0xFF, 0xFD, 0x10, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66,
		0x66, 0x66, 0x4C, 0xFF, 0xFF, 0xFE, 0xB0, 0x36, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66,
		0x66, 0x66, 0x64, 0x27, 0x77, 0x70, 0x06, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66,
		0x66, 0x66, 0x66, 0x43, 0x20, 0x06, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66,
		0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66,
	},
	{
		0xBB, 0xBB, 0xBB, 0xBB, 0xBB, 0xBB, 0xBB, 0xBB, 0xBB, 0xBB, 0xBB, 0xBB, 0xBB, 0xBB, 0xBB, 0xBB,
		0xB9, 0x00, 0x00, 0x00, 0x00, 0x7B, 0x70, 0x00, 0x00, 0x07, 0xB7, 0x00, 0x00, 0x00, 0x00, 0x5A,
		0x90, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x05,
		0x00, 0x2C, 0xFF, 0xFF, 0xFF, 0x00, 0x8D, 0xFF, 0xFF, 0xD8, 0x00, 0xFF, 0xFF, 0xFF, 0xFD, 0x20,
		0x00, 0xCF, 0xFF, 0xFF, 0xFF, 0x06, 0xFF, 0xFF, 0xFF, 0xFF, 0x60, 0xFF, 0xFF, 0xFF, 0xFF, 0xD0,
		0x04, 0xEF, 0xFC, 0x82, 0x22, 0x0C, 0xFF, 0xD8, 0x8D, 0xFF, 0xC0, 0xFF, 0xF0, 0x08, 0xEF, 0xF4,
		0x08, 0xFF, 0xE4, 0x00, 0x00, 0x0E, 0xFF, 0x40, 0x04, 0xFF, 0xE0, 0xFF, 0xF0, 0x00, 0xCF, 0xF6,
		0x08, 0xFF, 0xD0, 0x07, 0xBB, 0x0E, 0xFF, 0x00, 0x00, 0xFF, 0xE0, 0xFF, 0xF0, 0x00, 0xCF, 0xF6,
		0x08, 0xFF, 0xD0, 0x0B, 0xBB, 0x0E, 0xFF, 0x00, 0x00, 0xFF, 0xE0, 0xFF, 0xF0, 0x08, 0xEF, 0xF4,
		0x08, 0xFF, 0xD0, 0x0B, 0xBB, 0x0E, 0xFF, 0xFF, 0xFF, 0xFF, 0xE0, 0xFF, 0xFF, 0xFF, 0xFF, 0xD0,
		0x08, 0xFF, 0xD0, 0x0B, 0xBB, 0x0E, 0xFF, 0xFF, 0xFF, 0xFF, 0xE0, 0xFF, 0xFF, 0xFF, 0xFD, 0x00,
		0x08, 0xFF, 0xD0, 0x07, 0xBB, 0x0E, 0xFF, 0x00, 0x00, 0xFF, 0xE0, 0xFF, 0xF0, 0x00, 0x00, 0x05,
		0x08, 0xFF, 0xE4, 0x00, 0x00, 0x0E, 0xFF, 0x00, 0x00, 0xFF, 0xE0, 0xFF, 0xF0, 0x00, 0x00, 0x5A,
		0x04, 0xEF, 0xFC, 0x82, 0x22, 0x0E, 0xFF, 0x03, 0x30, 0xFF, 0xE0, 0xFF, 0xF0, 0x0B, 0xBB, 0xBB,
		0x00, 0xCF, 0xFF, 0xFF, 0xFF, 0x0E, 0xFF, 0x0B, 0x30, 0xFF, 0xE0, 0xFF, 0xF0, 0x0B, 0xBB, 0xBB,
		0x90, 0x2C, 0xFF, 0xFF, 0xFF, 0x0E, 0xFF, 0x0B, 0x30, 0xFF, 0xE0, 0xFF, 0xF0, 0x0B, 0xBB, 0xBB,
		0xB0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x5A,
		0x70, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x05,
		0x00, 0xFF, 0x80, 0x00, 0xFF, 0xF0, 0x0F, 0xFF, 0xFF, 0xFF, 0x0F, 0xFF, 0xFF, 0xFF, 0xFF, 0x00,
		0x00, 0xFF, 0xE2, 0x00, 0xFF, 0xF0, 0x0F, 0xFF, 0xFF, 0xFF, 0x0F, 0xFF, 0xFF, 0xFF, 0xFF, 0x00,
		0x00, 0xFF, 0xFC, 0x00, 0xFF, 0xF0, 0x0F, 0xFF, 0x66, 0x66, 0x06, 0x66, 0xFF, 0xF6, 0x66, 0x03,
		0x00, 0xFF, 0xFF, 0xC0, 0xFF, 0xF0, 0x0F, 0xFF, 0x00, 0x00, 0x00, 0x00, 0xFF, 0xF0, 0x00, 0x3A,
		0x00, 0xFF, 0xFF, 0xF8, 0xFF, 0xF0, 0x0F, 0xFF, 0x66, 0x66, 0x00, 0x00, 0xFF, 0xF0, 0x07, 0xBB,
		0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0xF0, 0x0F, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0xFF, 0xF0, 0x0B, 0xBB,
		0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0xF0, 0x0F, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0xFF, 0xF0, 0x0B, 0xBB,
		0x00, 0xFF, 0xF4, 0xFF, 0xFF, 0xF0, 0x0F, 0xFF, 0x00, 0x00, 0x00, 0x00, 0xFF, 0xF0, 0x0B, 0xBB,
		0x00, 0xFF, 0xF0, 0xCF, 0xFF, 0xF0, 0x0F, 0xFF, 0x00, 0x00, 0x00, 0x00, 0xFF, 0xF0, 0x0B, 0xBB,
		0x00, 0xFF, 0xF0, 0x0C, 0xFF, 0xF0, 0x0F, 0xFF, 0x66, 0x66, 0x00, 0x00, 0xFF, 0xF0, 0x0B, 0xBB,
		0x00, 0xFF, 0xF0, 0x04, 0xEF, 0xF0, 0x0F, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0xFF, 0xF0, 0x0B, 0xBB,
		0x00, 0xFF, 0xF0, 0x01, 0x8F, 0xF0, 0x0F, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0xFF, 0xF0, 0x0B, 0xBB,
		0x70, 0x00, 0x00, 0x30, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x70, 0x00, 0x00, 0x7B, 0xBB,
		0xB7, 0x00, 0x03, 0x93, 0x00, 0x0B, 0x70, 0x00, 0x00, 0x00, 0x07, 0xB7, 0x00, 0x07, 0xBB, 0xBB,
	},
	{
		0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44,
		0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44,
		0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x2C,
		0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x08, 0x9B,
		0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x08, 0x5C, 0xBB,
		0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x18, 0x78, 0xBB, 0x44,
		0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x39, 0x77, 0x9B, 0xB4, 0x44,
		0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x41, 0x57, 0x5C, 0xB4, 0x44, 0x44,
		0x4F, 0xFF, 0xFF, 0xFF, 0xF4, 0x4F, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xF4, 0x44,
		0x4F, 0xDD, 0xDD, 0xDE, 0xFF, 0x4F, 0xDD, 0xDD, 0xDD, 0xDD, 0xFF, 0xDD, 0xDD, 0xDE, 0xFF, 0x44,
		0x4F, 0xDD, 0xDD, 0xDD, 0xDF, 0xFF, 0xDD, 0xDD, 0xDD, 0xDD, 0xFF, 0xDD, 0xDD, 0xDD, 0xDF, 0xF4,
		0x4F, 0xDD, 0xFF, 0xFE, 0xDE, 0xFF, 0xDD, 0xFF, 0xFF, 0xFF, 0xFF, 0xDD, 0xFF, 0xFD, 0xDE, 0xF4,
		0x4F, 0xDD, 0xFF, 0xFF, 0xDD, 0xFF, 0xDD, 0xFF, 0xFF, 0xFF, 0xFF, 0xDD, 0xFF, 0xFF, 0xDD, 0xF4,
		0x4F, 0xDD, 0xFF, 0xFF, 0xDD, 0xFF, 0xDD, 0xFF, 0xFF, 0xFF, 0xFF, 0xDD, 0xFF, 0xFF, 0xDD, 0xF4,
		0x4F, 0xDD, 0xFF, 0xFF, 0xDD, 0xFF, 0xDD, 0xFF, 0xFF, 0xFF, 0xFF, 0xDD, 0xFF, 0xFF, 0xDD, 0xF4,
		0x4F, 0xDD, 0xFF, 0xFE, 0xDE, 0xFF, 0xDD, 0xDD, 0xDD, 0xDF, 0xFF, 0xDD, 0xFF, 0xFD, 0xDE, 0xF4,
		0x4F, 0xDD, 0xDD, 0xDD, 0xDF, 0xFF, 0xDD, 0xDD, 0xDD, 0xDF, 0xFF, 0xDD, 0xDD, 0xDD, 0xDF, 0xF4,
		0x4F, 0xDD, 0xDD, 0xDF, 0xFF, 0xFF, 0xDD, 0xFF, 0xFF, 0xFF, 0xFF, 0xDD, 0xDD, 0xDE, 0xFF, 0x44,
		0x4F, 0xDD, 0xFD, 0xDD, 0xFF, 0xFF, 0xDD, 0xFF, 0xFF, 0xFF, 0xFF, 0xDD, 0xFF, 0xFF, 0xF4, 0x44,
		0x4F, 0xDD, 0xFF, 0xDD, 0xDF, 0xFF, 0xDD, 0xFF, 0xFF, 0xFF, 0xFF, 0xDD, 0xF4, 0x44, 0x44, 0x44,
		0x4F, 0xDD, 0xFF, 0xFD, 0xDE, 0xFF, 0xDD, 0xFF, 0xFF, 0xFF, 0xFF, 0xDD, 0xF4, 0x44, 0x44, 0x44,
		0x4F, 0xDD, 0xF7, 0xFF, 0xDD, 0xDF, 0xDD, 0xDD, 0xDD, 0xDD, 0xFF, 0xDD, 0xF4, 0x44, 0x44, 0x44,
		0x4F, 0xDD, 0xF7, 0x7F, 0xFD, 0xDF, 0xDD, 0xDD, 0xDD, 0xDD, 0xFF, 0xDD, 0xF4, 0x44, 0x44, 0x44,
		0x4F, 0xFF, 0xF7, 0x77, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xF4, 0x44, 0x44, 0x44,
		0x49, 0x77, 0x77, 0x77, 0x5A, 0xCB, 0xC7, 0x77, 0x5B, 0xB4, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44,
		0x4A, 0x87, 0x77, 0x77, 0x7C, 0xBB, 0x57, 0x75, 0xAB, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44,
		0x44, 0x97, 0x77, 0x77, 0x75, 0xB9, 0x77, 0x5C, 0xB4, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44,
		0x44, 0xB9, 0x77, 0x77, 0x77, 0x57, 0x59, 0xBB, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44,
		0x44, 0x4B, 0xA9, 0x67, 0x77, 0x78, 0xAB, 0xB4, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44,
		0x44, 0x44, 0x4B, 0xAC, 0xCC, 0xCB, 0xB4, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44,
		0x44, 0x44, 0x44, 0x4B, 0xBB, 0xB4, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44,
		0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44,
	},
	{
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x99, 0x90, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x09, 0x92, 0x99, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x99, 0x22, 0x29, 0x90, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x09, 0x92, 0x22, 0x22, 0x99, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x99, 0x22, 0x22, 0x22, 0x29, 0x90, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x09, 0x92, 0x22, 0x22, 0x22, 0x22, 0x99, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x99, 0x22, 0x22, 0x22, 0x22, 0x22, 0x29, 0x90, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x09, 0x92, 0x22, 0x22, 0x22, 0x22, 0x22, 0x22, 0x99, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x09, 0x99, 0x99, 0x99, 0x99, 0x99, 0x99, 0x99, 0x99, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x88, 0x88, 0x80, 0x08, 0x88, 0x88, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x88, 0x88, 0x80, 0x08, 0x88, 0x88, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x87, 0x77, 0x77, 0x77, 0x77, 0x77, 0x77, 0x78, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x85, 0x55, 0x86, 0x55, 0x55, 0x68, 0x55, 0x58, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x08, 0x88, 0x83, 0x65, 0x55, 0x55, 0x56, 0x88, 0x88, 0x70, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x08, 0x65, 0x55, 0x55, 0x55, 0x55, 0x55, 0x55, 0x54, 0x70, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x08, 0x65, 0x88, 0x88, 0x88, 0x88, 0x88, 0x88, 0x54, 0x70, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x08, 0x65, 0x81, 0x11, 0x11, 0x11, 0x11, 0x18, 0x54, 0x70, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x08, 0x65, 0x81, 0x11, 0x11, 0x11, 0x11, 0x18, 0x54, 0x70, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x08, 0x65, 0x81, 0x11, 0x11, 0x11, 0x11, 0x18, 0x54, 0x70, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x08, 0x65, 0x81, 0x11, 0x11, 0x11, 0x11, 0x18, 0x54, 0x70, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x08, 0x65, 0x36, 0x66, 0x66, 0x66, 0x66, 0x63, 0x54, 0x70, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x08, 0x65, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x70, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x08, 0x65, 0x55, 0x55, 0x55, 0x55, 0x55, 0x55, 0x54, 0x70, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x08, 0x65, 0x78, 0x78, 0x75, 0x58, 0x68, 0x55, 0x54, 0x70, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x08, 0x65, 0x88, 0x78, 0x85, 0x55, 0x55, 0x55, 0x54, 0x70, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x08, 0x65, 0x77, 0x77, 0x75, 0x55, 0x55, 0x87, 0x54, 0x70, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x08, 0x65, 0x88, 0x78, 0x85, 0x58, 0x75, 0x88, 0x54, 0x70, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x08, 0x65, 0x78, 0x78, 0x75, 0x58, 0x85, 0x55, 0x56, 0x70, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x08, 0x86, 0x55, 0x55, 0x55, 0x55, 0x55, 0x55, 0x68, 0x70, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x08, 0x88, 0x88, 0x88, 0x88, 0x88, 0x88, 0x80, 0x00, 0x00, 0x00, 0x00,
	},
	{
		0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11,
		0x11, 0x11, 0x11, 0x11, 0x99, 0x99, 0x99, 0x99, 0x99, 0x99, 0x99, 0x99, 0x91, 0x11, 0x11, 0x11,
		0x11, 0x11, 0x11, 0x11, 0x99, 0x33, 0x33, 0x33, 0x33, 0x33, 0x33, 0x39, 0x91, 0x11, 0x11, 0x11,
		0x11, 0x11, 0x11, 0x11, 0x19, 0x93, 0x33, 0x33, 0x33, 0x33, 0x33, 0x99, 0x11, 0x11, 0x11, 0x11,
		0x11, 0x11, 0x11, 0x11, 0x11, 0x99, 0x33, 0x33, 0x33, 0x33, 0x39, 0x91, 0x11, 0x11, 0x11, 0x11,
		0x11, 0x11, 0x11, 0x11, 0x11, 0x19, 0x93, 0x33, 0x33, 0x33, 0x99, 0x11, 0x11, 0x11, 0x11, 0x11,
		0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x99, 0x33, 0x33, 0x39, 0x91, 0x11, 0x11, 0x11, 0x11, 0x11,
		0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x19, 0x93, 0x33, 0x99, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11,
		0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x99, 0x39, 0x91, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11,
		0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x19, 0x99, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11,
		0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11,
		0x11, 0x11, 0x11, 0x11, 0x11, 0x88, 0x88, 0x81, 0x18, 0x88, 0x88, 0x11, 0x11, 0x11, 0x11, 0x11,
		0x11, 0x11, 0x11, 0x11, 0x11, 0x88, 0x88, 0x81, 0x18, 0x88, 0x88, 0x11, 0x11, 0x11, 0x11, 0x11,
		0x11, 0x11, 0x11, 0x11, 0x87, 0x77, 0x77, 0x77, 0x77, 0x77, 0x77, 0x78, 0x11, 0x11, 0x11, 0x11,
		0x11, 0x11, 0x11, 0x11, 0x85, 0x55, 0x86, 0x55, 0x55, 0x68, 0x55, 0x58, 0x11, 0x11, 0x11, 0x11,
		0x11, 0x11, 0x11, 0x18, 0x88, 0x80, 0x65, 0x55, 0x55, 0x56, 0x88, 0x88, 0x71, 0x11, 0x11, 0x11,
		0x11, 0x11, 0x11, 0x18, 0x65, 0x55, 0x55, 0x55, 0x55, 0x55, 0x55, 0x54, 0x71, 0x11, 0x11, 0x11,
		0x11, 0x11, 0x11, 0x18, 0x65, 0x88, 0x88, 0x88, 0x88, 0x88, 0x88, 0x54, 0x71, 0x11, 0x11, 0x11,
		0x11, 0x11, 0x11, 0x18, 0x65, 0x82, 0x22, 0x22, 0x22, 0x22, 0x28, 0x54, 0x71, 0x11, 0x11, 0x11,
		0x11, 0x11, 0x11, 0x18, 0x65, 0x82, 0x22, 0x22, 0x22, 0x22, 0x28, 0x54, 0x71, 0x11, 0x11, 0x11,
		0x11, 0x11, 0x11, 0x18, 0x65, 0x82, 0x22, 0x22, 0x22, 0x22, 0x28, 0x54, 0x71, 0x11, 0x11, 0x11,
		0x11, 0x11, 0x11, 0x18, 0x65, 0x82, 0x22, 0x22, 0x22, 0x22, 0x28, 0x54, 0x71, 0x11, 0x11, 0x11,
		0x11, 0x11, 0x11, 0x18, 0x65, 0x06, 0x66, 0x66, 0x66, 0x66, 0x60, 0x54, 0x71, 0x11, 0x11, 0x11,
		0x11, 0x11, 0x11, 0x18, 0x65, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x71, 0x11, 0x11, 0x11,
		0x11, 0x11, 0x11, 0x18, 0x65, 0x55, 0x55, 0x55, 0x55, 0x55, 0x55, 0x54, 0x71, 0x11, 0x11, 0x11,
		0x11, 0x11, 0x11, 0x18, 0x65, 0x78, 0x78, 0x75, 0x58, 0x68, 0x55, 0x54, 0x71, 0x11, 0x11, 0x11,
		0x11, 0x11, 0x11, 0x18, 0x65, 0x88, 0x78, 0x85, 0x55, 0x55, 0x55, 0x54, 0x71, 0x11, 0x11, 0x11,
		0x11, 0x11, 0x11, 0x18, 0x65, 0x77, 0x77, 0x75, 0x55, 0x55, 0x87, 0x54, 0x71, 0x11, 0x11, 0x11,
		0x11, 0x11, 0x11, 0x18, 0x65, 0x88, 0x78, 0x85, 0x58, 0x75, 0x88, 0x54, 0x71, 0x11, 0x11, 0x11,
		0x11, 0x11, 0x11, 0x18, 0x65, 0x78, 0x78, 0x75, 0x58, 0x85, 0x55, 0x56, 0x71, 0x11, 0x11, 0x11,
		0x11, 0x11, 0x11, 0x18, 0x86, 0x55, 0x55, 0x55, 0x55, 0x55, 0x55, 0x68, 0x71, 0x11, 0x11, 0x11,
		0x11, 0x11, 0x11, 0x11, 0x18, 0x88, 0x88, 0x88, 0x88, 0x88, 0x88, 0x81, 0x11, 0x11, 0x11, 0x11,
	},
} ;
static void *vms_icon_pal_tbl[VMS_FILE_MAX] = {
	vms_icon_pal[0], vms_icon_pal[1], vms_icon_pal[2], vms_icon_pal[2], vms_icon_pal[2], vms_icon_pal[2], vms_icon_pal[2],
	vms_icon_pal[2], vms_icon_pal[2], vms_icon_pal[2], vms_icon_pal[2], vms_icon_pal[2], vms_icon_pal[2], vms_icon_pal[2],
	vms_icon_pal[2], vms_icon_pal[2], vms_icon_pal[2], vms_icon_pal[2], vms_icon_pal[2], vms_icon_pal[2], vms_icon_pal[2],
	vms_icon_pal[2], vms_icon_pal[0], vms_icon_pal[0], vms_icon_pal[0], vms_icon_pal[0], vms_icon_pal[3], vms_icon_pal[4],
} ;
static void *vms_icon_img_tbl[VMS_FILE_MAX] = {
	vms_icon_img[0], vms_icon_img[1], vms_icon_img[2], vms_icon_img[2], vms_icon_img[2], vms_icon_img[2], vms_icon_img[2],
	vms_icon_img[2], vms_icon_img[2], vms_icon_img[2], vms_icon_img[2], vms_icon_img[2], vms_icon_img[2], vms_icon_img[2],
	vms_icon_img[2], vms_icon_img[2], vms_icon_img[2], vms_icon_img[2], vms_icon_img[2], vms_icon_img[2], vms_icon_img[2],
	vms_icon_img[2], vms_icon_img[0], vms_icon_img[0], vms_icon_img[0], vms_icon_img[0], vms_icon_img[3], vms_icon_img[4],
} ;
static Uint8 vms_lcd_buf[48 * 32] = {
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 8, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 8, 8, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 8, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 8, 8, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 8, 0,
	8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 8, 0,
	0, 8, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 8, 0,
	0, 0, 8, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 8, 0,
	0, 0, 0, 8, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 8, 0,
	0, 0, 0, 0, 8, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0,
	0, 0, 0, 0, 8, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0,
	0, 0, 0, 0, 0, 8, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0,
	0, 0, 0, 0, 0, 8, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0,
	0, 0, 0, 0, 0, 0, 8, 0, 0, 8, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0,
	0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 8, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 8, 8, 8, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 8, 0, 0, 0, 0, 0, 0, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 8, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 8, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
} ;
/* the card screen's pictures: at rest, and while a task runs; two more that nothing shows */
static Uint8 vms_lcd_img[192] = {
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xC0, 0x00, 0x00, 0x00, 0x00, 0x03,
	0x80, 0x00, 0x00, 0x00, 0x00, 0x1F, 0x00, 0x00, 0x00, 0x00, 0x00, 0x76, 0x00, 0x00, 0x00, 0x00,
	0x19, 0xCC, 0x00, 0x00, 0x00, 0x00, 0x77, 0x18, 0x00, 0x00, 0x00, 0x01, 0xEC, 0x30, 0x00, 0x00,
	0x00, 0x07, 0x38, 0x61, 0x80, 0x00, 0x00, 0x0C, 0x60, 0xC7, 0x00, 0x00, 0x00, 0x39, 0xC1, 0x8C,
	0x03, 0xF8, 0x07, 0xFD, 0xEF, 0x7F, 0xEE, 0x0C, 0x0C, 0xE6, 0x39, 0xCD, 0xB9, 0xE6, 0x0B, 0x5A,
	0xD6, 0xB4, 0x37, 0xFA, 0x0B, 0xC2, 0x37, 0xB5, 0xAF, 0xFA, 0x0B, 0x5A, 0xF6, 0xB5, 0xAF, 0x3A,
	0x0C, 0xDA, 0x99, 0xCD, 0xAE, 0x3A, 0x1F, 0xFF, 0xFF, 0xFF, 0xEE, 0x7A, 0x30, 0xC0, 0xD6, 0x7F,
	0xE0, 0xF4, 0x20, 0x80, 0xD6, 0xFF, 0xF3, 0xE8, 0x61, 0x80, 0xEC, 0xBF, 0xEF, 0xD0, 0x41, 0x7F,
	0xFF, 0xFF, 0xDF, 0x3C, 0x41, 0x41, 0x34, 0xCF, 0xDE, 0x04, 0x41, 0x4F, 0x14, 0x1F, 0xBF, 0xE4,
	0x41, 0x41, 0x04, 0x3F, 0xBF, 0xEC, 0x61, 0xF9, 0x24, 0x9F, 0xBF, 0xC8, 0x20, 0xC1, 0x24, 0xCF,
	0x80, 0x18, 0x30, 0x7F, 0xFF, 0xFF, 0xFF, 0xF0, 0x18, 0x03, 0x00, 0x00, 0x00, 0x00, 0x0E, 0x0E,
	0x00, 0x00, 0x00, 0x00, 0x03, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
} ;
static Uint8 vms_lcd_img2[192] = {
	0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xE0, 0xE0, 0xE0, 0xC0, 0xC1, 0x83, 0xC4, 0x44, 0x44, 0x47,
	0x87, 0x0F, 0xC4, 0x47, 0xC7, 0xC0, 0x83, 0x07, 0xC0, 0x44, 0x44, 0x47, 0xC1, 0x83, 0xC4, 0x44,
	0x44, 0x47, 0xF1, 0xE3, 0xC4, 0x60, 0xE0, 0xC0, 0x83, 0x07, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
	0x00, 0x07, 0x38, 0x60, 0x00, 0x00, 0x00, 0x0C, 0x60, 0xC6, 0x00, 0x00, 0x00, 0x39, 0xC1, 0x9C,
	0x03, 0xF8, 0x07, 0xFD, 0xEF, 0x7F, 0xEE, 0x0C, 0x0C, 0xE6, 0x39, 0xCD, 0xB9, 0xE6, 0x0B, 0x5A,
	0xD6, 0xB4, 0x37, 0xFA, 0x0B, 0xC2, 0x37, 0xB5, 0xAF, 0xFA, 0x0B, 0x5A, 0xF6, 0xB5, 0xAF, 0x3A,
	0x0C, 0xDA, 0x99, 0xCD, 0xAE, 0x3A, 0x1F, 0xFF, 0xFF, 0xFF, 0xEE, 0x7A, 0x30, 0xC0, 0xD6, 0x7F,
	0xE0, 0xF4, 0x20, 0x80, 0xD6, 0xFF, 0xF3, 0xE8, 0x61, 0x80, 0xEC, 0xBF, 0xEF, 0xD0, 0x41, 0x7F,
	0xFF, 0xFF, 0xDF, 0x3C, 0x41, 0x41, 0x34, 0xCF, 0xDE, 0x04, 0x41, 0x4F, 0x14, 0x1F, 0xBF, 0xE4,
	0x41, 0x41, 0x04, 0x3F, 0xBF, 0xEC, 0x61, 0xF9, 0x24, 0x9F, 0xBF, 0xC8, 0x20, 0xC1, 0x24, 0xCF,
	0x80, 0x18, 0x30, 0x7F, 0xFF, 0xFF, 0xFF, 0xF0, 0x18, 0x03, 0x00, 0x00, 0x00, 0x00, 0x0E, 0x0E,
	0x00, 0x00, 0x00, 0x00, 0x03, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
} ;
static Uint8 vms_lcd_img3[192] = {
	0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
	0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
	0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFF, 0xFE,
	0x00, 0x00, 0x00, 0x01, 0x8C, 0x92, 0x00, 0x00, 0x00, 0x01, 0x04, 0x92, 0x00, 0x00, 0x00, 0x01,
	0x24, 0xB2, 0x00, 0x00, 0x00, 0x01, 0x24, 0xB2, 0x00, 0x00, 0x00, 0x01, 0x24, 0x32, 0x00, 0x00,
	0x00, 0x01, 0x24, 0x32, 0x00, 0x00, 0x00, 0x01, 0x24, 0xB2, 0x00, 0x00, 0x00, 0x01, 0x24, 0x9E,
	0x00, 0x00, 0x00, 0x01, 0x04, 0x92, 0x00, 0x00, 0x00, 0x01, 0x8C, 0x92, 0x00, 0x00, 0x00, 0x00,
	0xFF, 0xFE, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
	0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
	0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
} ;
static Uint8 vms_lcd_img4[192] = {
	0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
	0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
	0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0xFF, 0xFF, 0x7F,
	0xF3, 0xC0, 0x02, 0x08, 0x61, 0xC6, 0x1A, 0x40, 0x02, 0x08, 0x20, 0x82, 0x0A, 0x40, 0x02, 0x79,
	0x24, 0x92, 0x4A, 0x40, 0x02, 0x79, 0x24, 0x92, 0x4A, 0x40, 0x02, 0x19, 0x24, 0x92, 0x0A, 0x40,
	0x02, 0x18, 0x61, 0x92, 0x1A, 0x40, 0x02, 0x78, 0x20, 0x92, 0x4A, 0x40, 0x02, 0x79, 0x24, 0x92,
	0x4B, 0xC0, 0x02, 0x09, 0x24, 0x82, 0x4A, 0x40, 0x02, 0x09, 0x24, 0xC6, 0x4A, 0x40, 0x03, 0xFF,
	0xFF, 0xFF, 0xFB, 0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
	0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
	0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
} ;
/* each character's name in three letters, for the upload file */
static char *vms_chr_name[PL_MAX] = {
	"RYU", "KEN", "CHU", "GUI", "ZAN", "DHA", "HON", "BLA",
	"BAL", "SAG", "VEG", "SAK", "CAM", "GOU", "MOR", "RY2",
	"KYO", "IOR", "TER", "RYO", "MAI", "KIM", "GEE", "YAM",
	"RAI", "RUG", "VIC", "BEN", "YUR", "KIN", "NAK", "IO2",
#ifdef CVS2_REV2
	"BIS", "DAN", "JOE", "EAG", "MAK", "KSK", "ATH", "CHA",
	"TOD", "ROK", "HIB", "HAO", "YUN", "SGK", "GOD", "ROL",
#else
	"BIS", "DAN", "JOE", "EAG", "MAK", "KYS", "ATH", "CHN",
	"TOU", "ROC", "HIB", "HAO", "YUN", "GO2", "RU2", "ROL",
#endif
} ;
/* each ranking's letter */
static char vms_rank_kind[8] = { 'G', 'G', 'G', 'V', 'V', 'V', 'S', 'S' } ;
#ifdef CVS2_REV2
/* the letters of the names entered (on the US disc, read by nothing) */
static char vms_name_chr[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ.,0123456789!?-& _abc@yz" ;
#endif
#ifdef TARGET_DC
extern int serial_get( char *buf ) ;
extern int sprintf( char *s, const char *format, ... ) ;
#endif

static VMS_SLOT vms_slot[VMS_PORT_MAX] ;
static Sint32 vms_mount_port ;	/* the port whose card is mounted, -1 for none */
static Sint32 vms_task_port ;	/* the port a card task works on */
static Uint32 vms_busy_bit ;	/* a bit for each port waiting on the backup library's callback */
static Sint32 vms_task_flag ;	/* a card task is running; vms_main waits */
static Sint32 vms_task_step ;	/* where a card task is, 0 to 5 */
static Sint32 unk_0C1C482C[5] ;	/* never used */
static Sint32 vms_col_no ;	/* the character whose edited colours tasks 22 and 23 load or save, -1 all */
static Sint32 vms_groove_no ;	/* the edited groove tasks 24 and 25 load or save, -1 both */
#ifdef TARGET_US
static Uint32 vms_out_bit ;	/* a bit for each port whose card was taken out since its replays' heads were read */
#endif
static Sint8 unk_0C1C4848[4] ;
static Sint32 unk_0C1C484C ;
static Sint32 unk_0C1C4850 ;
static Uint8 vms_disk_work[( 122 << 9 ) + 32] ;

static Uint32 vms_check_file( int no ) ;
static int vms_port_file_ck( int no, int port ) ;
static int vms_save_task( int no, int port, void *data, int size ) ;
static int vms_load_task( int no, int port, void *data ) ;
static void vms_callback_set( void ) ;
static Sint32 vms_callback( Sint32 port, Sint32 func, Sint32 result, Sint32 param ) ;
static int vms_file_make() ;
static int vms_file_save( int no, int port, void *data, int size ) ;
static int vms_file_unpack( int no, void *data ) ;
static int vms_file_load( int no, int port ) ;
static void vms_data_make( int no, void *data, int size ) ;
static Uint8 vms_sum( Uint8 *p, Uint8 *end ) ;
static Uint8 vms_sum2( Uint8 *p, Uint8 *end ) ;
#ifdef TARGET_DC
static void vms_code( void ) ;
static void vms_decode( void ) ;
#endif
static void vms_lcd_conv( void *src ) ;
static void vms_lcd_put( int port ) ;

/****************************************************************/
/*			The date of the system file on a port's card; -1	*/
/*			while the card has not answered						*/
/****************************************************************/
int vms_date_get( port, date )
int port ;
VMS_DATE *date ;
{
	int ret ;

	ret = vms_card_ck( port ) ;
	if( ret == -1 ) return -1 ;
	date->year = vms_slot[port].year ;
	date->month = vms_slot[port].month ;
	date->day = vms_slot[port].day ;
	date->hour = vms_slot[port].hour ;
	date->minute = vms_slot[port].minute ;
	date->second = vms_slot[port].second ;
	date->dayofweek = vms_slot[port].week ;
	return 0 ;
}

/****************************************************************/
/*			The ports whose card has the system file, and		*/
/*			whether one port's has it							*/
/****************************************************************/
int vms_check_sys_file( void )
{
	return vms_check_file( VMS_FILE_SYS ) ;
}

/****************************************************************/
int vms_port_sys_ck( port )
int port ;
{
	return vms_port_file_ck( VMS_FILE_SYS, port ) ;
}

/****************************************************************/
/*			The same for the network file and the upload file	*/
/****************************************************************/
int vms_check_net_file( void )
{
	return vms_check_file( VMS_FILE_NET ) ;
}

/****************************************************************/
int vms_check_upl_file( void )
{
	return vms_check_file( VMS_FILE_UPL ) ;
}

/****************************************************************/
int vms_port_net_ck( port )
int port ;
{
	return vms_port_file_ck( VMS_FILE_NET, port ) ;
}

/****************************************************************/
/*			The ports whose card has any of the replays			*/
/****************************************************************/
int vms_check_rd_file( void )
{
	VMS_SLOT *s ;
	int i, mask ;

	for( s = vms_slot ; s < &vms_slot[VMS_PORT_MAX] ; s ++ ){
		if( s->func == 18 && s->result == 0xffff0000 ) return -1 ;
	}
	mask = 0 ;
	for( i = 0 ; i < VMS_PORT_MAX ; i ++ ){
		if( vms_slot[i].func == 18 || vms_slot[i].func == 1 ){
			if( vms_slot[i].file[2] == 2 || vms_slot[i].file[3] == 2 || vms_slot[i].file[4] == 2
			 || vms_slot[i].file[5] == 2 || vms_slot[i].file[6] == 2 || vms_slot[i].file[7] == 2
			 || vms_slot[i].file[8] == 2 || vms_slot[i].file[9] == 2 || vms_slot[i].file[10] == 2
			 || vms_slot[i].file[11] == 2 ) mask |= 1 << i ;
		}
	}
	return mask ;
}

/****************************************************************/
/*			The ports whose card has 12, 6, 4 or 30 blocks		*/
/*			free; -1 while one has not answered					*/
/****************************************************************/
int vms_check_free_12( void )
{
	int i, mask, ret ;

	mask = 0 ;
	for( i = 0 ; i < VMS_PORT_MAX ; i ++ ){
		ret = vms_card_ck( i ) ;
		if( ret == -1 ) return -1 ;
		if( ret & ( 1 << i ) ){
			if( vms_slot[i].free_blocks >= 12 ) mask |= 1 << i ;
		}
	}
	return mask ;
}

/****************************************************************/
int vms_check_free_6( void )
{
	int i, mask, ret ;

	mask = 0 ;
	for( i = 0 ; i < VMS_PORT_MAX ; i ++ ){
		ret = vms_card_ck( i ) ;
		if( ret == -1 ) return -1 ;
		if( ret & ( 1 << i ) ){
#ifdef CVS2_REV2
			if( vms_slot[i].free_blocks >= 9 ) mask |= 1 << i ;	/* the US disc's and the Dreamcast's file is bigger */
#else
			if( vms_slot[i].free_blocks >= 6 ) mask |= 1 << i ;
#endif
		}
	}
	return mask ;
}

/****************************************************************/
int vms_check_free_4( void )
{
	int i, mask, ret ;

	mask = 0 ;
	for( i = 0 ; i < VMS_PORT_MAX ; i ++ ){
		ret = vms_card_ck( i ) ;
		if( ret == -1 ) return -1 ;
		if( ret & ( 1 << i ) ){
			if( vms_slot[i].free_blocks >= 4 ) mask |= 1 << i ;
		}
	}
	return mask ;
}

/****************************************************************/
int vms_check_free_30( void )
{
	int i, mask, ret ;

	mask = 0 ;
	for( i = 0 ; i < VMS_PORT_MAX ; i ++ ){
		ret = vms_card_ck( i ) ;
		if( ret == -1 ) return -1 ;
		if( ret & ( 1 << i ) ){
			if( vms_slot[i].free_blocks >= 30 ) mask |= 1 << i ;
		}
	}
	return mask ;
}

/****************************************************************/
/*			1 when a port's card has 30 blocks free				*/
/****************************************************************/
int vms_port_free_30( int port )
{
	int ok, ret ;

	ok = 0 ;
	ret = vms_card_ck( port ) ;
	if( ret == -1 ) return -1 ;
	if( ret & ( 1 << port ) ){
		if( vms_slot[port].free_blocks >= 30 ) ok = 1 ;
	}
	return ok ;
}

/****************************************************************/
/*			The card tasks of saving each file					*/
/****************************************************************/
int vms_sys_save( port )
int port ;
{
	return vms_save_task( VMS_FILE_SYS, port, NULL, 0 ) ;
}

/****************************************************************/
int vms_net_save( port )
int port ;
{
	return vms_save_task( VMS_FILE_NET, port, NULL, 0 ) ;
}

/****************************************************************/
int vms_rd_save( port, no )
int port ;
int no ;
{
	return vms_save_task( no + VMS_FILE_RD, port, NULL, 0 ) ;
}

/****************************************************************/
int vms_sys_save22( port, x )
int port ;
int x ;
{
	vms_col_no = x ;
	return vms_save_task( 22, port, NULL, 0 ) ;
}

/****************************************************************/
int vms_sys_save24( port, x )
int port ;
int x ;
{
	vms_groove_no = x ;
	return vms_save_task( 24, port, NULL, 0 ) ;
}

/****************************************************************/
int vms_upl_save( port )
int port ;
{
	return vms_save_task( VMS_FILE_UPL, port, NULL, 0 ) ;
}

/****************************************************************/
/*			The card tasks of loading each file					*/
/****************************************************************/
int vms_sys_load( port )
int port ;
{
	return vms_load_task( VMS_FILE_SYS, port, NULL ) ;
}

/****************************************************************/
int vms_net_load( port )
int port ;
{
	return vms_load_task( VMS_FILE_NET, port, NULL ) ;
}

/****************************************************************/
int vms_rd_load( port, no )
int port ;
int no ;
{
	return vms_load_task( no + VMS_FILE_RD, port, NULL ) ;
}

/****************************************************************/
int vms_rd_head_load( port, no )
int port ;
int no ;
{
#ifdef TARGET_US
	vms_out_bit &= ~( 1 << port ) ;
#endif
	return vms_load_task( no + VMS_FILE_RD_HEAD, port, NULL ) ;
}

/****************************************************************/
int vms_sys_load22( port, x )
int port ;
int x ;
{
	vms_col_no = x ;
	return vms_load_task( 22, port, NULL ) ;
}

/****************************************************************/
int vms_sys_load23( port, x )
int port ;
int x ;
{
	vms_col_no = x ;
	return vms_load_task( 23, port, NULL ) ;
}

/****************************************************************/
int vms_sys_load24( port, x )
int port ;
int x ;
{
	vms_groove_no = x ;
	return vms_load_task( 24, port, NULL ) ;
}

/****************************************************************/
int vms_sys_load25( port, x )
int port ;
int x ;
{
	vms_groove_no = x ;
	return vms_load_task( 25, port, NULL ) ;
}

#ifdef TARGET_US
/****************************************************************/
/*			1 when the port's card was taken out since its		*/
/*			replays' heads were read							*/
/****************************************************************/
int vms_out_ck( port )
int port ;
{
	if( vms_out_bit & ( 1 << port ) ) return 1 ;
	return 0 ;
}
#endif

/****************************************************************/
void vms_init( void )
{
	int i, j ;

	vms_mount_port = -1 ;
	vms_task_flag = 0 ;
	vms_busy_bit = 0 ;
#ifdef TARGET_US
	vms_out_bit = vms_task_step = 0 ;
#else
	vms_task_step = 0 ;
#endif
	for( i = 0 ; i < VMS_PORT_MAX ; i ++ ){
		vms_slot[i].port = 0 ;
		vms_slot[i].func = 2 ;
		vms_slot[i].result = 0xffff0000 ;
		vms_slot[i].disk_blocks = 122 ;
		vms_slot[i].param = vms_slot[i].free_blocks = vms_slot[i].year = vms_slot[i].month = vms_slot[i].day
			= vms_slot[i].hour = vms_slot[i].minute = vms_slot[i].second = vms_slot[i].week = 0 ;
		for( j = 0 ; j < VMS_FILE_MAX ; j ++ ) vms_slot[i].file[j] = 0 ;
	}
	syTmrGenSetClock( 4 ) ;
	syTmrGenStart() ;
	buInit( 122, 0xff, NULL, vms_callback_set ) ;
	if( 0 ) ;	/* left out of the build */
	unk_0C1C4848[3] = unk_0C1C4848[2] = unk_0C1C4848[1] = unk_0C1C4848[0] = 0 ;
	vms_groove_no = vms_col_no = unk_0C1C4850 = unk_0C1C484C = 0 ;
}

/****************************************************************/
void vms_exit( void )
{
	buExit() ;
}

/****************************************************************/
/*			Each frame: lets a card be read or put away			*/
/****************************************************************/
void vms_main( int flag )
{
	int i, no ;
	Sint32 ret ;

#ifndef TARGET_DC
	if( !flag ) return ;
#endif
	if( vms_task_flag ) return ;
	if( vms_busy_bit ) return ;
	i = 0 ;
	do {
		if( vms_slot[i].func == 18 && vms_slot[i].result == 0xffff0000 ){
			if( ( no = vms_mount_port ) != -1 ){
				ret = buUnmount( vms_slot[no].port ) ;
				if( ret == 0 ){
					vms_slot[vms_mount_port].func = 18 ;
					vms_mount_port = -1 ;
					return ;
				}
			} else {
				ret = buMountDisk( vms_slot[i].port, vms_disk_work, ( vms_slot[i].disk_blocks << 9 ) + 32 ) ;
				if( ret == 0 ){
					vms_busy_bit |= 1 << i ;
					break ;
				}
			}
		}
next : ;	/* nothing jumps here */
		i ++ ;
	} while( i < VMS_PORT_MAX ) ;
}

/****************************************************************/
/*			The ports whose card has answered; -1 while one		*/
/*			is still being read									*/
/****************************************************************/
int vms_check_unit( void )
{
	VMS_SLOT *s ;
	int i, mask ;

	for( s = vms_slot ; s < &vms_slot[VMS_PORT_MAX] ; s ++ ){
		if( s->func == 18 && s->result == 0xffff0000 ) return -1 ;
	}
	mask = 0 ;
	for( i = 0 ; i < VMS_PORT_MAX ; i ++ ){
		if( vms_slot[i].func == 18 || vms_slot[i].func == 1 ){
			if( vms_slot[i].result != 0xffff0000 ) mask |= 1 << i ;
		}
	}
	return mask ;
}

/****************************************************************/
/*			The same, without waiting for the cards still		*/
/*			being read											*/
/****************************************************************/
int vms_ports_card_now_ck( void )
{
	int i, mask ;

	mask = 0 ;
	for( i = 0 ; i < VMS_PORT_MAX ; i ++ ){
		if( vms_slot[i].func == 18 || vms_slot[i].func == 1 ){
			if( vms_slot[i].result != 0xffff0000 ) mask |= 1 << i ;
		}
	}
	return mask ;
}

/****************************************************************/
/*			What a port's card shows: -1 while it has not		*/
/*			answered, else its bit if it has					*/
/****************************************************************/
int vms_card_ck( int port )
{
	int mask ;

	if( vms_slot[port].func == 18 && vms_slot[port].result == 0xffff0000 ) return -1 ;
	mask = 0 ;
	if( vms_slot[port].func == 18 || vms_slot[port].func == 1 ){
		if( vms_slot[port].result != 0xffff0000 ) mask |= 1 << port ;
	}
	return mask ;
}

/****************************************************************/
/*			1 when a port's card has one of the files			*/
/****************************************************************/
int vms_file_ck( int no, int port )
{
	if( vms_slot[port].file[no] == 2 ) return 1 ;
	return 0 ;
}

/****************************************************************/
/*			0 when the system file or the network file is not	*/
/*			on a port's card and has no room there				*/
/****************************************************************/
int vms_room_ck( no, port )
int no ;
int port ;
{
	if( vms_file_ck( no, port ) ) return 1 ;
	if( vms_need_blocks[no] > vms_slot[port].free_blocks ) return 0 ;
	return 1 ;
}

/****************************************************************/
int vms_free_get( int port )
{
	return vms_slot[port].free_blocks ;
}

/*==============================================================*/
/*			The card task of saving a file, step by step: -1	*/
/*			until it is done, then how it came out				*/
/*==============================================================*/
#ifdef CVS2_REV2
static int vms_save_task( int no, int port, void *data, int size )
{
	BU_FILE_INFO info ;
	int rc ;

	switch( vms_task_step ){
	case 0:
		Sys->vm_busy_flag = 1 ;
		vms_task_flag = 1 ;
		vms_task_port = port ;
		vms_lcd_conv( vms_lcd_img2 ) ;
		vms_lcd_put( vms_task_port ) ;
		vms_task_step = 1 ;
	case 1:
		if( vms_mount_port == vms_task_port ){
			vms_task_step = 3 ;
		}
		else {
			if( vms_mount_port != -1 ){
				if( !( vms_busy_bit & ( 1 << port ) ) ){
					rc = buUnmount( vms_slot[vms_mount_port].port ) ;
					if( !rc ){
						vms_slot[vms_mount_port].func = 18 ;
						vms_mount_port = -1 ;
						vms_task_step = 2 ;
					}
				}
			}
			else {
				vms_task_step = 2 ;
			}
		}
		break ;
	case 2:
		if( !( vms_busy_bit & ( 1 << port ) ) ){
			rc = buMountDisk( vms_slot[vms_task_port].port, vms_disk_work, ( vms_slot[vms_task_port].disk_blocks << 9 ) + 32 ) ;
			if( !rc ){
				vms_busy_bit |= 1 << port ;
				vms_task_step = 3 ;
			}
			else if( rc == -1 ){
				vms_task_step = 5 ;
				vms_slot[vms_task_port].result = BU_ERR_BUSY ;
			}
		}
		break ;
	case 3:
		if( !( vms_busy_bit & ( 1 << port ) ) ) vms_task_step = 4 ;
		break ;
	case 4:
		if( !( vms_busy_bit & ( 1 << port ) ) ){
			if( vms_mount_port == vms_task_port ){
				vms_data_make( no, data, size ) ;
				rc = vms_file_save( no, vms_slot[vms_mount_port].port, data, size ) ;
				switch( rc ){
				default:
					return -1 ;
				case 0:
					vms_busy_bit |= 1 << port ;
					break ;
				}
			}
			vms_task_step = 5 ;
		}
		break ;
	case 5:
		if( !( vms_busy_bit & ( 1 << port ) ) ){
			rc = buGetFileInfo( vms_slot[vms_task_port].port, vms_file_name[no], &info ) ;
			switch( no ){
			case VMS_FILE_SYS:	/* only the system file's saves keep its date */
			case 22:
			case 24:
				if( rc == 0 ){
					vms_slot[vms_slot[vms_task_port].port].year = info.year ;
					vms_slot[vms_slot[vms_task_port].port].month = info.month ;
					vms_slot[vms_slot[vms_task_port].port].day = info.day ;
					vms_slot[vms_slot[vms_task_port].port].hour = info.hour ;
					vms_slot[vms_slot[vms_task_port].port].minute = info.minute ;
					vms_slot[vms_slot[vms_task_port].port].second = info.second ;
					vms_slot[vms_slot[vms_task_port].port].week = info.week ;
				} else {
					vms_slot[vms_slot[vms_task_port].port].year = 0 ;
					vms_slot[vms_slot[vms_task_port].port].month = 0 ;
					vms_slot[vms_slot[vms_task_port].port].day = 0 ;
					vms_slot[vms_slot[vms_task_port].port].hour = 0 ;
					vms_slot[vms_slot[vms_task_port].port].minute = 0 ;
					vms_slot[vms_slot[vms_task_port].port].second = 0 ;
					vms_slot[vms_slot[vms_task_port].port].week = 0 ;
				}
			}
			vms_lcd_conv( vms_lcd_img ) ;
			vms_lcd_put( vms_task_port ) ;
			vms_task_step = 0 ;
			vms_task_flag = 0 ;
			Sys->vm_busy_flag = 0 ;
			return vms_slot[vms_task_port].result ;
		}
		return -1 ;
	}
	return -1 ;
}
#else
static int vms_save_task( int no, int port, void *data, int size )
{
	BU_FILE_INFO info ;
	int rc ;

	switch( vms_task_step ){
	case 0:
		Sys->vm_busy_flag = 1 ;
		vms_task_flag = 1 ;
		vms_task_port = port ;
		vms_lcd_conv( vms_lcd_img2 ) ;
		vms_lcd_put( vms_task_port ) ;
		vms_task_step = 1 ;
	case 1:
		if( vms_mount_port == vms_task_port ){
			vms_task_step = 3 ;
			break ;
		}
		if( vms_mount_port != -1 ){
			if( !( vms_busy_bit & ( 1 << port ) ) ){
				rc = buUnmount( vms_slot[vms_mount_port].port ) ;
				if( !rc ){
					vms_slot[vms_mount_port].func = 18 ;
					vms_mount_port = -1 ;
					vms_task_step = 2 ;
				}
			}
		}
		else {
			vms_task_step = 2 ;
		}
		break ;
	case 2:
		if( !( vms_busy_bit & ( 1 << port ) ) ){
			rc = buMountDisk( vms_slot[vms_task_port].port, vms_disk_work, ( vms_slot[vms_task_port].disk_blocks << 9 ) + 32 ) ;
			if( !rc ){
				vms_busy_bit |= 1 << port ;
				vms_task_step = 3 ;
			}
		}
		break ;
	case 3:
		if( !( vms_busy_bit & ( 1 << port ) ) ) vms_task_step = 4 ;
		break ;
	case 4:
		if( !( vms_busy_bit & ( 1 << port ) ) ){
			if( vms_mount_port == vms_task_port ){
				vms_data_make( no, data, size ) ;
				rc = vms_file_save( no, vms_slot[vms_mount_port].port, data, size ) ;
				switch( rc ){
				default:
					return -1 ;
				case 0:
					vms_busy_bit |= 1 << port ;
					break ;
				}
			}
			vms_task_step = 5 ;
		}
		break ;
	case 5:
		if( !( vms_busy_bit & ( 1 << port ) ) ){
			rc = buGetFileInfo( vms_slot[vms_mount_port].port, vms_file_name[no], &info ) ;
			if( rc == 0 ){
				vms_slot[vms_slot[vms_mount_port].port].year = info.year ;
				vms_slot[vms_slot[vms_mount_port].port].month = info.month ;
				vms_slot[vms_slot[vms_mount_port].port].day = info.day ;
				vms_slot[vms_slot[vms_mount_port].port].hour = info.hour ;
				vms_slot[vms_slot[vms_mount_port].port].minute = info.minute ;
				vms_slot[vms_slot[vms_mount_port].port].second = info.second ;
				vms_slot[vms_slot[vms_mount_port].port].week = info.week ;
			} else {
				vms_slot[vms_slot[vms_mount_port].port].year = 0 ;
				vms_slot[vms_slot[vms_mount_port].port].month = 0 ;
				vms_slot[vms_slot[vms_mount_port].port].day = 0 ;
				vms_slot[vms_slot[vms_mount_port].port].hour = 0 ;
				vms_slot[vms_slot[vms_mount_port].port].minute = 0 ;
				vms_slot[vms_slot[vms_mount_port].port].second = 0 ;
				vms_slot[vms_slot[vms_mount_port].port].week = 0 ;
			}
			vms_lcd_conv( vms_lcd_img ) ;
			vms_lcd_put( vms_task_port ) ;
			vms_task_step = 0 ;
			vms_task_flag = 0 ;
			Sys->vm_busy_flag = 0 ;
			return vms_slot[vms_task_port].result ;
		}
		return -1 ;
	}
	return -1 ;
}
#endif

/*==============================================================*/
/*			The card task of loading a file: its first steps	*/
/*			are the saving task's								*/
/*==============================================================*/
static int vms_load_task( no, port, data )
int no ;
int port ;
void *data ;
{
	int ret ;

	switch( vms_task_step ){
	case 0:
		Sys->vm_busy_flag = 1 ;
		vms_task_flag = 1 ;
		vms_task_port = port ;
		vms_lcd_conv( vms_lcd_img2 ) ;
		vms_lcd_put( vms_task_port ) ;
		vms_task_step = 1 ;
	case 1:
		if( vms_mount_port == vms_task_port ){
			vms_task_step = 3 ;
		}
		else {
			if( vms_mount_port != -1 ){
				if( !( vms_busy_bit & ( 1 << port ) ) ){
					ret = buUnmount( vms_slot[vms_mount_port].port ) ;
					if( !ret ){
						vms_slot[vms_mount_port].func = 18 ;
						vms_mount_port = -1 ;
						vms_task_step = 2 ;
					}
				}
			}
			else {
				vms_task_step = 2 ;
			}
		}
		break ;
	case 2:
		if( !( vms_busy_bit & ( 1 << port ) ) ){
			ret = buMountDisk( vms_slot[vms_task_port].port, vms_disk_work, ( vms_slot[vms_task_port].disk_blocks << 9 ) + 32 ) ;
			if( !ret ){
				vms_busy_bit |= 1 << port ;
				vms_task_step = 3 ;
			}
#ifdef CVS2_REV2
			else if( ret == -1 ){
				vms_task_step = 5 ;
				vms_slot[vms_task_port].result = BU_ERR_BUSY ;
			}
#endif
		}
		break ;
	case 3:
		if( !( vms_busy_bit & ( 1 << port ) ) ){
			if( vms_mount_port == vms_task_port ){
				ret = vms_file_load( no, vms_slot[vms_mount_port].port ) ;
				switch( ret ){
				case 0:
					vms_busy_bit |= 1 << port ;
					vms_task_step = 4 ;
					break ;
				case BU_ERR_NOT_FOUND:
					vms_task_step = 5 ;
					vms_slot[vms_task_port].result = ret ;
					break ;
				case BU_ERR_03:
					vms_task_step = 5 ;
					vms_slot[vms_task_port].result = ret ;
					break ;
				case BU_ERR_BUSY:
					vms_task_step = 5 ;
					vms_slot[vms_task_port].result = ret ;
					break ;
				case -1:
					vms_task_step = 5 ;
					vms_slot[vms_task_port].result = ret ;
					break ;
				}
			} else {
				vms_task_step = 5 ;
				vms_slot[vms_task_port].result = BU_ERR_BUSY ;
			}
		}
		break ;
	case 4:
		if( !( vms_busy_bit & ( 1 << port ) ) ){
			if( vms_slot[vms_task_port].result == 0 ){
				ret = vms_file_unpack( no, data ) ;
				if( ret == 0 ){
					vms_lcd_conv( vms_lcd_img ) ;
					vms_lcd_put( vms_task_port ) ;
					vms_task_step = 0 ;
					vms_task_flag = 0 ;
					Sys->vm_busy_flag = 0 ;
					return ret ;
				}
				else {
					vms_lcd_conv( vms_lcd_img ) ;
					vms_lcd_put( vms_task_port ) ;
					vms_task_step = 0 ;
					vms_task_flag = 0 ;
					Sys->vm_busy_flag = 0 ;
					return ret ;
				}
			}
			else {
				vms_lcd_conv( vms_lcd_img ) ;
				vms_lcd_put( vms_task_port ) ;
				vms_task_step = 0 ;
				vms_task_flag = 0 ;
				Sys->vm_busy_flag = 0 ;
				return vms_slot[vms_task_port].result ;
			}
		}
		break ;
	case 5:
		if( !( vms_busy_bit & ( 1 << port ) ) ){
			vms_lcd_conv( vms_lcd_img ) ;
			vms_lcd_put( vms_task_port ) ;
			vms_task_step = 0 ;
			vms_task_flag = 0 ;
			Sys->vm_busy_flag = 0 ;
			return vms_slot[vms_task_port].result ;
		}
		break ;
	}
	return -1 ;
}

/*==============================================================*/
/*			The ports whose card has one of the files; -1		*/
/*			while one has not answered							*/
/*==============================================================*/
static Uint32 vms_check_file( int no )
{
	VMS_SLOT *s ;
	int i, mask ;

	for( s = vms_slot ; s < &vms_slot[VMS_PORT_MAX] ; s ++ ){
		if( s->func == 18 && s->result == 0xffff0000 ) return -1 ;
	}
	mask = 0 ;
	for( i = 0 ; i < VMS_PORT_MAX ; i ++ ){
		if( vms_slot[i].func == 18 || vms_slot[i].func == 1 ){
			if( vms_slot[i].file[no] == 2 ) mask |= 1 << i ;
		}
	}
	return mask ;
}

/*==============================================================*/
/*			1 when a port's card has one of the files			*/
/*==============================================================*/
static int vms_port_file_ck( int no, int port )
{
#ifdef CVS2_REV2
	if( vms_slot[port].func == 18 && vms_slot[port].result == 0xffff0000 ) return -1 ;
#else
	VMS_SLOT *s ;

	for( s = vms_slot ; s < &vms_slot[VMS_PORT_MAX] ; s ++ ){
		if( s->func == 18 && s->result == 0xffff0000 ) return -1 ;
	}
#endif
	if( vms_slot[port].func == 18 || vms_slot[port].func == 1 ){
		if( vms_slot[port].file[no] == 2 ) return 1 ;
	}
	return 0 ;
}

/*==============================================================*/
static void vms_callback_set( void )
{
	buSetCompleteCallback( vms_callback ) ;
}

/*==============================================================*/
/*			The backup library's completion callback: notes		*/
/*			what each call for a card found						*/
/*==============================================================*/
static Sint32 vms_callback( Sint32 port, Sint32 func, Sint32 result, Sint32 param )
{
	VMS_SLOT *s ;
	BU_DISK_INFO disk ;
	BU_FILE_INFO info ;
	Sint8 *p ;
	int i, ret ;

	s = &vms_slot[port] ;
	switch( func ){
	case 18:
		s->port = port ;
		s->func = func ;
		s->result = 0xffff0000 ;
		s->disk_blocks = result ;
		s->param = param ;
		s->free_blocks = 0 ;
		for( p = s->file ; p < s->file + VMS_FILE_MAX ; p ++ ) *p = 0 ;
		return 0 ;
		break ;
	case 1:
		s->func = func ;
		s->result = result ;
		if( result == 0 ){
			buGetDiskInfo( port, &disk ) ;
			switch( buIsExistFile( port, vms_file_name[VMS_FILE_SYS] ) ){
			case 0:
				s->file[VMS_FILE_SYS] = 2 ;
				ret = buGetFileInfo( port, vms_file_name[VMS_FILE_SYS], &info ) ;
				if( ret ){
					s->year = 0 ;
					s->month = 0 ;
					s->day = 0 ;
					s->minute = s->hour = 0 ;	/* the time of day */
					s->second = 0 ;
					s->week = 0 ;
				}
				else {
					s->year = info.year ;
					s->month = info.month ;
					s->day = info.day ;
					s->hour = info.hour ;
					s->minute = info.minute ;
					s->second = info.second ;
					s->week = info.week ;
				}
				break ;
			case BU_ERR_NOT_FOUND:
				s->file[VMS_FILE_SYS] = 1 ;
				s->year = 0 ;
				s->month = 0 ;
				s->day = 0 ;
				s->hour = 0 ;
				s->minute = 0 ;
				s->second = 0 ;
				s->week = 0 ;
			}
			for( i = 1 ; i < VMS_FILE_MAX ; i ++ ){
				switch( buIsExistFile( port, vms_file_name[i] ) ){
				case 0: s->file[i] = 2 ; break ;
				case BU_ERR_NOT_FOUND: s->file[i] = 1 ; break ;
				default: break ;
				}
			}
			s->free_blocks = buGetDiskFree( port, 0 ) ;
			vms_mount_port = port ;
			vms_lcd_conv( vms_lcd_img ) ;
			vms_lcd_put( vms_mount_port ) ;
		} else if( result == BU_ERR_BUSY ) s->func = 2 ;
		vms_busy_bit &= ( 1 << port ) ^ 0xff ;
		return 0 ;
	case 2:
		s->func = func ;
		s->result = BU_ERR_BUSY ;
		for( p = s->file ; p < s->file + VMS_FILE_MAX ; p ++ ) *p = 0 ;
		s->free_blocks = 0 ;
		s->year = 0 ;
		s->month = 0 ;
		s->day = 0 ;
		s->hour = 0 ;
		s->minute = 0 ;
		s->second = 0 ;
		s->week = 0 ;
		if( vms_mount_port == port ){
			vms_mount_port = -1 ;
			vms_task_flag = 0 ;
		}
#ifdef TARGET_DC
		if( Sys->auto_load_ok && port == Sys->auto_drive ) Sys->auto_check_out = 1 ;	/* the card in use is gone */
#endif
#ifdef TARGET_US
		vms_out_bit |= 1 << port ;	/* its replays' heads are to be read again */
#endif
		vms_busy_bit &= ( 1 << port ) ^ 0xff ;
		return 0 ;
	case 11:
		s->result = result ;
#ifndef TARGET_DC
		if( 0 ) s->result = result ;	/* left out of the build */
#endif
		break ;
	case 12:
		s->result = result ;
		if( result == 0 ){
			for( i = 0 ; i < VMS_FILE_MAX ; i ++ ){
				switch( buIsExistFile( port, vms_file_name[i] ) ){
				case 0: s->file[i] = 2 ; break ;
				case BU_ERR_NOT_FOUND: break ;
				default: break ;
				}
			}
			s->free_blocks = buGetDiskFree( port, 0 ) ;
		}
		break ;
	default:
		return 0 ;
	}
	vms_busy_bit &= ( 1 << port ) ^ 0xff ;
	return 0 ;
}

/*==============================================================*/
/*			The image of one of the game's files, in the		*/
/*			buffer the library saves from; returns its size		*/
/*==============================================================*/
static int vms_file_make( no, data, size )
int no ;
void *data ;
int size ;
{
	BU_FILE_HEAD head ;

	memset( &head, 0, sizeof( head ) ) ;
	strcpy( head.vms_name, vms_name_tbl[no] ) ;
	strcpy( head.comment, vms_comment_tbl[no] ) ;
	strcpy( head.pal, vms_pal_tbl[no], 16 ) ;	/* given memcpy's length: the colours stop at a 0 */
	if( !data ){
#ifdef TARGET_DC
		switch( no ){
		case 0:
			head.data = VMS_BUF ;
			head.size = VMS_SYS_SIZE ;
			break ;
		case 1:
			head.data = VMS_BUF ;
			head.size = VMS_NET_SIZE ;
			break ;
		case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10: case 11:
			head.data = VMS_BUF ;
			head.size = VMS_RD_SIZE ;
			break ;
		case 22: case 24:
			head.data = VMS_BUF ;
			head.size = VMS_SYS_SIZE ;
			break ;
		case 26:
			head.data = VMS_BUF ;
			head.size = VMS_UPL_SIZE ;
			break ;
		case 27:
			break ;
		}
#else
		switch( no ){
		case 0:
			break ;
		case 1:
			break ;
		case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10: case 11:
			head.data = VMS_RD_BUF ;
			head.size = VMS_RD_SIZE ;
			break ;
		case 22: case 24: case 26: case 27:
			break ;
		}
#endif
	} else {
		head.data = data ;
		head.size = size ;
	}
	head.icon = vms_icon_pal_tbl[no] ;
	head.icon_data = vms_icon_img_tbl[no] ;
	head.icon_cnt = 1 ;
	head.icon_spd = 5 ;
	head.visual_data = 0 ;
	head.visual_type = 0 ;
	return buMakeBackupFileImage( VMS_IMAGE, &head ) ;
}

/*==============================================================*/
/*			Saves one of the game's files to a port's card;		*/
/*			-256 when there is nothing to save					*/
/*==============================================================*/
static int vms_file_save( no, port, data, size )
int no ;
int port ;
void *data ;
int size ;
{
	SYS_RTC_DATE rtc ;
	VMS_DATE date ;
	int flag ;
	int len, rc ;

	len = vms_file_make( no, data, size ) ;
	syRtcGetDate( &rtc ) ;
	date.year = rtc.year ;
	date.month = rtc.month ;
	date.day = rtc.day ;
	date.hour = rtc.hour ;
	date.minute = rtc.minute ;
	date.second = rtc.second ;
	date.dayofweek = rtc.dayofweek ;
	switch( no ){
	case 0: case 22: case 24: case 26: case 27:
		flag = 0x80000000 ;
		break ;
	case 1:
		flag = 0x80000000 ;
		break ;
	case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10: case 11:
		flag = 0x80000000 ;
		break ;
	default:
		return -256 ;
	}
	if( len != -256 ) rc = buSaveFile( port, vms_file_name[no], VMS_IMAGE, len, &date, flag ) ;
	else return len ;
	return rc ;
}

/*==============================================================*/
/*			What was loaded into the image buffer, into the		*/
/*			game's work											*/
/*==============================================================*/
#ifdef TARGET_DC
static int vms_file_unpack( int no, void *data )
{
	BU_IMAGE *img ;
	BU_FILE_HEAD head ;
	int rc, size ;
	void *buf ;
	void *p ;
	int i ;
	Uint8 *src, *dst ;
	Sint8 stereo ;

	img = VMS_IMAGE ;
	rc = buAnalyzeBackupFileImage( &head, img ) ;
	if( rc == BU_ERR_BAD_IMAGE ){
		switch( no ){
		case 12: case 13: case 14: case 15: case 16: case 17: case 18: case 19: case 20: case 21:
			rc = 0 ;
			break ;
		}
	}
	if( rc == 0 ){
		switch( no ){
		case VMS_FILE_SYS:
			if( img->size != VMS_SYS_SIZE ) return VMS_ERR_FILE ;
			buf = VMS_BUF ;
			p = head.data ;
			size = head.size ;
			memcpy( buf, p, size ) ;
			if( VMS_SYS_BUF->sum2 != vms_sum2( VMS_BUF, &VMS_SYS_BUF->sum_n ) ) return VMS_ERR_FILE ;
			vms_decode() ;
			if( VMS_SYS_BUF->sum == vms_sum( VMS_BUF, &VMS_SYS_BUF->sum2 ) ){
				if( VMS_SYS_BUF->ver != VMS_SYS_VER ) return VMS_ERR_FILE ;
				stereo = CS_Option_Work.sound_type ;	/* the sound output stays the console's */
				dst = ( Uint8 * )&CS_Option_Work ;
				src = VMS_BUF ;
				for( i = 0 ; i < sizeof( OPTION_WORK ) ; i ++ ) *dst ++ = *src ++ ;
				CS_Option_Work.sound_type = stereo ;
				for( i = 0 ; i < 8 ; i ++ ) memcpy( RankingWork[i], VMS_SYS_BUF->rank[i], sizeof( RankingWork[0] ) ) ;
#ifdef HOST_PORT
				host_ratio_rank_load( RatioRankWork, sizeof( RatioRankWork ) ) ;
#endif
				for( i = 0 ; i < PL_MAX ; i ++ ) memcpy( EditColor[i], VMS_SYS_BUF->col[i], sizeof( EditColor[i] ) ) ;
				for( i = 0 ; i < PL_MAX ; i ++ ) memcpy( PlayerName[i], VMS_SYS_BUF->col_name[i], 8 ) ;
				for( i = 0 ; i < 6 ; i ++ ) memcpy( quick_msg[i], VMS_SYS_BUF->msg[i], sizeof( quick_msg[i] ) ) ;
				for( i = 0 ; i < 2 ; i ++ ) memcpy( &CS_Groove_Work[i], &VMS_SYS_BUF->groove[i], sizeof( EDIT_GROOVE ) ) ;
				chr_open_bit[0] = VMS_SYS_BUF->chr_bit[0] ;
				chr_open_bit[1] = VMS_SYS_BUF->chr_bit[1] ;
				col_open_bit[0] = VMS_SYS_BUF->col_bit[0] ;
				col_open_bit[1] = VMS_SYS_BUF->col_bit[1] ;
			} else return VMS_ERR_FILE ;
			break ;
		case VMS_FILE_NET:
			if( img->size != VMS_NET_SIZE ) return VMS_ERR_FILE ;
			buf = VMS_BUF ;
			p = head.data ;
			size = head.size ;
			memcpy( buf, p, size ) ;
			memcpy( CS_net_Tomodachi, VMS_NET_BUF->rec, sizeof( CS_net_Tomodachi ) ) ;
			memcpy( CS_net_BlackList, VMS_NET_BUF->black_list, sizeof( CS_net_BlackList ) ) ;
			memcpy( CS_net_BlackList2, VMS_NET_BUF->black_list2, sizeof( CS_net_BlackList2 ) ) ;
			CS_tone_pulse = VMS_NET_BUF->dial_type ;
			CS_outside_flag = VMS_NET_BUF->outside_flag ;
			memcpy( CS_outside_number, VMS_NET_BUF->outside_no, sizeof( CS_outside_number ) ) ;
			break ;
		case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10: case 11:
			if( img->size != VMS_RD_SIZE ) return VMS_ERR_FILE ;
			buf = VMS_BUF ;
			p = head.data ;
			size = head.size ;
			memcpy( buf, p, size ) ;
			if( VMS_RD_BUF->sum2 != vms_sum2( VMS_RD_BUF->data, &VMS_RD_BUF->sum ) ) return VMS_ERR_FILE ;
			if( VMS_RD_BUF->sum == vms_sum( VMS_RD_BUF->data, &VMS_RD_BUF->sum2 ) ) memcpy( &ReplayWork, VMS_RD_BUF, VMS_RD_SIZE ) ;
			else return VMS_ERR_FILE ;
			break ;
		case 12: case 13: case 14: case 15: case 16: case 17: case 18: case 19: case 20: case 21:
			if( img->size != VMS_RD_SIZE ) return VMS_ERR_FILE ;
			buf = &rp_file[no - 12] ;
			memset( buf, 0, 20 ) ;
			p = head.data ;
			size = 20 ;
			memcpy( buf, p, size ) ;
			break ;
		case 22:	/* the edited colours: all of them, or one character's */
			if( img->size != VMS_SYS_SIZE ) return VMS_ERR_FILE ;
			buf = VMS_BUF ;
			p = head.data ;
			size = head.size ;
			memcpy( buf, p, size ) ;
			if( VMS_SYS_BUF->sum2 == vms_sum2( VMS_BUF, &VMS_SYS_BUF->sum_n ) ){
				vms_decode() ;
				if( VMS_SYS_BUF->sum != vms_sum( VMS_BUF, &VMS_SYS_BUF->sum2 ) ) return VMS_ERR_FILE ;
				if( VMS_SYS_BUF->ver != VMS_SYS_VER ) return VMS_ERR_FILE ;
				if( vms_col_no < 0 ){
					for( i = 0 ; i < PL_MAX ; i ++ ) memcpy( EditColor[i], VMS_SYS_BUF->col[i], sizeof( EditColor[i] ) ) ;
					for( i = 0 ; i < PL_MAX ; i ++ ) memcpy( PlayerName[i], VMS_SYS_BUF->col_name[i], 8 ) ;
					col_open_bit[0] = VMS_SYS_BUF->col_bit[0] ;
					col_open_bit[1] = VMS_SYS_BUF->col_bit[1] ;
				} else {
					memcpy( EditColor[vms_col_no], VMS_SYS_BUF->col[vms_col_no], sizeof( EditColor[vms_col_no] ) ) ;
					memcpy( &PlayerName[vms_col_no][0], VMS_SYS_BUF->col_name[vms_col_no], 8 ) ;
					if( vms_col_no < 32 ) col_open_bit[0] |= ( 1 << vms_col_no ) & VMS_SYS_BUF->col_bit[0] ;
					else col_open_bit[1] |= ( 1 << ( vms_col_no - 32 ) ) & VMS_SYS_BUF->col_bit[1] ;
				}
			}
			break ;
		case 23:	/* the file read back with the edited colours put in, to be saved */
			if( img->size != VMS_SYS_SIZE ) return VMS_ERR_FILE ;
			buf = VMS_BUF ;
			p = head.data ;
			size = head.size ;
			memcpy( buf, p, size ) ;
			if( VMS_SYS_BUF->sum2 != vms_sum2( VMS_BUF, &VMS_SYS_BUF->sum_n ) ) return VMS_ERR_FILE ;
			vms_decode() ;
			if( VMS_SYS_BUF->sum == vms_sum( VMS_BUF, &VMS_SYS_BUF->sum2 ) ){
				if( VMS_SYS_BUF->ver != VMS_SYS_VER ) return VMS_ERR_FILE ;
				if( vms_col_no < 0 ){
					for( i = 0 ; i < PL_MAX ; i ++ ) memcpy( VMS_SYS_BUF->col[i], EditColor[i], sizeof( VMS_SYS_BUF->col[i] ) ) ;
					for( i = 0 ; i < PL_MAX ; i ++ ) memcpy( VMS_SYS_BUF->col_name[i], PlayerName[i], 8 ) ;
					VMS_SYS_BUF->col_bit[0] = col_open_bit[0] ;
					VMS_SYS_BUF->col_bit[1] = col_open_bit[1] ;
					VMS_SYS_BUF->ver = VMS_SYS_VER ;
				} else {
					memcpy( VMS_SYS_BUF->col[vms_col_no], EditColor[vms_col_no], sizeof( VMS_SYS_BUF->col[vms_col_no] ) ) ;
					memcpy( VMS_SYS_BUF->col_name[vms_col_no], PlayerName[vms_col_no], 8 ) ;
					if( vms_col_no < 32 ) VMS_SYS_BUF->col_bit[0] |= 1 << vms_col_no ;
					else VMS_SYS_BUF->col_bit[1] |= 1 << ( vms_col_no - 32 ) ;
					VMS_SYS_BUF->ver = VMS_SYS_VER ;
				}
			} else return VMS_ERR_FILE ;
			break ;
		case 24:	/* the edited grooves: both, or one */
			if( img->size != VMS_SYS_SIZE ) return VMS_ERR_FILE ;
			buf = VMS_BUF ;
			p = head.data ;
			size = head.size ;
			memcpy( buf, p, size ) ;
			if( VMS_SYS_BUF->sum2 != vms_sum2( VMS_BUF, &VMS_SYS_BUF->sum_n ) ) return VMS_ERR_FILE ;
			vms_decode() ;
			if( VMS_SYS_BUF->sum == vms_sum( VMS_BUF, &VMS_SYS_BUF->sum2 ) ){
				if( VMS_SYS_BUF->ver != VMS_SYS_VER ) return VMS_ERR_FILE ;
				if( vms_groove_no < 0 ){
					for( i = 0 ; i < 2 ; i ++ ) memcpy( &CS_Groove_Work[i], &VMS_SYS_BUF->groove[i], sizeof( EDIT_GROOVE ) ) ;
				} else {
					{
					memcpy( &CS_Groove_Work[vms_groove_no], &VMS_SYS_BUF->groove[vms_groove_no], sizeof( EDIT_GROOVE ) ) ;
					EX_LOADED_GROOVE( vms_groove_no ) ;
				}
				}
			} else return VMS_ERR_FILE ;
			break ;
		case 25:	/* the file read back with the edited grooves put in */
			if( img->size != VMS_SYS_SIZE ) return VMS_ERR_FILE ;
			buf = VMS_BUF ;
			p = head.data ;
			size = head.size ;
			memcpy( buf, p, size ) ;
			if( VMS_SYS_BUF->sum2 != vms_sum2( VMS_BUF, &VMS_SYS_BUF->sum_n ) ) return VMS_ERR_FILE ;
			vms_decode() ;
			if( VMS_SYS_BUF->sum == vms_sum( VMS_BUF, &VMS_SYS_BUF->sum2 ) ){
				if( VMS_SYS_BUF->ver != VMS_SYS_VER ) return VMS_ERR_FILE ;
				if( vms_groove_no < 0 ){
					for( i = 0 ; i < 2 ; i ++ ) memcpy( &VMS_SYS_BUF->groove[i], EX_CARD_GROOVE( i ), sizeof( EDIT_GROOVE ) ) ;
					VMS_SYS_BUF->ver = VMS_SYS_VER ;
				} else {
					memcpy( &VMS_SYS_BUF->groove[vms_groove_no], EX_SAVE_GROOVE( vms_groove_no ), sizeof( EDIT_GROOVE ) ) ;
					VMS_SYS_BUF->ver = VMS_SYS_VER ;
				}
			} else return VMS_ERR_FILE ;
			break ;
		}
	}
	return rc ;
}
#else
static int vms_file_unpack( int no, void *data )
{
	BU_FILE_HEAD head ;
	BU_IMAGE *img ;
	void *buf ;
	void *p ;
	int rc, size ;

	img = VMS_IMAGE ;
	rc = buAnalyzeBackupFileImage( &head, img ) ;
	if( rc == BU_ERR_BAD_IMAGE ){
		switch( no ){
		case 12: case 13: case 14: case 15: case 16: case 17: case 18: case 19: case 20: case 21:
			rc = 0 ;
			break ;
		}
	}
	if( rc == 0 ){
		switch( no ){
		case 0:
			break ;
		case 1:
			break ;
		case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10: case 11:
			if( img->size != VMS_RD_SIZE ) return VMS_ERR_FILE ;
			buf = VMS_RD_BUF ;
			p = head.data ;
			size = head.size ;
			memcpy( buf, p, size ) ;
			if( VMS_RD_BUF->sum2 != vms_sum2( VMS_RD_BUF->data, &VMS_RD_BUF->sum ) ) return VMS_ERR_FILE ;
			if( VMS_RD_BUF->sum == vms_sum( VMS_RD_BUF->data, &VMS_RD_BUF->sum2 ) ) memcpy( &ReplayWork, VMS_RD_BUF, VMS_RD_SIZE ) ;
			else return VMS_ERR_FILE ;
			break ;
		case 12: case 13: case 14: case 15: case 16: case 17: case 18: case 19: case 20: case 21:
			if( img->size != VMS_RD_SIZE ) return VMS_ERR_FILE ;
			buf = &rp_file[no - 12] ;
			memset( buf, 0, 20 ) ;
			memcpy( buf, head.data, 20 ) ;
			break ;
		case 22: case 23: case 24: case 25:
			break ;
		}
	}
	return rc ;
}
#endif

/*==============================================================*/
/*			Reads one of the game's files from a port's card	*/
/*			into the image buffer; a replay's header reads		*/
/*			the replay's first two blocks						*/
/*==============================================================*/
static int vms_file_load( no, port )
int no ;
int port ;
{
	int i, size ;

	i = no ;
	switch( no ){
	case 12: case 13: case 14: case 15: case 16: case 17: case 18: case 19: case 20: case 21:
		memset( &rp_file[no - 12], 0, sizeof( rp_file[no - 12] ) ) ;
		no -= 10 ;
	}
	size = buGetFileSize( port, vms_file_name[no] ) ;
	if( size < 0 ) return size ;
	switch( i ){
	case 12: case 13: case 14: case 15: case 16: case 17: case 18: case 19: case 20: case 21:
		size = 2 ;
	}
	return buLoadFile( port, vms_file_name[no], VMS_IMAGE, size ) ;
}

/*==============================================================*/
/*			A file's data put in the image's buffer,		*/
/*			with its sums						*/
/*==============================================================*/
#ifdef TARGET_DC
static void vms_data_make( int no, void *data, int size )
{
	Uint8 *src, *dst ;
	RANK_DATA *r ;
	char *p ;
	int i, n ;

	switch( no ){
	case VMS_FILE_SYS:
		memset( VMS_BUF, 0, VMS_SYS_SIZE ) ;
		src = ( Uint8 * )&CS_Option_Work ;
		dst = VMS_BUF ;
		for( i = 0 ; i < sizeof( OPTION_WORK ) ; i ++ ) *dst ++ = *src ++ ;
		for( i = 0 ; i < 8 ; i ++ ) memcpy( VMS_SYS_BUF->rank[i], RankingWork[i], sizeof( RankingWork[0] ) ) ;
#ifdef HOST_PORT
		host_ratio_rank_save( RatioRankWork, sizeof( RatioRankWork ) ) ;
#endif
		for( i = 0 ; i < PL_MAX ; i ++ ) memcpy( VMS_SYS_BUF->col[i], EditColor[i], sizeof( VMS_SYS_BUF->col[i] ) ) ;
		for( i = 0 ; i < PL_MAX ; i ++ ) memcpy( VMS_SYS_BUF->col_name[i], PlayerName[i], 8 ) ;
		for( i = 0 ; i < 6 ; i ++ ) memcpy( VMS_SYS_BUF->msg[i], quick_msg[i], sizeof( VMS_SYS_BUF->msg[i] ) ) ;
		for( i = 0 ; i < 2 ; i ++ ) memcpy( &VMS_SYS_BUF->groove[i], EX_CARD_GROOVE( i ), sizeof( EDIT_GROOVE ) ) ;
		VMS_SYS_BUF->chr_bit[0] = chr_open_bit[0] ;
		VMS_SYS_BUF->chr_bit[1] = chr_open_bit[1] ;
		VMS_SYS_BUF->col_bit[0] = col_open_bit[0] ;
		VMS_SYS_BUF->col_bit[1] = col_open_bit[1] ;
		VMS_SYS_BUF->ver = VMS_SYS_VER ;
	case 22: case 24:	/* the file read back by 23 or 25, with an edit put in */
		VMS_SYS_BUF->sum = 0 ;
		VMS_SYS_BUF->sum_n = 0xff ;
		VMS_SYS_BUF->sum2 = 0 ;
		VMS_SYS_BUF->sum2_n = 0xff ;
		VMS_SYS_BUF->sum = vms_sum( VMS_BUF, &VMS_SYS_BUF->sum2 ) ;
		VMS_SYS_BUF->sum_n = ~VMS_SYS_BUF->sum ;
		vms_code() ;
		VMS_SYS_BUF->sum2 = vms_sum2( VMS_BUF, VMS_BUF + VMS_SYS_SIZE - 3 ) ;
		VMS_SYS_BUF->sum2_n = ~VMS_SYS_BUF->sum2 ;
		break ;
	case VMS_FILE_NET:
		memset( VMS_BUF, 0, VMS_NET_SIZE ) ;
		memcpy( VMS_NET_BUF->rec, CS_net_Tomodachi, sizeof( VMS_NET_BUF->rec ) ) ;
		memcpy( VMS_NET_BUF->black_list, CS_net_BlackList, sizeof( VMS_NET_BUF->black_list ) ) ;
		memcpy( VMS_NET_BUF->black_list2, CS_net_BlackList2, sizeof( VMS_NET_BUF->black_list2 ) ) ;
		VMS_NET_BUF->dial_type = CS_tone_pulse ;
		VMS_NET_BUF->outside_flag = CS_outside_flag ;
		memcpy( VMS_NET_BUF->outside_no, CS_outside_number, sizeof( VMS_NET_BUF->outside_no ) ) ;
		break ;
	case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10: case 11:
		memset( VMS_RD_BUF, 0, VMS_RD_SIZE ) ;
		memcpy( VMS_RD_BUF, &ReplayWork, VMS_RD_SIZE ) ;
		VMS_RD_BUF->sum = 0 ;
		VMS_RD_BUF->sum_n = 0xff ;
		VMS_RD_BUF->sum2 = 0 ;
		VMS_RD_BUF->sum2_n = 0xff ;
		VMS_RD_BUF->sum = vms_sum( VMS_RD_BUF->data, &VMS_RD_BUF->sum2 ) ;
		VMS_RD_BUF->sum_n = ~VMS_RD_BUF->sum ;
		VMS_RD_BUF->sum2 = vms_sum2( VMS_RD_BUF->data, &VMS_RD_BUF->sum ) ;
		VMS_RD_BUF->sum2_n = ~VMS_RD_BUF->sum2 ;
		break ;
	case VMS_FILE_UPL:	/* a line for each ranking's best, but the three kinds not sent */
		memset( VMS_BUF, 0, VMS_UPL_SIZE ) ;
		serial_get( VMS_UPL_BUF->serial ) ;
		p = VMS_UPL_BUF->text ;
		for( i = 0, n = '0' ; i < 8 ; i = i + 1 ){
			if( i == 3 ) continue ;
			if( i == 4 ) continue ;
			if( i == 5 ) continue ;
			r = RankingWork[i] ;
			sprintf( p, "%1c%1c=%1c%1c%1c:%-3s:%-3s:%-3s:%07d:%1c:%03d:%1c:%08d:%1c:%04d,",
					vms_rank_kind[i], n,
					vms_name_chr[r->name[0]], vms_name_chr[r->name[1]], vms_name_chr[r->name[2]],
					vms_chr_name[r->pl_type[0]],
					r->pl_type[1] != 48 ? vms_chr_name[r->pl_type[1]] : "XXX",
					r->pl_type[2] != 48 ? vms_chr_name[r->pl_type[2]] : "XXX",
					r->score,
					r->ending & 0x80 ? ( ( r->ending & 0x7f ) | 4 ) + '0' : r->ending + '0',
					r->wins,
					r->groove + '0',
					r->play_time,
					r->default_flag + '0',
					r->sv_wins ) ;
			p = p + 51 ;
			n = n + 1 ;
		}
		VMS_UPL_BUF->unk_57c = 0 ;
		break ;
	case VMS_FILE_DNL:
		break ;
	}
}
#else
static void vms_data_make( int no, void *data, int size )
{
	switch( no ){
	case 0:
		break ;
	case 1:
		break ;
	case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10: case 11:
		memset( VMS_RD_BUF, 0, VMS_RD_SIZE ) ;
		memcpy( VMS_RD_BUF, &ReplayWork, VMS_RD_SIZE ) ;
		VMS_RD_BUF->sum = 0 ;
		VMS_RD_BUF->sum_n = 0xff ;
		VMS_RD_BUF->sum2 = 0 ;
		VMS_RD_BUF->sum2_n = 0xff ;
		VMS_RD_BUF->sum = vms_sum( VMS_RD_BUF->data, &VMS_RD_BUF->sum2 ) ;
		VMS_RD_BUF->sum_n = ~VMS_RD_BUF->sum ;
		VMS_RD_BUF->sum2 = vms_sum2( VMS_RD_BUF->data, &VMS_RD_BUF->sum ) ;
		VMS_RD_BUF->sum2_n = ~VMS_RD_BUF->sum2 ;
		break ;
	case 26: case 27:
		break ;
	}
}
#endif

/*==============================================================*/
/*			The sum of the bytes from p up to end				*/
/*==============================================================*/
static Uint8 vms_sum( Uint8 *p, Uint8 *end )
{
	Uint8 sum ;

	sum = 0 ;
	do {
		sum += *p ++ ;
	} while( p < end ) ;
	return sum ;
}

/*==============================================================*/
/*			The same, with every second byte counted twice		*/
/*==============================================================*/
static Uint8 vms_sum2( Uint8 *p, Uint8 *end )
{
	Uint8 sum ;

	sum = 0 ;
	for( ;; ){
		if( p > end ) break ;
		sum += *p ++ ;
		if( p > end ) break ;
		sum += *p ++ << 1 ;
	}
	return sum ;
}

#ifdef TARGET_DC
/*==============================================================*/
/*			Codes the system file's bytes before its sums,		*/
/*			with the two tables' entries for its first sum		*/
/*==============================================================*/
static void vms_code( void )
{
	Uint8 *p ;
	Uint8 a, b ;
	int i ;

	a = vms_code_tbl[VMS_SYS_BUF->sum] ;
	b = vms_code_tbl2[VMS_SYS_BUF->sum_n] ;
	p = VMS_BUF ;
	for( i = 0 ; i < VMS_SYS_SIZE - 4 ; i ++ ) *p ++ ^= a ;
	p = VMS_BUF ;
	for( i = 0 ; i < VMS_SYS_SIZE - 4 ; i ++ ) *p ++ ^= b ;
}

/*==============================================================*/
/*			And undoes it										*/
/*==============================================================*/
static void vms_decode( void )
{
	Uint8 *p ;
	Uint8 a, b ;
	int i ;

	a = vms_code_tbl[VMS_SYS_BUF->sum] ;
	b = vms_code_tbl2[VMS_SYS_BUF->sum_n] ;
	p = VMS_BUF ;
	for( i = 0 ; i < VMS_SYS_SIZE - 4 ; i ++ ) *p ++ ^= b ;
	p = VMS_BUF ;
	for( i = 0 ; i < VMS_SYS_SIZE - 4 ; i ++ ) *p ++ ^= a ;
}
#endif

/*==============================================================*/
static void vms_lcd_conv( void *src )
{
	Uint8 *p = src ;
	Uint8 *dst = vms_lcd_buf ;
	Uint8 b ;
	int i, j ;
	register int k ;

	for( i = 0 ; i < 192 ; i ++ ){
		b = *p ++ ;
		j = 0, k = 7 ;
		do {
			if( ( b >> k ) & 1 ) *dst ++ = 8 ;
			else *dst ++ = 0 ;
			j ++, k -- ;
		} while( j < 8 ) ;
	}
}

/*==============================================================*/
static void vms_lcd_put( int port )
{
	if( pdVmsLcdIsReady( vms_lcd_id[port] ) ){
		if( pdLcdGetDirection( vms_lcd_id[port] ) == 1 ) pdVmsLcdWrite( vms_lcd_id[port], vms_lcd_buf, 3 ) ;
		else pdVmsLcdWrite( vms_lcd_id[port], vms_lcd_buf, 0 ) ;
	}
}
