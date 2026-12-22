#include "particle_runtime.h"
/* EE Battle-Effect Overlay: group 0x11, file 09227
 * Load base: 0x01B00000, .text: 0x01B00648..0x01B012A8 (9 functions)
 */
#include "oef_overlay.h"
#include "vu0.h"
#include "externs.h"

extern T6_PrOps D_01B00040[];
extern Slot80 D_01B012D0;
extern Slot80 D_01B01350;
extern HeapMgr D_01B013D0;
extern u8 D_01B01400[];
extern struct Chr *D_01D01410;
extern void *D_01D01414;
extern void *D_01D01418;
extern u16 D_01D01420;
extern u16 D_01D01422;
extern float D_01D014D0[16];
extern HeapCfg D_01D01550;
extern u8 D_01D15500[];

void op_oef2_set2(void *res);
int func_002944B0(void *res, int a, int b, int c);
void *func_002B49A0(void *res, int a, int b);
void *MsGetWeaponHandle(int id, int n);
float MsGetChrHeight(int id);
int MsSetChrVisible(int id, int v);
int MsEffectMotionLevel(int id);
void func_001CDC58(int id, int v);
void func_001CDDD8(int id);
void MsEffectEndMotion(int h, int v);
int MsEffectSetMotion(int h, int v);
int op_oef2_se_on(void *h, int a, int b);
struct Chr;
void *Ch_GetRootGlobalMatrix(struct Chr *chr, void *dst);
signed char Ch_SetShadowMode(void *chr, int v);
void pppGetRotMatrixZ(void *m, int angle);
void sceVu0ApplyMatrix(void *out, void *m, void *in);
void func_01B00938(float *p, float scale);

void func_01B00648(void *res);

int func_01B006D8(int eff_id)
{
    int targetCount;

    D_01B012C0 = eff_id;
    D_01D01408 = MsGetEff2Chr(eff_id);
    D_01D01404 = *MsGetTargetList(D_01B012C0, &targetCount);
    D_01D01404 = MsGetEff2Chr(D_01B012C0);
    D_01D01408 = *MsGetTargetList(D_01B012C0, &targetCount);
    D_01D0140C = MsGetChrHandle(D_01D01404);
    D_01D01410 = MsGetChrHandle(D_01D01408);
    D_01D01414 = MsGetWeaponHandle(D_01D01408, 0);
    D_01D01418 = MsGetWeaponHandle(D_01D01408, 1);
    MsGetChrPos(D_01D01408, D_01D01440);
    D_01D01510 = MsGetChrHeight(D_01D01408) * 0.5;
    D_01D0141C = -1;
    D_01D01422 = D_01D01420 = 0;
    Ch_GetRootGlobalMatrix(D_01D01410, D_01D014D0);
    *(u_long128 *)&D_01D014D0[12] = 0;
    D_01D014D0[15] = 1.0f;
    sceVu0ScaleVector(&D_01D014D0[0], &D_01D014D0[0], 100.0f);
    sceVu0ScaleVector(&D_01D014D0[4], &D_01D014D0[4], 100.0f);
    sceVu0ScaleVector(&D_01D014D0[8], &D_01D014D0[8], 100.0f);
    D_01D01400 = 0x47;
    func_01B00648(D_01D15500);
    _pppInitData(&D_01D01550, D_01B00040);
    pppInitEnv(&D_01B013D0, &D_01D01550, D_01B01400, 0x100000);
    g_PppCurrentHeapMgr = &D_01B013D0;
    _pppStartPart(&D_01B012D0, 0x1000, D_01D01550.parts[0], 1);
    g_PppCurrentHeapMgr = &D_01B013D0;
    _pppStartPart(&D_01B01350, 0x1000, D_01D01550.parts[1], 1);
    D_01B01350.slotIndex = 1;
    D_01B012D0.slotIndex = 1;
    return 0;
}

