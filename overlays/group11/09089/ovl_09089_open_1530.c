#include "particle_step.h"
/* EE Battle-Effect Overlay: group 0x11, file 09089
 * .text: 0x01B01530..0x01B01808 (2 functions).
 */
#include "particle_runtime.h"

#include "ovl_resident.h"
#include "ovl_globals.h"
extern float g_tear_bone_offset[];
extern float g_tear_bone_index;
extern float g_tear_rot_x;
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern int g_effect_frame;
extern void *g_yuna_chr;
extern float g_tear_mtx[];
extern char g_msg_s1_tear_init[];

extern void chr_get_elem_mtx_normalized(void *, int, float *);
extern void mtx_make_scale_uniform(float *, float);
extern void effect_debug_log(const char *, int);
extern void func_01B02430(float *, int, float *, int, float, float);

int spring_tear_init(Slot80 *o)
{
    float m0[16];
    float m1[16];

    effect_debug_log(g_msg_s1_tear_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(o, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 1), 1);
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
    sceVu0CopyMatrix(g_tear_mtx, m1);
    sceVu0CopyVector(&g_tear_mtx[12], &o->pose.position.x);
    return 1;
}

int spring_tear_update(Slot80 *o)
{
    float m0[16];
    float m1[16];
    float m2[16];
    float v[4];
    float m3[16];

    func_01B02430(g_tear_bone_offset, 0, &o->pose.scale[0], 1, 0.25f, 9.99999975e-06f);
    chr_get_elem_mtx_normalized(g_yuna_chr, (int)g_tear_bone_index, m0);
    sceVu0CopyMatrix(g_tear_mtx, m0);
    sceVu0UnitMatrix(m3);
    sceVu0RotMatrixX(m3, m3, g_tear_rot_x);
    sceVu0MulMatrix(g_tear_mtx, m0, m3);
    sceVu0ApplyMatrix(v, m0, g_tear_bone_offset);
    sceVu0CopyVector(&g_tear_mtx[12], v);
    mtx_make_scale_uniform(m2, o->pose.scale[0]);
    sceVu0MulMatrix(m1, g_tear_mtx, m2);
    sceVu0CopyMatrix(g_pppWorldMatrix, m1);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    if (_pppRunPart(o, PARTICLE_STEP_CALLBACKS) != 0) {
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppAllFreePObject(o);
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppStartPart(o, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 1), 1);
    }
    return 1;
}
