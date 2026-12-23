#include "ffx/particle_step.h"
/* EE battle-effect overlay 09661: byte-exact C.
 * .text 0x01B008A0..0x01B00BB4.
 * Shared vector/matrix, particle scene, and timed callback helpers.
 */
#include "ffx/oef2.h"
#include "timed_effect.h"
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

int dome_death_dissolve_init(Slot80 *p)
{
    effect_debug_log(g_msg_s1_dead_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 0), 1);
    p->pose.position.x = 0.0f;
    p->pose.position.y = 9.999999974752427e-07f;
    p->pose.position.z = 9.799854278564453f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[0] = 0.09459800273180008f;
    p->pose.scale[1] = 0.09459800273180008f;
    p->pose.scale[2] = 0.09459800273180008f;
    p->pose.scale[3] = 1.0f;
}

int dome_death_dissolve_update(Slot80 *p)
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

int dome_death_dissolve_close(Slot80 *p)
{
    effect_debug_log(g_msg_s1_dead_close, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppAllFreePObject(p);
    return 1;
}

int dome_death_effect_init(int a)
{
    u8 *base;
    HeapCfg *c;

    effect_debug_log(g_msg_op_effect_init);
    base = g_work_mem;
    g_particle_heap_buf = base;
    g_ppp_packet_buf = base + 0x80000;
    g_effect_id = a;
    g_effect_oef2 = (Oef2Hdr *)g_effect_oef2_data;
    op_oef2_set2(g_effect_oef2);
    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 1000, 0x2000);
    g_particle_cfg = op_oef2_a_get(g_effect_oef2, 8, 0);
    _pppInitData(g_particle_cfg, g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, g_particle_cfg, g_particle_heap_buf, 0x80000);
    c = g_particle_cfg;
    BindParticleResources(&g_particle_heap_mgr, c);
    timed_effect_ring_init(&g_tt_scene, g_effect_timeline, 3);
    g_lulu_chr = AtelGetCharHandleFromBindPC2(5);
    if (g_lulu_chr == 0) {
        effect_debug_error(g_msg_pc_lulu);
    }
    return 1;
}
