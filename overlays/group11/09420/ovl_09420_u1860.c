#include "particle_step.h"
#include "particle_runtime.h"

#include "ovl_resident.h"
#include "ovl_globals.h"

extern float D_01B00790[2][2][4];
extern HeapCfg *D_01B00878;
extern HeapMgr D_01B00880;
extern Slot80 D_01B01030[];
extern int D_01B01258;
extern int D_01B01590;
extern char D_01B04478[];

int func_01B03858(char *, ...);

int geosgano_swimsplash_init(Slot80 *p)
{
    func_01B03858(D_01B04478, D_01B01258);
    if (p - D_01B01030 == 0) {
        g_PppCurrentHeapMgr = &D_01B00880;
        _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B00878->parts, 15), 1);
        p->pose.position.x = -155.0405579f;
        p->pose.position.y = -121.0739441f;
        p->pose.position.z = 146.0440063f;
        p->pose.position.w = 0.0f;
        p->pose.angles[0] = 0;
        p->pose.angles[1] = 0x7183;
        p->pose.angles[2] = 0;
        p->pose.angles[3] = 1;
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.1104919985f;
        p->pose.scale[3] = 1.0f;
    } else {
        g_PppCurrentHeapMgr = &D_01B00880;
        _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B00878->parts, 16), 1);
        p->pose.position.x = -159.4998474f;
        p->pose.position.y = -121.0054626f;
        p->pose.position.z = 137.3176575f;
        p->pose.position.w = 0.0f;
        p->pose.angles[0] = 0;
        p->pose.angles[1] = 0x6A24;
        p->pose.angles[2] = 0;
        p->pose.angles[3] = 1;
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.1003910005f;
        p->pose.scale[3] = 1.0f;
    }
    return 1;
}

int geosgano_swimsplash_update(Slot80 *p)
{
    float diff[4];
    float scaled[4];
    float t = (float)(D_01B01590 - 0x10A) / 51.0f;

    if (p - D_01B01030 == 0) {
        sceVu0SubVector(diff, D_01B00790[0][1], D_01B00790[0][0]);
        sceVu0ScaleVectorXYZ(scaled, diff, t);
        sceVu0AddVector(&p->pose.position.x, D_01B00790[0][0], scaled);
    } else {
        sceVu0SubVector(diff, D_01B00790[1][1], D_01B00790[1][0]);
        sceVu0ScaleVectorXYZ(scaled, diff, t);
        sceVu0AddVector(&p->pose.position.x, D_01B00790[1][0], scaled);
    }
    pppSetMatrix(p);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &D_01B00880;
    return _pppRunPart(p, PARTICLE_STEP_CALLBACKS) == 0;
}
