#include "common.h"
#include "ffx/oef2.h"

#include "ovl_resident.h"
typedef struct {
    u8 pad00[0x14];
    s32 w14;
    s32 w18;
    s32 w1C;
} OefData;

typedef struct {
    u8 pad00[0x20];
    s32 w20;
    s32 w24;
    s32 w28;
} PppEnv;

typedef struct {
    s16 h00;
    s16 h02;
    u8 pad04[0x2C];
} ObjC80;

extern u8 g_particle_prop_ops[];
extern u8 g_s0_effect_timeline[];
extern u8 g_s1_effect_timeline[];
extern u8 g_s2_effect_timeline[];
extern u8 g_s3_effect_timeline[];
extern u8 g_s4_effect_timeline[];
extern u8 *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern u8 *g_anim_particle_packet_buf;
extern u8 *g_anim_particle_buf;
extern s32 g_effect_id;
extern u8 *g_effect_oef2;
extern OefData *g_particle_cfg;
extern PppEnv g_particle_heap_mgr;
extern ObjC80 g_shape_draw_work;
extern void *g_anim_particle_bufs[2];
extern void *g_tidus_chr;
extern void *g_monster4_chr;
extern void *g_monster2_chr;
extern void *g_monster3_chr;
extern void *g_monster5_chr;
extern void *g_monster6_chr;
extern void *g_monster1_chr;
extern u8 g_s0_tt_scene[];
extern u8 g_s1_tt_scene[];
extern u8 g_s2_tt_scene[];
extern u8 g_s3_tt_scene[];
extern u8 g_s4_tt_scene[];
extern u8 g_msg_op_effect_init[];
extern u8 g_msg_pc_tidus[];
extern u8 g_msg_monster2[];
extern u8 g_msg_monster3[];
extern u8 g_msg_monster1[];
extern u8 g_msg_monster5[];
extern u8 g_msg_monster6[];
extern u8 g_msg_monster4[];
extern u8 g_effect_oef2_data[];
extern u8 g_work_mem[];

extern int effect_debug_log(void *, ...);
extern int effect_debug_error(void *, ...);
extern void timed_effect_ring_init(void *, void *, s32);
extern void _pppInitData(void *, void *);
extern void pppInitEnv(void *, void *, void *, s32);
extern void *AtelGetCharHandleFromBindPC2(s32);

int ss_liki_effect_init(s32 a0)
{
    u8 *p0;
    u8 *p1;
    u8 *p2;
    u8 *p3;
    OefData *oef;
    s32 w14, w18, w1c;

    effect_debug_log(g_msg_op_effect_init);
    g_effect_id = a0;
    g_effect_oef2 = g_effect_oef2_data;

    p0 = g_work_mem;
    p1 = p0 + 0x80000;
    p2 = p1 + 0x80000;
    p3 = p2 + 0x80000;
    g_anim_particle_bufs[0] = p3;
    g_anim_particle_bufs[1] = p3 + 0x4B00;
    g_ppp_packet_buf = p1;
    g_anim_particle_packet_buf = p2;
    g_anim_particle_buf = p3;
    g_particle_heap_buf = p0;

    op_oef2_set2(g_effect_oef2_data);
    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 1000, 0x2000);
    g_particle_cfg = op_oef2_a_get((Oef2Hdr *)g_effect_oef2, 8, 0);
    _pppInitData(g_particle_cfg, g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, g_particle_cfg, g_particle_heap_buf, 0x80000);

    oef = g_particle_cfg;
    w14 = oef->w14;
    w18 = oef->w18;
    w1c = oef->w1C;
    g_particle_heap_mgr.w20 = w14;
    g_particle_heap_mgr.w24 = w18;
    g_particle_heap_mgr.w28 = w1c;

    memset(&g_shape_draw_work, 0, 0x30);
    g_shape_draw_work.h02 = 0x80;

    timed_effect_ring_init(g_s0_tt_scene, g_s0_effect_timeline, 4);
    timed_effect_ring_init(g_s1_tt_scene, g_s1_effect_timeline, 2);
    timed_effect_ring_init(g_s2_tt_scene, g_s2_effect_timeline, 2);
    timed_effect_ring_init(g_s3_tt_scene, g_s3_effect_timeline, 2);
    timed_effect_ring_init(g_s4_tt_scene, g_s4_effect_timeline, 2);

    if ((g_tidus_chr = AtelGetCharHandleFromBindPC2(0)) == 0) {
        effect_debug_error(g_msg_pc_tidus);
    }
    if ((g_monster2_chr = AtelGetCharHandleFromBindPC2(0x15)) == 0) {
        effect_debug_error(g_msg_monster2);
    }
    if ((g_monster3_chr = AtelGetCharHandleFromBindPC2(0x16)) == 0) {
        effect_debug_error(g_msg_monster3);
    }
    if ((g_monster1_chr = AtelGetCharHandleFromBindPC2(0x14)) == 0) {
        effect_debug_error(g_msg_monster1);
    }
    if ((g_monster5_chr = AtelGetCharHandleFromBindPC2(0x18)) == 0) {
        effect_debug_error(g_msg_monster5);
    }
    if ((g_monster6_chr = AtelGetCharHandleFromBindPC2(0x19)) == 0) {
        effect_debug_error(g_msg_monster6);
    }
    if ((g_monster4_chr = AtelGetCharHandleFromBindPC2(0x17)) == 0) {
        effect_debug_error(g_msg_monster4);
    }
    return 1;
}
