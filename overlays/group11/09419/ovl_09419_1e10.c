#include "particle_runtime.h"

extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern int g_effect_frame;
extern char g_msg_s3_fallrock_init[];

extern int effect_debug_log(char *, ...);

void geosgano_escape_fallrock_init(Slot80 *p)
{
    effect_debug_log(g_msg_s3_fallrock_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 4), 1);
    p->pose.position.x = -5.0f;
    p->pose.position.y = -15.5f;
    p->pose.position.z = 25.0f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = -0xE000;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.01549699996f;
    p->pose.scale[3] = 1.0f;
}
