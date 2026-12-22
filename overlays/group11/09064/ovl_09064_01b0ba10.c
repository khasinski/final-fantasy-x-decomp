#include "common.h"
#include "ffx/op_timed.h"

#include "ovl_resident.h"
#include "externs.h"
extern s32 D_01B003FC;
extern s32 D_01B00400;
extern float D_01B00408;
extern s32 D_01B00344;
extern s32 D_01B00460;
extern s32 D_01B00468;
struct Chr;
extern struct Chr *D_01B00470[];
extern struct Chr *D_01B00338[];
extern void D_01B0AFF8(void *arg0, void *arg1);
extern u8 D_01B0A780[];
extern float D_01B0A790[];
extern float D_01B0A7A0;
extern float D_01B0A7A4;
extern float D_01B0E8E0;

extern void func_001CDC58(s32 a0, s32 a1);
extern int func_001CDAF8(s32 a0);
extern void MsGetChrCenterPos(s32 a0, void *a1);
extern float Ch_GetThicknessBtlCam(struct Chr *chr);
extern void func_01B0ACA0(s32 a0);
extern u8 *MsGetTargetLinkList(s32 a0, s32 *a1);
extern double sqrt(double x);

s32 ovl_09064_01b0ba10(void)
{
    float mtx[24];
    s32 cnt;
    s32 i;
    s32 j;
    u8 *p;

    if (Sg_GetCurExecFrames() == 0) {
        return 0;
    }

    if (D_01B003FC == 0) {
        if (op_et_cue_busy_check(0x2000) != 0) {
            return 1;
        }
        D_01B003FC++;
    }

    if (D_01B00400 == 0) {
        D_01B00400 = 1;
        func_001CDC58(D_01B0045C, 1);
    }

    if (D_01B00404 == 0) {
        if (func_001CDAF8(D_01B0045C) > 0) {
            D_01B00404++;
        } else {
            return 1;
        }
    }

    if (D_01B00340 == 0) {
        return 1;
    }

    if (D_01B00344 == 0) {
        D_01B00460 = op_func_before_wot_set(D_01B0AFF8, 0, 0, 0);
        op_wot_triger(1);

        for (i = 0; i < D_01B00468; i++) {
            Ch_DrawSetSituation(D_01B00470[i], 1);
        }

        for (i = 0; i < 2; i++) {
            if (D_01B00338[i] != 0) {
                Ch_DrawSetSituation(D_01B00338[i], 1);
            }
        }

        MsGetChrCenterPos(*D_01B00464, D_01B0A780);
        D_01B0A7A0 = Ch_GetThicknessBtlCam(D_01B00470[0]);
        D_01B0A7A4 = Ch_GetFixHeight(D_01B00470[0]);
        Ch_GetRootGlobalMatrix(D_01B00470[0], mtx);
        sceVu0CopyVector(D_01B0A790, &mtx[8]);
        sceVu0Normalize(D_01B0A790, D_01B0A790);
        sceVu0ScaleVectorXYZ(D_01B0A790, D_01B0A790, -1.0f);
        func_01B0ACA0(0);

        p = MsGetTargetLinkList(D_01B0045C, &cnt);
        for (j = 0; j < cnt; j++) {
            MsSetChrVisible(p[j], 1);
        }

        D_01B00344++;
    }

    if (D_01B00344 != 0) {
        D_01B0E8E0 = (float)sqrt(D_01B0A7A0 * D_01B0A7A0 + D_01B0A7A4 * D_01B0A7A4) * D_01B00408;
    }

    return 1;
}
