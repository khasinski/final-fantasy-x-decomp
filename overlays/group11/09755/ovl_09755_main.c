#include "particle_step.h"
#include "p8_particle_setup.h"
/* EE Battle-Effect Overlay: group 0x11, file 09755
 * .text: 0x01B00630..0x01B00D88 (13 functions: GS tex-transfer + ppp part + tt_scene main + matrix norm).
 */
#include "particle_runtime.h"
#include "ffx/op_timed.h"

#include "ovl_resident.h"
extern u8 D_006A3930[];
extern u8 D_006A3970[];
extern u8 D_006A39B0[];
extern u8 D_006A3A70[];
extern u8 D_006A3AB0[];
extern int D_006A3BC4;
extern void *D_006A3BCC;

extern T6_PrOps D_01B00040[];
extern int D_01B003B0;
extern u8 D_01B003B8[];
extern int D_01B003D0;
extern int D_01B003D4;
extern int D_01B003D8;
extern u8 *D_01B003DC;
extern u8 *D_01B003E0;
extern u8 *D_01B003E4;
extern u8 *D_01B003E8;
extern u8 *D_01B003EC;
extern u8 *D_01B003F0;
extern void *D_01B003F4;
extern void *D_01B003F8;
extern int D_01B003FC;
extern HeapCfg *D_01B00404;
extern HeapMgr D_01B00408;
extern int D_01B004C0;
extern float D_01B004D0[16];
extern int D_01B00518;
extern u8 D_01B01510[];
extern u8 D_01B016D0[];
extern u8 D_01B01870[];
extern u8 D_01BB9DC0[];

extern void func_01B00E68(float *, float);
extern void func_01B01288(void *, void *, int);
extern void func_01B01308(void *);
extern int func_01B01460(void *);

extern void func_001CDDD8(void *);
extern void func_002D05F0(int);
extern int func_002D28E8(int, int, int);
extern int func_002DA928(void *, short, short, short, short, short, short, short);
extern int func_002DAB10(void *, short, short, short, short, short, short, short);
extern int func_002DAC50(void *, void *);
extern int func_002DADD0(void *, void *);
extern void func_002F8660(int);

void func_01B00630(void *arg0, void *arg1)
{
    func_002DAB10(D_01B01510, 0x2E00, 4, 0, 0, 0, 0x100, 0x100);
    func_002F8660(0);
    func_002DADD0(D_01B01510, D_01B003E4);
    func_002DAB10(D_01B01510 + 0x70, 0x3200, 4, 0, 0, 0, 0x100, 0x100);
    func_002F8660(0);
    func_002DADD0(D_01B01510 + 0x70, D_01B003E8);
    func_002D02E8(D_01B003F4, 0, 0x3E8, 0x2000);
    func_002D05F0(0x2000);
    func_002D0698(0x2000);
    func_002D0750(0x2000);
    func_002B2730(0);
    D_006A3BCC = D_01B003E0;
    func_01B01308(&D_01B00518);
    func_002DA928(D_01B016D0, 0x2E00, 4, 0, 0, 0, 0x100, 0x100);
    func_002F8660(0);
    func_002DAC50(D_01B016D0, D_01B003E4);
    func_002DA928(D_01B016D0 + 0x60, 0x3200, 4, 0, 0, 0, 0x100, 0x100);
    func_002F8660(0);
    func_002DAC50(D_01B016D0 + 0x60, D_01B003E8);
}

int func_01B007B8(Slot80 *o)
{
    D_006A3924 = &D_01B00408;
    func_00267658(o, 0x1000, D_01B00404->parts[0], 1);
    o->pose.position.x = -16.0f;
    o->pose.position.y = -13.0f;
    o->pose.position.z = 259.0f;
    o->pose.position.w = 1.0f;
    o->pose.angles[0] = 0;
    o->pose.angles[1] = 0;
    o->pose.angles[2] = 0;
    o->pose.angles[3] = 1;
    o->pose.scale[0] = 0.091646f;
    o->pose.scale[1] = 0.091646f;
    o->pose.scale[2] = 0.091646f;
    o->pose.scale[3] = 1.0f;
    return 1;
}

