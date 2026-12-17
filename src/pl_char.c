/* The palette lines the game keeps and sends, the works' animation, the fighters hidden and shown,
   and the round's end. */
#include "player.h"
#include "ef_char.h"
#include "scr.h"
#include "font.h"
#include "finish.h"


void char_set3( PLAYER_WORK *w, FRAME_DATA *cg ) ;


/****************************************************************/
/*			The lines changed this frame sent to the palette	*/
/****************************************************************/
void col_send( void )
{
	COL_WORK *cw ;
	Uint16 *src, *dst, *top ;
	Uint32 n ;
	int i ;

	cw = ColorRam ;
	for( i = 0 ; i < COL_LINES ; i ++ ){
		if( cw->trans_flag ){
			cw->trans_flag = 0 ;
			src = cw->col ;
			dst = &ColorRam1[i * 16] ;
			top = dst ;
			n = 0 ;
			do {
				*dst ++ = *src ++ ;
			} while( ++ n < 16 ) ;
			pal_set( cw->pal_no, top, cw->cnt ) ;
		}
		cw ++ ;
	}
}

/****************************************************************/
/*			cnt lines of colours from col into ColorRam from	*/
/*			line no: each line's first colour clear, the rest	*/
/*			solid												*/
/****************************************************************/
void cpsprpltset( void *col, register int no, int cnt )
{
	COL_WORK *cw = &ColorRam[no] ;
	Uint16 *adrs = col ;
	Uint16 *dst ;
	int i ;
	Uint32 j ;

	for( i = 0 ; i < cnt ; i ++ ){
		cw->trans_flag = 1 ;
		dst = cw->col ;
		*dst ++ = 0 ;
		adrs ++ ;
		j = 1 ;
		do {
			*dst = *adrs ++ ;
			*dst |= 0x8000 ;
			dst ++ ;
		} while( ++ j < 16 ) ;
		cw ++ ;
	}
}

/****************************************************************/
/*			The same, the colours as they are					*/
/****************************************************************/
void netcpsprpltset( void *col, int no, int cnt )
{
	COL_WORK *cw = &ColorRam[no] ;
	Uint16 *adrs = col ;
	Uint16 *dst ;
	int i ;
	Uint32 j ;

	i = 0 ;
	while( i < cnt ){
		cw->trans_flag = 1 ;
		dst = cw->col ;
		j = 0 ;
		while( j < 16 ){
#ifdef CVS2_REV2
			if( *adrs & 0x8000 ) *dst = *adrs ;
			else *dst = 0 ;
			adrs ++ ;
			dst ++ ;
#else
			*dst ++ = *adrs ++ ;
#endif
			j ++ ;
		}
		cw ++ ;
		i ++ ;
	}
}

/****************************************************************/
/*			The animation moved on a frame, as pl_char_move		*/
/****************************************************************/
int char_move( PLAYER_WORK *w )
{
	if( ( w->code_ptr->head.b.seq_type & FRAME_END ) != FRAME_END ){
		if( -- w->cg_ctr == 0 ){
			w->code_ptr ++ ;
			if( w->cg_end_flag & FRAME_LOOP ){
				w->code_ptr = ( FRAME_DATA * )( w->table_bin->bin_tbl + w->code_ptr->head.loop_ofs ) ;
				char_set3( w, w->code_ptr ) ;
			} else if( ( w->code_ptr->head.b.seq_type & FRAME_END ) == FRAME_END ){
				char_set3( w, w->code_ptr ) ;
				w->cg_end_flag = -1 ;
			} else char_set3( w, w->code_ptr ) ;
		}
	} else w->cg_end_flag = -1 ;
	return w->cg_end_flag & 0x80 ;
}

