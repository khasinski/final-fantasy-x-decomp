#include "animated_particle_slot.h"
#include "vu0.h"
#include "ovl_resident.h"

typedef struct {
    u8 pad00[0xC0];
    float rot[3];
    u8 padCC[4];
    float pos[4];
} Ctx2D40_09437_2f78;

typedef struct {
    u8 pad00[0x1C00];
    float vec1C00[4];
    u8 pad1C10[0x40];
    float vec1C50[4];
    u8 pad1C60[0x2C8];
    int w1F24;
} Work2D40_09437_2f78;

extern Work2D40_09437_2f78 *D_01B0A310;
extern u8 D_01B0A228[];

extern void func_01B063E8(void *, void *, float, int, int, int, void *);
extern ShapeAnimation **func_01B06978(void *, int);
extern void func_01B077B0(ShapePlayer *, ShapeAnimation *);
extern AnimatedParticleSlot *func_01B09F20(void);
extern Ctx2D40_09437_2f78 *func_01B0A470(void);

static inline void copy_vec(float *dst, float *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

void func_01B02F78(void)
{
    Work2D40_09437_2f78 *s0 = D_01B0A310;
    int i;

    if (--s0->w1F24 == 0) {
        Ctx2D40_09437_2f78 *s1 = func_01B0A470();
        if (s1 != 0) {
            float s = (func_002B3DB0(0.2f) + 1.0f) * 0.02f;
            func_01B063E8(D_01B0A228, s1, s, 11, 0, 0, 0);
            copy_vec(s1->pos, s0->vec1C00);
            s1->rot[0] = s0->vec1C50[0];
            s1->rot[1] = s0->vec1C50[1];
            s1->rot[2] = func_002B3DB0(3.1415927410125732f);
        }
        s0->w1F24 = 3;
    }

    for (i = 0; i < 3; i++) {
        AnimatedParticleSlot *p = func_01B09F20();
        if (p == 0) {
            return;
        }
        func_01B077B0(&p->animation, *func_01B06978(D_01B0A228, 7));
        copy_vec(p->pos, s0->vec1C00);
        p->pos[0] += func_002B3DB0(4.0f);
        p->pos[1] += func_002B3DB0(4.0f);
        p->pos[2] += func_002B3DB0(4.0f);
        p->velocity[0] = func_002B3DB0(0.3f);
        p->velocity[1] = func_002B3DB0(0.3f);
        p->velocity[2] = func_002B3DB0(0.3f);
        p->angle = func_002B3DB0(3.1415927410125732f);
        p->acceleration[0] = p->velocity[0] * -(func_002B3DB0(0.01f) + 0.02f);
        p->acceleration[1] = p->velocity[1] * -(func_002B3DB0(0.01f) + 0.02f);
        p->acceleration[2] = p->velocity[2] * -(func_002B3DB0(0.01f) + 0.02f);
        p->accelerationScale = 1.0f;
        p->baseScale = (func_002B3DB0(0.2f) + 1.0f) * 0.05f;
        p->colorDuration = 0;
        p->life = 31;
    }
}
