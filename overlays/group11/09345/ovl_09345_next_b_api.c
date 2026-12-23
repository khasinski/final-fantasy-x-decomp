/* Battle-effect overlay 09345: byte-exact C helpers and callbacks. */
#include "rcef_overlay.h"
extern int D_01B00608[];
extern u8 D_01B00610[0x38];
extern u8 D_01B019C0[];
void all_attack_init_targets_seq(W3Task *t);
int rcef_ovl_init(int id)
{
    rcefMainInit(&D_00313CB0,id,D_01B019C0,0x01e80000,0x80000,(u8 *)0x01d80000,1,D_01B00608,(struct HeapMgr *)D_01B00610);
    rcefMainCreateTask(&D_00313CB0,all_attack_init_targets_seq);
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

int func_01B01940(void)
{
    return 0;
}

int func_01B01948(void)
{
    return 0;
}

int func_01B01950(void)
{
    return 0;
}

int func_01B01958(void)
{
    return 0;
}
