#include "shared/particle/looping_particle.h"
#include "shared/battle/resident_api.h"
extern float g_swim_float_move_y;
extern int g_effect_frame;
extern struct Chr *g_yuna_chr;
extern char g_msg_s1_swimmove_init[];

extern void mtx_make_scale_uniform(void *, float);
extern int effect_debug_log(char *, ...);
extern void effect_debug_draw_matrix_axes(void *, float);

int macalania_spring3_swimmove_init(Slot80 *p)
{
    effect_debug_log(g_msg_s1_swimmove_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 4), 1);
    SetPartPosition(p, 0.0f, 0.0f, 0.0f);
    SetPartAngles(p, 0, 0, 0);
    SetPartScale(p, 0.2059500068f);
    return 1;
}

#define SHARED_FN macalania_spring3_swimmove_update
#define SHARED_MOVE_Y g_swim_float_move_y
#include "lake_yuna_swim_update.inc.c"
#undef SHARED_FN
#undef SHARED_MOVE_Y
