/* The shared player code the fighters' own modules call: the animations, and the player routines
   they share. */
#ifndef PLAYER_H
#define PLAYER_H

#include "types.h"
#include "system.h"
#include "work.h"
#include "pl_work.h"

/* a player's routine_0 */
#define PL_APPEAR	0	/* the entrance */
#define PL_FIGHT	1	/* the fight */

/* the super combo gauge's level (gauge) */
#ifdef CVS2_REV2
#define PL_GAUGE_LV	56
#else
#define PL_GAUGE_LV	48
#endif

/* the animations */
extern int pl_char_move( PLAYER_WORK *w ) ;	/* the animation moved on a frame; 0x80 once it has ended */
extern void pl_char_set( PLAYER_WORK *w, int tblno, int tblofst ) ;	/* an animation started */
extern void catch_char_set( PLAYER_WORK *w, int tblofst ) ;
extern int char_move( PLAYER_WORK *w ) ;
extern void char_set3( PLAYER_WORK *w, FRAME_DATA *cg ) ;	/* a frame of the animation set */
extern int shell_char_move( PLAYER_WORK *w ) ;	/* an effect's animation moved on a frame */
extern int ef_char_move( PLAYER_WORK *w ) ;	/* an effect's short animation moved on a frame */
extern void ef_char_set( PLAYER_WORK *w, Sint32 *char_top, int tblno ) ;	/* one started from table char_top */

extern Uint32 Rnd( void ) ;	/* a byte at random */
extern int Start_demo_cut( void ) ;	/* start pressed on a side that plays */
extern int Game_demo_cut( void ) ;	/* start or a button */
extern int Clear_demo_cut( void ) ;	/* the same on the sides that entered, before they play */
extern void pl_screen_ck( PLAYER_WORK *w ) ;	/* does nothing; pl_range_ck passes its work */
extern int screen_in_ck( PLAYER_WORK *w ) ;	/* 1 while the work is on the screen */
extern int screen_lr_ck( PLAYER_WORK *w ) ;	/* across */
extern int scr_in_y_ck( PLAYER_WORK *w ) ;	/* up and down */
extern int caldir_xyz( XYZ *from, XYZ *to ) ;	/* the direction from one place to another, 0 to 255 */
extern void dir_move( PLAYER_WORK *w, Sint16 spd ) ;	/* moved along its dir */

extern void pl_to_normal( PLAYER_WORK *w ) ;	/* back to standing in the fight */
/* em beaten and the fight with it: what a finishing animation waits for (in a tag match, only the last member) */
#if defined( HOST_PORT ) && defined( TARGET_DC )
extern int pl_finishes( PLAYER_WORK *em ) ;	/* pl_main.c */
extern int pl_has_next( PLAYER_WORK *em ) ;	/* a tag match, and em's team has another after em */
#else
#define pl_has_next( em )	0
#define pl_finishes( em )	( ( em )->damage_new < 0 )
#endif
extern void pl_to_sit( PLAYER_WORK *w ) ;	/* back to crouching */
extern void pl_mv05( PLAYER_WORK *w ) ;	/* free move 5, a standing frame run at once: its timers, its moves by routine_1 */
extern void score_wait_wait( PLAYER_WORK *w ) ;	/* the animation run, then back to standing once it ends */
extern void pl_atck_nml( PLAYER_WORK *w, int tblofst ) ;	/* a normal attack started */
extern void pl_atck_move( PLAYER_WORK *w ) ;	/* an attack's step that waits */
extern void rate_x_dir( PLAYER_WORK *w ) ;	/* the speed and its change in x turned to the way it faces */
extern int land_pos_ck( PLAYER_WORK *w ) ;	/* landed */
extern int land_pos_ck2( PLAYER_WORK *w, int offs ) ;	/* the same, its feet y higher */
extern void pl_rate_add( PLAYER_WORK *w ) ;	/* moved by its speeds, which change by theirs */
extern void pl_rate_add_x( PLAYER_WORK *w ) ;	/* the same in x */
extern void pl_rate_add_y( PLAYER_WORK *w ) ;	/* and in y */
extern void pl_rate_dir( PLAYER_WORK *w ) ;	/* pl_rate_add, with x turned to the way it faces */
extern void score_wait_set( PLAYER_WORK *w ) ;	/* the win pose over: the system told */
extern int get_sin( int ang ) ;	/* the sine of a 16-bit angle, from the table */
extern int get_cos( int ang ) ;	/* the cosine of a 16-bit angle, from the table */
extern Sint32 aaSin_tbl[] ;	/* the sines of a 256-step angle, 0x10000 for one */
extern void pl_to_ochi( PLAYER_WORK *w ) ;	/* into the air, falling */
extern void pl_rate_clr( PLAYER_WORK *w ) ;	/* the speeds in x and y cleared */
extern void pl_rate_clr_x( PLAYER_WORK *w ) ;	/* the speeds in x cleared */
extern void pl_rate_clr_y( PLAYER_WORK *w ) ;	/* the same in y */
extern void pl_rate_dir_x( PLAYER_WORK *w ) ;	/* the same in x only */
extern void pl_at_mv_x( PLAYER_WORK *w ) ;	/* the animation's step forward (cg_prm) */
extern int pl_jump_sub( PLAYER_WORK *w ) ;	/* moved by its speeds; landed */
extern void land_pos_set( PLAYER_WORK *w ) ;	/* put on the floor */
extern void pl_land_set( PLAYER_WORK *w ) ;	/* a jump's landing: on the floor, to its landing step */
extern void pl_jump_set( PLAYER_WORK *w ) ;	/* a jump from an attack that hit */
extern void ef_gr_set( PLAYER_WORK *w, Sint16 x, Sint16 y ) ;	/* the landing's dust, x and y from its feet */

extern void ef_jmp_set( PLAYER_WORK *w ) ;	/* the effect of a hop */
extern void ef_smoke_attack_set( PLAYER_WORK *w, Sint16 time ) ;	/* an effect that follows the fighter for a time */
extern void ef_smoke_dash_set( PLAYER_WORK *w, Uint8 dir ) ;	/* an effect turned to the way given */

/* the commands, read into a command work: the stick's ways by the numbers of a keypad facing right,
   then the buttons (p a punch, k a kick, s the start button) */
