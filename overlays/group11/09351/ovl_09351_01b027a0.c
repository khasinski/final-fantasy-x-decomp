#include "model_particle_scene.h"
#include "animated_particle_slot.h"
#include "ovl_resident.h"

#define COPY_VEC(dst, src) __asm__ volatile("lq $7, 0(%1)\n\tsq $7, 0(%0)" : : "r"(dst), "r"(src) : "$7", "memory")

extern ParticleScene9351 *D_01B0E828;
extern u8 D_01B0D6B8[];
extern void D_01B02788(ParticleModel *);

extern void func_01B08B18(void *a0, void *a1, s32 a2, s32 a3, s32 a4, s32 a5, float f0);
extern float func_01B09638(float a0, float a1, float a2, float a3, float a4);
extern void func_01B08F88(void *a0, void *a1);
extern AnimatedParticleSlot *func_01B0CD08(void);
extern ShapeAnimation **func_01B090A8(void *a0, s32 a1);
extern void func_01B09EE0(ShapePlayer *, ShapeAnimation *);
extern void func_01B08838(P8Task *a0);

void func_01B027A0(void)
{
    ParticleScene9351 *g = D_01B0E828;
    ParticleModel *it = &g->items[8];

    func_01B08B18(D_01B0D6B8, it, 11, 0, 0, 0, 0.05f);
    it->arg.value = 0x11;
    it->update = D_01B02788;

    it = &g->items[9];
    func_01B08B18(D_01B0D6B8, it, 11, 0, 0, 0, 0.05f);
    BindSecondBeamModel(it, D_01B02788);
}

void func_01B02860(P8Task *a0)
{
    float v00[4];
    BeamPath *beam = D_01B0E828->beams;
    s32 done = 0;
    s32 i;

    for (i = 0; i < 2; i++, beam++) {
        s32 j;
        beam->progress += beam->step;
        if (beam->progress > 1.0f) {
            beam->progress = 1.0f;
        }
        v00[0] = func_01B09638(beam->control[0][0], beam->control[1][0], beam->control[2][0], beam->control[3][0], beam->progress);
        v00[1] = func_01B09638(beam->control[0][1], beam->control[1][1], beam->control[2][1], beam->control[3][1], beam->progress);
        v00[2] = func_01B09638(beam->control[0][2], beam->control[1][2], beam->control[2][2], beam->control[3][2], beam->progress);
        v00[3] = 1.0f;
        COPY_VEC(beam->model.position, v00);
        if (beam->remaining == 0) {
            func_01B08F88(D_01B0D6B8, beam);
            done = 1;
        } else {
            beam->remaining--;
        }

        for (j = 0; j < 4; j++) {
            AnimatedParticleSlot *p = func_01B0CD08();
            if (p == 0) {
                break;
            }
            func_01B09EE0(&p->animation, *func_01B090A8(D_01B0D6B8, 0));
            COPY_VEC(p->pos, v00);
            p->pos[0] += func_002B3DB0(8.0f);
            p->pos[1] += func_002B3DB0(8.0f);
            p->pos[2] += func_002B3DB0(8.0f);
            p->velocity[0] = func_002B3DB0(1.0f);
            p->velocity[1] = func_002B3DB0(1.0f);
            p->velocity[2] = func_002B3DB0(1.0f);
            p->angle = func_002B3DB0(3.1415927f);
            p->acceleration[0] = 0.0f;
            p->acceleration[1] = -0.1f;
            p->acceleration[2] = 0.0f;
            p->accelerationScale = 1.0f;
            p->baseScale = (func_002B3DB0(0.2f) + 1.0f) * 0.08f;
            p->scaleFactor = 0.0f;
            p->scaleDuration = 0x10;
            p->scaleFrame = 0;
            p->life = 0x10;
            p->colorDuration = 0;
            p->delay = 0;
        }
    }

    if (done == 1) {
        func_01B08838(a0);
    }
}
