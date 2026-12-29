/* Effect 09605: one looping particle part at a fixed point of the map, for an event scene; the log strings call it
 * "s1_flash". It gets a fixed color every frame and starts again whenever it ends. The event script drives it with
 * two effect flags: flag 0 shows the part, flag 1 removes it and ends the effect. The update function that reads the
 * flags is in timed_effect_callbacks.c. */
#include "ffx/particle_step.h"
/* EE battle-effect overlay 09605: byte-exact C.
 * .text 0x01B006F0..0x01B00A70.
 */
#include "ffx/oef2.h"
#include "shared/task/timed/timed_effect.h"
#include "shared/particle/particle_resource_bindings.h"

#include "shared/battle/resident_api.h"
#include "shared/battle/resident_globals.h"
extern T6_PrOps g_particle_prop_ops[];
extern TtEnt g_effect_timeline[];
extern float g_flash_color[4];
extern u8 *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern int g_effect_id;
extern void *g_effect_oef2;
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern int g_effect_frame;
extern TtRing g_tt_scene;
extern char g_msg_s1_flash_init[];
extern char g_msg_col[];
extern char g_msg_s1_flash_close[];
extern char g_msg_op_effect_init[];
extern u8 g_effect_oef2_data[];
extern u8 g_work_mem[];


int effect_debug_log(char *fmt, ...);
void timed_effect_ring_init(TtRing *r, TtEnt *tbl, int n);

void luca_harbor_flash_init(Slot80 *p)
{
    effect_debug_log(g_msg_s1_flash_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 0), 1);
    p->pose.position.x = -1561.0f;
    p->pose.position.y = -4210.1997f;
    p->pose.position.z = -171.0f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[0] = 4.949391f;
    p->pose.scale[1] = 4.949391f;
    p->pose.scale[2] = 4.949391f;
    p->pose.scale[3] = 1.0f;
    effect_debug_log(g_msg_col, p->scale[0]);
    effect_debug_log(g_msg_col, p->scale[1]);
    effect_debug_log(g_msg_col, p->scale[2]);
    effect_debug_log(g_msg_col, p->scale[3]);
}

int luca_harbor_flash_update(Slot80 *p)
{
    p->scale[0] = (int)g_flash_color[0];
    p->scale[1] = (int)g_flash_color[1];
    p->scale[2] = (int)g_flash_color[2];
    p->scale[3] = (int)g_flash_color[3];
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

int luca_harbor_flash_close(Slot80 *p)
{
    effect_debug_log(g_msg_s1_flash_close, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppAllFreePObject(p);
    return 1;
}

int luca_harbor_effect_init(int effectId)
{
    effect_debug_log(g_msg_op_effect_init);
    g_particle_heap_buf = g_work_mem;
    g_ppp_packet_buf = g_particle_heap_buf + 0x80000;
    g_effect_id = effectId;
    g_effect_oef2 = g_effect_oef2_data;
    op_oef2_set2(g_effect_oef2_data);
    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 0x3E8, 0x2000);
    g_particle_cfg = op_oef2_a_get(g_effect_oef2, OEF2_TABLE_PARTICLES, 0);
    _pppInitData(g_particle_cfg, g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, g_particle_cfg, g_particle_heap_buf, 0x80000);
    BindParticleResources(&g_particle_heap_mgr, g_particle_cfg);
    timed_effect_ring_init(&g_tt_scene, g_effect_timeline, 1);
    return 1;
}
