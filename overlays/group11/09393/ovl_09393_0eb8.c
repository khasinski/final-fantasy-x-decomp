/* EE Battle-Effect Overlay: group 0x11, file 09393 (shared 0x01B00EB8..0x01B0113C, also in 09635)
 * Load base: 0x01B00000, .text: 0x01B00EB8..0x01B0113C (4 functions)
 */
#include "p8_motion.h"
#include "scene.h"

/* Same layout as P8Targets; typed chrs[] avoids pointer-to-sptr cast on handles[0x20..0x22]. */
typedef struct Cfg09393_09393_0eb8 {
    int unk00;
    int count;
    u8 pad08[0x0C];
    u8 ids[0xB0];
    void *chrs[3];
} Cfg09393_09393_0eb8;

extern Cfg09393_09393_0eb8 g_targets;
extern int g_effect_id;
extern u8 g_particle_mgr[];
extern void *g_ppp_packet_buf;
extern int g_caster_motion_seq_done;
extern P8Motion g_head_motion_seqs[3];
extern HellbiterWork *g_scene_work;

void Ch_Dispose(void *v);
int Ch_EnClip(void *chr, int enable);
void MsEffectTerminate(int eff_id);

void *effect_target_get_handle(int idx);
float effect_target_get_yaw(int a0);
void effect_target_get_pos(int a0, void *a1, int a2);
void effect_target_set_hide_effect(int idx, int val);
void effect_target_set_org_mtx(int idx, void *dst);
void *effect_chr_alloc_with_mgrp(int id);
void effect_chr_dispose_with_mgrp(int id);
int particle_mgr_update(void *a0, void *a1);

void hellbiter_particles_task(void)
{
    HellbiterWork *w = g_scene_work;

    if (particle_mgr_update(g_particle_mgr, g_ppp_packet_buf) == 1 && w->finished == 1) {
        MsEffectTerminate(g_effect_id);
    }
}

void hellbiter_work_init(void)
{
    HellbiterWork *w = g_scene_work;
    int i;

    w->unk1A10 = 0;
    w->casterYaw = effect_target_get_yaw(-1);
    w->unk1A18 = 0;
    w->unk1A1C = 0;
    effect_target_get_pos(-1, w->casterPos.f, 3);
    w->finished = 0;
    g_caster_motion_seq_done = 1;
    for (i = 2; i >= 0; i--) {
        g_head_motion_seqs[i].done = 1;
    }
}

void hellbiter_dispose_head_chrs(void)
{
    effect_target_set_hide_effect(0, 1);
    effect_target_set_hide_effect(1, 1);
    effect_target_set_hide_effect(2, 1);
    Ch_Dispose(effect_target_get_handle(0));
    Ch_Dispose(effect_target_get_handle(1));
    Ch_Dispose(effect_target_get_handle(2));
    effect_chr_dispose_with_mgrp(0x10AF);
}

void hellbiter_alloc_head_chrs(void)
{
    HellbiterWork *w = g_scene_work;
    Cfg09393_09393_0eb8 *p = &g_targets;
    void *c;
    int i;

    c = effect_chr_alloc_with_mgrp(0x10AF);
    p->chrs[0] = c;
    p->ids[0] = 0x20;
    Ch_EnClip(c, 0);

    c = effect_chr_alloc_with_mgrp(0x10AF);
    p->chrs[1] = c;
    p->ids[1] = 0x21;
    Ch_EnClip(c, 0);

    c = effect_chr_alloc_with_mgrp(0x10AF);
    p->chrs[2] = c;
    p->ids[2] = 0x22;
    Ch_EnClip(c, 0);

    for (i = 0; i < 3; i++) {
        effect_target_set_org_mtx(i, &w->headMtx[i]);
        *(int *)&w->headRot[i].f[0] = 0;
        *(int *)&w->headRot[i].f[1] = 0;
        *(int *)&w->headRot[i].f[2] = 0;
        *(int *)&w->headRot[i].f[3] = 0;
        *(int *)&w->headPos[i].f[0] = 0;
        *(int *)&w->headPos[i].f[1] = 0;
        *(int *)&w->headPos[i].f[2] = 0;
        w->headPos[i].v.w = 1.0f;
        effect_target_set_hide_effect(i, 1);
    }
}
