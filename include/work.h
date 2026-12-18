/* The game's global work (work.c), declared in the order work.c lays it out: SHC places a file's
   data in the order their names first appear in it. */
#ifndef WORK_H
#define WORK_H

#include "system.h"
#include "book.h"
#include "nl.h"
#include "naomi.h"
#include "shinobi.h"
#include "scr.h"
#include "pl_work.h"
#include "select.h"
#include "font.h"
#include "adx.h"

/* a fighter's data, pictures and colours: one bank a side, or one for each team member with the host's tag
   (bank = side + 2 * member), so that a shot keeps its thrower's after a swap */
#ifdef HOST_PORT
#define PL_BANKS	6
#define COL_LINES	48	/* 16 as before, then 8 for each of banks 2 to 5 */
#else
#define PL_BANKS	2
#define COL_LINES	16
#endif

#ifdef TARGET_DC
/* the training's settings */
typedef struct TRAINING_WORK {
	Sint8	dummy[8];	/* 000: the dummy's settings */
	Sint8	player[8];	/* 008: the player's */
	Sint8	option[8];	/* 010: the training's options */
	Sint8	rep_r_no;	/* 018: the recording's step: 0 waiting, 1 recording, 2 ending, 3 done */
	Sint8	rep_flag;	/* 019: set while the recording has no end mark */
	Sint8	rep_timer;	/* 01a: frames before the recording is done */
	Sint8	key_cng_flag;		/* 01b: each side plays with the other's pad; cleared by the character select */
	Sint16	rep_ctr0;	/* 01c: frames left to record, or to wait before playing again */
	Sint16	rep_ctr1;	/* 01e: the frame recorded or played */
	Uint16	dm_new[2];	/* 020: each side's last hit's damage */
	Uint16	dm_total[2];	/* 024: each side's combo's damage */
	Sint16	dm_max[2];	/* 028: each side's best combo's damage */
	Sint16	cmb_max[2];	/* 02c: each side's longest combo */
	Sint8	record_flag;		/* 030: set once a recording is ready to play */
	Uint8	piyo_pnt[2];	/* 031: each side's stun */
	Uint8	piyo_max[2];	/* 033: and the stun that dizzies it */
	Uint8	train_free[0x40 - 0x35];	/* 035: spare, never used */
} TRAINING_WORK;

/* a rival met over the network, as the memory card keeps them */
typedef struct NET_REC {
	char	name[8];	/* 000 */
	char	handle[0x1c - 0x08];	/* 008: their handle name */
	Uint32	cnt;		/* 01c: the games played, -1 not counted */
} NET_REC;

/* the home system's: the peripheral library's buffers, the console's ports, the music stream's
   work, the options, the pause and the training, and the network's settings */
extern Uint8 peri_recv_buff[0xc020] ;
extern Uint8 peri_send_buff[0xc020] ;
extern Sint32 CS_ResetStop ;	/* cleared as the attract and a game start */
extern Sint32 CS_ResetReq ;	/* the way out is asked for: 1 the reset keys or the door, 2 a disc error */
extern PDS_PERIPHERAL *port_peri[4] ;	/* the peripherals of ports A to D */
extern Uint8 unk_8C29B8F8[8] ;
extern Uint8 adxt_work[0x458c4] ;	/* the music stream player's work */
extern ADXT adxt ;	/* the music stream's player, or -1 */
extern ADXF adxf ;	/* the file being read, or -1 */
extern PORT_STATE CS_PadInfo[4] ;
extern OPTION_WORK CS_Option_Work ;
extern TRAINING_WORK CS_Train_Work ;
extern PAUSE_WORK CS_Pause_Work ;
extern Uint8 CS_Gmkey_Work[2][16] ;	/* unused */
extern Float CS_Adjust_X, CS_Adjust_Y ;	/* the screen's place, set in the options */
extern EDIT_GROOVE CS_Groove_Work[2] ;	/* the edited grooves */
extern NET_REC CS_net_Tomodachi[50] ;	/* the rivals met over the network, as the memory card keeps them */
extern Uint8 CS_net_BlackList[0x3c0] ;	/* the network file's two black lists, kept with the rivals */
extern Uint8 CS_net_BlackList2[0x3c0] ;
extern Sint8 CS_tone_pulse ;	/* the settings kept on the memory card */
extern Sint8 CS_outside_flag ;
extern char CS_outside_number[16] ;
extern NET_RULE *CS_net_rule ;	/* the rules played */
extern NET_RULE net_rule_w ;	/* and the copy of them it points to */
extern NET_DATA *CS_net_vsconf ;
extern Uint16 member_col[6][16] ;	/* the other side's members' colours */
#else
/* the board's settings, the I/O boards and the book-keeping */
extern NLA_SYSTEM_FLAG *sys_flag ;
extern NLA_CREDIT_CONF *credit_conf ;
extern NLA_CREDIT_INFO credit_info ;
extern int jamma_cnt ;	/* the I/O boards found, 0 to 2 */
extern int jamma_err ;	/* the I/O board's error: 1 none found, 2 too few switches or coin slots */
extern int jamma_err_timer ;	/* frames until the I/O boards' errors are checked */
extern Sint32 jamma_err_cnt1[8] ;	/* the first board's error counts at the start */
extern Sint32 jamma_err_cnt2[8] ;	/* the second's */
extern int book_save ;		/* the book-keeping is to be saved: 1 for a coin, -1 for the time */
extern char credit_str1[32], credit_str2[32] ;	/* each side's credit display, from credit_str_set */
extern Uint32 coin_old ;	/* the coins counted so far */
extern Uint32 service_old ;	/* the service credits counted so far */
extern Uint32 peri_bit ;	/* the peripherals peri_ck found: the pads 1 and 2, the cards or vibration packs 4 to 0x20 */
extern SYS_SET sys_set ;
extern BOOK_WORK book ;

