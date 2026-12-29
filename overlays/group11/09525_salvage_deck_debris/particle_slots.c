#include "shared/particle/particle_resource_bindings.h"
#include "shared/particle/particle_slot_pose.h"
#include "ffx/particle_step.h"
#include "shared/battle/oef_overlay.h"
#include "debug_input.h"

extern int g_cue_done;
extern int g_ready_sent;
extern HeapMgr g_particle_heap_mgr;
extern HeapCfg g_particle_cfg_data;

extern void sceVu0CopyMatrix(void *, void *);

int salvage_sin_ready_check(void)
{
    if (g_cue_done == 0) {
        if (op_et_cue_busy_check(g_effect_id) != 0) {
            return 0;
        }
        g_cue_done++;
    }
    if (g_ready_sent == 0) {
        g_ready_sent = 1;
        MsEffectReady(g_effect_id, 0);
    }
    if (g_motion_ready == 0) {
        if (MsEffectMotionLevel(g_effect_id) <= 0) {
            return 0;
        }
        g_motion_ready++;
    }
    return 0;
}

void particle_slot_start_transform(Slot80 *o, int id,
    float x, float y, float z, float rx, float ry, float rz,
    float sx, float sy, float sz)
{
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(o, 0x1000, PARTICLE_PART(g_particle_cfg_data.parts, id), 1);
    SetSlotTransform(o, x, y, z, rx, ry, rz, sx, sy, sz);
}

void particle_slot_update_active(Slot80 *o)
{
    if (o->slotIndex != 0) {
        pppSetMatrix(o);
        sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
        sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        if (_pppRunPart(o, PARTICLE_STEP_CALLBACKS) != 0) {
            o->slotIndex = 0;
        }
    }
}

void salvage_sin_step_part_world(Slot80 *o)
{
    pppSetMatrix(o);
    sceVu0CopyMatrix(g_pppWorldViewMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    if (_pppRunPart(o, PARTICLE_STEP_CALLBACKS) != 0) {
        o->slotIndex = 0;
    }
}
