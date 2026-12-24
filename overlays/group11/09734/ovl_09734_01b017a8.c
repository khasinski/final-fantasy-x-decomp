#include "ffx/particle_step.h"
#include "common.h"

#include "ovl_resident.h"
#include "ovl_globals.h"
#include "externs.h"
extern float g_reaper_pos[4];
extern float g_target_root_pos[4];

extern void mtx_make_scale_uniform(void *, float);
extern void mtx_look_dir(void *, void *);
struct PppMngFull;
extern int _pppRunPart(struct PppMngFull *, int);

int doom_finger_beam_part0_update(struct PppMngFull *a0)
{
    float m0[4][4];
    float m1[4][4];
    float v0[4];
    float v1[4];

    sceVu0CopyVector(v0, g_reaper_pos);
    v0[1] = g_reaper_pos[1] + g_finger_beam_offset_y * g_reaper_scale;
    sceVu0UnitMatrix(m0);
    mtx_make_scale_uniform(m1, g_finger_beam_scale * g_reaper_scale);
    sceVu0SubVector(v1, g_target_root_pos, g_reaper_pos);
    v1[1] = 0.0f;
    mtx_look_dir(m0, v1);
    sceVu0TransMatrix(m0, m0, v0);
    sceVu0MulMatrix(g_pppWorldMatrix, m0, m1);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = D_01B00800;
    return _pppRunPart(a0, PARTICLE_STEP_CALLBACKS) == 0;
}
