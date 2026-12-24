/* 09414: a sahagin is eaten. Clouds of blood from the first monster and the smoke. */
#include "particle_step.h"
#include "particle_runtime.h"
#include "animated_particle.h"

#include "ovl_resident.h"
#include "ovl_globals.h"
#include "externs.h"
extern struct Chr *g_monster1_chr;
extern struct Oef2Hdr *g_effect_oef2;
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern Slot80 g_smoke_part;
extern ShapeAnimation *g_blood_shape_anims[2];   /* 0: dark red, 1: green */
extern ShapeDrawWork g_blood_draw_works[2];
extern AnimatedParticle *g_blood_particles[2];
extern AnimatedParticlePool g_blood_pools[2];
extern char g_msg_particle_overflow[];
extern char g_msg_blood_init[];
extern char g_msg_blood_close[];
extern char g_msg_smoke_init[];

extern int effect_debug_log(char *, ...);
extern void anim_particle_pool_init(AnimatedParticlePool *, AnimatedParticle *, int);
extern void anim_particle_pool_update(AnimatedParticlePool *);
extern AnimatedParticle *anim_particle_pool_alloc(AnimatedParticlePool *, ShapeAnimation *);
extern void *anim_particle_pool_draw(AnimatedParticlePool *, ShapeDrawParams *, void *, float);
extern void anim_particle_pool_set_forces(AnimatedParticlePool *, float gravity, float drag, float *matrix);

/* A random number from 0 to 1, and one from -1 to 1. */
static __inline__ float random_unit(void)
{
    return (float)(rand() & 0x7FFF) / 32767.0f;
}

static __inline__ float random_signed(void)
{
    return (random_unit() - 0.5f) * 2.0f;
}

/* One drop with a random direction, speed and rotation. */
void sahagin_eaten_spawn_blood_particle(AnimatedParticlePool *pool, ShapeAnimation *shape_anim, struct Vec4 *center, int variant)
{
    AnimatedParticle *p;

    p = anim_particle_pool_alloc(pool, shape_anim);
    if (p == 0) {
        effect_debug_log(g_msg_particle_overflow);
        return;
    }
    p->remaining = 16;
    p->life = 16;
    p->pos[0] = center->x;
    p->pos[1] = center->y;
    p->pos[2] = center->z;
    p->velocity[0] = random_signed() * 0.75f;
    p->velocity[1] = random_signed() * 0.75f;
    p->velocity[2] = random_signed() * 0.75f;
    p->anim.rotation = TkDegtoRad(random_unit() * 360.0f);
    p->anim.scale = 0.1875f;
    if (variant == 0) {
        p->anim.r = 24;
        p->anim.g = 7;
        p->anim.b = 6;
        p->anim.alpha = 1.0f;
    } else {
        p->anim.r = 60;
        p->anim.g = 110;
        p->anim.b = 90;
        p->anim.alpha = 1.0f;
    }
}

void sahagin_eaten_blood_init(void)
{
    int i;
    ShapeAnimation *anim = 0;

    effect_debug_log(g_msg_blood_init, g_effect_frame);
    for (i = 0; i < 2; i++) {
        ShapeDrawWork *work;
        if (i == 0) {
            anim = op_oef2_a_get(g_effect_oef2, 4, 0);
        } else if (i == 1) {
            anim = op_oef2_a_get(g_effect_oef2, 4, 1);
        }
        g_blood_shape_anims[i] = anim;
        work = &g_blood_draw_works[i];
        memset(work, 0, sizeof(*work));
        work->draw.flags = 0x80;
    }
    for (i = 0; i < 2; i++) {
        anim_particle_pool_init(&g_blood_pools[i], g_blood_particles[i], 500);
        anim_particle_pool_set_forces(&g_blood_pools[i], 0.0f, 0.0f, 0);
    }
}

int sahagin_eaten_blood_update(void)
{
    struct Vec4 pos;
    int i;

    Ch_ElemGetPos(g_monster1_chr, 60, 0, &pos);
    if (random_signed() > 0.0f) {
        for (i = 0; i < 1; i++) {
            sahagin_eaten_spawn_blood_particle(&g_blood_pools[0], g_blood_shape_anims[0], &pos, 0);
        }
    }
    if (random_unit() < 0.25f) {
        for (i = 0; i < 1; i++) {
            sahagin_eaten_spawn_blood_particle(&g_blood_pools[1], g_blood_shape_anims[1], &pos, 1);
        }
    }
    for (i = 0; i < 2; i++) {
        anim_particle_pool_update(&g_blood_pools[i]);
        g_shape_packet_ptr = anim_particle_pool_draw(&g_blood_pools[i], &g_blood_draw_works[i].draw, g_shape_packet_ptr, 0.0f);
    }
    return 1;
}

int sahagin_eaten_blood_close(void)
{
    effect_debug_log(g_msg_blood_close, g_effect_frame);
    return 1;
}

int sahagin_eaten_smoke_init(void)
{
    effect_debug_log(g_msg_smoke_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(&g_smoke_part, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 2), 1);
    g_smoke_part.pose.position.x = 68.44915f;
    g_smoke_part.pose.position.y = -29.72764f;
    g_smoke_part.pose.position.z = -169.93805f;
    g_smoke_part.pose.position.w = 0.0f;
    g_smoke_part.pose.angles[0] = 0;
    g_smoke_part.pose.angles[1] = 0x8000;
    g_smoke_part.pose.angles[2] = 0;
    g_smoke_part.pose.angles[3] = 0;
    g_smoke_part.pose.scale[2] = g_smoke_part.pose.scale[1] = g_smoke_part.pose.scale[0] = 0.3125f;
    g_smoke_part.pose.scale[3] = 1.0f;
    return 1;
}

int sahagin_eaten_smoke_update(void)
{
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    MsCopyScreenMatrix(&g_pppScreenMatrix);
    MsCopyCameraMatrix(&g_pppCameraMatrix);
    pppSetMatrix(&g_smoke_part);
    sceVu0MulMatrix(&g_pppWorldViewMatrix, &g_pppCameraMatrix, &g_pppWorldMatrix);
    sceVu0MulMatrix(&g_pppWorldScreenMatrix, &g_pppScreenMatrix, &g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    if (_pppRunPart(&g_smoke_part, PARTICLE_STEP_CALLBACKS) != 0) {
        if (AtelGetEffectFlag(1) != 0) {
            return 0;
        }
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppAllFreePObject(&g_smoke_part);
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppStartPart(&g_smoke_part, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 2), 1);
    }
    return 1;
}
