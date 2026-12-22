#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
extern u8 D_01B0A7C0[];
extern u8 D_01B0A8D0[];
extern u8 D_01B0A9E0[];

extern void func_01B0CA58(void *);
extern void op_oef2_tex_clut_cue_trans(int);

void func_01B0AFF8(void *arg0, void *arg1) {
    g_pppPacketPtr = D_01B00454;
    func_002DA610(0, 0);
    Sg_SetFocus(0, 0);
    Sg_SetFocus(1, 0);
    func_01B0CA58(D_01B0A9E0);
    if (D_01B00348 == 1.0f) {
        func_002B2730(0);
        op_oef2_tex_clut_cue_multi(D_01B004EC, 0, 1000, 0x2000);
        op_oef2_tex_clut_cue_trans(0x2000);
        op_oef2_tex_clut_ovl_trans(0x2000);
        op_oef2_tex_clut_ovl_clear(0x2000);
        func_01B0CA58(D_01B0A8D0);
        func_01B0CA58(D_01B0A7C0);
        func_01B0CA58(D_01B0AAF0);
    }
}
