#include "p8_particle_setup.h"
#include "particle_runtime.h"

#include "ovl_resident.h"
typedef struct PPool_09521_main2 {
    u8 data[0x70];
} PPool_09521_main2;

typedef struct PBuf {
    u8 data[0xBB80];
} PBuf;

typedef struct RenderCfg {
    union {
        struct {
            u16 h00;
            u16 h02;
            u32 w04;
        } s;
        u8 raw[0x30];
    } u;
} RenderCfg;

extern T6_PrOps g_particle_prop_ops[];
extern u8 g_s1_effect_timeline[];
extern u8 g_s2_effect_timeline[];
extern u8 g_s3_effect_timeline[];
extern u8 g_s4_effect_timeline[];
extern u8 g_s5_effect_timeline[];
extern void *g_particle_heap_buf;
extern void *g_ppp_packet_buf;
extern void *g_anim_particle_packet_buf;
extern int g_effect_id;
extern void *g_effect_oef2;
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern void *g_splash_shape_anim;
extern RenderCfg g_shape_draw_work;
extern PBuf g_splash_particles[2];

extern PPool_09521_main2 g_splash_particle_pools[2];
extern struct Chr *g_tidus_chr;
extern struct Chr *g_monster1_chr;
extern u8 g_s1_tt_scene[];
extern u8 g_s2_tt_scene[];
extern u8 g_s3_tt_scene[];
extern u8 g_s4_tt_scene[];
extern u8 g_s5_tt_scene[];

extern char g_msg_op_effect_init[];
extern char g_msg_pc_tidus[];
extern char g_msg_monster1[];
extern u8 g_effect_oef2_data[];
extern u8 g_work_mem[];

void besaid_splash_spawn_ball_spray(void *, void *, float *);
int effect_debug_log(char *, ...);
void effect_debug_error(char *);
void anim_particle_pool_init(void *, void *, int);
void anim_particle_pool_set_forces(void *, int, float, float);
void timed_effect_ring_init(void *, void *, int);
struct Chr;
void Ch_ElemGetPos(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out);
struct Chr *AtelGetCharHandleFromBindPC2(int id);

int besaid_splash_emit_ball_spray(void)
{
    float v[4];
    int i;

    Ch_ElemGetPos(g_monster1_chr, 0, 0, (struct Vec4 *)v);
    for (i = 0; i < 83; i++) {
        besaid_splash_spawn_ball_spray(&g_splash_particle_pools[1], g_splash_shape_anim, v);
    }
    return 1;
}

int besaid_splash_effect_init(int a0)
{
    u8 *mem = g_work_mem;
    int i;

    g_particle_heap_buf = mem;
    g_ppp_packet_buf = mem + 0x80000;
    g_anim_particle_packet_buf = (u8 *)g_ppp_packet_buf + 0x80000;
    effect_debug_log(g_msg_op_effect_init);
    g_effect_id = a0;
    g_effect_oef2 = g_effect_oef2_data;
    op_oef2_set2(g_effect_oef2_data);
    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 1000, 0x2000);
    g_particle_cfg = P8ParticleConfig(g_effect_oef2, 0);
    _pppInitData(g_particle_cfg, g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, g_particle_cfg, g_particle_heap_buf, 0x80000);
    BindParticleResources(&g_particle_heap_mgr, g_particle_cfg);
    timed_effect_ring_init(g_s1_tt_scene, g_s1_effect_timeline, 1);
    timed_effect_ring_init(g_s2_tt_scene, g_s2_effect_timeline, 2);
    timed_effect_ring_init(g_s3_tt_scene, g_s3_effect_timeline, 2);
    timed_effect_ring_init(g_s4_tt_scene, g_s4_effect_timeline, 2);
    timed_effect_ring_init(g_s5_tt_scene, g_s5_effect_timeline, 1);
    g_tidus_chr = AtelGetCharHandleFromBindPC2(0);
    if (g_tidus_chr == 0) {
        effect_debug_error(g_msg_pc_tidus);
    }
    g_monster1_chr = AtelGetCharHandleFromBindPC2(0x14);
    if (g_monster1_chr == 0) {
        effect_debug_error(g_msg_monster1);
    }
    g_splash_shape_anim = op_oef2_a_get(g_effect_oef2, 4, 0);
    memset(&g_shape_draw_work, 0, 0x30);
    g_shape_draw_work.u.s.h02 = 0x80;
    g_shape_draw_work.u.s.w04 = 0x80808080;
    for (i = 0; i < 2; i++) {
        anim_particle_pool_init(&g_splash_particle_pools[i], &g_splash_particles[i], 0xFA);
        anim_particle_pool_set_forces(&g_splash_particle_pools[i], 0, 0.1f, 0.0f);
    }
    anim_particle_pool_set_forces(&g_splash_particle_pools[1], 0, 0.0f, 0.0f);
    return 1;
}
