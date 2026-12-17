/* The select's models: the backdrop, each side's panel of grooves and members, the stage's picture
   and the rest, each a work of list 5 set from a table and moved by the select's steps. */
#include "system.h"
#include "work.h"
#include "player.h"
#include "select.h"

static void sel_item00( PLAYER_WORK *w ) ;
static void sel_item01( PLAYER_WORK *w ) ;
static void sel_item02( PLAYER_WORK *w ) ;
static void sel_item03( PLAYER_WORK *w ) ;
static void sel_item04( PLAYER_WORK *w ) ;
static void sel_item05( PLAYER_WORK *w ) ;

/* the backdrop's light: what each step adds to its angle */
static const Sint8 sel_back_spd[16] = { 2, 5, 4, 2, 3, 5, 4, 3, 2, 5, 4, 3, 3, 5, 2, 3 } ;
/* the first model of each backdrop's animation */
static const Sint8 sel_back_model[4] = { 0, 1, 1, 1 } ;

/* the panels' works: model, kind, place, and its turn, side and table in sel_obj1_on */
static const Uint8 sel_obj1_tbl[] = {
	17, 0, 0, 0, 0, 0, 0, 0,
	17, 0, 1, 0, 1, 0, 0, 0,
	24, 1, 2, 0, 0, 0, 0, 0,
	25, 1, 3, 2, 0, 0, 0, 0,
	26, 1, 4, 4, 0, 0, 0, 0,
	27, 1, 5, 6, 0, 0, 0, 0,
	28, 1, 6, 8, 0, 0, 0, 0,
	29, 1, 7, 1, 0, 0, 0, 0,
	30, 1, 8, 3, 0, 0, 0, 0,
	31, 1, 9, 5, 0, 0, 0, 0,
	32, 1, 10, 7, 0, 0, 0, 0,
	33, 1, 11, 0, 0, 1, 0, 0,
	34, 1, 12, 2, 0, 0, 0, 0,
	35, 1, 13, 4, 0, 0, 0, 0,
	36, 1, 14, 6, 0, 0, 0, 0,
	37, 1, 15, 8, 0, 1, 0, 0,
	38, 1, 16, 1, 0, 0, 0, 0,
	39, 1, 17, 3, 0, 0, 0, 0,
	40, 1, 18, 5, 0, 0, 0, 0,
	41, 1, 19, 7, 0, 0, 0, 0,
	42, 1, 20, 2, 0, 0, 0, 0,
	43, 1, 21, 4, 0, 0, 0, 0,
	44, 1, 22, 6, 0, 0, 0, 0,
	45, 1, 23, 2, 1, 0, 0, 0,
	46, 1, 24, 4, 1, 0, 0, 0,
	47, 1, 25, 6, 1, 0, 0, 0,
	48, 1, 26, 1, 1, 0, 0, 0,
	49, 1, 27, 3, 1, 0, 0, 0,
	50, 1, 28, 5, 1, 0, 0, 0,
	51, 1, 29, 7, 1, 0, 0, 0,
	52, 1, 30, 0, 1, 1, 0, 0,
	53, 1, 31, 2, 1, 0, 0, 0,
	54, 1, 32, 4, 1, 0, 0, 0,
	55, 1, 33, 6, 1, 0, 0, 0,
	56, 1, 34, 8, 1, 1, 0, 0,
	57, 1, 35, 1, 1, 0, 0, 0,
	58, 1, 36, 3, 1, 0, 0, 0,
	59, 1, 37, 5, 1, 0, 0, 0,
	60, 1, 38, 7, 1, 0, 0, 0,
	61, 1, 39, 0, 1, 0, 0, 0,
	62, 1, 40, 2, 1, 0, 0, 0,
	63, 1, 41, 4, 1, 0, 0, 0,
	64, 1, 42, 6, 1, 0, 0, 0,
	65, 1, 43, 8, 1, 0, 0, 0,
	19, 2, 44, 0, 0, 0, 0, 0,
	66, 3, 45, 10, 0, 0, 0, 0,
	67, 3, 46, 12, 0, 1, 0, 0,
	68, 3, 47, 14, 0, 2, 0, 0,
	69, 3, 48, 10, 0, 3, 0, 0,
	70, 3, 49, 11, 0, 4, 0, 0,
	71, 3, 50, 13, 0, 5, 0, 0,
	72, 3, 51, 15, 0, 6, 0, 0,
	73, 3, 52, 10, 0, 7, 0, 0,
	74, 3, 53, 12, 0, 8, 0, 0,
	75, 3, 54, 14, 0, 9, 0, 0,
	76, 3, 55, 10, 1, 7, 0, 0,
	77, 3, 56, 12, 1, 8, 0, 0,
	78, 3, 57, 14, 1, 9, 0, 0,
	79, 3, 58, 10, 1, 3, 0, 0,
	80, 3, 59, 11, 1, 4, 0, 0,
	81, 3, 60, 13, 1, 5, 0, 0,
	82, 3, 61, 15, 1, 6, 0, 0,
	83, 3, 62, 10, 1, 0, 0, 0,
	84, 3, 63, 12, 1, 1, 0, 0,
	85, 3, 64, 14, 1, 2, 0, 0,
	20, 4, 65, 20, 0, 0, 0, 0,
	21, 4, 66, 21, 1, 0, 0, 0,
	22, 5, 67, 22, 0, 0, 0, 0,
	23, 5, 68, 23, 1, 0, 0, 0,
	102, 6, 69, 24, 0, 0, 0, 0,
	102, 6, 70, 24, 1, 0, 0, 0,
} ;
/* the frames a groove's or member's light waits */
static const Uint8 sel_obj1_wait[32] = {
	1, 4, 7, 10, 13, 16, 19, 22, 25, 0, 0, 4, 8, 12, 16, 20,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
} ;
/* the turns of the two works of kind 0 */
static const VEC3 sel_obj1_rot[2] = {
	{ 0.0f, 0.0f, 0.0f },
	{ 180.0f, 180.0f, 0.0f },
} ;
/* where each work comes from, and where it goes */
static const VEC3 sel_obj1_pos0[71] = {
	{ -24.75f, 0.0f, -39.5f },
	{ 24.75f, 2.5f, -39.5f },
	{ -67.44f, 23.075f, -39.25f },
	{ -67.44f, 12.163f, -39.25f },
	{ -67.44f, 1.25f, -39.25f },
	{ -67.44f, -9.663f, -39.25f },
	{ -67.44f, -20.58f, -39.25f },
	{ -61.98f, 17.6189f, -39.25f },
	{ -61.98f, 6.706f, -39.25f },
	{ -61.98f, -4.2063f, -39.25f },
	{ -61.98f, -15.1189f, -39.25f },
	{ -56.52f, 23.0752f, -39.25f },
	{ -56.52f, 12.1626f, -39.25f },
	{ -56.52f, 1.25f, -39.25f },
	{ -56.52f, -9.6626f, -39.25f },
	{ -56.52f, -20.58f, -39.25f },
	{ -51.07f, 17.6189f, -39.25f },
	{ -51.07f, 6.706f, -39.25f },
	{ -51.07f, -4.2063f, -39.25f },
	{ -51.07f, -15.1189f, -39.25f },
	{ -45.61f, 12.1626f, -39.25f },
	{ -45.61f, 1.25f, -39.25f },
	{ -45.61f, -9.6626f, -39.25f },
	{ 45.61f, 12.1626f, -39.25f },
	{ 45.61f, 1.25f, -39.25f },
	{ 45.61f, -9.663f, -39.25f },
	{ 51.07f, 17.6189f, -39.25f },
	{ 51.07f, 6.706f, -39.25f },
	{ 51.07f, -4.2063f, -39.25f },
	{ 51.07f, -15.1189f, -39.25f },
	{ 56.52f, 23.0752f, -39.25f },
	{ 56.52f, 12.1626f, -39.25f },
	{ 56.52f, 1.25f, -39.25f },
	{ 56.52f, -9.663f, -39.25f },
	{ 56.52f, -20.58f, -39.25f },
	{ 61.98f, 17.6189f, -39.25f },
	{ 61.98f, 6.706f, -39.25f },
	{ 61.98f, -4.2063f, -39.25f },
	{ 61.98f, -15.1189f, -39.25f },
	{ 67.44f, 23.0752f, -39.25f },
	{ 67.44f, 12.1626f, -39.25f },
	{ 67.44f, 1.25f, -39.25f },
	{ 67.44f, -9.663f, -39.25f },
	{ 67.44f, -20.579f, -39.25f },
	{ 0.0f, 20.856f, -43.0f },
	{ -31.794f, 12.163f, -39.24f },
	{ -31.794f, 1.25f, -39.24f },
	{ -31.794f, -9.663f, -39.24f },
	{ -26.337f, 17.619f, -39.24f },
	{ -26.337f, 6.706f, -39.24f },
	{ -26.337f, -4.206f, -39.24f },
	{ -26.337f, -15.119f, -39.24f },
	{ -20.881f, 12.163f, -39.24f },
	{ -20.881f, 1.25f, -39.24f },
	{ -20.881f, -9.663f, -39.24f },
	{ 20.881f, 12.163f, -39.24f },
	{ 20.881f, 1.25f, -39.24f },
	{ 20.881f, -9.663f, -39.24f },
	{ 26.337f, 17.619f, -39.24f },
	{ 26.337f, 6.706f, -39.24f },
	{ 26.337f, -4.206f, -39.24f },
	{ 26.337f, -15.119f, -39.24f },
	{ 31.794f, 12.163f, -39.24f },
	{ 31.794f, 1.25f, -39.24f },
	{ 31.794f, -9.663f, -39.24f },
	{ -12.0f, 0.0f, 0.0f },
	{ 12.0f, 0.0f, 0.0f },
	{ -12.0f, 0.0f, 0.0f },
	{ 12.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f },
	{ 0.0f, 2.5f, 0.0f },
} ;
static const VEC3 sel_obj1_pos1[71] = {
	{ 0.0f, 0.0f, -39.5f },
	{ 0.0f, 2.5f, -39.5f },
	{ -42.706f, 23.075f, -39.25f },
	{ -42.71f, 12.163f, -39.25f },
	{ -42.71f, 1.25f, -39.25f },
	{ -42.71f, -9.663f, -39.25f },
	{ -42.71f, -20.58f, -39.25f },
	{ -37.25f, 17.6189f, -39.25f },
	{ -37.25f, 6.706f, -39.25f },
	{ -37.25f, -4.2063f, -39.25f },
	{ -37.25f, -15.1189f, -39.25f },
	{ -31.7937f, 23.0752f, -39.25f },
	{ -31.7937f, 12.1626f, -39.25f },
	{ -31.7937f, 1.25f, -39.25f },
	{ -31.7937f, -9.6626f, -39.25f },
	{ -31.7937f, -20.58f, -39.25f },
	{ -26.3374f, 17.6189f, -39.25f },
	{ -26.3374f, 6.706f, -39.25f },
	{ -26.3374f, -4.2063f, -39.25f },
	{ -26.3374f, -15.1189f, -39.25f },
	{ -20.8811f, 12.1626f, -39.25f },
	{ -20.8811f, 1.25f, -39.25f },
	{ -20.8811f, -9.6626f, -39.25f },
	{ 20.88f, 12.1626f, -39.25f },
	{ 20.88f, 1.25f, -39.25f },
	{ 20.88f, -9.663f, -39.25f },
	{ 26.34f, 17.6189f, -39.25f },
	{ 26.34f, 6.706f, -39.25f },
	{ 26.34f, -4.2063f, -39.25f },
	{ 26.34f, -15.1189f, -39.25f },
	{ 31.79f, 23.0752f, -39.25f },
	{ 31.79f, 12.1626f, -39.25f },
	{ 31.79f, 1.25f, -39.25f },
	{ 31.79f, -9.663f, -39.25f },
	{ 31.79f, -20.58f, -39.25f },
	{ 37.25f, 17.6189f, -39.25f },
	{ 37.25f, 6.706f, -39.25f },
	{ 37.25f, -4.2063f, -39.25f },
	{ 37.25f, -15.1189f, -39.25f },
	{ 42.71f, 23.0752f, -39.25f },
	{ 42.71f, 12.1626f, -39.25f },
	{ 42.71f, 1.25f, -39.25f },
	{ 42.71f, -9.663f, -39.25f },
	{ 42.71f, -20.579f, -39.25f },
	{ 0.0f, 20.856f, -43.0f },
	{ -31.794f, 12.163f, -39.24f },
	{ -31.794f, 1.25f, -39.24f },
	{ -31.794f, -9.663f, -39.24f },
	{ -26.337f, 17.619f, -39.24f },
	{ -26.337f, 6.706f, -39.24f },
	{ -26.337f, -4.206f, -39.24f },
	{ -26.337f, -15.119f, -39.24f },
	{ -20.881f, 12.163f, -39.24f },
	{ -20.881f, 1.25f, -39.24f },
	{ -20.881f, -9.663f, -39.24f },
	{ 20.881f, 12.163f, -39.24f },
	{ 20.881f, 1.25f, -39.24f },
	{ 20.881f, -9.663f, -39.24f },
	{ 26.337f, 17.619f, -39.24f },
	{ 26.337f, 6.706f, -39.24f },
	{ 26.337f, -4.206f, -39.24f },
	{ 26.337f, -15.119f, -39.24f },
	{ 31.794f, 12.163f, -39.24f },
	{ 31.794f, 1.25f, -39.24f },
	{ 31.794f, -9.663f, -39.24f },
	{ 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f },
	{ 0.0f, 2.5f, 0.0f },
} ;
/* the scroll of the groove bar's texture, by groove */
static const Float sel_obj1_scroll[8] = { 0.0f, 0.140625f, 0.28125f, 0.421875f, 0.5625f, 0.703125f, 0.84375f, 0.84375f } ;
/* whether a work shows, by groove */
static const Uint8 sel_obj1_on[10][8] = {
	{ 0, 0, 0, 1, 1, 1, 0, 1 },
	{ 0, 0, 0, 0, 1, 0, 0, 1 },
	{ 1, 0, 1, 1, 0, 0, 0, 1 },
	{ 1, 1, 1, 0, 0, 0, 0, 1 },
	{ 0, 0, 1, 1, 1, 1, 0, 1 },
	{ 1, 1, 0, 0, 1, 0, 0, 1 },
	{ 0, 1, 0, 0, 1, 1, 0, 1 },
	{ 1, 0, 0, 0, 0, 0, 0, 1 },
	{ 1, 1, 0, 1, 1, 0, 0, 1 },
	{ 0, 0, 0, 1, 0, 0, 0, 1, }
} ;
/* the shake of a member's light, by frame */
static const Float sel_obj1_shake[4][2] = {
	{ -0.109375f, -0.109375f },
	{ 0.109375f, 0.109375f },
	{ -0.109375f, 0.109375f },
	{ 0.109375f, -0.109375f },
} ;
/* the grooves' works: model, kind, place and side */
static const Uint8 sel_obj2_tbl[] = {
	92, 8, 0, 0,
	92, 8, 0, 1,
	104, 9, 0, 0,
	104, 9, 0, 1,
	86, 0, 0, 0,
	87, 1, 0, 0,
	88, 2, 0, 0,
	89, 3, 0, 0,
	90, 4, 0, 0,
	91, 5, 0, 0,
} ;
/* and with eight grooves */
static const Uint8 sel_obj2_tbl8[] = {
	92, 8, 0, 0,
	92, 8, 0, 1,
	104, 9, 0, 0,
	104, 9, 0, 1,
	94, 0, 0, 0,
	95, 1, 0, 0,
	96, 2, 0, 0,
	97, 3, 0, 0,
	98, 4, 0, 0,
	99, 5, 0, 0,
	100, 6, 0, 0,
	101, 7, 0, 0,
} ;
/* the grooves' names' places, and the marks' by the groove chosen */
static const VEC3 sel_obj2_pos0[6] = {
	{ -0.664f, 4.6f, -13.0f },
	{ -0.664f, 2.8f, -13.0f },
	{ -0.664f, 1.0f, -13.0f },
	{ -0.664f, -0.8f, -13.0f },
	{ -0.664f, -2.6f, -13.0f },
	{ -0.664f, -4.4f, -13.0f },
} ;
/* with the edited grooves */
static const VEC3 sel_obj2_pos0_8[8] = {
	{ -0.598f, 4.865f, -13.0f },
	{ -0.598f, 3.49f, -13.0f },
	{ -0.598f, 2.115f, -13.0f },
	{ -0.598f, 0.74f, -13.0f },
	{ -0.598f, -0.635f, -13.0f },
	{ -0.598f, -2.01f, -13.0f },
	{ -0.598f, -3.385f, -13.0f },
	{ -0.598f, -4.76f, -13.0f },
} ;
static const VEC3 sel_obj2_pos1[6] = {
	{ 0.0f, 4.7f, -13.1f },
	{ 0.0f, 2.9f, -13.1f },
	{ 0.0f, 1.1f, -13.1f },
	{ 0.0f, -0.7f, -13.1f },
	{ 0.0f, -2.5f, -13.1f },
	{ 0.0f, -4.3f, -13.1f },
} ;
/* with the edited grooves */
static const VEC3 sel_obj2_pos1_8[8] = {
	{ 0.0f, 4.95f, -13.1f },
	{ 0.0f, 3.55f, -13.1f },
	{ 0.0f, 2.15f, -13.1f },
	{ 0.0f, 0.75f, -13.1f },
	{ 0.0f, -0.65f, -13.1f },
	{ 0.0f, -2.0f, -13.1f },
	{ 0.0f, -3.425f, -13.1f },
	{ 0.0f, -4.755f, -13.1f },
} ;
/* the frames each waits before it moves */
static const Uint8 sel_obj2_wait[16] = { 74, 76, 78, 80, 82, 84, 86, 88, 74, 76, 78, 80, 82, 84, 86, 88 } ;
/* each groove's colour */
static const VEC3 sel_obj2_col[8] = {
	{ 0.149f, 1.0f, 0.0f },
	{ 0.0f, 0.823f, 1.0f },
	{ 0.0f, 1.0f, 0.749f },
	{ 0.764f, 0.427f, 1.0f },
	{ 0.98f, 1.0f, 0.098f },
	{ 1.0f, 0.047f, 0.047f },
	{ 0.7f, 0.7f, 0.7f },
	{ 0.7f, 0.7f, 0.7f },
} ;
/* the groove frames' places, first and last */
static const VEC3 sel_obj3_pos0[4] = {
	{ -0.5f, 0.5f, 1.0f },
	{ 0.5f, 0.5f, 1.0f },
	{ -0.5f, 0.5f, 1.0f },
	{ 0.5f, 0.5f, 1.0f },
} ;
static const VEC3 sel_obj3_pos1[4] = {
	{ -4.0f, 4.0f, -11.0f },
	{ 4.0f, 4.0f, -11.0f },
	{ -4.0f, 4.0f, -11.0f },
	{ 4.0f, 4.0f, -11.0f },
} ;
/* with the edited grooves */
static const VEC3 sel_obj3_pos1_8[4] = {
	{ -4.0f, 4.25f, -11.0f },
	{ 4.0f, 4.25f, -11.0f },
	{ -4.0f, 4.25f, -11.0f },
	{ 4.0f, 4.25f, -11.0f },
} ;
/* and their heights, by the groove */
static const Float sel_obj3_y[6] = {
	4.0f, 2.5f, 0.9f, -0.65f, -2.2f, -3.75f,
} ;
/* with the edited grooves */
static const Float sel_obj3_y_8[8] = {
	4.25f, 3.05f, 1.9f, 0.75f, -0.4f, -1.55f, -2.7f, -3.85f,
} ;
/* and their colours */
static const VEC3 sel_obj3_col[4] = {
	{ 1.0f, 0.168f, 0.0f },
	{ 0.078f, 0.294f, 1.0f },
	{ 1.0f, 0.168f, 0.0f },
	{ 0.0f, 0.2f, 0.86f },
} ;
/* the clock's works: model, kind, place and side */
static const Uint8 sel_obj4_tbl[] = {
	4, 0, 0, 0,
	7, 1, 1, 0,
	7, 2, 2, 0,
	7, 3, 3, 0,
	5, 4, 4, 0,
	6, 4, 5, 1,
} ;
/* the clock's figures' places */
static const VEC3 sel_obj4_pos[9] = {
	{ 0.0f, 0.0f, 0.0f },
	{ 1.35f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f },
	{ -1.35f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f },
	{ -1.35f, 0.0f, 0.0f },
	{ -2.7f, 0.0f, 0.0f },
} ;
/* the stage select's clock */
static const Uint8 sel_obj6_tbl[] = {
	5, 0, 0, 0,
	16, 1, 6, 0,
	16, 2, 7, 0,
	16, 3, 8, 0,
} ;
/* the title's models */
static const Uint8 sel_obj7_tbl[] = {
	2, 1, 0, 0,
	2, 2, 0, 0,
	3, 0, 0, 0,
} ;
/* the marks' heights, by the groove chosen */
static const Float sel_obj2_y[6] = {
	4.475f, 2.73f, 0.985f, -0.76f, -2.505f, -4.25f,
} ;
/* with the edited grooves */
static const Float sel_obj2_y_8[8] = {
	4.7f, 3.375f, 2.05f, 0.725f, -0.6f, -1.925f, -3.25f, -4.575f,
} ;

