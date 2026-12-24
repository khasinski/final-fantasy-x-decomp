/* Effect 09349 (Meteor Strike): a particle part follows bone 92 of the caster, then a projectile flies from the
 * caster to the first target and leaves a trail of sparks. Two impact parts start when it arrives, and the first of
 * them applies the damage to all targets. This init places every part and computes the arrival time from the
 * distance; the frame task and the callbacks are in ovl_09349_10a0.c and ovl_09349_11a0.c. */
#include "p8_motion.h"
#include "p8_effects.h"
#include "particle_projectile.h"
#include "ffx/oef2.h"
#include "vu0.h"

extern u8 g_heap_base[];
extern u8 *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern u8 *g_shape_packet_buf;
extern int g_meteor_vibrate_delay_frames;
extern int g_hit_vibrate_delay_frames;
extern P8PppMgr g_particle_mgr;
extern P8PObj g_particles[4];
extern ParticleProjectile g_meteor_projectile;
extern P8Fade g_screen_fades[];
extern P8Motion g_caster_motion_seq;
extern Oef2Hdr g_res_data;
extern u8 g_particle_prop_ops[];
extern u8 g_meteor_sound_cmds[];
extern u8 g_hit_sound_cmds[];
extern const P8MotCmd g_caster_motion_cmds[];
extern void shape_draw_work_reset_packet(P8Task *);
extern void meteor_strike_main_task(P8Task *);
extern void meteor_strike_attach_bone92_cb(P8PObj *);
extern void meteor_strike_emit_sparks_cb(ParticleProjectile *);
extern u8 effect_apply_damage_all[];

extern void particle_mgr_init(void *, void *, void *, int);
extern float effect_target_get_ground_y(int);
extern void effect_target_get_pos(int, void *, int);
extern void vec3_dir_to_pitch_yaw(void *, void *, void *);
extern void vec3_add_rotated_offset(void *, void *, void *);
extern int particle_mgr_start(void *, void *, int, float, int, int, void *);
extern void effect_sound_seq_init(void *, void *, void *);
extern void particle_projectile_start(void *, int, float);
extern float vec3_distance(void *, void *);
extern void effect_screen_fade_gray_start(void *, float, float, int, int);
extern void effect_set_map_color_mod(int);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void animated_particle_pool_init(void *, int);

static inline void copy_vec(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

#define COPY_VEC(dst_ptr, src_ptr) copy_vec((dst_ptr), (src_ptr))

int meteor_strike_scene_init(void)
{
    float v00[4];
    float v10[4];
    float v20[4];
    float v30[4];
    u8 *heap = g_heap_base;
    P8PppMgr *mgr;
    P8PObj *obj;
    float y;
    int t;
    float ang;
    P8Task *p;

    float *p10;
    float *p20;

    g_particle_heap_buf = heap;
    g_ppp_packet_buf = heap + 0x40000;
    g_shape_packet_buf = heap + 0x140000;
    mgr = &g_particle_mgr;
    mgr->cfg = op_oef2_a_get(&g_res_data, OEF2_TABLE_PARTICLES, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);

    y = effect_target_get_ground_y(0) - 10.0f;
    p10 = v10;
    effect_target_get_pos(-1, p10, 0);
    p20 = v20;
    effect_target_get_pos(0, p20, 4);
    v20[1] -= 2.0f;
    if (v20[1] > y) {
        v20[1] = y;
    }
    vec3_dir_to_pitch_yaw(v00, p10, p20);
    v30[0] = 0.0f;
    v30[1] = -13.0f;
    v30[2] = -12.0f;
    vec3_add_rotated_offset(v00, p10, v30);

    obj = &g_particles[2];
    particle_mgr_start(mgr, obj, 2, 0.03f, 0, 0, 0);
    effect_target_get_pos(-1, obj->trans.f, 0);
    {
        float *ry = &obj->rot.v.y;
        *ry = v00[1];
    }
    obj->on_tick = meteor_strike_attach_bone92_cb;

    obj = &g_meteor_projectile.object;
    {
        ParticleProjectile *proj = &g_meteor_projectile;
        particle_mgr_start(mgr, obj, 4, 0.1f, 24, 0, 0);
        COPY_VEC(obj->trans.f, p10);
        obj->rot.v.y = v00[1];
        effect_sound_seq_init(heap + 0x168000, &g_res_data, g_meteor_sound_cmds);
        obj->attachment = heap + 0x168000;
        COPY_VEC(proj->target, p20);
        proj->manager = mgr;
        proj->onMove = meteor_strike_emit_sparks_cb;
        proj->onHit = 0;
        proj->delay = 45;
        proj->flags = 0;
        particle_projectile_start(proj, 0, 10.0f);
    }

    obj = &g_particles[3];
    particle_mgr_start(mgr, obj, 3, 0.08f, 45, 0, 0);
    effect_target_get_pos(-1, obj->trans.f, 0);
    COPY_VEC(obj->trans.f, p10);
    obj->rot.v.y = v00[1];

    t = (int)(vec3_distance(p10, p20) / 10.0f) - 1;

    obj = &g_particles[1];
    particle_mgr_start(mgr, obj, 1, 0.1f, t + 45, 0, effect_apply_damage_all);
    COPY_VEC(obj->trans.f, p20);
    obj->offset.v.z = -6.0f;
    ang = v00[1] + 3.1415927f;
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    obj->rot.v.y = ang;
    effect_sound_seq_init(heap + 0x168040, &g_res_data, g_hit_sound_cmds);
    obj->attachment = heap + 0x168040;

    obj = &g_particles[0];
    particle_mgr_start(mgr, obj, 0, 0.25f, t + 47, 0, 0);
    COPY_VEC(obj->trans.f, p20);
    obj->offset.v.z = -6.0f;
    ang = v00[1] + 3.1415927f;
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    obj->rot.v.y = ang;

    effect_screen_fade_gray_start(&g_screen_fades[0], 1.0f, 0.5f, 30, 0);
    effect_screen_fade_gray_start(&g_screen_fades[1], 0.5f, 1.0f, 16, t + 57);
    effect_set_map_color_mod(1);
    g_meteor_vibrate_delay_frames = 24;
    g_hit_vibrate_delay_frames = t + 45;
    effect_motion_seq_init(-1, &g_caster_motion_seq, g_caster_motion_cmds);
    p = effect_task_alloc(shape_draw_work_reset_packet);
    p->group = 1;
    effect_task_enqueue(p);
    animated_particle_pool_init(heap + 0x160000, 256);
    p = effect_task_alloc(meteor_strike_main_task);
    p->group = 2;
    effect_task_enqueue(p);
    return 0;
}
