/* Twin 3D clipped line + axes helpers for 09575 (0x01B02738..0x01B02A18) and 09574 (0x01B02798..0x01B02A78). */
#include "common.h"
#include "attack_state.h"

#include "shared/battle/resident_api.h"
#include "shared/draw/clip_vert.h"
typedef unsigned long u64;

extern u8 g_pppCameraMatrix[];
extern u8 g_pppScreenMatrix[];
extern float g_debug_cursor_pos[3];

extern void effect_debug_emit_line_xyz(u32 x0, u32 y0, u32 z0, u32 x1, u32 y1, u32 z1, u64 rgba);
extern void vu0_ftoi4_xy(s32 *dst, float *src);
extern void sceVu0DivVectorXYZ(float *, float *, float);

#define SHARED_FN effect_debug_draw_line_3d
#define SHARED_S1 effect_debug_line_pkt_alloc
#define SHARED_S2 vu0_ftoi4_xy
#define SHARED_S3 effect_debug_emit_line_xyz
#define SHARED_S4 effect_debug_line_pkt_free
#include "shared/debug/debug_clipped_line_xyz_draw.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4

#define SHARED_FN effect_debug_draw_axis_cross
#define SHARED_S1 g_debug_cursor_pos
#define SHARED_S2 effect_debug_draw_line_3d
#include "shared/debug/debug_axis_cross_draw.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
