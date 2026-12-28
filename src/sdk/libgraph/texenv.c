/* libgraph: linked between newlib and libgcc */
#include "common.h"

/* sceGsSetDefTexEnv-style packet: TEXFLUSH, TEX1_1, TEX0_1, CLAMP_1 (A+D pairs) */
int sceGsSetDefTexEnv(unsigned long *p, s16 flush, s16 tbp0, s16 tbw, s16 psm, s16 tw, s16 th, s16 tfx, s16 cbp, s16 cpsm, s16 cld, s16 filter)
{
    if (flush) {
        p[1] = 0x3F;
    } else {
        p[1] = 0x7F;
    }
    p[0] = 0;
    p[5] = 6;
    p[4] = (unsigned long)tbp0 | ((unsigned long)tbw << 14) | ((unsigned long)psm << 20) | ((unsigned long)tw << 26) |
           ((unsigned long)th << 30) | (1UL << 34) | ((unsigned long)tfx << 35) | ((unsigned long)cbp << 37) |
           ((unsigned long)cpsm << 51) | ((unsigned long)cld << 61);
    p[3] = 0x14;
    p[2] = ((unsigned long)(filter & 1) << 5) | ((unsigned long)filter << 6);
    p[7] = 8;
    p[6] = 5;
    SYNC();
    return 4;
}
