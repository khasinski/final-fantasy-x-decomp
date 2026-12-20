#include "vu0.h"

#include "../../types/Ctx21B0.h"

extern u8 *D_01B0A310;
extern u8 D_01B0A228[];
extern u8 D_01B066A8[];
extern int D_01B00748[];

extern float func_002B3DB0(float);
extern void func_01B037E8(int, void *, int);
extern int func_01B06108(void *, void *, float, int, int, int, void *);

static inline void copy_vec(float *dst, float *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

#define SHARED_FN func_01B021B0
#define SHARED_S1 func_01B037E8
#define SHARED_S2 func_01B06108
#include "shared/func_01B02380_09437.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
