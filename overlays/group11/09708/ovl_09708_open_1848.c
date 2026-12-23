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
extern void Ch_ElemGetPos(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out);

int macalania_spring1_leg_init(Slot80 *p)
{
    func_01B02430(D_01B02880, D_01B00C30);
    g_PppCurrentHeapMgr = &D_01B00678;
    _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B00670->parts, 3), 1);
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

int macalania_spring1_leg_update(Slot80 *p)
{
    if (p - D_01B00730 == 0) {
        Ch_ElemGetPos(D_01B00C34, 0xBA, 0, (struct Vec4 *)&p->pose.position.x);
        p->pose.position.y = D_01B00630;
    } else {
        Ch_ElemGetPos(D_01B00C34, 0xBE, 0, (struct Vec4 *)&p->pose.position.x);
        p->pose.position.y = D_01B00630;
    }
    pppSetMatrix(p);
    sceVu0MulMatrix(&g_pppWorldViewMatrix, &g_pppCameraMatrix, &g_pppWorldMatrix);
    sceVu0MulMatrix(&g_pppWorldScreenMatrix, &g_pppScreenMatrix, &g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &D_01B00678;
    if (_pppRunPart(p, PARTICLE_STEP_CALLBACKS) != 0) {
        g_PppCurrentHeapMgr = &D_01B00678;
        _pppAllFreePObject(p);
        g_PppCurrentHeapMgr = &D_01B00678;
        _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B00670->parts, 3), 1);
    }
    return 1;
}
