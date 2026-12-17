/* The works: the pool every effect takes its work from and the pool of the fighters' shots, the
   lists that run them each frame, the two fighters' works cleared, and the draw lists that sort
   the works by priority. */
#include "player.h"

extern void *memset( void *s, int c, unsigned long n ) ;

#define WORK_W( i )	( ( PLAYER_WORK * )&work_buff[i] )
#define SHOT_W( i )	( ( PLAYER_WORK * )&shot_buff[i] )
#define PRIO_W_MAX	128	/* works in a priority's draw list */

static void pl_local_work_init( PLAYER_WORK *w ) ;
static void Work_init( void ) ;
static void Pull_work_top( PLAYER_WORK *base, PLAYER_WORK *w, Uint8 chain_no ) ;
static void Pull_work_end( PLAYER_WORK *base, PLAYER_WORK *w, Uint8 chain_no ) ;
static void Pull_work_prev( PLAYER_WORK *m_work, PLAYER_WORK *w, Uint8 chain_no ) ;
static void Pull_work_next( PLAYER_WORK *m_work, PLAYER_WORK *w, Uint8 chain_no ) ;
static void Pull_hitck_top( PLAYER_WORK *base, PLAYER_WORK *w, Uint8 chain_no ) ;
static void Pull_hitck_end( PLAYER_WORK *base, PLAYER_WORK *w, Uint8 chain_no ) ;
static void Pull_hitck_prev( PLAYER_WORK *m_work, PLAYER_WORK *w, Uint8 chain_no ) ;
static void Pull_hitck_next( PLAYER_WORK *m_work, PLAYER_WORK *w, Uint8 chain_no ) ;


/****************************************************************/
/*			Every list emptied, the shots' too, and both		*/
/*			fighters cleared but for their entries				*/
/****************************************************************/
void Work_init_all( void )
{
	Work_chain_init( 0 ) ;
	Work_chain_init( 1 ) ;
	Work_chain_init( 2 ) ;
	Work_chain_init( 3 ) ;
	Work_chain_init( 4 ) ;
	Work_chain_init( 5 ) ;
	Work_chain_init( 6 ) ;
	Work_chain_init( 7 ) ;
	Work_chain_init( 8 ) ;
	Hitck_init() ;
	Player_work_init( 0 ) ;
	Player_work_init( 1 ) ;
	WorkStackClear() ;
}

/****************************************************************/
/*			The pools made again, and both fighters cleared		*/
/*			but for their entries								*/
/****************************************************************/
void Work_init_all_all( void )
{
	Work_init() ;
	Hitck_init() ;
	Player_work_init( 0 ) ;
	Player_work_init( 1 ) ;
	WorkStackClear() ;
}

/****************************************************************/
/*			Fighter no cleared									*/
/****************************************************************/
void Player_work_init_sys( int id )
{
	PLAYER_WORK *w = &player_work[id] ;

	memset( w, 0, sizeof( PLAYER_WORK ) ) ;
	w->pl_id = id ;
	pl_local_work_init( w ) ;
}

/****************************************************************/
/*			Fighter no cleared but for its side's entry and		*/
/*			what follows it										*/
/****************************************************************/
void Player_work_init( int id )
{
	PLAYER_WORK *w = &player_work[id] ;

	memset( w, 0, ( Uint32 )&( ( PLAYER_WORK * )0 )->pl_r_no_0 ) ;
	pl_local_work_init( w ) ;
}

/*==============================================================*/
/*			A fighter's character, colour, data, palette and	*/
/*			opponent set from its side							*/
/*==============================================================*/
static void pl_local_work_init( PLAYER_WORK *w )
{
	w->pl_type = w->load_pl_type ;
	w->pl_color = w->load_color ;
	w->chain_no = W_PL ;
	pl_bank_set( w ) ;
	w->vs_player = &player_work[1 - w->pl_id] ;
}

/*==============================================================*/
/*			The pool's works cleared and chained, and every		*/
/*			list emptied										*/
/*==============================================================*/
static void Work_init( void )
{
	Sint32 i ;

	free_top = WORK_W( 0 ) ;
	free_end = WORK_W( WORK_MAX - 1 ) ;
	for( i = 0 ; i < WORK_MAX ; i ++ ){
		memset( WORK_W( i ), 0, WORK_SIZE ) ;
		if( i + 1 != WORK_MAX ) WORK_W( i )->work_prev = WORK_W( i + 1 ) ;
	}
	for( i = 0 ; i < LIST_MAX ; i ++ ){
		Work_chain_top[i] = NULL ;
		Work_chain_end[i] = NULL ;
		Work_chain_ctr[i] = 0 ;
	}
	free_cnt = WORK_MAX ;
}

