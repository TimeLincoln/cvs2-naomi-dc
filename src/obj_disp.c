/* The works drawn: a model by its work's flags, and the fighters and their effects drawn from their
   character data. */
#include "system.h"
#include "nl.h"
#include "work.h"
#include "scr.h"
#include "pl_work.h"

static void obj_fade_set( PLAYER_WORK *w ) ;

/* the bank a work is drawn from: its thrower's, by the PL_ADRS it keeps, or else side cd's */
static int draw_bank( PLAYER_WORK *w, int cd )
{
	if( w->table_bin >= pl_table_bin && w->table_bin < pl_table_bin + PL_BANKS ) return w->table_bin - pl_table_bin ;
	return cd < 2 ? player_work[cd].table_bin - pl_table_bin : cd ;
}
static void spr_disp( PLAYER_WORK *w, Sint8 cd, VEC3 *pos, VEC3 *scl ) ;
static void spr_pos_get( PLAYER_WORK *w, Sint16 x, Sint16 y, VEC3 *pos ) ;
static void shadow_disp( PLAYER_WORK *w, Sint8 cd, VEC3 *pos, VEC3 *scl, Sint16 floor ) ;

/****************************************************************/
/*			The models' ambient light							*/
/****************************************************************/
void obj_amb_set( Float amb )
{
	nlObjPutSetGlobalAmbience( amb ) ;
}

/****************************************************************/
/*			Does nothing										*/
/****************************************************************/
void obj_dummy( int no )
{
}

/****************************************************************/
/*			How see-through models are blended					*/
/****************************************************************/
void obj_trnsl_mode( Sint32 src, Sint32 dst )
{
	nlSetTrnslMode( src, dst ) ;
}

/****************************************************************/
/*			Draw a work's model in list: its matrix made from	*/
/*			its place, its turns towards the camera and its		*/
/*			own, and its scale, then drawn as its flags say		*/
/****************************************************************/
void obj_disp( PLAYER_WORK *w, Uint8 list )
{
	VEC3 pos ;

	nlPushMatrix( NULL ) ;
	if( w->draw_type & OBJ_BASE_MTX ) nlLoadMatrix( w->base_mtx ) ;
	else nlUnitMatrix() ;
	if( w->draw_type & OBJ_SCREEN ){
		/* on the screen: moved with the camera as far as it is deep */
		Float depth ;

		if( w->draw_type & OBJ_POS ) pos = w->pos ;
		else pos.x = pos.y = pos.z = 0.0f ;
		depth = w->pos.z + ( ( OBJ_HEAD * )w->obj )->depth ;
		pos.x = pos.x + depth * cam_w[w->cam_no].pos.x ;
		pos.y = pos.y + depth * cam_w[w->cam_no].pos.y ;
		nlTranslateV( &pos ) ;
	} else if( w->draw_type & OBJ_POS ){
		if( list == 7 ){
			pos = w->pos ;
			pos.x *= 10.0f ;
			pos.y *= 10.0f ;
			pos.z *= 10.0f ;
			nlTranslateV( &pos ) ;
		} else nlTranslateV( &w->pos ) ;
	}
	if( w->draw_type & OBJ_FACE_Y ){
		pos.x = cam_w[w->cam_no].pos.x - w->pos.x ;
		pos.z = cam_w[w->cam_no].pos.z - w->pos.z ;
		nlRotateAY( nlArcTan( pos.x / pos.z ) ) ;
	}
	if( w->draw_type & OBJ_FACE_X ){
		pos.y = cam_w[w->cam_no].pos.y - w->pos.y ;
		pos.z = cam_w[w->cam_no].pos.z - w->pos.z ;
		nlRotateAX( nlArcTan( -pos.y / pos.z ) ) ;
	}
	if( w->draw_type & OBJ_ROT_Z ) nlRotateAZ( DEG_ANG( w->rot.z ) ) ;
	if( w->draw_type & OBJ_ROT_Y ) nlRotateAY( DEG_ANG( w->rot.y ) ) ;
	if( w->draw_type & OBJ_ROT_X ) nlRotateAX( DEG_ANG( w->rot.x ) ) ;
	nlGetMatrix( &w->obj_mtx ) ;
	if( w->draw_type & OBJ_SCALE ){
		nlScaleV( &w->scale ) ;
		nlSetScaleFactor( obj_scale_max( &w->scale ) ) ;
	}
	obj_fade_set( w ) ;
	if( w->draw_type & OBJ_UV_SCROLL ) obj_uv_scroll( w ) ;
	if( w->draw_type & OBJ_TRNSL_MODE ) nlSetTrnslMode( w->src_mode, w->dst_mode ) ;
	if( w->draw_type & OBJ_SCREEN ){
		if( w->draw_type & OBJ_TRNSL ) nlObjPutTrnsl( w->obj, w->col.a ) ;
		else nlObjPut( w->obj ) ;
	} else if( w->draw_type & OBJ_ML ){
		if( w->draw_type & OBJ_TRNSL ) nlObjPutMLUseViewMatrixTrnsl( w->obj, w->col.a ) ;
		else nlObjPutMLUseViewMatrix( w->obj ) ;
	} else {
		if( w->draw_type & OBJ_TRNSL ) nlObjPutUseViewMatrixTrnsl( w->obj, w->col.a ) ;
		else nlObjPutUseViewMatrix( w->obj ) ;
	}
	if( w->draw_type & OBJ_TRNSL_MODE ) nlSetTrnslMode( 4, 5 ) ;
	if( w->draw_type & OBJ_UV_SCROLL ) obj_uv_back( w ) ;
	nlPopMatrix( 1 ) ;
}

