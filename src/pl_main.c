/* The fighters' frame: who faces where, their stick and buttons read, the order they move in, a
   fighter's start, its move by routine, its guard, and the commands' works cleared. */
#include "player.h"
#include "pl2d_def.h"
#ifdef HOST_PORT
#include "groove_run.h"	/* Groove Endless's cards (port/sys/groove_run.c): each hook below is inert until a run starts */
#endif

extern void *memset( void *s, int c, unsigned long n ) ;

#define KEY_LR	( KEY_LEFT | KEY_RIGHT )	/* the stick's two sides, swapped for a fighter facing right */

Uint8 reversal_timer[2] ;	/* the frames each side's REVERSAL! is shown */
static Sint16 vital_rec_timer[2] ;	/* the frames before each side's life comes back, on the Dreamcast */
static Sint8 vital_rec_flag[2] ;	/* and set while it does */
Sint16 catch_rl, catch_x, catch_em_x ;	/* a throw's way, and the two places, kept for an escape */
Sint8 pl_action_flag[2] ;	/* set as each side attacks or throws */
Sint8 gp_penalty[2], gp_hp_max[2], gp_hp_min[2] ;	/* the groove's penalty and life limits */
static Sint16 gp_penalty_timer[2], gp_hp_max_timer[2], gp_hp_min_timer[2], gp_jmark_timer[2] ;	/* the groove's timers: the round's time as it starts, read by nothing */
Sint8 gp_guard_timer[2] ;	/* the frames each side has held back, up to 40 */
extern const Sint8 *pl_guard_rec_tbl[] ;	/* each character's guard levels */
extern void ( *pl_sp_clr_jmp[] )( PLAYER_WORK *w ) ;	/* each character's commands cleared */

static void player_move_main( void ) ;
static void pl_lever_set( PLAYER_WORK *w ) ;
static void chr_dir_sub( PLAYER_WORK *w, PLAYER_WORK *em ) ;
static void player_move( PLAYER_WORK *w ) ;
static void pl_init( PLAYER_WORK *w ) ;
static void pl_move( PLAYER_WORK *w ) ;
static void vit_rcv_sub( PLAYER_WORK *w ) ;
#if defined( HOST_PORT ) && defined( TARGET_DC )
extern void host_log( const char *, ... ) ;
int tag_jumping_in( PLAYER_WORK *w ) ;
static void tag_check( PLAYER_WORK *w ) ;
static void tag_to( PLAYER_WORK *w, int j, int fallen ) ;
extern int tag_ko_recovery( void ) ;	/* s_play.c */
extern void hibiki_mp_off( PLAYER_WORK *w ) ;	/* pl_char.c */
extern void surv_team_fight_end( PLAYER_WORK *w, int match_won ) ;	/* dc/surv.c, these three */
extern int surv_member_hp( int slot ) ;
extern void surv_member_fell( PLAYER_WORK *w ) ;
static void tag_vital( PLAYER_WORK *w ) ;
#endif

/****************************************************************/
/*			The two fighters' frame: their facing, their		*/
/*			switches, their moves and which is drawn in front	*/
/****************************************************************/
void move_player_work( void )
{
	chr_dir_sub( &player_work[0], &player_work[1] ) ;
	chr_dir_sub( &player_work[1], &player_work[0] ) ;
	player_work[0].jump_flag_old = player_work[0].jump_flag ;
	player_work[1].jump_flag_old = player_work[1].jump_flag ;
	player_work[1].reversal_flag = player_work[0].reversal_flag = 0 ;
	if( Sys->slow_busy_flag == 0 ){
		pl_lever_set( &player_work[0] ) ;
		pl_lever_set( &player_work[1] ) ;
#if defined( HOST_PORT ) && defined( TARGET_DC )
		tag_check( &player_work[0] ) ;
		tag_check( &player_work[1] ) ;
#endif
		player_move_main() ;
	}
	if( player_work[0].yusen_flag != 0 || player_work[1].yusen_flag != 0 ){
		player_work[0].pl_chr_prio = 0 ;
		player_work[1].pl_chr_prio = 0 ;
		if( player_work[0].yusen_flag != 0 ){
			if( player_work[0].yusen_flag < 0 ){
				if( player_work[1].yusen_flag < 0 ) player_work[1].pl_chr_prio += 8 ;
				else player_work[0].pl_chr_prio += 8 ;
			}
			else player_work[1].pl_chr_prio += 8 ;
		} else if( player_work[1].yusen_flag < 0 ) player_work[1].pl_chr_prio += 8 ;
		else player_work[0].pl_chr_prio += 8 ;
		if( player_work[0].pl_chr_prio < player_work[1].pl_chr_prio ){
			player_work[0].obj_prio = 3 ;
			player_work[1].obj_prio = 4 ;
		} else {
			player_work[0].obj_prio = 4 ;
			player_work[1].obj_prio = 3 ;
		}
	} else {
		pl_yusen_set( &player_work[0] ) ;
		pl_yusen_set( &player_work[1] ) ;
		if( player_work[0].catch_flag == 0 && player_work[1].catch_flag == 0 ){
			if( player_work[0].pl_chr_prio < player_work[1].pl_chr_prio ){
				player_work[0].obj_prio = 3 ;
				player_work[1].obj_prio = 4 ;
			} else {
				player_work[0].obj_prio = 4 ;
				player_work[1].obj_prio = 3 ;
			}
		} else {
			if( player_work[0].catch_flag == 1 ){
				if( player_work[1].pl_catch_prio == 0 ){
					player_work[0].obj_prio = 4 ;
					player_work[1].obj_prio = 3 ;
				} else {
					player_work[0].obj_prio = 3 ;
					player_work[1].obj_prio = 4 ;
				}
			} else if( player_work[0].pl_catch_prio == 0 ){
				player_work[1].obj_prio = 4 ;
				player_work[0].obj_prio = 3 ;
			} else {
				player_work[1].obj_prio = 3 ;
				player_work[0].obj_prio = 4 ;
			}
		}
	}
}

/*==============================================================*/
/*	The two fighters moved: the one whose catch_flag is above 0	*/
/*	first, else in an order at random; one below 0 moves twice	*/
/*==============================================================*/
static void player_move_main( void )
{
	if( player_work[0].catch_flag != 0 || player_work[1].catch_flag != 0 ){
		if( player_work[0].catch_flag > 0 ){
			player_move( &player_work[0] ) ;
			player_move( &player_work[1] ) ;
		} else {
			player_move( &player_work[1] ) ;
			player_move( &player_work[0] ) ;
		}
	} else if( !( Rnd() & 1 ) ){
		player_move( &player_work[0] ) ;
		player_move( &player_work[1] ) ;
		if( player_work[0].catch_flag < 0 ) player_move( &player_work[0] ) ;
	} else {
		player_move( &player_work[1] ) ;
		player_move( &player_work[0] ) ;
		if( player_work[1].catch_flag < 0 ) player_move( &player_work[1] ) ;
	}
}

