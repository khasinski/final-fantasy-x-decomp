#include "particle_runtime.h"
#include "ffx/particle_step.h"
#include "oef_overlay.h"

extern HeapMgr g_particle_heap_mgr;
extern PppPdt **g_particle_part_tbl;

void op_packet_add_ot_after_ppp(void *pkt, int qwc, int prio, int unused);

void scene_ppp_start_part(Slot80 *part, int id,
    float x, float y, float z, float rx, float ry, float rz,
    float sx, float sy, float sz)
{
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(part, 0x1000, g_particle_part_tbl[id], 1);
    part->pose.angles[0] = (int)rx;
    part->pose.angles[1] = (int)ry;
    part->pose.position.x = x;
    part->pose.angles[2] = (int)rz;
    part->pose.position.y = y;
    part->pose.position.z = z;
    part->pose.scale[0] = sx;
    part->pose.scale[1] = sy;
    part->pose.scale[2] = sz;
    part->pose.position.w = 1.0f;
    part->slotIndex = 1;
    part->pose.angles[3] = 1;
    part->pose.scale[3] = 1.0f;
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
#include "shared/func_01B047B8_09559.inc.c"
#undef SHARED_FN

#define SHARED_FN scene_screen_flash_draw
#include "shared/func_01B048A8_09559.inc.c"
#undef SHARED_FN
