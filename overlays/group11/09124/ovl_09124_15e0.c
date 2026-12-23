#include "externs.h"
typedef unsigned char u8;
extern void ego_targets_init_battle(void);
extern void EgoTaskTag_init(void *);
extern void EgoCtrl_init(void *);
extern void fn_sys_2b4980(void *);
extern void *fn_sys_2b49a0(void *, int, int);
extern void fn_sys_2678e0(void *, void *);
extern void fn_sys_267a68(void *, void *, void *, int);
extern void fn_sys_2d02e8(void *, int, int, int);
extern void fn_sys_2944b0(void *, int, int, int);
extern void fn_sys_294468(void *, int, int);
extern void water_start(void *);

extern void *g_packet_buf_start;
extern u8 g_particle_prop_ops[];
extern u8 g_scene_task[];
extern u8 g_work_mem[];
extern u8 g_packet_buf[];

int ego_effect_init_with_stream_2m(void) {
    void *m0[2];
    void *m1;
    ego_targets_init_battle();
    g_packet_buf_start = g_packet_buf;
    m1 = g_task_tag;
    EgoTaskTag_init(&m1);
    m0[0] = g_scene_root;
    m0[1] = 0;
    EgoCtrl_init(m0);
    g_scene_root[27] = 1;
    m0[0] = g_effect_root;
    m0[1] = 0;
    EgoCtrl_init(m0);
    fn_sys_2b4980(g_effect_oef2);
    g_particle_cfg = fn_sys_2b49a0(g_effect_oef2, 8, 0);
    fn_sys_2678e0(g_particle_cfg, g_particle_prop_ops);
    fn_sys_267a68(g_particle_heap_mgr, g_particle_cfg, g_work_mem, 0x200000);
    fn_sys_2d02e8(g_effect_oef2, 0, 1000, 2);
    fn_sys_2944b0(g_effect_oef2, 0, 1000, 2);
    fn_sys_294468(fn_sys_2b49a0(g_effect_oef2, 6, 1), 0, 2);
    water_start(g_scene_task);
    return 0;
}
