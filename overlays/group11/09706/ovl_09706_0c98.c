#include "common.h"
#include "ffx/op_timed.h"
#include "ovl_resident.h"
extern int D_01B00400, D_01B003D8, D_01B00648, D_01B00424, D_01B00420, D_01B004E0;
extern void *D_01B00530, *D_01B00408, *D_006A3924, *D_006A3BCC;
extern void D_01B00658(void *arg0, void *arg1);
extern u8 D_01B00430[], D_006A3A70[], D_006A3970[], D_01B00538[];
extern int func_002D28E8(int, int, int);
extern int func_01B015A0(void *);

int func_01B00C98(void) {
    if (D_01B00400 == 0) {
        return 0;
    }
    { void **p530 = &D_01B00530; *p530 = func_002D28E8(0, 0, 0); }
    D_006A3924 = D_01B00430;
    func_001AACA0(D_006A3A70);
    func_001A9EE0(D_006A3970);
    D_006A3BCC = D_01B00408;
    if (func_0014AA50(0) && D_01B003D8 == 0) {
        D_01B00648 = 0;
        D_01B00424 = op_func_before_wot_set(D_01B00658, 0, 0, 0);
        func_002B2C50(1);
        D_01B003D8++;
    }
    if (func_0014AA50(1)) {
        op_func_before_wot_free(D_01B00424);
        func_002B2C50(0);
        func_01B015A0(D_01B00538);
        MsEffectTerminate(D_01B00420);
        return 1;
    }
    D_01B004E0++;
    return 1;
}
