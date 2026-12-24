#include "ffx/particle_step.h"
/* EE battle-effect overlay 09661: byte-exact C.
 * .text 0x01B008A0..0x01B00BB4.
 * Shared vector/matrix, particle scene, and timed callback helpers.
 */
#include "ffx/oef2.h"
#include "timed_effect.h"
#include "particle_slot_pose.h"
#include "particle_runtime.h"

#include "ovl_resident.h"
#include "ovl_globals.h"
extern u8 *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern int g_effect_id;
extern Oef2Hdr *g_effect_oef2;
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern char g_msg_s1_dead_init[];
extern void *g_lulu_chr;
extern char g_msg_pc_lulu[];
void *AtelGetCharHandleFromBindPC2(int);
extern int g_effect_frame;
extern TtRing g_tt_scene;
extern TtEnt g_effect_timeline[];
extern T6_PrOps g_particle_prop_ops[];
extern u8 g_effect_oef2_data[];
extern u8 g_work_mem[];
extern char g_msg_s1_dead_close[];
extern char g_msg_op_effect_init[];


int effect_debug_log(char *fmt, ...);
void effect_debug_error(char *fmt, ...);
void timed_effect_ring_init(TtRing *r, TtEnt *tbl, int n);

int dome_death_dissolve_init(Slot80 *slot)
{
    effect_debug_log(g_msg_s1_dead_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(slot, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 0), 1);
    particle_pose_set(slot, 0.0f, 1e-06f, 9.799854f, 0.094598f);
}

int dome_death_dissolve_update(Slot80 *slot)
{
    pppSetMatrix(slot);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    if (_pppRunPart(slot, PARTICLE_STEP_CALLBACKS) != 0) {
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppAllFreePObject(slot);
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppStartPart(slot, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 0), 1);
    }
    return 1;
}

int dome_death_dissolve_close(Slot80 *slot)
{
    effect_debug_log(g_msg_s1_dead_close, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppAllFreePObject(slot);
    return 1;
}

int dome_death_effect_init(int id)
{
    u8 *base;
    HeapCfg *config;

    effect_debug_log(g_msg_op_effect_init);
    base = g_work_mem;
    g_particle_heap_buf = base;
    g_ppp_packet_buf = base + 0x80000;
    g_effect_id = id;
    g_effect_oef2 = (Oef2Hdr *)g_effect_oef2_data;
    op_oef2_set2(g_effect_oef2);
    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 1000, 0x2000);
    g_particle_cfg = op_oef2_a_get(g_effect_oef2, OEF2_TABLE_PARTICLES, 0);
    _pppInitData(g_particle_cfg, g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, g_particle_cfg, g_particle_heap_buf, 0x80000);
    config = g_particle_cfg;
    BindParticleResources(&g_particle_heap_mgr, config);
    timed_effect_ring_init(&g_tt_scene, g_effect_timeline, 3);
    g_lulu_chr = AtelGetCharHandleFromBindPC2(5);
    if (g_lulu_chr == 0) {
        effect_debug_error(g_msg_pc_lulu);
    }
    return 1;
}