/*==============================================================*/
/*	The stick and buttons read for this frame: as they are,		*/
/*	back and forward by the facing, and by pl_chr_dir			*/
/*==============================================================*/
static void pl_lever_set( PLAYER_WORK *w )
{
	Uint16 sw ;

	if( !w->pl_enemy_flag ){
		w->pl_io_buff.old = w->pl_io_buff.new ;
		w->pl_io_buff.on1 = w->pl_io_buff.on ;
		w->pl_io_buff.new = w->sw_buff->new ;
		w->pl_io_buff.on = ~w->pl_io_buff.old & w->pl_io_buff.new ;
		w->pl_io_buff.off = ~w->pl_io_buff.new & w->pl_io_buff.old ;
		w->pl_io_buff.trg = w->pl_io_buff.new ^ w->pl_io_buff.old ;
		w->pl_sw_buff.old = w->pl_sw_buff.new ;
		w->pl_sw_buff.on1 = w->pl_sw_buff.on ;
		w->pl_sw_buff.new = w->pl_io_buff.new ;
		w->pl_sw_buff.on = w->pl_io_buff.on ;
		w->pl_sw_buff.off = w->pl_io_buff.off ;
		if( w->chr_dir ){
			if( ( sw = w->pl_sw_buff.new & KEY_LR ) && sw != KEY_LR ) w->pl_sw_buff.new ^= KEY_LR ;
			if( ( sw = w->pl_sw_buff.on & KEY_LR ) && sw != KEY_LR ) w->pl_sw_buff.on ^= KEY_LR ;
			if( ( sw = w->pl_sw_buff.off & KEY_LR ) && sw != KEY_LR ) w->pl_sw_buff.off ^= KEY_LR ;
		}
		w->pl_sw_buff.trg = w->pl_sw_buff.new ^ w->pl_sw_buff.old ;
		w->atck_lever = w->pl_sw_buff.new ;
		w->pl_sp_buff.old = w->pl_sp_buff.new ;
		w->pl_sp_buff.on1 = w->pl_sp_buff.on ;
		w->pl_sp_buff.new = w->pl_io_buff.new ;
		w->pl_sp_buff.on = w->pl_io_buff.on ;
		w->pl_sp_buff.off = w->pl_io_buff.off ;
		if( w->pl_chr_dir ){
			if( ( sw = w->pl_sp_buff.new & KEY_LR ) && sw != KEY_LR ) w->pl_sp_buff.new ^= KEY_LR ;
			if( ( sw = w->pl_sp_buff.on & KEY_LR ) && sw != KEY_LR ) w->pl_sp_buff.on ^= KEY_LR ;
			if( ( sw = w->pl_sp_buff.off & KEY_LR ) && sw != KEY_LR ) w->pl_sp_buff.off ^= KEY_LR ;
		}
		w->pl_sp_buff.trg = w->pl_sp_buff.new ^ w->pl_sp_buff.old ;
		if( pl_win_ck( w ) != 1 ) return ;
		w->atck_lever = 0 ;
		if( w->routine_1 == 4 && w->routine_1 == 6 ) return ;	/* never both: the switches are always cleared */
	}
	memset( &w->pl_sw_buff, 0, sizeof( PL_SW ) * 3 ) ;
}

/*==============================================================*/
/*	pl_chr_dir: 1 when em is on w's left, kept while they are		*/
/*	within 8 of each other										*/
/*==============================================================*/
static void chr_dir_sub( PLAYER_WORK *w, PLAYER_WORK *em )
{
	Sint16 dx ;
	Uint8 rl ;

	dx = w->xyz.x.w.h - em->xyz.x.w.h ;
	if( dx < 0 ){
		rl = 1 ;
		dx = -dx ;
	} else {
		rl = 0 ;
	}
	dx += 8 ;
	if( dx > 16 ) w->pl_chr_dir = rl ;
}

/*==============================================================*/
/*	A fighter's move for the frame: its start the first time	*/
/*==============================================================*/
static void player_move( PLAYER_WORK *w )
{
	if( w->routine_0 == 0 ){
		pl_init( w ) ;
		w->in_screen = 1 ;
		w->chr_dir = w->pl_id ^ 1 ;
	} else {
		pl_move( w ) ;
	}
}

/*==============================================================*/
/*	A fighter's start: on the floor at its side's place, with	*/
/*	its vitality, standing										*/
/*==============================================================*/
static void pl_init( PLAYER_WORK *w )
{
	land_pos_set( w ) ;
	pl_to_clr( w ) ;
	w->be_flag = 1 ;
	w->routine_0 ++ ;
	w->routine_1 = 7 ;
	w->routine_2 = 0 ;
	w->routine_3 = 0 ;
	pl_type_set( w ) ;
	oni_tbl_set() ;
#ifdef CVS2_REV2
	w->xyz = pl_init_pos_tbl[w->pl_id] ;
#else
	w->xyz.x.l = pl_init_pos_tbl[w->pl_id].x.l ;
	w->xyz.y.l = pl_init_pos_tbl[w->pl_id].y.l ;
	w->xyz.z.l = pl_init_pos_tbl[w->pl_id].z.l ;
#endif
	w->land_pos = w->xyz.y.w.h ;
	pl_action_flag[w->pl_id] = 0 ;
	gp_guard_timer[w->pl_id] = 0 ;
	gp_penalty[w->pl_id] = 0 ;
	gp_hp_max[w->pl_id] = 0 ;
	gp_hp_min[w->pl_id] = 0 ;
	gp_jmark_timer[w->pl_id] = Sys->round_timer0 ;
	gp_penalty_timer[w->pl_id] = Sys->round_timer0 ;
	gp_hp_max_timer[w->pl_id] = Sys->round_timer0 ;
	gp_hp_min_timer[w->pl_id] = Sys->round_timer0 ;
	w->pl_piyo_flag = 0 ;
	w->dm_dm_cnt = 0 ;
	w->win_flag = 0 ;
	if( Sys->win_player == w->pl_id ){
		w->damage_new = w->keep_damage_new ;
		w->damage_old = w->keep_damage_new ;
	} else {
		w->damage_new = w->damage_max ;
		w->damage_old = w->damage_max ;
	}
#ifdef CVS2_REV2
	if( Sys->battle_type == BATTLE_SINGLE ){
		w->damage_new = w->damage_max ;
		w->damage_old = w->damage_max ;
	}
#ifdef TARGET_DC
	if( surv_team && !w->pl_enemy_flag ){	/* the ratio run: each member's own vitality, what is left */
		w->damage_new = w->damage_old = w->damage_max * surv_hp[w->team_order[w->team_no]] / 1000 ;
	}
	else if( Sys->cs_mode_flag == HOME_SURVIVAL && !surv_team ){	/* survival */
		if( w->pl_demo_bit & 16 ){
			w->damage_new = w->keep_damage_new ;
			w->damage_old = w->keep_damage_new ;
		} else {
			w->damage_new = w->damage_max ;
			w->damage_old = w->damage_max ;
		}
	}
	if( Sys->cs_mode_flag == HOME_VERSUS || Sys->cs_mode_flag == HOME_REPLAY ){	/* versus and replays: the vitality by the handicap */
		if( Sys->win_player != w->pl_id || Sys->round_mode ){
			w->damage_old = w->damage_new = w->damage_max / 8 * Sys->handicap[w->pl_id] ;
			w->vs_damage_max = w->damage_new ;
		}
	}
#endif
#else
	if( Sys->round_mode ){
		w->damage_new = w->damage_max ;
		w->damage_old = w->damage_max ;
	}
#endif
#if defined( HOST_PORT ) && defined( TARGET_DC )
	tag_vital( w ) ;
#endif
#ifdef HOST_PORT
	if( host_dmg > 20 && !host_tag ) w->damage_new = w->damage_old = w->damage_max ;	/* 1 HIT and 2 HIT, not tag: the one moving on starts each round whole, not with what it had left */
#endif
#ifdef HOST_PORT
	host_red_cap[w->pl_id] = w->damage_new ;	/* red health: nothing to come back as a fighter starts */
#endif
	pl_char_set( w, 0, 0 ) ;
	if( Sys->appear_skip ) pl_to_normal( w ) ;
}

