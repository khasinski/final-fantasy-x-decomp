#include "particle_step.h"
/* Battle-effect overlay 09709: 0x01B015C0..0x01B0175C */
#include "particle_runtime.h"
#include "ovl_globals.h"
#include "externs.h"

extern float D_01B0062C;
extern HeapCfg *D_01B00654;
extern HeapMgr D_01B00658;
extern char D_01B025F8[];

int func_01B02170(char *, ...);
struct Chr;
void Ch_ElemGetPos(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out);
void sceVu0MulMatrix(void *, void *, void *);

int macalania_spring2_swim_init(Slot80 *p)
{
    func_01B02170(D_01B025F8, D_01B00A90);
    g_PppCurrentHeapMgr = &D_01B00658;
    _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B00654->parts, 13), 1);
    p->pose.position.x = 0.0f;
    p->pose.position.y = 0.0f;
    p->pose.position.z = 0.0f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.0900000036f;
    p->pose.scale[3] = 1.0f;
    return 1;
}

int macalania_spring2_swim_update(Slot80 *p)
{
    Ch_ElemGetPos(D_01B00A94, 7, 0, (struct Vec4 *)&p->pose.position.x);
    p->pose.position.y = D_01B0062C;
    pppSetMatrix(p);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &D_01B00658;
    if (_pppRunPart(p, PARTICLE_STEP_CALLBACKS) != 0) {
        g_PppCurrentHeapMgr = &D_01B00658;
        _pppAllFreePObject(p);
        g_PppCurrentHeapMgr = &D_01B00658;
        _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B00654->parts, 13), 1);
    }
    return 1;
}
