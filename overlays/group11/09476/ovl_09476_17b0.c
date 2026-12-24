#include "p8_types.h"
#include "common.h"

#include "../../types/QVec.h"
#include "ovl_resident.h"
#include "externs.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0xC4];
    float fC4;
    u8 padC8[0x8];
    QVec vD0;
    u8 padE0[0x280];
    QVec v360;
    QVec v370;
    u8 pad380[0x4];
    void *p384;
    s32 w388;
    u8 pad38C[0x8];
    s32 w394;
    u8 pad398[0x4];
    s16 h39C;
    u8 pad39E[0x2];
} Elem3A0;

typedef struct {
    u8 pad000[0x5F0];
    P8PObj arr5F0[9];
    u8 pad10A0[0x10];
    Elem3A0 arr10B0[9];
} Work8868;

typedef struct {
    s32 unk0;
    s32 count;
} Work638;

extern u8 g_hit_sound_cmds[];
extern Work638 g_targets;
extern Work8868 *g_scene;

extern void effect_target_get_pos(int, QVec *, int);
extern void wakizashi_wave_trail_cb(void);
extern void particle_projectile_start(void *, int, float);
extern float vec3_distance(QVec *, QVec *);
extern int effect_target_is_flying(int);
extern void particle_apply_damage(void);
extern int particle_mgr_start(void *, void *, int, int, int, void *, float);
extern void wakizashi_hit_vibrate_cb(P8PObj *);
extern s32 effect_target_get_chr_id(int);
extern void effect_sound_seq_init(void *, void *, void *);

static __inline__ void copy_q(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

void wakizashi_waves_launch(void)
{
    QVec v0;
    QVec v1;
    Work8868 *w = g_scene;
    Elem3A0 *e1 = w->arr10B0;
    int i;

    effect_target_get_pos(-1, &v0, 3);
    for (i = 0; i < g_targets.count; i++, e1++) {
        float minY;
        float dist;
        int mode;
        float rate;
        float ang;
        P8PObj *e2;
        void *mem;

        effect_target_get_pos(i, &v1, 3);
        minY = v0.f[1] - 1.0f;
        v1.f[1] = v0.f[1];
        copy_q(&e1->vD0, &v0);
        copy_q(&e1->v360, &v1);

        e1->p384 = (void *)wakizashi_wave_trail_cb;
        e1->w388 = 0;
        e1->w394 = 0;
        e1->h39C = 2;
        particle_projectile_start(e1, 1, 20.0f);

        e1->v360.f[0] += e1->v370.f[0] * 4.0f;
        e1->v360.f[1] += e1->v370.f[1] * 4.0f;
        e1->v360.f[2] += e1->v370.f[2] * 4.0f;

        e2 = &w->arr5F0[i];
        dist = vec3_distance(&v0, &v1) + 10.0f;
        if (effect_target_is_flying(i) == 0) {
            mode = 2;
            v1.f[1] -= 1.0f;
        } else {
            effect_target_get_pos(i, &v1, 1);
            mode = 1;
            if (minY < v1.f[1]) {
                v1.f[1] = minY;
            }
        }

        rate = (op_random(0.3f) + 1.0f) * 0.036f;
        particle_mgr_start(g_particle_mgr, e2, mode, (int)(dist / 20.0f), 0, (void *)particle_apply_damage, rate);
        e2->on_tick = wakizashi_hit_vibrate_cb;
        e2->param.chr = effect_target_get_chr_id(i);
        copy_q(&e2->trans, &v1);

        ang = e1->fC4 + 3.1415927f;
        if (ang > 3.1415927f) {
            ang -= 6.2831855f;
        } else if (ang < -3.1415927f) {
            ang += 6.2831855f;
        }
        e2->rot.v.y = ang;

        mem = (u8 *)w + 0x3180 + (i << 6);
        effect_sound_seq_init(mem, g_effect_oef2_data, g_hit_sound_cmds);
        e2->attachment = mem;
    }
}