#if defined( HOST_PORT ) && defined( TARGET_DC )
/* ---- tag ---- */
extern void pl_data_load( PLAYER_WORK *pl ) ;	/* game_file.c */
extern void pl_sound_load( void ) ;				/* sound.c */
extern void edit_player_set( PLAYER_WORK *w ) ;

static Sint16 tag_hp[2][3] ;	/* a member's vitality as it left, thousandths, plus one; 0 it has not */
static Sint16 tag_red[2][3] ;	/* and its red health's ceiling as it left, the same way */
static Sint16 tag_wait[2][3] ;	/* the frames before a benched member's red health starts to come back */
static Sint16 tag_beat[2][3] ;	/* and the frames since it last gained */
static Sint8 tag_now ;		/* set while a tag starts the incoming fighter */
static Sint32 tag_point[2] ;	/* frames the fighter has been in, for the computer's tags */
Uint8 tag_cue[2] ;				/* the computer has just picked an attack script (cpu.c): it may tag instead */
static Uint8 tag_entry[2] ;	/* frames since the incoming fighter jumped in, 0 when none has */

#define TAG_KICK	8	/* the entry's attack: a jumping heavy kick, this many frames in */
static Uint8 tag_air[2] ;		/* the incoming fighter has not landed yet */
static Uint8 tag_ko[2] ;		/* frames a fallen member has lain */
#define TAG_BEHIND	150	/* how far behind the leaving fighter's place it starts */
#define TAG_HIGH	90	/* and how far above the floor */

/* the ghost is an effect's work, smaller than a fighter's: every field it is given must be inside it */
_Static_assert( __builtin_offsetof( PLAYER_WORK, master_add ) + sizeof( ((PLAYER_WORK *)0)->master_add ) <= WORK_SIZE, "master_add is past an effect's slot" ) ;
_Static_assert( __builtin_offsetof( PLAYER_WORK, table_bin ) + sizeof( ((PLAYER_WORK *)0)->table_bin ) <= WORK_SIZE, "table_bin is past an effect's slot" ) ;
_Static_assert( __builtin_offsetof( PLAYER_WORK, pl_type ) + sizeof( ((PLAYER_WORK *)0)->pl_type ) <= WORK_SIZE, "pl_type is past an effect's slot" ) ;
_Static_assert( __builtin_offsetof( PLAYER_WORK, pl_no ) + sizeof( ((PLAYER_WORK *)0)->pl_no ) <= WORK_SIZE, "pl_no is past an effect's slot" ) ;
_Static_assert( __builtin_offsetof( PLAYER_WORK, obj_color ) + sizeof( ((PLAYER_WORK *)0)->obj_color ) <= WORK_SIZE, "obj_color is past an effect's slot" ) ;
_Static_assert( __builtin_offsetof( PLAYER_WORK, obj_prio ) + sizeof( ((PLAYER_WORK *)0)->obj_prio ) <= WORK_SIZE, "obj_prio is past an effect's slot" ) ;
_Static_assert( __builtin_offsetof( PLAYER_WORK, prio_level ) + sizeof( ((PLAYER_WORK *)0)->prio_level ) <= WORK_SIZE, "prio_level is past an effect's slot" ) ;
_Static_assert( __builtin_offsetof( PLAYER_WORK, draw_type ) + sizeof( ((PLAYER_WORK *)0)->draw_type ) <= WORK_SIZE, "draw_type is past an effect's slot" ) ;
_Static_assert( __builtin_offsetof( PLAYER_WORK, col ) + sizeof( ((PLAYER_WORK *)0)->col ) <= WORK_SIZE, "col is past an effect's slot" ) ;
_Static_assert( __builtin_offsetof( PLAYER_WORK, scale ) + sizeof( ((PLAYER_WORK *)0)->scale ) <= WORK_SIZE, "scale is past an effect's slot" ) ;
_Static_assert( __builtin_offsetof( PLAYER_WORK, src_mode ) + sizeof( ((PLAYER_WORK *)0)->src_mode ) <= WORK_SIZE, "src_mode is past an effect's slot" ) ;
_Static_assert( __builtin_offsetof( PLAYER_WORK, dst_mode ) + sizeof( ((PLAYER_WORK *)0)->dst_mode ) <= WORK_SIZE, "dst_mode is past an effect's slot" ) ;
_Static_assert( __builtin_offsetof( PLAYER_WORK, xyz ) + sizeof( ((PLAYER_WORK *)0)->xyz ) <= WORK_SIZE, "xyz is past an effect's slot" ) ;
_Static_assert( __builtin_offsetof( PLAYER_WORK, chr_dir ) + sizeof( ((PLAYER_WORK *)0)->chr_dir ) <= WORK_SIZE, "chr_dir is past an effect's slot" ) ;
_Static_assert( __builtin_offsetof( PLAYER_WORK, rate_x ) + sizeof( ((PLAYER_WORK *)0)->rate_x ) <= WORK_SIZE, "rate_x is past an effect's slot" ) ;
_Static_assert( __builtin_offsetof( PLAYER_WORK, rate_y ) + sizeof( ((PLAYER_WORK *)0)->rate_y ) <= WORK_SIZE, "rate_y is past an effect's slot" ) ;
_Static_assert( __builtin_offsetof( PLAYER_WORK, rate_gx ) + sizeof( ((PLAYER_WORK *)0)->rate_gx ) <= WORK_SIZE, "rate_gx is past an effect's slot" ) ;
_Static_assert( __builtin_offsetof( PLAYER_WORK, rate_gy ) + sizeof( ((PLAYER_WORK *)0)->rate_gy ) <= WORK_SIZE, "rate_gy is past an effect's slot" ) ;
_Static_assert( __builtin_offsetof( PLAYER_WORK, code_ptr ) + sizeof( ((PLAYER_WORK *)0)->code_ptr ) <= WORK_SIZE, "code_ptr is past an effect's slot" ) ;
_Static_assert( __builtin_offsetof( PLAYER_WORK, cg_ctr ) + sizeof( ((PLAYER_WORK *)0)->cg_ctr ) <= WORK_SIZE, "cg_ctr is past an effect's slot" ) ;
_Static_assert( __builtin_offsetof( PLAYER_WORK, cg_end_flag ) + sizeof( ((PLAYER_WORK *)0)->cg_end_flag ) <= WORK_SIZE, "cg_end_flag is past an effect's slot" ) ;
_Static_assert( __builtin_offsetof( PLAYER_WORK, spr_no ) + sizeof( ((PLAYER_WORK *)0)->spr_no ) <= WORK_SIZE, "spr_no is past an effect's slot" ) ;
_Static_assert( __builtin_offsetof( PLAYER_WORK, jmp_addr ) + sizeof( ((PLAYER_WORK *)0)->jmp_addr ) <= WORK_SIZE, "jmp_addr is past an effect's slot" ) ;
_Static_assert( __builtin_offsetof( PLAYER_WORK, be_flag ) + sizeof( ((PLAYER_WORK *)0)->be_flag ) <= WORK_SIZE, "be_flag is past an effect's slot" ) ;
_Static_assert( __builtin_offsetof( PLAYER_WORK, in_screen ) + sizeof( ((PLAYER_WORK *)0)->in_screen ) <= WORK_SIZE, "in_screen is past an effect's slot" ) ;
_Static_assert( __builtin_offsetof( PLAYER_WORK, routine_1 ) + sizeof( ((PLAYER_WORK *)0)->routine_1 ) <= WORK_SIZE, "routine_1 is past an effect's slot" ) ;

