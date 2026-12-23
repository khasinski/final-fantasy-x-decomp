#include "particle_runtime.h"

extern HeapCfg *D_01B006C8;
extern HeapMgr D_01B006D0;
extern Slot80 D_01B00980[];
struct Chr;
struct Vec4;
extern struct Chr *D_01B00DA8;
extern struct Chr *D_01B00DAC;
extern int D_01B00E60;
extern char D_01B03838[];

extern int func_01B02BC0(char *, ...);
extern void Ch_ElemGetPos(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out);

int ss_liki_hit_init(Slot80 *p)
{
    func_01B02BC0(D_01B03838, D_01B00E60);
    g_PppCurrentHeapMgr = &D_01B006D0;
    _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B006C8->parts, 2), 1);
    p->pose.position.x = 0.0f;
    p->pose.position.y = 0.0f;
    p->pose.position.z = 0.0f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.0625f;
    p->pose.scale[3] = 1.0f;
    if (p - D_01B00980 == 0) {
        Ch_ElemGetPos(D_01B00DA8, 5, 0, (struct Vec4 *)&p->pose.position.x);
    } else {
        Ch_ElemGetPos(D_01B00DAC, 5, 0, (struct Vec4 *)&p->pose.position.x);
    }
    return 1;
}
