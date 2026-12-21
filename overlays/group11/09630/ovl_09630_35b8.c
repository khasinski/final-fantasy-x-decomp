#include "ffx/model_work.h"
#include "three_pass_mesh_state.h"

#include "ovl_resident.h"
extern int D_01B0BF40;
extern P8PppMgr D_01B0BF48;
extern int D_01B0BF8C;
extern MeshEffect09630 *D_01B0C0B0;
extern int D_01B0C0B8;
extern int D_01B0C0BC;

struct Chr;
extern int func_01B04BF0(int);
extern int func_01B077A8(void *, int);

void func_01B035B8(void)
{
    MeshEffect09630 *w = D_01B0C0B0;
    if (func_01B077A8(&D_01B0BF48, D_01B0BF8C) == 1 && w->finished == 1) {
        MsEffectTerminate(D_01B0BF40);
    }
}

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