int func_01B00870(Slot80 *o)
{
    float m0[16];
    float m1[16];
    float m2[16];
    float m3[16];
    float v[4];

    func_001A9EE0(m0);
    func_002DCF48(m1, m0);
    func_002DD0C0(D_01B004D0, m1);
    func_002DCE08(v, m1, &o->pose.position.x);
    func_002DD0B0(&D_01B004D0[12], v);
    func_01B00E68(m3, o->pose.scale[0]);
    func_002DCE38(D_01B004D0, D_01B004D0, m3);
    func_002DD0C0(D_006A3930, D_01B004D0);
    func_002DCE38(D_006A39B0, D_006A3970, D_006A3930);
    func_002DCE38(D_006A3AB0, D_006A3A70, D_006A39B0);
    if (D_01B00518 >= 0x321) {
        D_006A3BC4 = 1;
    }
    D_006A3924 = &D_01B00408;
    if (func_00267FA0(o, PARTICLE_STEP_CALLBACKS) != 0) {
        D_006A3924 = &D_01B00408;
        func_00267530(o);
        D_006A3924 = &D_01B00408;
        func_00267658(o, 0x1000, D_01B00404->parts[0], 1);
    }
    return 1;
}

int func_01B009D8(Slot80 *o)
{
    D_006A3924 = &D_01B00408;
    func_00267530(o);
    return 1;
}

int func_01B00A08(void *arg)
{
    HeapCfg *c;

    D_01B003F8 = arg;
    D_01B003DC = D_01BB9DC0;
    D_01B003E0 = D_01B003DC + 0x80000;
    D_01B003E4 = D_01B003E0 + 0x80000;
    D_01B003E8 = D_01B003E4 + 0x40000;
    D_01B003EC = D_01B003E8 + 0x40000;
    D_01B003F0 = D_01B003EC + 0x40000;
    D_01B003F4 = D_01B01870;
    func_002B4980(D_01B003F4);
    D_01B00404 = P8ParticleConfig(D_01B003F4, 0);
    func_002678E0(D_01B00404, D_01B00040);
    func_00267A68(&D_01B00408, D_01B00404, D_01B003DC, 0x80000);
    c = D_01B00404;
    BindParticleResources(&D_01B00408, c);
    func_01B01288(&D_01B00518, D_01B003B8, 1);
    return 1;
}

int func_01B00B28(void)
{
    return 1;
}

int func_01B00B30(void)
{
    return 1;
}

#define SHARED_FN func_01B00B38
#define SHARED_S1 D_01B003D0
#define SHARED_S2 D_01B003D4
#define SHARED_S3 D_01B003F8
#define SHARED_S4 D_01B003D8
#include "shared/func_01B01A08_09089.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4

int func_01B00BF0(void)
{
    if (D_01B003D8 == 0) {
        return 0;
    }
    {
        u8 *base = (u8 *)0x01B00000;
        *(volatile int *)(base + 0x510) = func_002D28E8(0, 0, 0);
    }
    D_006A3924 = &D_01B00408;
    func_001AACA0(D_006A3A70);
    func_001A9EE0(D_006A3970);
    D_006A3BCC = D_01B003E0;
    if (func_0014AA50(0) != 0) {
        if (D_01B003B0 == 0) {
            D_01B003FC = op_func_before_wot_set(func_01B00630, 0, 0, 0);
            func_002B2C50(1);
            D_01B003B0++;
        }
    }
    if (func_0014AA50(1) != 0) {
        op_func_before_wot_free(D_01B003FC);
        func_002B2C50(0);
        func_01B01460(&D_01B00518);
        func_001CDDD8(D_01B003F8);
        return 1;
    }
    D_01B004C0++;
    return 1;
}

int func_01B00D10(void)
{
    return 1;
}

int func_01B00D18(void)
{
    return 1;
}

void func_01B00D20(float *m)
{
    func_002DCEC8(m, m);
    func_002DCEC8(m + 4, m + 4);
    func_002DCEC8(m + 8, m + 8);
}

void func_01B00D60(void *a, int b, float *m)
{
    func_001072F8(a, b, m);
    func_01B00D20(m);
}