static const Uint8 *sel_obj1_on_tbl[10] = {
	sel_obj1_on[0], sel_obj1_on[1], sel_obj1_on[2], sel_obj1_on[3], sel_obj1_on[4],
	sel_obj1_on[5], sel_obj1_on[6], sel_obj1_on[7], sel_obj1_on[8], sel_obj1_on[9],
} ;

#if defined( HOST_PORT ) && defined( TARGET_DC )	/* the port's list is the eight-row one always (dc/sel_side.c) */
#define SEL_EIGHT	1
extern Sint8 mix_list[2] ;
extern Sint8 arc_cur[2], mix_scroll ;	/* each side's entry in the list, and the first entry shown */
extern Sint8 ex_new[2] ;				/* a side's EX groove changed: the groove number may not have */
extern EDIT_GROOVE ex_was[2] ;
#define SEL_GROOVES	( Sys->edit_groove_flag ? 8 : 6 )	/* the rows with a name of their own */
/* the row a side is on as the list stands, MIXED GROOVE the one after the grooves */
#define SEL_ROW( side )	( arc_cur[side] - mix_scroll )
#define SEL_SEEN( r )	( ( r ) >= 0 && ( r ) < 8 )
#define SEL_AT( side )	( SEL_ROW( side ) < 0 ? 0 : SEL_ROW( side ) > 7 ? 7 : SEL_ROW( side ) )	/* kept on the list */
#else
#define SEL_EIGHT	Sys->edit_groove_flag
#define SEL_AT( side )	( player_work[side].groove )
#endif

