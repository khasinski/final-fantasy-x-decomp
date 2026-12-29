/* EE battle-effect overlay 09531: byte-exact C.
 * .text 0x01B00890..0x01B00964 (1 function).
 */
#include "shared/particle/particle_resource_bindings.h"

extern int g_effect_frame;
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern char g_msg_s0_heading_init[];

int effect_debug_log(char *fmt, ...);

void besaid_swim_part1_start(Slot80 *p)
{
    effect_debug_log(g_msg_s0_heading_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 1), 1);
    p->pose.position.x = -182.49248f;
    p->pose.position.y = -15.108843f;
    p->pose.position.z = -265.34714f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = -0x400;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[0] = 0.111496f;
    p->pose.scale[1] = 0.111496f;
    p->pose.scale[2] = 0.111496f;
    p->pose.scale[3] = 1.0f;
}
