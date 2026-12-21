#include "ffx/model_work.h"
#include "common.h"

#include "ovl_resident.h"
extern int D_01B0C0B8;
extern int D_01B0C0BC;

struct Chr;
extern int func_01B04BF0(int);

void func_01B03628(void)
{
    int h = func_01B04BF0(-1);
    Ch_TextureSetImageBase(h, -1, 0x3C00);
    Ch_TextureSetClutBase(h, -1, 0x2EE0);
    op_mdc_all_make_delhide((void *)D_01B0C0B8, (struct Chr *)h, 1, 0);
}

void func_01B03688(void)
{
    int h = func_01B04BF0(1);
    Ch_TextureSetImageBase(h, -1, 0x3C00);
    Ch_TextureSetClutBase(h, -1, 0x2EE0);
    op_mdc_all_make_delhide((void *)D_01B0C0BC, (struct Chr *)h, 1, 0);
}
