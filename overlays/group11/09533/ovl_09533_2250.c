#include "particle_runtime.h"

extern HeapCfg *D_01B006C8;
extern HeapMgr D_01B006D0;
extern Slot80 D_01B00700[];
struct Chr;
extern struct Chr *D_01B00DA0;
extern int D_01B00E60;
extern char D_01B03858[];

extern int func_01B02BC0(char *, ...);
struct Chr;
struct Vec4;
extern void Ch_ElemGetPos(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out);

int ss_liki_splash_init(Slot80 *p)
{
    func_01B02BC0(D_01B03858, D_01B00E60);
    g_PppCurrentHeapMgr = &D_01B006D0;
    _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B006C8->parts, 4), 1);
    p->pose.position.x = 0.0f;
    p->pose.position.y = 0.0f;
    p->pose.position.z = 0.0f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.1724999994f;
    p->pose.scale[3] = 1.0f;
    Ch_ElemGetPos(D_01B00DA0, 0x25, 0, (struct Vec4 *)&p->pose.position.x);
    switch (p - D_01B00700) {
    case 0:
        break;
    case 1:
        p->pose.position.x = -19.43784142f;
        p->pose.position.y = -106.4545898f;
        p->pose.position.z = -119.1160812f;
        p->pose.position.w = 1.0f;
        break;
    case 2:
        p->pose.position.x = -19.43784142f;
        p->pose.position.y = -106.4545898f;
        p->pose.position.z = -126.1160736f;
        p->pose.position.w = 1.0f;
        break;
    case 3:
        p->pose.position.x = -18.74062538f;
        p->pose.position.y = -107.749321f;
        p->pose.position.z = -121.3746033f;
        p->pose.position.w = 1.0f;
        break;
    }
    return 1;
}
