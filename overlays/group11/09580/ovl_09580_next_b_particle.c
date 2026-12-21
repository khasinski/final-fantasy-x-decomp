#include "ffx/particle_step.h"
/* Battle-effect overlay 09580: byte-exact C helpers and callbacks. */
#include "ffx/oef2.h"
#include "timed_effect.h"
#include "particle_runtime.h"
#include "ffx/chr_shade.h"

#include "ovl_resident.h"
#include "ovl_globals.h"
extern T6_PrOps D_01B00040[];
extern TtEnt D_01B004F0[];
extern u8 *D_01B005A4;
extern u8 *D_01B005A8;
extern int D_01B005AC;
extern void *D_01B005B0;
extern HeapMgr D_01B005B8;
extern HeapCfg *D_01B005E4;
extern void *D_01B008F0;
extern int D_01B008F4;
extern TtRing D_01B008F8;
extern float D_01B00A08;
extern char D_01B018F8[];
extern char D_01B01910[];
extern char D_01B01928[];
extern char D_01B01940[];
extern char D_01B01958[];
extern char D_01B01968[];
extern u8 D_01B019E0[];
extern u8 D_01B2EF90[];


struct Chr;
void func_00107428(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out);
void *func_0013B150(int);

int func_01B01570(char *fmt, ...);
void func_01B015A0(char *fmt, ...);
void func_01B01618(TtRing *r, TtEnt *tbl, int n);

int func_01B00A18(void)
{
    return 1;
}

void func_01B00A20(Slot80 *p)
{
    int r;
    float s;
    func_01B01570(D_01B018F8, D_01B008F4);
    D_006A3924 = &D_01B005B8;
    _pppStartPart(p, 0x1000, D_01B005E4->parts[1], 1);
    r = func_002EFD78() % 0xB8;
    func_00107428(D_01B008F0, r, 0, (struct Vec4 *)&p->pose.position.x);
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    s = ((float)(func_002EFD78() & 0x7FFF) / 32767.0f) * 0.039f + 0.091f;
    p->pose.scale[0] = s;
    p->pose.scale[1] = s;
    p->pose.scale[2] = s;
    p->pose.scale[3] = 1.0f;
}

int func_01B00B28(Slot80 *p)
{
    pppSetMatrix(p);
    func_002DCE38(D_006A39B0, D_006A3970, D_006A3930);
    func_002DCE38(D_006A3AB0, D_006A3A70, D_006A39B0);
    D_006A3924 = &D_01B005B8;
    return _pppRunPart(p, PARTICLE_STEP_CALLBACKS) == 0;
}

int func_01B00BB0(Slot80 *p)
{
    func_01B01570(D_01B01910, D_01B008F4);
    D_006A3924 = &D_01B005B8;
    _pppAllFreePObject(p);
    return 1;
}

int func_01B00C00(void)
{
    D_01B00A08 = 0.0f;
    return 1;
}

int func_01B00C10(void)
{
    D_01B00A08 += 1.0f / 120.0f;
    if (D_01B00A08 >= 1.0f) {
        D_01B00A08 = 1.0f;
    }
    Ch_SetTransparent(D_01B008F0, D_01B00A08, 0);
    return 1;
}

void func_01B00C70(Slot80 *p)
{
    func_01B01570(D_01B01928, D_01B008F4);
    D_006A3924 = &D_01B005B8;
    _pppStartPart(p, 0x1000, D_01B005E4->parts[0], 1);
    p->pose.position.x = -105.355476f;
    p->pose.position.y = -24.529911f;
    p->pose.position.z = 90.249176f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[0] = 0.15f;
    p->pose.scale[1] = 0.15f;
    p->pose.scale[2] = 0.15f;
    p->pose.scale[3] = 1.0f;
    func_0010C790(D_01B008F0, 1);
}

int func_01B00D50(Slot80 *p)
{
    func_00103788(1);
    func_002B2730(0);
    pppSetMatrix(p);
    func_002DCE38(D_006A39B0, D_006A3970, D_006A3930);
    func_002DCE38(D_006A3AB0, D_006A3A70, D_006A39B0);
    D_006A3924 = &D_01B005B8;
    return _pppRunPart(p, PARTICLE_STEP_CALLBACKS) == 0;
}

int func_01B00DE8(Slot80 *p)
{
    func_01B01570(D_01B01940, D_01B008F4);
    func_0010C790(D_01B008F0, 0);
    D_006A3924 = &D_01B005B8;
    _pppAllFreePObject(p);
    return 1;
}

int func_01B00E48(int a0)
{
    func_01B01570(D_01B01958);
    D_01B005A4 = D_01B2EF90;
    D_01B005A8 = D_01B005A4 + 0x100000;
    D_01B005AC = a0;
    D_01B005B0 = D_01B019E0;
    op_oef2_set2(D_01B019E0);
    func_002D02E8(D_01B005B0, 0, 0x3E8, 0x2000);
    D_01B005E4 = op_oef2_a_get(D_01B005B0, 8, 0);
    _pppInitData(D_01B005E4, D_01B00040);
    pppInitEnv(&D_01B005B8, D_01B005E4, D_01B005A4, 0x100000);
    BindParticleResources(&D_01B005B8, D_01B005E4);
    func_01B01618(&D_01B008F8, D_01B004F0, 7);
    D_01B008F0 = func_0013B150(0x14);
    if (D_01B008F0 == 0) {
        func_01B015A0(D_01B01968);
    }
    Ch_SetTransparent(D_01B008F0, 0.0f, 0);
    return 1;
}
