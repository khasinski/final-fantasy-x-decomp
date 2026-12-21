#include "ffx/model_work.h"
#include "common.h"

#include "ovl_resident.h"
extern void *D_ovl_buf;

extern int fn_ovl_get(int);
struct Chr;

void func_01B018A0(void)
{
    int s0 = fn_ovl_get(-1);

    Ch_TextureSetImageBase(s0, -1, 0x3C00);
    Ch_TextureSetClutBase(s0, -1, 0x2EE0);
    op_mdc_all_make_delhide(D_ovl_buf, (struct Chr *)s0, 1, 0);
    Ch_TextureSetImageBase(s0, -1, -1);
    Ch_TextureSetClutBase(s0, -1, -1);
}
