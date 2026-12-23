#include "particle_runtime.h"
#include "animated_particle.h"

#include "ovl_resident.h"
#include "externs.h"
extern float g_mote_spread;
extern float g_blue_mote_scale;
extern float g_white_mote_scale;
extern float g_blue_mote_life_frames;
extern float g_white_mote_life_frames;
extern float g_blue_mote_speed;
extern float g_white_mote_speed;
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern void *g_blue_mote_shape_anim;
extern void *g_white_mote_shape_anim;
extern ShapeDrawWork g_shape_draw_work;
extern u8 g_mote_pool;
struct Chr;
extern struct Chr *g_monster2_chr;
extern int g_mote_active_count;
extern int g_tt_scene;
extern char g_msg_per_overflow[];
extern char g_msg_s2_particle_init[];
extern char g_msg_packet_oanm_overflow[];
extern char g_msg_s2_particle_close[];
extern char g_msg_s1_hit_init[];

extern int effect_debug_log(char *, ...);
extern void effect_debug_error(char *, ...);
extern void anim_particle_pool_init(void *, void *, int);
extern void anim_particle_pool_update(void *);
extern AnimatedParticle *anim_particle_pool_alloc(void *, void *);
extern void *anim_particle_pool_draw(void *, void *, void *, float);
extern void anim_particle_pool_set_forces(void *, int, float, float);
extern int anim_particle_pool_count_active(void *);
struct Chr;
struct Vec4;
extern void Ch_ElemGetPos(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out);

void shield_break_spawn_blue_mote(void *a0, void *a1, float *a2)
{
    AnimatedParticle *p;

    p = anim_particle_pool_alloc(a0, a1);
    if (p == 0) {
        effect_debug_log(g_msg_per_overflow);
        return;
    }
    p->flags = 2;
    p->life = p->remaining = (int)g_blue_mote_life_frames;
    p->pos[0] = a2[0] + g_mote_spread * ((((float)(rand() & 0x7FFF) / 32767.0f) - 0.5f) * 2.0f);
    p->pos[1] = a2[1] + g_mote_spread * ((((float)(rand() & 0x7FFF) / 32767.0f) - 0.5f) * 2.0f);
    p->pos[2] = a2[2] + g_mote_spread * ((((float)(rand() & 0x7FFF) / 32767.0f) - 0.5f) * 2.0f);
    p->velocity[0] = g_blue_mote_speed * ((((float)(rand() & 0x7FFF) / 32767.0f) - 0.5f) * 2.0f);
    p->velocity[1] = g_blue_mote_speed * ((((float)(rand() & 0x7FFF) / 32767.0f) - 0.5f) * 2.0f);
    p->velocity[2] = g_blue_mote_speed * ((((float)(rand() & 0x7FFF) / 32767.0f) - 0.5f) * 2.0f);
    p->anim.rotation = TkDegtoRad(((float)(rand() & 0x7FFF) / 32767.0f) * 360.0f);
    p->anim.scale = g_blue_mote_scale * 0.899999976f + (g_blue_mote_scale * 0.100000001f) * ((float)(rand() & 0x7FFF) / 32767.0f);
    rand();
    p->anim.r = 0x4B;
    p->anim.g = 0x81;
    p->anim.b = 0xCF;
}

void shield_break_spawn_white_mote(void *a0, void *a1, float *a2)
{
    AnimatedParticle *p;

    p = anim_particle_pool_alloc(a0, a1);
    if (p == 0) {
        effect_debug_log(g_msg_per_overflow);
        return;
    }
    p->flags = 2;
    p->life = p->remaining = (int)g_white_mote_life_frames;
    p->pos[0] = a2[0] + g_mote_spread * ((((float)(rand() & 0x7FFF) / 32767.0f) - 0.5f) * 2.0f);
    p->pos[1] = a2[1] + g_mote_spread * ((((float)(rand() & 0x7FFF) / 32767.0f) - 0.5f) * 2.0f);
    p->pos[2] = a2[2] + g_mote_spread * ((((float)(rand() & 0x7FFF) / 32767.0f) - 0.5f) * 2.0f);
    p->velocity[0] = g_white_mote_speed * ((((float)(rand() & 0x7FFF) / 32767.0f) - 0.5f) * 2.0f);
    p->velocity[1] = g_white_mote_speed * ((((float)(rand() & 0x7FFF) / 32767.0f) - 0.5f) * 2.0f);
    p->velocity[2] = g_white_mote_speed * ((((float)(rand() & 0x7FFF) / 32767.0f) - 0.5f) * 2.0f);
    p->anim.rotation = TkDegtoRad(((float)(rand() & 0x7FFF) / 32767.0f) * 360.0f);
    p->anim.scale = g_white_mote_scale * 0.899999976f + (g_white_mote_scale * 0.100000001f) * ((float)(rand() & 0x7FFF) / 32767.0f);
}

int shield_break_particle_init(void)
{
    effect_debug_log(g_msg_s2_particle_init);
    g_white_mote_shape_anim = op_oef2_a_get(g_effect_oef2, 4, 1);
    g_blue_mote_shape_anim = op_oef2_a_get(g_effect_oef2, 4, 0);
    memset(&g_shape_draw_work, 0, 0x30);
    g_shape_draw_work.draw.color.word = 0x80808080;
    g_shape_draw_work.draw.flags = 0x80;
    anim_particle_pool_init(&g_mote_pool, g_mote_particles, 500);
    anim_particle_pool_set_forces(&g_mote_pool, 0, 0.0f, 0.0f);
    return 1;
}

int shield_break_particle_update(void)
{
    float pos[4];
    int bone;

    bone = (int)op_random_p(152.0f);
    if (bone == 0) {
        bone = 1;
    }
    if (bone == 0x98) {
        bone = 0x97;
    }
    Ch_ElemGetPos(g_monster2_chr, bone, 0, (struct Vec4 *)pos);
    if (g_tt_scene < 0x168) {
        shield_break_spawn_white_mote(&g_mote_pool, g_white_mote_shape_anim, pos);
        shield_break_spawn_white_mote(&g_mote_pool, g_white_mote_shape_anim, pos);
        if (g_tt_scene % 5 == 0) {
            shield_break_spawn_blue_mote(&g_mote_pool, g_blue_mote_shape_anim, pos);
        }
    }
    anim_particle_pool_update(&g_mote_pool);
    g_mote_active_count = anim_particle_pool_count_active(&g_mote_pool);
    g_anim_particle_packet_ptr = anim_particle_pool_draw(&g_mote_pool, &g_shape_draw_work, g_anim_particle_packet_ptr, 0.0f);
    if ((u8 *)g_anim_particle_packet_ptr >= (u8 *)g_anim_particle_packet_buf + 0x80000) {
        effect_debug_error(g_msg_packet_oanm_overflow);
    }
    func_002DA610(0, 0);
    return anim_particle_pool_count_active(&g_mote_pool) != 0;
}

int shield_break_particle_close(void)
{
    effect_debug_log(g_msg_s2_particle_close, g_effect_frame);
    return 1;
}

int shield_break_hit_init(Slot80 *p)
{
    effect_debug_log(g_msg_s1_hit_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 0), 1);
    p->pose.position.x = -32.0f;
    p->pose.position.y = -22.0f;
    p->pose.position.z = 23.0f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = -0x1600;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.329593986f;
    p->pose.scale[3] = 1.0f;
    return 1;
}
