#include "particle_runtime.h"

extern int g_effect_frame;
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern Slot80 g_landsplash_parts[];
extern char g_msg_landsplash_init[];

extern int effect_debug_log(char *, ...);

int sahagin_dive_landsplash_init(Slot80 *p)
{
    int idx = p - g_landsplash_parts;

    effect_debug_log(g_msg_landsplash_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 0), 1);
    if (idx == 0) {
        p->pose.position.x = -102.213264f;
        p->pose.position.y = -120.44088f;
        p->pose.position.z = -0.441482991f;
        p->pose.position.w = 1.0f;
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.075000003f;
        p->pose.scale[3] = 1.0f;
    } else if (idx == 1) {
        p->pose.position.x = 27.7867432f;
        p->pose.position.y = -120.440872f;
        p->pose.position.z = -128.441483f;
        p->pose.position.w = 1.0f;
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.075000003f;
        p->pose.scale[3] = 1.0f;
    } else if (idx == 2) {
        p->pose.position.x = -30.3216324f;
        p->pose.position.y = -120.844788f;
        p->pose.position.z = 61.5400848f;
        p->pose.position.w = 1.0f;
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.0979989991f;
        p->pose.scale[3] = 1.0f;
    }
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    return 1;
}
