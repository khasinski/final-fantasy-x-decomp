#include "shared/particle/looping_particle.h"
#include "shared/math/random_unit.h"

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
        SetPartPosition(p, -37.05632782f, -122.0f, 55.41827393f);
    } else if (idx == 1) {
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 8), 1);
        SetPartPosition(p, 52.94366837f, -122.0f, 108.4182739f);
    } else if (idx == 2) {
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 9), 1);
        SetPartPosition(p, 44.94366837f, -122.0f, 53.41827393f);
    } else if (idx == 3) {
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 7), 1);
        SetPartPosition(p, 39.94366837f, -122.0f, 125.4182739f);
    }
    SetPartAngles(p, 0, 0, 0);
    SetPartScale(p, RANDOM_UNIT() * 0.03f + 0.07f);
}
