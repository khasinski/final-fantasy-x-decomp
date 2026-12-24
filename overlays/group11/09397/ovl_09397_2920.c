#include "color_track.h"
#include "p8_task_vector.h"
#include "p8_types.h"

#include "ovl_resident.h"
#include "externs.h"
typedef struct {
    u8 pad00[0x10];
    float f10;
    u8 pad14[0x2C];
} Sub1110_9397;

typedef struct {
    u8 pad00[0xC4];
    float fC4;
    u8 padC8[0x8];
    u_long128 qD0;
    float fE0;
    float fE4;
    float fE8;
} Spawn9397;

typedef struct {
    u8 pad00[0x2C];
    int w2C;
} TaskArg9397;

typedef struct {
    u8 pad0000[0xE44];
    float fE44;
    u8 pad0E48[0x8];
    u_long128 qE50;
    ColorTrack subE60[4];
    u8 pad10E0[0x30];
    Sub1110_9397 sub1110;
    u8 pad1150[0x40];
    u8 sub1190[0x2B8];
    float f1448;
    int w144C;
    int w1450;
    int w1454;
    int w1458;
} Obj9397_B;

extern int g_flash_delay_frames[];
extern int g_flash_duration_frames[];
extern Obj9397_B *g_scene_work;
extern void dissolve_death_uv_shell_task(P8Task *);

extern Spawn9397 *particle_obj_pool_alloc(void);
extern void particle_mgr_start(void *, void *, int, int, int, int, float);

/* Start four intro screen flashes, warm directional lighting, and a gray fade for dissolve death. */
void dissolve_death_intro_flashes_start(void)
{
    float lightColor[4];
    float lightDir[2];
    Obj9397_B *work = g_scene_work;
    ColorTrack *flash = work->subE60;
    Sub1110_9397 *fade = &work->sub1110;
    u8 *lightMgr = work->sub1190;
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
    fade->f10 = 0.65f;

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
    Obj9397_B *work = g_scene_work;

    work->w144C = 120;
    work->w1454 = 185;
    work->w1458 = 185;
    work->w1450 = 120;
    work->f1448 = 0.0f;
    effect_task_enqueue(effect_task_alloc(dissolve_death_uv_shell_task));
}

/* Periodically allocate and spawn a rising spark particle around the dissolving character. */
void dissolve_death_spawn_sparks_step(TaskArg9397 *timer)
{
    Obj9397_B *work = g_scene_work;
    Spawn9397 *spark;

    timer->w2C--;
    if (timer->w2C > 0) {
        return;
    }

    timer->w2C = (rand() % 11) + 10;
    spark = particle_obj_pool_alloc();
    if (spark != 0) {
        particle_mgr_start(g_particle_mgr, spark, 1, 0, 0, 0, 0.2f);
        P8CopyTaskVector(&spark->qD0, &work->qE50);
        spark->fC4 = work->fE44;
        spark->fE0 = op_random(30.0f);
        spark->fE4 = op_random(10.0f) + -30.0f;
        spark->fE8 = op_random(30.0f);
    }
}