#if defined( HOST_PORT ) && defined( TARGET_DC )
extern Sint8 ex_new[2] ;	/* a side's EX groove changed this frame (dc/sel_side.c) */
#define SEL_EX_NEW( w )	ex_new[( w )->pl_type]
#else
#define SEL_EX_NEW( w )	0
#endif
#define SEL_NOP()	do { } while( 0 )	/* a statement Capcom's source had here, empty in this build */

#ifdef TARGET_DC
/* the edited groove a panel shows (groove 6 or 7), and whether a groove is an edited one */
#define SEL_EDIT( w )	CS_Groove_Work[( w )->id - 6]
#define SEL_IS_EDIT( g )	( ( g ) == 6 || ( g ) == 7 )
/* a panel set from that groove's ability on its row: its light; its height leaving the old groove
   and coming to the new one, or both; and its last height and light */
#define SEL_EDIT_ON( w, f )	( w )->in_screen = SEL_EDIT( w ).f
#define SEL_EDIT_OLD( w, f )	( w )->acc.y = SEL_EDIT( w ).f ; ( w )->scale.y = ( w )->acc.y ; ( w )->rate_gy = SEL_EDIT( w ).f
#define SEL_EDIT_NEW( w, f )	( w )->spd.y = SEL_EDIT( w ).f ; ( w )->rate_gy |= SEL_EDIT( w ).f
#define SEL_EDIT_BOTH( w, f )	SEL_EDIT_OLD( w, f ) ; ( w )->id = player_work[( w )->pl_type].groove ; SEL_EDIT_NEW( w, f )
#define SEL_EDIT_END( w, f )	( w )->scale.y = SEL_EDIT( w ).f ; ( w )->in_screen = SEL_EDIT( w ).f
#endif

/****************************************************************/
/*			The backdrop's three models							*/
/****************************************************************/
void sel_item00_set( void )
{
	PLAYER_WORK *w ;
	int i ;

	for( i = 2 ; i >= 0 ; i -- ){
		if( ( w = Pull_work( NULL, 5, 0 ) ) == NULL ) return ;
		w->jmp_addr = sel_item00 ;
		w->type = i ;
		w->obj_no = i ;
		w->obj = common_head->obj[( Sint16 )i] ;	/* the model, by its number as obj_no holds it */
	}
}

/****************************************************************/
/*			Nothing calls this one: two more of the				*/
/*			backdrop's models									*/
/****************************************************************/
void net_item00_set( void )
{
	PLAYER_WORK *w ;

	if( ( w = Pull_work( NULL, 5, 0 ) ) == NULL ) return ;
	w->jmp_addr = sel_item00 ;
	w->type = 0 ;
	w->obj_no = 0 ;
	w->obj = common_head->obj[0] ;
	if( ( w = Pull_work( NULL, 5, 0 ) ) == NULL ) return ;
	w->jmp_addr = sel_item00 ;
	w->type = 3 ;
	w->obj_no = 1 ;
	w->obj = common_head->obj[1] ;
}

/****************************************************************/
/*			The panels' grooves, members and lights				*/
/****************************************************************/
void sel_item01_set( void )
{
	PLAYER_WORK *w ;
	const Uint8 *p ;
	int i ;

	p = sel_obj1_tbl ;
	for( i = 0 ; i < 71 ; i ++ ){
		if( ( w = Pull_work( NULL, 5, 1 ) ) == NULL ) return ;
		w->jmp_addr = sel_item01 ;
		/* a model's bytes, here and in the other tables: dir its model, type its routine, type0 its place, id a common model or a groove shown */
		w->dir = *p ++ ;
		w->obj_no = w->dir ;
		w->obj = scene_head->obj[w->dir] ;
		w->type = *p ++ ;
		w->type0 = *p ++ ;
		w->id = *p ++ ;
		w->pl_type = *p ++ ;
		w->pl_color = *p ++ ;
		p += 2 ;
	}
}

/****************************************************************/
/*			The grooves' names and each side's mark				*/
/****************************************************************/
void sel_item02_set( void )
{
	PLAYER_WORK *w ;
	const Uint8 *p ;
	int i ;
#ifdef TARGET_DC
	int n ;

	if( !SEL_EIGHT ){
		p = sel_obj2_tbl ;
		n = 10 ;
	} else {
		p = sel_obj2_tbl8 ;
		n = 12 ;
	}
	for( i = 0 ; i < n ; i ++ ){
#else

	p = sel_obj2_tbl ;
	for( i = 0 ; i < 10 ; i ++ ){
#endif
		if( ( w = Pull_work( NULL, 5, 1 ) ) == NULL ) return ;
		w->jmp_addr = sel_item02 ;
		w->dir = *p ++ ;
		w->obj_no = w->dir ;
		w->obj = scene_head->obj[w->dir] ;
		w->type = *p ++ ;
		w->type0 = *p ++ ;
		w->pl_type = *p ++ ;
	}
}

/****************************************************************/
/*			Each side's groove's frames							*/
/****************************************************************/
void sel_item03_set( void )
{
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < 4 ; i ++ ){
		if( ( w = Pull_work( NULL, 5, 1 ) ) == NULL ) return ;
		w->jmp_addr = sel_item03 ;
		if( i < 2 ){
			w->obj_no = 18 ;
			w->obj = scene_head->obj[18] ;
		} else {
			w->obj_no = 103 ;
			w->obj = scene_head->obj[103] ;
		}
		w->type = i ;
	}
}

/****************************************************************/
/*			The clock's figures									*/
/****************************************************************/
void sel_item04_set( void )
{
	PLAYER_WORK *w ;
	const Uint8 *p ;
	int i ;

	p = sel_obj4_tbl ;
	for( i = 0 ; i < 6 ; i ++ ){
		if( ( w = Pull_work( NULL, 5, 1 ) ) == NULL ) return ;
		w->jmp_addr = sel_item04 ;
		w->dir = *p ++ ;
		w->obj_no = w->dir ;
		w->obj = scene_head->obj[w->dir] ;
		w->type = *p ++ ;
		w->type0 = *p ++ ;
		w->pl_type = *p ++ ;
	}
}

