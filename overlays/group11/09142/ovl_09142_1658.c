#include "ffx/model_work.h"
#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
struct Chr;
extern struct Chr *D_01B00658;
extern void *D_01B00828;
extern void *D_01B00858;
extern u8 D_01B00E90[];

extern void *g_SgPacketPtr;

void death_mdc_delhide_init(void)
{
    op_mdc_size_get(D_01B00658, 2, 1);
    if (D_01B00828 == 0) {
        D_01B00828 = D_01B00858;
        op_mdc_all_make_delhide(D_01B00828, D_01B00658, 2, g_SgPacketPtr);
    }
    func_002EF0D0(D_01B00E90, 0, 0x70);
    D_01B00F04 = D_01B00F00 = 0;
    D_01B00F0C = D_01B00F08 = 0x1CCC8;
}
