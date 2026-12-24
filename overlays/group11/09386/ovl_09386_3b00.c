typedef unsigned char u8;
#include "../../types/Msg1_09386.h"
#include "../../types/Msg2_09386.h"
extern void ego_targets_init(void);
extern void EgoTaskTag_init(void *);
extern void EgoCtrl_init(void *);
extern void ego_effect_start_task(void *);
extern void fn_sys_2b4980(void *);
extern void *fn_sys_2b49a0(void *, int, int);
extern void fn_sys_2678e0(void *, void *);
extern void fn_sys_267a68(void *, void *, void *, int);
extern void fn_sys_2d02e8(void *, int, int, int);
extern void fn_sys_2944b0(void *, int, int, int);

extern void *g_packet_buf_start;
extern void *g_effect_oef2;
extern void *g_particle_cfg;
extern u8 g_task_tag[];
extern u8 g_scene_root[];
extern u8 g_effect_root[];
extern u8 g_particle_prop_ops[];
extern u8 g_particle_heap_mgr[];
extern u8 g_scene_task[];
extern u8 g_packet_buf[];
extern u8 g_work_mem[];

static __inline__ void call_dcb8(void *a) { void *pad[4]; Msg1_09386 m; m.a = a; EgoTaskTag_init(&m); }
static __inline__ void call_2ed8(void *a, void *b) { Msg2_09386 m; m.a = a; m.b = b; EgoCtrl_init(&m); }

int ego_effect_init_512k(void) {
    void *p;
    ego_targets_init();
    g_packet_buf_start = g_packet_buf;
    call_dcb8(g_task_tag);
    call_2ed8(g_scene_root, 0);
    g_scene_root[27] = 1;
    call_2ed8(g_effect_root, 0);
    fn_sys_2b4980(g_effect_oef2);
    p = fn_sys_2b49a0(g_effect_oef2, 8, 0);
    g_particle_cfg = p;
    fn_sys_2678e0(p, g_particle_prop_ops);
    fn_sys_267a68(g_particle_heap_mgr, g_particle_cfg, g_work_mem, 0x80000);
    fn_sys_2d02e8(g_effect_oef2, 0, 1000, 2);
    fn_sys_2944b0(g_effect_oef2, 0, 1000, 2);
    ego_effect_start_task(g_scene_task);
    return 0;
}
