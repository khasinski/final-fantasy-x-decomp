#include "particle_runtime.h"

extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern Slot80 g_s2_ripple_parts[];
extern int g_effect_frame;
extern char g_msg_s2_hamon_init[];

extern int effect_debug_log(char *, ...);

void geosgano_escape_s2_ripple_init(Slot80 *p)
{
    int idx;

    effect_debug_log(g_msg_s2_hamon_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 0), 1);
    idx = p - g_s2_ripple_parts;
    if (idx == 0) {
        p->pose.position.x = 12.0f;
        p->pose.position.y = -11.5f;
        p->pose.position.z = 34.0f;
        p->pose.position.w = 1.0f;
        p->pose.angles[0] = 0;
        p->pose.angles[1] = 0;
        p->pose.angles[2] = 0;
        p->pose.angles[3] = 1;
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.06849700212f;
        p->pose.scale[3] = 1.0f;
    } else if (idx == 1) {
        p->pose.position.x = -9.0f;
        p->pose.position.y = -12.5f;
        p->pose.position.z = -26.0f;
        p->pose.position.w = 1.0f;
        p->pose.angles[0] = 0;
        p->pose.angles[1] = 0;
        p->pose.angles[2] = 0;
        p->pose.angles[3] = 1;
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.06849700212f;
        p->pose.scale[3] = 1.0f;
    }
}