/****************************************************************/
/*			Every work of a list given back						*/
/****************************************************************/
void Work_chain_init( Uint8 chain_no )
{
	PLAYER_WORK *w ;

	for( w = Work_chain_top[chain_no] ; w ; w = w->work_next ) Push_work( w ) ;
	Work_chain_top[chain_no] = NULL ;
	Work_chain_end[chain_no] = NULL ;
	Work_chain_ctr[chain_no] = 0 ;
}

/****************************************************************/
/*			Each work of a list moved							*/
/****************************************************************/
void Work_move( Uint8 chain_no )
{
	PLAYER_WORK *w ;

	w = Work_chain_top[chain_no] ;
	if( !w ) return ;
	do {
		w->jmp_addr( w ) ;
		w = w->work_next ;
	} while( w ) ;
}

/****************************************************************/
/*			A free work put in a list by mode: at its top, at	*/
/*			its end, or before or behind base; 0 if none is		*/
/*			free												*/
/****************************************************************/
PLAYER_WORK *Pull_work( PLAYER_WORK *m_work, Uint8 chain_no, Uint8 flag )
{
	static void ( *Pull_work_jmp[] )( PLAYER_WORK *m_work, PLAYER_WORK *w, Uint8 chain_no ) = {
		Pull_work_top, Pull_work_end, Pull_work_next, Pull_work_prev
	} ;
	PLAYER_WORK *w ;

	if( !free_cnt ) return NULL ;
	w = free_top ;
	free_top = w->work_prev ;
	if( !--free_cnt ) free_end = NULL ;
	Work_chain_ctr[chain_no] ++ ;
	memset( w, 0, WORK_SIZE ) ;
	w->chain_no = chain_no ;
	Pull_work_jmp[flag]( m_work, w, chain_no ) ;
	return w ;
}

/*==============================================================*/
static void Pull_work_top( PLAYER_WORK *base, PLAYER_WORK *w, Uint8 chain_no )
{
	if( !Work_chain_top[chain_no] && !Work_chain_end[chain_no] ){
		Work_chain_top[chain_no] = Work_chain_end[chain_no] = w ;
	} else {
		w->work_prev = NULL ;
		w->work_next = Work_chain_top[chain_no] ;
		Work_chain_top[chain_no]->work_prev = w ;
		Work_chain_top[chain_no] = w ;
	}
}

/*==============================================================*/
static void Pull_work_end( PLAYER_WORK *base, PLAYER_WORK *w, Uint8 chain_no )
{
	if( !Work_chain_top[chain_no] && !Work_chain_end[chain_no] ){
		Work_chain_top[chain_no] = Work_chain_end[chain_no] = w ;
	} else {
		w->work_next = NULL ;
		w->work_prev = Work_chain_end[chain_no] ;
		Work_chain_end[chain_no]->work_next = w ;
		Work_chain_end[chain_no] = w ;
	}
}

/*==============================================================*/
static void Pull_work_prev( PLAYER_WORK *m_work, PLAYER_WORK *w, Uint8 chain_no )
{
	if( !m_work->work_prev ){
		w->work_prev = NULL ;
		w->work_next = m_work ;
		m_work->work_prev = w ;
		Work_chain_top[chain_no] = w ;
	} else {
		w->work_prev = m_work->work_prev ;
		w->work_next = m_work ;
		m_work->work_prev->work_next = w ;
		m_work->work_prev = w ;
	}
}

/*==============================================================*/
static void Pull_work_next( PLAYER_WORK *m_work, PLAYER_WORK *w, Uint8 chain_no )
{
	if( !m_work->work_next ){
		w->work_next = NULL ;
		w->work_prev = m_work ;
		m_work->work_next = w ;
		Work_chain_end[chain_no] = w ;
	} else {
		w->work_prev = m_work ;
		w->work_next = m_work->work_next ;
		m_work->work_next->work_prev = w ;
		m_work->work_next = w ;
	}
}

/****************************************************************/
/*			A work taken out of its list and given back			*/
/****************************************************************/
void Push_work( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( !w->work_prev ){
		ew = w->work_next ;
		Work_chain_top[w->chain_no] = ew ;
		if( !ew ) Work_chain_end[w->chain_no] = NULL ;
		else ew->work_prev = NULL ;
	} else if( !w->work_next ){
		ew = w->work_prev ;
		Work_chain_end[w->chain_no] = ew ;
		ew->work_next = NULL ;
	} else {
		w->work_prev->work_next = w->work_next ;
		w->work_next->work_prev = w->work_prev ;
	}
	Work_chain_ctr[w->chain_no] -- ;
	if( ( ew = free_end ) ) ew->work_prev = w ;
	else free_top = w ;
	w->work_prev = NULL ;
	free_end = w ;
	free_cnt ++ ;
}

