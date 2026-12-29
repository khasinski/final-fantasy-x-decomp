/* Effect 09531: sets up an event effect that no battle command uses, and holds its splash. The splash (effect flag 1)
 * moves at a fixed height in one fixed direction and gets faster and larger every frame. Flag 0 plays a heading
 * effect at a fixed place, and flag 2 ends the effect; timed_scene_update.c reads these flags every frame. The event
 * script sets them. */
#include "ffx/particle_step.h"
/* EE battle-effect overlay 09531: byte-exact C.
 * .text 0x01B00A40..0x01B00E74 (4 functions).
 */
#include "ffx/oef2.h"
#include "shared/task/timed/timed_effect.h"
#include "shared/particle/particle_resource_bindings.h"

#include "shared/battle/resident_api.h"
#include "shared/battle/resident_globals.h"
#include "wake_frame.h"
extern T6_PrOps g_particle_prop_ops[];
extern TtEnt g_s0_effect_timeline[];
extern TtEnt g_s1_effect_timeline[];
extern float g_splash_dir[4];
extern void *g_tidus_chr;
extern void *g_effect_oef2;
extern u8 *g_particle_heap_buf;
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern Slot80 g_effect_part;
extern TtRing g_s1_tt_scene;
extern TtRing g_s0_tt_scene;
extern float g_splash_scale;
extern float g_splash_pos[4];
extern float g_splash_speed;
extern char g_msg_s1_splash_init[];
extern char g_msg_s1_splash_close[];
extern char g_msg_op_effect_init[];
extern char g_msg_pc_tidus[];
extern char g_msg_ball_hd[];
extern u8 g_effect_oef2_data[];
extern u8 g_work_mem[];


void *AtelGetCharHandleFromBindPC2(int a);

float vec3_normalize_len(float *v);
int effect_debug_log(char *fmt, ...);
void effect_debug_error(char *fmt, ...);
void timed_effect_ring_init(TtRing *r, TtEnt *tbl, int n);

int besaid_swim_wake_start(void)
{
    effect_debug_log(g_msg_s1_splash_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(&g_effect_part, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 0), 1);
    g_effect_part.pose.position.x = 0.0f;
    g_effect_part.pose.position.y = 0.0f;
    g_effect_part.pose.position.z = 0.0f;
    g_effect_part.pose.position.w = 1.0f;
    g_effect_part.pose.angles[0] = 0;
    g_effect_part.pose.angles[1] = 0x8000;
    g_effect_part.pose.angles[2] = 0;
    g_effect_part.pose.angles[3] = 1;
    g_splash_scale = 0.7f;
    g_splash_pos[0] = -206.43983f;
    g_splash_pos[1] = -6.149711f;
    g_splash_pos[2] = -87.749146f;
    g_splash_pos[3] = 0.0f;
    vec3_normalize_len(g_splash_dir);
    g_splash_speed = 5.0f;
    return 1;
}

int besaid_swim_wake_update(void)
{
    float s;
    g_splash_pos[0] += g_splash_dir[0] * g_splash_speed;
    g_splash_pos[2] += g_splash_dir[2] * g_splash_speed;
    g_splash_speed += 0.4f;
    g_effect_part.pose.position.x = g_splash_pos[0];
    g_effect_part.pose.position.z = g_splash_pos[2];
    g_effect_part.pose.position.y = -3.0f;
    g_splash_scale += 0.051999997f;
    s = g_splash_scale * 0.03125f;
    g_effect_part.pose.scale[0] = s;
    g_effect_part.pose.scale[1] = s;
    g_effect_part.pose.scale[2] = s;
    g_effect_part.pose.scale[3] = 1.0f;
    pppSetMatrix(&g_effect_part);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    if (_pppRunPart(&g_effect_part, PARTICLE_STEP_CALLBACKS) != 0) {
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppAllFreePObject(&g_effect_part);
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppStartPart(&g_effect_part, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 0), 1);
    }
    return 1;
}

int besaid_swim_wake_end(void)
{
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppAllFreePObject(&g_effect_part);
    effect_debug_log(g_msg_s1_splash_close, g_effect_frame);
    return 1;
}

int effect_unused_stub_return_1(void)
{
    return 1;
}

int besaid_swim_init(int effect_id)
{
    effect_debug_log(g_msg_op_effect_init);
    g_effect_id = effect_id;
    g_particle_heap_buf = g_work_mem;
    g_ppp_packet_buf = g_particle_heap_buf + 0x80000;
    g_effect_oef2 = g_effect_oef2_data;
    op_oef2_set2(g_effect_oef2_data);
    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 0x3E8, 0x2000);
    g_particle_cfg = op_oef2_a_get(g_effect_oef2, OEF2_TABLE_PARTICLES, 0);
    _pppInitData(g_particle_cfg, g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, g_particle_cfg, g_particle_heap_buf, 0x80000);
    BindParticleResources(&g_particle_heap_mgr, g_particle_cfg);
    timed_effect_ring_init(&g_s1_tt_scene, g_s1_effect_timeline, 1);
    timed_effect_ring_init(&g_s0_tt_scene, g_s0_effect_timeline, 1);
    g_tidus_chr = AtelGetCharHandleFromBindPC2(0);
    if (g_tidus_chr == 0) {
        effect_debug_error(g_msg_pc_tidus);
    }
    g_ball_chr = AtelGetCharHandleFromBindPC2(0x15);
    if (g_ball_chr == 0) {
        effect_debug_error(g_msg_ball_hd);
    }
    return 1;
}