/* the game's settings, as the test menu leaves them in the EEPROM */
extern Sint8 conf_country ;	/* the country */
extern Sint8 conf_stereo ;
extern Sint8 conf_demo_sound_half, conf_cont_enable, conf_difficulty, conf_damage_level ;
extern Sint8 conf_time_speed, conf_game_speed ;
extern Sint8 conf_vms_mode ;	/* the C-PANEL USE setting: 2 reads Dreamcast pads too */
extern Sint8 conf_event_flag, conf_no_challenge_flag ;
extern Sint8 conf_pass_lv ;	/* sys_set.pass_lv */
extern Sint8 conf_battle_type ;	/* sys_set.battle_type */
extern Sint8 unk_0C1D4351 ;	/* sys_set.unk_11 */

extern SW_WORK sys_sw ;		/* the I/O board's system byte: the test button is 0x80 */
extern SW_WORK board_sw ;	/* the NAOMI board's own switches: test 0x10, service 0x20 */
extern PDS_PERIPHERAL *pad_peri[2] ;	/* each side's Dreamcast pad */
#endif
extern MATRIX matrix_stack[64] ;	/* the stack nlInitMatrix is given */
extern Uint8 unk_0C1D5384[0x40] ;

/* the library's common textures, sprites and palettes */
extern Sint32 common_tex_work[54480] ;
extern Sint32 sprite_work[26720] ;
extern Sint32 palette_work[128] ;
#ifdef CVS2_REV2
extern Uint32 unk_8C3328F8 ;
#endif

/* the models of the scenes scene_load loads, forgotten by Texture_Init */
extern SCENE_HEAD *stage_head, *effect_head ;
extern SCENE_HEAD *scene_head ;	/* the scene scene_load loaded */
extern SCENE_HEAD *common_head, *join_head, *cont_head, *fade_head ;
extern SCENE_HEAD *unk_0C224AA0, *unk_0C224AA4, *unk_0C224AA8 ;	/* three more, only cleared */

extern VIB_WORK vib_w[2] ;	/* each side's vibration */
extern Sint32 SystemSleep ;	/* frames the tasks wait: counted down each vertical blank */
extern Sint32 vsync_count ;	/* vertical blanks since the frame's tasks last ran */
extern Sint32 sys_trans_flag ;	/* cleared as the frame's tasks start, set before SysTrans2 */
extern Sint32 vsync_flag ;	/* set by the vertical blank, cleared as the frame's tasks start */
extern Sint32 rom_dma_flag ;	/* set while the program reads the ROM: no pad is read then */
extern SW_WORK Psw[4] ;	/* each side's keys */
extern SW_WORK Csw[4] ;	/* and a copy of them for the frame, which the fighters read */
extern SYSTEM_WORK *Sys ;	/* &SystemWork */
extern SYSTEM_WORK SystemWork ;

/* the screen's */
extern FOG_WORK fog_work ;
extern CAM_WORK cam_w[4] ;
extern SCR_WORK scroll_work ;
extern Sint8 Debug_type, Debug_in ;	/* cleared by System_Init */
extern Sint8 Debug_dum0, Debug_dum1 ;	/* unused */
extern Sint8 stage_type ;	/* the stage: 11 is a random one on the select; it also picks scene 0's files */
extern Sint8 fog_type ;	/* cleared with stage_type, used no more */
extern Sint8 reload_flag ;	/* the textures tex_req_send sends next */
extern Sint8 FontON ;	/* the font: 1 once set up, 2 in its mode 2; its texture is sent each frame while set */
extern Sint32 bg_type ;	/* the background colour last set */
extern Sint32 uv_keep_num ;	/* the coordinates kept in uv_keep */
extern Float uv_keep[512] ;	/* a scrolled model's texture coordinates, kept for after the draw */
extern COL_WORK ColorRam[COL_LINES] ;
extern Uint16 ColorRam1[COL_LINES * 16] ;	/* the palette lines as they are sent */
#ifdef TARGET_DC
extern Uint8 unk_0C225E54[0x10] ;
#elif defined( TARGET_US )
extern Uint8 unk_0C225E54[0x4] ;
#else
extern Uint8 unk_0C225E54[0xc] ;
#endif

