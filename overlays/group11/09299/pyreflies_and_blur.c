/* EE battle-effect overlay 09299: byte-exact C.
 * .text 0x01B00A20..0x01B00F58 (9 functions).
 */
#include "shared/particle/looping_particle.h"
#include "shared/battle/effect_api.h"

extern int g_effect_frame;
extern void *g_monster4_chr;
extern char g_msg_s1_genko_init[];
extern char g_msg_s1_genko_close[];
extern char g_msg_s2_genko_init[];
extern char g_msg_s2_genko_close[];
extern char g_msg_s1_blur_init[];
extern char g_msg_s1_blur_close[];

int event_death_pyrefly1_init(Slot80 *p)
{
    effect_debug_log(g_msg_s1_genko_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 0), 1);
    SetPartPosition(p, -2.0f, -1.0f, -67.0f);
    SetPartAngles(p, 0, 0x71C, 0);
    SetPartScale(p, 0.105997f);
    return 1;
}

int event_death_pyrefly1_update(Slot80 *p)
{
    if (AtelGetEffectFlag(2) != 0) {
        SetPartPosition(p, 7.0f, 3.0f, -61.0f);
    }
    return RunPart(p);
}

int event_death_pyrefly1_close(Slot80 *p)
{
    effect_debug_log(g_msg_s1_genko_close, g_effect_frame);
    return FreePart(p);
}

int event_death_pyrefly2_init(Slot80 *p)
{
    effect_debug_log(g_msg_s2_genko_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 0), 1);
    SetPartPosition(p, 7.0f, 3.0f, -61.0f);
    SetPartAngles(p, 0, 0x71C, 0);
    SetPartScale(p, 0.105997f);
    return 1;
}

int event_death_pyrefly2_update(Slot80 *p)
{
    return RunPart(p);
}

int event_death_pyrefly2_close(Slot80 *p)
{
    effect_debug_log(g_msg_s2_genko_close, g_effect_frame);
    return FreePart(p);
}

int event_death_blur_init(Slot80 *p)
{
    effect_debug_log(g_msg_s1_blur_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 1), 1);
    SetPartPosition(p, 0.0f, 0.0f, 0.0f);
    SetPartAngles(p, 0, 0x1554, 0);
    SetPartScale(p, 0.0134f);
    return 1;
}

int event_death_blur_update(Slot80 *p)
{
    Ch_ElemGetPos(g_monster4_chr, 0x20, 0, (struct Vec4 *)&p->pose.position.x);
    return RunPart(p);
}

int event_death_blur_close(Slot80 *p)
{
    effect_debug_log(g_msg_s1_blur_close, g_effect_frame);
    return FreePart(p);
}