static PLAYER_WORK tag_left[2][3] ;	/* each member as it last left, for its shots still flying */

/* a shot goes away once its thrower's character changes, so those still flying are given the thrower as it left:
   they fly on, and hit with its data */
static void tag_keep_shots( PLAYER_WORK *w, int m )
{
	PLAYER_WORK *ew, *nx ;
	int i ;

	tag_left[w->pl_id][m] = *w ;
	for( i = 0 ; i < SHOT_LIST_MAX ; i ++ )
		for( ew = Hitck_chain_top[i] ; ew ; ew = nx ){
			nx = ew->work_next ;
			if( ew->master_add != w ) continue ;
			if( w->pl_type == 39 && ew == w->pl_shl_adrs ){	/* Chang's companion Choi (kept out from his start, hit like a fighter) is no shot: it goes with him, tagged out or fallen */
				Push_hitck( ew ) ;
				continue ;
			}
			ew->master_add = &tag_left[w->pl_id][m] ;
		}
}

/* one picture of an animation, shown */
static void tag_frame( PLAYER_WORK *ew )
{
	ew->cg_ctr = ew->code_ptr->head.b.chr_cnt ;
	ew->cg_end_flag = ew->code_ptr->head.b.seq_type ;
	ew->spr_no = ew->code_ptr->pno ;
}

/* the leaving fighter, drawn on its way out: a back jump off the screen. Its own bank is still loaded */
static void tag_exit_move( PLAYER_WORK *ew )
{
	if( ++ ew->routine_1 > 45 ){
		Push_work( ew ) ;
		return ;
	}
	pl_rate_add( ew ) ;
	if( ( ew->code_ptr->head.b.seq_type & FRAME_END ) != FRAME_END && -- ew->cg_ctr == 0 ){
		ew->code_ptr ++ ;
		if( ew->cg_end_flag & FRAME_LOOP ) ew->code_ptr = ( FRAME_DATA * )( ew->table_bin->bin_tbl + ew->code_ptr->head.loop_ofs ) ;
		tag_frame( ew ) ;
	}
}

static void tag_exit_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;
	Sint32 *top ;

	if( !( ew = Pull_work( NULL, 0, 0 ) ) ) return ;
	ew->be_flag = 1 ;
	ew->in_screen = 1 ;
	ew->jmp_addr = tag_exit_move ;
	ew->master_add = w ;
	ew->table_bin = w->table_bin ;
	ew->pl_type = w->pl_type ;
	ew->pl_no = w->pl_id ;
	ew->obj_color = w->obj_color ;
	ew->obj_prio = w->obj_prio ;
	ew->prio_level = w->prio_level ;
	ew->draw_type = w->draw_type ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	ew->src_mode = 4 ;	/* see through where the picture is empty */
	ew->dst_mode = 5 ;
	ew->xyz = w->xyz ;
	ew->chr_dir = w->chr_dir ;
	ew->rate_x = -0x60000 ;	/* backwards */
	ew->rate_y = 0x90000 ;
	ew->rate_gy = -0x5000 ;
	rate_x_dir( ew ) ;
	/* its own back jump (animation 20 of table 0); the effects' routines want fields a fighter's frames do not use */
	top = ( Sint32 * )( w->char_tbl[0] + w->table_bin->bin_tbl ) ;
	ew->code_ptr = ( FRAME_DATA * )( top[20] + w->table_bin->bin_tbl ) ;
	tag_frame( ew ) ;
}

/* the incoming fighter in the air behind the place, on its way in */
static void tag_enter( PLAYER_WORK *w )
{
	w->xyz.x.w.h += w->chr_dir ? -TAG_BEHIND : TAG_BEHIND ;
	w->xyz.y.w.h += TAG_HIGH ;
	w->routine_0 = 1 ;
	w->routine_1 = 0 ;
	w->routine_2 = 3 ;
	w->routine_3 = 1 ;
	w->pl_stand_flag = 0 ;
	w->jump_flag = 1 ;
	w->sjump_flag = w->small_jump_flag = 0 ;
	w->dir = 1 ;
	w->rate_x = 0x50000 ;	/* forwards */
	w->rate_y = 0x20000 ;
	w->rate_gx = 0 ;
	w->rate_gy = -0x5000 ;
	rate_x_dir( w ) ;
	pl_char_set( w, 0, 19 ) ;
	pl_jump_sd( w ) ;
	tag_entry[w->pl_id] = 1 ;
	tag_air[w->pl_id] = 1 ;
}

/* whether w is still on its way in. The computer's scripts wait for it to land (cpu.c): one starting stands the fighter,
   and in the air that left it standing there, its jump dropped */
int tag_jumping_in( PLAYER_WORK *w )
{
	if( !w->jump_flag ) tag_air[w->pl_id] = 0 ;
	return host_tag && ( tag_air[w->pl_id] || w->damage_new < 0 ) ;	/* or down, waiting for the next */
}

/* red health, each frame: the ceiling never under the vitality, and in a tag match the waiting members heal. As MvC2's
   does: a member out of play gets, after 300 frames, a 144th of its bar every 50 until it is back to its ceiling; coming
   in forfeits what is left */
