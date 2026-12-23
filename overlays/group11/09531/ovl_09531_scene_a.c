/* EE battle-effect overlay 09531: byte-exact C.
 * .text 0x01B00890..0x01B00964 (1 function).
 */
#include "particle_runtime.h"

extern int D_01B00458;
extern HeapCfg *D_01B00468;
extern HeapMgr D_01B00470;
extern char D_01B01500[];

int func_01B01190(char *fmt, ...);

void besaid_swim_part1_start(Slot80 *p)
{
    func_01B01190(D_01B01500, D_01B00458);
    g_PppCurrentHeapMgr = &D_01B00470;
    _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B00468->parts, 1), 1);
    p->pose.position.x = -182.49248f;
    p->pose.position.y = -15.108843f;
    p->pose.position.z = -265.34714f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = -0x400;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[0] = 0.111496f;
    p->pose.scale[1] = 0.111496f;
    p->pose.scale[2] = 0.111496f;
    p->pose.scale[3] = 1.0f;
}