/****************************************************************/
/*			The stage select's clock							*/
/****************************************************************/
void sel_item14_set( void )
{
	PLAYER_WORK *w ;
	const Uint8 *p ;
	int i ;

	p = sel_obj6_tbl ;
	for( i = 0 ; i < 4 ; i ++ ){
		if( ( w = Pull_work( NULL, 5, 1 ) ) == NULL ) return ;
		w->jmp_addr = sel_item04 ;
		w->dir = *p ++ ;
		w->obj_no = w->dir ;
		w->obj = scene_head->obj[w->dir] ;
		w->type = *p ++ ;
		w->type0 = *p ++ ;
		w->pl_type = *p ++ ;
	}
}

/****************************************************************/
/*			The title's models									*/
/****************************************************************/
void sel_item05_set( void )
{
	PLAYER_WORK *w ;
	const Uint8 *p ;
	int i ;

	p = sel_obj7_tbl ;
	for( i = 0 ; i < 3 ; i ++ ){
		if( ( w = Pull_work( NULL, 5, 1 ) ) == NULL ) return ;
		w->jmp_addr = sel_item05 ;
		w->dir = *p ++ ;
		w->obj_no = w->dir ;
		w->obj = scene_head->obj[w->dir] ;
		w->type = *p ++ ;
		w->type0 = *p ++ ;
		w->pl_type = *p ++ ;
	}
}

/*==============================================================*/
/*			A backdrop's model: lit up and down, and			*/
/*			animated												*/
/*==============================================================*/
static void sel_item00( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		w->timer1 = w->timer0 = 0 ;
		w->utimer = 0 ;
		w->id = 0 ;
		w->rate_gy = 0 ;
		switch( w->type ){
		case 1:
			w->draw_type = OBJ_TRNSL ;
			w->col.a = 1.0f ;
			w->timer1 = 1 ;
			break ;
		case 2:
			w->draw_type = OBJ_TRNSL ;
			w->col.a = 0.5f ;
			w->timer0 = 4 ;
			w->pos.z -= 0.05f ;
			break ;
		}
		w->draw_type |= OBJ_FADE ;
		w->col.r = 1.0f ;
		w->col.g = 1.0f ;
		w->col.b = 1.0f ;
		if( w->type == 0 ){
			w->draw_type |= OBJ_POS ;
			w->pos.x = -4.963f ;
			w->pos.y = -14.49f ;
			w->pos.z = -1000.0f ;
		} else if( w->type <= 7 ){
			w->draw_type |= OBJ_POS ;
			w->pos.x = -4.963f ;
			w->pos.y = -446.16f ;
			w->pos.z = -999.0f ;
		}
		break ;
	case 1:
		switch( w->type ){
		case 1:
		case 2:
			if( ++ w->timer0 >= 7 ){
				w->timer0 = 0 ;
				if( ++ w->timer1 >= 60 ) w->timer1 = 0 ;
				w->id = ( Uint8 )( sel_back_model[w->type] + w->timer1 % 6 ) ;
				w->obj_no = w->id ;
				w->obj = common_head->obj[w->id] ;
			}
			break ;
		case 3:
			if( ++ w->timer0 < 8 ) break ;
			w->timer0 = 0 ;
			if( ++ w->timer1 >= 60 ) w->timer1 = 0 ;
			w->id = sel_back_model[w->type] + w->timer1 % 6 ;
			w->obj_no = w->id ;
			w->obj = common_head->obj[w->id] ;
			break ;
		}
		w->rate_gy += sel_back_spd[w->utimer] ;
		if( w->rate_gy >= 90 ){
			if( ++ w->utimer >= 15 ) w->utimer = 0 ;
			w->rate_gy = 0 ;
		}
		w->col.r = 0.1f * nlSin( ( Sint32 )( w->rate_gy * 262144.0f / 360.0f + 0.5f ) & 0xffff ) + 0.9f ;
		w->col.g = w->col.r ;
		w->col.b = w->col.r ;
		break ;
	case 2:
		break ;
	}
}

