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

extern void effect_light_mgr_set_color(void *, int, float *, int);
extern void effect_light_mgr_set_dir(void *, int, float *, int);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern Spawn9397 *particle_obj_pool_alloc(void);
extern void particle_mgr_start(void *, void *, int, float, int, int, int);

void dissolve_death_intro_flashes_start(void)
{
    float v3[4];
    float v2[2];
    Obj9397_B *v1 = g_scene_work;
    ColorTrack *s0 = v1->subE60;
    Sub1110_9397 *s6 = &v1->sub1110;
    u8 *s5 = v1->sub1190;
    int i;

    for (i = 0; i < 4; i++, s0++) {
        s0->start[2] = 0xFF;
        s0->start[1] = 0xFF;
        s0->start[0] = 0xFF;
        s0->start[3] = 0x80;
        s0->end[3] = 0;
        s0->end[2] = 0;
        s0->end[1] = 0;
        s0->end[0] = 0;
        s0->delay = g_flash_delay_frames[i];
        s0->blend = 0x48;
        s0->fix = 0;
        effect_color_flash_start(s0, g_flash_duration_frames[i]);
    }

    effect_screen_fade_gray_start(s6, 30, 0, 1.0f, 0.5f);
    s6->f10 = 0.65f;

    v3[0] = 0.0f;
    v3[1] = 0.0f;
    v3[2] = 0.0f;
    effect_light_mgr_set_color(s5, 0, v3, 1);
    effect_light_mgr_set_color(s5, 1, v3, 1);
    effect_light_mgr_set_color(s5, 3, v3, 1);

    v3[0] = 1.0f;
    v3[1] = 0.8196078539f;
    v3[2] = 0.6823529601f;
    effect_light_mgr_set_color(s5, 2, v3, 1);

    v2[0] = -1.500983119f;
    v2[1] = 0.0f;
    effect_light_mgr_set_dir(s5, 2, v2, 1);
}

void dissolve_death_uv_shell_start(void)
{
    Obj9397_B *v0 = g_scene_work;

    v0->w144C = 120;
    v0->w1454 = 185;
    v0->w1458 = 185;
    v0->w1450 = 120;
    v0->f1448 = 0.0f;
    effect_task_enqueue(effect_task_alloc(dissolve_death_uv_shell_task));
}

void dissolve_death_spawn_sparks_step(TaskArg9397 *a0)
{
    Obj9397_B *s1 = g_scene_work;
    Spawn9397 *s0;

    a0->w2C--;
    if (a0->w2C > 0) {
        return;
    }

    a0->w2C = (rand() % 11) + 10;
    s0 = particle_obj_pool_alloc();
    if (s0 != 0) {
        particle_mgr_start(g_particle_mgr, s0, 1, 0.2f, 0, 0, 0);
        P8CopyTaskVector(&s0->qD0, &s1->qE50);
        s0->fC4 = s1->fE44;
        s0->fE0 = op_random(30.0f);
        s0->fE4 = op_random(10.0f) + -30.0f;
        s0->fE8 = op_random(30.0f);
    }
}
