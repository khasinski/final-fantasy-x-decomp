/* EE Battle-Effect Overlay: group 0x11, file 09541
 * .text: 0x01B005E8..0x01B008C4 (4 functions).
 */
#include "particle_runtime.h"
#include "ovl_resident.h"
#include "externs.h"

extern float D_01B003B8;
extern HeapCfg *D_01B003D8;
extern HeapMgr D_01B003E0;
extern float D_01B004A0[4];
extern char D_01B022B8[];
extern char D_01B022D0[];
extern char D_01B022E8[];

extern void func_01B010B8(const char *, int);
extern void func_01B01438(float *, int, int);
extern void func_01B01FA0(float *, float);
extern int Ch_SetCalcNorm(void *, int);
extern void Sg_PLightAllocate(int);
extern void Sg_PLightDefine(int, int, int, int, int, float, float, float, float);

int bevelle_transform_lights_start(void)
{
    int i;

    func_01B010B8(D_01B022B8, D_01B00490);
    D_01B004A0[0] = -7.69987011f;
    D_01B004A0[1] = -86.8999557f;
    D_01B004A0[2] = 57.1000443f;
    D_01B004A0[3] = 1.0f;
    Sg_PLightAllocate(3);
    for (i = 0; i < 3; i++) {
        Sg_PLightDefine(i, 0xFF, 0xFF, 0xFF, i, D_01B004A0[0], D_01B004A0[1], D_01B004A0[2], D_01B003B8);
    }
    Ch_PLightSetEnable(D_01B00494, 7);
    Ch_SetCalcNorm(D_01B00494, 1);
    return 1;
}

int bevelle_transform_lights_update(void)
{
    int i;

    func_01B01438(D_01B004A0, 0, 0);
    for (i = 0; i < 3; i++) {
        Sg_PLightDefine(i, 0xFF, 0xFF, 0xFF, i, D_01B004A0[0], D_01B004A0[1], D_01B004A0[2], D_01B003B8);
    }
    func_01B01FA0(D_01B004A0, D_01B003B8);
    return 1;
}

int bevelle_transform_lights_end(void)
{
    func_01B010B8(D_01B022D0, D_01B00490);
    Ch_SetCalcNorm(D_01B00494, 0);
    Ch_PLightSetEnable(D_01B00494, 0);
    Sg_PLightDispose();
    return 1;
}

int bevelle_transform_part0_start(Slot80 *o)
{
    func_01B010B8(D_01B022E8, D_01B00490);
    g_PppCurrentHeapMgr = &D_01B003E0;
    _pppStartPart(o, 0x1000, PARTICLE_PART(D_01B003D8->parts, 0), 1);
    o->pose.position.x = -13.0f;
    o->pose.position.y = -81.0f;
    o->pose.position.z = 49.0f;
    o->pose.position.w = 1.0f;
    o->pose.angles[0] = 0;
    o->pose.angles[1] = 0x2000;
    o->pose.angles[2] = 0;
    o->pose.angles[3] = 1;
    o->pose.scale[0] = 0.175595999f;
    o->pose.scale[1] = 0.175595999f;
    o->pose.scale[2] = 0.175595999f;
    o->pose.scale[3] = 1.0f;
    return 1;
}
