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


/* Start the Metamorphosis2 intro burst, screen fade, three-stage camera shake, and cool blue lighting. */
void metamorphosis2_intro_quake_start(void)
{
    float lightColor[4];
    float lightDir[2];
    Obj9394_2 *work = g_scene_work;
    P8PObj *aura = &work->sub130;
    ParticleShake *shake;
    SubC30_9394 *lightMgr;

    particle_mgr_start(g_particle_mgr, aura, 1, 0, 0, 0, 0.23f);
    MMI_COPY_VEC_A3((u8 *)work + 0x200, &work->q990);
    aura->rot.v.y = work->f984;
    aura->trans.v.y -= 0.5f;
    shake = &work->subB18[0];
    lightMgr = &work->subC30;
    effect_screen_fade_gray_start(work->subBB0, 1.0f, 0.5f, 30, 0);

    effect_screen_shake_start(shake, 150);
    shake->curve[0][0] = 0.0f;
    shake->curve[0][1] = 0.2f;
    shake->curve[0][2] = 0.0f;
    shake->curve[1][0] = 0.0f;
    shake->curve[1][1] = 5.0f;
    shake->curve[1][2] = 0.5f;
    shake->flags |= 3;

    shake = &work->subB18[1];
    effect_screen_shake_start(shake, 100);
    shake->curve[0][0] = 0.0f;
    shake->curve[0][1] = 0.2f;
    shake->curve[0][2] = 0.0f;
    shake->curve[1][0] = 0.5f;
    shake->curve[1][1] = 5.0f;
    shake->curve[1][2] = 0.0f;
    shake->flags |= 3;
    shake->delay = 150;

    shake = &work->subB18[2];
    effect_screen_shake_start(shake, 40);
    shake->curve[0][0] = 0.0f;
    shake->curve[0][1] = 0.2f;
    shake->curve[0][2] = 0.0f;
    shake->curve[1][0] = 4.0f;
    shake->curve[1][1] = 1.0f;
    shake->curve[1][2] = 0.0f;
    shake->flags |= 3;
    shake->delay = 352;

    lightDir[0] = 2.4434611797332764f;
    lightDir[1] = -3.071779727935791f;
    effect_light_mgr_set_dir(lightMgr, 2, lightDir, 60);

    lightColor[0] = 0.0f;
    lightColor[1] = 0.0f;
    lightColor[2] = 0.0f;
    effect_light_mgr_set_color(lightMgr, 0, lightColor, 120);
    effect_light_mgr_set_color(lightMgr, 1, lightColor, 120);

    lightColor[0] = 0.8f;
    lightColor[1] = 0.8352941274642944f;
    lightColor[2] = 1.0f;
    effect_light_mgr_set_color(lightMgr, 2, lightColor, 120);

    lightColor[0] = lightMgr->f250 * 0.5f;
    lightColor[1] = lightMgr->f254 * 0.5f;
    lightColor[2] = lightMgr->f258 * 0.5f;
    effect_light_mgr_set_color(lightMgr, 3, lightColor, 120);
}

/* Arm fade counters and enqueue the animated UV-shell overlay task. */
void metamorphosis2_uv_shell_start(void)
{
    Obj9394_2 *work = g_scene_work;

    work->wEA0 = 0;
    work->wEA4 = 30;
    work->wEA8 = 30;
    work->wEAC = 222;
    work->wEB0 = 222;
    effect_task_enqueue(effect_task_alloc(metamorphosis2_uv_shell_task));
}

/* Arm the 100-frame bone-mote emission window. */
void metamorphosis2_bone_motes_start(void)
{
    Obj9394_2 *work = g_scene_work;

    work->wEB4 = 100;
    work->wEB8 = 100;
}
