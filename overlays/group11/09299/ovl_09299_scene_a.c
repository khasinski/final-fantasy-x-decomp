#include "ffx/particle_step.h"
/* EE battle-effect overlay 09299: byte-exact C.
 * .text 0x01B00A20..0x01B00F58 (9 functions).
 */
#include "particle_runtime.h"

#include "ovl_resident.h"
#include "ovl_globals.h"
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern int g_effect_frame;
extern void *g_monster4_chr;
extern char g_msg_s1_genko_init[];
extern char g_msg_s1_genko_close[];
extern char g_msg_s2_genko_init[];
extern char g_msg_s2_genko_close[];
extern char g_msg_s1_blur_init[];
extern char g_msg_s1_blur_close[];


struct Chr;
void Ch_ElemGetPos(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out);

int effect_debug_log(char *fmt, ...);

int event_death_pyrefly1_init(Slot80 *p)
{
    effect_debug_log(g_msg_s1_genko_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 0), 1);
    p->pose.position.x = -2.0f;
    p->pose.position.y = -1.0f;
    p->pose.position.z = -67.0f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0x71C;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[0] = 0.105997f;
    p->pose.scale[1] = 0.105997f;
    p->pose.scale[2] = 0.105997f;
    p->pose.scale[3] = 1.0f;
    return 1;
}

int event_death_pyrefly1_update(Slot80 *p)
{
    if (AtelGetEffectFlag(2) != 0) {
        p->pose.position.x = 7.0f;
        p->pose.position.y = 3.0f;
        p->pose.position.z = -61.0f;
        p->pose.position.w = 1.0f;
    }
    pppSetMatrix(p);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    return _pppRunPart(p, PARTICLE_STEP_CALLBACKS) == 0;
}

int event_death_pyrefly1_close(Slot80 *p)
{
    effect_debug_log(g_msg_s1_genko_close, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppAllFreePObject(p);
    return 1;
}

int event_death_pyrefly2_init(Slot80 *p)
{
    effect_debug_log(g_msg_s2_genko_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 0), 1);
    p->pose.position.x = 7.0f;
    p->pose.position.y = 3.0f;
    p->pose.position.z = -61.0f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0x71C;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[0] = 0.105997f;
    p->pose.scale[1] = 0.105997f;
    p->pose.scale[2] = 0.105997f;
    p->pose.scale[3] = 1.0f;
    return 1;
}

int event_death_pyrefly2_update(Slot80 *p)
{
    pppSetMatrix(p);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    return _pppRunPart(p, PARTICLE_STEP_CALLBACKS) == 0;
}

int event_death_pyrefly2_close(Slot80 *p)
{
    effect_debug_log(g_msg_s2_genko_close, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppAllFreePObject(p);
    return 1;
}

int event_death_blur_init(Slot80 *p)
{
    effect_debug_log(g_msg_s1_blur_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 1), 1);
    p->pose.position.x = 0.0f;
    p->pose.position.y = 0.0f;
    p->pose.position.z = 0.0f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0x1554;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[0] = 0.0134f;
    p->pose.scale[1] = 0.0134f;
    p->pose.scale[2] = 0.0134f;
    p->pose.scale[3] = 1.0f;
    return 1;
}

int event_death_blur_update(Slot80 *p)
{
    Ch_ElemGetPos(g_monster4_chr, 0x20, 0, (struct Vec4 *)&p->pose.position.x);
    pppSetMatrix(p);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    return _pppRunPart(p, PARTICLE_STEP_CALLBACKS) == 0;
}

int event_death_blur_close(Slot80 *p)
{
    effect_debug_log(g_msg_s1_blur_close, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppAllFreePObject(p);
    return 1;
}
