#include "vu0.h"
#include "common.h"

typedef struct {
    u8 pad00[0xB90];
    u8 fB90[0xE0];
    u_long128 vC70;
    u_long128 vC80;
    u8 padC90[0x20];
    u_long128 vCB0;
    float fCC0;
    float fCC4;
    float fCC8;
    float fCCC;
} Ovl09644Work_17b0;

extern Ovl09644Work_17b0 *D_01B08A90;

extern void func_01B02B38(int, int);
extern void func_01B03070(int, void *);
extern void effect_target_make_scale_rot_mtx(int, void *, void *);

void ovl_09644_17b0(void)
{
    Ovl09644Work_17b0 *s0 = D_01B08A90;
    void *s1 = s0->fB90;
    u_long128 *pCB0;

    func_01B03070(2, s1);
    pCB0 = &s0->vCB0;
    {
        u_long128 *src = &s0->vC70;
        MMI_COPY_VEC_A3(pCB0, src);
    }
    {
        u_long128 *dst = (u_long128 *)&s0->fCC0;
        u_long128 *src = &s0->vC80;
        MMI_COPY_VEC_A3(dst, src);
    }
    effect_target_make_scale_rot_mtx(2, s1, pCB0);
    s0->fCC4 -= 5.0f;
    func_01B02B38(2, 0);
}
