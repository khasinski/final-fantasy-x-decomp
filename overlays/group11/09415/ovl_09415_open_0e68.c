#include "particle_runtime.h"
#include "animated_particle.h"

#include "ovl_resident.h"
#include "externs.h"
extern float D_01B004F0[];
extern HeapCfg *D_01B005B0;
extern HeapMgr D_01B005B8;
extern Slot80 D_01B00770[];
extern void *D_01B00C00;
extern u8 D_01B00C10;
extern AnimatedParticlePool D_01B00C50;
extern char D_01B028C8[];
extern char D_01B028E0[];
extern char D_01B028F8[];

extern int func_01B01CA8(char *, ...);
extern void anim_particle_pool_init(void *, void *, int);
extern void anim_particle_pool_update(void *);
extern AnimatedParticle *anim_particle_pool_alloc(void *, void *);
extern void *anim_particle_pool_draw(void *, void *, void *, float);
extern void anim_particle_pool_set_forces(void *, int, float, float);
struct Chr;
struct Vec4;
extern void Ch_ElemGetPos(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out);

void sahagin_dive_spawn_bubble(void *a0, void *a1, float *a2)
{
    AnimatedParticle *p;

    p = anim_particle_pool_alloc(a0, a1);
    if (p == 0) {
        func_01B01CA8(D_01B028C8);
        return;
    }
    p->remaining = 0x20;
    p->pos[0] = a2[0] + (((float)(func_002EFD78() & 0x7FFF) / 32767.0f) - 0.5f) * 2.0f * 7.0f;
    p->pos[1] = a2[1] + (((float)(func_002EFD78() & 0x7FFF) / 32767.0f) - 0.5f) * 2.0f * 7.0f;
    p->pos[2] = a2[2] + (((float)(func_002EFD78() & 0x7FFF) / 32767.0f) - 0.5f) * 2.0f * 7.0f;
    p->velocity[0] = (((float)(func_002EFD78() & 0x7FFF) / 32767.0f) - 0.5f) * 2.0f * 0.5f;
    p->velocity[1] = (((float)(func_002EFD78() & 0x7FFF) / 32767.0f) - 0.5f) * 2.0f * 0.5f;
    p->velocity[2] = (((float)(func_002EFD78() & 0x7FFF) / 32767.0f) - 0.5f) * 2.0f * 0.5f;
    p->anim.rotation = TkDegtoRad(((float)(func_002EFD78() & 0x7FFF) / 32767.0f) * 360.0f);
    p->anim.scale = ((float)(func_002EFD78() & 0x7FFF) / 32767.0f) * 0.015;
}

int sahagin_dive_emit_bubbles(int idx)
{
    float pos[4];
    int i;

    Ch_ElemGetPos(D_01B00588[idx], 0x39, 0, (struct Vec4 *)pos);
    for (i = 0; i < 5; i++) {
        sahagin_dive_spawn_bubble(&D_01B00C50, D_01B00C00, pos);
    }
    return 1;
}

int sahagin_dive_bubble_draw_init(void)
{
    func_01B01CA8(D_01B028E0, D_01B00594);
    D_01B00C00 = op_oef2_a_get(D_01B00598, 4, 0);
    anim_particle_pool_init(&D_01B00C50, D_01B00C40, 1000);
    anim_particle_pool_set_forces(&D_01B00C50, 0, 0.0250000004f, 0.0f);
    return 1;
}

int sahagin_dive_bubble_draw_update(void)
{
    int i;
    AnimatedParticle *item = D_01B00C50.items;
    void *tmp;

    for (i = 0; i < D_01B00C50.count; i++, item++) {
        if (item->active != 0) {
            item->anim.alpha = D_01B004F0[0x20 - item->remaining] * 0.5f;
        }
    }
    anim_particle_pool_update(&D_01B00C50);
    tmp = D_01B005A8;
    D_01B005A8 = anim_particle_pool_draw(&D_01B00C50, &D_01B00C10, tmp, 0.0f);
    return 1;
}

int sahagin_dive_splash_init(Slot80 *p)
{
    int idx = p - D_01B00770;

    func_01B01CA8(D_01B028F8, D_01B00594);
    g_PppCurrentHeapMgr = &D_01B005B8;
    _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B005B0->parts, 0), 1);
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
