/* EE Battle-Effect Overlay: group 0x11, file 09526 (0x01B0B708..0x01B0B9EC, -O0, shared across 21 containers)
 * Load base: 0x01B00000, .text: 0x01B0B708..0x01B0B9EC (2 functions)
 */
#include "common.h"

extern float eff_sin_t[];

#define P6_SIN(a) eff_sin_t[((a) & 0xFFFF) >> 4]
#define P6_COS(a) eff_sin_t[((a) + 0x4000 & 0xFFFF) >> 4]

void func_01B08A70(void *m);
void func_01B0CA70(float (*dst)[4], float (*a)[4], float (*b)[4]);

void func_01B0B708(register void *a0, register unsigned char a1)
{
    struct {
        void *p;
        unsigned char f4;
        unsigned char f5;
    } m;

    m.p = a0;
    m.f5 = a1;
    func_01B08A70(&m);
}

#define SHARED_FN func_01B0B768
#define SHARED_S1 func_01B0CA70
#include "shared/func_01B088C8_09047.inc.c"
#undef SHARED_FN
#undef SHARED_S1
