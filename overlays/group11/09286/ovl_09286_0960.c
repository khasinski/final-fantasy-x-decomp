/* Effect 09286 (Grenade, Frag Grenade, Pineapple and more thrown items, underwater): the twin of 09285 for battles
 * under water. The caster throws the item in an arc to the middle of the targets, where it bursts and deals the
 * damage; the arc task also leaves a trail of four small sprites per frame. Also used by 09695, 09698, 09699 and
 * 09701, the underwater twins of 09694, 09696, 09697 and 09700. */
#include "p8_motion.h"
#include "p8_particle_setup.h"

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
extern u8 g_particle_prop_ops[];
extern int g_throw_delay_frames[];
extern u8 g_hit_sound_cmds[];
extern u8 g_thrown_item_sound_cmds[];
extern const P8MotCmd g_caster_motion_cmds[];
extern P8Motion g_caster_motion_seq;
extern Ovl09286State g_thrown_item_arc;
extern void *g_shape_packet_buf;
extern P8PppMgr g_ovl_mgr;
extern P8PObj g_particles[];
extern void *g_particle_heap_buf;
extern void *g_ppp_packet_buf;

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

    g_particle_heap_buf = p;
    g_ppp_packet_buf = p + 0x40000;
    g_shape_packet_buf = p + 0x140000;
    mgr = &g_ovl_mgr;
    mgr->cfg = P8ParticleConfig(g_ovl_res, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);

    state = &g_thrown_item_arc;
    idx = effect_get_caster_chr_id();
    ctx = g_particles;
    val = g_throw_delay_frames[idx];

    particle_mgr_start(mgr, ctx, 0, val - 1, 0, 0, 0.12f);
    effect_target_get_pos(-1, ctx->trans.f, 0);
    ctx->rot.v.y = effect_target_get_yaw(-1);
    effect_sound_seq_init(p + 0x163000, g_ovl_res, g_thrown_item_sound_cmds);
    ctx->attachment = p + 0x163000;
    effect_targets_get_center_pos(&v);

    ctx++;
    particle_mgr_start(mgr, ctx, 1, val + 0x13, 0, (void *)effect_apply_damage_all, 0.9f);
    effect_target_get_pos(0, ctx->trans.f, 0);
    ctx->rot.v.y = effect_target_get_yaw(-1);
    MMI_COPY_VEC_A3(ctx->trans.f, &v);
    effect_sound_seq_init(p + 0x163040, g_ovl_res, g_hit_sound_cmds);
    ctx->attachment = p + 0x163040;

    MMI_COPY_VEC_A3_SRC_FIRST(&state->vec00, &v);
    state->w24 = val;
    state->w28 = idx;
    state->w20 = 0;
    effect_motion_seq_init(-1, &g_caster_motion_seq, g_caster_motion_cmds);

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
