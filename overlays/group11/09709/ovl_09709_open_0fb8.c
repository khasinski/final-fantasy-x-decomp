#include "particle_step.h"
/* Battle-effect overlay 09709: 0x01B00FB8..0x01B01160 */
#include "particle_runtime.h"

#include "ovl_resident.h"
extern float D_01B0061C;
extern HeapCfg *D_01B00654;
extern HeapMgr D_01B00658;
extern int D_01B00A90;
struct Chr;
extern struct Chr *D_01B00A94;
extern char D_01B02568[];

int func_01B02170(char *, ...);
void func_01B00BB8(float (*)[4], void *, int, float, float);

#define SHARED_FN func_01B00FB8
#define SHARED_S1 func_01B02170
#define SHARED_S2 D_01B02568
#define SHARED_S3 D_01B00A90
#define SHARED_S4 D_01B00658
#define SHARED_S5 D_01B00654
#include "shared/func_01B01378_09708.inc.c"
#include "ovl_globals.h"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4
#undef SHARED_S5

int func_01B01068(Slot80 *p)
{
    float m[4][4];

    func_01B00BB8(m, D_01B00A94, 0x74, D_01B0061C, p->pose.scale[0]);
    func_002DD0C0(D_006A3930, m);
    func_002DCE38(D_006A39B0, D_006A3970, D_006A3930);
    func_002DCE38(D_006A3AB0, D_006A3A70, D_006A39B0);
    D_006A3924 = &D_01B00658;
    if (func_00267FA0(p, PARTICLE_STEP_CALLBACKS) != 0) {
        D_006A3924 = &D_01B00658;
        func_00267530(p);
        D_006A3924 = &D_01B00658;
        func_00267658(p, 0x1000, D_01B00654->parts[5], 1);
    }
    return 1;
}