/* the side's fighter is the team's last: no member waits to come in */
static int red_last( PLAYER_WORK *w, int side )
{
	int j, m ;

	if( host_tag && Sys->battle_type != BATTLE_SINGLE ){
		for( j = 0 ; j < w->team_cnt && j < 3 ; j ++ ){
			if( j == w->team_no ) continue ;
			m = w->team_order[j] ;
			if( m < 0 || m > 2 ) continue ;
			if( tag_hp[side][m] == 0 || tag_hp[side][m] > 1 ) return 0 ;	/* never left, or left with some vitality */
		}
		return 1 ;
	}
	return w->team_no + 1 >= w->team_cnt ;
}

void red_move( void )
{
	int side, j, m ;

	if( !host_red || Sys->cs_mode_flag == HOME_TRAINING ) return ;
	for( side = 0 ; side < 2 ; side ++ ){
		PLAYER_WORK *w = &player_work[side] ;

		if( w->damage_new > host_red_cap[side] ) host_red_cap[side] = w->damage_new ;
		if( w->damage_new <= 0 && host_red_cap[side] > 0 && red_last( w, side ) ) host_red_cap[side] = 0 ;	/* the last of a team defeated: no red health left on its bar */
		if( !host_tag || Sys->battle_type == BATTLE_SINGLE ) continue ;
		for( j = w->team_no + 1 ; j < w->team_cnt && j < 3 ; j ++ ){
			m = w->team_order[j] ;
			if( m < 0 || m > 2 || tag_hp[side][m] <= 1 || tag_hp[side][m] >= tag_red[side][m] ) continue ;
			if( tag_wait[side][m] > 0 ){
				tag_wait[side][m] -- ;
				continue ;
			}
			if( ++ tag_beat[side][m] < 50 ) continue ;
			tag_beat[side][m] = 0 ;
			tag_hp[side][m] += 7 ;	/* a 144th of the bar, in thousandths */
			if( tag_hp[side][m] > tag_red[side][m] ) tag_hp[side][m] = tag_red[side][m] ;
			{	/* and its picture in the top bar */
				extern void tag_faces_send( PLAYER_WORK *pl ) ;	/* tex_load.c */

				tag_faces_send( w ) ;
			}
		}
	}
}

/* red health, not tag: what the fighter would heal back to the ceiling as a round is won, ahead of the round's bonus */
int red_gap( PLAYER_WORK *w )
{
	int gap ;

	if( !host_red || host_tag || Sys->cs_mode_flag == HOME_TRAINING || w->damage_new <= 0 ) return 0 ;
	gap = host_red_cap[w->pl_id] - w->damage_new ;
	return gap > 0 ? gap : 0 ;
}

/* a tagged-out member's vitality in thousandths, -1 if it never left */
int tag_left_vital( int side, int member )
{
	return host_tag ? tag_hp[side][member] - 1 : -1 ;
}

/* and its red health's ceiling, -1 if it has none */
int tag_left_red( int side, int member )
{
	return host_tag && host_red && tag_red[side][member] ? tag_red[side][member] - 1 : -1 ;
}

/* a member who was tagged out comes back with what it left with; a new match forgets */
static void tag_vital( PLAYER_WORK *w )
{
	int side = w->pl_id, m = w->team_order[w->team_no] ;

	if( !tag_now ) tag_point[side] = tag_cue[side] = tag_air[side] = tag_ko[side] = 0 ;
	if( !host_tag || m < 0 || m > 2 ) return ;
	if( !tag_now && !Sys->round && !w->team_no ){
		tag_hp[side][0] = tag_hp[side][1] = tag_hp[side][2] = 0 ;
		tag_red[side][0] = tag_red[side][1] = tag_red[side][2] = 0 ;
	}
	if( Sys->cs_mode_flag == HOME_TRAINING ) return ;	/* training fills everyone up */
	if( Sys->win_player != side && tag_hp[side][m] ) w->damage_new = w->damage_old = w->damage_max * ( tag_hp[side][m] - 1 ) / 1000 ;
}

/* the member at team place j takes over where this one stands; the two trade places in the order, so the one
   leaving waits among those still to fight */
static void tag_to( PLAYER_WORK *w, int j, int fallen )
{
	int side = w->pl_id, out = w->team_order[w->team_no], in = w->team_order[j] ;
	__typeof__( w->xyz ) at = w->xyz ;
	int face = w->chr_dir, gauge = w->sp_gauge, vital ;
	Uint8 level = w->pl_nando, rank = w->em_level ;	/* the computer's, which the clearing below would lose */
	int floor_was ;

	if( out < 0 || out > 2 || in < 0 || in > 2 ) return ;
	floor_was = w->land_pos ;
	if( !fallen ) tag_exit_set( w ) ;	/* a fallen one is just gone */
	tag_keep_shots( w, out ) ;
	tag_hp[side][out] = fallen ? 0 : w->damage_new * 1000 / w->damage_max + 1 ;
	tag_red[side][out] = fallen || !host_red ? 0 : host_red_cap[side] * 1000 / w->damage_max + 1 ;	/* red health: it heals while it waits, after a while */
	tag_wait[side][out] = 300 ;
	tag_beat[side][out] = 0 ;
	vital = tag_hp[side][in] ;
	if( fallen ) w->team_no = j ;	/* the order as it was: those before the one fighting are out */
	else {
		w->team_order[w->team_no] = in ;
		w->team_order[j] = out ;
	}
	w->load_dm_rate = w->team_ratio[in] ;
	w->load_pl_type = w->team_pl_type[in] ;
	w->load_color = w->team_color[in] ;
	Player_work_init( side ) ;
	w->pl_nando = level ;
	w->em_level = rank ;
	tag_point[side] = 0 ;
	w->keep_sp_gauge = gauge ;
	pl_data_load( w ) ;
	pl_sound_load() ;
	edit_player_set( w ) ;
	tag_now = 1 ;
	pl_init( w ) ;
	tag_now = 0 ;
	/* as it left, or full; a survival team's one not yet out this match keeps what pl_init gave it, the last match's */
	if( vital ) w->damage_new = w->damage_old = w->damage_max * ( vital - 1 ) / 1000 ;
	else if( !( surv_team && !w->pl_enemy_flag ) ) w->damage_new = w->damage_old = w->damage_max ;
	host_red_cap[side] = w->damage_new ;	/* red health: what it had not healed back is gone as it comes in */
	host_log( "tag: side %d, member %d for %d, character %d, at y %d, floor %d (was %d), stage %d", side, in, out, w->pl_type,
		( int )at.y.w.h, ( int )w->land_pos, floor_was, stage_type ) ;
	w->xyz = at ;
	/* facing the opponent: the way the leaving one faced may be away from it (hit from behind, the opponent crossed over),
	   and the way in is from behind the new facing */
	face = w->vs_player->xyz.x.w.h > at.x.w.h ? 1 : w->vs_player->xyz.x.w.h < at.x.w.h ? 0 : face ;
	w->chr_dir = w->pl_chr_dir = face ;
	w->in_screen = 1 ;
	pl_to_normal( w ) ;
	{	/* the gauge on screen: the incoming fighter's groove's */
		extern void gauge_rebuild( PLAYER_WORK *pl_w ) ;
		gauge_rebuild( w ) ;
	}
	{	/* and the top bar's pictures */
		extern void tag_faces_send( PLAYER_WORK *pl ) ;	/* tex_load.c */

		tag_faces_send( w ) ;
	}
	tag_enter( w ) ;
}

