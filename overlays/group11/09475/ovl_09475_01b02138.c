#include "triangle_selection.h"

extern void *Sg_PacketGetPtr(void);
extern void func_01B018B8(void);

s32 func_01B02138(Hit *out, Matrix transform, float *reference) {
    float low[4];
    float high[4];
    MdcHdr *model;
    Vec *projected;
    s32 ret;

    func_01B018B8();
    model = D_01B0A070;
    projected = Sg_PacketGetPtr();
    ret = func_01B01A10(model, transform, projected, low, high);
    if (ret < 3) {
        return ret;
    }
    ret = func_01B01D80(out, reference, low, high, projected, 10.0f, 1, 1, 1);
    if (ret >= 3) {
        return ret;
    }
    ret = func_01B01D80(out, reference, low, high, projected, 10.0f, 0, 1, 1);
    if (ret >= 3) {
        return ret;
    }
    ret = func_01B01D80(out, reference, low, high, projected, 10.0f, 0, 0, 1);
    if (ret >= 3) {
        return ret;
    }
    ret = func_01B01D80(out, reference, low, high, projected, 1000.0f, 0, 0, 1);
    if (ret >= 3) {
        return ret;
    }
    return func_01B01D80(out, reference, low, high, projected, 1000.0f, 0, 0, 0);
}
