#include "particle_runtime.h"

#include "ovl_resident.h"
#include "externs.h"
typedef struct SpawnParticle_09420_u24d0 {
    int active;         /* 0x00 */
    u8 pad04[0xC];
    float pos[3];       /* 0x10 */
    float f1c;          /* 0x1C */
    float vel[3];       /* 0x20 */
    float f2c;          /* 0x2C */
    int w30;            /* 0x30 */
    int w34;            /* 0x34 */
    u8 pad38[0x38];
    float f70;          /* 0x70 */
    float f74;          /* 0x74 */
    int c78;            /* 0x78 */
    int c7c;            /* 0x7C */
    int c80;            /* 0x80 */
    float f84;          /* 0x84 */
    u8 pad88[0x38];     /* total 0xC0 */
} SpawnParticle_09420_u24d0;

typedef struct PPool_09420 {
    int count;          /* 0x00 */
    SpawnParticle_09420_u24d0 *items;    /* 0x04 */
    u8 pad08[0x68];
} PPool_09420;

extern float g_smoke_alpha_curve[];
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern u8 g_smoke_draw_work[];
extern u8 *g_smoke_shape_anim;
extern void *g_smoke_particle_bufs;
extern void *g_s3_smoke_particle_buf;
extern PPool_09420 g_s0_smoke_pool;
extern PPool_09420 g_s3_smoke_pool;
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
SpawnParticle_09420_u24d0 *anim_particle_pool_alloc(void *, void *);
void *anim_particle_pool_draw(void *, void *, void *, float);
void anim_particle_pool_set_forces(void *, int, float, float);
struct Chr;
void Ch_ElemGetPos(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out);

SpawnParticle_09420_u24d0 *geosgano_spawn_smoke_particle(void *a0, void *a1, float *a2)
{
    SpawnParticle_09420_u24d0 *p = anim_particle_pool_alloc(a0, a1);

    if (p == 0) {
        effect_debug_log(g_msg_per_overflow);
        return 0;
    }
    p->w34 = 0x20;
    p->pos[0] = a2[0] + ((float)(rand() & 0x7FFF) / 32767.0f - 0.5f) * 2.0f * 5.0f;
    p->pos[1] = a2[1] + ((float)(rand() & 0x7FFF) / 32767.0f - 0.5f) * 2.0f * 5.0f;
    p->pos[2] = a2[2] + ((float)(rand() & 0x7FFF) / 32767.0f - 0.5f) * 2.0f * 5.0f;
    p->vel[0] = ((float)(rand() & 0x7FFF) / 32767.0f - 0.5f) * 2.0f * 0.3f;
    p->vel[1] = ((float)(rand() & 0x7FFF) / 32767.0f - 0.5f) * 2.0f * 0.3f;
    p->vel[2] = ((float)(rand() & 0x7FFF) / 32767.0f - 0.5f) * 2.0f * 0.3f;
    p->f70 = ((float)(rand() & 0x7FFF) / 32767.0f) * 0.5f + 1.0f;
    p->c78 = 0x12;
    p->c7c = 0x13;
    p->c80 = 0x10;
    return p;
}

int geosgano_s3_smoke_init(void)
{
    effect_debug_log(g_msg_s3_smoke_init);
    g_smoke_shape_anim = (u8 *)op_oef2_a_get(g_effect_oef2, 4, 0);
    anim_particle_pool_init(&g_s3_smoke_pool, g_s3_smoke_particle_buf, 100);
    anim_particle_pool_set_forces(&g_s3_smoke_pool, 0, 0.0f, 0.0f);
    return 1;
}

int geosgano_s3_smoke_update(PPool_09420 *pool)
{
    float pos[4];
    int i;
    SpawnParticle_09420_u24d0 *p;

    Ch_ElemGetPos(g_tidus_chr, 0x85, 0, (struct Vec4 *)pos);
    if (g_s3_tt_scene < 100) {
        p = geosgano_spawn_smoke_particle(pool, g_smoke_shape_anim, pos);
        if (p == 0) {
            effect_debug_error(g_msg_smoke_spawn);
        }
        p->f70 *= 0.5f;
        p->pos[0] = pos[0] + ((float)(rand() & 0x7FFF) / 32767.0f - 0.5f) * 2.0f * 2.0f;
        p->pos[1] = pos[1] + ((float)(rand() & 0x7FFF) / 32767.0f - 0.5f) * 2.0f * 2.0f;
        p->pos[2] = pos[2] + ((float)(rand() & 0x7FFF) / 32767.0f - 0.5f) * 2.0f * 2.0f;
        p->c78 = 0x46;
        p->c7c = 0x50;
        p->c80 = 0x5A;
    }
    p = pool->items;
    for (i = 0; i < pool->count; i++, p++) {
        if (p->active != 0) {
            p->f84 = (float)((double)g_smoke_alpha_curve[0x20 - p->w34] * 0.0390625);
        }
    }
    anim_particle_pool_update(pool);
    {
        void *tmp = g_anim_particle_packet_ptr;
        g_anim_particle_packet_ptr = anim_particle_pool_draw(pool, g_smoke_draw_work, tmp, 0.0f);
    }
    return 1;
}

int geosgano_s0_smoke_init(void)
{
    effect_debug_log(g_msg_s0_smoke_init);
    g_smoke_shape_anim = (u8 *)op_oef2_a_get(g_effect_oef2, 4, 0);
    anim_particle_pool_init(&g_s0_smoke_pool, g_smoke_particle_bufs, 100);
    anim_particle_pool_set_forces(&g_s0_smoke_pool, 0, 0.0f, 0.0f);
    return 1;
}

int geosgano_s0_smoke_update(PPool_09420 *pool)
{
    float pos[4];
    int i;
    SpawnParticle_09420_u24d0 *p;

    Ch_ElemGetPos(g_monster_chr, 0xA, 0, (struct Vec4 *)pos);
    if (g_s0_tt_scene < 0x235 && g_s0_tt_scene % 5 == 0) {
        geosgano_spawn_smoke_particle(pool, g_smoke_shape_anim, pos);
    }
    p = pool->items;
    for (i = 0; i < pool->count; i++, p++) {
        if (p->active != 0) {
            int idx = 0x20 - p->w34;
            p->f84 = g_smoke_alpha_curve[idx];
            if (idx >= 0x20) {
                effect_debug_error(g_msg_empty);
            } else if (idx < 0) {
                effect_debug_error(g_msg_empty);
            }
        }
    }
    anim_particle_pool_update(pool);
    {
        void *tmp = g_anim_particle_packet_ptr;
        g_anim_particle_packet_ptr = anim_particle_pool_draw(pool, g_smoke_draw_work, tmp, 100.0f);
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
