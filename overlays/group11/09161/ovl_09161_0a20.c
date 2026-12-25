/* Effect 09161 (Full-Life, underwater; also Mega Phoenix and Final Phoenix): starts the scene once the battle code
 * lets the effect begin. Every target gets two particle parts: one 90 units above it with the sounds, and 22 frames
 * later one at the target, which applies the result on its first frame. The next target follows 15 frames later. A
 * single target has its own sound list, and the map is dimmed to a third. The version for dry land is 09160. */
#include "p8_effects.h"
#include "p8_particle_setup.h"
#include "ovl_msg_types.h"

#include "../../types/Ovl09158Obj.h"

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_particle_prop_ops[];
extern void particle_apply_damage(P8PObj *);
extern u8 g_multi_target_sound_cmds[];
extern u8 g_single_target_sound_cmds[];
extern OvlHdr g_ovl_hdr;
extern void *g_particle_heap_buf;
extern void *g_ppp_packet_buf;
extern P8PppMgr g_ovl_mgr;
extern P8PObj g_target_particles[];
extern P8Fade g_screen_fades[];

extern void particle_mgr_init(void *, void *, void *, int);
extern void effect_target_get_pos(int, void *, int);
extern Ovl09158Obj *particle_mgr_start(void *, void *, int, float, int, int, void *);
extern void effect_sound_seq_init(void *, void *, void *);
extern int effect_target_get_chr_id(int);
extern void effect_screen_fade_gray_start(P8Fade *, int, int, float, float);
extern void effect_set_map_color_mod(int);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void effect_poll_particles_and_terminate(P8Task *);

int full_life_uw_scene_init(void)
{
    u8 *p = g_ovl_buf;
    P8PppMgr *mgr = &g_ovl_mgr;
    P8PObj *ctx;
    int n;
    u8 *dat;
    int i;
    int delay = 0;

    g_ppp_packet_buf = p + 0x40000;
    g_particle_heap_buf = p;
    mgr->cfg = P8ParticleConfig(g_ovl_res, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);
    n = g_ovl_hdr.count;
    ctx = g_target_particles;
    dat = (n == 1) ? g_single_target_sound_cmds : g_multi_target_sound_cmds;
    for (i = 0; i < n; i++) {
        float pos[4];
        Ovl09158Obj *obj;
        u8 *q;
        effect_target_get_pos(i, pos, 0);
        obj = particle_mgr_start(mgr, ctx, 1, 0.025f, delay, 0, 0);
        effect_target_get_pos(i, &ctx->trans.v.x, 5);
        ctx->trans.v.y = pos[1] - 90.0f;
        obj->f64 += obj->f64;
        q = p + ((i << 6) + 0x140000);
        effect_sound_seq_init(q, g_ovl_res, dat);
        ctx->attachment = q;
        ctx++;
        particle_mgr_start(mgr, ctx, 0, 0.032f, delay + 22, 0, particle_apply_damage);
        delay += 15;
        effect_target_get_pos(i, &ctx->trans.v.x, 5);
        ctx->trans.v.y = pos[1] - 6.0f;
        ctx->param.chr = effect_target_get_chr_id(i);
        ctx++;
    }
    effect_screen_fade_gray_start(&g_screen_fades[0], 8, 0, 1.0f, 0.33f);
    effect_screen_fade_gray_start(&g_screen_fades[1], 16, (g_ovl_hdr.count - 1) * 15 + 46, 0.33f, 1.0f);
    effect_set_map_color_mod(1);
    effect_task_enqueue(effect_task_alloc(effect_poll_particles_and_terminate));
    return 0;
}
