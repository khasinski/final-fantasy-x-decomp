#include "particle_runtime.h"

extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern Slot80 g_pole_parts[];
extern int g_effect_frame;
extern char g_msg_s3_pole_init[];

int effect_debug_log(char *, ...);

void geosgano_pole_init(Slot80 *p)
{
    int idx;

    effect_debug_log(g_msg_s3_pole_init, g_effect_frame);
    idx = p - g_pole_parts;
    if (idx == 0) {
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 2), 1);
        p->pose.position.x = -189.7202606f;
        p->pose.position.y = -66.0f;
        p->pose.position.z = -22.80844879f;
        p->pose.position.w = 1.0f;
        p->pose.angles[0] = 0;
        p->pose.angles[1] = 0;
        p->pose.angles[2] = 0;
        p->pose.angles[3] = 1;
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.295498997f;
        p->pose.scale[3] = 1.0f;
    } else if (idx == 1) {
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 3), 1);
        p->pose.position.x = -119.7202606f;
        p->pose.position.y = -42.0f;
        p->pose.position.z = 26.19155121f;
        p->pose.position.w = 1.0f;
        p->pose.angles[0] = 0;
        p->pose.angles[1] = 0;
        p->pose.angles[2] = 0;
        p->pose.angles[3] = 1;
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.5804989934f;
        p->pose.scale[3] = 1.0f;
    } else if (idx == 2) {
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 4), 1);
        p->pose.position.x = -175.7202606f;
        p->pose.position.y = -67.0f;
        p->pose.position.z = 48.19155121f;
        p->pose.position.w = 1.0f;
        p->pose.angles[0] = 0;
        p->pose.angles[1] = 0;
        p->pose.angles[2] = 0;
        p->pose.angles[3] = 1;
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.5804989934f;
        p->pose.scale[3] = 1.0f;
    }
}
