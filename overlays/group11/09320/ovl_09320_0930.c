/* Effect 09320 (Sonic Tail, Space-Time Vorpal): an attack on several targets at once. A particle stays on bone 0x77
 * of the caster from frame 22, and at frame 46 a second one starts at every target, turned by the direction from the
 * caster, and applies the damage to all targets. Meanwhile 64 horizontal strips of the screen picture per frame, with
 * random place, height and stretch, are drawn over the screen, tinted and faded in and out. */
#include "p8_motion.h"
#include "p8_particle_setup.h"

typedef struct {
    u8 pad00[0xC4];
    float fC4;
    u8 padC8[0x08];
    float fD0[4];
    u8 padE0[0x24];
    void *w104;
    u8 pad108[0x08];
    void *w110;
    u8 pad114[0x1C];
} Ovl09320Ctx;

typedef struct {
    int w00;
    int cnt;
} OvlTbl538;

typedef struct {
    int w00;
    int w04;
    int w08;
} OvlWork6060;

extern u8 g_work_mem[];
extern u8 g_effect_oef2_data[];
extern u8 g_particle_prop_ops[];
extern u8 g_caster_sound_cmds[];
extern const P8MotCmd g_caster_motion_cmds[];
extern OvlTbl538 g_targets;
extern u8 effect_apply_damage_all[];
extern P8Motion g_caster_motion_seq;
extern Ovl09320Ctx g_target_particles[];
extern OvlWork6060 g_strip_fade;
extern int g_finish_allowed;
extern P8PppMgr g_particle_mgr;
extern Ovl09320Ctx g_caster_particle;
extern void *g_particle_heap_buf;
extern void *g_ppp_packet_buf;

extern void particle_mgr_init(void *, void *, void *, int);
extern void particle_mgr_start(void *, void *, int, int, int, void *, float);
extern void effect_target_get_pos(int, void *, int);
extern float effect_target_get_yaw(int);
extern void effect_sound_seq_init(void *, void *, void *);
extern void vec3_dir_to_pitch_yaw(float *, float *, float *);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void effect_motion_particles_done_task(P8Task *);
extern void sonic_tail_attach_bone77_cb(void);
extern void sonic_tail_strip_fade_task(P8Task *);

int sonic_tail_scene_init(void)
{
    float vec[4];
    u8 *p = g_work_mem;
    u8 *res = g_effect_oef2_data;
    P8PppMgr *mgr;
    Ovl09320Ctx *ctx;
    int i;

    g_particle_heap_buf = p;
    g_ppp_packet_buf = p + 0x40000;
    mgr = &g_particle_mgr;
    mgr->cfg = P8ParticleConfig(res, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);
    ctx = &g_caster_particle;
    particle_mgr_start(mgr, ctx, 1, 0x16, 0, 0, 0.15f);
    effect_target_get_pos(-1, ctx->fD0, 0);
    ctx->fC4 = effect_target_get_yaw(-1);
    ctx->w104 = (void *)sonic_tail_attach_bone77_cb;
    p += 0x140000;
    effect_sound_seq_init(p, res, g_caster_sound_cmds);
    ctx->w110 = p;

    ctx = g_target_particles;
    for (i = 0; i < g_targets.cnt; i++, ctx++) {
        particle_mgr_start(mgr, ctx, 0, 0x2E, 0, effect_apply_damage_all, 0.1f);
        effect_target_get_pos(i, ctx->fD0, 1);
        vec3_dir_to_pitch_yaw(vec, ctx->fD0, g_caster_particle.fD0);
        ctx->fC4 = vec[1];
    }

    g_strip_fade.w00 = 0x16;
    g_strip_fade.w04 = 0x18;
    g_strip_fade.w08 = 0;
    g_finish_allowed = 0;
    effect_motion_seq_init(-1, &g_caster_motion_seq, g_caster_motion_cmds);
    effect_task_enqueue(effect_task_alloc(sonic_tail_strip_fade_task));
    effect_task_enqueue(effect_task_alloc(effect_motion_particles_done_task));
    return 0;
}
