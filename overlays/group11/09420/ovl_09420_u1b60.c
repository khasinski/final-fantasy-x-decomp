#include "particle_step.h"
#include "particle_runtime.h"
#include "ovl_globals.h"
#include "externs.h"


extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern int g_s3_tt_scene;
extern char g_msg_s3_absorb_init[];
extern char g_msg_change_PPMID_FP_PDT_UZ_BAJ01[];

int effect_debug_log(char *, ...);
struct Chr;
void Ch_ElemGetPos(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out);
void sceVu0MulMatrix(void *, void *, void *);

int geosgano_absorb_init(Slot80 *p)
{
    effect_debug_log(g_msg_s3_absorb_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 12), 1);
    p->pose.position.x = 0.0f;
    p->pose.position.y = 0.0f;
    p->pose.position.z = 0.0f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0x4000;
    p->pose.angles[1] = 0x6000;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.0684959963f;
    p->pose.scale[3] = 1.0f;
    return 1;
}

int geosgano_absorb_update(Slot80 *p)
{
    int cnt;

    Ch_ElemGetPos(g_monster_chr, 0xB, 0, (struct Vec4 *)&p->pose.position.x);
    pppSetMatrix(p);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    cnt = g_s3_tt_scene;
    if ((u32)(cnt - 0xA8) < 10) {
        return 1;
    }
    if (cnt == 0xB2) {
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 14), 1);
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.1232927963f;
        p->pose.scale[3] = 1.0f;
        effect_debug_log(g_msg_change_PPMID_FP_PDT_UZ_BAJ01);
    }
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    return _pppRunPart(p, PARTICLE_STEP_CALLBACKS) == 0;
}