/*==============================================================*/
/*			A panel's work: slid in, then lit by its side's		*/
/*			groove and choice									*/
/*==============================================================*/
static void sel_item01( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->pos.x = sel_obj1_pos0[w->type0].x ;
		w->pos.y = sel_obj1_pos0[w->type0].y ;
		w->pos.z = sel_obj1_pos0[w->type0].z ;
		switch( w->type ){
		case 0:
			if( SelectWork.sel_timer < 70 ) return ;
			w->spd.x = ( sel_obj1_pos1[w->type0].x - sel_obj1_pos0[w->type0].x ) / 30.0f ;
			w->spd.y = ( sel_obj1_pos1[w->type0].y - sel_obj1_pos0[w->type0].y ) / 30.0f ;
			w->spd.z = ( sel_obj1_pos1[w->type0].z - sel_obj1_pos0[w->type0].z ) / 30.0f ;
			if( ( w->rot.x = sel_obj1_rot[w->type0].x ) != 0.0f ) w->draw_type |= OBJ_ROT_X ;
			if( ( w->rot.y = sel_obj1_rot[w->type0].y ) != 0.0f ) w->draw_type |= OBJ_ROT_Y ;
			if( ( w->rot.z = sel_obj1_rot[w->type0].z ) != 0.0f ) w->draw_type |= OBJ_ROT_Z ;
			w->draw_type |= OBJ_POS ;
			w->draw_type |= OBJ_FADE ;
			w->col.r = 0.0f ;
			w->col.g = 0.0f ;
			w->col.b = 0.0f ;
			w->timer0 = 30 ;
			w->in_screen = 1 ;
			break ;
		case 1:
			if( SelectWork.sel_timer < 70 ) return ;
			w->spd.x = ( sel_obj1_pos1[w->type0].x - sel_obj1_pos0[w->type0].x ) / 30.0f ;
			w->spd.y = ( sel_obj1_pos1[w->type0].y - sel_obj1_pos0[w->type0].y ) / 30.0f ;
			w->spd.z = ( sel_obj1_pos1[w->type0].z - sel_obj1_pos0[w->type0].z ) / 30.0f ;
			w->draw_type |= OBJ_POS ;
			w->draw_type |= OBJ_SCALE ;
			w->scale.x = 1.0f ;
			w->scale.y = 0.0f ;
			w->scale.z = 1.0f ;
			w->rate_gy = 18 ;
			w->rate_gx = player_work[w->pl_type].groove ;
			w->obj_no = 93 ;
			w->obj = scene_head->obj[93] ;
			w->draw_type |= OBJ_UV_SCROLL ;
			w->scroll_u = 0.0f ;
			w->scroll_v = 0.0f ;
			w->timer1 = sel_obj1_wait[w->id] ;
			w->timer0 = 30 ;
			w->rate_y = ( Rnd() & 0x78 ) + 30 ;
			w->utimer = 0 ;
			w->in_screen = 1 ;
			break ;
		case 2:
			if( SelectWork.sel_timer < 120 ) return ;
			w->draw_type |= OBJ_POS ;
			w->draw_type |= OBJ_SCALE ;
			w->scale.x = 1.0f ;
			w->scale.y = 0.0f ;
			w->scale.z = 1.0f ;
			w->timer0 = 69 ;
			w->in_screen = 1 ;
			break ;
		case 3:
			if( SelectWork.sel_timer < 120 ) return ;
			if( !( SystemWork.sanka_flag & ( 1 << w->pl_type ) ) ){
				w->in_screen = 0 ;
				Push_work( w ) ;
				return ;
			}
			w->draw_type |= OBJ_POS ;
			w->draw_type |= OBJ_SCALE ;
			w->scale.x = 1.0f ;
			w->scale.y = 0.0f ;
			w->scale.z = 1.0f ;
			w->id = player_work[w->pl_type].groove ;
			w->timer0 = sel_obj1_wait[w->id] ;
#ifdef TARGET_DC
			if( SEL_IS_EDIT( w->id ) ){
				switch( w->pl_color ){
				case 0: SEL_EDIT_ON( w, run ) ; break ;
				case 1: SEL_EDIT_ON( w, gc_move ) ; break ;
				case 2: SEL_EDIT_ON( w, late_up ) ; break ;
				case 3: SEL_EDIT_ON( w, step ) ; break ;
				case 4: SEL_EDIT_ON( w, small_jump ) ; break ;
				case 5: SEL_EDIT_ON( w, roll ) ; break ;
				case 6: SEL_EDIT_ON( w, down_recover ) ; break ;
				case 7: SEL_EDIT_ON( w, air_guard ) ; break ;
				case 8: SEL_EDIT_ON( w, gc_attack ) ; break ;
				case 9: SEL_EDIT_ON( w, dodge ) ; break ;
				}
			}
			else
#endif
			w->in_screen = sel_obj1_on_tbl[w->pl_color][w->id] ;
			break ;
		case 4:
			if( SelectWork.sel_timer < 130 ) return ;
			w->draw_type |= OBJ_UV_SCROLL ;
			w->scroll_u = 0.0f ;
			w->scroll_v = 0.0f ;
			if( w->dir == 20 ) w->pl_type = 0 ;
			else w->pl_type = 1 ;
			w->timer1 = 0 ;
			w->spd.x = ( sel_obj1_pos1[w->type0].x - sel_obj1_pos0[w->type0].x ) / 10.0f ;
			w->spd.y = ( sel_obj1_pos1[w->type0].y - sel_obj1_pos0[w->type0].y ) / 10.0f ;
			w->spd.z = ( sel_obj1_pos1[w->type0].z - sel_obj1_pos0[w->type0].z ) / 10.0f ;
			w->draw_type |= OBJ_POS ;
			w->timer0 = 10 ;
			w->in_screen = 1 ;
			if( !( SystemWork.sanka_flag & ( 1 << w->pl_type ) ) ){
				w->in_screen = 0 ;
				Push_work( w ) ;
				return ;
			}
			break ;
		case 5:
			if( SelectWork.sel_timer < 130 ) return ;
			w->spd.x = ( sel_obj1_pos1[w->type0].x - sel_obj1_pos0[w->type0].x ) / 10.0f ;
			w->spd.y = ( sel_obj1_pos1[w->type0].y - sel_obj1_pos0[w->type0].y ) / 10.0f ;
			w->spd.z = ( sel_obj1_pos1[w->type0].z - sel_obj1_pos0[w->type0].z ) / 10.0f ;
			w->draw_type |= OBJ_POS ;
			w->timer0 = 10 ;
			w->in_screen = 1 ;
			if( !( SystemWork.sanka_flag & ( 1 << w->pl_type ) ) ){
				w->in_screen = 0 ;
				Push_work( w ) ;
				return ;
			}
			break ;
		case 6:
			if( w->pl_type ){
				w->draw_type |= OBJ_POS | OBJ_ROT_Z ;
				w->rot.z = 180.0f ;
			}
			if( !( SystemWork.sanka_flag & ( 1 << w->pl_type ) ) ){
				w->in_screen = 0 ;
				Push_work( w ) ;
				return ;
			}
			break ;
		}
		w->routine_0 ++ ;
		break ;
	case 1:
		switch( w->type ){
		case 0:
		case 1:
			switch( w->routine_1 ){
			case 0:
				if( -- w->timer0 <= 0 ){
					w->routine_1 ++ ;
					w->pos.x = sel_obj1_pos1[w->type0].x ;
					w->pos.y = sel_obj1_pos1[w->type0].y ;
					w->pos.z = sel_obj1_pos1[w->type0].z ;
					w->draw_type &= ~OBJ_SCALE ;
					if( w->type == 1 ) w->routine_1 = 98 ;
					if( !( SystemWork.sanka_flag & ( 1 << w->pl_type ) ) ) w->routine_1 = 99 ;
				} else {
					w->pos.x += w->spd.x ;
					w->pos.y += w->spd.y ;
					w->pos.z += w->spd.z ;
					if( w->draw_type & OBJ_SCALE ){
						if( w->timer1 <= 0 ){
							w->scale.y += 0.25f ;
							if( w->scale.y >= 1.0f ){
								w->scale.y = 1.0f ;
								w->draw_type &= ~OBJ_SCALE ;
							}
						} else w->timer1 -- ;
					}
				}
				break ;
			case 1:
				if( SelectWork.end_sel_pl & ( 1 << w->pl_type ) ){
					w->routine_1 ++ ;
					w->timer0 = 8 ;
					w->col.r = 1.0f ;
					w->col.g = 1.0f ;
					w->col.b = 1.0f ;
				}
				break ;
			case 2:
				if( -- w->timer0 <= 0 ){
					w->routine_1 ++ ;
					w->timer0 = 20 ;
				}
				break ;
			case 3:
				if( -- w->timer0 <= 0 ){
					w->routine_1 ++ ;
					w->col.r = 0.0f ;
					w->col.g = 0.0f ;
					w->col.b = 0.0f ;
				} else {
					w->col.r -= 0.05f ;
					w->col.g -= 0.05f ;
					w->col.b -= 0.05f ;
				}
				break ;
			case 98:
				if( w->rate_gx != player_work[w->pl_type].groove ){
					w->rate_gx = player_work[w->pl_type].groove ;
					w->rate_gy = 8 ;
					w->draw_type |= ( Uint32 )OBJ_UV_SCROLL ;
					w->obj_no = 93 ;
					w->obj = scene_head->obj[93] ;
				} else if( ++ w->utimer > w->rate_y && w->pl_color == 0 ){
					w->rate_y = ( Rnd() & 0x87 ) + 80 ;
					w->utimer = 0 ;
					w->rate_gy = 8 ;
					w->draw_type |= OBJ_UV_SCROLL ;
					w->obj_no = 93 ;
					w->obj = scene_head->obj[93] ;
				}
				break ;
			}
			if( w->type == 1 ){
				if( w->rate_gy ){
					if( -- w->rate_gy <= 0 ){
						w->rate_gy = 0 ;
						w->obj_no = w->dir ;
						w->obj = scene_head->obj[w->dir] ;
						w->draw_type &= ~OBJ_UV_SCROLL ;
						w->scroll_u = 0.0f ;
						w->scroll_v = 0.0f ;
					} else {
						w->scroll_u = sel_obj1_shake[SelectWork.sel_timer & 3][0] ;
						w->scroll_v = sel_obj1_shake[SelectWork.sel_timer & 3][1] ;
					}
				}
			}
			break ;
		case 2:
			switch( w->routine_1 ){
			case 0:
				w->scale.y += 0.125f ;
				if( w->scale.y >= 1.0f ){
					w->scale.y = 1.0f ;
					w->routine_1 ++ ;
					w->draw_type &= ~OBJ_SCALE ;
					if( w->type == 3 ){
						w->id = player_work[w->pl_type].groove ;
#ifdef TARGET_DC
						if( SEL_IS_EDIT( w->id ) ){
							switch( w->pl_color ){
							case 0: SEL_EDIT_ON( w, run ) ; break ;
							case 1: SEL_EDIT_ON( w, gc_move ) ; break ;
							case 2: SEL_EDIT_ON( w, late_up ) ; break ;
							case 3: SEL_EDIT_ON( w, step ) ; break ;
							case 4: SEL_EDIT_ON( w, small_jump ) ; break ;
							case 5: SEL_EDIT_ON( w, roll ) ; break ;
							case 6: SEL_EDIT_ON( w, down_recover ) ; break ;
							case 7: SEL_EDIT_ON( w, air_guard ) ; break ;
							case 8: SEL_EDIT_ON( w, gc_attack ) ; break ;
							case 9: SEL_EDIT_ON( w, dodge ) ; break ;
							}
						}
						else
#endif
						w->in_screen = sel_obj1_on_tbl[w->pl_color][w->id] ;
					}
				}
				break ;
			default:
				if( w->type == 3 && ( w->id != player_work[w->pl_type].groove || SEL_EX_NEW( w ) ) ){
					w->id = player_work[w->pl_type].groove ;
#ifdef TARGET_DC
					if( SEL_IS_EDIT( w->id ) ){
						switch( w->pl_color ){
						case 0: SEL_EDIT_ON( w, run ) ; break ;
						case 1: SEL_EDIT_ON( w, gc_move ) ; break ;
						case 2: SEL_EDIT_ON( w, late_up ) ; break ;
						case 3: SEL_EDIT_ON( w, step ) ; break ;
						case 4: SEL_EDIT_ON( w, small_jump ) ; break ;
						case 5: SEL_EDIT_ON( w, roll ) ; break ;
						case 6: SEL_EDIT_ON( w, down_recover ) ; break ;
						case 7: SEL_EDIT_ON( w, air_guard ) ; break ;
						case 8: SEL_EDIT_ON( w, gc_attack ) ; break ;
						case 9: SEL_EDIT_ON( w, dodge ) ; break ;
						}
					}
					else
#endif
					w->in_screen = sel_obj1_on_tbl[w->pl_color][w->id] ;
				}
				break ;
			}
			break ;
		case 3:
			switch( w->routine_1 ){
			case 0:
				w->scale.y += 0.125f ;
				if( w->scale.y >= 1.0f ){
					w->scale.y = 1.0f ;
					w->routine_1 ++ ;
					w->draw_type &= ~OBJ_SCALE ;
					w->id = player_work[w->pl_type].groove ;
#ifdef TARGET_DC
					if( SEL_IS_EDIT( w->id ) ){
						switch( w->pl_color ){
						case 0: SEL_EDIT_ON( w, run ) ; break ;
						case 1: SEL_EDIT_ON( w, gc_move ) ; break ;
						case 2: SEL_EDIT_ON( w, late_up ) ; break ;
						case 3: SEL_EDIT_ON( w, step ) ; break ;
						case 4: SEL_EDIT_ON( w, small_jump ) ; break ;
						case 5: SEL_EDIT_ON( w, roll ) ; break ;
						case 6: SEL_EDIT_ON( w, down_recover ) ; break ;
						case 7: SEL_EDIT_ON( w, air_guard ) ; break ;
						case 8: SEL_EDIT_ON( w, gc_attack ) ; break ;
						case 9: SEL_EDIT_ON( w, dodge ) ; break ;
						}
					}
					else
#endif
					w->in_screen = sel_obj1_on_tbl[w->pl_color][w->id] ;
				}
				break ;
			default:
				if( w->id != player_work[w->pl_type].groove || SEL_EX_NEW( w ) ){
#ifdef TARGET_DC
#ifdef HOST_PORT	/* one EX groove for another: the old heights from the one kept */
#define SEL_WAS( w, f )	( w )->acc.y = ex_was[( w )->pl_type].f ; ( w )->scale.y = ( w )->acc.y ; ( w )->rate_gy = ex_was[( w )->pl_type].f
					if( SEL_EX_NEW( w ) && SEL_IS_EDIT( w->id ) && w->id == player_work[w->pl_type].groove ){
						switch( w->pl_color ){
						case 0: SEL_WAS( w, run ) ; SEL_EDIT_NEW( w, run ) ; break ;
						case 1: SEL_WAS( w, gc_move ) ; SEL_EDIT_NEW( w, gc_move ) ; break ;
						case 2: SEL_WAS( w, late_up ) ; SEL_EDIT_NEW( w, late_up ) ; break ;
						case 3: SEL_WAS( w, step ) ; SEL_EDIT_NEW( w, step ) ; break ;
						case 4: SEL_WAS( w, small_jump ) ; SEL_EDIT_NEW( w, small_jump ) ; break ;
						case 5: SEL_WAS( w, roll ) ; SEL_EDIT_NEW( w, roll ) ; break ;
						case 6: SEL_WAS( w, down_recover ) ; SEL_EDIT_NEW( w, down_recover ) ; break ;
						case 7: SEL_WAS( w, air_guard ) ; SEL_EDIT_NEW( w, air_guard ) ; break ;
						case 8: SEL_WAS( w, gc_attack ) ; SEL_EDIT_NEW( w, gc_attack ) ; break ;
						case 9: SEL_WAS( w, dodge ) ; SEL_EDIT_NEW( w, dodge ) ; break ;
						}
					} else
#endif
					if( ( w->id == 6 && player_work[w->pl_type].groove == 7 )
					 || ( w->id == 7 && player_work[w->pl_type].groove == 6 ) ){
						switch( w->pl_color ){
						case 0: SEL_EDIT_BOTH( w, run ) ; break ;
						case 1: SEL_EDIT_BOTH( w, gc_move ) ; break ;
						case 2: SEL_EDIT_BOTH( w, late_up ) ; break ;
						case 3: SEL_EDIT_BOTH( w, step ) ; break ;
						case 4: SEL_EDIT_BOTH( w, small_jump ) ; break ;
						case 5: SEL_EDIT_BOTH( w, roll ) ; break ;
						case 6: SEL_EDIT_BOTH( w, down_recover ) ; break ;
						case 7: SEL_EDIT_BOTH( w, air_guard ) ; break ;
						case 8: SEL_EDIT_BOTH( w, gc_attack ) ; break ;
						case 9: SEL_EDIT_BOTH( w, dodge ) ; break ;
						}
					} else if( ( w->id == 6 && player_work[w->pl_type].groove != 7 )
					 || ( w->id == 7 && player_work[w->pl_type].groove != 6 ) ){
						switch( w->pl_color ){
						case 0: SEL_EDIT_OLD( w, run ) ; break ;
						case 1: SEL_EDIT_OLD( w, gc_move ) ; break ;
						case 2: SEL_EDIT_OLD( w, late_up ) ; break ;
						case 3: SEL_EDIT_OLD( w, step ) ; break ;
						case 4: SEL_EDIT_OLD( w, small_jump ) ; break ;
						case 5: SEL_EDIT_OLD( w, roll ) ; break ;
						case 6: SEL_EDIT_OLD( w, down_recover ) ; break ;
						case 7: SEL_EDIT_OLD( w, air_guard ) ; break ;
						case 8: SEL_EDIT_OLD( w, gc_attack ) ; break ;
						case 9: SEL_EDIT_OLD( w, dodge ) ; break ;
						}
						w->id = player_work[w->pl_type].groove ;
						w->spd.y = sel_obj1_on_tbl[w->pl_color][w->id] ;
						w->rate_gy |= sel_obj1_on_tbl[w->pl_color][w->id] ;
					} else if( ( w->id == 0 && player_work[w->pl_type].groove == 7 )
					 || ( w->id == 5 && player_work[w->pl_type].groove == 6 ) ){
						w->acc.y = sel_obj1_on_tbl[w->pl_color][w->id] ;
						w->scale.y = w->acc.y ;
						w->rate_gy = sel_obj1_on_tbl[w->pl_color][w->id] ;
						w->id = player_work[w->pl_type].groove ;
						switch( w->pl_color ){
						case 0: SEL_EDIT_NEW( w, run ) ; break ;
						case 1: SEL_EDIT_NEW( w, gc_move ) ; break ;
						case 2: SEL_EDIT_NEW( w, late_up ) ; break ;
						case 3: SEL_EDIT_NEW( w, step ) ; break ;
						case 4: SEL_EDIT_NEW( w, small_jump ) ; break ;
						case 5: SEL_EDIT_NEW( w, roll ) ; break ;
						case 6: SEL_EDIT_NEW( w, down_recover ) ; break ;
						case 7: SEL_EDIT_NEW( w, air_guard ) ; break ;
						case 8: SEL_EDIT_NEW( w, gc_attack ) ; break ;
						case 9: SEL_EDIT_NEW( w, dodge ) ; break ;
						}
					} else {
						w->acc.y = sel_obj1_on_tbl[w->pl_color][w->id] ;
						w->scale.y = w->acc.y ;
						w->rate_gy = sel_obj1_on_tbl[w->pl_color][w->id] ;
						w->id = player_work[w->pl_type].groove ;
						w->spd.y = sel_obj1_on_tbl[w->pl_color][w->id] ;
						w->rate_gy |= sel_obj1_on_tbl[w->pl_color][w->id] ;
					}
#else
					w->acc.y = sel_obj1_on_tbl[w->pl_color][w->id] ;
					w->scale.y = w->acc.y ;
					w->rate_gy = sel_obj1_on_tbl[w->pl_color][w->id] ;
					w->id = player_work[w->pl_type].groove ;
					w->spd.y = sel_obj1_on_tbl[w->pl_color][w->id] ;
					w->rate_gy |= sel_obj1_on_tbl[w->pl_color][w->id] ;
#endif
					w->in_screen = w->rate_gy ;
					if( w->in_screen ){
						w->routine_2 ++ ;
						w->draw_type |= OBJ_SCALE ;
						w->timer1 = 8 ;
					} else w->draw_type &= ~OBJ_SCALE ;
				}
				if( w->timer1 != 0 ){
					if( -- w->timer1 <= 0 ){
#ifdef TARGET_DC
						if( SEL_IS_EDIT( w->id ) ){
							switch( w->pl_color ){
							case 0: SEL_EDIT_END( w, run ) ; break ;
							case 1: SEL_EDIT_END( w, gc_move ) ; break ;
							case 2: SEL_EDIT_END( w, late_up ) ; break ;
							case 3: SEL_EDIT_END( w, step ) ; break ;
							case 4: SEL_EDIT_END( w, small_jump ) ; break ;
							case 5: SEL_EDIT_END( w, roll ) ; break ;
							case 6: SEL_EDIT_END( w, down_recover ) ; break ;
							case 7: SEL_EDIT_END( w, air_guard ) ; break ;
							case 8: SEL_EDIT_END( w, gc_attack ) ; break ;
							case 9: SEL_EDIT_END( w, dodge ) ; break ;
							}
						}
						else {
							w->scale.y = sel_obj1_on_tbl[w->pl_color][w->id] ;
							w->in_screen = sel_obj1_on_tbl[w->pl_color][w->id] ;
						}
#else
						w->scale.y = sel_obj1_on_tbl[w->pl_color][w->id] ;
						w->in_screen = sel_obj1_on_tbl[w->pl_color][w->id] ;
#endif
						w->draw_type &= ~OBJ_SCALE ;
						w->routine_2 = 0 ;
					} else w->scale.y += ( w->spd.y - w->acc.y ) / 8.0f ;
				}
				break ;
			}
			break ;
		case 4:
		case 5:
			switch( w->routine_1 ){
			case 0:
				if( -- w->timer0 <= 0 ){
					w->routine_1 ++ ;
					w->pos.x = sel_obj1_pos1[w->type0].x ;
					w->pos.y = sel_obj1_pos1[w->type0].y ;
					w->pos.z = sel_obj1_pos1[w->type0].z ;
				} else {
					w->pos.x += w->spd.x ;
					w->pos.y += w->spd.y ;
					w->pos.z += w->spd.z ;
				}
			}
			if( player_work[w->pl_type].groove != w->timer1 ){
				w->timer1 = player_work[w->pl_type].groove ;
				if( w->type == 4 ) w->scroll_v = sel_obj1_scroll[w->timer1] ;
				w->pos = sel_obj1_pos0[w->type0] ;
				w->spd.x = ( sel_obj1_pos1[w->type0].x - sel_obj1_pos0[w->type0].x ) / 8.0f ;
				w->spd.y = ( sel_obj1_pos1[w->type0].y - sel_obj1_pos0[w->type0].y ) / 8.0f ;
				w->spd.z = ( sel_obj1_pos1[w->type0].z - sel_obj1_pos0[w->type0].z ) / 8.0f ;
				w->timer0 = 8 ;
				w->routine_1 = 0 ;
			} else SEL_NOP() ;
			break ;
		case 6:
			switch( w->routine_1 ){
			case 0:
				if( SelectWork.end_sel_pl & ( 1 << w->pl_type ) ){
					w->routine_1 ++ ;
					w->in_screen = 1 ;
					w->timer0 = 10 ;
				}
				break ;
			case 1:
				if( -- w->timer0 <= 0 ){
					w->routine_1 ++ ;
					w->in_screen = 0 ;
				}
				break ;
			}
			break ;
		}
		break ;
	case 2:
		break ;
	}
}

