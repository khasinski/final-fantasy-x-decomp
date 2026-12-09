#define SPLINE_HEIGHT_JITTER
/* DEBT(REG): Select $4 for SCALE_REGISTER in this overlay’s shared implementation. */
#define SCALE_REGISTER "$4"
#define RENDER_OFFSET 0x190
#define TRACK_OFFSET 0x11D0
#define SPLINE_ARRAY 0x1250
#define INIT_SPLINES func_01B018F0
#define WORK D_01B08E28
#define RESOURCES D_01B08D60
#define GET_RESOURCE func_01B055A8
#define GET_ANGLES func_01B05D48
#define INIT_RENDER func_01B065C0
#define UPDATE_SPLINES func_01B01608
#define QUEUE_UPDATE func_01B04E80
#define CREATE_UPDATE func_01B04CB8
#define INIT_TRACK func_01B08B18
#define OFFSET_VECTOR offset
#define ROTATED_VECTOR rotated
#define COLOR_COMPONENT 32
#include "../../init_splines.inc.c"
