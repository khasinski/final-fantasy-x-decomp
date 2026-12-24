/* Effect 09304 (Spines): The caster shoots five spines, which are particle projectiles with a trail
 * (ParticleProjectile), within three frames at the first target. Each one starts an impact particle where it arrives.
 * The first impact also plays the hit sound and applies the damage of all targets. */
#include "p8_particle_setup.h"
#include "p8_motion.h"
#include "particle_projectile.h"
#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
extern u8 g_particle_prop_ops[];
extern u8 g_caster_sound_cmds[];
extern s32 g_spine_extra_delay_frames[];
extern const P8MotCmd g_caster_motion_cmds[];
extern void shape_draw_work_reset_packet(P8Task *);
extern void effect_script_particles_poll(P8Task *);
extern P8Motion g_caster_motion_seq;
extern ParticleProjectile g_spines[];
extern u8 *g_shape_packet_buf;
extern P8PppMgr g_particle_mgr;
extern P8PObj g_caster_particle;
extern float g_caster_particle_pos[4];
extern u8 *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern u8 g_work_mem[];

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
    P8PppMgr *mgr = &g_particle_mgr;
    float *vec;
    int i;
    s32 *tbl;
    ParticleProjectile *proj;
    float *v50;
    P8Task *p;

    base = g_work_mem;
    g_ppp_packet_buf = base + 0x40000;
    g_shape_packet_buf = base + 0x140000;
    g_particle_heap_buf = base;

    mgr->cfg = P8ParticleConfig(g_effect_oef2_data, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);
    particle_mgr_start(mgr, &g_caster_particle, 1, 0x12, 0, 0, 0.12f);

    vec = g_caster_particle_pos;
    effect_target_get_pos(-1, vec, 0);
    g_caster_particle.rot.v.y = effect_target_get_yaw(-1);
    g_caster_particle.trans.f[1] -= 10.0f;

    base += 0x160000;
    effect_sound_seq_init(base, g_effect_oef2_data, g_caster_sound_cmds);
    g_caster_particle.attachment = base;

    v50 = vec50;
    effect_target_get_pos(0, v50, 1);
    vec3_dir_to_pitch_yaw(vec40, vec, v50);
    vec40[0] = 0.0f;
    vec60[0] = 0.0f;
    vec60[1] = 0.0f;
    vec60[2] = -12.0f;
    vec3_add_rotated_offset(vec40, vec, vec60);
    proj = g_spines;
    vec3_dir_to_pitch_yaw(vec40, v50, vec);

    sceVu0UnitMatrix(mtx);
    sceVu0RotMatrixY(mtx, mtx, vec40[1]);

    tbl = g_spine_extra_delay_frames;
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
        proj->manager = &g_particle_mgr;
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

    effect_motion_seq_init(-1, &g_caster_motion_seq, g_caster_motion_cmds);

    p = effect_task_alloc(shape_draw_work_reset_packet);
    p->group = 1;
    effect_task_enqueue(p);

    p = effect_task_alloc(effect_script_particles_poll);
    p->group = 2;
    effect_task_enqueue(p);

    return 0;
}