/* free to leave: standing or crouching on the floor */
static int tag_free( PLAYER_WORK *w )
{
	return w->routine_0 == 1 && w->routine_1 == 0 && !w->jump_flag && w->damage_new > 0 && !w->catch_flag && !w->vs_player->catch_flag
		&& !w->win_flag && !Sys->no_attend_flag && !Sys->game_demo_flag && !Sys->here_busy_flag && !Sys->time_over_flag ;
}

/* a member's vitality as it would come in, in thousandths */
static int tag_health( PLAYER_WORK *w, int j )
{
	int m = w->team_order[j] ;

	return m >= 0 && m < 3 && tag_hp[w->pl_id][m] ? tag_hp[w->pl_id][m] - 1 : 1000 ;
}

/* The computer's tags, after Marvel vs. Capcom 2's computer. There the tag is a step in its attack scripts, so
   here it is looked at as the computer picks an attack script, which comes at no set time: hurt and behind the
   opponent (its scripts' 8 in 32), long in, or else seldom, less so at the higher levels. None in the first
   four seconds. */
static void tag_computer( PLAYER_WORK *w )
{
	/* the chance, of 32 less one, that the partner with more vitality is the one: by the level */
	static const Uint8 healthier[32] = {
		16, 16, 16, 16, 18, 18, 20, 20, 20, 20, 22, 22, 22, 24, 24, 24,
		24, 24, 24, 24, 26, 26, 26, 26, 26, 26, 28, 28, 28, 30, 30, 30,
	} ;
	int side = w->pl_id, level = w->pl_nando > 31 ? 31 : w->pl_nando ;
	int mine, theirs, j, k, best, other, chance ;

	k = tag_cue[side] ;
	tag_cue[side] = 0 ;
	if( ++ tag_point[side] < 240 || !k || !tag_free( w ) ) return ;
	j = w->team_no + 1 ;
	if( j >= w->team_cnt ) return ;
	best = other = j ;
	k = j + 1 ;
	if( k < w->team_cnt ){
		if( tag_health( w, k ) > tag_health( w, j ) ) best = k ;
		else other = k ;
	}
	mine = w->damage_new * 1000 / w->damage_max ;
	theirs = w->vs_player->damage_new * 1000 / w->vs_player->damage_max ;
	chance = level >= 24 ? 3 : level >= 16 ? 2 : 1 ;
	if( tag_point[side] >= 20 * 60 ) chance = 4 ;
	if( mine <= 400 && theirs > mine && tag_health( w, best ) > mine ) chance = 8 ;
	if( ( int )( Rnd() & 31 ) >= chance ) return ;
	tag_to( w, ( int )( Rnd() & 31 ) > healthier[level] ? other : best, 0 ) ;
}

/* A tag team's member falling doesn't end the round: after a moment on the floor the next one comes in, and the one who
   won that gets back what a round's winner would. Returns 1 while that is so (s_play.c), 0 when the round is to end: nobody
   down, or a team with nobody left */
#define TAG_KO_WAIT	120

static void tag_ko_reward( PLAYER_WORK *w )
{
	int n = tag_ko_recovery() ;

	if( surv_team && !w->pl_enemy_flag ){	/* survival's: the whole team's, the waiting ones too */
		int i, hp ;

		w->recover_damage = n ;
		surv_team_fight_end( w, 1 ) ;
		w->recover_damage = 0 ;
		for( i = 0 ; i < 3 ; i ++ ){
			if( i != w->team_order[w->team_no] && tag_hp[w->pl_id][i] && ( hp = surv_member_hp( i ) ) >= 0 ) tag_hp[w->pl_id][i] = hp + 1 ;
		}
	}
	w->damage_new = w->damage_new + n > w->damage_max ? w->damage_max : w->damage_new + n ;
	w->damage_old = w->damage_new ;
}

static int tag_next_waits( PLAYER_WORK *w )
{
	return host_tag && Sys->battle_type != BATTLE_SINGLE && Sys->cs_mode_flag != HOME_TRAINING && w->team_no < w->team_cnt - 1 ;
}

int pl_has_next( PLAYER_WORK *em )
{
	return tag_next_waits( em ) ;
}

int pl_finishes( PLAYER_WORK *em )
{
	return em->damage_new < 0 && !tag_next_waits( em ) ;
}

int tag_ko_hold( void )
{
	int i, down = 0 ;

	if( !host_tag || Sys->battle_type == BATTLE_SINGLE || Sys->cs_mode_flag == HOME_TRAINING ) return 0 ;
	for( i = 0 ; i < 2 ; i ++ ){
		PLAYER_WORK *w = &player_work[i] ;

		if( w->damage_new >= 0 ) continue ;
		if( w->team_no >= w->team_cnt - 1 ) return 0 ;
		down |= 1 << i ;
	}
	for( i = 0 ; i < 2 ; i ++ ){
		PLAYER_WORK *w = &player_work[i] ;

		if( !( down & 1 << i ) ){
			tag_ko[i] = 0 ;
			continue ;
		}
		if( ++ tag_ko[i] < TAG_KO_WAIT ) continue ;
		/* the next one waits for the move that did it to end, so as not to knock its user out of it halfway (a
		   finishing move's blackout would stay); not for ever */
		{
			PLAYER_WORK *a = w->vs_player ;

			if( tag_ko[i] < 250 && ( Sys->akebono_timer <= -1 || ( a->routine_0 == 1 && a->routine_1 >= 2 && a->routine_1 != 4 ) ) ) continue ;
		}
		if( Sys->akebono_timer <= -1 ){	/* still dark: the stage back */
			host_log( "tag: side %d's blackout forced off, after %d frames", 1 - i, tag_ko[i] ) ;
			hibiki_mp_off( w ) ;
		}
		tag_ko[i] = 0 ;
		host_log( "tag: side %d, member %d of %d is down, the next comes in (vitality %d and %d)", i, w->team_no + 1, w->team_cnt,
			w->damage_new, w->vs_player->damage_new ) ;
		if( surv_team && !w->pl_enemy_flag ) surv_member_fell( w ) ;
		if( w->vs_player->damage_new >= 0 ) tag_ko_reward( w->vs_player ) ;
		tag_to( w, w->team_no + 1, 1 ) ;
	}
	/* a finishing move can go straight to its win pose, invincible, expecting the round to end (Akuma's raging demon):
	   with the next one in, back to the fight */
	for( i = 0 ; !down && i < 2 ; i ++ ){
		PLAYER_WORK *w = &player_work[i] ;

		if( w->win_flag || w->routine_0 != 1 || ( w->routine_1 != 4 && w->routine_1 != 5 ) ) continue ;
		host_log( "tag: side %d, character %d let out of a round-end pose, at y %d, floor %d, state %d %d", i, w->pl_type,
			( int )w->xyz.y.w.h, ( int )w->land_pos, w->routine_2, w->routine_3 ) ;
		if( ( int )w->xyz.y.w.h > ( int )w->land_pos ) pl_to_ochi( w ) ;	/* one finished in the air falls */
		else pl_to_normal( w ) ;
	}
	return down != 0 ;
}

