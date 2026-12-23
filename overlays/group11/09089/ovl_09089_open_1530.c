#include "particle_step.h"
/* EE Battle-Effect Overlay: group 0x11, file 09089
 * .text: 0x01B01530..0x01B01808 (2 functions).
 */
#include "particle_runtime.h"

#include "ovl_resident.h"
#include "ovl_globals.h"
extern float D_01B00540[];
extern float D_01B005C8;
extern float D_01B005CC;
extern HeapCfg *D_01B005F4;
extern HeapMgr D_01B005F8;
extern int D_01B008B0;
extern void *D_01B008B4;
extern float D_01B008C0[];
extern char D_01B02BF0[];

extern void chr_get_elem_mtx_normalized(void *, int, float *);
extern void mtx_make_scale_uniform(float *, float);
extern void func_01B020A0(const char *, int);
extern void func_01B02430(float *, int, float *, int, float, float);

int spring_tear_init(Slot80 *o)
{
    float m0[16];
    float m1[16];

    func_01B020A0(D_01B02BF0, D_01B008B0);
    g_PppCurrentHeapMgr = &D_01B005F8;
    _pppStartPart(o, 0x1000, PARTICLE_PART(D_01B005F4->parts, 1), 1);
    o->pose.position.x = -33.2944336f;
    o->pose.position.y = -1.60089302f;
    o->pose.position.z = -17.7085419f;
    o->pose.position.w = 1.0f;
    o->pose.angles[0] = 0;
    o->pose.angles[1] = -0x728B;
    o->pose.angles[2] = 0;
    o->pose.angles[3] = 1;
    o->pose.scale[0] = 0.00925000012f;
    o->pose.scale[1] = 0.00925000012f;
    o->pose.scale[2] = 0.00925000012f;
    o->pose.scale[3] = 1.0f;
    MsCopyCameraMatrix(m0);
    sceVu0InversMatrix(m1, m0);
    sceVu0CopyMatrix(D_01B008C0, m1);
    sceVu0CopyVector(&D_01B008C0[12], &o->pose.position.x);
    return 1;
}

int spring_tear_update(Slot80 *o)
{
    float m0[16];
    float m1[16];
    float m2[16];
    float v[4];
    float m3[16];

    func_01B02430(D_01B00540, 0, &o->pose.scale[0], 1, 0.25f, 9.99999975e-06f);
    chr_get_elem_mtx_normalized(D_01B008B4, (int)D_01B005C8, m0);
    sceVu0CopyMatrix(D_01B008C0, m0);
    sceVu0UnitMatrix(m3);
    sceVu0RotMatrixX(m3, m3, D_01B005CC);
    sceVu0MulMatrix(D_01B008C0, m0, m3);
    sceVu0ApplyMatrix(v, m0, D_01B00540);
    sceVu0CopyVector(&D_01B008C0[12], v);
    mtx_make_scale_uniform(m2, o->pose.scale[0]);
    sceVu0MulMatrix(m1, D_01B008C0, m2);
    sceVu0CopyMatrix(g_pppWorldMatrix, m1);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &D_01B005F8;
    if (_pppRunPart(o, PARTICLE_STEP_CALLBACKS) != 0) {
        g_PppCurrentHeapMgr = &D_01B005F8;
        _pppAllFreePObject(o);
        g_PppCurrentHeapMgr = &D_01B005F8;
        _pppStartPart(o, 0x1000, PARTICLE_PART(D_01B005F4->parts, 1), 1);
    }
    return 1;
}