/****************************************************************/
/*			The largest of a scale's three parts				*/
/****************************************************************/
Float obj_scale_max( VEC3 *scale )
{
	Float max ;

	max = scale->x ;
	if( scale->y > max ) max = scale->y ;
	if( scale->z > max ) max = scale->z ;
	return max ;
}

/*==============================================================*/
/*			A model's fade colour: its own, or none				*/
/*==============================================================*/
static void obj_fade_set( PLAYER_WORK *w )
{
	Float r, g, b ;

	if( w->draw_type & OBJ_FADE ){
		r = w->col.r ;
		g = w->col.g ;
		b = w->col.b ;
	} else {
		r = 1.0f ;
		g = 1.0f ;
		b = 1.0f ;
	}
	nlObjPutSetFadeColor( r, g, b ) ;
}

/****************************************************************/
/*			Draw a fighter: its shadow, then its picture		*/
/****************************************************************/
void pl_disp( PLAYER_WORK *w )
{
	VEC3 pos ;
	VEC3 scl ;
	Float zoom = 1.0f ;

	if( !w->in_screen ) return ;
	if( w->spr_no == -1 ) return ;
	spr_pos_get( w, w->xyz.x.w.h + w->pl_yure_x, w->xyz.y.w.h, &pos ) ;
	if( !w->square_flag ) scl.x = w->scale.x * 2.0f ;
	else scl.x = w->scale.x * zoom ;
	scl.y = w->scale.y * 2.0f ;
	scl.z = zoom ;
	shadow_disp( w, w->pl_id, &pos, &scl, w->land_pos ) ;
	prio_z[w->obj_prio] -= 0.0625f ;
	pos.z = prio_z[w->obj_prio] ;
	spr_disp( w, w->pl_id, &pos, &scl ) ;
	Sys->sys_transnum ++ ;
	prio_z[w->obj_prio] -= 0.0625f ;
	if( 0 ) scl.z = zoom ;	/* left out of the build */
}

