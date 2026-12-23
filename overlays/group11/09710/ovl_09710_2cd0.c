#include "particle_step.h"
#include "particle_runtime.h"

#include "ovl_resident.h"
extern float D_01B007B8;
extern float D_01B007BC;
extern HeapCfg *D_01B00800;
extern HeapMgr D_01B00808;
extern Slot80 D_01B01140[];
extern int D_01B012C0;
extern int D_01B012C4;
extern int D_01B012C8;
extern char D_01B04D60[];

extern u8 g_pppWorldMatrix;
extern u8 g_pppCameraMatrix;
extern u8 g_pppWorldViewMatrix;
extern u8 g_pppScreenMatrix;
extern u8 g_pppWorldScreenMatrix;

extern void lake_build_surface_mtx_bone3(void *, int, float, float);
extern int func_01B03970(char *, ...);

int macalania_spring3_s3_ripple_init(Slot80 *p)
{
    func_01B03970(D_01B04D60, D_01B012C0);
    g_PppCurrentHeapMgr = &D_01B00808;
    _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B00800->parts, 13), 1);
    p->pose.position.x = 0.0f;
    p->pose.position.y = 0.0f;
    p->pose.position.z = 0.0f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.07624399662f;
    p->pose.scale[3] = 1.0f;
    return 1;
}

#define SHARED_FN macalania_spring3_s3_ripple_update
#define SHARED_S1 D_01B01140
#include "shared/func_01B02518_09710.inc.c"
#undef SHARED_FN
#undef SHARED_S1
