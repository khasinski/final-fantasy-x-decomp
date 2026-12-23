#include "p8_motion.h"
#include "color_track.h"
#include "p8_particle_setup.h"
#include "ffx/op_timed.h"
#include "vu0.h"
#include "externs.h"

typedef struct {
    int w00;
    int w04;
} Work7F0;

typedef struct {
    u8 pad00[0x40];
    float f40[4];
    float f50[4];
    int w60;
    float f64;
    float f68;
    int w6C;
} OvlWork65C0;

extern u8 g_work_mem[];
extern u8 g_particle_prop_ops[];
extern u8 g_caster_sound_cmds[];
extern const P8MotCmd g_caster_motion_cmds[];
extern Work7F0 g_targets;
extern int g_effect_id;
extern P8Motion g_caster_motion_seq;
extern OvlWork65C0 g_caster_shrink;
extern ColorTrack g_screen_flash;
extern int g_orb_normal_rot_x;
extern int g_orb_normal_rot_y;
extern s32 g_orb_draw_hook_id;
extern P8PppMgr g_particle_mgr;
extern P8PObj g_caster_particles[];
extern void *g_particle_heap_buf;

extern void effect_targets_init_field(int);
extern void particle_mgr_init(void *, void *, void *, int);
extern void particle_mgr_start(void *, void *, int, float, int, int, void *);
extern float effect_target_get_yaw(int);
extern void effect_color_flash_start(void *, int);
extern void effect_sound_seq_init(void *, void *, void *);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void orb_death_spin_scale_task_thunk(P8Task *);
extern void orb_death_main_task(P8Task *);
extern void orb_death_mesh_draw_cb(void *arg0, void *arg1);

int orb_death_scene_init(void)
{
    u_long128 vec;
    u8 *p = g_work_mem;
    struct Oef2Hdr *res;
    P8PppMgr *mgr;
    P8PObj *ctx;
    float (*trans)[4];
    float *d0;
    OvlWork65C0 *w;
    P8Task *t;

    g_particle_heap_buf = p;
    g_ppp_packet_buf = p + 0x40000;
    g_targets.w00 = 0x14;
    g_targets.w04 = 0;
    effect_targets_init_field(g_effect_id);

    res = &g_effect_oef2_data;
    mgr = &g_particle_mgr;
    mgr->cfg = P8ParticleConfig(res, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);

    ctx = g_caster_particles;
    trans = &ctx->trans.f;
    particle_mgr_start(mgr, ctx, 0, 0.55f, 0, 0, 0);
    d0 = *trans;
    effect_target_get_pos(-1, d0, 0);
    ctx->rot.v.y = effect_target_get_yaw(-1);
    ctx->trans.f[1] += 35.0f;
    MMI_COPY_VEC_A3(&vec, d0);

    ctx++;
    particle_mgr_start(mgr, ctx, 1, 0.7f, 0xF0, 0, 0);
    d0 = ctx->trans.f;
    {
        float *a1 = d0;
        effect_target_get_pos(-1, a1, 0);
    }
    ctx->rot.v.y = effect_target_get_yaw(-1);
    MMI_COPY_VEC_A3(d0, &vec);

    w = &g_caster_shrink;
    effect_target_set_org_mtx(-1, w);
    w->f40[0] = 0.0f;
    w->f40[1] = ctx->rot.v.y;
    w->f40[2] = 0.0f;
    w->f40[3] = 0.0f;
    effect_target_get_pos(-1, w->f50, 0);
    {
        float f64 = 1.0f;
        int w6c = 0x70;
        int c80;
        int c48;
        /* DEBT(REG): Keep cf0 in $7 to avoid an extra move. */
        register int cf0 __asm__("$7");

        w->f64 = f64;
        w->w6C = w6c;
        w->f68 = -1.0f / 90.0f;
        g_screen_flash.start[2] = 0xFF;
        g_screen_flash.start[1] = 0xFF;
        g_screen_flash.start[0] = 0xFF;
        c80 = 0x80;
        g_screen_flash.start[3] = c80;
        g_screen_flash.end[3] = 0;
        g_screen_flash.end[2] = 0;
        g_screen_flash.end[1] = 0;
        g_screen_flash.end[0] = 0;
        c48 = 0x48;
        g_screen_flash.blend = c48;
        w->w60 = 0;
        cf0 = 0xF0;
        g_screen_flash.delay = cf0;
        g_screen_flash.fix = 0;
    }
    effect_color_flash_start(&g_screen_flash, 0x40);

    g_orb_scale = 0.085f;
    g_orb_normal_rot_x = 0;
    g_orb_normal_rot_y = 0;
    g_orb_alpha = 0;
    g_orb_draw_hook_id = op_func_after_ot3d_set(orb_death_mesh_draw_cb, 0, 0, 0);
    effect_sound_seq_init(g_caster_sound_seq, res, g_caster_sound_cmds);
    effect_motion_seq_init(-1, &g_caster_motion_seq, g_caster_motion_cmds);

    t = effect_task_alloc(orb_death_spin_scale_task_thunk);
    t->group = 1;
    effect_task_enqueue(t);

    t = effect_task_alloc(orb_death_main_task);
    t->group = 2;
    effect_task_enqueue(t);

    return 0;
}
