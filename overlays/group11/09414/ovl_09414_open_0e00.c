#include "particle_step.h"
#include "particle_runtime.h"
#include "animated_particle.h"

#include "ovl_resident.h"
#include "ovl_globals.h"
#include "externs.h"
typedef struct {
    u8 pad00[0x70];
} PartPool70;

struct Chr;
extern struct Chr *D_01B00454;
extern void *D_01B0045C;
extern HeapCfg *D_01B00474;
extern HeapMgr D_01B00478;
extern Slot80 D_01B004B0;
extern void *D_01B00A60[2];
extern ShapeDrawWork D_01B00A70[2];
extern void *D_01B00AD0[2];
extern PartPool70 D_01B00AE0[2];
extern char D_01B02AC8[];
extern char D_01B02AD8[];
extern char D_01B02AF0[];
extern char D_01B02B08[];


extern int func_01B01EB0(char *, ...);
extern void anim_particle_pool_init(void *, void *, int);
extern void anim_particle_pool_update(void *);
extern AnimatedParticle *anim_particle_pool_alloc(void *, void *);
extern void *anim_particle_pool_draw(void *, void *, void *, float);
extern void anim_particle_pool_set_forces(void *, float, float, int);
struct Chr;
struct Vec4;
extern void Ch_ElemGetPos(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out);

void sahagin_eaten_spawn_blood_particle(void *a0, void *a1, float *a2, int a3)
{
    AnimatedParticle *p;

    p = anim_particle_pool_alloc(a0, a1);
    if (p == 0) {
        func_01B01EB0(D_01B02AC8);
        return;
    }
    p->remaining = 0x10;
    p->life = 0x10;
    p->pos[0] = a2[0];
    p->pos[1] = a2[1];
    p->pos[2] = a2[2];
    p->velocity[0] = (((float)(func_002EFD78() & 0x7FFF) / 32767.0f) - 0.5f) * 2.0f * 0.75f;
    p->velocity[1] = (((float)(func_002EFD78() & 0x7FFF) / 32767.0f) - 0.5f) * 2.0f * 0.75f;
    p->velocity[2] = (((float)(func_002EFD78() & 0x7FFF) / 32767.0f) - 0.5f) * 2.0f * 0.75f;
    p->anim.rotation = TkDegtoRad(((float)(func_002EFD78() & 0x7FFF) / 32767.0f) * 360.0f);
    p->anim.scale = 0.1875f;
    if (a3 == 0) {
        p->anim.r = 0x18;
        p->anim.g = 0x7;
        p->anim.b = 0x6;
        p->anim.alpha = 1.0f;
    } else {
        p->anim.r = 0x3C;
        p->anim.g = 0x6E;
        p->anim.b = 0x5A;
        p->anim.alpha = 1.0f;
    }
}

void sahagin_eaten_blood_init(void)
{
    int i;
    void *tex = 0;

    func_01B01EB0(D_01B02AD8, D_01B00458);
    for (i = 0; i < 2; i++) {
        ShapeDrawWork *sp;
        if (i == 0) {
            tex = op_oef2_a_get(D_01B0045C, 4, 0);
        } else if (i == 1) {
            tex = op_oef2_a_get(D_01B0045C, 4, 1);
        }
        D_01B00A60[i] = tex;
        sp = &D_01B00A70[i];
        func_002EF0D0(sp, 0, 0x30);
        sp->draw.flags = 0x80;
    }
    for (i = 0; i < 2; i++) {
        anim_particle_pool_init(&D_01B00AE0[i], D_01B00AD0[i], 500);
        anim_particle_pool_set_forces(&D_01B00AE0[i], 0.0f, 0.0f, 0);
    }
}

int sahagin_eaten_blood_update(void)
{
    float pos[4];
    int i;

    Ch_ElemGetPos(D_01B00454, 0x3C, 0, (struct Vec4 *)pos);
    if ((((float)(func_002EFD78() & 0x7FFF) / 32767.0f) - 0.5f) * 2.0f > 0.0f) {
        for (i = 0; i < 1; i++) {
            sahagin_eaten_spawn_blood_particle(&D_01B00AE0[0], D_01B00A60[0], pos, 0);
        }
    }
    if (((float)(func_002EFD78() & 0x7FFF) / 32767.0f) < 0.25f) {
        for (i = 0; i < 1; i++) {
            sahagin_eaten_spawn_blood_particle(&D_01B00AE0[1], D_01B00A60[1], pos, 1);
        }
    }
    for (i = 0; i < 2; i++) {
        anim_particle_pool_update(&D_01B00AE0[i]);
        D_01B0046C = anim_particle_pool_draw(&D_01B00AE0[i], &D_01B00A70[i], D_01B0046C, 0.0f);
    }
    return 1;
}

int sahagin_eaten_blood_close(void)
{
    func_01B01EB0(D_01B02AF0, D_01B00458);
    return 1;
}

int sahagin_eaten_smoke_init(void)
{
    func_01B01EB0(D_01B02B08, D_01B00458);
    g_PppCurrentHeapMgr = &D_01B00478;
    _pppStartPart(&D_01B004B0, 0x1000, PARTICLE_PART(D_01B00474->parts, 2), 1);
    D_01B004B0.pose.position.x = 68.4491501f;
    D_01B004B0.pose.position.y = -29.7276402f;
    D_01B004B0.pose.position.z = -169.938049f;
    D_01B004B0.pose.position.w = 0.0f;
    D_01B004B0.pose.angles[0] = 0;
    D_01B004B0.pose.angles[1] = 0x8000;
    D_01B004B0.pose.angles[2] = 0;
    D_01B004B0.pose.angles[3] = 0;
    D_01B004B0.pose.scale[2] = D_01B004B0.pose.scale[1] = D_01B004B0.pose.scale[0] = 0.3125f;
    D_01B004B0.pose.scale[3] = 1.0f;
    return 1;
}

int sahagin_eaten_smoke_update(void)
{
    g_PppCurrentHeapMgr = &D_01B00478;
    MsCopyScreenMatrix(&g_pppScreenMatrix);
    MsCopyCameraMatrix(&g_pppCameraMatrix);
    pppSetMatrix(&D_01B004B0);
    sceVu0MulMatrix(&g_pppWorldViewMatrix, &g_pppCameraMatrix, &g_pppWorldMatrix);
    sceVu0MulMatrix(&g_pppWorldScreenMatrix, &g_pppScreenMatrix, &g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &D_01B00478;
    if (_pppRunPart(&D_01B004B0, PARTICLE_STEP_CALLBACKS) != 0) {
        if (AtelGetEffectFlag(1) != 0) {
            return 0;
        }
        g_PppCurrentHeapMgr = &D_01B00478;
        _pppAllFreePObject(&D_01B004B0);
        g_PppCurrentHeapMgr = &D_01B00478;
        _pppStartPart(&D_01B004B0, 0x1000, PARTICLE_PART(D_01B00474->parts, 2), 1);
    }
    return 1;
}
