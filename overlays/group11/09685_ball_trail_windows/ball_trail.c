/* EE Battle-Effect Overlay: group 0x11, file 09685
 * .text: 0x01B011E8..0x01B01778 (7 functions).
 */
#include "shared/particle/particle_resource_bindings.h"
#include "shared/particle/animated/animated_particle.h"

#include "shared/battle/resident_api.h"
#include "window_timeline.h"
#include "ffx/oef2.h"
extern u8 *g_anim_particle_packet_buf;
extern u8 *g_anim_particle_packet_ptr;
extern void *g_trail_shape_anim;
extern ShapeDrawWork g_shape_draw_work;
extern void *g_trail_particles;
extern u8 g_trail_particle_pool[];
extern void *g_ball_chr;
extern char g_msg_per_overflow[];
extern char g_msg_s2_trail_init[];
extern char g_msg_ball_hd[];
extern char g_msg_packet_oanm_overflow[];
extern char g_msg_s2_trail_close[];

extern void jecht_shot_window_flags_clear(void);
extern void jecht_shot_window_flags_poll(void);
extern void jecht_shot_windows_state_update(int);
extern void effect_debug_log(const char *, ...);
extern void effect_debug_error(const char *, ...);
extern void anim_particle_pool_init(void *, void *, int);
extern void anim_particle_pool_update(void *);
extern AnimatedParticle *anim_particle_pool_alloc(void *, void *);
extern u8 *anim_particle_pool_draw(void *, void *, void *, float);
extern void anim_particle_pool_set_forces(void *, float, float, int);
extern int timed_effect_ring_update(TtRing *);

struct Chr;
struct Vec4;
extern void Ch_ElemGetPos(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out);
extern void *AtelGetCharHandleFromBindPC2(int);

/* 0 to 1 */
#define RANDOM_01() ((float)(rand() & 0x7FFF) / 32767.0f)

/* A spark near the ball; it grows to four times its size and fades out in 16 frames. */
void jecht_shot_trail_spawn_particle(void *pool, void *shape_anim, float *pos)
{
    AnimatedParticle *p;
    float scale;

    p = anim_particle_pool_alloc(pool, shape_anim);
    if (p == 0) {
        effect_debug_log(g_msg_per_overflow);
        return;
    }
    p->remaining = 0x10;
    p->life = 0x10;
    p->flags = 0xC;
    p->pos[0] = pos[0] + (RANDOM_01() - 0.5f) * 2.0f;
    p->pos[1] = pos[1] + (RANDOM_01() - 0.5f) * 2.0f;
    p->pos[2] = pos[2] + (RANDOM_01() - 0.5f) * 2.0f;
    p->velocity[0] = (RANDOM_01() - 0.5f) * 2.0f;
    p->velocity[1] = (RANDOM_01() - 0.5f) * 2.0f;
    p->velocity[2] = (RANDOM_01() - 0.5f) * 2.0f;
    p->anim.rotation = TkDegtoRad(RANDOM_01() * 360.0f);
    p->anim.scale = RANDOM_01() * 0.0625f;
    scale = RANDOM_01() * 0.0625f;
    p->color0[0] = 0x62;
    p->color0[1] = 0x74;
    p->color0[2] = 0xBA;
    p->color0[3] = 0x10;
    p->color1[0] = 0x2B;
    p->color1[1] = 0x2A;
    p->color1[2] = 0x6B;
    p->color1[3] = 0;
    p->scale0 = scale;
    p->scale1 = scale * 4.0f;
}

int jecht_shot_trail_init(void)
{
    effect_debug_log(g_msg_s2_trail_init);
    g_ball_chr = AtelGetCharHandleFromBindPC2(0x14);
    if (g_ball_chr == 0) {
        effect_debug_error(g_msg_ball_hd);
    }
    g_trail_shape_anim = op_oef2_a_get(g_effect_oef2, OEF2_TABLE_MODELS, 0);
    memset(&g_shape_draw_work, 0, 0x30);
    g_shape_draw_work.draw.flags = 0x80;
    g_shape_draw_work.draw.color = 0x80808080;
    anim_particle_pool_init(g_trail_particle_pool, g_trail_particles, 0x64);
    anim_particle_pool_set_forces(g_trail_particle_pool, 0.0f, 0.0f, 0);
    return 1;
}

int jecht_shot_trail_update(void)
{
    float pos[4];

    Ch_ElemGetPos(g_ball_chr, 0, 0, (struct Vec4 *)pos);
    jecht_shot_trail_spawn_particle(g_trail_particle_pool, g_trail_shape_anim, pos);
    jecht_shot_trail_spawn_particle(g_trail_particle_pool, g_trail_shape_anim, pos);
    anim_particle_pool_update(g_trail_particle_pool);
    g_anim_particle_packet_ptr = anim_particle_pool_draw(g_trail_particle_pool, &g_shape_draw_work, g_anim_particle_packet_ptr, 0.0f);
    if (g_anim_particle_packet_ptr >= g_anim_particle_packet_buf + 0x80000) {
        effect_debug_error(g_msg_packet_oanm_overflow);
    }
    sceGsSyncPath(0, 0);
    return 1;
}

int jecht_shot_trail_close(void)
{
    effect_debug_log(g_msg_s2_trail_close);
    return 1;
}

void jecht_shot_window_before_wot_cb(void *first, void *second)
{
    if (AtelGetEffectFlag(9) == 0) {
        return;
    }
    op_zbuf_fill(0);
    if (AtelGetEffectFlag(10) != 0) {
        jecht_shot_window_flags_clear();
        jecht_shot_windows_state_update(0);
    } else {
        jecht_shot_window_flags_poll();
        jecht_shot_windows_state_update(1);
    }
    timed_effect_ring_update(&g_s1_tt_scene);
}

void jecht_shot_window_flags_clear(void)
{
    int i;

    for (i = 0; i < WINDOW_COUNT; i++) {
        g_window_flags_prev[i] = g_window_flags[i];
        g_window_flags[i] = 0;
    }
}

void jecht_shot_window_flags_poll(void)
{
    int i;

    for (i = 0; i < WINDOW_COUNT; i++) {
        g_window_flags_prev[i] = g_window_flags[i];
    }
    for (i = 0; i < WINDOW_COUNT; i++) {
        if (AtelGetEffectFlag(i) != 0) {
            g_window_flags[i] = 1;
        } else {
            g_window_flags[i] = 0;
        }
    }
}
