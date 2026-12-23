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
extern u8 g_ovl_dat_0040[];
extern P8Motion g_ovl_dat_4dc8;
extern const P8MotCmd g_ovl_dat_0440[];
extern u8 g_ovl_dat_0428[];
extern void toxic_cloud_main_task(P8Task *);
extern int g_ovl_obj_4df0[];
extern int g_ovl_arr_4e50[];
extern void *g_ovl_ptr_4fe0;
extern void *g_ovl_ptr_4fe4;
extern Ovl09289Hdr g_ovl_hdr;
extern P8PppMgr g_ovl_mgr;
extern P8PObj g_ovl_ctx;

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

    g_ovl_ptr_4fe4 = p + 0x50000;
    g_ovl_ptr_4fe0 = p;
    mgr->cfg = P8ParticleConfig(g_ovl_res, 0);
    particle_mgr_init(mgr, g_ovl_dat_0040, g_ovl_ptr_4fe0, 0x50000);

    ctx = &g_ovl_ctx;
    node = particle_mgr_start(mgr, ctx, 0, 34, 1.0f, 0, 0);
    effect_target_get_pos(-1, &ctx->trans.v.x, 0);
    ctx->rot.v.y = effect_target_get_yaw(-1);
    ctx->trans.v.y -= 0.2f;
    node->f64 = 0.8f;
    effect_motion_seq_init(-1, &g_ovl_dat_4dc8, g_ovl_dat_0440);

    for (i = 0; i < g_ovl_hdr.count; i++) {
        float d;
        effect_target_get_pos(i, vec, 0);
        vec[0] -= ctx->trans.v.x;
        vec[2] -= ctx->trans.v.z;
        d = (float)sqrt((double)(vec[0] * vec[0] + vec[2] * vec[2]));
        g_ovl_arr_4e50[i] = (int)(d * 0.2f) + 34;
    }

    effect_sound_follower_start(g_ovl_obj_4df0, g_ovl_res, g_ovl_dat_0428, 1);
    g_ovl_obj_4df0[21] = -1;
    effect_task_enqueue(effect_task_alloc(toxic_cloud_main_task));
    return 0;
}
