/* EE Battle-Effect Overlay: group 0x11, file 09089
 * .text: 0x01B00E00..0x01B00ED8 (1 function).
 */
#include "particle_runtime.h"

extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern Slot80 g_hamon2_parts[];
extern int g_effect_frame;
extern char g_msg_s1_hamon2_init[];

extern void effect_debug_log(const char *, int);

int spring_hamon2_init(Slot80 *o)
{
    effect_debug_log(g_msg_s1_hamon2_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(o, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 13), 1);
    o->pose.position.x = 0.0f;
    o->pose.position.y = 0.0f;
    o->pose.position.z = 0.0f;
    o->pose.position.w = 1.0f;
    o->pose.angles[0] = 0;
    o->pose.angles[1] = 0;
    o->pose.angles[2] = 0;
    o->pose.angles[3] = 1;
    if (o - g_hamon2_parts == 0) {
        o->pose.scale[0] = 0.0762439966f;
        o->pose.scale[1] = 0.0762439966f;
        o->pose.scale[2] = 0.0762439966f;
        o->pose.scale[3] = 1.0f;
    } else {
        o->pose.scale[0] = 0.0609951988f;
        o->pose.scale[1] = 0.0609951988f;
        o->pose.scale[2] = 0.0609951988f;
        o->pose.scale[3] = 1.0f;
    }
    return 1;
}
