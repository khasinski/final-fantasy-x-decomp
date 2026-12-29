#include "shared/particle/particle_resource_bindings.h"
#include "shared/particle/particle_slot_pose.h"
#include "ffx/particle_step.h"
#include "shared/battle/oef_overlay.h"

extern HeapMgr g_particle_heap_mgr;
extern PppPdt **g_particle_part_tbl;

void op_packet_add_ot_after_ppp(void *pkt, int qwc, int prio, int unused);

void scene_ppp_start_part(Slot80 *part, int id,
    float x, float y, float z, float rx, float ry, float rz,
    float sx, float sy, float sz)
{
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(part, 0x1000, g_particle_part_tbl[id], 1);
    SetSlotTransform(part, x, y, z, rx, ry, rz, sx, sy, sz);
}

void scene_ppp_step_part(Slot80 *part)
{
    if (part->slotIndex != 0) {
        pppSetMatrix(part);
        sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
        sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        if (_pppRunPart(part, PARTICLE_STEP_CALLBACKS) != 0) {
            part->slotIndex = 0;
        }
    }
}

#define SHARED_FN scene_screen_fade_in_draw
#include "screen_fade_in.inc.c"
#undef SHARED_FN

#define SHARED_FN scene_screen_flash_draw
#include "shared/draw/screen/screen_flash.inc.c"
#undef SHARED_FN
