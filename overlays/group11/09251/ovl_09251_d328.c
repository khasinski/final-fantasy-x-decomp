#include "p6_overlay.h"

extern void EgoIVec_visit_thunk(void *);
extern void ego_mtx_mul(float (*dst)[4], float (*a)[4], float (*b)[4]);
extern float eff_sin_t[];

#define P6_SIN(a) eff_sin_t[((a) & 0xFFFF) >> 4]
#define P6_COS(a) eff_sin_t[((a) + 0x4000 & 0xFFFF) >> 4]

void ego_ivec_visit(register void *a0, register unsigned char a1)
{
    struct { void *p; unsigned char f4; unsigned char f5; } m;
    m.p = a0;
    m.f5 = a1;
    EgoIVec_visit_thunk(&m);
}

#define SHARED_FN ego_mtx_rot_xyz
#define SHARED_S1 ego_mtx_mul
#include "shared/func_01B088C8_09047.inc.c"
#undef SHARED_FN
#undef SHARED_S1
