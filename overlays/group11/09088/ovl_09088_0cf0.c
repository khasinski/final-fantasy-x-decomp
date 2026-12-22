#include "scene.h"

#include "ovl_resident.h"
#include "externs.h"
extern void Ch_GetPos(struct Chr *, float *, float *, float *);
extern float Ch_GetJimen(struct Chr *);
extern s8 Ch_GetGravMode(struct Chr *chr);
extern void Ch_SetPos3(struct Chr *, float, float, float);
extern void Ch_SetPos(struct Chr *, float, float);

void func_01B00CF0(int a0, float *out, int mode)
{
    float tmp[4];
    struct Chr *chr = func_01B00C08(a0);

    Ch_GetPos(chr, &out[0], &out[1], &out[2]);
    switch (mode) {
    case 0:
        break;
    case 1:
        func_00108910(chr, 6, tmp);
        out[1] = tmp[1];
        break;
    case 2:
        {
            float h = Ch_GetFixHeight(chr);
            func_00108910(chr, 6, tmp);
            out[1] = tmp[1] - h * 0.5f;
        }
        break;
    case 3:
        out[1] = Ch_GetJimen(chr);
        break;
    }
    out[3] = 1.0f;
}

void func_01B00DD8(int a0, float *v)
{
    if (D_01B0062C == 0) {
        MsSetChrPos(func_01B00BE0(a0), v);
    } else {
        struct Chr *chr = func_01B00C08(a0);
        if (Ch_GetGravMode(chr) == 0) {
            Ch_SetPos3(chr, v[0], v[1], v[2]);
        } else {
            Ch_SetPos(chr, v[0], v[2]);
        }
    }
}
