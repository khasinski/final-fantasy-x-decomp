#include "p8_motion.h"
#include "impact_particle.h"
#include "p8_particle_setup.h"
#include "ovl_resident.h"

typedef struct {
    u8 pad00[0x40];
} OvlFade6CD0;

extern u8 D_01B7EE80[];
extern u8 D_01B0D3E0[];
extern u8 D_01B00040[];
extern u8 D_01B004A0[];
extern u8 D_01B004B8[];
extern const P8MotCmd D_01B004D0[];
extern int D_01B0052C;
extern u8 stone_breath_vibrate_cb[];
extern u8 particle_apply_damage[];
extern P8Motion D_01B06328;
extern P8PObj D_01B06350[];
extern OvlFade6CD0 D_01B06CD0[];
extern void *D_01B06D50;
extern int D_01B06D54;
extern int D_01B06D58;
extern int D_01B06D5C;
extern int D_01B06D60;
extern float D_01B06D64;
extern P8PppMgr D_01B06D78;
extern P8PObj D_01B06DC0;
extern void *D_01B07020;
extern void *D_01B07024;

extern void particle_mgr_init(void *, void *, void *, int);
extern void particle_mgr_start(void *, void *, int, float, int, int, void *);
extern void effect_target_get_pos(int, void *, int);
extern float effect_target_get_yaw(int);
extern int effect_target_get_chr_id(int);
extern void effect_sound_seq_init(void *, void *, void *);
extern float vec3_distance(float *, float *);
extern void vec3_dir_to_pitch_yaw(float *, float *, float *);
extern void effect_screen_fade_gray_start(void *, float, float, int, int);
extern void effect_set_map_color_mod(int);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern P8Task *scaled_impact_particle_pool_init(ScaledImpactParticle *, int);
extern void stone_breath_attach_bone11_cb(P8PObj *);
extern void shape_draw_work_reset_packet(P8Task *);
extern void stone_breath_main_task(P8Task *);

int stone_breath_scene_init(void)
{
    float v0[4];
    float v1[4];
    float v2[4];
    u8 *heap = D_01B7EE80;
    P8PppMgr *mgr;
    P8PObj *ctx;
    float maxDist;
    int i;
    int n;
    int t;
    P8Task *task;

    D_01B07024 = heap + 0x80000;
    D_01B06D50 = heap + 0x1A0000;
    D_01B07020 = D_01B7EE80;
    mgr = &D_01B06D78;
    mgr->cfg = P8ParticleConfig(D_01B0D3E0, 0);
    particle_mgr_init(mgr, D_01B00040, D_01B07020, 0x80000);

    ctx = &D_01B06DC0;
    particle_mgr_start(mgr, ctx, 0, 0.03f, 0x1D, 0, stone_breath_vibrate_cb);
    effect_target_get_pos(-1, ctx->trans.f, 1);
    ctx->rot.v.y = effect_target_get_yaw(-1);
    ctx->offset.v.z = -0.5f;
    ctx->on_tick = stone_breath_attach_bone11_cb;
    effect_sound_seq_init(heap + 0x1F0000, D_01B0D3E0, D_01B004A0);
    ctx->attachment = heap + 0x1F0000;

    effect_target_get_pos(-1, v0, 0);
    maxDist = 0.0f;
    n = D_01B0052C;
    for (i = 0; i < n; i++) {
        float d;
        effect_target_get_pos(i, v1, 0);
        d = vec3_distance(v0, v1);
        if (maxDist < d) {
            maxDist = d;
        }
    }

    D_01B06D60 = 0x3C;
    D_01B06D64 = maxDist;
    t = (int)(maxDist / 6.0f);
    D_01B06D54 = t;

    ctx = D_01B06350;
    {
        int t49 = t + 0x49;
        for (i = 0; i < n; i++, ctx++) {
            int r = func_002EFD78() % 10;
            particle_mgr_start(mgr, ctx, 1, 0.2f, t49 + r, 0, particle_apply_damage);
            effect_target_get_pos(i, ctx->trans.f, 1);
            ctx->param.chr = effect_target_get_chr_id(i);
            vec3_dir_to_pitch_yaw(v2, ctx->trans.f, v0);
            ctx->rot.v.y = v2[1];
            effect_sound_seq_init(heap + 0x1F0040 + (i << 6), D_01B0D3E0, D_01B004B8);
            ctx->attachment = heap + 0x1F0040 + (i << 6);
        }
    }

    effect_screen_fade_gray_start(&D_01B06CD0[0], 1.0f, 0.5f, 0x20, 0);
    effect_screen_fade_gray_start(&D_01B06CD0[1], 0.5f, 1.0f, 0x20, t + 0x75);
    effect_set_map_color_mod(1);
    D_01B06D58 = 0x1D;
    D_01B06D5C = 0x59;
    effect_motion_seq_init(-1, &D_01B06328, D_01B004D0);

    task = effect_task_alloc(shape_draw_work_reset_packet);
    task->group = 1;
    effect_task_enqueue(task);

    scaled_impact_particle_pool_init((ScaledImpactParticle *)(heap + 0x1E0000), 0x200);

    task = effect_task_alloc(stone_breath_main_task);
    task->group = 2;
    effect_task_enqueue(task);

    return 0;
}
