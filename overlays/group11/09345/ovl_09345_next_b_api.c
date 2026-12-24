/* Battle-effect overlay 09345: byte-exact C helpers and callbacks. */
#include "rcef_overlay.h"
extern int g_particle_prop_ops_tbl[];
extern u8 g_particle_heap_mgr[0x38];
extern u8 g_effect_oef2_packet[];
void all_attack_init_targets_seq(W3Task *t);
int rcef_ovl_init(int id)
{
    rcefMainInit(&g_RcefMainCtx,id,g_effect_oef2_packet,0x01e80000,0x80000,(u8 *)0x01d80000,1,g_particle_prop_ops_tbl,(struct HeapMgr *)g_particle_heap_mgr);
    rcefMainCreateTask(&g_RcefMainCtx,all_attack_init_targets_seq);
    return 0;
}

int rcef_ovl_fini(void)
{
    rcefMainFini((W3ObjBig *)&g_RcefMainCtx);
    return 0;
}

int rcef_ovl_set_env(void)
{
    rcefMainSetEnv(&g_RcefMainCtx);
    return 0;
}

int rcef_ovl_set_env2(void)
{
    rcefMainSetEnv2(&g_RcefMainCtx);
    return 0;
}

int rcef_ovl_run_after(void)
{
    rcefMainProcRunAfter(&g_RcefMainCtx);
    return 0;
}

int rcef_ovl_callback14_stub(void)
{
    return 0;
}

int rcef_ovl_callback18_stub(void)
{
    return 0;
}

int rcef_ovl_callback3c_stub(void)
{
    return 0;
}

int rcef_ovl_callback20_stub(void)
{
    return 0;
}
