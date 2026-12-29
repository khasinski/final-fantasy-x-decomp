#include "shared/particle/looping_particle.h"
#include "particle_frame.h"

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
    SetPartPosition(p, 0.0f, 0.0f, 0.0f);
    SetPartAngles(p, 0x4000, 0x6000, 0);
    SetPartScale(p, 0.0684959963f);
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
        SetPartScale(p, 0.1232927963f);
        effect_debug_log(g_msg_change_PPMID_FP_PDT_UZ_BAJ01);
    }
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    return _pppRunPart(p, PARTICLE_STEP_CALLBACKS) == 0;
}
