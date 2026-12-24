/* EE Battle-Effect Overlay: group 0x11, file 09526 (0x01B0B708..0x01B0B9EC, -O0, shared across 21 containers)
 * Load base: 0x01B00000, .text: 0x01B0B708..0x01B0B9EC (2 functions)
 */
#include "common.h"

extern float eff_sin_t[];

#define P6_SIN(a) eff_sin_t[((a) & 0xFFFF) >> 4]
#define P6_COS(a) eff_sin_t[((a) + 0x4000 & 0xFFFF) >> 4]

void EgoIVec_visit_thunk(void *m);
void ego_mtx_mul(float (*dst)[4], float (*a)[4], float (*b)[4]);

/* Built without optimization: `register` keeps the parameters out of the stack, so it stands in the original. */
void ego_ivec_visit(register void *node, register unsigned char mark)
{
    struct {
        void *node;
        unsigned char done;
        unsigned char mark;
    } m;

    m.node = node;
    m.mark = mark;
    EgoIVec_visit_thunk(&m);
}

#define SHARED_FN ego_mtx_rot_xyz
#define SHARED_S1 ego_mtx_mul
#include "shared/func_01B088C8_09047.inc.c"
#undef SHARED_FN
#undef SHARED_S1
