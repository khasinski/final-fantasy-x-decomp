/* Effect 09580: particle effect of an event with a monster, which slowly appears. From the start the part "spinball"
 * plays at a fixed point; from frame 80 on the monster fades in within 120 frames, and from frame 200 five small
 * "minigenko" parts start one by one at random places of its body. The event script drives it: effect flag 0 lets the
 * timeline run, flag 1 ends the effect (scene.c). */
#include "ffx/oef2.h"
#include "shared/task/timed/timed_effect.h"
#include "shared/particle/looping_particle.h"
#include "ffx/chr_shade.h"

#include "shared/battle/resident_api.h"
extern T6_PrOps g_particle_prop_ops[];
extern TtEnt g_effect_timeline[];
extern u8 *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern int g_effect_id;
extern void *g_effect_oef2;
extern void *g_monster1_chr;
extern int g_effect_frame;
extern TtRing g_tt_scene;
extern float g_monster1_opacity;
extern char g_msg_s0_minigenko_init[];
extern char g_msg_s0_minigenko_close[];
extern char g_msg_scene_spinball_init[];
extern char g_msg_s0_spinball_close[];
extern char g_msg_op_effect_init[];
extern char g_msg_mc_monster1[];
extern u8 g_effect_oef2_data[];
extern u8 g_work_mem[];


struct Chr;
void Ch_ElemGetPos(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out);
void *AtelGetCharHandleFromBindPC2(int);

int effect_debug_log(char *fmt, ...);
void effect_debug_error(char *fmt, ...);
void timed_effect_ring_init(TtRing *r, TtEnt *tbl, int n);

int effect_unused_stub_return_1(void)
{
    return 1;
}

void home_pyrefly_mini_init(Slot80 *p)
{
    int joint;
    float scale;

    effect_debug_log(g_msg_s0_minigenko_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 1), 1);
    joint = rand() % 0xB8;
    Ch_ElemGetPos(g_monster1_chr, joint, 0, (struct Vec4 *)&p->pose.position.x);
    SetPartAngles(p, 0, 0, 0);
    scale = ((float)(rand() & 0x7FFF) / 32767.0f) * 0.039f + 0.091f;
    SetPartScale(p, scale);
}

int home_pyrefly_mini_update(Slot80 *p)
{
    return RunPart(p);
}

int home_pyrefly_mini_close(Slot80 *p)
{
    effect_debug_log(g_msg_s0_minigenko_close, g_effect_frame);
    return FreePart(p);
}

int home_pyrefly_fade_init(void)
{
    g_monster1_opacity = 0.0f;
    return 1;
}

int home_pyrefly_fade_update(void)
{
    g_monster1_opacity += 1.0f / 120.0f;
    if (g_monster1_opacity >= 1.0f) {
        g_monster1_opacity = 1.0f;
    }
    Ch_SetTransparent(g_monster1_chr, g_monster1_opacity, 0);
    return 1;
}

void home_pyrefly_spinball_init(Slot80 *p)
{
    effect_debug_log(g_msg_scene_spinball_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 0), 1);
    SetPartPosition(p, -105.355476f, -24.529911f, 90.249176f);
    SetPartAngles(p, 0, 0, 0);
    SetPartScale(p, 0.15f);
    Ch_DrawSetSituation(g_monster1_chr, 1);
}

int home_pyrefly_spinball_update(Slot80 *p)
{
    Ch_DrawMainSituation(1);
    op_zbuf_fill(0);
    return RunPart(p);
}

int home_pyrefly_spinball_close(Slot80 *p)
{
    effect_debug_log(g_msg_s0_spinball_close, g_effect_frame);
    Ch_DrawSetSituation(g_monster1_chr, 0);
    return FreePart(p);
}

int home_pyrefly_effect_init(int effectId)
{
    effect_debug_log(g_msg_op_effect_init);
    g_particle_heap_buf = g_work_mem;
    g_ppp_packet_buf = g_particle_heap_buf + 0x100000;
    g_effect_id = effectId;
    g_effect_oef2 = g_effect_oef2_data;
    op_oef2_set2(g_effect_oef2_data);
    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 1000, 0x2000);
    g_particle_cfg = op_oef2_a_get(g_effect_oef2, OEF2_TABLE_PARTICLES, 0);
    _pppInitData(g_particle_cfg, g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, g_particle_cfg, g_particle_heap_buf, 0x100000);
    BindParticleResources(&g_particle_heap_mgr, g_particle_cfg);
    timed_effect_ring_init(&g_tt_scene, g_effect_timeline, 7);
    g_monster1_chr = AtelGetCharHandleFromBindPC2(0x14);
    if (g_monster1_chr == 0) {
        effect_debug_error(g_msg_mc_monster1);
    }
    Ch_SetTransparent(g_monster1_chr, 0.0f, 0);
    return 1;
}