/****************************************************************/
/*			Draw an effect, blended as it says					*/
/****************************************************************/
void ef_disp( PLAYER_WORK *w )
{
	VEC3 pos ;
	VEC3 scl ;
	Float zoom = 1.0f ;

	if( !w->in_screen ) return ;
	if( w->spr_no == -1 ) return ;
	spr_pos_get( w, w->xyz.x.w.h, w->xyz.y.w.h, &pos ) ;
	if( !w->square_flag ) scl.x = w->scale.x * 2.0f ;
	else scl.x = w->scale.x * zoom ;
	scl.y = w->scale.y * 2.0f ;
	scl.z = zoom ;
	nlSetTrnslMode( w->src_mode, w->dst_mode ) ;
	spr_disp( w, w->pl_no, &pos, &scl ) ;
	nlSetTrnslMode( 4, 5 ) ;
	Sys->sys_transnum ++ ;
	prio_z[w->obj_prio] -= 0.0625f ;
}

/*==============================================================*/
/*			A work's picture from character data cd, at pos		*/
/*			and scaled by scl, in its alpha and fade colour		*/
/*==============================================================*/
static void spr_disp( PLAYER_WORK *w, Sint8 cd, VEC3 *pos, VEC3 *scl )
{
	Uint32 a, r, g, b ;

	nlPushMatrix( 0 ) ;
	nlUnitMatrix() ;
	nlTranslateV( pos ) ;
	if( w->chr_dir ) nlRotateAY( 0x8000 ) ;
	if( w->disp_ang ) nlRotateAZ( -w->disp_ang ) ;
	nlScaleV( scl ) ;
	if( w->draw_type & OBJ_TRNSL ){
		a = w->col.a * 255.0f ;
		if( a > 0xff ) a = 0xff ;
	} else a = 0xff ;
	if( w->draw_type & OBJ_FADE ){
		r = w->col.r * 255.0f ;
		g = w->col.g * 255.0f ;
		b = w->col.b * 255.0f ;
		if( r > 0xff ) r = 0xff ;
		if( g > 0xff ) g = 0xff ;
		if( b > 0xff ) b = 0xff ;
	} else {
		r = 0xff ;
		g = 0xff ;
		b = 0xff ;
	}
	char_disp( &char_data[draw_bank( w, cd )], w->spr_no, w->obj_color, ( Uint8 )a << 24 | ( Uint8 )r << 16 | ( Uint8 )g << 8 | ( Uint8 )b ) ;
	nlPopMatrix( 1 ) ;
}

/*==============================================================*/
/*			Where x, y of the screen is in the world, at		*/
/*			the work's layer's depth, in whole units			*/
/*==============================================================*/
static void spr_pos_get( PLAYER_WORK *w, Sint16 x, Sint16 y, VEC3 *pos )
{
	nlMakeModelViewProjectMatrix( 640.0f, 480.0f ) ;
#ifdef TARGET_DC
	nlScreenPoint( x * 1.625f + CS_Adjust_X, y * 2.0f + CS_Adjust_Y, -1.0f, &pos->x, &pos->y, &pos->z ) ;
#else
	nlScreenPoint( x * 1.625f, y * 2.0f, -1.0f, &pos->x, &pos->y, &pos->z ) ;
#endif
	pos->z = prio_z[w->obj_prio] ;
	pos->x = ( int )pos->x ;
	pos->y = ( int )pos->y ;
}

