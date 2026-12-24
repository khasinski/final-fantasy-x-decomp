/* Effect 09289 (Toxic Cloud, Sigh): The caster plays its motions, and after 34 frames one particle effect starts at
 * its position, turned the way it faces. The damage reaches each target later the farther it stands from the caster:
 * 34 frames plus a fifth of the distance. The scene ends when the motions and the particles are done. */
#include "p8_motion.h"
#include "p8_effects.h"
#include "p8_particle_setup.h"

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_particle_prop_ops[];
extern P8Motion g_caster_motion_seq;
extern const P8MotCmd g_caster_motion_cmds[];
extern u8 g_ovl_dat_0428[];
extern void toxic_cloud_main_task(P8Task *);
extern P8SoundFollower g_caster_sound_follower;
extern int g_target_hit_frames_left[];
extern void *g_particle_heap_buf;
extern void *g_ppp_packet_buf;
extern P8Targets g_ovl_hdr;
extern P8PppMgr g_ovl_mgr;
extern P8PObj g_caster_particle;

extern void particle_mgr_init(void *, void *, void *, int);
extern P8PObj *particle_mgr_start(void *, void *, int, int, float, int, int);
extern void effect_target_get_pos(int, void *, int);
extern float effect_target_get_yaw(int);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern double sqrt(double);
extern void effect_sound_follower_start(void *, void *, void *, int);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);

int toxic_cloud_scene_init(void) {
    float vec[4];
    u8 *p = g_ovl_buf;
    P8PppMgr *mgr = &g_ovl_mgr;
    P8PObj *ctx;
    P8PObj *node;
    int i;

    g_ppp_packet_buf = p + 0x50000;
    g_particle_heap_buf = p;
    mgr->cfg = P8ParticleConfig(g_ovl_res, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x50000);

    ctx = &g_caster_particle;
    node = particle_mgr_start(mgr, ctx, 0, 34, 1.0f, 0, 0);
    effect_target_get_pos(-1, &ctx->trans.v.x, 0);
    ctx->rot.v.y = effect_target_get_yaw(-1);
    ctx->trans.v.y -= 0.2f;
    node->scale.v.y = 0.8f;
    effect_motion_seq_init(-1, &g_caster_motion_seq, g_caster_motion_cmds);

    for (i = 0; i < g_ovl_hdr.count; i++) {
        float d;
        effect_target_get_pos(i, vec, 0);
        vec[0] -= ctx->trans.v.x;
        vec[2] -= ctx->trans.v.z;
        d = (float)sqrt((double)(vec[0] * vec[0] + vec[2] * vec[2]));
        g_target_hit_frames_left[i] = (int)(d * 0.2f) + 34;
    }

    effect_sound_follower_start(&g_caster_sound_follower, g_ovl_res, g_ovl_dat_0428, 1);
    g_caster_sound_follower.target = -1;
    effect_task_enqueue(effect_task_alloc(toxic_cloud_main_task));
    return 0;
}
