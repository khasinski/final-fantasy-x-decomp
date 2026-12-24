#include "ffx/particle_step.h"
/* EE battle-effect overlay 09581: byte-exact C.
 * .text 0x01B007B0..0x01B00BD4, .rodata 0x01B012F8.
 */
#include "particle_runtime.h"

#include "ovl_resident.h"
#include "ovl_globals.h"
extern int g_pyreflies_slot_args[];
extern float g_pyreflies_part_positions[][4];
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern Slot80 g_pyreflies_parts[];
extern int g_effect_frame;
extern char g_msg_s1_shitai_init[];
extern char g_msg_s1_shitai_close[];


int effect_debug_log(char *fmt, ...);

int effect_unused_stub_return_1(void)
{
    return 1;
}

void home_pyreflies_lerp_origin(void)
{
    g_pyreflies_part_positions[0][0] = (float)((double)g_pyreflies_part_positions[0][0] + (double)(g_pyreflies_part_positions[1][0] - g_pyreflies_part_positions[0][0]) * 0.2);
    g_pyreflies_part_positions[0][1] = (float)((double)g_pyreflies_part_positions[0][1] + (double)(g_pyreflies_part_positions[1][1] - g_pyreflies_part_positions[0][1]) * 0.2);
    g_pyreflies_part_positions[0][2] = (float)((double)g_pyreflies_part_positions[0][2] + (double)(g_pyreflies_part_positions[1][2] - g_pyreflies_part_positions[0][2]) * 0.2);
}

void home_pyreflies_part_start(Slot80 *p)
{
    float s;
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 0), 1);
    p->pose.position.x = 0.0f;
    p->pose.position.y = 0.0f;
    p->pose.position.z = 0.0f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    s = ((float)(rand() & 0x7FFF) / 32767.0f) * (0.1f - 0.07f) + 0.07f;
    p->pose.scale[0] = s;
    p->pose.scale[1] = s;
    p->pose.scale[2] = s;
    p->pose.scale[3] = 1.0f;
}

int home_pyreflies_slot_start(int *arg)
{
    /* DEBT(PADDING): unused local matching original 0x80 stack frame. */
    float pad[16];
    int idx;
    (void)pad;
    effect_debug_log(g_msg_s1_shitai_init);
    idx = arg - g_pyreflies_slot_args;
    home_pyreflies_part_start(&g_pyreflies_parts[idx]);
    g_pyreflies_part_positions[idx][0] *= 10.0f;
    g_pyreflies_part_positions[idx][1] *= -10.0f;
    g_pyreflies_part_positions[idx][2] *= -10.0f;
    sceVu0CopyVector(&g_pyreflies_parts[idx].pose.position.x, g_pyreflies_part_positions[idx]);
    return 1;
}

int home_pyreflies_part_update(Slot80 *p)
{
    pppSetMatrix(p);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    if (_pppRunPart(p, PARTICLE_STEP_CALLBACKS) != 0) {
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppAllFreePObject(p);
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 0), 1);
    }
    return 1;
}

int home_pyreflies_slot_update(int *arg)
{
    int idx = arg - g_pyreflies_slot_args;
    home_pyreflies_part_update(&g_pyreflies_parts[idx]);
    return 1;
}

int home_pyreflies_slot_end(int *arg)
{
    int idx;
    effect_debug_log(g_msg_s1_shitai_close, g_effect_frame);
    idx = arg - g_pyreflies_slot_args;
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppAllFreePObject(&g_pyreflies_parts[idx]);
    return 1;
}