/*==============================================================*/
/*			A groove's name, lit while a side's cursor is on	*/
/*			it, and each side's mark							*/
#if defined( HOST_PORT ) && defined( TARGET_DC )	/* the list's cursor on MIXED GROOVE (dc/sel_side.c): no row is lit */
#define SEL_LIT( side, k )	( arc_cur[side] == ( k ) )
#else
#define SEL_LIT( side, k )	( player_work[side].groove == ( k ) )
#endif

/*==============================================================*/
static void sel_item02( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		switch( w->type ){
		case 0:
		case 1:
		case 2:
		case 3:
		case 4:
		case 5:
		case 6:
		case 7:
			if( SelectWork.sel_timer < 125 ) return ;
			w->draw_type = OBJ_FADE ;
			w->col.r = 0.55f ;
			w->col.g = 0.55f ;
			w->col.b = 0.55f ;
#ifdef TARGET_DC
			if( !SEL_EIGHT ) w->pos = sel_obj2_pos0[w->type] ;
			else w->pos = sel_obj2_pos0_8[w->type] ;
#else
			w->pos = sel_obj2_pos0[w->type] ;
#endif
			w->draw_type |= OBJ_POS ;
			break ;
		case 8:
			if( SelectWork.sel_timer < 125 ) return ;
			w->dir = player_work[w->pl_type].groove ;
			w->draw_type |= OBJ_FADE ;
			w->col.r = sel_obj2_col[w->dir].x ;
			w->col.g = sel_obj2_col[w->dir].y ;
			w->col.b = sel_obj2_col[w->dir].z ;
#ifdef TARGET_DC
			if( !SEL_EIGHT ) w->pos = sel_obj2_pos1[w->dir] ;
			else w->pos = sel_obj2_pos1_8[w->dir] ;
#else
			w->pos = sel_obj2_pos1[w->dir] ;
#endif
			w->draw_type |= OBJ_POS ;
			w->draw_type |= OBJ_TRNSL ;
			w->col.a = 1.0f ;
			w->rate_gy = 8 ;
			if( !( SystemWork.sanka_flag & ( 1 << w->pl_type ) ) ){
				w->in_screen = 0 ;
				Push_work( w ) ;
				return ;
			}
			break ;
		case 9:
			if( SelectWork.sel_timer < 125 ) return ;
			w->dir = player_work[w->pl_type].groove ;
#ifdef TARGET_DC
			if( !SEL_EIGHT ) w->pos.y = sel_obj2_y[w->dir] ;
			else w->pos.y = sel_obj2_y_8[w->dir] ;
#else
			w->pos.y = sel_obj2_y[w->dir] ;
#endif
			if( w->pl_type == 0 ){
				w->col.r = 1.0f ;
				w->col.g = 0.05f ;
				w->col.b = 0.05f ;
			} else {
				w->col.r = 0.0f ;
				w->col.g = 0.45f ;
				w->col.b = 1.0f ;
			}
			w->draw_type |= OBJ_POS | OBJ_TRNSL | OBJ_FADE ;
			w->col.a = 1.0f ;
			w->rate_gy = 8 ;
			if( !( SystemWork.sanka_flag & ( 1 << w->pl_type ) ) ){
				w->in_screen = 0 ;
				Push_work( w ) ;
				return ;
			}
			w->utimer = 0 ;
			w->scroll_u = 0.0f ;
			w->scroll_v = 0.0f ;
			w->draw_type |= OBJ_UV_SCROLL ;
			w->draw_type |= OBJ_POS ;
			w->pos.z = -12.75f ;
#ifdef TARGET_DC
			w->scale.x = 1.0f ;
			w->scale.y = 0.85f ;
			w->scale.z = 1.0f ;
			w->draw_type |= OBJ_SCALE ;
#endif
			break ;
		}
		w->timer0 = sel_obj2_wait[w->type] ;
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		break ;
	case 1:
		switch( w->type ){
		case 0:
		case 1:
		case 2:
		case 3:
		case 4:
		case 5:
		case 6:
		case 7:
#if defined( HOST_PORT ) && defined( TARGET_DC )
			{
				int r = w->type - mix_scroll ;

				w->in_screen = w->type < SEL_GROOVES && SEL_SEEN( r ) ;
				if( SEL_SEEN( r ) ) w->pos = sel_obj2_pos0_8[r] ;
			}
#endif
			switch( w->routine_1 ){
			case 0:
				if( ( SEL_LIT( 0, w->type ) && ( Sys->sanka_flag & ( 1 << player_work[0].pl_id ) ) )
				 || ( SEL_LIT( 1, w->type ) && ( Sys->sanka_flag & ( 1 << player_work[1].pl_id ) ) ) ){
					w->col.r = 1.0f ;
					w->col.g = 1.0f ;
					w->col.b = 1.0f ;
				} else {
					w->col.r = 0.55f ;
					w->col.g = 0.55f ;
					w->col.b = 0.55f ;
				}
				break ;
			}
			break ;
		case 8:
#if defined( HOST_PORT ) && defined( TARGET_DC )
			{
				int r = SEL_ROW( w->pl_type ) ;

				if( SEL_SEEN( r ) ) w->pos = sel_obj2_pos1_8[r] ;
				if( w->routine_1 != 1 ) w->in_screen = SEL_SEEN( r ) ;
				if( mix_list[w->pl_type] ) w->col.r = w->col.g = w->col.b = 1.0f ;
				else {
					w->col.r = sel_obj2_col[w->dir].x ;
					w->col.g = sel_obj2_col[w->dir].y ;
					w->col.b = sel_obj2_col[w->dir].z ;
				}
			}
#endif
			switch( w->routine_1 ){
			case 0:
				if( player_work[w->pl_type].groove != w->dir ){
					w->dir = player_work[w->pl_type].groove ;
					w->col.r = sel_obj2_col[w->dir].x ;
					w->col.g = sel_obj2_col[w->dir].y ;
					w->col.b = sel_obj2_col[w->dir].z ;
#if !defined( TARGET_DC )
					w->pos = sel_obj2_pos1[w->dir] ;
#elif !defined( HOST_PORT )
					if( !SEL_EIGHT ) w->pos = sel_obj2_pos1[w->dir] ;
					else w->pos = sel_obj2_pos1_8[w->dir] ;
#endif
					break ;
				}
				if( SelectWork.end_sel_pl & ( 1 << w->pl_type ) ){
					w->routine_1 ++ ;
					w->timer0 = 4 ;
					w->timer1 = 8 ;
					w->col.a = 1.0f ;
					w->draw_type &= ~OBJ_TRNSL ;
					break ;
				}
				switch( w->routine_2 ){
				case 0:
					if( ( w->col.a -= 0.05f ) <= 0.0f ){
						w->col.a = 0.0f ;
						w->routine_2 ++ ;
					}
					break ;
				case 1:
					w->col.a += 0.05f ;
					if( w->col.a < 1.0f ) break ;
					w->col.a = 1.0f ;
					w->routine_2 = 0 ;
					break ;
				}
				break ;
			case 1:
				if( -- w->timer0 > 0 ) break ;
				if( -- w->timer1 <= 0 ){
					w->routine_1 ++ ;
					w->in_screen = 1 ;
				} else {
					w->timer0 = 4 ;
					w->in_screen ^= 1 ;
				}
				break ;
			}
			break ;
		case 9:
			switch( w->routine_1 ){
			case 0:
				if( player_work[w->pl_type].groove != w->dir ){
					w->dir = player_work[w->pl_type].groove ;
#if !defined( TARGET_DC )
					w->pos.y = sel_obj2_y[w->dir] ;
#elif !defined( HOST_PORT )
					if( !SEL_EIGHT ) w->pos.y = sel_obj2_y[w->dir] ;
					else w->pos.y = sel_obj2_y_8[w->dir] ;
#endif
				}
				if( SelectWork.end_sel_pl & ( 1 << w->pl_type ) ){
					w->routine_1 ++ ;
					w->timer0 = 4 ;
					w->timer1 = 8 ;
					w->col.a = 1.0f ;
					w->draw_type &= ~OBJ_TRNSL ;
				}
				break ;
			case 1:
				if( -- w->timer0 > 0 ) break ;
				if( -- w->timer1 <= 0 ){
					w->routine_1 ++ ;
					w->in_screen = 1 ;
				} else {
					w->timer0 = 4 ;
					w->in_screen ^= 1 ;
				}
			}
#if defined( HOST_PORT ) && defined( TARGET_DC )
			{
				int r = SEL_ROW( w->pl_type ) ;

				if( SEL_SEEN( r ) ) w->pos.y = sel_obj2_y_8[r] ;
				if( w->routine_1 != 1 || !SEL_SEEN( r ) ) w->in_screen = SEL_SEEN( r ) ;
			}
#endif
			w->utimer += 2 ;
			if( w->utimer >= 206 ) w->utimer = 0 ;
			w->scroll_u = w->utimer / 256.0f ;
			break ;
		}
		break ;
	case 2:
		break ;
	}
}

