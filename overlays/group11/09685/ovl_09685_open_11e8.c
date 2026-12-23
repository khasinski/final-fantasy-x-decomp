/* EE Battle-Effect Overlay: group 0x11, file 09685
 * .text: 0x01B011E8..0x01B01778 (7 functions).
 */
#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
typedef struct PObj9685 {
    u8 pad00[0x10];
    float x, y, z, w;
    float vx, vy, vz, vw;
    s32 w30, w34, w38;
    u8 pad3c[0x34];
    float f70, f74;
    u8 pad78[0x18];
    s32 c90, c94, c98, c9c;
    s32 ca0, ca4, ca8, cac;
    float fb0, fb4;
} PObj9685;

typedef struct DrawCtx_09685 {
    u16 h00;
    u16 h02;
    u32 w04;
    u8 pad08[0x28];
} DrawCtx_09685;

extern u8 *g_anim_particle_packet_buf;
extern u8 *g_anim_particle_packet_ptr;
extern void *g_trail_shape_anim;
extern DrawCtx_09685 g_shape_draw_work;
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
extern void effect_debug_log(const char *);
extern void effect_debug_error(const char *);
extern void anim_particle_pool_init(void *, void *, int);
extern void anim_particle_pool_update(void *);
extern PObj9685 *anim_particle_pool_alloc(void *, void *);
extern u8 *anim_particle_pool_draw(void *, void *, void *, float);
extern void anim_particle_pool_set_forces(void *, int, float, float);
extern void timed_effect_ring_update(void *);

struct Chr;
struct Vec4;
extern void Ch_ElemGetPos(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out);
extern void *AtelGetCharHandleFromBindPC2(int);

void jecht_shot_trail_spawn_particle(void *a0, void *a1, float *pos)
{
    PObj9685 *p;
    float f;

    p = anim_particle_pool_alloc(a0, a1);
    if (p == 0) {
        effect_debug_log(g_msg_per_overflow);
        return;
    }
    p->w34 = 0x10;
    p->w30 = 0x10;
    p->w38 = 0xC;
    p->x = pos[0] + ((float)(rand() & 0x7FFF) / 32767.0f - 0.5f) * 2.0f;
    p->y = pos[1] + ((float)(rand() & 0x7FFF) / 32767.0f - 0.5f) * 2.0f;
    p->z = pos[2] + ((float)(rand() & 0x7FFF) / 32767.0f - 0.5f) * 2.0f;
    p->vx = ((float)(rand() & 0x7FFF) / 32767.0f - 0.5f) * 2.0f;
    p->vy = ((float)(rand() & 0x7FFF) / 32767.0f - 0.5f) * 2.0f;
    p->vz = ((float)(rand() & 0x7FFF) / 32767.0f - 0.5f) * 2.0f;
    p->f74 = TkDegtoRad(((float)(rand() & 0x7FFF) / 32767.0f) * 360.0f);
    p->f70 = ((float)(rand() & 0x7FFF) / 32767.0f) * 0.0625f;
    f = ((float)(rand() & 0x7FFF) / 32767.0f) * 0.0625f;
    p->c90 = 0x62;
    p->c94 = 0x74;
    p->c98 = 0xBA;
    p->c9c = 0x10;
    p->ca0 = 0x2B;
    p->ca4 = 0x2A;
    p->ca8 = 0x6B;
    p->cac = 0;
    p->fb0 = f;
    p->fb4 = f * 4.0f;
}

int jecht_shot_trail_init(void)
{
    effect_debug_log(g_msg_s2_trail_init);
    g_ball_chr = AtelGetCharHandleFromBindPC2(0x14);
    if (g_ball_chr == 0) {
        effect_debug_error(g_msg_ball_hd);
    }
    g_trail_shape_anim = op_oef2_a_get(g_effect_oef2, 4, 0);
    memset(&g_shape_draw_work, 0, 0x30);
    g_shape_draw_work.h02 = 0x80;
    g_shape_draw_work.w04 = 0x80808080;
    anim_particle_pool_init(g_trail_particle_pool, g_trail_particles, 0x64);
    anim_particle_pool_set_forces(g_trail_particle_pool, 0, 0.0f, 0.0f);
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
    func_002DA610(0, 0);
    return 1;
}

int jecht_shot_trail_close(void)
{
    effect_debug_log(g_msg_s2_trail_close);
    return 1;
}

void jecht_shot_window_before_wot_cb(void *arg0, void *arg1)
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
    timed_effect_ring_update(g_s1_tt_scene);
}

void jecht_shot_window_flags_clear(void)
{
    int i;

    for (i = 0; i < 9; i++) {
        g_window_flags_prev[i] = g_window_flags[i];
        g_window_flags[i] = 0;
    }
}

void jecht_shot_window_flags_poll(void)
{
    int i;

    for (i = 0; i < 9; i++) {
        g_window_flags_prev[i] = g_window_flags[i];
    }
    for (i = 0; i < 9; i++) {
        if (AtelGetEffectFlag(i) != 0) {
            g_window_flags[i] = 1;
        } else {
            g_window_flags[i] = 0;
        }
    }
}
