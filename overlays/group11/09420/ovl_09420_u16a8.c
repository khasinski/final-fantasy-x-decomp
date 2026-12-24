#include "particle_runtime.h"

extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern int g_effect_frame;
extern char g_msg_s3_absorb2_init[];

int effect_debug_log(char *, ...);

int effect_unused_stub_return_1(void)
{
    return 1;
}

int geosgano_absorb2_init(Slot80 *p)
{
    effect_debug_log(g_msg_s3_absorb2_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 13), 1);
    p->pose.position.x = -159.0841064f;
    p->pose.position.y = -120.2277374f;
    p->pose.position.z = 149.7311249f;
    p->pose.position.w = 0.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0x60D0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.2326869965f;
    p->pose.scale[3] = 1.0f;
    return 1;
}
