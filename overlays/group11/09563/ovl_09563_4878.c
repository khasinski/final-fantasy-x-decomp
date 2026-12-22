#include "common.h"
#include "ovl_resident.h"
#include "externs.h"

extern u8 D_01B060A0[];
extern u8 D_01BE4940[];
extern u8 D_01CAC030[];

extern void func_01B04460(void *);
extern void func_01B00CB8(void *);
extern void effect_camera_init_prio8(int);
extern void func_01B01D10(int);

int func_01B04878(int a0) {
    u8 *p = D_01B060A0;
    D_01B06060 = a0;
    func_01B04460(p);
    func_01B04460(p + 0x790);
    func_01B04498(p, 0x20EE);
    func_01B00CB8(D_01CAC030);
    D_01B06FC0 = D_01BE4940;
    op_oef2_set2(D_01BE4940);
    effect_camera_init_prio8(0);
    func_01B01D10(0);
    MsEffectCameraEnd(0);
    D_01B07CD4 = 0;
    D_01B06FC4 = D_01B06FC8 = 0;
    D_01B06FCC = D_01B06FD0 = D_01B06FD4 = D_01B06FD8 = D_01B06FDC = D_01B06FE0 = D_01B06FE4 = D_01B06FE8 = -1;
    return 0;
}
