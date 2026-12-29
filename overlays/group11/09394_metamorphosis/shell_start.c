#include "vu0.h"
#include "shell_resources.h"

extern void metamorphosis2_uv_shell_task(P8Task *);

/* Start the Metamorphosis2 intro burst, screen fade, three-stage camera shake, and cool blue lighting. */
void metamorphosis2_intro_quake_start(void)
{
    float lightColor[4];
    float lightDir[2];
    Metamorphosis2Work *work = g_scene_work;
    P8PObj *aura = &work->parts[1];
    ParticleShake *shake;
    LightMgr *lightMgr;

    particle_mgr_start(&g_particle_mgr, aura, 1, 0.23f, 0, 0, 0);
    MMI_COPY_VEC_A3(&work->parts[1].trans.q, &work->casterPos.q);
    aura->rot.v.y = work->casterYaw;
    aura->trans.v.y -= 0.5f;
    shake = &work->shakes[0];
    lightMgr = &work->lightMgr;
    effect_screen_fade_gray_start(&work->fades[0], 1.0f, 0.5f, 30, 0);

    effect_screen_shake_start(shake, 150);
    shake->curve[0][0] = 0.0f;
    shake->curve[0][1] = 0.2f;
    shake->curve[0][2] = 0.0f;
    shake->curve[1][0] = 0.0f;
    shake->curve[1][1] = 5.0f;
    shake->curve[1][2] = 0.5f;
    shake->flags |= 3;

    shake = &work->shakes[1];
    effect_screen_shake_start(shake, 100);
    shake->curve[0][0] = 0.0f;
    shake->curve[0][1] = 0.2f;
    shake->curve[0][2] = 0.0f;
    shake->curve[1][0] = 0.5f;
    shake->curve[1][1] = 5.0f;
    shake->curve[1][2] = 0.0f;
    shake->flags |= 3;
    shake->delay = 150;

    shake = &work->shakes[2];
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

    lightColor[0] = lightMgr->orig_col[3][0] * 0.5f;
    lightColor[1] = lightMgr->orig_col[3][1] * 0.5f;
    lightColor[2] = lightMgr->orig_col[3][2] * 0.5f;
    effect_light_mgr_set_color(lightMgr, 3, lightColor, 120);
}

/* Arm fade counters and enqueue the animated UV-shell overlay task. */
void metamorphosis2_uv_shell_start(void)
{
    Metamorphosis2Work *work = g_scene_work;

    work->uvScroll = 0.0f;
    work->fadeInFrames = 30;
    work->fadeInDuration = 30;
    work->fadeOutFrames = 222;
    work->fadeOutDuration = 222;
    effect_task_enqueue(effect_task_alloc(metamorphosis2_uv_shell_task));
}

/* Arm the 100-frame bone-mote emission window. */
void metamorphosis2_bone_motes_start(void)
{
    Metamorphosis2Work *work = g_scene_work;

    work->moteTimer = 100;
    work->moteMaxTimer = 100;
}
