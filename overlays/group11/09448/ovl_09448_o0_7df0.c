/* Shared P6 -O0 helper: light fade update (hash 3684a7, 1000B). */
#include "p6_overlay.h"
#include "model_light_fade.h"

#include "ovl_resident.h"
#include "vu0_overlay.h"
extern void EgoNode_visit(void *);
extern void ego_bg_val_restore(void *);
extern void yiSetFogColor(int *);

void EgoBgVal_visit(register EgoIter *it)
{
    ModelLight *obj;
    int col[4] __attribute__((aligned(16)));
    int zero;

    EgoNode_visit(it);
    if ((it->done & 1) == 0) {
        return;
    }
    obj = (ModelLight *)it->cur;
    if ((obj->flags & 1) != 0) {
        /* DEBT(FAKE): Preserve the handwritten VU interpolation block and its retail instruction scheduling. */
        OVL_APPROACH_2_NR(obj->currentColor, obj->color, &obj->rate, obj->currentAmbient, obj->factors);
    } else {
        obj->progress += obj->rate;
        if (obj->progress >= 1.0f) {
            obj->progress = 1.0f;
            OVL_COPY_VEC_2_NR(obj->currentColor, obj->color, obj->currentAmbient, obj->factors);
        } else {
            OVL_STEP_2(obj->currentColor, obj->colorDelta, &obj->rate, obj->currentAmbient, obj->ambientDelta);
        }
    }
    yiSetColorScale(obj->currentColor);
    col[0] = (int)((float)obj->originalColor[0] * obj->currentColor[0]);
    col[1] = (int)((float)obj->originalColor[1] * obj->currentColor[1]);
    col[2] = (int)((float)obj->originalColor[2] * obj->currentColor[2]);
    col[3] = (int)((float)obj->originalColor[3] * obj->currentColor[3]);
    yiSetBackColor(col);
    OVL_MUL_FTOI0_DST_FIRST(col, obj->currentAmbient, obj->originalAmbient);
    yiSetFogColor(col);
    if ((obj->flags & 2) != 0) {
        if (obj->currentColor[0] < obj->darkThreshold &&
            obj->currentColor[1] < obj->darkThreshold &&
            obj->currentColor[2] < obj->darkThreshold) {
            yiRenderDisable(1);
            obj->flags &= ~2;
        }
    } else {
        if (obj->currentColor[0] >= obj->darkThreshold &&
            obj->currentColor[1] >= obj->darkThreshold &&
            obj->currentColor[2] >= obj->darkThreshold) {
            yiRenderEnable(1);
            obj->flags |= 2;
        }
    }
    if ((obj->flags & 4) != 0) {
        if (obj->progress >= obj->endThreshold) {
            ego_bg_val_restore(obj);
        }
    }
    zero = 0;
}
