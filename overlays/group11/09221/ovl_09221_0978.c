/* Effect 09221 (Ultrasonics, Shockwave): starts the scene. After 20 frames a particle effect starts in front of the
 * caster, after 35 frames two more start at every target, one of them turned along the line between caster and
 * target. The damage is applied when they start. The caster's motion and a sound sequence run with it, and a shared
 * task waits for motion and particles to end. */
#include "p8_motion.h"
#include "p8_particle_setup.h"
#include "ovl_msg_types.h"

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_particle_prop_ops[];
extern u8 g_caster_sound_cmds[];
extern const P8MotCmd g_caster_motion_cmds[];
extern OvlHdr g_ovl_hdr;
extern u8 effect_apply_damage_all[];
extern P8Motion g_caster_motion_seq;
extern P8PObj g_target_particles[];
extern P8PppMgr g_ovl_mgr;
extern P8PObj g_caster_particle;
extern void *g_particle_heap_buf;
extern void *g_ppp_packet_buf;

extern void particle_mgr_init(void *, void *, void *, int);
extern void particle_mgr_start(void *, void *, int, int, float, int, void *);
extern void effect_target_get_pos(int, void *, int);
extern float effect_target_get_yaw(int);
extern void effect_sound_seq_init(void *, void *, void *);
extern void vec3_dir_to_pitch_yaw(float *, void *, float *);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void effect_script_particles_poll(P8Task *);

int ultrasonics_scene_init(void)
{
    u8 *p = g_ovl_buf;
    u8 *res = g_ovl_res;
    P8PppMgr *mgr;
    P8PObj *ctx;
    float rot[4];
    float pos[4];
    int i;

    g_particle_heap_buf = p;
    g_ppp_packet_buf = p + 0x40000;
    mgr = &g_ovl_mgr;
    mgr->cfg = P8ParticleConfig(res, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);
    ctx = &g_caster_particle;
    particle_mgr_start(mgr, ctx, 0, 20, 0.04f, 0, 0);
    effect_target_get_pos(-1, ctx->trans.f, 0);
    ctx->rot.v.y = effect_target_get_yaw(-1);
    ctx->trans.v.y += 3.0f;
    ctx->offset.v.z -= 15.0f;
    p += 0x140000;
    effect_sound_seq_init(p, res, g_caster_sound_cmds);
    ctx->attachment = p;
    effect_target_get_pos(-1, pos, 1);
    for (i = 0; i < g_ovl_hdr.count; i++) {
        float *pos2;
        ctx = &g_target_particles[i * 2];
        particle_mgr_start(mgr, ctx, 1, 35, 0.15f, 0, effect_apply_damage_all);
        effect_target_get_pos(i, ctx->trans.f, 1);
        ctx->rot.v.y = effect_target_get_yaw(i);
        ctx++;
        particle_mgr_start(mgr, ctx, 2, 35, 0.36f, 0, 0);
        pos2 = ctx->trans.f;
        effect_target_get_pos(i, pos2, 3);
        vec3_dir_to_pitch_yaw(rot, pos2, pos);
        {
            float *rotY = &ctx->rot.v.y;
            float *offZ = &ctx->offset.v.z;
            *rotY = rot[1];
            *offZ -= 4.0f;
        }
    }
    effect_motion_seq_init(-1, &g_caster_motion_seq, g_caster_motion_cmds);
    effect_task_enqueue(effect_task_alloc(effect_script_particles_poll));
    return 0;
}
