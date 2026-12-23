#include "vu0.h"
#include "common.h"
#include "externs.h"


extern void particle_mgr_free(void *, void *);
extern void particle_mgr_start(void *, void *, int, int, int, int, float);

void zanmato_slash_wave_start(void)
{
    u8 *s1 = D_01B102F0;

    particle_mgr_free(D_01B101A8, s1 + 0x980);
    particle_mgr_start(D_01B101A8, s1, 0, 0, 0, 0, 0.009f);
    {
        float f = *(float *)(s1 + 0x1B08);
        u_long128 *dst = (u_long128 *)(s1 + 0xD0);
        u_long128 *src = (u_long128 *)(s1 + 0xCA0);
        *(float *)(s1 + 0xC4) = f;
        MMI_COPY_VEC_A3(dst, src);
    }
    *(float *)(s1 + 0xE0) = 2.0f;
    *(float *)(s1 + 0xE8) = -11.5f;
    *(float *)(s1 + 0xD4) -= 0.5f;
}
