/* Effect 09290 (Toxic Spray, Venom): A particle flies in an arc from the caster to the first target in 20 frames.
 * When it arrives, all targets take the damage and a splash starts. Drops of the splash that reach the ground leave
 * up to 12 puddles there. */
#include "p8_motion.h"
#include "p8_particle_setup.h"

#include "vu0.h"
#include "externs.h"

typedef struct {
    float p0[4];
    float p1[4];
    float f20;
    int w24;
    int w28;
} Ovl09290Arc;

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_particle_prop_ops[];
extern u8 g_caster_sound_cmds[];
extern u8 g_hit_sound_cmds[];
extern const P8MotCmd g_caster_motion_cmds[];
extern u8 effect_apply_damage_all[];
extern P8Motion g_caster_motion_seq;
extern Ovl09290Arc g_spray_arc;
extern P8PppMgr g_ovl_mgr;
extern P8PObj g_particles[];
extern void *g_particle_heap_buf;
extern void *g_ppp_packet_buf;

extern void toxic_spray_main_task(P8Task *);
extern void toxic_spray_arc_task(P8Task *);
extern float effect_target_get_yaw(int);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern void effect_sound_seq_init(void *, void *, void *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void particle_mgr_init(void *, void *, void *, int);
extern void vec3_add_rotated_offset(void *, void *, void *);

static inline void copy_vec(float *dst, float *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

int toxic_spray_scene_init(void)
{
    float rot[4];
    float off[4];
    u8 *p = g_ovl_buf;
    u8 *res;
    P8PppMgr *mgr;
    P8PObj *ctx;
    Ovl09290Arc *arc;
    float *arc_p1;
    u8 *sub;

    g_particle_heap_buf = p;
    g_ppp_packet_buf = p + 0x40000;
    res = g_ovl_res;
    mgr = &g_ovl_mgr;
    mgr->cfg = P8ParticleConfig(res, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);

    ctx = g_particles;
    particle_mgr_start(mgr, ctx, 0.28f, 0, 12, 0, 0);
    effect_target_get_pos(-1, ctx->trans.f, 0);
    ctx->rot.v.y = effect_target_get_yaw(-1);
    sub = p + 0x140000;
    effect_sound_seq_init(sub, res, g_caster_sound_cmds);
    ctx->attachment = sub;

    rot[0] = 0.0f;
    rot[1] = ctx->rot.v.y;
    rot[2] = 0.0f;
    off[0] = 0.0f;
    off[1] = 0.0f;
    off[2] = -40.0f;
    vec3_add_rotated_offset(rot, ctx->trans.f, off);

    ctx->trans.f[1] -= 45.0f;
    arc = &g_spray_arc;
    arc_p1 = arc->p1;
    MMI_COPY_VEC_A3(arc_p1, ctx->trans.f);
    ctx++;
    effect_target_get_pos(0, arc->p0, 2);
    {
        float *pos2;
        pos2 = ctx->trans.f;
        arc->p0[1] += 4.0f;
        arc->f20 = 0.0f;
        arc->w28 = 16;
        arc->w24 = 19;

        particle_mgr_start(mgr, ctx, 0.19f, 1, 16, 20, effect_apply_damage_all);
        effect_target_get_pos(0, pos2, 0);
        MMI_COPY_VEC_A3(pos2, arc_p1);
    }
    p += 0x140040;
    effect_sound_seq_init(p, res, g_hit_sound_cmds);
    ctx->attachment = p;

    effect_motion_seq_init(-1, &g_caster_motion_seq, g_caster_motion_cmds);
    effect_task_enqueue(effect_task_alloc(toxic_spray_arc_task));
    effect_task_enqueue(effect_task_alloc(toxic_spray_main_task));
    g_spray_arc_done = 0;
    return 0;
}
