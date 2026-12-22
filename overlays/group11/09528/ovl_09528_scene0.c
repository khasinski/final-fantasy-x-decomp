#include "ffx/particle_step.h"
/* Overlay 09528: particle scene and timed callback helpers. */
#include "ffx/oef2.h"
#include "timed_effect.h"
#include "particle_runtime.h"

#include "ovl_resident.h"
extern int D_01B0048C;
extern int D_01B00490;
extern int D_01B00494;
extern u8 *D_01B00498;
extern u8 *D_01B0049C;
extern int D_01B004A0;
extern Oef2Hdr *D_01B004A4;
extern HeapCfg *D_01B004A8;
extern HeapMgr D_01B004B0;
extern void *D_01B005E0;
extern char D_01B01410[];
void *func_0013B150(int);
extern int D_01B005E4;
extern TtRing D_01B005E8;
extern TtEnt D_01B00450[];
extern T6_PrOps D_01B00040[];
extern u8 D_01B01490[];
extern u8 D_01B11610[];
extern char D_01B01400[];

extern u8 D_006A3930[];
extern u8 D_006A3970[];
extern u8 D_006A39B0[];
extern u8 D_006A3A70[];
extern u8 D_006A3AB0[];
extern void *D_006A3BCC;

int func_01B01020(char *fmt, ...);
void func_01B01050(char *fmt, ...);
int func_01B01078(char *fmt, ...);
void func_01B010B8(int a, int b);
void func_01B010C0(TtRing *r, TtEnt *tbl, int n);
int func_01B01170(TtRing *r);
int func_01B012C8(TtRing *r);

extern int D_01B00488;
extern float D_01B00480;
extern float D_01B00484;
extern float D_01B00700[4];
extern char D_01B01390[], D_01B013A8[], D_01B013B8[], D_01B013D0[], D_01B013E8[], D_01B01418[], D_01B01428[], D_01B01438[];
void Sg_PLightAllocate(int);
void Sg_PLightDefine(int idx, float x, float y, float z, float w, int a, int b, int c, int d);
void func_00107428(void *, int, void *, void *);
int func_00117F58(int,int,int,int);

int func_01B00718(void)
{
    return 1;
}

void func_01B00720(Slot80 *p)
{
    func_01B01020(D_01B01390, D_01B005E4);
    D_006A3924 = &D_01B004B0;
    _pppStartPart(p, 0x1000, D_01B004A8->parts[0], 1);
    p->pose.position.x = 0.0f;
    p->pose.position.y = 0.0f;
    p->pose.position.z = 0.0f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[0] = 0.237697f;
    p->pose.scale[1] = 0.237697f;
    p->pose.scale[2] = 0.237697f;
    p->pose.scale[3] = 1.0f;
    Sg_PLightAllocate(1);
    Sg_PLightDefine(0, 0.0f, 0.0f, 0.0f, 1000.0f, 0xFF, 0, 0, 0);
    func_0010DC38(D_01B005E0, 4);
}

int func_01B00810(Slot80 *p)
{
    if (D_01B005E8.frame < 0x9C) {
        float pos[4];
        pos[0] = 0.0f;
        pos[1] = 0.0f;
        pos[2] = 1500.0f;
        pos[3] = 1.0f;
        func_00107428(D_01B005E0, 0x5D, pos, &p->pose.position.x);
        Sg_PLightDefine(0, p->pose.position.x, p->pose.position.y, p->pose.position.z, D_01B00484, 0xDC, 0xC8, 0xA0, 2);
        D_01B00484 += 2.0f / 7.0f;
        if (D_01B00484 > 10.0f) {
            D_01B00484 = 10.0f;
        }
        func_01B01020(D_01B013A8, (double)D_01B00484);
    } else {
        p->pose.position.y -= D_01B00480;
        D_01B00480 -= 0.3f;
        func_002DD0B0(D_01B00700, &p->pose.position.x);
    }
    pppSetMatrix(p);
    func_002DCE38(D_006A39B0, D_006A3970, D_006A3930);
    func_002DCE38(D_006A3AB0, D_006A3A70, D_006A39B0);
    D_006A3924 = &D_01B004B0;
    if (_pppRunPart(p, PARTICLE_STEP_CALLBACKS) != 0) {
        D_006A3924 = &D_01B004B0;
        _pppAllFreePObject(p);
        D_006A3924 = &D_01B004B0;
        _pppStartPart(p, 0x1000, D_01B004A8->parts[0], 1);
    }
    return 1;
}

