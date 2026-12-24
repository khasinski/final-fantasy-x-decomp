#include "particle_shake.h"
#include "p8_types.h"
#include "vu0.h"
#include "externs.h"

typedef struct {
    u8 pad000[0x250];
    float f250;
    float f254;
    float f258;
} SubC30_9394;

typedef struct {
    u8 pad000[0x130];
    P8PObj sub130;
    u8 pad260[0x724];
    float f984;
    u8 pad988[0x8];
    u_long128 q990;
    u8 pad9A0[0x178];
    ParticleShake subB18[3];
    u8 padBA8[0x8];
    u8 subBB0[0x80];
    SubC30_9394 subC30;
    u8 padE8C[0x14];
    int wEA0;
    int wEA4;
    int wEA8;
    int wEAC;
    int wEB0;
    int wEB4;
    int wEB8;
} Obj9394_2;

extern Obj9394_2 *g_scene_work;
extern void metamorphosis2_uv_shell_task(P8Task *);

extern void effect_screen_shake_start(ParticleShake *, int);
extern void effect_light_mgr_set_dir(void *, int, float *, int);
extern void effect_light_mgr_set_color(void *, int, float *, int);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);

void metamorphosis2_intro_quake_start(void)
{
    float v3[4];
    float v2[2];
    Obj9394_2 *s0 = g_scene_work;
    P8PObj *s1 = &s0->sub130;
    ParticleShake *s3;
    SubC30_9394 *s2;

    particle_mgr_start(g_particle_mgr, s1, 1, 0.23f, 0, 0, 0);
    MMI_COPY_VEC_A3((u8 *)s0 + 0x200, &s0->q990);
    s1->rot.v.y = s0->f984;
    s1->trans.v.y -= 0.5f;
    s3 = &s0->subB18[0];
    s2 = &s0->subC30;
    effect_screen_fade_gray_start(s0->subBB0, 30, 0, 1.0f, 0.5f);

    effect_screen_shake_start(s3, 150);
    s3->curve[0][0] = 0.0f;
    s3->curve[0][1] = 0.2f;
    s3->curve[0][2] = 0.0f;
    s3->curve[1][0] = 0.0f;
    s3->curve[1][1] = 5.0f;
    s3->curve[1][2] = 0.5f;
    s3->flags |= 3;

    s3 = &s0->subB18[1];
    effect_screen_shake_start(s3, 100);
    s3->curve[0][0] = 0.0f;
    s3->curve[0][1] = 0.2f;
    s3->curve[0][2] = 0.0f;
    s3->curve[1][0] = 0.5f;
    s3->curve[1][1] = 5.0f;
    s3->curve[1][2] = 0.0f;
    s3->flags |= 3;
    s3->delay = 150;

    s3 = &s0->subB18[2];
    effect_screen_shake_start(s3, 40);
    s3->curve[0][0] = 0.0f;
    s3->curve[0][1] = 0.2f;
    s3->curve[0][2] = 0.0f;
    s3->curve[1][0] = 4.0f;
    s3->curve[1][1] = 1.0f;
    s3->curve[1][2] = 0.0f;
    s3->flags |= 3;
    s3->delay = 352;

    v2[0] = 2.4434611797332764f;
    v2[1] = -3.071779727935791f;
    effect_light_mgr_set_dir(s2, 2, v2, 60);

    v3[0] = 0.0f;
    v3[1] = 0.0f;
    v3[2] = 0.0f;
    effect_light_mgr_set_color(s2, 0, v3, 120);
    effect_light_mgr_set_color(s2, 1, v3, 120);

    v3[0] = 0.8f;
    v3[1] = 0.8352941274642944f;
    v3[2] = 1.0f;
    effect_light_mgr_set_color(s2, 2, v3, 120);

    v3[0] = s2->f250 * 0.5f;
    v3[1] = s2->f254 * 0.5f;
    v3[2] = s2->f258 * 0.5f;
    effect_light_mgr_set_color(s2, 3, v3, 120);
}

void metamorphosis2_uv_shell_start(void)
{
    Obj9394_2 *v0 = g_scene_work;

    v0->wEA0 = 0;
    v0->wEA4 = 30;
    v0->wEA8 = 30;
    v0->wEAC = 222;
    v0->wEB0 = 222;
    effect_task_enqueue(effect_task_alloc(metamorphosis2_uv_shell_task));
}

void metamorphosis2_bone_motes_start(void)
{
    Obj9394_2 *v1 = g_scene_work;

    v1->wEB4 = 100;
    v1->wEB8 = 100;
}
