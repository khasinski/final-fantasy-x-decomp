#include "p8_motion.h"
#include "p8_particle_setup.h"
/* Shared 09286/09695/09698/09699/09701 effect init (612 B). */

#include "vu0.h"

typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct {
    u128 vec00;
    u8 pad10[0x10];
    int w20;
    int w24;
    int w28;
} Ovl09286State;

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_ovl_dat_0040[];
extern int g_ovl_tab_0478[];
extern u8 g_ovl_dat_0498[];
extern u8 g_ovl_dat_04b0[];
extern const P8MotCmd g_ovl_dat_04e8[];
extern P8Motion g_ovl_5a58;
extern Ovl09286State g_ovl_state;
extern void *g_ovl_5ab0;
extern P8PppMgr g_ovl_mgr;
extern P8PObj g_ovl_ctx[];
extern void *g_ovl_5d60;
extern void *g_ovl_5d64;

extern void shape_draw_work_reset_packet(P8Task *);
extern void effect_script_particles_poll(P8Task *);
extern void thrown_item_arc_spark_task(P8Task *);
extern int effect_get_caster_chr_id(void);
extern float effect_target_get_yaw(int);
extern void effect_target_get_pos(int, float *, int);
extern void effect_targets_get_center_pos(u128 *);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern void effect_sound_seq_init(void *, void *, void *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void particle_mgr_init(void *, void *, void *, int);
extern void particle_mgr_start(void *, void *, int, int, int, void *, float);
extern void effect_apply_damage_all(void);
extern void simple_particle_pool_init(void *, int);

int thrown_item_arc_spark_scene_init(void)
{
    u128 v;
    u8 *p = g_ovl_buf;
    P8PppMgr *mgr;
    Ovl09286State *state;
    P8PObj *ctx;
    P8Task *t;
    int idx;
    int val;

    g_ovl_5d60 = p;
    g_ovl_5d64 = p + 0x40000;
    g_ovl_5ab0 = p + 0x140000;
    mgr = &g_ovl_mgr;
    mgr->cfg = P8ParticleConfig(g_ovl_res, 0);
    particle_mgr_init(mgr, g_ovl_dat_0040, g_ovl_5d60, 0x40000);

    state = &g_ovl_state;
    idx = effect_get_caster_chr_id();
    ctx = g_ovl_ctx;
    val = g_ovl_tab_0478[idx];

    particle_mgr_start(mgr, ctx, 0, val - 1, 0, 0, 0.12f);
    effect_target_get_pos(-1, ctx->trans.f, 0);
    ctx->rot.v.y = effect_target_get_yaw(-1);
    effect_sound_seq_init(p + 0x163000, g_ovl_res, g_ovl_dat_04b0);
    ctx->attachment = p + 0x163000;
    effect_targets_get_center_pos(&v);

    ctx++;
    particle_mgr_start(mgr, ctx, 1, val + 0x13, 0, (void *)effect_apply_damage_all, 0.9f);
    effect_target_get_pos(0, ctx->trans.f, 0);
    ctx->rot.v.y = effect_target_get_yaw(-1);
    MMI_COPY_VEC_A3(ctx->trans.f, &v);
    effect_sound_seq_init(p + 0x163040, g_ovl_res, g_ovl_dat_0498);
    ctx->attachment = p + 0x163040;

    MMI_COPY_VEC_A3_SRC_FIRST(&state->vec00, &v);
    state->w24 = val;
    state->w28 = idx;
    state->w20 = 0;
    effect_motion_seq_init(-1, &g_ovl_5a58, g_ovl_dat_04e8);

    t = effect_task_alloc(shape_draw_work_reset_packet);
    t->group = 1;
    effect_task_enqueue(t);

    t = effect_task_alloc(thrown_item_arc_spark_task);
    effect_task_enqueue(t);

    simple_particle_pool_init(p + 0x160000, 0x80);

    t = effect_task_alloc(effect_script_particles_poll);
    t->group = 2;
    effect_task_enqueue(t);
    return 0;
}
