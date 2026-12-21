#include "ffx/model_work.h"
#include "common.h"

#include "ovl_resident.h"
extern void *D_01B07ED4;

extern int func_01B020D8(int);
struct Chr;
extern u16 func_00117580(struct Chr *chr);
extern u8 *func_00117BF8(int, int);
extern void *func_001175D8(struct Chr *chr, int i, s32 *out);
extern void func_01B03380(int, int);

void func_01B01778(void)
{
    int sz;
    int s0;
    int s2 = func_01B020D8(-1);
    int s3 = func_00117580((struct Chr *)s2);

    for (s0 = 0; s0 < s3; s0++) {
        u8 *s1 = func_00117BF8(s2, s0);
        u8 *t0 = func_001175D8((struct Chr *)s2, s0, &sz);
        int a2;

        for (a2 = 0; a2 < sz; a2 += 16) {
            *(u_long128 *)(t0 + a2) = *(u_long128 *)(s1 + a2);
        }
    }

    func_001178E0(s2);
    func_01B03380(-1, 0);
}

void func_01B01858(void)
{
    int s0 = func_01B020D8(-1);

    Ch_TextureSetImageBase(s0, -1, 0x3C00);
    Ch_TextureSetClutBase(s0, -1, 0x2EE0);
    op_mdc_all_make_delhide(D_01B07ED4, (struct Chr *)s0, 1, 0);
    Ch_TextureSetImageBase(s0, -1, -1);
    Ch_TextureSetClutBase(s0, -1, -1);
    func_01B03380(-1, 1);
}
