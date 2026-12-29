#include "ffx/particle_step.h"
#include "common.h"

#include "shared/battle/resident_api.h"
#include "shared/battle/resident_globals.h"
#include "doom_scene_state.h"
extern u8 g_particle_heap_mgr[];
extern float g_reaper_pos[4];
extern float g_target_root_pos[4];

extern void mtx_make_scale_uniform(void *, float);
extern void mtx_look_dir(void *, void *);
struct PppMngFull;
extern int _pppRunPart(struct PppMngFull *, int);

int doom_finger_beam_part0_update(struct PppMngFull *slot)
{
    float look_mtx[4][4];
    float scale_mtx[4][4];
    float beam_pos[4];
    float dir[4];

    sceVu0CopyVector(beam_pos, g_reaper_pos);
    beam_pos[1] = g_reaper_pos[1] + g_finger_beam_offset_y * g_reaper_scale;
    sceVu0UnitMatrix(look_mtx);
    mtx_make_scale_uniform(scale_mtx, g_finger_beam_scale * g_reaper_scale);
    sceVu0SubVector(dir, g_target_root_pos, g_reaper_pos);
    dir[1] = 0.0f;
    mtx_look_dir(look_mtx, dir);
    sceVu0TransMatrix(look_mtx, look_mtx, beam_pos);
    sceVu0MulMatrix(g_pppWorldMatrix, look_mtx, scale_mtx);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = g_particle_heap_mgr;
    return _pppRunPart(slot, PARTICLE_STEP_CALLBACKS) == 0;
}
