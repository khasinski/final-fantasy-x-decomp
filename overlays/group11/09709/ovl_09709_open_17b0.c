#include "particle_step.h"
/* Battle-effect overlay 09709: 0x01B017B0..0x01B0197C */
#include "particle_runtime.h"

#include "ovl_resident.h"
#include "ovl_globals.h"
#include "externs.h"
extern float D_01B00630;
extern HeapCfg *D_01B00654;
extern HeapMgr D_01B00658;
extern char D_01B02620[];

int func_01B02170(char *, ...);
void func_01B01D08(void *, int, float (*)[4]);
void func_01B01E98(float (*)[4], float *);
void func_01B01E08(float (*)[4], float);

int func_01B017B0(Slot80 *p)
{
    func_01B02170(D_01B02620, D_01B00A90);
    D_006A3924 = &D_01B00658;
    func_00267658(p, 0x1000, D_01B00654->parts[4], 1);
    p->pose.position.x = 0.0f;
    p->pose.position.y = 0.0f;
    p->pose.position.z = 0.0f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.230594993f;
    p->pose.scale[3] = 1.0f;
    return 1;
}

int func_01B01860(Slot80 *p)
{
    float m0[4][4];
    float m1[4][4];
    float m2[4][4];
    float v[4];

    func_01B01D08(D_01B00A94, 7, m1);
    func_002DD0B0(v, m1[0]);
    v[1] = 0.0f;
    func_002DD998(v, v, -1.0f);
    func_01B01E98(m0, v);
    func_002DD0B0(m0[3], m1[3]);
    m0[3][1] = D_01B00630;
    func_01B01E08(m2, p->pose.scale[0]);
    func_002DCE38(m0, m0, m2);
    func_002DD0C0(D_006A3930, m0);
    func_002DCE38(D_006A39B0, D_006A3970, D_006A3930);
    func_002DCE38(D_006A3AB0, D_006A3A70, D_006A39B0);
    D_006A3924 = &D_01B00658;
    return func_00267FA0(p, PARTICLE_STEP_CALLBACKS) == 0;
}
