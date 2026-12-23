#include "p8_motion.h"
#include "color_track.h"
#include "p8_effects.h"
#include "p8_particle_setup.h"
#include "vu0.h"
#include "externs.h"

typedef struct Ovl09293Fade {
    u8 pad00[0x04];
    float f04;
    u8 pad08[0x0C];
    float f14;
    u8 pad18[0x28];
} Ovl09293Fade;

typedef union Ovl09293Vec {
    float f[4];
    u_long128 q;
} Ovl09293Vec;

extern u8 D_01B00040[];
extern u8 D_01B00658[];
extern const P8MotCmd D_01B006F0[];
extern int D_01B00738[];
extern void shape_draw_work_reset_packet(P8Task *);
extern void death_effect_update_task(P8Task *);
extern void death_blade_spark_emitter_task(P8Task *);
extern u8 death_sync_par_to_bone45_cb[];
extern u8 death_aura_activate_cb[];
extern int D_01B074D0;
extern P8Motion D_01B074D8;
extern P8PObj D_01B07760[];
extern ColorTrack D_01B08000;
extern Ovl09293Fade D_01B080A0[];
extern P8SoundFollower D_01B08120;
extern u8 *D_01B08180;
extern u8 *D_01B08184;
extern P8PppMgr D_01B08190;
extern u8 *D_01B081D0;
extern u8 *D_01B081D4;
extern u8 D_01BB65C0[];

void death_aura_nodes_init(void);
void death_target_apply_tex_and_mdc(void);
void effect_targets_init_field(int a0);
float effect_target_get_yaw(int a0);
void effect_target_get_pos(int a0, float *a1, int a2);
void effect_target_set_draw_en_effect(int a0, int a1);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
void effect_set_map_color_mod(int a0);
P8Task *effect_task_alloc(P8TaskFn);
void effect_task_enqueue(P8Task *a0);
void particle_mgr_init(void *a0, void *a1, void *a2, int a3);
void *particle_mgr_start(void *a0, void *a1, int a2, int a3, int a4, void *a5, float a6);
void simple_particle_pool_init(void *a0, int a1);
void effect_color_flash_start(void *a0, int a1);
void effect_screen_fade_gray_start(void *a0, int a1, int a2, float a3, float a4);
void effect_sound_follower_start(P8SoundFollower *a0, void *a1, void *a2, int a3);

int dissolve_death_scene_init(void)
{
    u8 *base = D_01BB65C0;
    float v00[4];
    float dir;
    P8PppMgr *mgr;
    P8PObj *p;
    P8Task *t;

    D_01B081D0 = base;
    D_01B081D4 = base + 0x40000;
    D_01B08184 = base + 0x140000;
    D_01B08180 = base + 0x150000;

    D_01B00738[0] = 0x14;
    D_01B00738[1] = 0;
    effect_targets_init_field(D_01B074D0);

    mgr = &D_01B08190;
    mgr->cfg = P8ParticleConfig(&D_01B0D520, 0);
    particle_mgr_init(mgr, D_01B00040, D_01B081D0, 0x40000);

    effect_target_get_pos(-1, v00, 0);
    dir = effect_target_get_yaw(-1);

    p = &D_01B07760[0];
    particle_mgr_start(&D_01B08190, p, 3, 10, -1, 0, 0.06f);
    MMI_COPY_VEC_A3(p->trans.f, v00);
    p->rot.v.y = dir;
    p->trans.f[1] -= 30.0;

    p = &D_01B07760[1];
    particle_mgr_start(&D_01B08190, p, 3, 35, -1, 0, 0.06f);
    MMI_COPY_VEC_A3(p->trans.f, v00);
    p->rot.v.y = dir;
    p->trans.f[1] -= 30.0;

    p = &D_01B07760[2];
    particle_mgr_start(&D_01B08190, p, 1, 98, 0, death_sync_par_to_bone45_cb, 0.6f);
    p->offset.v.x += 500.0f;

    p = &D_01B07760[3];
    particle_mgr_start(&D_01B08190, p, 4, 118, -1, 0, 0.03f);
    MMI_COPY_VEC_A3(p->trans.f, v00);
    p->rot.v.y = dir;
    p->trans.f[1] -= 10.0f;
    p->offset.v.z -= 20.0f;

    p = &D_01B07760[4];
    particle_mgr_start(&D_01B08190, p, 5, 168, -1, 0, 0.52f);
    MMI_COPY_VEC_A3(p->trans.f, v00);
    p->rot.v.y = dir;
    p->trans.f[1] -= 20.0f;
    p->offset.v.z -= 5.0f;

    p = &D_01B07760[5];
    particle_mgr_start(&D_01B08190, p, 2, 208, 0, death_aura_activate_cb, 0.32f);
    MMI_COPY_VEC_A3(p->trans.f, v00);
    p->rot.v.y = dir;
    p->trans.f[1] -= 12.0f;
    p->offset.v.z -= 7.0f;

    death_target_apply_tex_and_mdc();
    effect_target_set_draw_en_effect(-1, 1);
    death_aura_nodes_init();

    D_01B08188 = 0;
    D_01B0818C = 0;

    effect_sound_follower_start(&D_01B08120, &D_01B0D520, D_01B00658, 1);
    D_01B08120.target = -1;

    D_01B08000.start[2] = 0x40;
    D_01B08000.start[1] = 0x40;
    D_01B08000.start[0] = 0x40;
    D_01B08000.start[3] = 0x80;
    D_01B08000.end[0] = 0x40;
    D_01B08000.end[1] = 0x40;
    D_01B08000.end[2] = 0x40;
    D_01B08000.end[3] = 0;
    D_01B08000.delay = 0;
    D_01B08000.blend = 0x48;
    D_01B08000.fix = 0;
    effect_color_flash_start(&D_01B08000, 0x18);

    effect_screen_fade_gray_start(&D_01B080A0[0], 0x5A, 0, 1.0f, 0.45f);
    D_01B080A0[0].f14 = 0.5f;
    effect_screen_fade_gray_start(&D_01B080A0[1], 0x5A, 0x15E, 0.45f, 1.0f);
    D_01B080A0[1].f04 = 0.5f;

    effect_set_map_color_mod(1);
    effect_motion_seq_init(-1, &D_01B074D8, D_01B006F0);

    t = effect_task_alloc(shape_draw_work_reset_packet);
    t->group = 1;
    effect_task_enqueue(t);

    t = effect_task_alloc(death_blade_spark_emitter_task);
    t->arg.half[0] = 0;
    t->arg.half[1] = 0x19;
    effect_task_enqueue(t);

    t = effect_task_alloc(death_blade_spark_emitter_task);
    t->arg.half[0] = 0x3C;
    t->arg.half[1] = 0x1A;
    effect_task_enqueue(t);

    t = effect_task_alloc(death_blade_spark_emitter_task);
    t->arg.half[0] = 0x69;
    t->arg.half[1] = 0x0C;
    effect_task_enqueue(t);

    simple_particle_pool_init(base + 0x190000, 0x100);

    t = effect_task_alloc(death_effect_update_task);
    t->group = 2;
    effect_task_enqueue(t);

    return 0;
}