/****************************************************************/
/*			An effect's animation moved on a frame: its			*/
/*			picture, body boxes and sound						*/
/****************************************************************/
int shell_char_move( PLAYER_WORK *w )
{
	if( ( w->code_ptr->head.b.seq_type & FRAME_END ) != FRAME_END ){
		if( -- w->cg_ctr == 0 ){
			w->code_ptr ++ ;
			if( w->cg_end_flag & FRAME_LOOP ){
				w->code_ptr = ( FRAME_DATA * )( w->table_bin->bin_tbl + w->code_ptr->head.loop_ofs ) ;
				w->cg_prm = w->code_ptr->head.b.chr_type0 ;
				w->cg_type = w->code_ptr->head.b.chr_type1 ;
				w->cg_ctr = w->code_ptr->head.b.chr_cnt ;
				w->cg_end_flag = w->code_ptr->head.b.seq_type ;
			} else if( ( w->code_ptr->head.b.seq_type & FRAME_END ) == FRAME_END ){
				w->cg_prm = w->code_ptr->head.b.chr_type0 ;
				w->cg_type = w->code_ptr->head.b.chr_type1 ;
				w->cg_ctr = w->code_ptr->head.b.chr_cnt ;
				w->cg_end_flag = -1 ;
				goto next ;		/* straight to the frame's data, past the last arm */
			} else {
				w->cg_prm = w->code_ptr->head.b.chr_type0 ;
				w->cg_type = w->code_ptr->head.b.chr_type1 ;
				w->cg_ctr = w->code_ptr->head.b.chr_cnt ;
				w->cg_end_flag = w->code_ptr->head.b.seq_type ;
			}
		next :
			w->spr_no = w->code_ptr->pno ;
			w->pat_tbl_ptr = &w->pat_tbl_top[w->code_ptr->hit_no] ;
			if( w->code_ptr->snd_req != -1 ) wk_chr_tbl_sd( w, w->code_ptr->snd_req ) ;
		}
	} else w->cg_end_flag = -1 ;
	return w->cg_end_flag & 0x80 ;
}

/****************************************************************/
/*			An effect's short animation moved on a frame		*/
/****************************************************************/
int ef_char_move( PLAYER_WORK *w )
{
	EF_FRAME *ptr = ( EF_FRAME * )w->code_ptr ;

	if( ( ptr->head.b.seq_type & FRAME_END ) != FRAME_END ){
		if( -- w->cg_ctr == 0 ){
			ptr ++ ;
			if( w->cg_end_flag & FRAME_LOOP ){
				ptr = ( EF_FRAME * )( w->table_bin->bin_tbl + ptr->head.loop_ofs ) ;
				w->cg_prm = ptr->head.b.chr_type0 ;
				w->cg_type = ptr->head.b.chr_type1 ;
				w->cg_ctr = ptr->head.b.chr_cnt ;
				w->cg_end_flag = ptr->head.b.seq_type ;
			} else if( ( ptr->head.b.seq_type & FRAME_END ) == FRAME_END ){
				w->cg_prm = ptr->head.b.chr_type0 ;
				w->cg_type = ptr->head.b.chr_type1 ;
				w->cg_ctr = ptr->head.b.chr_cnt ;
				w->cg_end_flag = -1 ;
			} else {
				w->cg_prm = ptr->head.b.chr_type0 ;
				w->cg_type = ptr->head.b.chr_type1 ;
				w->cg_ctr = ptr->head.b.chr_cnt ;
				w->cg_end_flag = ptr->head.b.seq_type ;
			}
			w->spr_no = ptr->pno ;
			w->code_ptr = ( FRAME_DATA * )ptr ;
			if( w->code_ptr->snd_req != -1 ) wk_chr_tbl_sd( w, w->code_ptr->snd_req ) ;
		}
	} else w->cg_end_flag = -1 ;
	return w->cg_end_flag & 0x80 ;
}

/****************************************************************/
/*			The animation moved on while its frame's flag 1 is	*/
/*			set													*/
/****************************************************************/
int hs_char_move( PLAYER_WORK *w )
{
	if( w->frame_act->hs_cancel & 1 ) pl_char_move( w ) ;
	return w->cg_end_flag & 0x80 ;
}

/****************************************************************/
/*			The same with its flag 2							*/
/****************************************************************/
int hs_char_move2( PLAYER_WORK *w )
{
	if( w->frame_act->hs_cancel & 2 ) pl_char_move( w ) ;
	return w->cg_end_flag & 0x80 ;
}

