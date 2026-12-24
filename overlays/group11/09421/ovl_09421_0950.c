#include "p8_motion.h"
#include "p8_particle_setup.h"
/* 09421 effect init (744 B). */

#include "vu0.h"
#include "ovl_resident.h"

typedef struct {
    u8 pad00[0xC4];
    float fC4;
    u8 padC8[0x08];
    float pos[4];
    u8 padE0[0x24];
    void *w104;
    u8 pad108[0x08];
    void *w110;
    u8 pad114[0x0C];
    int w120;
    u8 pad124[0x0C];
    float pos2[4];
    int w140;
    int w144;
    u8 pad148[0x08];
} OvlCtx_09421_0950;

typedef struct {
    int pad00;
    int count;
} OvlCount_09421_0950;

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_particle_prop_ops[];
extern u8 g_caster_sound_cmds[];
extern u8 g_target_sound_cmds[];
extern const P8MotCmd g_caster_motion_cmds[];
extern OvlCount_09421_0950 g_targets;
extern u8 particle_apply_damage[];
extern P8Motion g_motion_seq;
extern OvlCtx_09421_0950 g_target_particles[];
extern void *g_shape_packet_buf;
extern P8PppMgr g_ovl_mgr;
extern OvlCtx_09421_0950 g_caster_particle;
extern void *g_particle_heap_buf;
extern void *g_ppp_packet_buf;

extern void shape_draw_work_reset_packet(P8Task *);
extern void pollen_main_task(P8Task *);
extern void pollen_emit_spores_cb(void);
extern void pollen_emit_cloud_task(P8Task *);
extern int effect_target_get_chr_id(int);
extern float effect_target_get_yaw(int);
extern void effect_target_get_pos(int, void *, int);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern void effect_sound_seq_init(void *, void *, void *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void particle_mgr_init(void *, void *, void *, int);
extern int particle_mgr_start(void *, void *, int, int, int, void *, float);
extern void animated_particle_pool_init(void *, int);

int pollen_scene_init(void)
{
    u8 *p = g_ovl_buf;
    u8 *res;
    P8PppMgr *mgr;
    OvlCtx_09421_0950 *ctx;
    P8Task *t;
    int i;

    g_particle_heap_buf = p;
    g_ppp_packet_buf = p + 0x40000;
    res = g_ovl_res;
    g_shape_packet_buf = p + 0x140000;
    mgr = &g_ovl_mgr;
    mgr->cfg = P8ParticleConfig(res, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);

    particle_mgr_start(mgr, &g_caster_particle, 0, 23, 0, 0, 0.15f);
    effect_target_get_pos(-1, g_caster_particle.pos, 0);
    g_caster_particle.fC4 = effect_target_get_yaw(-1);
    g_caster_particle.pos[1] -= 8.0f;
    g_caster_particle.w104 = (void *)pollen_emit_spores_cb;
    {
        u8 *sub = p + 0x190000;
        effect_sound_seq_init(sub, res, g_caster_sound_cmds);
        g_caster_particle.w110 = sub;
    }

    ctx = g_target_particles;
    for (i = 0; i < g_targets.count; i++, ctx++) {
        float *pos = ctx->pos;
        int d = rand() % 10 + 163;
        u8 *sub;

        particle_mgr_start(mgr, ctx, 1, d, 0, particle_apply_damage, 0.15f);
        effect_target_get_pos(i, pos, 1);
        ctx->fC4 = effect_target_get_yaw(i);
        ctx->w120 = effect_target_get_chr_id(i);
        sub = p + ((i << 6) + 0x190040);
        effect_sound_seq_init(sub, g_ovl_res, g_target_sound_cmds);
        ctx->w110 = sub;
        MMI_COPY_VEC_A3(ctx->pos2, pos);
        ctx->pos2[1] -= 50.0f;
        ctx->w140 = 103;
        ctx->w144 = 30;
        t = effect_task_alloc(pollen_emit_cloud_task);
        t->arg.work = ctx;
        effect_task_enqueue(t);
    }

    t = effect_task_alloc(shape_draw_work_reset_packet);
    t->group = 1;
    effect_task_enqueue(t);
    effect_motion_seq_init(-1, &g_motion_seq, g_caster_motion_cmds);
    animated_particle_pool_init(p + 0x180000, 512);
    t = effect_task_alloc(pollen_main_task);
    t->group = 2;
    effect_task_enqueue(t);
    return 0;
}
