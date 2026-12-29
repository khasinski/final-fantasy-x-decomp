/* EE Battle-Effect Overlay: group 0x11, file 09571
 * .text: 0x01B007E0..0x01B00894 (1 function: ppp part init).
 */
#include "shared/particle/particle_resource_bindings.h"

extern int g_effect_frame;
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern Slot80 g_elec_part;
extern char g_msg_s1_elec_init[];

extern int effect_debug_log(char *, ...);

int celestial_sphere_part0_start(void)
{
    effect_debug_log(g_msg_s1_elec_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(&g_elec_part, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 0), 1);
    g_elec_part.pose.position.x = 0.0f;
    g_elec_part.pose.position.y = 0.0f;
    g_elec_part.pose.position.z = 0.0f;
    g_elec_part.pose.position.w = 1.0f;
    g_elec_part.pose.angles[0] = 0;
    g_elec_part.pose.angles[1] = 0;
    g_elec_part.pose.angles[2] = 0;
    g_elec_part.pose.angles[3] = 1;
    g_elec_part.pose.scale[0] = 0.14f;
    g_elec_part.pose.scale[1] = 0.14f;
    g_elec_part.pose.scale[2] = 0.14f;
    g_elec_part.pose.scale[3] = 1.0f;
    return 1;
}
