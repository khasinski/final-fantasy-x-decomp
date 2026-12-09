/* EE Battle-Effect Overlay: group 0x11, file 09227
 * Load base: 0x01B00000, .text: 0x01B00648..0x01B012A8 (9 functions)
 */
#include "oef_overlay.h"
#include "vu0.h"

extern u8 D_01B00040[];
extern int D_01B00630;
extern int D_01B00634;
extern int D_01B00638;
extern int D_01B012C0;
extern void *D_01B012C4;
extern void *D_01B012C8;
extern OefPartObj D_01B012D0;
extern OefPartObj D_01B01350;
extern OefHeapMgr D_01B013D0;
extern u8 D_01B01400[];
extern u8 D_01C01400[];
extern int D_01D01400;
extern int D_01D01404;
extern int D_01D01408;
extern void *D_01D0140C;
extern void *D_01D01410;
extern void *D_01D01414;
extern void *D_01D01418;
extern int D_01D0141C;
extern u16 D_01D01420;
extern u16 D_01D01422;
extern float D_01D01440[4];
extern float D_01D01490[16];
extern float D_01D014D0[16];
extern float D_01D01510;
extern float D_01D01514;
extern float D_01D01520[4];
extern float D_01D01530[4];
extern float D_01D01520b[4] __asm__("D_01D01520");
extern OefHeapCfg D_01D01550;
extern u8 D_01D15500[];

void func_002B4980(void *res);
void func_002944B0(void *res, int a, int b, int c);
void *func_002B49A0(void *res, int a, int b);
void *func_001B4EA8(int id, int n);
float func_001B63B8(int id);
void func_001B5810(int id, int v);
int func_001CDAF8(int id);
void func_001CDC58(int id, int v);
int func_001CDDD8(int id);
void func_001CE2F0(int h, int v);
void func_001CE050(int h, int v);
int func_00294B70(void *h, int a, int b);
void func_00107378(void *chr, void *dst);
void func_00110830(void *chr, void *m);
int func_001108B8(void *chr, int v);
void func_0026BEB0(void *m, int angle);
void func_002DCE08(void *out, void *m, void *in);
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
    D_01D01414 = func_001B4EA8(D_01D01408, 0);
    D_01D01418 = func_001B4EA8(D_01D01408, 1);
    func_001B6790(D_01D01408, D_01D01440);
    D_01D01510 = func_001B63B8(D_01D01408) * 0.5;
    D_01D0141C = -1;
    D_01D01422 = D_01D01420 = 0;
    func_00107378(D_01D01410, D_01D014D0);
    *(u_long128 *)&D_01D014D0[12] = 0;
    D_01D014D0[15] = 1.0f;
    func_002DD068(&D_01D014D0[0], &D_01D014D0[0], 100.0f);
    func_002DD068(&D_01D014D0[4], &D_01D014D0[4], 100.0f);
    func_002DD068(&D_01D014D0[8], &D_01D014D0[8], 100.0f);
    D_01D01400 = 0x47;
    func_01B00648(D_01D15500);
    _pppInitData(&D_01D01550, D_01B00040);
    pppInitEnv(&D_01B013D0, &D_01D01550, D_01B01400, 0x100000);
    D_006A3924 = &D_01B013D0;
    _pppStartPart(&D_01B012D0, 0x1000, D_01D01550.pdt[0], 1);
    D_006A3924 = &D_01B013D0;
    _pppStartPart(&D_01B01350, 0x1000, D_01D01550.pdt[1], 1);
    D_01B01350.enabled = 1;
    D_01B012D0.enabled = 1;
    return 0;
}

