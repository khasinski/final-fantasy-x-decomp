#include "common.h"

#include "../../types/Ovl09432Ctx.h"

typedef struct {
    u8 pad00[0x18];
    u32 state18;
    int f1C;
    float f20;
    float f24;
    u8 pad28[0x34];
    float f5C;
    u8 pad60[0x238];
    int f298;
} Ovl09617A;

extern void EgoListItm_unlink(void *);

void triumphant_grasp_scale_task(Ovl09432Ctx *a0) {
    void *tmp0;
    Ovl09617A *s = a0->p04;

    switch (s->state18) {
    case 0:
        s->f24 = 0.0f;
        s->state18++;
        /* fallthrough */
    case 1:
        s->f24 += 0.008f;
        if (s->f24 >= 1.0f) {
            s->state18 = 10000;
        }
        break;
    case 10000:
        if (s->f298 & 4) {
            tmp0 = a0->p00;
            EgoListItm_unlink(&tmp0);
            s->state18 = 20000;
        }
        break;
    }
    s->f5C = (s->f24 + s->f20) * 0.02f * 4.5f;
}