int func_01B009E0(Slot80 *p)
{
    func_01B01020(D_01B013B8, D_01B005E4);
    func_0010D720();
    D_006A3924 = &D_01B004B0;
    _pppAllFreePObject(p);
    return 1;
}

int func_01B00A38(Slot80 *p)
{
    func_01B01020(D_01B013D0, D_01B005E4);
    D_006A3924 = &D_01B004B0;
    _pppStartPart(p, 0x1000, D_01B004A8->parts[1], 1);
    func_002DD0B0(&p->pose.position.x, D_01B00700);
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[0] = 1.3193949460983276f;
    p->pose.scale[1] = 1.3193949460983276f;
    p->pose.scale[2] = 1.3193949460983276f;
    p->pose.scale[3] = 1.0f;
}

int func_01B00AE8(Slot80 *p)
{
    pppSetMatrix(p);
    func_002DCE38(D_006A39B0, D_006A3970, D_006A3930);
    func_002DCE38(D_006A3AB0, D_006A3A70, D_006A39B0);
    D_006A3924 = &D_01B004B0;
    if (_pppRunPart(p, PARTICLE_STEP_CALLBACKS) != 0) {
        D_006A3924 = &D_01B004B0;
        _pppAllFreePObject(p);
        D_006A3924 = &D_01B004B0;
        _pppStartPart(p, 0x1000, D_01B004A8->parts[1], 1);
    }
    func_00117F58(160, 150, 139, D_01B00488);
    D_01B00488 -= 6;
    if (D_01B00488 < 0) { D_01B00488 = 0; }
    return 1;
}

int func_01B00BD8(Slot80 *p)
{
    func_01B01020(D_01B013E8, D_01B005E4);
    func_0010D720();
    D_006A3924 = &D_01B004B0;
    _pppAllFreePObject(p);
    return 1;
}

int func_01B00C30(int a)
{
    u8 *base;
    HeapCfg *c;

    func_01B01020(D_01B01400);
    base = D_01B11610;
    D_01B00498 = base;
    D_01B0049C = base + 0x80000;
    D_01B004A0 = a;
    D_01B004A4 = (Oef2Hdr *)D_01B01490;
    op_oef2_set2(D_01B004A4);
    func_002D02E8(D_01B004A4, 0, 1000, 0x2000);
    D_01B004A8 = op_oef2_a_get(D_01B004A4, 8, 0);
    _pppInitData(D_01B004A8, D_01B00040);
    pppInitEnv(&D_01B004B0, D_01B004A8, D_01B00498, 0x80000);
    c = D_01B004A8;
    BindParticleResources(&D_01B004B0, c);
    func_01B010C0(&D_01B005E8, D_01B00450, 2);
    D_01B005E0 = func_0013B150(5);
    if (D_01B005E0 == 0) {
        func_01B01050(D_01B01410);
    }
    return 1;
}

int func_01B00D68(void)
{
    return 1;
}

int func_01B00D70(void)
{
    return 1;
}

#define SHARED_FN func_01B00D78
#define SHARED_S1 D_01B0048C
#define SHARED_S2 D_01B00490
#define SHARED_S3 D_01B004A0
#define SHARED_S4 D_01B00494
#include "shared/func_01B010A0_09299.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4

int func_01B00E30(void)
{
    if (D_01B00494 == 0) { return 0; }
    D_006A3924 = &D_01B004B0;
    func_001AACA0(D_006A3A70);
    func_001A9EE0(D_006A3970);
    D_006A3BCC = D_01B0049C;
    if (func_0014AA50(0) != 0) {
        func_01B010B8(0x20, 0x1A);
        func_01B01078(D_01B01418, D_01B005E8.frame);
        func_01B01170(&D_01B005E8);
    }
    if (func_0014AA50(1) != 0) {
        func_01B010B8(0x20, 0x1A);
        func_01B01078(D_01B01428, D_01B005E8.frame + 1);
    }
    if (func_0014AA50(2) != 0) {
        func_01B012C8(&D_01B005E8);
        func_01B01020(D_01B01438, D_01B005E4);
        MsEffectTerminate(D_01B004A0);
        return 1;
    }
    D_01B005E4++;
    return 1;
}
