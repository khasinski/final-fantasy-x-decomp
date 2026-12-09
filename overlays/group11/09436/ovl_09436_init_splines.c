/* DEBT(REG): Select $2 for SCALE_REGISTER in this overlay’s shared implementation. */
#define SCALE_REGISTER "$2"
#define RENDER_OFFSET 0x170
#define TRACK_OFFSET 0x11A0
#define SPLINE_ARRAY 0x1220
#define INIT_SPLINES func_01B01EB8
#define WORK D_01B09358
#define RESOURCES D_01B09290
#define GET_RESOURCE func_01B05AD8
#define GET_ANGLES func_01B06278
#define INIT_RENDER func_01B06AF0
#define UPDATE_SPLINES func_01B01CA0
#define QUEUE_UPDATE func_01B053B0
#define CREATE_UPDATE func_01B051E8
#define INIT_TRACK func_01B09048
#define OFFSET_VECTOR offsetPtr
#define ROTATED_VECTOR rotatedPtr
#define COLOR_COMPONENT color
#include "../../init_splines.inc.c"
