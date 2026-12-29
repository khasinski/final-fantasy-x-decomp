#include "shared/particle/particle_step.h"
#include "shared/particle/particle_resource_bindings.h"
#include "shared/battle/resident_api.h"
#include "shared/battle/resident_globals.h"

extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern Slot80 g_dolphin_parts[];
struct Chr;
struct Vec4;
extern struct Chr *g_monster5_chr;
extern struct Chr *g_monster6_chr;
extern int g_effect_frame;
extern char g_msg_s3_dolphin_init[];
extern char g_msg_s3_dolphin_close[];


extern int effect_debug_log(char *, ...);
extern void Ch_ElemGetPos(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out);

int ss_liki_dolphin_init(Slot80 *p)
{
    effect_debug_log(g_msg_s3_dolphin_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 3), 1);
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.position.x = 0.0f;
    p->pose.position.y = 0.0f;
    p->pose.position.z = 0.0f;
    p->pose.position.w = 1.0f;
    p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.025f;
    p->pose.scale[3] = 1.0f;
    return 1;
}

int ss_liki_dolphin_update(Slot80 *p)
{
    if (g_pppUpdatePaused == 0) {
        if (p - g_dolphin_parts == 0) {
            Ch_ElemGetPos(g_monster5_chr, 7, 0, (struct Vec4 *)&p->pose.position.x);
        } else {
            Ch_ElemGetPos(g_monster6_chr, 7, 0, (struct Vec4 *)&p->pose.position.x);
        }
    }
    pppSetMatrix(p);
    sceVu0MulMatrix(&g_pppWorldViewMatrix, &g_pppCameraMatrix, &g_pppWorldMatrix);
    sceVu0MulMatrix(&g_pppWorldScreenMatrix, &g_pppScreenMatrix, &g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    return _pppRunPart(p, PARTICLE_STEP_CALLBACKS) == 0;
}

int ss_liki_dolphin_close(Slot80 *p)
{
    effect_debug_log(g_msg_s3_dolphin_close, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppAllFreePObject(p);
    return 1;
}
