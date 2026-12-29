#include "shared/particle/looping_particle.h"
/* Battle-effect overlay 09709: 0x01B00FB8..0x01B01160 */

#include "shared/battle/resident_api.h"
extern float g_ripple_light_surface_y;
extern int g_effect_frame;
struct Chr;
extern struct Chr *g_tidus_chr;
extern char g_msg_s1_hamonlight_init[];

int effect_debug_log(char *, ...);
void lake_build_surface_mtx_bone(float (*)[4], void *, int, float, float);

#define SHARED_INIT_MESSAGE g_msg_s1_hamonlight_init
#include "shared/battle/environment/lake_ripple_light_init.inc.c"
#undef SHARED_INIT_MESSAGE

int macalania_spring2_ripple_light_update(Slot80 *p)
{
    float m[4][4];

    lake_build_surface_mtx_bone(m, g_tidus_chr, 0x74, g_ripple_light_surface_y, p->pose.scale[0]);
    sceVu0CopyMatrix(g_pppWorldMatrix, m);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    return RunLoopingPart(p, 5);
}
