#include "particle_step.h"
#include "particle_runtime.h"

#include "ovl_resident.h"
#include "ovl_globals.h"
#include "externs.h"
extern float D_01B0064C;
extern HeapCfg *D_01B00670;
extern HeapMgr D_01B00678;
extern char D_01B027C8[];


extern int func_01B02430(char *, ...);
struct Chr;
struct Vec4;
extern void func_00107428(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out);

void func_01B00E68(void *out, struct Chr *a1, float f0, float f1)
{
    float m0[4][4];
    float m1[4][4];
    float m2[4][4];
    float v0[4];

    func_01B01FC8(a1, 3, m1);
    func_002DD0B0(v0, m1[1]);
    v0[1] = 0.0f;
    func_01B02158(m0, v0);
    func_002DD0B0(m0[3], m1[3]);
    m0[3][1] = f0;
    func_01B020C8(m2, f1);
    func_002DCE38(out, m0, m2);
}

int func_01B00F08(Slot80 *p)
{
    func_01B02430(D_01B027C8, D_01B00C30);
    D_006A3924 = &D_01B00678;
    func_00267658(p, 0x1000, D_01B00670->parts[6], 1);
    p->pose.position.x = 0.0f;
    p->pose.position.y = 0.0f;
    p->pose.position.z = 0.0f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.0354500003f;
    p->pose.scale[3] = 1.0f;
    return 1;
}

int func_01B00FB8(Slot80 *p)
{
    func_00107428(D_01B00C34, 3, 0, (struct Vec4 *)&p->pose.position.x);
    p->pose.position.y = D_01B0064C;
    func_002675B0(p);
    func_002DCE38(&D_006A39B0, &D_006A3970, &D_006A3930);
    func_002DCE38(&D_006A3AB0, &D_006A3A70, &D_006A39B0);
    D_006A3924 = &D_01B00678;
    if (func_00267FA0(p, PARTICLE_STEP_CALLBACKS) != 0) {
        D_006A3924 = &D_01B00678;
        func_00267530(p);
        D_006A3924 = &D_01B00678;
        func_00267658(p, 0x1000, D_01B00670->parts[6], 1);
    }
    return 1;
}
