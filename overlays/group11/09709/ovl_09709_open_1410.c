/* Battle-effect overlay 09709: 0x01B01410..0x01B014E4 */
#include "particle_runtime.h"
#include "externs.h"

extern float D_01B00624;
extern HeapCfg *D_01B00654;
extern HeapMgr D_01B00658;
extern char D_01B025C8[];

int func_01B02170(char *, ...);
struct Chr;
void Ch_ElemGetPos(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out);

int macalania_spring2_head_splash_init(Slot80 *p)
{
    func_01B02170(D_01B025C8, D_01B00A90);
    g_PppCurrentHeapMgr = &D_01B00658;
    _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B00654->parts, 7), 1);
    p->pose.position.x = 0.0f;
    p->pose.position.y = 0.0f;
    p->pose.position.z = 0.0f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.0105969999f;
    p->pose.scale[3] = 1.0f;
    Ch_ElemGetPos(D_01B00A94, 0x74, 0, (struct Vec4 *)&p->pose.position.x);
    p->pose.position.y = D_01B00624;
    return 1;
}