/*==============================================================*/
/*			A frame round a side's groove: slid in, turned,		*/
/*			and moved to the groove chosen						*/
/*==============================================================*/
static void sel_item03( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		if( SelectWork.sel_timer < 140 ) return ;
		w->dir = SEL_AT( w->type & 1 ) ;
		w->pos.x = sel_obj3_pos0[w->type].x ;
		w->pos.z = sel_obj3_pos0[w->type].z ;
#ifdef TARGET_DC
		if( !SEL_EIGHT ){
			w->pos.y = sel_obj3_y[w->dir] ;
			w->spd.x = ( sel_obj3_pos1[w->type].x - sel_obj3_pos0[w->type].x ) / 10.0f ;
			w->spd.y = ( sel_obj3_y[w->dir] - sel_obj3_y[w->dir] ) / 10.0f ;
			w->spd.z = ( sel_obj3_pos1[w->type].z - sel_obj3_pos0[w->type].z ) / 10.0f ;
		} else {
			w->pos.y = sel_obj3_y_8[w->dir] ;
			w->spd.x = ( sel_obj3_pos1_8[w->type].x - sel_obj3_pos0[w->type].x ) / 10.0f ;
			w->spd.y = ( sel_obj3_y_8[w->dir] - sel_obj3_y_8[w->dir] ) / 10.0f ;
			w->spd.z = ( sel_obj3_pos1_8[w->type].z - sel_obj3_pos0[w->type].z ) / 10.0f ;
		}
#else
		w->pos.y = sel_obj3_y[w->dir] ;
		w->spd.x = ( sel_obj3_pos1[w->type].x - sel_obj3_pos0[w->type].x ) / 10.0f ;
		w->spd.y = ( sel_obj3_y[w->dir] - sel_obj3_y[w->dir] ) / 10.0f ;
		w->spd.z = ( sel_obj3_pos1[w->type].z - sel_obj3_pos0[w->type].z ) / 10.0f ;
#endif
		w->draw_type |= OBJ_POS | OBJ_ROT_X | OBJ_ROT_Y | OBJ_FADE ;
		w->routine_0 ++ ;
		w->col.r = sel_obj3_col[w->type].x ;
		w->col.g = sel_obj3_col[w->type].y ;
		w->col.b = sel_obj3_col[w->type].z ;
		w->timer1 = 0 ;
		w->rot.x = 0.0f ;
		w->rot.y = 0.0f ;
		w->timer0 = 10 ;
		w->in_screen = 1 ;
		if( w->type >= 2 ){
			w->utimer = 0 ;
			w->scale.x = 1.0f ;
			w->scale.y = 1.0f ;
			w->scale.z = 1.0f ;
			w->draw_type |= OBJ_SCALE ;
		}
		if( !( SystemWork.sanka_flag & ( 1 << ( w->type & 1 ) ) ) ){
			w->in_screen = 0 ;
			Push_work( w ) ;
		}
		break ;
	case 1:
		switch( w->routine_1 ){
		case 0:
			if( -- w->timer0 <= 0 ){
#ifdef TARGET_DC
				if( !SEL_EIGHT ){
					w->pos.x = sel_obj3_pos1[w->type].x ;
					w->pos.y = sel_obj3_y[w->dir] ;
					w->pos.z = sel_obj3_pos1[w->type].z ;
				} else {
					w->pos.x = sel_obj3_pos1_8[w->type].x ;
					w->pos.y = sel_obj3_y_8[w->dir] ;
					w->pos.z = sel_obj3_pos1_8[w->type].z ;
				}
#else
				w->pos.x = sel_obj3_pos1[w->type].x ;
				w->pos.y = sel_obj3_y[w->dir] ;
				w->pos.z = sel_obj3_pos1[w->type].z ;
#endif
				w->timer0 = 0 ;
				w->routine_1 ++ ;
			} else {
				w->pos.x += w->spd.x ;
				w->pos.y += w->spd.y ;
				w->pos.z += w->spd.z ;
			}
			break ;
		case 1:
			if( SEL_AT( w->type & 1 ) != w->dir ){
#ifdef TARGET_DC
				if( !SEL_EIGHT ) w->pos.y = sel_obj3_y[w->dir] ;
				else w->pos.y = sel_obj3_y_8[w->dir] ;
				w->dir = SEL_AT( w->type & 1 ) ;
				if( !SEL_EIGHT ) w->acc.y = sel_obj3_y[w->dir] ;
				else w->acc.y = sel_obj3_y_8[w->dir] ;
#else
				w->pos.y = sel_obj3_y[w->dir] ;
				w->dir = SEL_AT( w->type & 1 ) ;
				w->acc.y = sel_obj3_y[w->dir] ;
#endif
				w->spd.y = w->pos.y ;
				w->timer0 = 8 ;
			}
			if( w->timer0 == 0 ) break ;
			if( -- w->timer0 <= 0 ){
				w->pos.y = w->acc.y ;
				w->timer0 = 0 ;
			} else w->pos.y += ( w->acc.y - w->spd.y ) * ( ( 2 << ( 8 - w->timer0 ) ) / 512.0f ) ;
			break ;
		}
		w->timer1 += 4 ;
		if( w->timer1 > 360 ) w->timer1 = 0 ;
		w->rot.x = w->timer1 * 2 ;
		w->rot.y = w->timer1 ;
		if( w->type >= 2 ){
			if( ++ w->utimer >= 8 ){
				w->utimer = 0 ;
				w->scale.x = 1.0f ;
				w->scale.y = 1.0f ;
				w->scale.z = 1.0f ;
				w->col.r = sel_obj3_col[w->type].x ;
				w->col.g = sel_obj3_col[w->type].y ;
				w->col.b = sel_obj3_col[w->type].z ;
			} else {
				w->scale.x += 0.0625f ;
				w->scale.y += 0.0625f ;
				w->scale.z += 0.0625f ;
				w->col.r -= sel_obj3_col[w->type].x / 8.0f ;
				w->col.g -= sel_obj3_col[w->type].y / 8.0f ;
				w->col.b -= sel_obj3_col[w->type].z / 8.0f ;
			}
		}
		break ;
	case 2:
		break ;
	}
}

