#include "particle_runtime.h"

extern HeapCfg *D_01B006C8;
extern HeapMgr D_01B006D0;
extern Slot80 D_01B00B80[];
extern void *D_01B00DB8;
extern s32 D_01B00E60;
extern u8 D_01B03818[];

extern int func_01B02BC0(void *, ...);
struct Chr;
struct Vec4;
extern void Ch_ElemGetPos(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out);

int ss_liki_sin_init(Slot80 *p)
{
    float s;

    func_01B02BC0(D_01B03818, D_01B00E60);
    Ch_ElemGetPos(D_01B00DB8, 0x6E, 0, (struct Vec4 *)&p->pose.position.x);
    p->pose.position.x = 0.917477011680603f;
    p->pose.position.z = -28.732973098754883f;
    if (p - D_01B00B80 == 0) {
        g_PppCurrentHeapMgr = &D_01B006D0;
        _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B006C8->parts, 0), 1);
        s = 0.1875f;
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = s;
        p->pose.scale[3] = 1.0f;
    } else {
        g_PppCurrentHeapMgr = &D_01B006D0;
        _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B006C8->parts, 1), 1);
        p->pose.position.y += -10.0f;
        p->pose.position.y += -10.0f;
        s = 0.625f;
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = s;
        p->pose.scale[3] = 1.0f;
    }
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    return 1;
}
