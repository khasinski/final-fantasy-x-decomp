#include "p8_motion.h"
#include "haze_scene.h"
#include "p8_particle_setup.h"

extern u8 D_01B9A340[];
extern u8 D_01B00040[];
extern const P8MotCmd D_01B004E0[];
extern P8Motion D_01B062F8;
extern u8 *D_01B0631C;
extern P8PObj D_01B06360;
extern u8 *D_01B066F0;
extern u8 *D_01B066F4;

extern void shape_draw_work_reset_packet(P8Task *);
extern void effect_script_particles_poll(P8Task *);
extern void karma_spawn_trails_task(P8Task *);
extern void func_01B01248(P8PObj *);

extern void particle_mgr_init(P8PppMgr *, void *, void *, int);
extern void effect_target_get_pos(int, void *, int);
extern float effect_target_get_yaw(int);
extern void vec3_dir_to_pitch_yaw(float *, float *, float *);
extern void effect_set_map_color_mod(int);
extern void effect_se_play(void *, int, int, int);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);

int karma_scene_init(void)
{
    float v0[4];
    float v1[4];
    float v2[4];
    u8 *p;
    HazeScene *scene;
    P8Fade *fade;
    P8Task *proc;
    P8PppMgr *manager;

    p = D_01B9A340;
    D_01B066F0 = p;
    D_01B066F4 = p + 0x40000;
    D_01B0631C = p + 0x140000;
    D_01B06318 = (HazeScene *)(p + 0x180000);

    manager = &D_01B06320;
    manager->cfg = P8ParticleConfig(&D_01B0BCC0, 0);
    particle_mgr_init(manager, D_01B00040, D_01B066F0, 0x40000);
    particle_mgr_start(manager, &D_01B06360, 0, 0x1E, 0, 0, 0.055f);
    effect_target_get_pos(-1, D_01B06360.trans.f, 0);
    D_01B06360.rot.v.y = effect_target_get_yaw(-1);
    D_01B06360.on_tick = func_01B01248;

    scene = D_01B06318;
    effect_target_get_pos(-1, v0, 0);
    fade = scene->fades;
    effect_target_get_pos(0, v1, 0);
    vec3_dir_to_pitch_yaw(v2, v1, v0);

    scene->yaw = v2[1];
    scene->spawnDelay = 0x32;
    scene->pending = 8;
    scene->finished = 0;

    effect_screen_fade_gray_start(fade, 0x3C, 0, 1.0f, 0.5f);
    fade->end[0] = 0.7f;
    fade->end[2] = 0.7f;
    effect_set_map_color_mod(1);
    effect_se_play(&D_01B0BCC0, 0, 0x40, 0x100);
    effect_motion_seq_init(-1, &D_01B062F8, D_01B004E0);

    proc = effect_task_alloc(shape_draw_work_reset_packet);
    proc->group = 1;
    effect_task_enqueue(proc);

    proc = effect_task_alloc(karma_spawn_trails_task);
    effect_task_enqueue(proc);

    proc = effect_task_alloc(effect_script_particles_poll);
    proc->group = 2;
    effect_task_enqueue(proc);

    return 0;
}
