/* Battle-effect overlay 09584: 0x01B01630..0x01B01850 */
#include "particle_runtime.h"

extern HeapCfg *D_01B00920;
extern HeapMgr D_01B00928;
extern Slot80 D_01B00A60[];
extern int D_01B00D60;
extern char D_01B02810[];

int func_01B023F0(char *, ...);

int seymour_pyrefly_swarm_init(Slot80 *p)
{
    int idx;

    func_01B023F0(D_01B02810, D_01B00D60);
    idx = p - D_01B00A60;
    if (idx != 3) {
        g_PppCurrentHeapMgr = &D_01B00928;
        _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B00920->parts, 0), 1);
    } else {
        g_PppCurrentHeapMgr = &D_01B00928;
        _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B00920->parts, 1), 1);
    }
    switch (idx) {
    case 0:
        p->pose.position.x = -12.4999285f;
        p->pose.position.y = -10.3998365f;
        p->pose.position.z = 156.296341f;
        p->pose.position.w = 1.0f;
        p->pose.angles[0] = 0;
        p->pose.angles[1] = 0;
        p->pose.angles[2] = 0;
        p->pose.angles[3] = 1;
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.075000003f;
        p->pose.scale[3] = 1.0f;
        break;
    case 1:
        p->pose.position.x = -8.49997425f;
        p->pose.position.y = -8.79989529f;
        p->pose.position.z = 142.999985f;
        p->pose.position.w = 1.0f;
        p->pose.angles[0] = 0;
        p->pose.angles[1] = 0;
        p->pose.angles[2] = 0;
        p->pose.angles[3] = 1;
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.0689989999f;
        p->pose.scale[3] = 1.0f;
        break;
    case 2:
        p->pose.position.x = 5.099998f;
        p->pose.position.y = -11.0999784f;
        p->pose.position.z = 155.699844f;
        p->pose.position.w = 1.0f;
        p->pose.angles[0] = 0;
        p->pose.angles[1] = 0;
        p->pose.angles[2] = 0;
        p->pose.angles[3] = 1;
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.0869999975f;
        p->pose.scale[3] = 1.0f;
        break;
    case 3:
        p->pose.position.x = -13.6999884f;
        p->pose.position.y = 1.30000198f;
        p->pose.position.z = 132.498993f;
        p->pose.position.w = 1.0f;
        p->pose.angles[0] = 0;
        p->pose.angles[1] = 0;
        p->pose.angles[2] = 0;
        p->pose.angles[3] = 1;
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.0915959999f;
        p->pose.scale[3] = 1.0f;
        break;
    }
    return 1;
}