extern int fdash_check( PLAYER_WORK *w ) ;	/* forward twice: the dash */
extern int bdash_check( PLAYER_WORK *w ) ;	/* back twice: the back dash */
extern int sjump_check( PLAYER_WORK *w ) ;	/* down then up: the super jump */
extern int com_22( PLAYER_WORK *w ) ;	/* down twice */
extern int com_88( PLAYER_WORK *w ) ;	/* up twice */
extern int btn_aa6cd_check( PLAYER_WORK *w, COM_WORK *cw ) ;	/* the light punch twice, forward, the light kick, the heavy punch, in turn */
extern int com_6hplp66( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int cmd_PP_check( PLAYER_WORK *w ) ;	/* two punches at once, with its own copy */
extern int cmd_KK_check( PLAYER_WORK *w ) ;	/* two kicks at once, with its own copy */
extern int cmd_PPP_check( PLAYER_WORK *w ) ;	/* two punches together */
extern int cmd_KKK_check( PLAYER_WORK *w ) ;	/* two kicks together */
extern int cmd_LL_check( PLAYER_WORK *w ) ;	/* the light punch and kick together */
extern int cmd_MM_check( PLAYER_WORK *w ) ;	/* the medium punch and kick together */
extern int cmd_HH_check( PLAYER_WORK *w ) ;	/* the heavy punch and kick together */
extern int cmd_gc_check( PLAYER_WORK *w ) ;	/* forward with the medium punch and kick */
extern int cmd_gc_r_check( PLAYER_WORK *w ) ;	/* the light punch and kick together, the stick not up or down */
extern int cmd_16k_check( PLAYER_WORK *w, COM_WORK *cw ) ;	/* down-back, then forward with a kick */
extern int cmd_28k_check( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int cmd_22p_check( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int cmd_22k_check( PLAYER_WORK *w, COM_WORK *cw ) ;	/* down twice with a kick */
extern int com_2k( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_214pk( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int cmd_646p_check( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int cmd_236p_check( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int cmd_236k_check( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_632k( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_63214pk( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int cmd_63214k_check( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int cmd_632146p_check( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int cmd_632146k_check( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int cmd_1632143p_check( PLAYER_WORK *w, COM_WORK *cw ) ;	/* down-back, forward, down-forward, down, down-back, back, down-forward, with a punch */
extern int cmd_2363214p_check( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int cmd_2363214k_check( PLAYER_WORK *w, COM_WORK *cw ) ;	/* a half circle forward then back to down-back, with a kick */
extern int cmd_2141236p_check( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int cmd_21416p_check( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int cmd_2141236k_check( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_2369k( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_2369p( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_1236p( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_6463214k( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_64632k( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int cmd_41236p_check( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int cmd_41236k_check( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int cmd_641236p_check( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_641236p2( PLAYER_WORK *w, COM_WORK *cw ) ;	/* cmd_641236p_check's command */
extern int com_641236k( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int cmd_1239p_check( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_4123641236p( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int cmd_63214p_check( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int cmd_623p_check( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int cmd_623k_check( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int cmd_421p_check( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int cmd_421k_check( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int cmd_214p_check( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int cmd_214k_check( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int cmd_412p_check( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_412k( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int cmd_214214p_check( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int cmd_214214k_check( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int cmd_21416k_check( PLAYER_WORK *w, COM_WORK *cw ) ;	/* read as down, back, down-back, forward */
extern int cmd_23623k_check( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int cmd_236236p_check( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int cmd_236236k_check( PLAYER_WORK *w, COM_WORK *cw ) ;	/* the same command, its own copy */
extern int cmd_23623p_check( PLAYER_WORK *w, COM_WORK *cw ) ;	/* the same as cmd_236236p_check's, its own copy */
extern int cmd_6321463214p_check( PLAYER_WORK *w, COM_WORK *cw ) ;	/* cmd_632163214p_check's command, which it goes on to */
extern int cmd_6321463214k_check( PLAYER_WORK *w, COM_WORK *cw ) ;	/* cmd_632163214k_check's command */
extern int cmd_632163214p_check( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int cmd_632163214k_check( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_623pks( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_421pks( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int round1_p_check( PLAYER_WORK *w, COM_WORK *cw ) ;	/* the stick turned round with a punch */
extern int round2_p_check( PLAYER_WORK *w, COM_WORK *cw ) ;	/* the stick turned round twice with a punch */
extern int round2_k_check( PLAYER_WORK *w, COM_WORK *cw ) ;	/* two turns of the stick with a kick */
extern int round1_k_check( PLAYER_WORK *w, COM_WORK *cw ) ;	/* the stick turned round with a kick */
extern int com_360pk( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int chg_46p_check( PLAYER_WORK *w, COM_WORK *cw ) ;	/* back held, then forward with a punch */
extern int chg_43p_check( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int chg_46k_check( PLAYER_WORK *w, COM_WORK *cw ) ;	/* back held, then forward with a kick */
extern int chg_16k_check( PLAYER_WORK *w, COM_WORK *cw ) ;	/* down-back held, then forward with a kick */
extern int com_tame16p( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int chg_43k_check( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int chg_28p_check( PLAYER_WORK *w, COM_WORK *cw ) ;	/* down held, then up with a punch */
extern int chg_28k_check( PLAYER_WORK *w, COM_WORK *cw ) ;	/* down held, then up with a kick */
extern int chg_4646p_check( PLAYER_WORK *w, COM_WORK *cw ) ;	/* back held, forward, back, forward with a punch */
extern int chg_4646k_check( PLAYER_WORK *w, COM_WORK *cw ) ;	/* the same with a kick */
extern int com_tame4646pk( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int chg_1318k_check( PLAYER_WORK *w, COM_WORK *cw ) ;	/* down-back held, down-forward, down-back, up with a kick */
extern int chg_1318p_check( PLAYER_WORK *w, COM_WORK *cw ) ;	/* the same with a punch */
extern int com_tame4646p2( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_tame4646k2( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int rapid_p_check( PLAYER_WORK *w, COM_WORK *cw ) ;	/* the punches pressed fast */
extern int rapid_k_check( PLAYER_WORK *w, COM_WORK *cw ) ;	/* the kicks pressed fast */
extern int com_hold_lp( PLAYER_WORK *w, COM_WORK *cw ) ;	/* the light punch held: the level by how long */
extern int com_hold_hp( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_hold_p( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_hold_lk( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_hold_hk( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int schg_LMP_check( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int schg_LHP_check( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int schg_MHP_check( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int schg_LMK_check( PLAYER_WORK *w, COM_WORK *cw ) ;	/* the light and medium kicks held and let go */
extern int schg_LHK_check( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int schg_MHK_check( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_hold_k( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int cmd_start_check( PLAYER_WORK *w ) ;	/* the start button: the taunt */
extern int cmd_236236s_check( PLAYER_WORK *w, COM_WORK *cw ) ;	/* with the start button */
extern int cmd_236s_check( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int cmd_214s_check( PLAYER_WORK *w, COM_WORK *cw ) ;
extern void pl_com_clr( COM_WORK *cw ) ;	/* a command's work cleared */

/* what the gauge and the player's state allow, and the moves started */
extern int super_ck( PLAYER_WORK *w ) ;	/* the gauge holds a super combo */
extern int super3_ck( PLAYER_WORK *w ) ;	/* the gauge holds a level 3 super combo */
extern int em_super3_ck( PLAYER_WORK *w ) ;
extern int em_super_ck( PLAYER_WORK *w ) ;
extern int super_ok_ck( PLAYER_WORK *w ) ;	/* a super combo can start now */
extern int pl_sp_ok_ck( PLAYER_WORK *w ) ;	/* a special move can start now */
extern int pl_sp_ok_ck2( PLAYER_WORK *w ) ;	/* a special move in the air can */
extern int super_ok_ck2( PLAYER_WORK *w ) ;	/* a super combo in the air can */
extern int pl_sp_ok_ck3( PLAYER_WORK *w ) ;
extern int pl_btn_ck( PLAYER_WORK *w ) ;	/* a Shun Goku Satsu can start */
extern int pl_btn_ck2( PLAYER_WORK *w ) ;	/* the same in the air */
extern void pl_super_set( PLAYER_WORK *w ) ;
extern void pl_special_set( PLAYER_WORK *w ) ;
extern void pl_gc_set( PLAYER_WORK *w ) ;
extern void pl_sp_punch( PLAYER_WORK *w, COM_WORK *cw ) ;	/* a special move, its strength from the punches */
extern void pl_sp_kick( PLAYER_WORK *w, COM_WORK *cw ) ;	/* from the kicks */
extern void combo_punch( PLAYER_WORK *w, COM_WORK *cw ) ;	/* a super combo, its level from the punches */
extern void combo_kick( PLAYER_WORK *w, COM_WORK *cw ) ;	/* from the kicks */
extern void pl_com_all_clr( PLAYER_WORK *w ) ;	/* a level 3 super combo */
extern void pl_suki_move( PLAYER_WORK *w ) ;	/* a special move's last step */
extern void combo_calc( PLAYER_WORK *w ) ;	/* a super combo's start: the screen stops */
extern void pl_spcom_ef( PLAYER_WORK *w, Sint16 x, Sint16 y ) ;	/* a super combo's effect */
extern void pl_spcom_ef2( PLAYER_WORK *w, Sint16 x, Sint16 y ) ;	/* its flash alone, the first half of pl_spcom_ef */
extern void pl_oricom_ef( PLAYER_WORK *w, int x, int y ) ;	/* the max mode's flash at x and y from the fighter, with its sounds */
extern void ef_ikari_set( PLAYER_WORK *w, Sint16 x, Sint16 y ) ;	/* the burst as the K groove's rage starts, at x and y from the fighter */
extern void ef_nagenuke_set( PLAYER_WORK *w, Sint16 x, Sint16 y ) ;	/* a throw's escape's flash at x and y from the fighter */
extern void ef_blocking_set( PLAYER_WORK *w ) ;	/* the parry's flash */
extern void ef_power_max_set( PLAYER_WORK *w, Sint16 x, Sint16 y ) ;	/* the flash as a fighter spends its gauge on a mode, at x and y from it */
extern void ef_ring_set( PLAYER_WORK *w, Sint16 x, Sint16 y ) ;	/* two blinking rings at x and y from the fighter (not used) */
extern void ef_tame_set( PLAYER_WORK *w ) ;	/* the gauge's charge, a glow and a bar as high as the gauge */
extern void ef_follow_dir_set( PLAYER_WORK *w, Sint16 time ) ;	/* ef_smoke_attack_set's effect turned by the fighter's facing (not used) */
extern void ef_back_dust_set( PLAYER_WORK *w ) ;	/* a puff of dust at the feet of a fighter pushed back by a hit */
extern void ef_explosion_set( PLAYER_WORK *w, Sint16 x, Sint16 y ) ;	/* a blow's spark at x and y from the fighter */
extern void ef_fire_set( PLAYER_WORK *w, int type ) ;	/* the glow of a hit's element (dm_elem) round the fighter */
extern void ef_piyo_set( PLAYER_WORK *w ) ;	/* the stars over a dizzy fighter */
extern void ef_zanzo_set( PLAYER_WORK *w, int type ) ;	/* an effect of a move, drawn by the fighter's groove */
extern void super_time_set( PLAYER_WORK *w ) ;
extern void shl_super_time_set( PLAYER_WORK *w ) ;
extern void provoke_gauge_up( PLAYER_WORK *w ) ;	/* the taunt */
extern void catch_out( PLAYER_WORK *w, int atck_hit ) ;	/* the opponent thrown */
extern void catch_hosei0( PLAYER_WORK *w ) ;	/* the thrown opponent held at the throw's place */
extern void catch_hosei1( PLAYER_WORK *w ) ;	/* the thrown opponent placed by the thrower's frame */
extern int oricom_ok_ck( PLAYER_WORK *w ) ;	/* a custom combo can start now */
extern int max_start_ok_ck( PLAYER_WORK *w ) ;	/* the max mode can start now */
extern void gc_calc( PLAYER_WORK *w ) ;	/* the gauge an EX move takes, taken */
extern int pl_touroku( PLAYER_WORK *w ) ;	/* an attack chained into the next */
extern void cancel_time_set( PLAYER_WORK *w ) ;
extern void pl_guard_break_clear( void ) ;	/* both broken guards mended in time */
extern void pshl_tbl_set( PLAYER_WORK *w, Uint8 type ) ;	/* another set of boxes and attacks */
extern void pshl_tbl_set2( PLAYER_WORK *w, Uint8 type ) ;
extern int pshl_hit_stop_ck( PLAYER_WORK *w ) ;	/* the frames a hit stops it counted down: 1 while they last */
extern void rate_dash( PLAYER_WORK *w ) ;	/* the dash's hop, forward or back */
extern void rate_run( PLAYER_WORK *w ) ;	/* the run, in the grooves that run */
extern void rate_escape( PLAYER_WORK *w ) ;	/* the roll, in the grooves that roll */
extern void rate_escape0( PLAYER_WORK *w ) ;
extern void rate_escape1( PLAYER_WORK *w ) ;
extern int special_req_ck( void ) ;	/* either side's super combo stops the screen */
extern int pl0f_auto_atck( PLAYER_WORK *w ) ;	/* an attack picked by the opponent's distance and height */
extern int auto_atck_set( PLAYER_WORK *w ) ;	/* the opponent's coming attack copied */


/* the fighters' shots and effects */
extern PLAYER_WORK *pshl00_set( PLAYER_WORK *w, Uint8 type ) ;	/* Ryu's Hadouken: 0, 1 Shakunetsu, 2 to 4 Shinkuu */
extern void pls00_set( PLAYER_WORK *w, Uint8 type ) ;	/* an effect of Ryu's: 0 the whirl under his air Shinkuu Tatsumaki */
extern void shl00_ef_init( PLAYER_WORK *w ) ;	/* Ryu's effects set up (nothing calls it) */
extern void efct01_set( PLAYER_WORK *w ) ;	/* Ken's effects set up */
extern void pls01_set( PLAYER_WORK *w, Uint8 type ) ;	/* his Shoryuken's flame */
extern PLAYER_WORK *pshl01_set( PLAYER_WORK *w, Uint8 type ) ;	/* his Hadouken */
extern PLAYER_WORK *efct02_set( PLAYER_WORK *w ) ;	/* Chun-Li's effects set up, the work */
extern PLAYER_WORK *pls02_set( PLAYER_WORK *w, Uint8 type, Uint8 no ) ;	/* an effect of Chun-Li's: 0 the thing of one of her entrances; its work */
extern PLAYER_WORK *pshl02_set( PLAYER_WORK *w, Uint8 type, Uint8 type0 ) ;	/* her Kikouken: 0, 1 Kikoushou */
extern PLAYER_WORK *efct03_set( PLAYER_WORK *w ) ;	/* Guile's effects set up, the work */
extern PLAYER_WORK *pshl03_00_set( PLAYER_WORK *w, Uint8 type ) ;	/* his Sonic Boom: 0, 1 the Sonic Hurricane, 2 the entrance's */
extern int jp_catch_check( PLAYER_WORK *w, int no ) ;	/* the same in the air: not 0 if it takes */
extern int jp_catch_check4( PLAYER_WORK *w, int no ) ;	/* the opponent grabbed from the air, as jp_catch_check, by more of its states */
extern int jp_catch_check3( PLAYER_WORK *w, int no ) ;	/* an opponent on the ground grabbed from the air: 1 */
extern int dm_catch_check1( PLAYER_WORK *w, int no ) ;	/* the opponent grabbed from the air, as jp_catch_check, by fewer of its states */
extern int catch_check( PLAYER_WORK *w, int no ) ;	/* the opponent grabbed with throw no, if it can be: 1 */
extern int dm_catch_check( PLAYER_WORK *w, int no ) ;	/* as catch_check, by more of the opponent's states */
extern int jp_catch_check2( PLAYER_WORK *w, int no ) ;	/* the same, for an opponent standing */
extern void ok_catch( PLAYER_WORK *w ) ;	/* the grabbed opponent held */
extern int catch_dm_calc( PLAYER_WORK *w, int atck_hit ) ;	/* a throw's hit on the one held; 1 once it is beaten */
extern int catch_dm_calc2( PLAYER_WORK *w, int no ) ;	/* the same, with no combo, gauge or score */
extern void catch_out2( PLAYER_WORK *w, int atck_hit ) ;	/* a throw's last hit: the opponent knocked into its damage */
extern int catch_dm_calc3( PLAYER_WORK *w, int atck_hit ) ;	/* a hit on the one held that keeps the hold; 1 once it is out */
extern void pl_furi_check( PLAYER_WORK *w ) ;	/* a hold sped up by the buttons pressed */
extern int pl_nige_check( PLAYER_WORK *w, PLAYER_WORK *em ) ;	/* the one held breaks out by its buttons: 1 */
extern void ef_phit_spe_ctr_set( PLAYER_WORK *w, Sint16 x, Sint16 y ) ;	/* another effect at a place by the fighter */
extern void ef_phit_spe_set( PLAYER_WORK *w, Sint16 x, Sint16 y ) ;	/* and another */
extern void ef_phit_blade_set( PLAYER_WORK *w, Sint16 x, Sint16 y ) ;	/* a burst and its pieces at a place by the fighter's opponent */
extern void ef_phit_sup_set( PLAYER_WORK *w, Sint16 x, Sint16 y ) ;	/* and a fourth */
extern void ef_gcancel_set( PLAYER_WORK *w ) ;	/* a hit's mark where it met (hit_mark_x, hit_mark_y) */
extern int pl_rensya( PLAYER_WORK *w ) ;	/* a normal attack started by the light buttons: 1 */
extern PLAYER_WORK *efct04_set( PLAYER_WORK *w ) ;	/* Zangief's effects set up, the work */
extern void pls04_set( PLAYER_WORK *w, Uint8 type ) ;	/* an effect of Zangief's: 0 the whirl under his Double Lariat */
extern PLAYER_WORK *pshl05_set( PLAYER_WORK *w, Uint8 type, Uint8 no ) ;	/* his shots: 0 the Yoga Fire, 1 the Flame, 2 the Blast */
extern PLAYER_WORK *pls05_set( PLAYER_WORK *w, Uint8 type, Uint8 no ) ;	/* an effect of Dhalsim's: 0 the picture of his entrance; its work */
extern PLAYER_WORK *efct06_set( PLAYER_WORK *w ) ;	/* E. Honda's effects set up, the work */
extern PLAYER_WORK *pls06_set( PLAYER_WORK *w, Uint8 type, Uint8 no ) ;	/* an effect of E. Honda's: 0 the picture of his stamp; its work */
extern PLAYER_WORK *pshl06_set( PLAYER_WORK *w ) ;	/* the Oni-Musou's effect */
extern PLAYER_WORK *efct07_set( PLAYER_WORK *w ) ;	/* Blanka's effects set up, the work */
extern void pls07_set( PLAYER_WORK *w, Uint8 type ) ;	/* the Ground Shave's sparks, by its step */
extern PLAYER_WORK *shl08_piece_set( PLAYER_WORK *w, Sint8 kind ) ;	/* a piece of Vega's (nothing sets one) */
extern PLAYER_WORK *efct08_nail_set( PLAYER_WORK *w ) ;	/* Vega's claw set up, the work */
extern PLAYER_WORK *efct09_set( PLAYER_WORK *w ) ;	/* Sagat's */
extern PLAYER_WORK *pshl09_set( PLAYER_WORK *w, Uint8 type ) ;	/* his Tiger Shot: 0, 1 the Ground Tiger Shot, 2 to 7 the Tiger Cannon's */
extern PLAYER_WORK *efct08_mask_set( PLAYER_WORK *w ) ;	/* his mask, which a hit can knock off, the work */
extern PLAYER_WORK *efct08_set( PLAYER_WORK *w ) ;	/* the effect of his second win pose, the work */
extern PLAYER_WORK *pls08_set( PLAYER_WORK *w, Uint8 type, Uint8 no ) ;	/* an effect of Vega's: 0 the thing he tosses, 1 the thing that drops as he comes in; its work */
extern PLAYER_WORK *efct0a_set( PLAYER_WORK *w ) ;	/* M. Bison's effects set up */
extern PLAYER_WORK *pls0a_set( PLAYER_WORK *w, Uint8 type, Uint8 type0 ) ;	/* an effect of M. Bison's: 0 his glow, 1 the cape of his entrance, 2 his warp's shadows (type0 1 the other way); its work */
extern PLAYER_WORK *pshl0a_set( PLAYER_WORK *w ) ;	/* his Psycho Shot, by the button's strength */
extern void efct0f_set( PLAYER_WORK *w ) ;	/* Evil Ryu's effects set up */
extern void efct22_set( PLAYER_WORK *w ) ;	/* Joe Higashi's effects set up */
extern PLAYER_WORK *pls22_set( PLAYER_WORK *w, Uint8 type, Uint8 no ) ;	/* an effect of Joe's */
extern PLAYER_WORK *pls22_cyc_set( PLAYER_WORK *w, Uint8 no ) ;	/* another effect of his level 3 super combo */
extern PLAYER_WORK *pls22_set2( PLAYER_WORK *sw, Uint8 type ) ;	/* an effect on one of his tornados, which it follows */
extern PLAYER_WORK *pshl22_set( PLAYER_WORK *w, Uint8 type ) ;	/* his tornados: 0 the Hurricane Upper's, 1 to 6 the Screw Upper's, by its level */
extern PLAYER_WORK *pshl15_set( PLAYER_WORK *w ) ;	/* Kim's Haki Kyaku: the floor's crack */
extern PLAYER_WORK *efct0b_set( PLAYER_WORK *w ) ;	/* Sakura's effects set up */
extern PLAYER_WORK *efct0b_set2( PLAYER_WORK *w ) ;	/* the effect of her third win pose */
extern PLAYER_WORK *pshl0b_set( PLAYER_WORK *w, Uint8 type ) ;	/* her Hadouken: 0 held, 1 to 3 the Shinkuu's, 4 the plain one */
extern PLAYER_WORK *pl0c_eff_set( PLAYER_WORK *w, Uint8 type ) ;	/* Cammy's entrance effect */
extern PLAYER_WORK *efct0d_set( PLAYER_WORK *w ) ;	/* Akuma's effects set up */
extern void pls0d_set( PLAYER_WORK *w, Uint8 type ) ;	/* an effect of Akuma's: 0 the mark on his frames, 1 and 2 the pictures that fade out and in beside him, 3 one that follows his frames, 4 the mark at the screen's middle; 5 on the Dreamcast, a solid one beside him */
extern PLAYER_WORK *pshl0d_set( PLAYER_WORK *w, Uint8 type ) ;	/* his shots: 0 the Gou Hadouken, 1 the Zankuu, 2 to 4 the Shakunetsu, 5 to 7 the Messatsu Gou Hadou, 8 to 10 the Tenma Gou Zankuu */
extern void pls0f_set( PLAYER_WORK *w, Uint8 type ) ;	/* an effect of Evil Ryu's: 0 the mark at the screen's middle */
extern PLAYER_WORK *pshl0f_set( PLAYER_WORK *w, Uint8 type ) ;	/* his shots: 0 the Hadouken, 1 the Shakunetsu, 2 to 4 the Shinkuu Hadouken, 5 the level 3 one */
extern PLAYER_WORK *efct10_set( PLAYER_WORK *w ) ;	/* Kyo's effects set up */
extern void pls10_set( PLAYER_WORK *w, Uint8 type ) ;	/* an effect of Kyo's, his flames */
extern void exp10_set( PLAYER_WORK *w, Uint8 type, Sint16 x, Sint16 y ) ;	/* his flames, at a place by him */
extern PLAYER_WORK *pshl10_set( PLAYER_WORK *w, Uint8 type ) ;	/* his shots: 0 the Orochinagi's flame */
extern void efct11_set( PLAYER_WORK *w ) ;	/* Iori's effects set up */
extern void pls11_set( PLAYER_WORK *w, Uint8 type ) ;	/* an effect of Iori's */
extern PLAYER_WORK *pshl11_set( PLAYER_WORK *w, Uint8 type ) ;	/* his shots: 0 the Yami Barai, 1 the Saika's flame */
extern void exp11_set( PLAYER_WORK *w, Uint8 type, Sint16 x, Sint16 y ) ;	/* a fire of Iori's at a place by him */
extern void yami_kasu11_set( PLAYER_WORK *sw ) ;	/* a flame where his shot sw is */
extern PLAYER_WORK *efct12_set( PLAYER_WORK *w ) ;	/* Terry's effects set up */
extern void pls12_set( PLAYER_WORK *w, Uint8 type ) ;	/* an effect of Terry's */
extern PLAYER_WORK *pshl12_00_set( PLAYER_WORK *w, Uint8 type ) ;	/* his shots: 0 to 2 the Power Geyser's blasts, 6 to 8 the Power Wave */
extern PLAYER_WORK *efct13_set( PLAYER_WORK *w ) ;	/* Ryo's effects set up */
extern PLAYER_WORK *pshl13_00_set( PLAYER_WORK *w, Uint8 type ) ;	/* his shots: 0 the Ko-Ou Ken, 1 it in the air, 2 the Haoh Shoukou Ken */
extern PLAYER_WORK *efct14_set( PLAYER_WORK *w ) ;	/* Mai's effects set up */
extern void shl20_ef_set( PLAYER_WORK *w, Uint8 type ) ;	/* her flames through the Hishou Ryuu En Jin, set by nothing */
extern PLAYER_WORK *free14_ps_set( PLAYER_WORK *mw ) ;	/* her loose part behind one of her works; the work */
extern PLAYER_WORK *pshl14_00_set( PLAYER_WORK *w, Uint8 type ) ;	/* her shots: 0 the Ka Chou Sen, 1 and 5 the Ryuu En Bu's flame, 2, 3 and 6 the Kagerou no Mai's */
extern PLAYER_WORK *pl0e_bat_set( PLAYER_WORK *w, Uint8 no ) ;	/* Morrigan's bats: 0 to 3 in the fight, 4 to 7 in her entrance and win poses; the work */
extern PLAYER_WORK *darkness_eff_set( PLAYER_WORK *w, PLAYER_WORK *pw, Uint8 type ) ;	/* the bats as she leaves the Darkness Illusion */
extern PLAYER_WORK *efct0e_set( PLAYER_WORK *mw ) ;	/* her loose part behind one of her works; the work */
extern PLAYER_WORK *pl0e_eff_set( PLAYER_WORK *w, Uint8 no, Uint8 type ) ;	/* her other effects: 0 to 3 following her dash, 4 the bits off her, 5 a picture stepped by her buttons, 6 the Vector Drain's, 7 one at a place by its type, 8 one held to her opponent; the work */
extern PLAYER_WORK *pshl0e_00_set( PLAYER_WORK *w ) ;	/* her Soul Fist */
extern PLAYER_WORK *pshl0e_es_set( PLAYER_WORK *w ) ;	/* the Finishing Shower's shots */
extern PLAYER_WORK *pshl0e_01_set( PLAYER_WORK *w ) ;	/* the Soul Fist in the air */
extern PLAYER_WORK *pshl0e_esj_set( PLAYER_WORK *w ) ;	/* the Finishing Shower in the air */
extern void darkness_set( PLAYER_WORK *w ) ;	/* the Darkness Illusion's screen, once it catches */
extern PLAYER_WORK *efct23_set( PLAYER_WORK *w ) ;	/* Eagle's effects set up */
extern PLAYER_WORK *efct23_smoke_set( PLAYER_WORK *w ) ;	/* the flash of his counter super combo's swings */
extern PLAYER_WORK *pshl23_set( PLAYER_WORK *w, PLAYER_WORK *sw ) ;	/* a shot he knocks back */
extern void efct24_set( PLAYER_WORK *w ) ;	/* Maki's effects set up */
/* shl36_ef.c defines it with type a Uint8; pl24.c was built against a prototype with type an int
   (pl24_sp69's zero stores show it) */
#ifdef SHL36_EF_SET_NEW
extern PLAYER_WORK *pls24_set( PLAYER_WORK *w, Uint8 type ) ;	/* an effect of hers */
#else
extern void pls24_set( PLAYER_WORK *w, int type ) ;
#endif
extern void efct25_set( PLAYER_WORK *w ) ;	/* Kyosuke's effects set up */
extern PLAYER_WORK *pls25_set( PLAYER_WORK *w, Uint8 type, Uint8 no ) ;	/* an effect of Kyosuke's */
extern PLAYER_WORK *pshl25_set( PLAYER_WORK *w, Uint8 type, Uint8 no ) ;	/* his cutters and the level 3's blows */
extern void efct26_set( PLAYER_WORK *w ) ;	/* Athena's effects set up */
extern PLAYER_WORK *pls26_set( PLAYER_WORK *w, Uint8 type, Uint8 no ) ;	/* an effect of Athena's */
extern PLAYER_WORK *pshl26_set( PLAYER_WORK *w, Uint8 type ) ;	/* her shots: 0 the Psycho Ball, 1 the reflector, 2 and 3 the super combo's balls, 4 their shot */
extern PLAYER_WORK *pls27_set( PLAYER_WORK *w, Uint8 type, Uint8 no ) ;	/* an effect of Chang's */
extern PLAYER_WORK *pshl27_set( PLAYER_WORK *w, Uint8 type ) ;	/* his shots: 0 his iron ball, kept at shot_w from the start, 1 the punches pressed fast's */
extern void efct28_set( PLAYER_WORK *w ) ;	/* Todoh's effects set up */
extern PLAYER_WORK *pls28_set( PLAYER_WORK *w, Uint8 type ) ;	/* an effect of Todoh's */
extern PLAYER_WORK *pshl28_set( PLAYER_WORK *w, Uint8 type, Uint8 no ) ;	/* his waves: 0 the Kuuga, 1 upward, 2 in the air, 3 the super combo's; each in pieces by no */
extern void efct29_set( PLAYER_WORK *w ) ;	/* Rock's effects set up */
extern void pls29_set( PLAYER_WORK *w, Uint8 type, Uint8 no ) ;	/* an effect of Rock's */
extern void ef_delshl29_set( PLAYER_WORK *sw ) ;	/* his effect at his shot sw's place */
extern PLAYER_WORK *pshl29_set( PLAYER_WORK *w, Uint8 type, Uint8 no ) ;	/* his shots: 0 and 1 the Reppuken, 3 the Shine Knuckle's; the last set is his shot_w */
extern void pl29_crack_set( PLAYER_WORK *w ) ;	/* Rock's Crack Counter: an attack caught, the kick up starts */
extern void efct2a_set( PLAYER_WORK *w ) ;	/* Hibiki's effects set up */
extern PLAYER_WORK *pls2a_set( PLAYER_WORK *w, Uint8 type, Uint8 no ) ;	/* an effect of Hibiki's */
extern void efct2b_set( PLAYER_WORK *w ) ;	/* Haohmaru's effects set up */
extern void pls2b_set( PLAYER_WORK *w, Uint8 no ) ;	/* an effect of Haohmaru's */
extern PLAYER_WORK *pshl2b_set( PLAYER_WORK *w, Uint8 type ) ;	/* his shots: 0 the tornado; the last set is his shot_w */
extern void efct2c_set( PLAYER_WORK *w ) ;	/* Yun's effects set up */
extern void pls2c_set( PLAYER_WORK *w, Sint8 type, Sint8 type0 ) ;	/* an effect of Yun's */
extern PLAYER_WORK *pshl2c_set( PLAYER_WORK *w, Uint8 type ) ;	/* his shots: 0 the kick super's, 1 the level 3 dive's throw, 2 the stamping palm's */
extern PLAYER_WORK *efct2d_set( PLAYER_WORK *w ) ;	/* Shin Gouki's effects set up */
extern void pls2d_set( PLAYER_WORK *w, Uint8 type ) ;	/* an effect of Shin Gouki's */
extern PLAYER_WORK *pshl2d_set( PLAYER_WORK *w, Uint8 type ) ;	/* his shots: 1 the Zankuu Hadouken, 2 to 4 the Shakunetsu, 5 to 7 the Messatsu Gou Hadou, 8 to 10 the Tenma Gou Zankuu */
extern PLAYER_WORK *efct2e_set( PLAYER_WORK *w ) ;	/* God Rugal's effects set up */
extern void pls2e_set( PLAYER_WORK *w, Uint8 no ) ;	/* an effect of God Rugal's */
extern PLAYER_WORK *pshl2e_set( PLAYER_WORK *w, Uint8 no ) ;	/* his shots, by the move */
extern PLAYER_WORK *efct2f_set( PLAYER_WORK *w ) ;	/* Rolento's effects set up */
extern PLAYER_WORK *pl2f_wire_efct( PLAYER_WORK *w, Uint8 end ) ;	/* the dust of his dash, every eighth frame or at its end */
extern PLAYER_WORK *pls2f_set( PLAYER_WORK *w, Uint8 type, Uint8 no ) ;	/* an effect of Rolento's */
extern void Rolent_fire_pull( PLAYER_WORK *w ) ;	/* four puffs about a fighter */
extern PLAYER_WORK *pshl2f_set( PLAYER_WORK *w, Uint8 type, Uint8 no ) ;	/* his grenades and shots */
extern void pshl2f1_exp0_pull( PLAYER_WORK *w ) ;	/* a blow's spark 16 up from a work of his, and its sound */
extern void pshl2f1_exp1_pull( PLAYER_WORK *w ) ;	/* the same at a place picked at random */
extern void pl23_golf_set( PLAYER_WORK *w, PLAYER_WORK *sw ) ;	/* a shot met by his swing */
extern void pl23_gatck_set( PLAYER_WORK *w ) ;	/* an attack caught by his counter super combo */
extern void pl16_atemi_set( PLAYER_WORK *w ) ;	/* Geese's counter: an attack caught, the throw starts */
extern void efct16_set( PLAYER_WORK *w ) ;	/* Geese Howard's effects set up */
extern void pls16_set( PLAYER_WORK *w, Uint8 type, Uint8 no ) ;	/* an effect of Geese's */
extern PLAYER_WORK *pshl16_set( PLAYER_WORK *w, Uint8 type, Uint8 no ) ;	/* his shots: 0 the Shippuken, 1 and 2 the Reppuken, 3 the Raging Storm's and the three shots */
extern void pl17_sado_set( PLAYER_WORK *w ) ;	/* Yamazaki's counter: an attack caught, the blow back starts */
extern void pl17_kaesi_set( PLAYER_WORK *w, PLAYER_WORK *sw ) ;	/* a shot met by his Baigaeshi, and lost */
extern void efct17_set( PLAYER_WORK *w ) ;	/* Ryuji Yamazaki's effects set up */
extern void pls17_set( PLAYER_WORK *w, Uint8 no ) ;	/* an effect of Yamazaki's */
extern PLAYER_WORK *pshl17_00_set( PLAYER_WORK *w, Uint8 no ) ;	/* the shot the Baigaeshi sends back, by its strength */
extern PLAYER_WORK *efct18_set( PLAYER_WORK *w ) ;	/* Raiden's effects set up */
extern void shl24_ef_set( PLAYER_WORK *w, Uint8 type ) ;	/* a flash of his, set by nothing */
extern PLAYER_WORK *pshl18_00_set( PLAYER_WORK *w, Uint8 no ) ;	/* his mist: 0 the Dokugiri's, 1 the super combo's */
extern PLAYER_WORK *efct19_set( PLAYER_WORK *w ) ;	/* Rugal's effects set up */
extern void pls19_set( PLAYER_WORK *w, Uint8 no ) ;	/* an effect of Rugal's: 0 to 3 his entrances', 4 to 6 his special move 8's */
extern PLAYER_WORK *pshl19_set( PLAYER_WORK *w, Uint8 type ) ;	/* his shots, by the move */
extern PLAYER_WORK *efct1a_set( PLAYER_WORK *w ) ;	/* Vice's effects set up */
extern void pls1a_set( PLAYER_WORK *w, Uint8 no ) ;	/* an effect of Vice's: 0 to 3 and 5 to 8 her grabs' and slams', 43 on a picture of her frames' */
extern void efct1b_set( PLAYER_WORK *w ) ;	/* Benimaru's effects set up */
extern void shl27_third_ef_init( PLAYER_WORK *w ) ;	/* the third loose part of shl27_init alone, set up */
extern void pls1b_set( PLAYER_WORK *w, Uint8 no ) ;	/* an effect of Benimaru's */
extern PLAYER_WORK *pshl1b_set( PLAYER_WORK *w, Uint8 type ) ;	/* his shots, by the move */
extern void efct1c_set( PLAYER_WORK *w ) ;	/* Yuri's effects set up */
extern PLAYER_WORK *pshl1c_00_set( PLAYER_WORK *w, Uint8 no ) ;	/* her shots, by the move */
extern void efct1d_set( PLAYER_WORK *w ) ;	/* King's effects set up */
extern void pls1d_set( PLAYER_WORK *w, Uint8 no ) ;	/* an effect of hers */
extern PLAYER_WORK *pshl1d_set( PLAYER_WORK *w, Uint8 type ) ;	/* her kicked shots, by the move */
extern void efct1e_set( PLAYER_WORK *w ) ;	/* Nakoruru's effects set up */
extern PLAYER_WORK *pls1e_set( PLAYER_WORK *w, Uint8 no ) ;	/* an effect of hers, its work */
extern void pet1e_set( PLAYER_WORK *w ) ;	/* Mamahaha, her hawk, set up to follow her */
extern PLAYER_WORK *pshl1e_set( PLAYER_WORK *ew, Uint8 kind, Uint8 no ) ;	/* a shot of Mamahaha's, its work */
extern PLAYER_WORK *pshl1e_set2( PLAYER_WORK *w, Uint8 no, Uint8 kind ) ;	/* her shots, by the move */
extern void pl1e_rate_sub( PLAYER_WORK *w, int spd ) ;	/* a move along its dir */
extern int pl1e_get_dir( XYZ *from, XYZ *to ) ;	/* the direction, 0 to 31, from one place to another */
extern void efct1f_set( PLAYER_WORK *w ) ;	/* Orochi Iori's effects set up */
extern void pls1f_set( PLAYER_WORK *w, Uint8 type ) ;	/* an effect of his */
extern PLAYER_WORK *pl20_eff_set( PLAYER_WORK *w, Sint8 type, Sint8 no ) ;	/* an effect of Balrog's */
extern PLAYER_WORK *pshl20_00_set( PLAYER_WORK *w, Uint8 no ) ;	/* his shots: 0 the Gigaton Blow's */
extern PLAYER_WORK *pshl21_set( PLAYER_WORK *w, Uint8 type ) ;	/* his Gadouken: 0, 1 to 3 the Shinkuu Gadouken's by its level */
extern PLAYER_WORK *pshl04_set( PLAYER_WORK *w, Uint8 type, Uint8 type0 ) ;	/* the Banishing Flat's effect */
extern void cam_shake_set( Uint8 type ) ;	/* the screen shaken */
extern void gouki_mp_on( void ) ;	/* both fighters hidden, the screen dark */
extern void gouki_mp_off( PLAYER_WORK *em ) ;	/* both shown again */
extern void hibiki_mp_on0( void ) ;	/* the same as gouki_mp_on */
extern void hibiki_mp_on1( void ) ;	/* the screen white behind both fighters, for a throw's flash */
extern void hibiki_mp_off( PLAYER_WORK *em ) ;	/* both shown again and the back's colour back */
extern void sdStrVolumeSetN( Uint8 vol ) ;	/* the song's volume */
extern void s3l_fade_in_set( Uint16 time ) ;	/* the song faded back in */
extern void ef_gr_hit_set( PLAYER_WORK *w, Sint16 x, Sint16 y ) ;	/* a heavy landing's dust, with a shake */
extern void ef_sp_gr_hit_set( PLAYER_WORK *w, Sint16 x, Sint16 y ) ;	/* the dust as someone is slammed down */
extern void ef_sp_wall_hit_set( PLAYER_WORK *w, Sint16 x, Sint16 y ) ;	/* the dust as someone hits the screen's side, with a shake */
extern void ef_bomb_set( PLAYER_WORK *w, Sint16 x, Sint16 y ) ;	/* a blow's spark at x and y from the fighter, with the pad's shake */
extern void ef_phit_set( PLAYER_WORK *w, Sint16 x, Sint16 y ) ;	/* a small hit's sparks at x and y from the fighter */
extern void ef_hit_set( PLAYER_WORK *w ) ;	/* the sparks where the attack hit, by its kind, and the pieces */
extern void ef_pgcancel_set( PLAYER_WORK *w, Sint16 x, Sint16 y ) ;	/* the flash as a counter catches an attack */
extern void ef_guard_set( PLAYER_WORK *w ) ;	/* a guarded hit's sparks at its place (hit_mark_x, hit_mark_y) */
extern void ef_spark1_set( PLAYER_WORK *w, Sint16 x, Sint16 y ) ;	/* a spark, of kind 3, at x and y from the fighter */
extern void ef_pguard_sp_set( PLAYER_WORK *w, Sint16 x, Sint16 y ) ;	/* two sparks, of kinds 3 and 5, at x and y from the fighter */
extern void ef_gcrush_set( PLAYER_WORK *w ) ;	/* the other guard's burst at the hit's place, with sound 68 */

/* bonus.c: the bonus messages, each side's three lines of them, and the round's bonuses */
extern void bonus_gp_calc( PLAYER_WORK *w, Sint32 pts ) ;	/* the finishing hit's points, for a player's side */
extern void PullSign( void ) ;	/* each side's work and its three lines */
extern int next_score_ck( void ) ;	/* 1 when the round is over, by a beaten fighter or the time, and the win pose taken */
extern void ClearBonusCalc( Sint8 side ) ;	/* a side's bonuses for the round won, in its score */
extern void SignBoardSet( Sint8 side, Uint8 last ) ;	/* their messages: the first ones, or the last (last != 0) */
extern void SignBoardErase( Sint8 side ) ;	/* a side's lines ended */

/* se_req.c: the fighters' sounds: shared ones and their own, panned to where they stand */
extern void CpSnd_cm_vo_Req( PLAYER_WORK *w, Uint8 code ) ;	/* a sound of the shared ones, by the fighter */
extern void CpSnd_cw_vo_Req( PLAYER_WORK *w, Uint8 no ) ;	/* the same, for an effect (by its char_side) */
extern void CpSnd_pl_vo_Req( PLAYER_WORK *w, Uint8 no ) ;	/* one of the character's sounds */
extern void CpSnd_wk_vo_Req( PLAYER_WORK *w, Uint8 code ) ;	/* the same, for an effect */
extern void CpSnd_sw_vo_Req( PLAYER_WORK *w, Uint8 no ) ;	/* the stage's sound no, from where its model is */
extern void CpSnd_st_pan_Req( PLAYER_WORK *w, Uint8 no, int pan ) ;	/* moved to pan */
extern void CpSnd_st_vol_Req( PLAYER_WORK *w, Uint8 no, Uint8 vol ) ;	/* its volume */
extern void pl_die1_sd( PLAYER_WORK *w ) ;	/* its cry, once (pl_dead_vc) */
extern void pl_die2_sd( PLAYER_WORK *w ) ;
extern void pl_dm0_sd( PLAYER_WORK *w ) ;	/* its cry, and now and then a voice of pain */
extern void pl_dm1_sd( PLAYER_WORK *w ) ;	/* the same, by the strength of the hit */
extern void dm_air_voice_req( PLAYER_WORK *w ) ;	/* the same, in the air or not */
extern void dm_voice_sel_req( PLAYER_WORK *w, int kind ) ;	/* one of the three */
extern void pl_punch0_sd( PLAYER_WORK *w ) ;	/* its cry 54, and shared sound 0 */
extern void pl_punch1_sd( PLAYER_WORK *w ) ;	/* the same, sound 1 */
extern void pl_punch2_sd( PLAYER_WORK *w ) ;
extern void pl_kick0_sd( PLAYER_WORK *w ) ;
extern void pl_kick1_sd( PLAYER_WORK *w ) ;
extern void pl_kick2_sd( PLAYER_WORK *w ) ;
extern void pl_blade0_sd( PLAYER_WORK *w ) ;	/* its cry, and sound 0, or 8 by its opponent's blade_flag */
extern void pl_blade1_sd( PLAYER_WORK *w ) ;
extern void pl_blade2_sd( PLAYER_WORK *w ) ;
extern void pl_explose_sd( PLAYER_WORK *w ) ;	/* its cry, and shared sound 16 */
extern void pl_fire_sd( PLAYER_WORK *w ) ;
extern void pl_elec_sd( PLAYER_WORK *w ) ;
extern void pl_tight_sd( PLAYER_WORK *w ) ;
extern void pl_bite_sd( PLAYER_WORK *w ) ;
extern void pl_bone_sd( PLAYER_WORK *w ) ;
extern void pl_down1_sd( PLAYER_WORK *w ) ;	/* shared sound 50 */
extern void pl_down2_sd( PLAYER_WORK *w ) ;
extern void pl_down3_sd( PLAYER_WORK *w ) ;
extern void pl_down4_sd( PLAYER_WORK *w ) ;
extern void pl_fstep_sd( PLAYER_WORK *w ) ;
extern void pl_fstepe_sd( PLAYER_WORK *w ) ;
extern void pl_rune_sd( PLAYER_WORK *w ) ;
extern void pl_bstep_sd( PLAYER_WORK *w ) ;
extern void pl_bstepe_sd( PLAYER_WORK *w ) ;
extern void pl_jump_sd( PLAYER_WORK *w ) ;	/* the jump's sound */
extern void pl_land_sd( PLAYER_WORK *w ) ;	/* the landing's sound */
extern void pl_trijump_sd( PLAYER_WORK *w ) ;
extern void pl_spin_sd( PLAYER_WORK *w ) ;	/* the fall's sound, by its weight */
extern void pl_sake_vc( PLAYER_WORK *w ) ;	/* shared sound 33, and its sound 69 */
extern void pl_atemi_sd( PLAYER_WORK *w ) ;	/* shared sound 76, and its opponent's cry 54 */
extern void pl_guard_sd( PLAYER_WORK *w ) ;	/* the sound of a blow, by its strength and the two fighters */
extern void pl_crash_sd( PLAYER_WORK *w ) ;	/* shared sound 68, and its sound 5 */
extern void pl_catch_sd( PLAYER_WORK *w ) ;	/* the grabbed opponent's cry */
extern void pl_sliding_sd( PLAYER_WORK *w ) ;
extern void pl_spcom_sd( PLAYER_WORK *w ) ;	/* the menus' sound of its groove */
extern void pl_oricom_sd( PLAYER_WORK *w ) ;	/* the menus' sound 98, from where it stands */
extern void pl_piyo_sd( PLAYER_WORK *w ) ;	/* a shared sound of its groove */
extern void pl_piyo_stop( PLAYER_WORK *w ) ;	/* shared sound 79, for some grooves */
extern void pl_kiai_sd( PLAYER_WORK *w ) ;
extern void pl_kiai_off_sd( PLAYER_WORK *w ) ;
extern void pl_kiai_vc( PLAYER_WORK *w ) ;	/* its sound 15 */
extern void pl_escape_vc( PLAYER_WORK *w ) ;	/* its sound 6 or 7, and shared sound 63 */
extern void pl_se55b_set( PLAYER_WORK *w ) ;	/* shared sound 55 alone */
extern void pl_suka_vc( PLAYER_WORK *w ) ;
extern void pl_chou1_vc( PLAYER_WORK *w ) ;
extern void pl_chou2_vc( PLAYER_WORK *w ) ;
extern void pl_sound18_set( PLAYER_WORK *w ) ;
extern void pl_gauge_max_sd( PLAYER_WORK *w ) ;	/* the gauge's level's sound, by its groove */
extern void pl_oricom_vc( PLAYER_WORK *w ) ;
extern void pl_block_vc( PLAYER_WORK *w ) ;
extern void pl_adv_vc( PLAYER_WORK *w ) ;
extern void pl_sound67_set( PLAYER_WORK *w ) ;
extern void pl_down_vc( PLAYER_WORK *w ) ;
extern Sint16 *voice_tbl[PL_MAX] ;	/* each character's voices: a sound and the frames it lasts */
extern int pl_speech( PLAYER_WORK *w, int no ) ;	/* one of the character's voices: the frames it lasts */
extern void pl_setoff_sd( PLAYER_WORK *w ) ;	/* shared sound 42, by char_side */
extern void pl_nuke_sd( PLAYER_WORK *w ) ;	/* shared sound 41, and both fighters' sound 5 */
extern void pl_sting_sd( PLAYER_WORK *w ) ;
extern void pl_shell_hit_sd( PLAYER_WORK *w ) ;
extern void pl_sp0_hit_sd( PLAYER_WORK *w ) ;
extern void pl_sp1_hit_sd( PLAYER_WORK *w ) ;
extern void pl_no_hit_sd( PLAYER_WORK *w ) ;	/* its sound 54, and shared sound 25 */
extern void pl_gd_cancel_sd( PLAYER_WORK *w ) ;
extern void pl_counter_sd( PLAYER_WORK *w ) ;	/* nothing */
extern void pl_block_sd( PLAYER_WORK *w ) ;
extern void pl_jdef_sd( PLAYER_WORK *w ) ;
extern void pl_n_max_sd( PLAYER_WORK *w ) ;
extern void pl_n_stock_sd( PLAYER_WORK *w ) ;	/* the menus' sound 116 for its side */
extern void pl_k_stock_sd( PLAYER_WORK *w ) ;	/* and 118 */
extern void Pit01_set( PLAYER_WORK *pl_w ) ;	/* a side's gauges in the fight */
extern void pl_vc_stop( PLAYER_WORK *w ) ;
extern void pl_sd_stop( PLAYER_WORK *w ) ;
extern void pl_dm_stop( PLAYER_WORK *w ) ;
extern void pl_all_stop( PLAYER_WORK *w ) ;	/* its sound 54, its cry */
extern void pl_hit_tbl_sd( PLAYER_WORK *w, Sint8 code ) ;	/* the sound of the hit that struck it, by the hit's kind */
extern void pl_chr_tbl_sd( PLAYER_WORK *w, Uint16 code ) ;	/* a fighter's frame's sound */
extern void wk_chr_tbl_sd( PLAYER_WORK *w, Uint16 code ) ;	/* an effect's */
extern Uint16 get_2d_pan2( PLAYER_WORK *w ) ;	/* a model's pan, 0 to 15 */

/* hit.c: the hits between the two fighters, their points, and the reactions to them */
extern void hit_ck0( void ) ;
extern HIT_ST hit_st0, hit_st1 ;	/* each side's state when it was last hit */
extern Sint8 auto_guard[2] ;	/* each side's */
extern Uint8 hs_timer_tbl[35][2][2] ;
extern Sint8 na_check( void ) ;	/* 0 when a computer's fighter is character 13, 25, 45 or 46 */
extern void no_guard_set( PLAYER_WORK *at_w, PLAYER_WORK *dm_w ) ;
extern void dm_calc_die( PLAYER_WORK *dm_w ) ;
extern void dm_set_h_back( PLAYER_WORK *w ) ;
extern void pl_ck_sub( PLAYER_WORK *at_w, PLAYER_WORK *dm_w ) ;	/* at_w's attack against dm_w's body */
extern int vs_no_hit_ck( PLAYER_WORK *w ) ;	/* 1 when w can be hit */
extern void gp_at_checker( PLAYER_WORK *at_w, PLAYER_WORK *dm_w, HIT_ST *st ) ;
extern void score_set( PLAYER_WORK *w ) ;
extern void dm_cnt_calc( PLAYER_WORK *w, PLAYER_WORK *dm_w ) ;	/* the combo's count and its hits */
extern void dm_data_set( PLAYER_WORK *at_w, PLAYER_WORK *dm_w ) ;
extern void slow_time_set( PLAYER_WORK *w, Sint8 slow_type ) ;	/* the slow motion at a heavy hit */
extern void auto_grd_time_set( PLAYER_WORK *w ) ;	/* the guard mark shown, while the option is on */
extern Sint8 blocking_ok_ck( PLAYER_WORK *w, HIT_DATA *at_tbl ) ;	/* the parry w makes of a hit, 0 none */
extern void blocking_set( PLAYER_WORK *w, PLAYER_WORK *at_w, Uint8 block_kind ) ;	/* w parries at_w's attack */

/* hit.c, next: Just Defend, a hit's damage and the super combo gauge */
extern Sint8 jd_ok_ck( PLAYER_WORK *w, HIT_DATA *hd ) ;	/* the Just Defend w makes of a hit, 0 none */
extern void jd_set( PLAYER_WORK *w, PLAYER_WORK *at_w, Uint8 no, HIT_DATA *hd ) ;
extern void shock_set( PLAYER_WORK *at_w, PLAYER_WORK *dm_w ) ;	/* the way dm_w is knocked */
extern void calc_main( PLAYER_WORK *at_w, PLAYER_WORK *dm_w ) ;	/* the damage of at_w's hit on dm_w */
extern void damage_point_set( PLAYER_WORK *dm_w ) ;
extern void kezuri_calc( PLAYER_WORK *at_w, HIT_DATA *atck_ad ) ;
extern void def_calc( PLAYER_WORK *dm_w ) ;
extern void atck_calc( PLAYER_WORK *w ) ;
extern void sp_point_set( PLAYER_WORK *dm_w ) ;	/* the gauge a hit on dm_w gives each side */
extern void super_calc( PLAYER_WORK *w, Sint16 super_buff ) ;	/* the super combo gauge added to, by the groove */
extern void super_add( PLAYER_WORK *w, Sint16 super_buff ) ;	/* the gauge an attack gives, but none in the S and K grooves */

/* hit.c, last: the fighters pushed apart, the shots' hits, the boxes met, and a hit that would KO */
extern void oshi_move( void ) ;
extern void pshl_pshl_check( void ) ;
extern void pshl_pl_check( void ) ;
extern int hit_range_ck( PLAYER_WORK *at_w, PLAYER_WORK *dm_w, HIT_BOX *atck, HIT_BOX *range ) ;
extern int at_shl_ck( PLAYER_WORK *w ) ;	/* 1 for an effect's work, 0 for a fighter's */
extern int dm_die_ck( PLAYER_WORK *w, int no ) ;	/* 1 when w's attack no would beat the opponent */
extern void dm_cnt_calc( PLAYER_WORK *w, PLAYER_WORK *dm_w ) ;	/* a hit counted in the attacker's combo */

extern void ScrollMainMove( void ) ;	/* the scroll's frame */
extern void scr_init( void ) ;	/* the scroll set up, the screen in the middle */

/* stg_ef.c: the stages' own effects; stage_set_init is in scr.h */
extern void stage_set_move( void ) ;	/* the stage's frame */
extern void stg_ef_main( PLAYER_WORK *ew ) ;	/* a stage model's frame, by the stage */
extern void st00_wk_move( PLAYER_WORK *ew ) ;	/* each stage's models' frame */
extern void st01_wk_move( PLAYER_WORK *ew ) ;
extern void st02_wk_move( PLAYER_WORK *ew ) ;
extern void st03_wk_move( PLAYER_WORK *ew ) ;
extern void st04_wk_move( PLAYER_WORK *ew ) ;
extern void st05_wk_move( PLAYER_WORK *ew ) ;
extern void st06_wk_move( PLAYER_WORK *ew ) ;
extern void st07_wk_move( PLAYER_WORK *ew ) ;
extern void st08_wk_move( PLAYER_WORK *ew ) ;
extern void st09_wk_move( PLAYER_WORK *ew ) ;
extern void st0a_wk_move( PLAYER_WORK *ew ) ;
extern Float stg_tblmove_calc( Float *key, Sint32 time, Sint32 now, Sint32 keys ) ;	/* a value along keys spread over time */
extern Float stg_tblrevs_calc( Float *key, Sint32 time, Sint32 now, Sint32 keys ) ;	/* the same, from the last key */
extern Sint16 stg_mdlmove_calc( Sint16 *key, Sint32 time, Sint32 now, Sint32 keys ) ;	/* the key at now */
extern Float stg_mtnmove_calc_l( TBL_POINT *tbl, int x, int n ) ;	/* motion_float_liner's twin */
extern Sint32 stg_get_initpos( int no ) ;	/* the place in its list of the stage's model no */

/* pl_main.c: the fighters' frame */
extern void move_player_work( void ) ;
extern void gc_init( PLAYER_WORK *w ) ;	/* the guard at its start */
extern void gc_ctr_set( PLAYER_WORK *w ) ;	/* the guard's level shown */
extern void pl_command_clr( PLAYER_WORK *w ) ;	/* the special moves' command works cleared */
extern void pl_move_2( PLAYER_WORK *w ) ;	/* a fighter's move by its routine_1 */
extern void vit_rcv_time_set( PLAYER_WORK *w ) ;

/* pl_nml.c: a fighter's moves by its routine_1: free, hit, throwing, thrown, its win, time over, KO and entrance */
extern void pl_move0( PLAYER_WORK *w ) ;
extern void pl_r_check( PLAYER_WORK *w ) ;
extern int nml_05_ck( PLAYER_WORK *w ) ;	/* nothing calls it */
extern void pl_move1( PLAYER_WORK *w ) ;	/* a fighter hit (routine_1 1) */
extern void dm_air_6_set( PLAYER_WORK *w ) ;
extern int dm_up_ck( PLAYER_WORK *w ) ;	/* nothing calls it */
extern void dm_rate_set( PLAYER_WORK *w, int no ) ;	/* its speeds as it is knocked away */
extern void pl_dm_to_clr( PLAYER_WORK *w ) ;	/* a hit's start: what the last one left cleared */
extern void pl_move2( PLAYER_WORK *w ) ;	/* a fighter throwing (routine_1 2) */
extern void pl_move3( PLAYER_WORK *w ) ;	/* a fighter thrown (routine_1 3) */
extern void pl_move4( PLAYER_WORK *w ) ;	/* (routine_1 4) */
extern void pl_move5( PLAYER_WORK *w ) ;	/* out of time (routine_1 5) */
extern void plxx_lost( PLAYER_WORK *w ) ;	/* every character's time over */
extern void pl_move6( PLAYER_WORK *w ) ;	/* beaten (routine_1 6) */
extern void pl_move7( PLAYER_WORK *w ) ;	/* the entrance (routine_1 7) */
extern int pl_sit_ck( PLAYER_WORK *w ) ;	/* the stick held down */
extern int pl_jump_ck( PLAYER_WORK *w ) ;	/* the stick held up */
extern void pl_jump_rate( PLAYER_WORK *w ) ;	/* a jump's speeds, by its way */
extern void pl_low_jump_set( PLAYER_WORK *w ) ;	/* nothing calls it */
extern int pl_nage_ck( PLAYER_WORK *w ) ;	/* a throw asked for and tried: 1 if it takes */
extern int pl_nage_on( PLAYER_WORK *w ) ;	/* the throw tried: 1 if it takes */
extern void pl_nage_set( PLAYER_WORK *w ) ;	/* on to the throw (routine_1 2) */
extern int pl_atck_ck( PLAYER_WORK *w ) ;	/* an attack's button pressed */
extern void pl_atck_set( PLAYER_WORK *w ) ;	/* on to an attack on the floor */
extern void pl_jatck_set( PLAYER_WORK *w ) ;	/* on to an attack in the air */
extern void pl_atck_sub( PLAYER_WORK *w ) ;	/* an attack's strength and button, by the button pressed */
extern int pl_escape_ck( PLAYER_WORK *w ) ;	/* the roll's buttons, in a groove that rolls or dodges */

/* pl_sub.c: the moves the grooves allow, the wall jump, the guard, the walk, the round's end, a fighter set up,
   and the commands read each frame */
extern void pl_escape_set( PLAYER_WORK *w ) ;	/* a roll, or a dodge (roll_type -1) */
extern int down_esc_ck( PLAYER_WORK *w ) ;	/* a safe fall asked for */
extern void down_esc_set( PLAYER_WORK *w ) ;
extern int sp_gauge_up_ck( PLAYER_WORK *w ) ;	/* the gauge's charge asked for */
extern void sp_gauge_up_set( PLAYER_WORK *w ) ;
extern int sp_gauge_up( PLAYER_WORK *w ) ;	/* the charge's frame: 1 once the gauge is at its max */
extern void sp_gauge_up_sub( PLAYER_WORK *w ) ;	/* the gauge's max reached, in the grooves that hold it */
extern void pl_gp_calc( PLAYER_WORK *w, Sint32 pts, int no ) ;	/* points to its side's score, and its message (no >= 0) */
extern void gp_judge( PLAYER_WORK *w, Sint8 no ) ;	/* the score's message alone */
extern void sp_gauge_sub( PLAYER_WORK *w ) ;	/* the max's frame: the gauge or its time runs down */
extern int pl_delta_ck( PLAYER_WORK *w ) ;
extern void pl_delta_set( PLAYER_WORK *w ) ;
extern int pl_guard_ck( PLAYER_WORK *w ) ;	/* held back while an attack is out */
extern int pl_guard_ck2( PLAYER_WORK *w ) ;	/* the same */
extern void pl_guard_set( PLAYER_WORK *w ) ;
extern int pl_walk_ck( PLAYER_WORK *w ) ;
extern void pl_walk_set( PLAYER_WORK *w ) ;
extern void pl_walk_rate( PLAYER_WORK *w ) ;
extern int pl_swalk_ck( PLAYER_WORK *w ) ;	/* never */
extern void pl_swalk_set( PLAYER_WORK *w ) ;
extern int pl_win_ck( PLAYER_WORK *w ) ;	/* the opponent beaten, or the round over */
extern void pl_win_set( PLAYER_WORK *w ) ;	/* on to the win, or time over */
extern int pl_here_ck( PLAYER_WORK *w ) ;	/* standing still while the system's here_busy_flag is set */
extern void pl_time_over( PLAYER_WORK *w ) ;	/* the round over by the system: the side it names wins */
extern void pl_to_clr( PLAYER_WORK *w ) ;	/* a move's flags cleared */
extern void pl_type_set( PLAYER_WORK *w ) ;	/* a fighter set up for a round */
extern void pl_walk_sub( PLAYER_WORK *w ) ;	/* the walk's frame */
extern void pl_special_ck( PLAYER_WORK *w ) ;	/* the commands read */
extern void joke_ck( PLAYER_WORK *w ) ;	/* nothing */
extern int oricom_ck( PLAYER_WORK *w ) ;	/* a custom combo asked for */
extern void max_start_set( PLAYER_WORK *w ) ;	/* the max mode started */
extern void pl_range_ck( PLAYER_WORK *w ) ;	/* kept within the screen, the opponent pushed back with it */
extern void catch_range( PLAYER_WORK *w ) ;	/* both fighters kept within it together */
extern void yoke_checker( PLAYER_WORK *w ) ;
extern void pl_type_changer( PLAYER_WORK *w ) ;
extern void pl_yusen_set( PLAYER_WORK *w ) ;	/* the drawing priority (pl_chr_prio) */
extern void oricom_atck_ck( PLAYER_WORK *w ) ;	/* an attack started while the last one's hit holds */
extern void oricom_jatck_ck( PLAYER_WORK *w ) ;	/* the same in the air */

/* pl_nml.c: a fighter's debug screens, and its counts made each frame */
extern void pl_debug_disp( PLAYER_WORK *w ) ;
extern void timer_dec_sub( PLAYER_WORK *w ) ;
extern void target_dist( PLAYER_WORK *w ) ;	/* how far it is from the opponent's push box (em_target_dist) */
extern void hit_type_clr( PLAYER_WORK *w ) ;

/* cpu.c: the computer's play, by the scripts in its fighter's data */
extern int cpu_req_ck( PLAYER_WORK *w ) ;	/* a request the script left, taken once its attack is out */
extern int em_jatck_ck( PLAYER_WORK *w ) ;	/* an attack in the air, once the opponent is in its reach */
extern int em_guard_ck( PLAYER_WORK *w ) ;	/* the opponent attacking */
extern void em_guard_set( PLAYER_WORK *w ) ;
extern int em_delta_ck( PLAYER_WORK *w ) ;
extern void enemy_read( PLAYER_WORK *w ) ;	/* the computer's frame */
extern int em_eye_ck( PLAYER_WORK *w ) ;
extern void em_eye_set( PLAYER_WORK *w ) ;
extern void em_read_sub( PLAYER_WORK *w ) ;	/* the command read run */
extern void enemy_reset( PLAYER_WORK *w ) ;	/* as it gets up, by its script's first word */
extern void em_init_yu( void ) ;	/* the scripts' errors cleared */

/* cpu_level.c: the computer's level of play, by the human side's points */
extern void stage_nando( void ) ;	/* a round's start */
extern void round_nando( void ) ;
extern void nando_move( void ) ;
extern void cont_nando( PLAYER_WORK *w ) ;	/* a continue */
extern void round_end_nando( void ) ;	/* a round won */
extern void nage_nando( PLAYER_WORK *w ) ;
extern void special_nando( PLAYER_WORK *w ) ;
extern void super_nando( PLAYER_WORK *w ) ;
extern void atemi_nando( PLAYER_WORK *w ) ;
extern void combo_nando( PLAYER_WORK *w ) ;
extern void touroku_nando( PLAYER_WORK *w ) ;
extern void oni_tbl_set( void ) ;	/* where the computer's scripts start, by chance */
extern void cpu_level_none( void ) ;

/* pl0e.c: Morrigan's own dash, which pl_move0 runs for her */
extern void rate0e_run( PLAYER_WORK *w ) ;

/* each side's place at the start of a round */
extern const XYZ pl_init_pos_tbl[2] ;

#endif
