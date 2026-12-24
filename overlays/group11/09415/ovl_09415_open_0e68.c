#include "particle_runtime.h"
#include "animated_particle.h"

#include "ovl_resident.h"
#include "externs.h"
extern float g_bubble_alpha_curve[];
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern Slot80 g_splash_parts[];
extern void *g_bubble_shape_anim;
extern u8 g_bubble_draw_work;
extern AnimatedParticlePool g_bubble_pool;
extern char g_msg_particle_overflow[];
extern char g_msg_bubble_draw_init[];
extern char g_msg_splash_init[];

extern int effect_debug_log(char *, ...);
extern void anim_particle_pool_init(void *, void *, int);
extern void anim_particle_pool_update(void *);
extern AnimatedParticle *anim_particle_pool_alloc(void *, void *);
extern void *anim_particle_pool_draw(void *, void *, void *, float);
extern void anim_particle_pool_set_forces(void *, int, float, float);
struct Chr;
struct Vec4;
extern void Ch_ElemGetPos(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out);

void sahagin_dive_spawn_bubble(void *pool, void *shape_anim, float *center)
{
    AnimatedParticle *p;

    p = anim_particle_pool_alloc(pool, shape_anim);
    if (p == 0) {
        effect_debug_log(g_msg_particle_overflow);
        return;
    }
    p->remaining = 0x20;
    p->pos[0] = center[0] + (((float)(rand() & 0x7FFF) / 32767.0f) - 0.5f) * 2.0f * 7.0f;
    p->pos[1] = center[1] + (((float)(rand() & 0x7FFF) / 32767.0f) - 0.5f) * 2.0f * 7.0f;
    p->pos[2] = center[2] + (((float)(rand() & 0x7FFF) / 32767.0f) - 0.5f) * 2.0f * 7.0f;
    p->velocity[0] = (((float)(rand() & 0x7FFF) / 32767.0f) - 0.5f) * 2.0f * 0.5f;
    p->velocity[1] = (((float)(rand() & 0x7FFF) / 32767.0f) - 0.5f) * 2.0f * 0.5f;
    p->velocity[2] = (((float)(rand() & 0x7FFF) / 32767.0f) - 0.5f) * 2.0f * 0.5f;
    p->anim.rotation = TkDegtoRad(((float)(rand() & 0x7FFF) / 32767.0f) * 360.0f);
    p->anim.scale = ((float)(rand() & 0x7FFF) / 32767.0f) * 0.015;
}

int sahagin_dive_emit_bubbles(int idx)
{
    float pos[4];
    int i;

    Ch_ElemGetPos(g_monster_chrs[idx], 0x39, 0, (struct Vec4 *)pos);
    for (i = 0; i < 5; i++) {
        sahagin_dive_spawn_bubble(&g_bubble_pool, g_bubble_shape_anim, pos);
    }
    return 1;
}

int sahagin_dive_bubble_draw_init(void)
{
    effect_debug_log(g_msg_bubble_draw_init, g_effect_frame);
    g_bubble_shape_anim = op_oef2_a_get(g_effect_oef2, 4, 0);
    anim_particle_pool_init(&g_bubble_pool, g_bubble_particles, 1000);
    anim_particle_pool_set_forces(&g_bubble_pool, 0, 0.0250000004f, 0.0f);
    return 1;
}

int sahagin_dive_bubble_draw_update(void)
{
    int i;
    AnimatedParticle *item = g_bubble_pool.items;
    void *packet;

    for (i = 0; i < g_bubble_pool.count; i++, item++) {
        if (item->active != 0) {
            item->anim.alpha = g_bubble_alpha_curve[0x20 - item->remaining] * 0.5f;
        }
    }
    anim_particle_pool_update(&g_bubble_pool);
    packet = g_shape_packet_ptr;
    g_shape_packet_ptr = anim_particle_pool_draw(&g_bubble_pool, &g_bubble_draw_work, packet, 0.0f);
    return 1;
}

int sahagin_dive_splash_init(Slot80 *p)
{
    int idx = p - g_splash_parts;

    effect_debug_log(g_msg_splash_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 0), 1);
    if (idx == 0) {
        p->pose.position.x = -3.63757491f;
        p->pose.position.y = -120.724068f;
        p->pose.position.z = -26.2202148f;
        p->pose.position.w = 1.0f;
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.075000003f;
        p->pose.scale[3] = 1.0f;
    } else if (idx == 1) {
        p->pose.position.x = -59.2131729f;
        p->pose.position.y = -120.624008f;
        p->pose.position.z = -33.7565346f;
        p->pose.position.w = 1.0f;
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.075000003f;
        p->pose.scale[3] = 1.0f;
    } else if (idx == 2) {
        p->pose.position.x = -34.6952019f;
        p->pose.position.y = -121.432281f;
        p->pose.position.z = -33.9010849f;
        p->pose.position.w = 1.0f;
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.0489999987f;
        p->pose.scale[3] = 1.0f;
    }
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    return 1;
}