/****************************************************************/
/*			The animation moved on a frame; 0x80 once it has	*/
/*			and the wait before the next					*/
/****************************************************************/
int pl_char_move( PLAYER_WORK *w )
{
	if( ( w->code_ptr->head.b.seq_type & FRAME_END ) != FRAME_END ){
		if( -- w->cg_ctr == 0 ){
			w->code_ptr ++ ;
			if( w->cg_end_flag & FRAME_LOOP ){
				w->code_ptr = ( FRAME_DATA * )( w->table_bin->bin_tbl + w->code_ptr->head.loop_ofs ) ;
				char_set3( w, w->code_ptr ) ;
			} else if( ( w->code_ptr->head.b.seq_type & FRAME_END ) == FRAME_END ){
				char_set3( w, w->code_ptr ) ;
				w->cg_end_flag = -1 ;
			} else char_set3( w, w->code_ptr ) ;
		}
	} else w->cg_end_flag = -1 ;
	return w->cg_end_flag & 0x80 ;
}

/****************************************************************/
/*			Animation tblofst of table tblno started			*/
/****************************************************************/
void pl_char_set( PLAYER_WORK *w, register int tblno, int tblofst )
{
	Sint32 *chr_ptr ;
	Sint32 ofs ;

	w->chrno = tblno ;
	w->char_index = tblofst ;
	chr_ptr = w->char_tbl ;
	if( 1 ) ofs = chr_ptr[tblno] ;	/* always run */
	chr_ptr = ( Sint32 * )( ofs + w->table_bin->bin_tbl ) ;
	w->code_ptr = ( FRAME_DATA * )( chr_ptr[tblofst] + w->table_bin->bin_tbl ) ;
	char_set3( w, w->code_ptr ) ;
}

/****************************************************************/
/*			An effect's animation started from table tbl		*/
/****************************************************************/
void shell_char_set( PLAYER_WORK *w, Sint32 *char_top, Uint32 tblno )
{
	w->code_ptr = ( FRAME_DATA * )( char_top[tblno] + w->table_bin->bin_tbl ) ;
	w->cg_prm = w->code_ptr->head.b.chr_type0 ;
	w->cg_type = w->code_ptr->head.b.chr_type1 ;
	w->cg_ctr = w->code_ptr->head.b.chr_cnt ;
	w->cg_end_flag = w->code_ptr->head.b.seq_type ;
	w->spr_no = w->code_ptr->pno ;
	w->pat_tbl_ptr = &w->pat_tbl_top[w->code_ptr->hit_no] ;
	if( w->code_ptr->snd_req != -1 ) wk_chr_tbl_sd( w, w->code_ptr->snd_req ) ;
}

/****************************************************************/
/*			An effect's short animation started from table tbl	*/
/****************************************************************/
void ef_char_set( PLAYER_WORK *w, Sint32 *char_top, int tblno )
{
	w->code_ptr = ( FRAME_DATA * )( char_top[tblno] + w->table_bin->bin_tbl ) ;
	w->cg_prm = w->code_ptr->head.b.chr_type0 ;
	w->cg_type = w->code_ptr->head.b.chr_type1 ;
	w->cg_ctr = w->code_ptr->head.b.chr_cnt ;
	w->cg_end_flag = w->code_ptr->head.b.seq_type ;
	w->spr_no = w->code_ptr->pno ;
	if( w->code_ptr->snd_req != -1 ) wk_chr_tbl_sd( w, w->code_ptr->snd_req ) ;
}

/****************************************************************/
/*			Group 1's first animation started from frame no		*/
/****************************************************************/
void catch_char_set( PLAYER_WORK *w, int tblofst )
{
	Sint32 *chr_ptr ;

	w->chrno = 1 ;
	w->char_index = tblofst ;
	chr_ptr = w->char_tbl ;
	chr_ptr = ( Sint32 * )( chr_ptr[1] + w->table_bin->bin_tbl ) ;
	w->code_ptr = ( FRAME_DATA * )( chr_ptr[0] + w->table_bin->bin_tbl ) ;
	w->code_ptr = w->code_ptr + tblofst ;
	char_set3( w, w->code_ptr ) ;
}