/****************************************************************/
/*			The shots' pool made again and its list emptied		*/
/****************************************************************/
void Hitck_init( void )
{
	Sint32 i ;

	shot_free_top = SHOT_W( 0 ) ;
	shot_free_end = SHOT_W( SHOT_MAX - 1 ) ;
	for( i = 0 ; i < SHOT_MAX ; i ++ ){
		memset( SHOT_W( i ), 0, SHOT_SIZE ) ;
		if( i + 1 != SHOT_MAX ) SHOT_W( i )->work_prev = SHOT_W( i + 1 ) ;
	}
	for( i = 0 ; i < SHOT_LIST_MAX ; i ++ ){
		Hitck_chain_top[i] = NULL ;
		Hitck_chain_end[i] = NULL ;
		shot_cnt[i] = 0 ;
	}
	shot_free_cnt = SHOT_MAX ;
}

/****************************************************************/
/*			Every shot of a list given back						*/
/****************************************************************/
void shot_list_kill( Uint8 list )
{
	PLAYER_WORK *w ;

	list &= 0x7f ;
	for( w = Hitck_chain_top[list] ; w ; w = w->work_next ) Push_hitck( w ) ;
	Hitck_chain_top[list] = NULL ;
	Hitck_chain_end[list] = NULL ;
	shot_cnt[list] = 0 ;
}

/****************************************************************/
/*			Each shot of a list moved							*/
/****************************************************************/
void Hitck_move( Uint8 chain_no )
{
	PLAYER_WORK *w ;

	chain_no &= 0x7f ;
	w = Hitck_chain_top[chain_no] ;
	if( !w ) return ;
	do {
		w->jmp_addr( w ) ;
		w = w->work_next ;
	} while( w ) ;
}

/****************************************************************/
/*			A free shot's work put in a list, as Pull_work		*/
/****************************************************************/
PLAYER_WORK *Pull_hitck( PLAYER_WORK *m_work, Uint8 chain_no, Uint8 flag )
{
	static void ( *Pull_hitck_jmp[] )( PLAYER_WORK *m_work, PLAYER_WORK *w, Uint8 chain_no ) = {
		Pull_hitck_top, Pull_hitck_end, Pull_hitck_next, Pull_hitck_prev
	} ;
	PLAYER_WORK *w ;

	if( !shot_free_cnt ) return NULL ;
	w = shot_free_top ;
	shot_free_top = w->work_prev ;
	if( !--shot_free_cnt ) shot_free_end = NULL ;
	shot_cnt[chain_no & 0x7f] ++ ;
	memset( w, 0, SHOT_SIZE ) ;
	w->chain_no = chain_no ;
	Pull_hitck_jmp[flag]( m_work, w, chain_no & 0x7f ) ;
	return w ;
}

/*==============================================================*/
static void Pull_hitck_top( PLAYER_WORK *base, PLAYER_WORK *w, Uint8 chain_no )
{
	if( !Hitck_chain_top[chain_no] && !Hitck_chain_end[chain_no] ){
		Hitck_chain_top[chain_no] = Hitck_chain_end[chain_no] = w ;
	} else {
		w->work_prev = NULL ;
		w->work_next = Hitck_chain_top[chain_no] ;
		Hitck_chain_top[chain_no]->work_prev = w ;
		Hitck_chain_top[chain_no] = w ;
	}
}

/*==============================================================*/
static void Pull_hitck_end( PLAYER_WORK *base, PLAYER_WORK *w, Uint8 chain_no )
{
	if( !Hitck_chain_top[chain_no] && !Hitck_chain_end[chain_no] ){
		Hitck_chain_top[chain_no] = Hitck_chain_end[chain_no] = w ;
	} else {
		w->work_next = NULL ;
		w->work_prev = Hitck_chain_end[chain_no] ;
		Hitck_chain_end[chain_no]->work_next = w ;
		Hitck_chain_end[chain_no] = w ;
	}
}

