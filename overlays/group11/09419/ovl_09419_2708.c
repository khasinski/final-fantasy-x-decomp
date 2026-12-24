#include "particle_runtime.h"

extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern Slot80 g_s2_splash_parts[];
extern int g_effect_frame;
extern char g_msg_s2_splash_init[];

extern int effect_debug_log(char *, ...);

void geosgano_escape_s2_splash_init(Slot80 *p)
{
    effect_debug_log(g_msg_s2_splash_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 1), 1);
    if (p - g_s2_splash_parts == 0) {
        p->pose.position.x = 10.0f;
        p->pose.position.y = -14.99999142f;
        p->pose.position.z = 73.0f;
        p->pose.position.w = 1.0f;
        p->pose.angles[0] = 0;
        p->pose.angles[1] = 0;
        p->pose.angles[2] = 0;
        p->pose.angles[3] = 1;
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.01549699996f;
        p->pose.scale[3] = 1.0f;
    } else if (p - g_s2_splash_parts == 1) {
        p->pose.position.x = 4.0f;
        p->pose.position.y = -14.99999142f;
        p->pose.position.z = 54.0f;
        p->pose.position.w = 1.0f;
        p->pose.angles[0] = 0;
        p->pose.angles[1] = 0;
        p->pose.angles[2] = 0;
        p->pose.angles[3] = 1;
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.02749699913f;
        p->pose.scale[3] = 1.0f;
    } else if (p - g_s2_splash_parts == 2) {
        p->pose.position.x = -3.900002003f;
        p->pose.position.y = -15.09998035f;
        p->pose.position.z = 9.599928856f;
        p->pose.position.w = 1.0f;
        p->pose.angles[0] = 0;
        p->pose.angles[1] = -0x5000;
        p->pose.angles[2] = 0;
        p->pose.angles[3] = 1;
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.03449700028f;
        p->pose.scale[3] = 1.0f;
    } else if (p - g_s2_splash_parts == 3) {
        p->pose.position.x = 11.09999466f;
        p->pose.position.y = -15.09998035f;
        p->pose.position.z = 20.29986572f;
        p->pose.position.w = 1.0f;
        p->pose.angles[0] = 0;
        p->pose.angles[1] = 0;
        p->pose.angles[2] = 0;
        p->pose.angles[3] = 1;
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.03749699891f;
        p->pose.scale[3] = 1.0f;
    } else if (p - g_s2_splash_parts == 4) {
        p->pose.position.x = 11.09999466f;
        p->pose.position.y = -15.09998035f;
        p->pose.position.z = 20.29986572f;
        p->pose.position.w = 1.0f;
        p->pose.angles[0] = 0;
        p->pose.angles[1] = 0;
        p->pose.angles[2] = 0;
        p->pose.angles[3] = 1;
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.03749699891f;
        p->pose.scale[3] = 1.0f;
    }
}