/****************************************************************/
/*			The work's frame set from cg: its picture, boxes,	*/
/*			timer and flags, and its sound						*/
/****************************************************************/
void char_set3( PLAYER_WORK *w, FRAME_DATA *cg )
{
	w->code_ptr = cg ;
	w->pat_tbl_ptr = &w->pat_tbl_top[w->code_ptr->hit_no] ;
	w->frame_act = &w->frame_act_tbl[w->code_ptr->zip_no] ;
	w->cg_prm = w->code_ptr->head.b.chr_type0 ;
	w->cg_type = w->code_ptr->head.b.chr_type1 ;
	w->cg_ctr = w->code_ptr->head.b.chr_cnt ;
	w->cg_end_flag = w->code_ptr->head.b.seq_type ;
	w->spr_no = w->code_ptr->pno ;
	w->fm_no = w->code_ptr->fm_no ;
	if( w->code_ptr->snd_req != -1 ) pl_chr_tbl_sd( w, w->code_ptr->snd_req ) ;
}

/****************************************************************/
/*			Both fighters hidden								*/
/****************************************************************/
void gouki_mp_on( void )
{
	Sys->akebono_timer = -1 ;
	player_work[0].in_screen = 0 ;
	player_work[1].in_screen = 0 ;
}

/****************************************************************/
/*			Both fighters shown again							*/
/****************************************************************/
void gouki_mp_off( PLAYER_WORK *w )
{
	if( Sys->akebono_timer <= -1 && w->damage_new >= 0 ) Sys->akebono_timer = 0 ;
	player_work[0].in_screen = 1 ;
	player_work[1].in_screen = 1 ;
}

/****************************************************************/
/*			The same as gouki_mp_on								*/
/****************************************************************/
void hibiki_mp_on0( void )
{
	gouki_mp_on() ;
}

/****************************************************************/
/*			The screen's back cleared to white, and both		*/
/*			fighters shown										*/
/****************************************************************/
void hibiki_mp_on1( void )
{
	nlSetBackColorZ( 0xffffffff, 0xffffffff, 0xffffffff, 10000000.0f ) ;
	player_work[0].in_screen = 1 ;
	player_work[1].in_screen = 1 ;
}

/****************************************************************/
/*			Both fighters shown, and the back's colour again	*/
/****************************************************************/
void hibiki_mp_off( PLAYER_WORK *w )
{
	gouki_mp_off( w ) ;
	bg_set( bg_type ) ;
}

/****************************************************************/
/*			The round's end: its sounds, by how it ended,		*/
/*			and the wait before the next					*/
/****************************************************************/
void akebono_pull( void )
{
	if( Sys->round_clr_flag && Sys->akebono_type && Sys->win_player != -1 && Sys->akebono_timer <= 0 ){
		Sys->akebono_timer = 110 ;
		switch( Sys->akebono_type ){
		case 0 :
		default :
			Sys->akebono_timer = 0 ;
			break ;
		case 1 :
			dm09_spko_set() ;
			CpSnd_cm_sd_Req( 106, 8 ) ;
			sdStrVolumeSetN( 0 ) ;
			break ;
		case 2 :
			dm09_akebono_set() ;
			CpSnd_cm_sd_Req( 105, 8 ) ;
			CpSnd_cm_sd_Req( 104, 8 ) ;
			break ;
		case 3 :
			sdStrVolumeSetN( 0 ) ;
			CpSnd_cm_sd_Req( 104, 8 ) ;
			dm09_akebono_set2() ;
			break ;
		case 4 :
		case 5 :
			CpSnd_cm_sd_Req( 108, 8 ) ;
			CpSnd_cm_sd_Req( 157, 8 ) ;
			sdStrVolumeSetN( 0 ) ;
			break ;
		}
	}
}

/****************************************************************/
/*			The round's end's frame: the music back at its	*/
/*			end; the frames left							*/
/****************************************************************/
int akebono_move( void )
{
	if( Sys->akebono_timer > 0 ){
		Sys->akebono_timer -- ;
		if( !Sys->akebono_timer ) s3l_fade_in_set( 120 ) ;
	}
	Work_move( 8 ) ;
	GameTransSet( scene_disp_f ) ;
	return Sys->akebono_timer ;
}