/* what w's team has left, for the clock running out: each member still in, in thousandths, by its ratio where they differ */
int tag_team_left( PLAYER_WORK *w )
{
	int j, m, hp, sum = 0 ;

	for( j = w->team_no ; j < w->team_cnt && j < 3 ; j ++ ){
		m = w->team_order[j] ;
		if( m < 0 || m > 2 ) continue ;
		if( j == w->team_no ) hp = w->damage_new > 0 ? w->damage_new * 1000 / w->damage_max : 0 ;
		else if( tag_hp[w->pl_id][m] ) hp = tag_hp[w->pl_id][m] - 1 ;
		else if( surv_team && !w->pl_enemy_flag ) hp = surv_member_hp( m ) ;
		else hp = 1000 ;
		if( hp > 0 ) sum += hp * ( Sys->battle_type == BATTLE_RATIO ? w->team_ratio[m] + 1 : 1 ) ;
	}
	return sum ;
}

/* HP+MK swaps to the next member in the order, MP+HK to the one after, as they are pressed. The pair is taken from
   the buttons while it is held, so that no attack comes out with it */
static void tag_check( PLAYER_WORK *w )
{
	static const Uint32 pair[2] = { KEY_HP | KEY_MK, KEY_MP | KEY_HK } ;
	int k, j ;

	if( !host_tag || Sys->battle_type == BATTLE_SINGLE ) return ;
	{	/* standing, and not on the floor: said once each time it happens */
		static Uint8 above[2] ;
		int off = w->routine_0 == 1 && w->routine_1 == 0 && !w->jump_flag && !w->catch_flag && ( int )w->xyz.y.w.h != ( int )w->land_pos ;

		if( off && !above[w->pl_id] ) host_log( "tag: side %d, character %d stands at y %d, floor %d, state %d %d", w->pl_id, w->pl_type,
			( int )w->xyz.y.w.h, ( int )w->land_pos, w->routine_2, w->routine_3 ) ;
		above[w->pl_id] = off ;
	}
	{
		static Uint16 aloft[2] ;

		if( ( int )w->xyz.y.w.h <= ( int )w->land_pos + 16 ) aloft[w->pl_id] = 0 ;
		else if( ++ aloft[w->pl_id] % 90 == 0 ) host_log( "tag: side %d, character %d aloft %d frames: y %d, floor %d, state %d %d %d %d, jump %d, speed %d, fall %d, entry %d",
			w->pl_id, w->pl_type, aloft[w->pl_id], ( int )w->xyz.y.w.h, ( int )w->land_pos, w->routine_0, w->routine_1, w->routine_2, w->routine_3,
			w->jump_flag, ( int )w->rate_y, ( int )w->rate_gy, tag_entry[w->pl_id] ) ;
	}
	/* the jump-in stood up before it landed: the jump goes on, and the log says from what */
	if( tag_jumping_in( w ) && w->damage_new >= 0 && w->routine_0 == 1 && w->routine_1 == 0 && w->routine_2 <= 2 ){
		host_log( "tag: side %d, character %d's jump-in was cut short: y %d, floor %d, state %d %d, held %x", w->pl_id, w->pl_type,
			( int )w->xyz.y.w.h, ( int )w->land_pos, w->routine_2, w->routine_3, ( int )w->pl_sw_buff.on ) ;
		w->routine_2 = 3 ;
		w->routine_3 = 1 ;
		w->pl_stand_flag = 0 ;
		pl_char_set( w, 0, 19 ) ;
	}
	if( tag_entry[w->pl_id] ){
		if( !w->jump_flag ) tag_entry[w->pl_id] = 0 ;	/* down, or knocked out of it */
		else if( tag_entry[w->pl_id] ++ == TAG_KICK ){
			tag_entry[w->pl_id] = 0 ;
			w->pl_sw_buff.new |= KEY_HK ;
			w->pl_sw_buff.on |= KEY_HK ;
			w->pl_sw_buff.trg |= KEY_HK ;
			w->pl_sp_buff.new |= KEY_HK ;
			w->pl_sp_buff.on |= KEY_HK ;
			w->pl_sp_buff.trg |= KEY_HK ;
			w->atck_lever |= KEY_HK ;
		}
		return ;
	}
	if( w->pl_enemy_flag ){
		tag_computer( w ) ;
		return ;
	}
	for( k = 0 ; k < 2 ; k ++ ){
		int pressed = ( w->pl_sw_buff.on & pair[k] ) != 0 ;

		j = w->team_no + 1 + k ;
		if( j >= w->team_cnt || ( w->pl_sw_buff.new & pair[k] ) != pair[k] ) continue ;
		w->pl_sw_buff.new &= ~pair[k] ;
		w->pl_sw_buff.on &= ~pair[k] ;
		w->pl_sw_buff.trg &= ~pair[k] ;
		w->pl_sp_buff.new &= ~pair[k] ;
		w->pl_sp_buff.on &= ~pair[k] ;
		w->pl_sp_buff.trg &= ~pair[k] ;
		w->atck_lever &= ~pair[k] ;
		if( pressed && tag_free( w ) ){
			tag_to( w, j, 0 ) ;
			return ;
		}
	}
}
#endif

/*==============================================================*/
/*	The guard at its start: full, less in the grooves that		*/
/*	parry or Just Defend										*/
/*==============================================================*/
void gc_init( PLAYER_WORK *w )
{
	w->guard_rec_wait = 0 ;
	w->guard_max = 48 ;
	if( w->blocking_flag == 1 ) w->guard_max = w->guard_max * 80 / 100 ;
	if( w->just_defence_ok == 1 ) w->guard_max = w->guard_max * 90 / 100 ;
#ifdef HOST_PORT
	gr_side( w->pl_id ) ;
	if( w->pl_enemy_flag == 0 ) w->guard_max = gr_guard( w->guard_max ) ;	/* Groove Endless's guard cards */
	if( w->pl_enemy_flag == 0 ) gr_note_guard( w->team_no >= 0 && w->team_no < 3 ? w->team_order[w->team_no] : -1, w->guard_max ) ;
#endif
	w->guard_point = w->guard_max ;
	w->guard_rec_timer = 0 ;
}

/*==============================================================*/
/*	The guard's level shown, 31 while it is over half			*/
/*==============================================================*/
void gc_ctr_set( PLAYER_WORK *w )
{
	const Sint8 *tbl ;

	if( w->blocking_flag ) goto max ;
	if( !w->just_defence_ok && w->guard_point < w->guard_max / 2 ){
		tbl = pl_guard_rec_tbl[w->pl_type] ;
		w->guard_rec_timer = tbl[w->guard_point] ;
	} else {
	max :
		w->guard_rec_timer = 31 ;
	}
}

