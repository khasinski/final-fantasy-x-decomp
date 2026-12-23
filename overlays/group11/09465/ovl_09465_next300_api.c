/* Battle-effect overlay 9465: byte-exact C helpers and callbacks. */
#include "rcef_overlay.h"
extern int g_particle_prop_ops_tbl[];
extern u8 g_particle_heap_mgr[0x38];
extern u8 g_effect_oef2_packet[];
void aqua_breath_init_bone0b_seq(W3Task *t);
int rcef_ovl_init(int id)
{
    rcefMainInit(&D_00313CB0,id,g_effect_oef2_packet,0x01e40000,0xc0000,(u8 *)0x01d40000,1,g_particle_prop_ops_tbl,(struct HeapMgr *)g_particle_heap_mgr);
    rcefMainCreateTask(&D_00313CB0,aqua_breath_init_bone0b_seq);
    return 0;
}

int rcef_ovl_fini(void)
{
    rcefMainFini((W3ObjBig *)&D_00313CB0);
    return 0;
}

int rcef_ovl_set_env(void)
{
    rcefMainSetEnv(&D_00313CB0);
    return 0;
}

int rcef_ovl_set_env2(void)
{
    rcefMainSetEnv2(&D_00313CB0);
    return 0;
}

int rcef_ovl_run_after(void)
{
    rcefMainProcRunAfter(&D_00313CB0);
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
