#include "shared/particle/looping_particle.h"
/* EE Battle-Effect Overlay: group 0x11, file 09089
 * .text: 0x01B01530..0x01B01808 (2 functions).
 */
extern float g_tear_bone_offset[];
extern float g_tear_bone_index;
extern float g_tear_rot_x;
extern int g_effect_frame;
extern void *g_yuna_chr;
extern float g_tear_mtx[];
extern char g_msg_s1_tear_init[];

extern void chr_get_elem_mtx_normalized(void *, int, float *);
extern void mtx_make_scale_uniform(float *, float);
extern int effect_debug_log(char *, ...);
extern void func_01B02430(float *, int, float *, int, float, float);

int spring_tear_init(Slot80 *o)
{
    float m0[16];
    float m1[16];

    effect_debug_log(g_msg_s1_tear_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(o, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 1), 1);
    SetPartPosition(o, -33.2944336f, -1.60089302f, -17.7085419f);
    SetPartAngles(o, 0, -0x728B, 0);
    SetPartScale(o, 0.00925000012f);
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
    return RunLoopingPart(o, 1);
}
