#include "particle_runtime.h"

extern float D_01B007CC;
extern HeapCfg *D_01B00800;
extern HeapMgr D_01B00808;
extern int D_01B012C0;
struct Chr;
extern struct Chr *D_01B012C4;
extern char D_01B04C10[];

extern int func_01B03970(char *, ...);
struct Chr;
struct Vec4;
extern void Ch_ElemGetPos(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out);

int macalania_spring3_rise_splash_init(Slot80 *p)
{
    func_01B03970(D_01B04C10, D_01B012C0);
    g_PppCurrentHeapMgr = &D_01B00808;
    _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B00800->parts, 7), 1);
    p->pose.position.x = 0.0f;
    p->pose.position.y = 0.0f;
    p->pose.position.z = 0.0f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.01647759974f;
    p->pose.scale[3] = 1.0f;
    Ch_ElemGetPos(D_01B012C4, 3, 0, (struct Vec4 *)&p->pose.position.x);
    p->pose.position.y = D_01B007CC;
    return 1;
}
