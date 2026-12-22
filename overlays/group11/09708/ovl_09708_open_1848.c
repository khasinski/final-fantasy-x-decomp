#include "particle_step.h"
#include "particle_runtime.h"
#include "ovl_resident.h"
#include "ovl_globals.h"
#include "externs.h"

extern float D_01B00630;
extern HeapCfg *D_01B00670;
extern HeapMgr D_01B00678;
extern Slot80 D_01B00730[];
extern char D_01B02880[];


extern int func_01B02430(char *, ...);
struct Chr;
struct Vec4;
extern void func_00107428(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out);

int func_01B01848(Slot80 *p)
{
    func_01B02430(D_01B02880, D_01B00C30);
    D_006A3924 = &D_01B00678;
    func_00267658(p, 0x1000, D_01B00670->parts[3], 1);
    p->pose.position.x = 0.0f;
    p->pose.position.y = 0.0f;
    p->pose.position.z = 0.0f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.127597004f;
    p->pose.scale[3] = 1.0f;
    return 1;
}

int func_01B018F8(Slot80 *p)
{
    if (p - D_01B00730 == 0) {
        func_00107428(D_01B00C34, 0xBA, 0, (struct Vec4 *)&p->pose.position.x);
        p->pose.position.y = D_01B00630;
    } else {
        func_00107428(D_01B00C34, 0xBE, 0, (struct Vec4 *)&p->pose.position.x);
        p->pose.position.y = D_01B00630;
    }
    func_002675B0(p);
    func_002DCE38(&D_006A39B0, &D_006A3970, &D_006A3930);
    func_002DCE38(&D_006A3AB0, &D_006A3A70, &D_006A39B0);
    D_006A3924 = &D_01B00678;
    if (func_00267FA0(p, PARTICLE_STEP_CALLBACKS) != 0) {
        D_006A3924 = &D_01B00678;
        func_00267530(p);
        D_006A3924 = &D_01B00678;
        func_00267658(p, 0x1000, D_01B00670->parts[3], 1);
    }
    return 1;
}
