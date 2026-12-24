#include "particle_runtime.h"
#include "ffx/particle_step.h"
#include "oef_overlay.h"

extern HeapMgr g_particle_heap_mgr;
extern HeapCfg g_particle_cfg_data;
extern void sceVu0CopyMatrix(void *, void *);

void particle_slot_start_transform(Slot80 *o, int id,
    float x, float y, float z, float rx, float ry, float rz,
    float sx, float sy, float sz)
{
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(o, 0x1000, PARTICLE_PART(g_particle_cfg_data.parts, id), 1);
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
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        if (_pppRunPart(o, PARTICLE_STEP_CALLBACKS) != 0) {
            o->slotIndex = 0;
        }
    }
}

void particle_slot_update_view_space(Slot80 *o)
{
    pppSetMatrix(o);
    sceVu0CopyMatrix(g_pppWorldViewMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    if (_pppRunPart(o, PARTICLE_STEP_CALLBACKS) != 0) {
        o->slotIndex = 0;
    }
}

void effect_cue_tex_clut_all(void *res)
{
    op_oef2_set2(res);
    op_oef2_tex_clut_cue_multi(res, 0, 1000, 0x100);
}
