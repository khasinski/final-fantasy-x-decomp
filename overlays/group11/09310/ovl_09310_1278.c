/* Effect 09310 (Blender): The caster model gets a moving texture layer for 96 frames, and sparks fly from its node
 * 62. After 118 frames a particle effect starts near the caster and the screen blurs. 37 frames later all targets
 * take the damage and are whirled around for 70 frames along a slanted axis. blender_main_task draws the layer and
 * moves the targets every frame; the sparks and the blur have tasks of their own. */
#include "p8_motion.h"
#include "blur_track.h"
#include "p8_particle_setup.h"
#include "scene.h"
#include "vu0.h"

#include "ovl_resident.h"
#include "externs.h"

extern P8Targets g_targets;
extern u8 g_particle_prop_ops[];
extern u8 g_caster_sound_cmds[];
extern const P8MotCmd g_caster_motion_cmds[];
extern P8Motion g_caster_motion_seq;
extern BlenderTargetSpin g_target_spins[];
extern BlurTrack g_screen_blur;
extern u8 *g_shape_packet_buf;
extern u8 *g_caster_mdc;
extern P8PppMgr g_particle_mgr;
extern P8PObj g_caster_particle;
extern u8 *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern u8 g_work_mem[];

extern void shape_draw_work_reset_packet(P8Task *);
extern void blender_main_task(P8Task *);
extern void blender_emit_sparks_step(P8Task *);
extern void blender_build_caster_mdc(void);
extern float effect_target_get_yaw(int);
extern void effect_target_set_org_mtx(int, void *);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern void effect_sound_seq_init(void *, void *, void *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void particle_mgr_init(void *, void *, void *, int);
extern void particle_mgr_start(void *, void *, int, int, int, void *, float);
extern void effect_apply_damage_all(void);
extern void vec3_add_rotated_offset(float *, float *, float *);
extern void *simple_particle_pool_init(void *, int);
extern void effect_screen_blur_start(BlurTrack *, int);

static inline float wrap_angle(float v)
{
    if (v > 3.1415927f) {
        v -= 6.2831855f;
    } else if (v < -3.1415927f) {
        v += 6.2831855f;
    }
    return v;
}

int blender_scene_init(void)
{
    float m0[16];
    float v40[4];
    float v50[4];
    BlenderTargetSpin *e;
    P8PppMgr *w7170;
    P8PObj *w;
    P8Task *t;
    u8 *base;
    int i;

    base = g_work_mem;
    g_ppp_packet_buf = base + 0x40000;
    g_shape_packet_buf = base + 0x140000;
    g_particle_heap_buf = base;
    g_caster_mdc = base + 0x160000;

    w7170 = &g_particle_mgr;
    w7170->cfg = P8ParticleConfig(&g_effect_oef2_data, 0);
    particle_mgr_init(w7170, g_particle_prop_ops, g_particle_heap_buf, 0x40000);
    w = &g_caster_particle;
    particle_mgr_start(w7170, w, 0, 0x76, 0x25, effect_apply_damage_all, 0.2f);

    effect_target_get_pos(-1, w->trans.f, 0);
    w->rot.f[0] = 0.5235988f;
    w->rot.f[1] = effect_target_get_yaw(-1);
    e = g_target_spins;
    w->trans.f[1] -= 30.0f;
    w->offset.f[2] += 45.0f;
    MMI_COPY_VEC_A3(v40, w->trans.f);
    vec3_add_rotated_offset(w->rot.f, v40, w->offset.f);

    for (i = 0; i < g_targets.count; i++, e++) {
        effect_target_set_org_mtx(i, e);
        e->rot[0] = 0.0f;
        e->rot[1] = wrap_angle(w->rot.f[1] + 3.1415927f);
        e->rot[2] = 0.0f;
        e->rot[3] = 0.0f;
        effect_target_make_scale_rot_mtx(i, e, e->rot);
        effect_target_get_pos(i, e->pos, 0);
        effect_target_get_pos(i, e->base, 0);
        e->ang[0] = -0.5235988f;
        e->ang[1] = wrap_angle(w->rot.f[1] + 3.1415927f);
        e->ang[2] = 0.0f;
        e->ang[3] = 0.0f;

        sceVu0UnitMatrix(m0);
        sceVu0RotMatrixY(m0, m0, -w->rot.f[1]);
        sceVu0ApplyMatrix(v50, m0, e->base);

        e->off[0] = v50[0];
        e->ang[2] = 3.1415927f;
        e->base[0] = 0.0f;
        v50[0] = 0.0f;

        sceVu0UnitMatrix(m0);
        sceVu0RotMatrixY(m0, m0, w->rot.f[1]);
        sceVu0ApplyMatrix(e->base, m0, v50);

        e->off[1] = 0.0f;
        e->off[2] = 0.0f;
        e->off[3] = 1.0f;
        e->speed = 0.0f;
        e->timer = 8;
    }

    blender_build_caster_mdc();
    effect_target_set_calc_norm(-1, 1);
    effect_sound_seq_init(g_caster_sound_seq, &g_effect_oef2_data, g_caster_sound_cmds);
    effect_motion_seq_init(-1, &g_caster_motion_seq, g_caster_motion_cmds);

    t = effect_task_alloc(shape_draw_work_reset_packet);
    t->group = 1;
    effect_task_enqueue(t);

    t = effect_task_alloc(blender_emit_sparks_step);
    effect_task_enqueue(t);

    simple_particle_pool_init(base + 0x1A0000, 0x100);
    g_screen_blur.onFinish = 0;
    g_screen_blur.start = 0x50;
    g_screen_blur.end = 0;
    g_screen_blur.delay = 0x76;
    effect_screen_blur_start(&g_screen_blur, 0x50);

    t = effect_task_alloc(blender_main_task);
    t->group = 2;
    effect_task_enqueue(t);

    g_target_spin_delay_frames = 0x9B;
    g_target_spin_frames_left = 0x46;
    g_spark_frames_left = 0x64;
    g_uv_overlay_stage_frames_left = 0x20;
    g_uv_overlay_scroll = 0.0f;
    g_uv_overlay_stage = 0;
    return 0;
}
