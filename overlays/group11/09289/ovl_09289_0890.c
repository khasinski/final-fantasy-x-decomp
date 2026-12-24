#include "p8_motion.h"
#include "p8_particle_setup.h"

typedef struct {
    int w00;
    int count;
} Ovl09289Hdr;

typedef struct {
    u8 pad00[0x64];
    float f64;
} OvlNode_09289_0890;

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_particle_prop_ops[];
extern P8Motion g_caster_motion_seq;
extern const P8MotCmd g_caster_motion_cmds[];
extern u8 g_ovl_dat_0428[];
extern void toxic_cloud_main_task(P8Task *);
extern int g_caster_sound_follower[];
extern int g_target_hit_frames_left[];
extern void *g_particle_heap_buf;
extern void *g_ppp_packet_buf;
extern Ovl09289Hdr g_ovl_hdr;
extern P8PppMgr g_ovl_mgr;
extern P8PObj g_caster_particle;

extern void particle_mgr_init(void *, void *, void *, int);
extern OvlNode_09289_0890 *particle_mgr_start(void *, void *, int, int, float, int, int);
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
    OvlNode_09289_0890 *node;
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
    node->f64 = 0.8f;
    effect_motion_seq_init(-1, &g_caster_motion_seq, g_caster_motion_cmds);

    for (i = 0; i < g_ovl_hdr.count; i++) {
        float d;
        effect_target_get_pos(i, vec, 0);
        vec[0] -= ctx->trans.v.x;
        vec[2] -= ctx->trans.v.z;
        d = (float)sqrt((double)(vec[0] * vec[0] + vec[2] * vec[2]));
        g_target_hit_frames_left[i] = (int)(d * 0.2f) + 34;
    }

    effect_sound_follower_start(g_caster_sound_follower, g_ovl_res, g_ovl_dat_0428, 1);
    g_caster_sound_follower[21] = -1;
    effect_task_enqueue(effect_task_alloc(toxic_cloud_main_task));
    return 0;
}
