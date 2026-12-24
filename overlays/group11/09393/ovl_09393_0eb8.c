/* EE Battle-Effect Overlay: group 0x11, file 09393 (shared 0x01B00EB8..0x01B0113C, also in 09635)
 * Load base: 0x01B00000, .text: 0x01B00EB8..0x01B0113C (4 functions)
 */
#include "common.h"

typedef struct Sub20 {
    u8 pad00[0x14];
    int unk14;
    u8 pad18[0x08];
} Sub20;

typedef struct Work09393_09393_0eb8 {
    u8 pad0000[0x18F0];
    u8 unk18F0[3][0x40]; /* 0x18F0 */
    float unk19B0[3][4]; /* 0x19B0 */
    float unk19E0[3][4]; /* 0x19E0 */
    int unk1A10;         /* 0x1A10 */
    float unk1A14;       /* 0x1A14 */
    int unk1A18;         /* 0x1A18 */
    int unk1A1C;         /* 0x1A1C */
    u8 unk1A20[0x240];   /* 0x1A20 */
    int unk1C60;         /* 0x1C60 */
} Work09393_09393_0eb8;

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
extern Sub20 g_head_motion_seqs[3];
extern Work09393_09393_0eb8 *g_scene_work;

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
    Work09393_09393_0eb8 *w = g_scene_work;

    if (particle_mgr_update(g_particle_mgr, g_ppp_packet_buf) == 1 && w->unk1C60 == 1) {
        MsEffectTerminate(g_effect_id);
    }
}

void hellbiter_work_init(void)
{
    Work09393_09393_0eb8 *w = g_scene_work;
    int i;

    w->unk1A10 = 0;
    w->unk1A14 = effect_target_get_yaw(-1);
    w->unk1A18 = 0;
    w->unk1A1C = 0;
    effect_target_get_pos(-1, w->unk1A20, 3);
    w->unk1C60 = 0;
    g_caster_motion_seq_done = 1;
    for (i = 2; i >= 0; i--) {
        g_head_motion_seqs[i].unk14 = 1;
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
    Work09393_09393_0eb8 *w = g_scene_work;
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
        effect_target_set_org_mtx(i, w->unk18F0[i]);
        *(int *)&w->unk19B0[i][0] = 0;
        *(int *)&w->unk19B0[i][1] = 0;
        *(int *)&w->unk19B0[i][2] = 0;
        *(int *)&w->unk19B0[i][3] = 0;
        *(int *)&w->unk19E0[i][0] = 0;
        *(int *)&w->unk19E0[i][1] = 0;
        *(int *)&w->unk19E0[i][2] = 0;
        *(float *)((u8 *)w + 0x19EC + i * 0x10) = 1.0f;
        effect_target_set_hide_effect(i, 1);
    }
}