/*==============================================================*/
static void Pull_hitck_prev( PLAYER_WORK *m_work, PLAYER_WORK *w, Uint8 chain_no )
{
	if( !m_work->work_prev ){
		w->work_prev = NULL ;
		w->work_next = m_work ;
		m_work->work_prev = w ;
		Hitck_chain_top[chain_no] = w ;
	} else {
		w->work_prev = m_work->work_prev ;
		w->work_next = m_work ;
		m_work->work_prev->work_next = w ;
		m_work->work_prev = w ;
	}
}

/*==============================================================*/
static void Pull_hitck_next( PLAYER_WORK *m_work, PLAYER_WORK *w, Uint8 chain_no )
{
	if( !m_work->work_next ){
		w->work_next = NULL ;
		w->work_prev = m_work ;
		m_work->work_next = w ;
		Hitck_chain_end[chain_no] = w ;
	} else {
		w->work_prev = m_work ;
		w->work_next = m_work->work_next ;
		m_work->work_next->work_prev = w ;
		m_work->work_next = w ;
	}
}

/****************************************************************/
/*			A shot taken out of its list and given back			*/
/****************************************************************/
void Push_hitck( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( !w->work_prev ){
		ew = w->work_next ;
		Hitck_chain_top[w->chain_no & 0x7f] = ew ;
		if( !ew ) Hitck_chain_end[w->chain_no & 0x7f] = NULL ;
		else ew->work_prev = NULL ;
	} else if( !w->work_next ){
		ew = w->work_prev ;
		Hitck_chain_end[w->chain_no & 0x7f] = ew ;
		ew->work_next = NULL ;
	} else {
		w->work_prev->work_next = w->work_next ;
		w->work_next->work_prev = w->work_prev ;
	}
	shot_cnt[w->chain_no & 0x7f] -- ;
	if( ( ew = shot_free_end ) ) ew->work_prev = w ;
	else shot_free_top = w ;
	w->work_prev = NULL ;
	shot_free_end = w ;
	shot_free_cnt ++ ;
}

/****************************************************************/
/*			A work put in its priority's draw list				*/
/****************************************************************/
void push_stack( PLAYER_WORK *w )
{
	Sint8 prio = w->obj_prio ;

	if( Trans_stk_ctr[prio] < PRIO_W_MAX ) Trans_stk_ptr[prio][Trans_stk_ctr[prio] ++] = w ;
}

/****************************************************************/
/*			Every draw list emptied								*/
/****************************************************************/
void WorkStackClear( void )
{
	int i ;

	for( i = 0 ; i < PRIO_MAX ; i ++ ) Trans_stk_ctr[i] = 0 ;
}

/****************************************************************/
/*			Each draw list sorted, its highest prio_level first	*/
/****************************************************************/
void WorkStackSort( void )
{
	PLAYER_WORK *w0, *w1 ;
	int lp0, lp1, lp2 ;

	for( lp0 = 0 ; lp0 < PRIO_MAX ; lp0 ++ ){
		if( Trans_stk_ctr[lp0] >= 2 ){
			for( lp1 = 0 ; lp1 < Trans_stk_ctr[lp0] - 1 ; lp1 ++ ){
				for( lp2 = lp1 + 1 ; lp2 < Trans_stk_ctr[lp0] ; lp2 ++ ){
					w0 = Trans_stk_ptr[lp0][lp1] ;
					w1 = Trans_stk_ptr[lp0][lp2] ;
					if( w0->prio_level < w1->prio_level ){
						Trans_stk_ptr[lp0][lp1] = w1 ;
						Trans_stk_ptr[lp0][lp2] = w0 ;
					}
				}
			}
		}
	}
}

/****************************************************************/
/*			The fighters shown put in their draw lists			*/
/****************************************************************/
void Player_trans( void )
{
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < 2 ; i ++ ){
		w = &player_work[i] ;
		if( w->in_screen ) push_stack( w ) ;
	}
}

/****************************************************************/
/*			A list's works shown put in their draw lists		*/
/****************************************************************/
void Work_trans( Uint8 chain_no )
{
	PLAYER_WORK *w ;

	w = Work_chain_top[chain_no] ;
	if( !w ) return ;
	do {
		if( w->in_screen ) push_stack( w ) ;
		w = w->work_next ;
	} while( w ) ;
}

/****************************************************************/
/*			The shots shown put in their draw lists				*/
/****************************************************************/
void Hitck_trans( Uint8 chain_no )
{
	PLAYER_WORK *w ;

	chain_no &= 0x7f ;
	w = Hitck_chain_top[chain_no] ;
	if( !w ) return ;
	do {
		if( w->in_screen ) push_stack( w ) ;
		w = w->work_next ;
	} while( w ) ;
}
