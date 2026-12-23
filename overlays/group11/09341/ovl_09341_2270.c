#include "common.h"
#include "ffx/oef2.h"

#include "ovl_resident.h"
#include "externs.h"
typedef struct {
    void *p00;
    int w04;
} Call41F0;

typedef struct {
    void *p00;
} CallCE18;

extern u8 g_monster_mdc_buf[];
extern u8 g_task_tag[];
extern u8 g_particle_prop_ops[];
extern u8 g_work_mem[];
extern u8 g_scene_task[];
extern void *g_packet_buf_start;
extern void *g_monster_mdc;
extern void *g_effect_oef2;
extern void *g_particle_cfg;

extern void ego_targets_init_simple(void);
extern void EgoTaskTag_init(CallCE18 *);
extern void EgoCtrl_init(Call41F0 *);
extern void _pppInitData(void *, void *);
extern void pppInitEnv(void *, void *, void *, int);
extern void ego_group_effect_start(void *);

int ego_chr_ovr_death_init(void) {
    Call41F0 c0;
    CallCE18 c1;
    u8 *p;

    ego_targets_init_simple();
    p = g_monster_mdc_buf;
    g_monster_mdc = p;
    g_packet_buf_start = p + 0x80000;
    c1.p00 = g_task_tag;
    EgoTaskTag_init(&c1);
    c0.p00 = g_scene_root;
    c0.w04 = 0;
    EgoCtrl_init(&c0);
    g_scene_root[27] = 1;
    c0.p00 = g_effect_root;
    c0.w04 = 0;
    EgoCtrl_init(&c0);
    op_oef2_set2(g_effect_oef2);
    g_particle_cfg = op_oef2_a_get(g_effect_oef2, 8, 0);
    _pppInitData(g_particle_cfg, g_particle_prop_ops);
    pppInitEnv(g_particle_heap_mgr, g_particle_cfg, g_work_mem, 0x80000);
    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 1000, 2);
    op_oef2_sound_cue_multi(g_effect_oef2, 0, 1000, 2);
    ego_group_effect_start(g_scene_task);
    return 0;
}
