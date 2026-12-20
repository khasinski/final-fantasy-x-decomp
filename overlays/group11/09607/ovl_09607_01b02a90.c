#include "model_particle_scene.h"
#include "animated_particle_slot.h"
#include "vu0.h"

#include "ovl_resident.h"
extern u8 D_01B0BB70[];
extern ParticleScene9607 *D_01B0BC98;

float func_01B04E20(int a0);
void func_01B04E70(int a0, int a1, int a2, float *a3);
void func_01B07010(P8Task *a0);
ShapeAnimation **func_01B07880(void *a0, int a1);
void func_01B086B8(ShapePlayer *, ShapeAnimation *);
AnimatedParticleSlot *func_01B0B1C8(void);

static inline void copy_vec(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

void func_01B02A90(void)
{
    float mat[16];
    float v40[4];
    float v50[4];
    ParticleScene9607 *w = D_01B0BC98;
    int i;

    v50[0] = 0.0f;
    v50[1] = 0.0f;
    v50[3] = 1.0f;

    for (i = 0; i < 8; i++) {
        AnimatedParticleSlot *p = func_01B0B1C8();
        if (p == 0) {
            break;
        }
        func_01B086B8(&p->animation, *func_01B07880(D_01B0BB70, 5));
        copy_vec(p->pos, w->origin);
        func_002DD128(mat);
        func_002DD318(mat, mat, func_002B3DB0(3.1415927f));
        v50[2] = func_002B3DB0(80.0f);
        func_002DCE08(v40, mat, v50);
        p->pos[0] += v40[0];
        p->pos[1] += func_002B3DB0(40.0f);
        p->pos[2] += v40[2];
        p->velocity[0] = v40[0] * (func_002B3DF8(0.01f) + 0.03f);
        p->velocity[1] = -func_002B3DF8(5.0f);
        p->velocity[2] = v40[2] * (func_002B3DF8(0.01f) + 0.03f);
        p->angle = func_002B3DB0(3.1415927f);
        p->acceleration[0] = p->velocity[0] * -0.01f;
        p->acceleration[1] = 0.1f;
        p->acceleration[2] = p->velocity[2] * -0.01f;
        p->accelerationScale = 1.0f;
        p->baseScale = (func_002B3DB0(0.2f) + 1.0f) * 0.15f;
        p->scaleFactor = 0.5f;
        p->scaleDuration = 0x40;
        p->scaleFrame = 0;
        p->life = 0x40;
        p->colorDuration = 0x40;
        p->endColor.rgba[3] = 0;
        p->delay = 0;
    }
}

void func_01B02CE0(P8Task *a0)
{
    float v[4][4];
    float (*vp)[4];
    float y;
    int i;

    if (a0->arg.half[0] > 0) {
        a0->arg.half[0]--;
        return;
    }
    a0->arg.half[1]--;
    if (a0->arg.half[1] <= 0) {
        func_01B07010(a0);
        return;
    }

    func_01B04E70(-1, 0x11, 0, v[0]);
    func_01B04E70(-1, 0x37, 0, v[1]);
    func_01B04E70(-1, 0x92, 0, v[2]);
    func_01B04E70(-1, 0xA3, 0, v[3]);

    y = func_01B04E20(-1) - 2.0f;
    vp = v;
    for (i = 0; i < 2; vp++, i++) {
        AnimatedParticleSlot *p;
        if ((*vp)[1] < y) {
            continue;
        }
        p = func_01B0B1C8();
        if (p == 0) {
            break;
        }
        func_01B086B8(&p->animation, *func_01B07880(D_01B0BB70, 9));
        copy_vec(p->pos, *vp);
        p->pos[0] += func_002B3DB0(1.0f);
        p->pos[1] = y - 1.0f;
        p->pos[2] += func_002B3DB0(1.0f);
        p->velocity[0] = func_002B3DB0(0.15f);
        p->velocity[1] = func_002B3DB0(0.04f) + -0.08f;
        p->velocity[2] = func_002B3DB0(0.15f);
        p->angle = func_002B3DB0(3.1415927f);
        p->acceleration[0] = 0.0f;
        p->acceleration[1] = 0.0001f;
        p->acceleration[2] = 0.0f;
        p->accelerationScale = 1.0f;
        p->baseScale = (func_002B3DB0(0.2f) + 1.0f) * 0.35f;
        p->life = 0x20;
        p->colorDuration = 0x20;
        p->endColor.rgba[3] = 0;
        p->delay = 0;
    }
}
