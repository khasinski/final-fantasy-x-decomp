/* Battle-effect overlay 09709: 0x01B01410..0x01B014E4 */
#include "particle_runtime.h"
#include "externs.h"

extern float g_head_splash_surface_y;
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern char g_msg_s1_splash_head_init[];

int effect_debug_log(char *, ...);
struct Chr;
void Ch_ElemGetPos(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out);

int macalania_spring2_head_splash_init(Slot80 *p)
{
    effect_debug_log(g_msg_s1_splash_head_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 7), 1);
    p->pose.position.x = 0.0f;
    p->pose.position.y = 0.0f;
    p->pose.position.z = 0.0f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.0105969999f;
    p->pose.scale[3] = 1.0f;
    Ch_ElemGetPos(g_tidus_chr, 0x74, 0, (struct Vec4 *)&p->pose.position.x);
    p->pose.position.y = g_head_splash_surface_y;
    return 1;
}
