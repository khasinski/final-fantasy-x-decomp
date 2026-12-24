#include "particle_runtime.h"
#include "animated_particle.h"

#include "ovl_resident.h"
#include "externs.h"
#include "ffx/oef2.h"

#define SMOKE_LIFE 32

extern float g_smoke_alpha_curve[];
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern ShapeDrawWork g_smoke_draw_work;
extern ShapeAnimation *g_smoke_shape_anim;
extern void *g_smoke_particle_bufs[2];
extern AnimatedParticlePool g_s0_smoke_pool;
extern AnimatedParticlePool g_s3_smoke_pool;
extern struct Chr *g_tidus_chr;
extern int g_s0_tt_scene;
extern int g_s3_tt_scene;

extern char g_msg_per_overflow[];
extern char g_msg_s3_smoke_init[];
extern char g_msg_smoke_spawn[];
extern char g_msg_s0_smoke_init[];
extern char g_msg_empty[];
extern char g_msg_s2_splash_init[];

int effect_debug_log(char *, ...);
void effect_debug_error(char *, ...);
void anim_particle_pool_init(void *, void *, int);
void anim_particle_pool_update(void *);
AnimatedParticle *anim_particle_pool_alloc(void *, void *);
void *anim_particle_pool_draw(void *, void *, void *, float);
void anim_particle_pool_set_forces(void *, int, float, float);
struct Chr;
void Ch_ElemGetPos(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out);

AnimatedParticle *geosgano_spawn_smoke_particle(AnimatedParticlePool *pool, ShapeAnimation *shape_anim, float *center)
{
    AnimatedParticle *p = anim_particle_pool_alloc(pool, shape_anim);

    if (p == 0) {
        effect_debug_log(g_msg_per_overflow);
        return 0;
    }
    p->remaining = SMOKE_LIFE;
    p->pos[0] = center[0] + ((float)(rand() & 0x7FFF) / 32767.0f - 0.5f) * 2.0f * 5.0f;
    p->pos[1] = center[1] + ((float)(rand() & 0x7FFF) / 32767.0f - 0.5f) * 2.0f * 5.0f;
    p->pos[2] = center[2] + ((float)(rand() & 0x7FFF) / 32767.0f - 0.5f) * 2.0f * 5.0f;
    p->velocity[0] = ((float)(rand() & 0x7FFF) / 32767.0f - 0.5f) * 2.0f * 0.3f;
    p->velocity[1] = ((float)(rand() & 0x7FFF) / 32767.0f - 0.5f) * 2.0f * 0.3f;
    p->velocity[2] = ((float)(rand() & 0x7FFF) / 32767.0f - 0.5f) * 2.0f * 0.3f;
    p->anim.scale = ((float)(rand() & 0x7FFF) / 32767.0f) * 0.5f + 1.0f;
    p->anim.r = 0x12;
    p->anim.g = 0x13;
    p->anim.b = 0x10;
    return p;
}

int geosgano_s3_smoke_init(void)
{
    effect_debug_log(g_msg_s3_smoke_init);
    g_smoke_shape_anim = op_oef2_a_get(g_effect_oef2, OEF2_TABLE_MODELS, 0);
    anim_particle_pool_init(&g_s3_smoke_pool, g_smoke_particle_bufs[1], 100);
    anim_particle_pool_set_forces(&g_s3_smoke_pool, 0, 0.0f, 0.0f);
    return 1;
}

int geosgano_s3_smoke_update(AnimatedParticlePool *pool)
{
    float pos[4];
    int i;
    AnimatedParticle *p;

    Ch_ElemGetPos(g_tidus_chr, 0x85, 0, (struct Vec4 *)pos);
    if (g_s3_tt_scene < 100) {
        p = geosgano_spawn_smoke_particle(pool, g_smoke_shape_anim, pos);
        if (p == 0) {
            effect_debug_error(g_msg_smoke_spawn);
        }
        p->anim.scale *= 0.5f;
        p->pos[0] = pos[0] + ((float)(rand() & 0x7FFF) / 32767.0f - 0.5f) * 2.0f * 2.0f;
        p->pos[1] = pos[1] + ((float)(rand() & 0x7FFF) / 32767.0f - 0.5f) * 2.0f * 2.0f;
        p->pos[2] = pos[2] + ((float)(rand() & 0x7FFF) / 32767.0f - 0.5f) * 2.0f * 2.0f;
        p->anim.r = 0x46;
        p->anim.g = 0x50;
        p->anim.b = 0x5A;
    }
    p = pool->items;
    for (i = 0; i < pool->count; i++, p++) {
        if (p->active != 0) {
            p->anim.alpha = (float)((double)g_smoke_alpha_curve[SMOKE_LIFE - p->remaining] * 0.0390625);
        }
    }
    anim_particle_pool_update(pool);
    {
        void *packet = g_anim_particle_packet_ptr;
        g_anim_particle_packet_ptr = anim_particle_pool_draw(pool, &g_smoke_draw_work, packet, 0.0f);
    }
    return 1;
}

int geosgano_s0_smoke_init(void)
{
    effect_debug_log(g_msg_s0_smoke_init);
    g_smoke_shape_anim = op_oef2_a_get(g_effect_oef2, OEF2_TABLE_MODELS, 0);
    anim_particle_pool_init(&g_s0_smoke_pool, g_smoke_particle_bufs[0], 100);
    anim_particle_pool_set_forces(&g_s0_smoke_pool, 0, 0.0f, 0.0f);
    return 1;
}

int geosgano_s0_smoke_update(AnimatedParticlePool *pool)
{
    float pos[4];
    int i;
    AnimatedParticle *p;

    Ch_ElemGetPos(g_monster_chr, 0xA, 0, (struct Vec4 *)pos);
    if (g_s0_tt_scene < 0x235 && g_s0_tt_scene % 5 == 0) {
        geosgano_spawn_smoke_particle(pool, g_smoke_shape_anim, pos);
    }
    p = pool->items;
    for (i = 0; i < pool->count; i++, p++) {
        if (p->active != 0) {
            int idx = SMOKE_LIFE - p->remaining;
            p->anim.alpha = g_smoke_alpha_curve[idx];
            if (idx >= SMOKE_LIFE) {
                effect_debug_error(g_msg_empty);
            } else if (idx < 0) {
                effect_debug_error(g_msg_empty);
            }
        }
    }
    anim_particle_pool_update(pool);
    {
        void *packet = g_anim_particle_packet_ptr;
        g_anim_particle_packet_ptr = anim_particle_pool_draw(pool, &g_smoke_draw_work, packet, 100.0f);
    }
    return 1;
}

void geosgano_splash_init(Slot80 *p)
{
    effect_debug_log(g_msg_s2_splash_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 5), 1);
    p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.03114929982f;
    p->pose.scale[3] = 1.0f;
    p->pose.position.x = -29.0f;
    p->pose.position.y = -121.0f;
    p->pose.position.z = -6.0f;
    p->pose.position.w = 0.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
}
