/* Shared P6 -O0 helper: light fade update (hash 3684a7, 1000B). */
#include "p6_overlay.h"
#include "model_light_fade.h"

extern void func_01B08398(void *);
extern void func_01B084B8(void *);
extern void func_00173650(int *);
extern void func_00173720(float *);
extern void func_00173A38(int *);
extern void func_00173A70(int);
extern void func_00173A90(int);

void func_01B07DF0(register P6Iter *it)
{
    ModelLight *obj;
    int col[4] __attribute__((aligned(16)));
    int zero;

    func_01B08398(it);
    if ((it->done & 1) == 0) {
        return;
    }
    obj = (ModelLight *)it->cur;
    if ((obj->flags & 1) != 0) {
        /* DEBT(FAKE): Preserve the handwritten VU interpolation block and its retail instruction scheduling. */
        __asm__ volatile (
            ".set noreorder\n\t"
            "lqc2 $vf31, 0x0(%0)\n\t"
            "lqc2 $vf30, 0x0(%1)\n\t"
            "lqc2 $vf29, 0x0(%2)\n\t"
            "vsub.xyzw $vf30, $vf30, $vf31\n\t"
            "vmulx.xyzw $vf30, $vf30, $vf29\n\t"
            "vadd.xyzw $vf31, $vf31, $vf30\n\t"
            "sqc2 $vf31, 0x0(%0)\n\t"
            "lqc2 $vf31, 0x0(%3)\n\t"
            "lqc2 $vf30, 0x0(%4)\n\t"
            "vsub.xyzw $vf30, $vf30, $vf31\n\t"
            "vmulx.xyzw $vf30, $vf30, $vf29\n\t"
            "vadd.xyzw $vf31, $vf31, $vf30\n\t"
            "sqc2 $vf31, 0x0(%3)\n\t"
            "vsuby.w $vf31, $vf0, $vf29\n\t"
            "vmulw.x $vf31, $vf29, $vf31\n\t"
            "vaddx.y $vf29, $vf29, $vf31\n\t"
            "sqc2 $vf29, 0x0(%2)\n\t"
            ".set reorder\n\t"
            :
            : "r"(obj->currentColor), "r"(obj->color), "r"(&obj->rate),
              "r"(obj->currentAmbient), "r"(obj->factors)
            : "memory"
        );
    } else {
        obj->progress += obj->rate;
        if (obj->progress >= 1.0f) {
            obj->progress = 1.0f;
            /* DEBT(FAKE): Preserve the handwritten VU copy that installs both target vectors when the fade completes. */
            __asm__ volatile (
                ".set noreorder\n\t"
                "lqc2 $vf31, 0x0(%1)\n\t"
                "lqc2 $vf30, 0x0(%3)\n\t"
                "sqc2 $vf31, 0x0(%0)\n\t"
                "sqc2 $vf30, 0x0(%2)\n\t"
                ".set reorder\n\t"
                :
                : "r"(obj->currentColor), "r"(obj->color),
                  "r"(obj->currentAmbient), "r"(obj->factors)
                : "memory"
            );
        } else {
            __asm__ volatile (
                "lqc2 $vf31, 0x0(%0)\n\t"
                "lqc2 $vf30, 0x0(%1)\n\t"
                "lqc2 $vf29, 0x0(%2)\n\t"
                "vmulx.xyzw $vf30, $vf30, $vf29\n\t"
                "vadd.xyzw $vf31, $vf31, $vf30\n\t"
                "sqc2 $vf31, 0x0(%0)\n\t"
                "lqc2 $vf31, 0x0(%3)\n\t"
                "lqc2 $vf30, 0x0(%4)\n\t"
                "vmulx.xyzw $vf30, $vf30, $vf29\n\t"
                "vadd.xyzw $vf31, $vf31, $vf30\n\t"
                "sqc2 $vf31, 0x0(%3)\n\t"
                :
                : "r"(obj->currentColor), "r"(obj->colorDelta), "r"(&obj->rate),
                  "r"(obj->currentAmbient), "r"(obj->ambientDelta)
                : "memory"
            );
        }
    }
    func_00173720(obj->currentColor);
    col[0] = (int)((float)obj->originalColor[0] * obj->currentColor[0]);
    col[1] = (int)((float)obj->originalColor[1] * obj->currentColor[1]);
    col[2] = (int)((float)obj->originalColor[2] * obj->currentColor[2]);
    col[3] = (int)((float)obj->originalColor[3] * obj->currentColor[3]);
    func_00173650(col);
    __asm__ volatile (
        "lqc2 $vf31, 0x0(%1)\n\t"
        "lqc2 $vf30, 0x0(%2)\n\t"
        "vmul.xyzw $vf31, $vf31, $vf30\n\t"
        "vftoi0.xyzw $vf31, $vf31\n\t"
        "sqc2 $vf31, 0x0(%0)\n\t"
        :
        : "r"(col), "r"(obj->currentAmbient), "r"(obj->originalAmbient)
        : "memory"
    );
    func_00173A38(col);
    if ((obj->flags & 2) != 0) {
        if (obj->currentColor[0] < obj->darkThreshold &&
            obj->currentColor[1] < obj->darkThreshold &&
            obj->currentColor[2] < obj->darkThreshold) {
            func_00173A90(1);
            obj->flags &= ~2;
        }
    } else {
        if (obj->currentColor[0] >= obj->darkThreshold &&
            obj->currentColor[1] >= obj->darkThreshold &&
            obj->currentColor[2] >= obj->darkThreshold) {
            func_00173A70(1);
            obj->flags |= 2;
        }
    }
    if ((obj->flags & 4) != 0) {
        if (obj->progress >= obj->endThreshold) {
            func_01B084B8(obj);
        }
    }
    zero = 0;
}
