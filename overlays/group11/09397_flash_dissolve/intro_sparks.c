#include "shared/script/effect_script.h"
#include "shared/task/task_vector.h"

#include "shared/battle/resident_api.h"
#include "shell_resources.h"

extern int g_flash_delay_frames[];
extern int g_flash_duration_frames[];
extern void dissolve_death_uv_shell_task(P8Task *);

/* Start four intro screen flashes, warm directional lighting, and a gray fade for dissolve death. */
void dissolve_death_intro_flashes_start(void)
{
    float lightColor[4];
    float lightDir[2];
    DissolveDeathWork *work = g_scene_work;
    ColorTrack *flash = work->flashes;
    P8Fade *fade = &work->fades[0];
    LightMgr *lightMgr = &work->lightMgr;
    int i;

    for (i = 0; i < 4; i++, flash++) {
        flash->start[2] = 0xFF;
        flash->start[1] = 0xFF;
        flash->start[0] = 0xFF;
        flash->start[3] = 0x80;
        flash->end[3] = 0;
        flash->end[2] = 0;
        flash->end[1] = 0;
        flash->end[0] = 0;
        flash->delay = g_flash_delay_frames[i];
        flash->blend = 0x48;
        flash->fix = 0;
        effect_color_flash_start(flash, g_flash_duration_frames[i]);
    }

    effect_screen_fade_gray_start(fade, 1.0f, 0.5f, 30, 0);
    fade->end[0] = 0.65f;

    lightColor[0] = 0.0f;
    lightColor[1] = 0.0f;
    lightColor[2] = 0.0f;
    effect_light_mgr_set_color(lightMgr, 0, lightColor, 1);
    effect_light_mgr_set_color(lightMgr, 1, lightColor, 1);
    effect_light_mgr_set_color(lightMgr, 3, lightColor, 1);

    lightColor[0] = 1.0f;
    lightColor[1] = 0.8196078539f;
    lightColor[2] = 0.6823529601f;
    effect_light_mgr_set_color(lightMgr, 2, lightColor, 1);

    lightDir[0] = -1.500983119f;
    lightDir[1] = 0.0f;
    effect_light_mgr_set_dir(lightMgr, 2, lightDir, 1);
}

/* Arm fade counters and enqueue the animated UV-shell overlay task. */
void dissolve_death_uv_shell_start(void)
{
    DissolveDeathWork *work = g_scene_work;

    work->uvFadeIn = 120;
    work->uvFadeOut = 185;
    work->uvFadeOutMax = 185;
    work->uvFadeInMax = 120;
    work->uvScroll = 0.0f;
    effect_task_enqueue(effect_task_alloc(dissolve_death_uv_shell_task));
}

/* Periodically allocate and spawn a rising spark particle around the dissolving character. */
void dissolve_death_spawn_sparks_step(EffectScript *vm)
{
    DissolveDeathWork *work = g_scene_work;
    P8PObj *spark;

    vm->reg[0].number--;
    if (vm->reg[0].number > 0) {
        return;
    }

    vm->reg[0].number = (rand() % 11) + 10;
    spark = particle_obj_pool_alloc();
    if (spark != 0) {
        particle_mgr_start(&g_particle_mgr, spark, 1, 0.2f, 0, 0, 0);
        P8CopyTaskVector(&spark->trans.q, &work->casterPos.q);
        spark->rot.v.y = work->casterYaw;
        spark->offset.v.x = op_random(30.0f);
        spark->offset.v.y = op_random(10.0f) + -30.0f;
        spark->offset.v.z = op_random(30.0f);
    }
}
