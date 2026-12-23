#include "particle_step.h"
/* EE Battle-Effect Overlay: group 0x11, file 09089 (shared with 09710)
 * .text: 0x01B00ED8..0x01B01004 (1 function).
 */
#include "particle_runtime.h"

#include "ovl_resident.h"
#include "ovl_globals.h"
extern float D_01B005D0;
extern float D_01B005D4;
extern HeapCfg *D_01B005F4;
extern HeapMgr D_01B005F8;
extern Slot80 D_01B007B0[];
extern void *D_01B008B4;
extern void *D_01B008B8;

extern void lake_build_surface_mtx_bone3(float *, void *, float, float);

int spring_hamon2_update(Slot80 *o)
{
    float mtx[16];

    if (o - D_01B007B0 == 0) {
        lake_build_surface_mtx_bone3(mtx, D_01B008B8, D_01B005D0, o->pose.scale[0]);
    } else {
        lake_build_surface_mtx_bone3(mtx, D_01B008B4, D_01B005D4, o->pose.scale[0]);
    }
    sceVu0CopyMatrix(g_pppWorldMatrix, mtx);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &D_01B005F8;
    if (_pppRunPart(o, PARTICLE_STEP_CALLBACKS) != 0) {
        g_PppCurrentHeapMgr = &D_01B005F8;
        _pppAllFreePObject(o);
        g_PppCurrentHeapMgr = &D_01B005F8;
        _pppStartPart(o, 0x1000, PARTICLE_PART(D_01B005F4->parts, 13), 1);
    }
    return 1;
}
