#include "p8_particle_setup.h"
#include "particle_runtime.h"

#include "ovl_resident.h"
typedef struct {
    int unk00;
} TtArg;

typedef struct {
    int unk00;
} TtMem;

typedef struct {
    int unk00;
} PartBuf;

extern T6_PrOps g_particle_prop_ops;
extern u8 g_s1_effect_timeline;
extern u8 g_s2_effect_timeline;
extern u8 g_s3_effect_timeline;
extern TtArg *g_effect_id;
extern struct Chr *g_monster4_chr;
extern struct Chr *g_monster1_chr;
extern TtMem *g_effect_oef2;
extern u8 *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern u8 *g_shape_packet_buf;
extern u8 *g_anim_particle_buf;
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern u8 g_s1_tt_scene;
extern u8 g_s2_tt_scene;
extern u8 g_s3_tt_scene;
extern PartBuf *g_blood_particles[2];
extern char g_msg_effect_init[];
extern char g_msg_monster4[];
extern char g_msg_monster1[];
extern TtMem g_effect_oef2_data;
extern u8 g_work_mem;

extern int effect_debug_log(char *, ...);
extern void effect_debug_error(char *, ...);
extern void timed_effect_ring_init(void *, void *, int);
struct Chr;
extern struct Chr *AtelGetCharHandleFromBindPC2(int id);

int sahagin_eaten_effect_init(TtArg *a0)
{
    effect_debug_log(g_msg_effect_init);
    g_effect_id = a0;
    g_particle_heap_buf = &g_work_mem;
    g_ppp_packet_buf = g_particle_heap_buf + 0x80000;
    g_shape_packet_buf = g_ppp_packet_buf + 0x80000;
    g_anim_particle_buf = g_shape_packet_buf + 0x80000;
    g_blood_particles[0] = (PartBuf *)g_anim_particle_buf;
    g_blood_particles[1] = (PartBuf *)(g_anim_particle_buf + 0x17700);
    g_effect_oef2 = &g_effect_oef2_data;
    op_oef2_set2(g_effect_oef2);
    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 1000, 0x2000);
    g_particle_cfg = P8ParticleConfig(g_effect_oef2, 0);
    _pppInitData(g_particle_cfg, &g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, g_particle_cfg, g_particle_heap_buf, 0x80000);
    BindParticleResources(&g_particle_heap_mgr, g_particle_cfg);
    timed_effect_ring_init(&g_s1_tt_scene, &g_s1_effect_timeline, 1);
    timed_effect_ring_init(&g_s2_tt_scene, &g_s2_effect_timeline, 3);
    timed_effect_ring_init(&g_s3_tt_scene, &g_s3_effect_timeline, 2);
    g_monster4_chr = AtelGetCharHandleFromBindPC2(0x17);
    if (g_monster4_chr == 0) {
        effect_debug_error(g_msg_monster4);
    }
    g_monster1_chr = AtelGetCharHandleFromBindPC2(0x14);
    if (g_monster1_chr == 0) {
        effect_debug_error(g_msg_monster1);
    }
    return 1;
}