/*==============================================================*/
/*	Every command's work cleared, then the character's own		*/
/*==============================================================*/
void pl_com_all_clr( PLAYER_WORK *w )
{
	int i ;

	for( i = 0 ; i < 12 ; i ++ ) pl_com_clr( &w->sys_com_w[i] ) ;
	pl_sp_clr_jmp[w->pl_type]( w ) ;
}

/*==============================================================*/
/*	The special moves' command works cleared					*/
/*==============================================================*/
void pl_command_clr( PLAYER_WORK *w )
{
	int i ;

	for( i = 0 ; i < 24 ; i ++ ) pl_com_clr( &w->com_w[i] ) ;
}

/*==============================================================*/
void pl_com_clr( COM_WORK *cw )
{
	cw->pl_check_no = 0 ;
	cw->pl_check_ptr = 0 ;
	cw->pl_check_cnt = 0 ;
	cw->pl_check_dir = 0 ;
	cw->pl_check_timer = 0 ;
	cw->pl_sw_flag = 0 ;
	cw->pl_check_ok = 0 ;
}

/*==============================================================*/
/*	A fighter's move by its routine_1, and its KO's sound		*/
/*==============================================================*/
void pl_move_2( PLAYER_WORK *w )
{
	static void ( *pl_move_tbl[] )( PLAYER_WORK *w ) = {
		pl_move0, pl_move1, pl_move2, pl_move3, pl_move4, pl_move5, pl_move6, pl_move7,
	} ;
	PLAYER_WORK *em = w->vs_player ;
	PL2D_LOCAL *elw = PL2D_LW( em ) ;

	if( ( w->pl_special_req | em->pl_special_req ) == 0 ){
		if( w->pl_enemy_flag != 0 ){
			if( em_eye_ck( w ) == 1 ) em_eye_set( w ) ;
		} else {
			pl_special_ck( w ) ;
		}
		timer_dec_sub( w ) ;
		pl_move_tbl[w->routine_1]( w ) ;
	} else if( w->pl_special_req != 0 ){
		if( w->pl_enemy_flag != 0 ){
			if( em_eye_ck( w ) == 1 ) em_eye_set( w ) ;
		} else {
			pl_special_ck( w ) ;
		}
		timer_dec_sub( w ) ;
		pl_move_tbl[w->routine_1]( w ) ;
	}
	pl_r_check( w ) ;
	if( w->pl_dead_vc == 2 ){
		w->pl_dead_vc = 3 ;
		w->pl_dead_vc_time = 3 ;
		if( w->damage_new >= 0 || pl_finishes( w ) ) slow_time_set( w, 0 ) ;	/* KO slow motion: for a tag team, only its last */
	}
	if( w->pl_dead_vc == 3 && -- w->pl_dead_vc_time == 0 ){
		w->pl_dead_vc = 4 ;
		if( w->dam_type != 34 ){
			if( em->pl_type != PL_SHIN_GOUKI || !elw->ko_mute_flag ) CpSnd_pl_vo_Req( w, 0 ) ;
		} else CpSnd_pl_vo_Req( w, 23 ) ;
	}
	hit_type_clr( w ) ;
	pl_type_changer( w ) ;
	yoke_checker( w ) ;
}

/*==============================================================*/
/*	A fighter's move in the fight								*/
/*==============================================================*/
static void pl_move( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	target_dist( w ) ;
	if( ( ( w->pl_special_req == 0 ) | ( em->pl_special_req == 0 ) ) && w->routine_2 != 8 ) sp_gauge_sub( w ) ;
	vit_rcv_sub( w ) ;
#ifdef TARGET_DC
	switch( Sys->guard_gauge_mode[w->pl_id] ){
	case 0:
		if( w->guard_gauge_mode_old != Sys->guard_gauge_mode[w->pl_id] ){
			if( w->guard_gauge_mode_old == 1 ){
				gc_init( w ) ;
				break ;
			}
		}
		break ;
	case 2:
	case 3:
		break ;
	case 1:
		if( w->guard_point > 0 ) w->guard_point = 0 ;
		break ;
	}
	if( w->guard_gauge_mode_old != Sys->guard_gauge_mode[w->pl_id] ){
		gc_ctr_set( w ) ;
		w->guard_gauge_mode_old = Sys->guard_gauge_mode[w->pl_id] ;
	}
#endif
	pl_move_2( w ) ;
}

/*==============================================================*/
void vit_rcv_time_set( PLAYER_WORK *w )
{
#ifdef TARGET_DC
	if( Sys->life_type[w->pl_id] == 2 || Sys->life_type[w->pl_id] == 1 ){
		vital_rec_timer[w->master_id] = 60 ;
		vital_rec_flag[w->pl_id] = 0 ;
	}
#endif
}

/*==============================================================*/
static void vit_rcv_sub( PLAYER_WORK *w )
{
#ifdef TARGET_DC
	if( w->routine_1 != 0 ) return ;
	if( special_req_ck() == 1 ) return ;
	switch( Sys->life_type[w->pl_id] ){
	case 2:
		w->damage_new = w->damage_new ;	/* left out of the build */
		break ;
	default:
		break ;
	case 1:
		if( w->damage_new > w->pinch_vital ){
			w->damage_new = w->pinch_vital ;
			vital_rec_flag[w->pl_id] = 0 ;
		} else if( vital_rec_flag[w->pl_id] ){
			w->damage_new += 200 ;
			if( w->damage_new > w->pinch_vital ){
				w->damage_new = w->pinch_vital ;
				vital_rec_flag[w->pl_id] = 0 ;
			}
		}
		break ;
	case 0:
	case 3:
		return ;
	}
	if( vital_rec_flag[w->pl_id] ){
		if( Sys->cs_mode_flag == HOME_VERSUS || Sys->cs_mode_flag == HOME_REPLAY ){
			if( w->damage_new == w->vs_damage_max ){
				vital_rec_flag[w->pl_id] = 0 ;
			} else {
				w->damage_new += 200 ;
				if( w->damage_new > w->vs_damage_max ) w->damage_new = w->vs_damage_max ;
			}
		} else {
			if( w->damage_new == w->damage_max ){
				vital_rec_flag[w->pl_id] = 0 ;
			} else {
				w->damage_new += 200 ;
				if( w->damage_new > w->damage_max ) w->damage_new = w->damage_max ;
			}
		}
	} else if( vital_rec_timer[w->pl_id] ){
		if( -- vital_rec_timer[w->pl_id] == 0 ) vital_rec_flag[w->pl_id] = 1 ;
	} else {
		vital_rec_flag[w->pl_id] = 1 ;
	}
#else
	if( w->routine_1 == 0 ){
		if( special_req_ck() == 1 ){
			w->routine_1 ;	/* a statement that does nothing */
		}
	}
	return ;
#endif
}
