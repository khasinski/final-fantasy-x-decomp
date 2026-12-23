#include "particle_step.h"
#include "particle_runtime.h"
#include "animated_particle.h"

#include "ovl_resident.h"
#include "ovl_globals.h"
#include "externs.h"
extern float D_01B004A0[];
extern void *D_01B004F0[];
extern HeapCfg *D_01B00520;
extern HeapMgr D_01B00528;
extern Slot80 D_01B00560[];
extern void *D_01B008F0;
extern ShapeDrawWork D_01B00900;
extern AnimatedParticlePool D_01B00940;
extern char D_01B01F70[];
extern char D_01B01F80[];
extern char D_01B01F98[];
extern char D_01B01FB0[];


extern int func_01B01380(char *, ...);
extern void anim_particle_pool_init(void *, void *, int);
extern void anim_particle_pool_update(void *);
extern AnimatedParticle *anim_particle_pool_alloc(void *, void *);
extern void *anim_particle_pool_draw(void *, void *, void *, float);
extern void anim_particle_pool_set_forces(void *, int, float, float);

void luca_water_spawn_bubble(void *a0, void *a1, float *a2)
{
    AnimatedParticle *p;

    p = anim_particle_pool_alloc(a0, a1);
    if (p == 0) {
        func_01B01380(D_01B01F70);
        return;
    }
    p->remaining = 0x10;
    p->pos[0] = a2[0] + (((float)(func_002EFD78() & 0x7FFF) / 32767.0f) - 0.5f) * 2.0f * 7.0f;
    p->pos[1] = a2[1] + (((float)(func_002EFD78() & 0x7FFF) / 32767.0f) - 0.5f) * 2.0f * 7.0f;
    p->pos[2] = a2[2] + (((float)(func_002EFD78() & 0x7FFF) / 32767.0f) - 0.5f) * 2.0f * 7.0f;
    p->anim.rotation = TkDegtoRad(((float)(func_002EFD78() & 0x7FFF) / 32767.0f) * 360.0f);
    p->anim.scale = ((float)(func_002EFD78() & 0x7FFF) / 32767.0f) * 0.0625f;
}

int luca_water_saha_bubble_init(void)
{
    func_01B01380(D_01B01F80);
    D_01B008F0 = op_oef2_a_get(D_01B00508, 4, 0);
    func_002EF0D0(&D_01B00900, 0, 0x30);
    D_01B00900.draw.color.word = 0x80808080;
    D_01B00900.draw.flags = 0x80;
    anim_particle_pool_init(&D_01B00940, D_01B00930, 1000);
    anim_particle_pool_set_forces(&D_01B00940, 0, 0.0f, 0.0f);
    return 1;
}

int luca_water_saha_bubble_update(void)
{
    float m[4][4];
    int i;
    int j;
    AnimatedParticle *item;

    for (i = 0; i < 5; i++) {
        Ch_GetRootGlobalMatrix(D_01B004F0[i], m);
        for (j = 0; j < 10; j++) {
            luca_water_spawn_bubble(&D_01B00940, D_01B008F0, m[3]);
        }
    }
    item = D_01B00940.items;
    for (i = 0; i < D_01B00940.count; i++, item++) {
        if (item->active != 0) {
            item->anim.alpha = D_01B004A0[0x10 - item->remaining];
        }
    }
    anim_particle_pool_update(&D_01B00940);
    D_01B00518 = anim_particle_pool_draw(&D_01B00940, &D_01B00900, D_01B00518, 0.0f);
    return 1;
}

int luca_water_saha_bubble_close(void)
{
    func_01B01380(D_01B01F98);
    return 1;
}

int luca_water_saha_wake_init(Slot80 *p)
{
    g_PppCurrentHeapMgr = &D_01B00528;
    _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B00520->parts, 1), 1);
    p->pose.position.x = 0.0f;
    p->pose.position.y = 0.0f;
    p->pose.position.z = 0.0f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.0625f;
    p->pose.scale[3] = 1.0f;
    return 1;
}

int luca_water_saha_wake_draw(Slot80 *p, void *m)
{
    pppSetMatrix(p);
    sceVu0MulMatrix(&g_pppWorldMatrix, m, &g_pppWorldMatrix);
    sceVu0MulMatrix(&g_pppWorldViewMatrix, &g_pppCameraMatrix, &g_pppWorldMatrix);
    sceVu0MulMatrix(&g_pppWorldScreenMatrix, &g_pppScreenMatrix, &g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &D_01B00528;
    return _pppRunPart(p, PARTICLE_STEP_CALLBACKS) == 0;
}

int luca_water_saha_wake_update(Slot80 *p)
{
    float m0[4][4];
    float m1[4][4];

    Ch_GetRootGlobalMatrix(D_01B004F0[p - D_01B00560], m0);
    sceVu0UnitMatrix(m1);
    m1[0][0] = m1[1][1] = m1[2][2] = 100.0f;
    sceVu0MulMatrix(m0, m0, m1);
    return luca_water_saha_wake_draw(p, m0);
}

int luca_water_saha_wake_close(Slot80 *p)
{
    func_01B01380(D_01B01FB0, D_01B00504);
    g_PppCurrentHeapMgr = &D_01B00528;
    _pppAllFreePObject(p);
    return 1;
}
