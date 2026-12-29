#include "shared/particle/particle_config.h"
#include "shared/particle/particle_resource_bindings.h"

#include "shared/battle/resident_api.h"
extern T6_PrOps g_particle_prop_ops[];
extern u8 g_s0_effect_timeline[];
extern u8 g_s1_effect_timeline[];
extern u8 g_s2_effect_timeline[];
extern u8 g_s3_effect_timeline[];
extern void *g_particle_heap_buf;
extern void *g_ppp_packet_buf;
extern void *g_anim_particle_packet_buf;
extern void *g_anim_particle_buf;
extern int g_effect_id;
extern void *g_effect_oef2;
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern ShapeDrawWork g_smoke_draw_work;
extern void *g_smoke_particle_bufs[2];
extern struct Chr *g_tidus_chr;
extern struct Chr *g_monster_chr;
extern u8 g_s0_tt_scene[];
extern u8 g_s1_tt_scene[];
extern u8 g_s2_tt_scene[];
extern u8 g_s3_tt_scene[];

extern char g_msg_op_effect_init[];
extern char g_msg_tida_hd[];
extern char g_msg_mon_hd[];
extern u8 g_effect_oef2_data[];
extern u8 g_work_mem[];

int effect_debug_log(char *, ...);
void effect_debug_error(char *, ...);
void timed_effect_ring_init(void *, void *, int);
struct Chr;
struct Chr *AtelGetCharHandleFromBindPC2(int id);

int geosgano_effect_init(int effect_id)
{
    effect_debug_log(g_msg_op_effect_init);
    g_particle_heap_buf = g_work_mem;
    g_ppp_packet_buf = (u8 *)g_particle_heap_buf + 0x100000;
    g_anim_particle_packet_buf = (u8 *)g_ppp_packet_buf + 0x100000;
    g_anim_particle_buf = (u8 *)g_anim_particle_packet_buf + 0x80000;
    g_smoke_particle_bufs[0] = g_anim_particle_buf;
    g_smoke_particle_bufs[1] = (u8 *)g_anim_particle_buf + 0x4B00;
    g_effect_id = effect_id;
    g_effect_oef2 = g_effect_oef2_data;
    op_oef2_set2(g_effect_oef2_data);
    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 1000, 0x2000);
    g_particle_cfg = P8ParticleConfig(g_effect_oef2, 0);
    _pppInitData(g_particle_cfg, g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, g_particle_cfg, g_particle_heap_buf, 0x100000);
    BindParticleResources(&g_particle_heap_mgr, g_particle_cfg);
    memset(&g_smoke_draw_work, 0, sizeof(g_smoke_draw_work));
    g_smoke_draw_work.draw.flags = 0x80;
    timed_effect_ring_init(g_s0_tt_scene, g_s0_effect_timeline, 8);
    timed_effect_ring_init(g_s1_tt_scene, g_s1_effect_timeline, 1);
    timed_effect_ring_init(g_s2_tt_scene, g_s2_effect_timeline, 1);
    timed_effect_ring_init(g_s3_tt_scene, g_s3_effect_timeline, 8);
    g_tidus_chr = AtelGetCharHandleFromBindPC2(0);
    if (g_tidus_chr == 0) {
        effect_debug_error(g_msg_tida_hd);
    }
    g_monster_chr = AtelGetCharHandleFromBindPC2(0x17);
    if (g_monster_chr == 0) {
        effect_debug_error(g_msg_mon_hd);
    }
    return 1;
}
