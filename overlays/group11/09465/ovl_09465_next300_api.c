/* Battle-effect overlay 9465: byte-exact C helpers and callbacks. */
#include "rcef_overlay.h"
extern int D_01B00540[];
extern u8 D_01B00548[0x38];
extern u8 D_01B01C40[];
void aqua_breath_init_bone0b_seq(W3Task *t);
int rcef_ovl_init(int id)
{
    rcefMainInit(&D_00313CB0,id,D_01B01C40,0x01e40000,0xc0000,(u8 *)0x01d40000,1,D_01B00540,(struct HeapMgr *)D_01B00548);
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

int func_01B01AA0(void)
{
    return 0;
}

int func_01B01AA8(void)
{
    return 0;
}

int func_01B01AB0(void)
{
    return 0;
}

int func_01B01AB8(void)
{
    return 0;
}