/* the works and their lists (hit_work.c) */
extern WORK_BUFF work_buff[WORK_MAX] ;
extern PLAYER_WORK *free_top ;	/* the free works, taken from the top */
extern PLAYER_WORK *free_end ;
extern PLAYER_WORK *Work_chain_top[LIST_MAX] ;	/* each list, from its first work */
extern PLAYER_WORK *Work_chain_end[LIST_MAX] ;	/* each list, from its last work */
extern Sint16 Work_chain_ctr[LIST_MAX] ;
extern Sint16 free_cnt ;
extern Uint8 unk_0C23DA7E[2] ;
extern SHOT_BUFF shot_buff[SHOT_MAX] ;	/* the same for the shots, with one list */
extern PLAYER_WORK *shot_free_top ;
extern PLAYER_WORK *shot_free_end ;
extern PLAYER_WORK *Hitck_chain_top[SHOT_LIST_MAX] ;
extern PLAYER_WORK *Hitck_chain_end[SHOT_LIST_MAX] ;
extern Sint16 shot_cnt[SHOT_LIST_MAX] ;
extern Sint16 shot_free_cnt ;
extern Uint8 unk_0C240B14[0xc] ;

/* the fighters and the draw lists */
extern PLAYER_WORK player_work[2] ;	/* the two fighters */
extern PL_ADRS pl_table_bin[PL_BANKS] ;	/* each fighter's PL_ADRS */
extern PLAYER_WORK *Trans_stk_ptr[PRIO_MAX][128] ;	/* the works drawn at each priority, and how many */
extern Sint8 Trans_stk_ctr[PRIO_MAX] ;
extern Float prio_z[PRIO_MAX] ;	/* each priority's depth, stepped nearer with each sprite drawn */

/* the fighters' character data (char_disp.c) */
extern Uint8 char_buff[0x2000] ;	/* a part's texels, unpacked */
extern CHAR_CACHE char_cache[0x4000] ;	/* the cells of each CHAR_DATA */
extern CHAR_DATA char_data[PL_BANKS] ;
extern Sint32 char_tex_top ;	/* the strip textures loaded */
extern AFTER_IMG afterimg_buf[2][24] ;	/* each side's ring of after-images */
extern AFTER_IMG *pl_bak_ptr[2][2] ;	/* where each of its two images is in it */

extern LOAD_CTRL load_w ;
extern LOAD_REQ ld_req[32] ;
extern Sint8 Pal_timer, Pal_flag, Pal_turbo ;	/* 6, 0 and 0 at power on */
extern Sint8 Pal_dummy ;	/* unused */
extern SEL_WORK SelectWork ;
extern Sint8 com_team[2][15] ;	/* each side's computer teams, 64 for a member still to pick, -1 none */
extern Sint8 com_groove[2][5] ;	/* and their grooves */
extern Sint8 com_code_team[2][15] ;	/* the same for a side that entered a code: the last members from com_boss_tbl */
extern Sint8 com_code_groove[2][5] ;	/* and their grooves */
extern SCREEN_WORK ScreenWork ;
extern REPLAY_FILE ReplayWork ;	/* the replay */
extern REPLAY_HEAD rp_file[10] ;	/* the ten replays' heads */
extern Uint16 EditColor[PL_MAX][16] ;	/* each character's edited palette line */
extern Sint8 PlayerName[PL_MAX][8] ;	/* and its colour's name, coded */
extern RANK_DATA RatioRankWork[8][11] ;	/* survival's team runs' rankings, by surv_table */
extern RANK_DATA RankingWork[8][11] ;	/* the rankings: the scores' for each match kind, then the wins' (ten places and one more) */
#ifdef TARGET_DC
extern char quick_msg[6][16] ;	/* the quick messages */
extern Uint32 chr_open_bit[2] ;	/* the characters that may be chosen, a bit each */
extern Uint32 col_open_bit[2] ;	/* the characters whose extra colours may be chosen, a bit each */
#else
extern Uint8 unk_0C259688[0x70] ;
#endif
#ifdef CVS2_REV2
extern Uint8 patch_buf[0x800] ;	/* the patches: their length, version and changes (downloaded, on the Dreamcast) */
extern Uint8 patch_data[0x200] ;
#endif
extern FONT_WORK *font_w ;
extern struct NET_CHAT *net_chat_p ;	/* the DC lobby's chat (dc.h), in memory set by nfInit */
extern Uint8 unk_0C259700[2] ;
extern Sint8 SD[56] ;	/* the debug switches, row * 4 + column */
extern Uint8 unk_0C25973A[0x2a] ;

/* the system font's texture and the system sprites', in memory past the program */
extern NLthd sys_spr_thd[] ;
extern NLthd sys_font_thd[] ;

extern int pl_bank( PLAYER_WORK *pl ) ;		/* game_file.c */
extern void pl_bank_set( PLAYER_WORK *pl ) ;

#endif
