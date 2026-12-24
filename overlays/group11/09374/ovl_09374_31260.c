#include "externs.h"
typedef unsigned char u8;

extern void ego_targets_init_battle(int);
extern void EgoTaskTag_init(void *msg);
extern void EgoCtrl_init(void *msg);
extern void fn_sys_2b4980(void *a0);
extern void *fn_sys_2b49a0(void *a0, int a1, int a2);
extern void fn_sys_2678e0(void *a0, void *a1);
extern void fn_sys_267a68(void *a0, void *a1, void *a2, int a3);
extern void fn_sys_2d02e8(void *a0, int a1, int a2, int a3);
extern void fn_sys_2944b0(void *a0, int a1, int a2, int a3);
extern void ego_group_effect_start(void *a0);

extern void *g_packet_buf_start;
extern u8 g_particle_prop_ops[];
extern u8 g_work_mem[];
extern u8 g_packet_buf[];
extern u8 g_scene_task[];

static __inline__ void call_39eb8(void *a0) {
    void *m[1];
    m[0] = a0;
    EgoTaskTag_init(m);
}

int boss_fire_init(int id) {
    void *m0[2];
    void *p;

    ego_targets_init_battle(id);
    g_packet_buf_start = g_packet_buf;

    call_39eb8(g_task_tag);

    m0[0] = g_scene_root;
    m0[1] = 0;
    EgoCtrl_init(m0);
    g_scene_root[27] = 1;

    m0[0] = g_effect_root;
    m0[1] = 0;
    EgoCtrl_init(m0);

    fn_sys_2b4980(g_effect_oef2);
    p = fn_sys_2b49a0(g_effect_oef2, 8, 2);
    g_particle_cfg = p;
    fn_sys_2678e0(p, g_particle_prop_ops);
    fn_sys_267a68(g_particle_heap_mgr, g_particle_cfg, g_work_mem, 0x100000);
    fn_sys_2d02e8(g_effect_oef2, 0, 1000, 2);
    fn_sys_2944b0(g_effect_oef2, 0, 1000, 2);
    ego_group_effect_start(g_scene_task);
    return 0;
}
