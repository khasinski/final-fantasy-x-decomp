#include "p8_particle_setup.h"
#include "p8_motion.h"
#include "particle_projectile.h"
/* Battle-effect overlay 09304: 0x01B00A00..0x01B00DC4 */
#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
extern u8 g_data_0040[];
extern u8 g_data_0540[];
extern s32 g_tbl_0558[];
extern const P8MotCmd g_data_0588[];
extern void shape_draw_work_reset_packet(P8Task *);
extern void effect_script_particles_poll(P8Task *);
extern P8Motion g_data_59d8;
extern ParticleProjectile g_proj_5a00[];
extern u8 *g_ptr_7250;
extern P8PppMgr g_mgr_7258;
extern P8PObj g_slot_73d0;
extern float g_vec_74a0[4];
extern u8 *g_ptr_7630;
extern u8 *g_ptr_7634;
extern u8 g_buf_01B58C00[];

extern void spines_impact_cb(ParticleProjectile *);
extern float effect_target_get_yaw(int);
extern void effect_target_get_pos(int, float *, int);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(void *);
extern void particle_mgr_init(void *, void *, void *, int);
extern P8PObj *particle_mgr_start(P8PppMgr *, P8PObj *, int, int, int, P8PObjFn, float);
extern ShapeAnimation **particle_mgr_get_shape_anim(P8PppMgr *, int);
extern void vec3_add_rotated_offset(float *, float *, float *);
extern void animated_trail_init(AnimatedTrail *, ShapeAnimation *, float *);
extern void particle_projectile_start(void *, int, float);

int spines_scene_init(void)
{
    float mtx[16];
    float vec40[4];
    float vec50[4];
    float vec60[4];
    u8 *base;
    P8PppMgr *mgr = &g_mgr_7258;
    float *vec = g_vec_74a0;
    int i;
    s32 *tbl;
    ParticleProjectile *proj;
    float *v50;
    P8Task *p;

    base = g_buf_01B58C00;
    {
        /* DEBT(REG): Use a1 for the packet buffer during heap setup. */
        register u8 *_a1 __asm__("$5") = base + 0x40000;
        g_ptr_7634 = _a1;
    }
    g_ptr_7250 = base + 0x140000;
    g_ptr_7630 = base;

    mgr->cfg = P8ParticleConfig(g_buf_c960, 0);
    particle_mgr_init(mgr, g_data_0040, g_ptr_7630, 0x40000);
    particle_mgr_start(mgr, &g_slot_73d0, 1, 0x12, 0, 0, 0.12f);

    effect_target_get_pos(-1, vec, 0);
    g_slot_73d0.rot.v.y = effect_target_get_yaw(-1);
    g_slot_73d0.trans.f[1] -= 10.0f;

    base += 0x160000;
    effect_sound_seq_init(base, g_buf_c960, g_data_0540);
    g_slot_73d0.attachment = base;

    v50 = vec50;
    effect_target_get_pos(0, v50, 1);
    vec3_dir_to_pitch_yaw(vec40, vec, v50);
    vec40[0] = 0.0f;
    vec60[0] = 0.0f;
    vec60[1] = 0.0f;
    vec60[2] = -12.0f;
    vec3_add_rotated_offset(vec40, vec, vec60);
    proj = g_proj_5a00;
    vec3_dir_to_pitch_yaw(vec40, v50, vec);

    sceVu0UnitMatrix(mtx);
    sceVu0RotMatrixY(mtx, mtx, vec40[1]);

    tbl = g_tbl_0558;
    for (i = 0; i < 5; i++, proj++, tbl++) {
        s32 val = *tbl + 0x14;

        particle_mgr_start(mgr, &proj->object, 2, val, 0, 0, 0.01f);
        sceVu0CopyVector(proj->object.trans.f, vec);

        vec60[0] = op_random(1.0f);
        vec60[1] = op_random(2.2f);
        vec60[2] = -2.0f;
        vec60[3] = 1.0f;
        sceVu0ApplyMatrix(vec60, mtx, vec60);
        vec60[3] = 0.0f;

        sceVu0AddVector(proj->object.trans.f, proj->object.trans.f, vec60);
        sceVu0CopyVector(proj->target, v50);
        sceVu0AddVector(proj->target, proj->target, vec60);

        proj->index = i;
        proj->manager = &g_mgr_7258;
        proj->onHit = spines_impact_cb;
        proj->delay = val;
        proj->trailScale = 0.03f;
        proj->onMove = 0;
        proj->flags = 1;

        animated_trail_init(&proj->trail, *particle_mgr_get_shape_anim(mgr, 0), proj->object.trans.f);

        proj->trail.spacing = 0.5f;
        proj->trail.startColor.rgba[0] = 0x20;
        proj->trail.startColor.rgba[2] = 0xC0;
        proj->trail.steps = 0x40;
        proj->trail.startColor.rgba[1] = 0x40;

        particle_projectile_start(proj, 1, 8.0f);
    }

    effect_motion_seq_init(-1, &g_data_59d8, g_data_0588);

    p = effect_task_alloc(shape_draw_work_reset_packet);
    p->group = 1;
    effect_task_enqueue(p);

    p = effect_task_alloc(effect_script_particles_poll);
    p->group = 2;
    effect_task_enqueue(p);

    return 0;
}
