#include "p8_motion.h"
#include "blur_track.h"
#include "p8_particle_setup.h"
#include "vu0.h"

#include "ovl_resident.h"
#include "externs.h"
typedef struct {
    int w00;
    int count;
} Info510_09310_1278;

typedef struct {
    u8 pad00[0x30];
    float pos[4];
    float rot[4];
    float base[4];
    float ang[4];
    float off[4];
    float speed;
    int timer;
    u8 pad88[0x08];
} Elem90_09310_1278;

extern Info510_09310_1278 D_01B00510;
extern u8 D_01B00040[];
extern u8 D_01B004A0[];
extern const P8MotCmd D_01B004B8[];
extern P8Motion D_01B06C48;
extern Elem90_09310_1278 D_01B06C70[];
extern BlurTrack D_01B070F0;
extern u8 *D_01B07150;
extern u8 *D_01B07154;
extern P8PppMgr D_01B07170;
extern P8PObj D_01B071B0;
extern u8 *D_01B072E0;
extern u8 *D_01B072E4;
extern u8 D_01B7A3C0[];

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
extern void simple_particle_pool_init(void *, int);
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
    Elem90_09310_1278 *e;
    P8PppMgr *w7170;
    P8PObj *w;
    P8Task *t;
    u8 *base;
    int i;

    base = D_01B7A3C0;
    D_01B072E4 = base + 0x40000;
    D_01B07150 = base + 0x140000;
    D_01B072E0 = base;
    D_01B07154 = base + 0x160000;

    w7170 = &D_01B07170;
    w7170->cfg = P8ParticleConfig(&D_01B0CBD0, 0);
    particle_mgr_init(w7170, D_01B00040, D_01B072E0, 0x40000);
    w = &D_01B071B0;
    particle_mgr_start(w7170, w, 0, 0x76, 0x25, effect_apply_damage_all, 0.2f);

    effect_target_get_pos(-1, w->trans.f, 0);
    w->rot.f[0] = 0.5235988f;
    w->rot.f[1] = effect_target_get_yaw(-1);
    e = D_01B06C70;
    w->trans.f[1] -= 30.0f;
    w->offset.f[2] += 45.0f;
    MMI_COPY_VEC_A3(v40, w->trans.f);
    vec3_add_rotated_offset(w->rot.f, v40, w->offset.f);

    for (i = 0; i < D_01B00510.count; i++, e++) {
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
    effect_sound_seq_init(D_01B07110, &D_01B0CBD0, D_01B004A0);
    effect_motion_seq_init(-1, &D_01B06C48, D_01B004B8);

    t = effect_task_alloc(shape_draw_work_reset_packet);
    t->group = 1;
    effect_task_enqueue(t);

    t = effect_task_alloc(blender_emit_sparks_step);
    effect_task_enqueue(t);

    simple_particle_pool_init(base + 0x1A0000, 0x100);
    {
        /* DEBT(REG): Keep &D_01B070F0 in $3 instead of $2. */
        register BlurTrack *p __asm__("$3") = &D_01B070F0;
        p->onFinish = 0;
        p->start = 0x50;
        p->end = 0;
        p->delay = 0x76;
        effect_screen_blur_start(p, 0x50);
    }

    t = effect_task_alloc(blender_main_task);
    t->group = 2;
    effect_task_enqueue(t);

    D_01B0715C = 0x9B;
    D_01B07160 = 0x46;
    D_01B07164 = 0x64;
    D_01B0716C = 0x20;
    D_01B07158 = 0.0f;
    D_01B07168 = 0;
    return 0;
}
