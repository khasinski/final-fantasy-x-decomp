#include "shared/ego/node/short_visit.h"

extern void EgoIVec_visit_thunk(void *);
extern void ego_mtx_mul(float (*dst)[4], float (*a)[4], float (*b)[4]);
extern float eff_sin_t[];

#define P6_SIN(a) eff_sin_t[((a) & 0xFFFF) >> 4]
#define P6_COS(a) eff_sin_t[((a) + 0x4000 & 0xFFFF) >> 4]

void ego_ivec_visit(register void *vec, register unsigned char mark)
{
    EgoShortVisit m;
    m.cur = vec;
    m.mark = mark;
    EgoIVec_visit_thunk(&m);
}

#include "shared/ego/math/rotation_xyz.inc.c"