/*==============================================================*/
/*			A figure of the select's clock, and the light		*/
/*			on a side's ready mark								*/
/*==============================================================*/
static void sel_item04( PLAYER_WORK *w )
{
#ifdef TARGET_DC
	if( surv_team ){	/* a ratio run's select has no time limit: no clock */
		w->in_screen = 0 ;
		return ;
	}
#endif
	switch( w->routine_0 ){
	case 0:
		if( SelectWork.sel_timer < 130 ) return ;
		w->pos = sel_obj4_pos[w->type0] ;
		w->routine_0 ++ ;
		w->timer0 = 76 ;
		w->draw_type |= OBJ_POS ;
		if( w->type ) w->timer0 ++ ;
		switch( w->type ){
		case 1:
			w->timer1 = Sys->cnt_3 % 60 / 6 ;
			w->obj_no = w->dir + w->timer1 ;
			w->obj = scene_head->obj[w->timer1 + w->dir] ;
			goto col2 ;	/* to case 3's colour, through case 2 */
		case 2:
			w->timer1 = Sys->cnt_3 / 60 % 10 ;
			w->obj_no = w->dir + w->timer1 ;
			w->obj = scene_head->obj[w->timer1 + w->dir] ;
col2 :
			goto col3 ;
		case 3:
			w->timer1 = Sys->cnt_3 / 600 ;
			w->obj_no = w->dir + w->timer1 ;
			w->obj = scene_head->obj[w->timer1 + w->dir] ;
col3 :
			w->col.r = 1.0f ;
			w->col.g = 0.25f ;
			w->col.b = 0.25f ;
			break ;
		default:
			break ;
		case 4:
			if( SystemWork.sanka_flag & ( 1 << w->pl_type ) ) break ;
			w->in_screen = 0 ;
			Push_work( w ) ;
			return ;
		}
		w->in_screen = 1 ;
		break ;
	case 1:
		switch( w->type ){
		case 1:
			if( w->timer1 == Sys->cnt_3 % 60 / 6 ) break ;
			w->timer1 = Sys->cnt_3 % 60 / 6 ;
			w->obj_no = w->dir + w->timer1 ;
			w->obj = scene_head->obj[w->timer1 + w->dir] ;
			break ;
		case 2:
			if( w->timer1 == Sys->cnt_3 / 60 % 10 ) break ;
			w->timer1 = Sys->cnt_3 / 60 % 10 ;
			w->obj_no = w->dir + w->timer1 ;
			w->obj = scene_head->obj[w->timer1 + w->dir] ;
			break ;
		case 3:
			if( w->timer1 == Sys->cnt_3 / 600 ) break ;
			w->timer1 = Sys->cnt_3 / 600 ;
			w->obj_no = w->dir + w->timer1 ;
			w->obj = scene_head->obj[w->timer1 + w->dir] ;
			break ;
		case 4:
			switch( w->routine_1 ){
			case 0:
				break ;
			}
			break ;
		}
		if( w->type >= 1 && w->type <= 3 ){
			if( Sys->cnt_3 < 600 ) w->draw_type |= OBJ_FADE ;
		}
		break ;
	case 2:
		break ;
	}
}

/*==============================================================*/
/*			The title: flashed in, and its shine swept			*/
/*			across it											*/
/*==============================================================*/
static void sel_item05( PLAYER_WORK *w )
{
	Sint16 n ;

	switch( w->routine_0 ){
	case 0:
		switch( w->type ){
		case 0:
			if( SelectWork.sel_timer < 20 ) return ;
			w->routine_0 ++ ;
			w->in_screen = 1 ;
			w->timer0 = 40 ;
			w->pos.x = 0.0f ;
			w->pos.y = 0.0f ;
			w->pos.z = -8.925f ;
			w->draw_type |= OBJ_POS ;
			break ;
		default:
			if( SelectWork.sel_timer < 0 ) return ;
			w->routine_0 ++ ;
			w->draw_type |= OBJ_FADE | OBJ_UV_SCROLL ;
			w->scroll_u = 0.0f ;
			w->scroll_v = 0.0f ;
			w->col.r = 1.0f ;
			w->col.g = 1.0f ;
			w->col.b = 1.0f ;
			w->in_screen = 1 ;
			if( w->type == 2 ) w->timer0 = 10 ;
			else w->timer0 = 20 ;
			n = w->timer0 + w->timer0 * ( w->timer0 - 1 ) / 2 ;
			w->acc.x = 0.5f / n ;
			w->spd.x = w->acc.x * w->timer0 ;
			w->acc.x = -w->acc.x ;
			w->pos.x = 0.1965f ;
			w->pos.y = 0.2817f ;
			w->pos.z = -10.989f ;
			w->draw_type |= OBJ_POS ;
			break ;
		}
		break ;
	case 1:
		switch( w->type ){
		case 0:
			switch( w->routine_1 ){
			case 0:
				if( -- w->timer0 > 0 ) break ;
				w->timer0 = 10 ;
				w->col.a = 1.0f ;
				w->draw_type |= OBJ_TRNSL ;
				w->spd.x = 1.0f / w->timer0 ;
				w->routine_1 ++ ;
				break ;
			case 1:
				if( -- w->timer0 <= 0 ){
					w->routine_0 ++ ;
					w->in_screen = 0 ;
				} else w->col.a -= w->spd.x ;
				break ;
			}
			break ;
		default:
			if( !( SelectWork.sel_timer & 3 ) ) sel_spark_set( w ) ;
		switch( w->routine_1 ){
		case 0:
			if( -- w->timer0 <= 0 ){
				w->timer0 = 20 ;
				w->spd.x = 1.0f / w->timer0 ;
				w->routine_1 ++ ;
			} else {
				w->scroll_v = w->scroll_v - w->spd.x ;
				w->spd.x = w->spd.x + w->acc.x ;
			}
			break ;
		case 1:
			if( -- w->timer0 <= 0 ){
				w->routine_0 ++ ;
				w->in_screen = 0 ;
			} else {
				w->col.r -= w->spd.x ;
				w->col.g -= w->spd.x ;
				w->col.b -= w->spd.x ;
			}
			break ;
		}
			break ;
		}
		break ;
	case 2:
		break ;
	}
}
