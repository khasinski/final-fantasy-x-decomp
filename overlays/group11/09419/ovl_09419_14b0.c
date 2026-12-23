#include "particle_step.h"
#include "particle_runtime.h"

#include "ovl_resident.h"
#include "ovl_globals.h"
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern int g_effect_frame;
extern char g_msg_s0_distortion_init[];


extern int effect_debug_log(char *, ...);

void geosgano_escape_distortion_init(Slot80 *p)
{
    effect_debug_log(g_msg_s0_distortion_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 9), 1);
    p->pose.position.x = 11.0f;
    p->pose.position.y = -15.5f;
    p->pose.position.z = 1.0f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0x7C00;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.08449500054f;
    p->pose.scale[3] = 1.0f;
}

int geosgano_escape_distortion_update(Slot80 *p)
{
#include "shared/slot80_09419_body.inc.c"
}
