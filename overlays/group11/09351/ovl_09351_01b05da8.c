#include "common.h"

#include "ovl_resident.h"
extern void *g_fn_8720(int);
extern void g_fn_46e0(void *);

void func_01B05DA8(void *dst)
{
    float mtx[16];
    float vec[4];
    sceVu0InversMatrix(mtx, g_fn_8720(0));
    g_fn_46e0(vec);
    sceVu0ApplyMatrix(dst, mtx, vec);
}
