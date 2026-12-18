/* The game's global work: the board's settings or the home system's, the library's buffers, the
   system's, the screen's and the fighters' works, the work pool and its lists, the loader's queue
   and the replays. A file of data alone, laid out in work.h's order. */
#include "work.h"

#ifdef TARGET_DC
Uint8 peri_recv_buff[0xc020] ;
Uint8 peri_send_buff[0xc020] ;
Sint32 CS_ResetStop ;
Sint32 CS_ResetReq ;
PDS_PERIPHERAL *port_peri[4] ;
Uint8 unk_8C29B8F8[8] ;
Uint8 adxt_work[0x458c4] ;
ADXT adxt ;
ADXF adxf ;
PORT_STATE CS_PadInfo[4] ;
OPTION_WORK CS_Option_Work ;
TRAINING_WORK CS_Train_Work ;
PAUSE_WORK CS_Pause_Work ;
Uint8 CS_Gmkey_Work[2][16] ;
Float CS_Adjust_X, CS_Adjust_Y ;
EDIT_GROOVE CS_Groove_Work[2] ;
NET_REC CS_net_Tomodachi[50] ;
Uint8 CS_net_BlackList[0x3c0] ;
Uint8 CS_net_BlackList2[0x3c0] ;
Sint8 CS_tone_pulse ;
Sint8 CS_outside_flag ;
char CS_outside_number[16] ;
NET_RULE *CS_net_rule ;
NET_RULE net_rule_w ;
NET_DATA *CS_net_vsconf ;
Uint16 member_col[6][16] ;
#else
NLA_SYSTEM_FLAG *sys_flag ;
NLA_CREDIT_CONF *credit_conf ;
NLA_CREDIT_INFO credit_info ;
int jamma_cnt ;
int jamma_err ;
int jamma_err_timer ;
Sint32 jamma_err_cnt1[8] ;
Sint32 jamma_err_cnt2[8] ;
int book_save ;
char credit_str1[32], credit_str2[32] ;
Uint32 coin_old ;
Uint32 service_old ;
Uint32 peri_bit ;
SYS_SET sys_set ;
BOOK_WORK book ;

Sint8 conf_country ;
Sint8 conf_stereo ;
Sint8 conf_demo_sound_half, conf_cont_enable, conf_difficulty, conf_damage_level ;
Sint8 conf_time_speed, conf_game_speed ;
Sint8 conf_vms_mode ;
Sint8 conf_event_flag, conf_no_challenge_flag ;
Sint8 conf_pass_lv ;
Sint8 conf_battle_type ;
Sint8 unk_0C1D4351 ;

SW_WORK sys_sw ;
SW_WORK board_sw ;
PDS_PERIPHERAL *pad_peri[2] ;
#endif
MATRIX matrix_stack[64] ;
Uint8 unk_0C1D5384[0x40] ;

Sint32 common_tex_work[54480] ;
Sint32 sprite_work[26720] ;
Sint32 palette_work[128] ;
#ifdef CVS2_REV2
Uint32 unk_8C3328F8 ;
#endif

SCENE_HEAD *stage_head, *effect_head ;
SCENE_HEAD *scene_head ;
SCENE_HEAD *common_head, *join_head, *cont_head, *fade_head ;
SCENE_HEAD *unk_0C224AA0, *unk_0C224AA4, *unk_0C224AA8 ;

VIB_WORK vib_w[2] ;
Sint32 SystemSleep ;
Sint32 vsync_count ;
Sint32 sys_trans_flag ;
Sint32 vsync_flag ;
Sint32 rom_dma_flag ;
SW_WORK Psw[4] ;
SW_WORK Csw[4] ;
SYSTEM_WORK *Sys ;
SYSTEM_WORK SystemWork ;

FOG_WORK fog_work ;
CAM_WORK cam_w[4] ;
SCR_WORK scroll_work ;
Sint8 Debug_type, Debug_in ;
Sint8 Debug_dum0, Debug_dum1 ;
Sint8 stage_type ;
Sint8 fog_type ;
Sint8 reload_flag ;
Sint8 FontON ;
Sint32 bg_type ;
Sint32 uv_keep_num ;
Float uv_keep[512] ;
COL_WORK ColorRam[COL_LINES] ;
Uint16 ColorRam1[COL_LINES * 16] ;
#ifdef TARGET_DC
Uint8 unk_0C225E54[0x10] ;
#elif defined( TARGET_US )
Uint8 unk_0C225E54[0x4] ;
#else
Uint8 unk_0C225E54[0xc] ;
#endif

WORK_BUFF work_buff[WORK_MAX] ;
PLAYER_WORK *free_top ;
PLAYER_WORK *free_end ;
PLAYER_WORK *Work_chain_top[LIST_MAX] ;
PLAYER_WORK *Work_chain_end[LIST_MAX] ;
Sint16 Work_chain_ctr[LIST_MAX] ;
Sint16 free_cnt ;
Uint8 unk_0C23DA7E[2] ;
SHOT_BUFF shot_buff[SHOT_MAX] ;
PLAYER_WORK *shot_free_top ;
PLAYER_WORK *shot_free_end ;
PLAYER_WORK *Hitck_chain_top[SHOT_LIST_MAX] ;
PLAYER_WORK *Hitck_chain_end[SHOT_LIST_MAX] ;
Sint16 shot_cnt[SHOT_LIST_MAX] ;
Sint16 shot_free_cnt ;
Uint8 unk_0C240B14[0xc] ;

PLAYER_WORK player_work[2] ;
PL_ADRS pl_table_bin[PL_BANKS] ;
PLAYER_WORK *Trans_stk_ptr[PRIO_MAX][128] ;
Sint8 Trans_stk_ctr[PRIO_MAX] ;
Float prio_z[PRIO_MAX] ;

Uint8 char_buff[0x2000] ;
CHAR_CACHE char_cache[0x4000] ;
CHAR_DATA char_data[PL_BANKS] ;
Sint32 char_tex_top ;
AFTER_IMG afterimg_buf[2][24] ;
AFTER_IMG *pl_bak_ptr[2][2] ;

LOAD_CTRL load_w ;
LOAD_REQ ld_req[32] ;
Sint8 Pal_timer, Pal_flag, Pal_turbo ;
Sint8 Pal_dummy ;
SEL_WORK SelectWork ;
Sint8 com_team[2][15] ;
Sint8 com_groove[2][5] ;
Sint8 com_code_team[2][15] ;
Sint8 com_code_groove[2][5] ;
SCREEN_WORK ScreenWork ;
REPLAY_FILE ReplayWork ;
REPLAY_HEAD rp_file[10] ;
Uint16 EditColor[PL_MAX][16] ;
Sint8 PlayerName[PL_MAX][8] ;
RANK_DATA RankingWork[8][11] ;
RANK_DATA RatioRankWork[8][11] ;	/* survival's team runs' rankings, ratio endless first, kept apart from the card's (ports/port/dc/dc_ratio.c) */
#ifdef TARGET_DC
char quick_msg[6][16] ;
Uint32 chr_open_bit[2] ;
Uint32 col_open_bit[2] ;
#else
Uint8 unk_0C259688[0x70] ;
#endif
#ifdef CVS2_REV2
Uint8 patch_buf[0x800] ;
Uint8 patch_data[0x200] ;
#endif
FONT_WORK *font_w ;
struct NET_CHAT *net_chat_p ;
Uint8 unk_0C259700[2] ;
Sint8 SD[56] ;
Uint8 unk_0C25973A[0x2a] ;
