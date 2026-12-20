#include "model_particle_scene.h"
#include "vu0.h"

#include "ovl_resident.h"
extern ParticleScene9607 *D_01B0BC98;
extern u8 D_01B0BB70[];
extern u8 D_01B0BC78[];
extern ParticleObjectConfig D_01B00E98;
extern void func_01B049D0(int, float *, int);
extern float func_01B048A8(int);
extern s32 func_01B072F0(void *, ParticleModel *, int, int, int, ParticleModelUpdate, float);
extern void func_01B078B0(void);
extern void *func_01B04780(int);
extern void func_01B05C40(int, void *);
extern void func_01B06710(void *, int);
extern void func_01B057D8(int);

void func_01B04108(void)
{
    float buf[4];
    ParticleModel *obj = D_01B0BC98->targetModels;
    int target;

    for (target = 0; target < D_01B00E98.count; target++) {
        float heading;
        int delay;
        int j;

        func_01B049D0(target, buf, 5);
        heading = func_01B048A8(target);
        delay = func_001ACEA0() % 5;
        for (j = 0; j < 3; j++) {
            float speed = (func_002B3DB0(0.2f) + 1.0f) * 0.2f;
            float *dst;

            func_01B072F0(D_01B0BB70, obj, 9, delay, 0, 0, speed);
            dst = obj->position;
            /* DEBT(ORDER): Keep lq/sq split so ee-gcc keeps loop bound 2 in s6 and base in s7 (merging swaps s6/s7 and reorders li s4,10). */
            MMI_COPY_LQ_A3(dst, buf);
            MMI_COPY_SQ_A3(dst);
            obj->scale[0] = func_002B3DB0(20.0f);
            obj->scale[1] = func_002B3DB0(20.0f);
            obj->scale[2] = func_002B3DB0(10.0f);
            obj->heading = heading;
            if (j == 2) {
                obj->onEvent = func_01B078B0;
                obj->arg.ptr = func_01B04780(target);
            }
            delay += func_001ACEA0() % 10 + 5;
            obj++;
        }
    }
    func_01B05C40(-1, 0);
    func_01B06710(D_01B0BC78, 0);
    func_01B057D8(1);
}
