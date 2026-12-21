#include "ffx/model_work.h"
#include "common.h"

#include "ovl_resident.h"
extern void *D_01B10300;

extern int func_01B08BB8(int);
struct Chr;
extern void func_01B09E60(int, int);

void func_01B060C8(void)
{
    int h = func_01B08BB8(0);
    Ch_TextureSetImageBase(h, -1, 0x3C00);
    Ch_TextureSetClutBase(h, -1, 0x2EE0);
    op_mdc_all_make_delhide(D_01B10300, (struct Chr *)h, 1, 0);
    Ch_TextureSetImageBase(h, -1, -1);
    Ch_TextureSetClutBase(h, -1, -1);
    func_01B09E60(0, 1);
}
