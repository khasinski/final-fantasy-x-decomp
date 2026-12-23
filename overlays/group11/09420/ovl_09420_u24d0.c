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

extern float D_01B007D0[];
extern HeapCfg *D_01B00878;
extern HeapMgr D_01B00880;
extern u8 D_01B01130[];
extern u8 *D_01B01164;
extern void *D_01B01168;
extern void *D_01B0116C;
extern PPool_09420 D_01B01170;
extern PPool_09420 D_01B011E0;
extern struct Chr *D_01B01250;
extern int D_01B01260;
extern int D_01B01590;

extern char D_01B04580[];
extern char D_01B04590[];
extern char D_01B045A0[];
extern char D_01B045B0[];
extern char D_01B045C0[];
extern char D_01B045C8[];

int func_01B03858(char *, ...);
void func_01B03888(char *, ...);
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
        func_01B03858(D_01B04580);
        return 0;
    }
    p->w34 = 0x20;
    p->pos[0] = a2[0] + ((float)(func_002EFD78() & 0x7FFF) / 32767.0f - 0.5f) * 2.0f * 5.0f;
    p->pos[1] = a2[1] + ((float)(func_002EFD78() & 0x7FFF) / 32767.0f - 0.5f) * 2.0f * 5.0f;
    p->pos[2] = a2[2] + ((float)(func_002EFD78() & 0x7FFF) / 32767.0f - 0.5f) * 2.0f * 5.0f;
    p->vel[0] = ((float)(func_002EFD78() & 0x7FFF) / 32767.0f - 0.5f) * 2.0f * 0.3f;
    p->vel[1] = ((float)(func_002EFD78() & 0x7FFF) / 32767.0f - 0.5f) * 2.0f * 0.3f;
    p->vel[2] = ((float)(func_002EFD78() & 0x7FFF) / 32767.0f - 0.5f) * 2.0f * 0.3f;
    p->f70 = ((float)(func_002EFD78() & 0x7FFF) / 32767.0f) * 0.5f + 1.0f;
    p->c78 = 0x12;
    p->c7c = 0x13;
    p->c80 = 0x10;
    return p;
}

int geosgano_s3_smoke_init(void)
{
    func_01B03858(D_01B04590);
    D_01B01164 = (u8 *)op_oef2_a_get(D_01B00874, 4, 0);
    anim_particle_pool_init(&D_01B011E0, D_01B0116C, 100);
    anim_particle_pool_set_forces(&D_01B011E0, 0, 0.0f, 0.0f);
    return 1;
}

int geosgano_s3_smoke_update(PPool_09420 *pool)
{
    float pos[4];
    int i;
    SpawnParticle_09420_u24d0 *p;

    Ch_ElemGetPos(D_01B01250, 0x85, 0, (struct Vec4 *)pos);
    if (D_01B01590 < 100) {
        p = geosgano_spawn_smoke_particle(pool, D_01B01164, pos);
        if (p == 0) {
            func_01B03888(D_01B045A0);
        }
        p->f70 *= 0.5f;
        p->pos[0] = pos[0] + ((float)(func_002EFD78() & 0x7FFF) / 32767.0f - 0.5f) * 2.0f * 2.0f;
        p->pos[1] = pos[1] + ((float)(func_002EFD78() & 0x7FFF) / 32767.0f - 0.5f) * 2.0f * 2.0f;
        p->pos[2] = pos[2] + ((float)(func_002EFD78() & 0x7FFF) / 32767.0f - 0.5f) * 2.0f * 2.0f;
        p->c78 = 0x46;
        p->c7c = 0x50;
        p->c80 = 0x5A;
    }
    p = pool->items;
    for (i = 0; i < pool->count; i++, p++) {
        if (p->active != 0) {
            p->f84 = (float)((double)D_01B007D0[0x20 - p->w34] * 0.0390625);
        }
    }
    anim_particle_pool_update(pool);
    {
        void *tmp = D_01B00868;
        D_01B00868 = anim_particle_pool_draw(pool, D_01B01130, tmp, 0.0f);
    }
    return 1;
}

int geosgano_s0_smoke_init(void)
{
    func_01B03858(D_01B045B0);
    D_01B01164 = (u8 *)op_oef2_a_get(D_01B00874, 4, 0);
    anim_particle_pool_init(&D_01B01170, D_01B01168, 100);
    anim_particle_pool_set_forces(&D_01B01170, 0, 0.0f, 0.0f);
    return 1;
}

int geosgano_s0_smoke_update(PPool_09420 *pool)
{
    float pos[4];
    int i;
    SpawnParticle_09420_u24d0 *p;

    Ch_ElemGetPos(D_01B01254, 0xA, 0, (struct Vec4 *)pos);
    if (D_01B01260 < 0x235 && D_01B01260 % 5 == 0) {
        geosgano_spawn_smoke_particle(pool, D_01B01164, pos);
    }
    p = pool->items;
    for (i = 0; i < pool->count; i++, p++) {
        if (p->active != 0) {
            int idx = 0x20 - p->w34;
            p->f84 = D_01B007D0[idx];
            if (idx >= 0x20) {
                func_01B03888(D_01B045C0);
            } else if (idx < 0) {
                func_01B03888(D_01B045C0);
            }
        }
    }
    anim_particle_pool_update(pool);
    {
        void *tmp = D_01B00868;
        D_01B00868 = anim_particle_pool_draw(pool, D_01B01130, tmp, 100.0f);
    }
    return 1;
}

void geosgano_splash_init(Slot80 *p)
{
    func_01B03858(D_01B045C8, D_01B01258);
    g_PppCurrentHeapMgr = &D_01B00880;
    _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B00878->parts, 5), 1);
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
