#include "particle_runtime.h"
#include "ffx/particle_step.h"
#include "oef_overlay.h"
#include "externs.h"

extern int D_01B00578;
extern int D_01B0057C;
extern HeapMgr D_01B06270;
extern HeapCfg D_01B06360;

extern void sceVu0CopyMatrix(void *, void *);

int salvage_sin_ready_check(void)
{
    if (D_01B00578 == 0) {
        if (op_et_cue_busy_check(D_01B057E0) != 0) {
            return 0;
        }
        D_01B00578++;
    }
    if (D_01B0057C == 0) {
        D_01B0057C = 1;
        MsEffectReady(D_01B057E0, 0);
    }
    if (D_01B00580 == 0) {
        if (MsEffectMotionLevel(D_01B057E0) <= 0) {
            return 0;
        }
        D_01B00580++;
    }
    return 0;
}

void particle_slot_start_transform(Slot80 *o, int id,
    float x, float y, float z, float rx, float ry, float rz,
    float sx, float sy, float sz)
{
    g_PppCurrentHeapMgr = &D_01B06270;
    _pppStartPart(o, 0x1000, PARTICLE_PART(D_01B06360.parts, id), 1);
    o->pose.angles[0] = (int)rx;
    o->pose.angles[1] = (int)ry;
    o->pose.position.x = x;
    o->pose.angles[2] = (int)rz;
    o->pose.position.y = y;
    o->pose.position.z = z;
    o->pose.scale[0] = sx;
    o->pose.scale[1] = sy;
    o->pose.scale[2] = sz;
    o->pose.position.w = 1.0f;
    o->slotIndex = 1;
    o->pose.angles[3] = 1;
    o->pose.scale[3] = 1.0f;
}

void particle_slot_update_active(Slot80 *o)
{
    if (o->slotIndex != 0) {
        pppSetMatrix(o);
        sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
        sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
        g_PppCurrentHeapMgr = &D_01B06270;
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
    g_PppCurrentHeapMgr = &D_01B06270;
    if (_pppRunPart(o, PARTICLE_STEP_CALLBACKS) != 0) {
        o->slotIndex = 0;
    }
}
