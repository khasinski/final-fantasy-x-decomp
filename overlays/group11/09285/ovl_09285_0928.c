/* Effect 09285 (Grenade, Frag Grenade, Pineapple and more thrown items): the caster throws the item in an arc to the
 * middle of the targets, or to a target with model 4198, where it bursts and deals the damage. This start function
 * sets the moment of the throw for each caster; the arc task moves the item in 20 frames. Also used by 09694, 09696,
 * 09697 and 09700 (Sleeping and Dream Powder, Silence Grenade, Smoke Bomb, Petrify Grenade). */
#include "p8_motion.h"
#include "p8_particle_setup.h"
#include "ovl_msg_types.h"
#include "vu0.h"

typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct {
    u128 src;
    u128 dst;
    float t;
    int delay;
    int idx;
} OvlArc_09285_0928;

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_particle_prop_ops[];
extern u8 effect_apply_damage_all[];
extern int g_throw_delay_frames[];
extern u8 g_hit_sound_cmds[];
extern u8 g_thrown_item_sound_cmds[];
extern const P8MotCmd g_caster_motion_cmds[];
extern OvlHdr g_ovl_hdr;
extern P8Motion g_caster_motion_seq;
extern OvlArc_09285_0928 g_thrown_item_arc;
extern P8PppMgr g_ovl_mgr;
extern P8PObj g_ovl_ctx[];
extern void *g_particle_heap_buf;
extern void *g_ppp_packet_buf;

extern void particle_mgr_init(void *, void *, void *, int);
extern int effect_get_caster_chr_id(void);
extern void particle_mgr_start(void *, void *, int, int, float, int, void *);
extern void effect_target_get_pos(int, void *, int);
extern float effect_target_get_yaw(int);
extern void effect_sound_seq_init(void *, void *, void *);
extern int effect_target_get_model_id(int);
extern void effect_targets_get_center_pos(float *);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void thrown_item_arc_task(P8Task *);
extern void effect_script_particles_poll(P8Task *);

int thrown_item_arc_scene_init(void)
{
    u8 *p = g_ovl_buf;
    u8 *res;
    P8PppMgr *mgr;
    OvlArc_09285_0928 *arc;
    P8PObj *ctx;
    u128 *pos_p;
    u8 *q;
    u8 *q2;
    float pos[4];
    int idx;
    int delay;
    int i;
    int found = 0;

    g_ppp_packet_buf = p + 0x40000;
    res = g_ovl_res;
    g_particle_heap_buf = p;
    mgr = &g_ovl_mgr;
    mgr->cfg = P8ParticleConfig(res, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);
    arc = &g_thrown_item_arc;
    idx = effect_get_caster_chr_id();
    delay = g_throw_delay_frames[idx];
    ctx = &g_ovl_ctx[0];
    particle_mgr_start(mgr, ctx, 0, delay - 1, 0.12f, 0, 0);
    effect_target_get_pos(-1, &ctx->trans.v.x, 0);
    ctx->rot.v.y = effect_target_get_yaw(-1);
    q = p + 0x140000;
    effect_sound_seq_init(q, res, g_thrown_item_sound_cmds);
    ctx->attachment = q;
    for (i = 0; i < g_ovl_hdr.count; i++) {
        if (effect_target_get_model_id(i) == 4198) {
            effect_target_get_pos(i, pos, 0);
            found = 1;
        }
    }
    if (!found) {
        effect_targets_get_center_pos(pos);
    }
    ctx = &g_ovl_ctx[1];
    particle_mgr_start(mgr, ctx, 1, delay + 19, 0.9f, 0, effect_apply_damage_all);
    pos_p = &ctx->trans.q;
    effect_target_get_pos(0, pos_p, 3);
    ctx->rot.v.y = effect_target_get_yaw(-1);
    ctx->trans.v.x = pos[0];
    ctx->trans.v.y -= 2.0f;
    ctx->trans.v.z = pos[2];
    q2 = p + 0x140040;
    effect_sound_seq_init(q2, g_ovl_res, g_hit_sound_cmds);
    ctx->attachment = q2;
    MMI_COPY_VEC_A3(&arc->src, pos_p);
    arc->delay = delay;
    arc->idx = idx;
    arc->t = 0.0f;
    effect_motion_seq_init(-1, &g_caster_motion_seq, g_caster_motion_cmds);
    effect_task_enqueue(effect_task_alloc(thrown_item_arc_task));
    effect_task_enqueue(effect_task_alloc(effect_script_particles_poll));
    return 0;
}
