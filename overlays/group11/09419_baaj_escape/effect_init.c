#include "shared/particle/particle_config.h"
#include "shared/particle/particle_resource_bindings.h"

#include "shared/battle/resident_api.h"
#include "particle_frame.h"
extern T6_PrOps g_particle_prop_ops;
extern u8 g_s0_effect_timeline;
extern u8 g_s1_effect_timeline;
extern u8 g_s2_effect_timeline;
extern u8 g_s3_effect_timeline;
extern u8 *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern u8 *g_anim_particle_packet_buf;
extern u8 *g_anim_particle_buf;
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern ShapeDrawWork g_shape_draw_work;
extern u8 *g_bubble_particles;
extern void *g_tidus_chr;
extern u8 g_s0_tt_scene;
extern u8 g_s1_tt_scene;
extern u8 g_s2_tt_scene;
extern u8 g_s3_tt_scene;
extern char g_msg_op_effect_init[];
extern char g_msg_pc_tidus[];
extern u8 g_effect_oef2_data;
extern u8 g_work_mem;

extern int effect_debug_log(char *, ...);
extern void timed_effect_ring_init(void *, void *, int);
extern void *AtelGetCharHandleFromBindPC2(int);

int geosgano_escape_effect_init(int effect_id)
{
    effect_debug_log(g_msg_op_effect_init);
    g_particle_heap_buf = &g_work_mem;
    g_ppp_packet_buf = g_particle_heap_buf + 0x80000;
    g_anim_particle_packet_buf = g_ppp_packet_buf + 0x80000;
    g_anim_particle_buf = g_anim_particle_packet_buf + 0x80000;
    g_bubble_particles = g_anim_particle_buf;
    g_effect_id = effect_id;
    g_effect_oef2 = &g_effect_oef2_data;
    op_oef2_set2(g_effect_oef2);
    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 1000, 0x2000);
    g_particle_cfg = P8ParticleConfig(g_effect_oef2, 0);
    _pppInitData(g_particle_cfg, &g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, g_particle_cfg, g_particle_heap_buf, 0x80000);
    BindParticleResources(&g_particle_heap_mgr, g_particle_cfg);
    memset(&g_shape_draw_work, 0, 0x30);
    g_shape_draw_work.draw.flags = 0x80;
    timed_effect_ring_init(&g_s0_tt_scene, &g_s0_effect_timeline, 3);
    timed_effect_ring_init(&g_s1_tt_scene, &g_s1_effect_timeline, 2);
    timed_effect_ring_init(&g_s2_tt_scene, &g_s2_effect_timeline, 9);
    timed_effect_ring_init(&g_s3_tt_scene, &g_s3_effect_timeline, 2);
    g_tidus_chr = AtelGetCharHandleFromBindPC2(0);
    if (g_tidus_chr == 0) {
        effect_debug_error(g_msg_pc_tidus);
    }
    return 1;
}
