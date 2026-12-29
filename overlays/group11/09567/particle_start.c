#include "ffx/particle_step.h"
/* EE Battle-Effect Overlay: group 0x11, file 09567
 * Load base: 0x01B00000, .text: 0x01B01148..0x01B01D04
 *
 * Particle scene shell ("tt_scene"): ppp part start/run/free, a small timed-callback ring
 * (24-byte entries, 8-byte slots) and debug-print stubs.
 */
#include "shared/task/timed/timed_effect.h"
#include "shared/particle/particle_resource_bindings.h"

#include "shared/battle/resident_api.h"
#include "shared/battle/resident_globals.h"
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern Slot80 g_hit_parts[];
extern void *g_monster1_chr;
extern void *g_monster2_chr;
extern char g_msg_s1_hit_close[];
struct Chr;
void Ch_ElemGetPos(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out);
extern int g_hit_joint_ids[];
void Sg_PLightAllocate(int);
void Sg_PLightDefine(int idx, float x, float y, float z, float w, int a, int b, int c, int d);
extern int g_effect_frame;


int effect_debug_log(char *fmt, ...);

extern float g_hit_random_vecs[][4];

int effect_unused_stub_return_1(void)
{
    return 1;
}

void home_outside_part0_start(Slot80 *p)
{
    int index = p - g_hit_parts;
    int i;
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 0), 1);
    Ch_ElemGetPos(g_monster1_chr, g_hit_joint_ids[index], 0, (struct Vec4 *)&p->pose.position.x);
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[0] = 0.013197f;
    p->pose.scale[1] = 0.013197f;
    p->pose.scale[2] = 0.013197f;
    p->pose.scale[3] = 1.0f;
    for (i = 0; i < 11; i++) {
        g_hit_random_vecs[i][0] = ((float)(rand() & 0x7FFF) / 32767.0f) * 1000.0f;
        g_hit_random_vecs[i][1] = ((float)(rand() & 0x7FFF) / 32767.0f) * 1000.0f;
        g_hit_random_vecs[i][2] = ((float)(rand() & 0x7FFF) / 32767.0f) * 1000.0f;
        g_hit_random_vecs[i][3] = 1.0f;
    }
}

int home_outside_part0_update(Slot80 *p)
{
    int index = p - g_hit_parts;
    Ch_ElemGetPos(g_monster1_chr, g_hit_joint_ids[index], 0, (struct Vec4 *)&p->pose.position.x);
    pppSetMatrix(p);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    return _pppRunPart(p, PARTICLE_STEP_CALLBACKS) == 0;
}
int home_outside_part0_end(Slot80 *p)
{
    effect_debug_log(g_msg_s1_hit_close, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppAllFreePObject(p);
    return 1;
}

void home_outside_part1_start(Slot80 *p)
{
    float s;
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 1), 1);
    p->pose.position.x = 19.899818f;
    p->pose.position.y = -12.19992f;
    p->pose.position.z = 49.39981f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    s = (float)((double)((((float)(rand() & 0x7FFF) / 32767.0f) - 0.5f) * 2.0f) * 0.037697 + 0.037697);
    p->pose.scale[0] = s;
    p->pose.scale[1] = s;
    p->pose.scale[2] = s;
    p->pose.scale[3] = 1.0f;
    Sg_PLightAllocate(1);
    Sg_PLightDefine(0, 19.899818f, -12.19992f, 49.39981f, 1000.0f, 0xFF, 0, 0, 0);
    Ch_PLightSetEnable(g_monster2_chr, 1);
}
