#include "particle_step.h"
/* Battle-effect overlay 09709: 0x01B015C0..0x01B0175C */
#include "particle_runtime.h"
#include "ovl_globals.h"
#include "externs.h"

extern float g_swim_surface_y;
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern char g_msg_s1_swim_init[];

int effect_debug_log(char *, ...);
struct Chr;
void Ch_ElemGetPos(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out);
void sceVu0MulMatrix(void *, void *, void *);

int macalania_spring2_swim_init(Slot80 *p)
{
    effect_debug_log(g_msg_s1_swim_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 13), 1);
    p->pose.position.x = 0.0f;
    p->pose.position.y = 0.0f;
    p->pose.position.z = 0.0f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.0900000036f;
    p->pose.scale[3] = 1.0f;
    return 1;
}

int macalania_spring2_swim_update(Slot80 *p)
{
    Ch_ElemGetPos(g_tidus_chr, 7, 0, (struct Vec4 *)&p->pose.position.x);
    p->pose.position.y = g_swim_surface_y;
    pppSetMatrix(p);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    if (_pppRunPart(p, PARTICLE_STEP_CALLBACKS) != 0) {
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppAllFreePObject(p);
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 13), 1);
    }
    return 1;
}
