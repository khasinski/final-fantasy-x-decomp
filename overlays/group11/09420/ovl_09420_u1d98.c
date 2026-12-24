#include "particle_runtime.h"
#include "random_unit.h"

extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern Slot80 g_fallrock_parts[];
extern int g_effect_frame;
extern char g_msg_s0_fallrock_init[];

int effect_debug_log(char *, ...);
int rand(void);

void geosgano_fallrock_init(Slot80 *p)
{
    int idx = p - g_fallrock_parts;

    effect_debug_log(g_msg_s0_fallrock_init, g_effect_frame);
    if (idx == 0) {
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 7), 1);
        p->pose.position.x = -37.05632782f;
        p->pose.position.y = -122.0f;
        p->pose.position.z = 55.41827393f;
        p->pose.position.w = 1.0f;
    } else if (idx == 1) {
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 8), 1);
        p->pose.position.x = 52.94366837f;
        p->pose.position.y = -122.0f;
        p->pose.position.z = 108.4182739f;
        p->pose.position.w = 1.0f;
    } else if (idx == 2) {
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 9), 1);
        p->pose.position.x = 44.94366837f;
        p->pose.position.y = -122.0f;
        p->pose.position.z = 53.41827393f;
        p->pose.position.w = 1.0f;
    } else if (idx == 3) {
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 7), 1);
        p->pose.position.x = 39.94366837f;
        p->pose.position.y = -122.0f;
        p->pose.position.z = 125.4182739f;
        p->pose.position.w = 1.0f;
    }
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = RANDOM_UNIT() * 0.03f + 0.07f;
    p->pose.scale[3] = 1.0f;
}
