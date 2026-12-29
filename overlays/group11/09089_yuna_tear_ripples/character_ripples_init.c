/* EE Battle-Effect Overlay: group 0x11, file 09089
 * .text: 0x01B00E00..0x01B00ED8 (1 function).
 */
#include "shared/particle/particle_resource_bindings.h"
#include "shared/particle/particle_slot_pose.h"

extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern Slot80 g_hamon2_parts[];
extern int g_effect_frame;
extern char g_msg_s1_hamon2_init[];

extern int effect_debug_log(char *, ...);

int spring_hamon2_init(Slot80 *o)
{
    effect_debug_log(g_msg_s1_hamon2_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(o, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 13), 1);
    SetPartPosition(o, 0.0f, 0.0f, 0.0f);
    SetPartAngles(o, 0, 0, 0);
    if (o - g_hamon2_parts == 0) {
        SetPartScale(o, 0.0762439966f);
    } else {
        SetPartScale(o, 0.0609951988f);
    }
    return 1;
}
