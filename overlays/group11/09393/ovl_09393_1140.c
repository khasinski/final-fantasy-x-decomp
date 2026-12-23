#include "particle_shake.h"
/* EE Battle-Effect Overlay: group 0x11, file 09393 (0x01B01140..0x01B012D4)
 * Load base: 0x01B00000, .text: 0x01B01140..0x01B012D4 (1 function)
 */
#include "common.h"
#include "vu0.h"

#include "ovl_vec.h"
typedef struct Ovl09393Ctx {
    u8 pad00[0xC4];
    float fC4;
    u8 padC8[0x08];
    Vec4 pos;
    Vec4 vecE0;
    u8 padF0[0x40];
} Ovl09393Ctx;

typedef struct Sub1A60 {
    u8 pad00[0x14];
    float f14;
} Sub1A60;

typedef struct Work09393_09393_1140 {
    u8 pad0000[0x4C0];
    Ovl09393Ctx ctx[5];       /* 0x4C0 */
    u8 pad0AB0[0xF64];
    float unk1A14;       /* 0x1A14 */
    u8 pad1A18[0x08];
    Vec4 unk1A20;        /* 0x1A20 */
    ParticleShake unk1A30;       /* 0x1A30 */
    Sub1A60 unk1A60;     /* 0x1A60 */
} Work09393_09393_1140;

extern Vec4 g_impact_particle_offsets[5];
extern int g_impact_particle_delay_frames[5];
extern u8 g_particle_mgr[];
extern Work09393_09393_1140 *g_scene_work;

float op_random_p(float);
void particle_mgr_start(void *, void *, int, int, float, int, void *);
void effect_screen_shake_start(ParticleShake *, int);
void effect_screen_fade_gray_start(void *, int, int, float, float);

void hellbiter_boss_impact_cb(void)
{
    Work09393_09393_1140 *w = g_scene_work;
    Ovl09393Ctx *ctx = w->ctx;
    Vec4 *vpos = &w->unk1A20;
    ParticleShake *sub = &w->unk1A30;
    Sub1A60 *sub2 = &w->unk1A60;
    int i;

    for (i = 0; i < 5; i++) {
        particle_mgr_start(g_particle_mgr, ctx, 2, g_impact_particle_delay_frames[i],
                      (op_random_p(0.5f) + 1.0f) * 0.15f, 0, 0);
        ctx->fC4 = w->unk1A14;
        {
            Vec4 *vp = &ctx->pos;
            MMI_COPY_VEC_A3(vp, vpos);
        }
        {
            Vec4 *ve = &ctx->vecE0;
            Vec4 *vs = &g_impact_particle_offsets[i];
            MMI_COPY_VEC_A3(ve, vs);
        }
        ctx++;
    }

    effect_screen_shake_start(sub, 0x19);
    sub->curve[0][0] = 0.0f;
    sub->curve[0][2] = 0.0f;
    sub->curve[1][2] = 0.0f;
    sub->curve[0][1] = 0.2f;
    sub->curve[1][0] = 5.0f;
    sub->curve[1][1] = 5.0f;
    sub->flags |= 3;
    sub->delay = 0xC;
    effect_screen_fade_gray_start(sub2, 0x1E, 0, 1.0f, 0.5f);
    sub2->f14 = 0.65f;
}