/****************************************************************/
/*			Draw a work's model in a sprite's place, sized		*/
/*			for the camera's view								*/
/****************************************************************/
void spr_obj_disp( PLAYER_WORK *w )
{
	VEC3 pos ;
	VEC3 scl ;
	Float zoom ;
	Float k ;

	if( !w->in_screen ) return ;
	spr_pos_get( w, w->xyz.x.w.h, w->xyz.y.w.h, &pos ) ;
	k = pos.z * nlTan( DEG_ANG( cam_w[0].ang / 2.0f ) ) / 320.0f ;
	pos.x = k * ( pos.x - 320.0f ) ;
	pos.y = -( k * ( pos.y + cam_w[0].pos.y - 433.39996f ) ) ;
	pos.z = -pos.z ;
	zoom = 1.0f ;
	if( w->obj_no >= 0 && w->obj_no <= 15 ) zoom = 0.5f ;
	if( w->obj_no >= 112 && w->obj_no <= 114 ) zoom = 0.5f ;
	if( w->obj_no >= 123 && w->obj_no <= 138 ) zoom = 0.25f ;
	if( w->obj_no >= 140 && w->obj_no <= 143 ) zoom = 0.25f ;
	if( w->obj_no >= 147 && w->obj_no <= 177 ) zoom = 0.25f ;
	if( w->obj_no >= 194 && w->obj_no <= 202 ) zoom = 0.25f ;
	if( w->obj_no >= 213 && w->obj_no <= 213 ) zoom = 0.25f ;
	scl.x = w->scale.x * nlTan( DEG_ANG( cam_w[0].ang / 2.0f ) ) * zoom ;
	scl.y = w->scale.y * nlTan( DEG_ANG( cam_w[0].ang / 2.0f ) ) * zoom ;
	scl.z = 1.0f ;
	nlPushMatrix( NULL ) ;
	nlUnitMatrix() ;
	nlTranslateV( &pos ) ;
	if( w->disp_ang ){
		if( w->chr_dir ) nlRotateAZ( -w->disp_ang + 0x8000 ) ;
		else nlRotateAZ( -w->disp_ang ) ;
	} else if( w->chr_dir ) nlRotateAZ( 0x8000 ) ;
	if( w->draw_type & OBJ_ROT_Y ) nlRotateAY( DEG_ANG( w->rot.y ) ) ;
	if( w->draw_type & OBJ_ROT_X ) nlRotateAX( DEG_ANG( w->rot.x ) ) ;
	nlScaleV( &scl ) ;
	obj_fade_set( w ) ;
	nlObjPut( w->obj ) ;
	nlPopMatrix( 1 ) ;
	Sys->sys_transnum ++ ;
	prio_z[w->obj_prio] -= 0.0625f ;
}

/****************************************************************/
/*			A white box over the screen, added to it			*/
/****************************************************************/
void flash_disp( void )
{
	nlDispStripCoordMode( 0 ) ;
	nlSetTrnslMode( 3, 0 ) ;
	nlDispStripTrnsl( 4, flash_vtx ) ;
	nlSetTrnslMode( 4, 5 ) ;
}

/*==============================================================*/
/*			A fighter's shadow: its picture turned over and		*/
/*			flattened on the floor, dark and see-through		*/
/*==============================================================*/
static void shadow_disp( PLAYER_WORK *w, Sint8 cd, VEC3 *pos, VEC3 *scl, Sint16 floor )
{
	int h ;
	VEC3 shd_pos ;
	VEC3 shd_scl ;

	h = ( w->xyz.y.w.h - floor ) / 3 ;
	spr_pos_get( w, w->xyz.x.w.h, floor - h, &shd_pos ) ;
	shd_pos.x = pos->x ;
	shd_scl = *scl ;
	shd_scl.y = 0.7f ;
	nlPushMatrix( 0 ) ;
	nlUnitMatrix() ;
	nlTranslateV( &shd_pos ) ;
	if( !w->chr_dir ) nlRotateAY( 0x8000 ) ;
	nlRotateAZ( 0x8000 ) ;
	if( w->disp_ang ) nlRotateAZ( w->disp_ang ) ;
	nlScaleV( &shd_scl ) ;
	char_disp( &char_data[draw_bank( w, cd )], w->spr_no, w->obj_color, 0x40000000 ) ;
	nlPopMatrix( 1 ) ;
}

/****************************************************************/
/*			A box over the screen in colour col					*/
/****************************************************************/
void box_disp( Uint32 col )
{
	int i ;

	nlDispStripCoordMode( 0 ) ;
	for( i = 0 ; i < 4 ; i ++ ) box_vtx[i].col = col ;
	nlDispStripTrnsl( 4, box_vtx ) ;
}

/*==============================================================*/
/*	End of File.												*/
/*==============================================================*/
/* "obj_disp.c" End of File	*/
