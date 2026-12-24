#include "particle_step.h"
#include "particle_runtime.h"
#include "ovl_resident.h"
#include "ovl_globals.h"

extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern int g_effect_frame;
extern char g_msg_s3_smoke_init[];


extern int effect_debug_log(char *, ...);

void geosgano_escape_s3_smoke_init(Slot80 *p)
{
    effect_debug_log(g_msg_s3_smoke_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 10), 1);
    p->pose.position.x = -1.0f;
    p->pose.position.y = -40.5f;
    p->pose.position.z = 18.0f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = -0xE000;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.09249600023f;
    p->pose.scale[3] = 1.0f;
}

int geosgano_escape_s3_smoke_update(Slot80 *p)
{
    pppSetMatrix(p);
    sceVu0MulMatrix(&g_pppWorldViewMatrix, &g_pppCameraMatrix, &g_pppWorldMatrix);
    sceVu0MulMatrix(&g_pppWorldScreenMatrix, &g_pppScreenMatrix, &g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    if (_pppRunPart(p, PARTICLE_STEP_CALLBACKS) != 0) {
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppAllFreePObject(p);
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 10), 1);
    }
    return 1;
}
