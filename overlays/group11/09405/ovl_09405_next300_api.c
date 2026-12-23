/* Battle-effect overlay 9405: byte-exact C helpers and callbacks. */
#include "rcef_overlay.h"
extern int D_01B005B8[];
extern u8 D_01B005C0[0x38];
extern u8 D_01B01D20[];
void munch_init_seq(W3Task *t);
int rcef_ovl_init(int id)
{
    rcefMainInit(&D_00313CB0,id,D_01B01D20,0x01e80000,0x80000,(u8 *)0x01d80000,1,D_01B005B8,(struct HeapMgr *)D_01B005C0);
    rcefMainCreateTask(&D_00313CB0,munch_init_seq);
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

int func_01B01C28(void)
{
    return 0;
}

int func_01B01C30(void)
{
    return 0;
}

int func_01B01C38(void)
{
    return 0;
}

int func_01B01C40(void)
{
    return 0;
}
