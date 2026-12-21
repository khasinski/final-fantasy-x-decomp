#include "ffx/model_work.h"
#include "common.h"
#include "ovl_resident.h"
#include "externs.h"

extern int D_01B006A8;
extern int D_01B007B8;
extern int D_01B007EC;

extern void *D_00303550;

struct Chr;

void func_01B00C18(void)
{
    func_002A7120(D_01B006A8, 2, 1);
    if (D_01B007B8 == 0) {
        D_01B007B8 = D_01B007EC;
        op_mdc_all_make_delhide((void *)D_01B007B8, (struct Chr *)D_01B006A8, 2, D_00303550);
    }
    D_01B00BDC = D_01B00BD8 = 0;
    D_01B00BE4 = D_01B00BE0 = 0x1CCC8;
}
