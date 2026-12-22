#include "scene.h"

extern float Ch_GetScaleX(struct Chr *);
extern float Ch_GetScaleY(struct Chr *);
extern float Ch_GetScaleZ(struct Chr *);

void func_01B00EA8(int a0, float *out)
{
    struct Chr *chr = func_01B00C08(a0);
    out[0] = Ch_GetScaleX(chr) * 0.01f;
    out[1] = Ch_GetScaleY(chr) * 0.01f;
    out[2] = Ch_GetScaleZ(chr) * 0.01f;
}
