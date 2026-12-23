#include "particle_step.h"
#include "particle_runtime.h"

#include "ovl_resident.h"
extern float D_01B007D0;
extern HeapCfg *D_01B00800;
extern HeapMgr D_01B00808;
extern int D_01B012C0;
extern int D_01B012C8;
extern char D_01B04C40[];

extern u8 g_pppWorldMatrix;
extern u8 g_pppCameraMatrix;
extern u8 g_pppWorldViewMatrix;
extern u8 g_pppScreenMatrix;
extern u8 g_pppWorldScreenMatrix;

extern void mtx_make_scale_uniform(void *, float);
extern int func_01B03970(char *, ...);
extern void func_01B04860(void *, float);

int macalania_spring3_swimmove_init(Slot80 *p)
{
    func_01B03970(D_01B04C40, D_01B012C0);
    g_PppCurrentHeapMgr = &D_01B00808;
    _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B00800->parts, 4), 1);
    p->pose.position.x = 0.0f;
    p->pose.position.y = 0.0f;
    p->pose.position.z = 0.0f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.2059500068f;
    p->pose.scale[3] = 1.0f;
    return 1;
}

#define SHARED_FN macalania_spring3_swimmove_update
#define SHARED_S1 D_01B007D0
#include "shared/func_01B01F78_09710.inc.c"
#undef SHARED_FN
#undef SHARED_S1
