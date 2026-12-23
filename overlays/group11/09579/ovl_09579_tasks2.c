#include "rcef_overlay.h"
extern int D_01B00540[];
extern u8 D_01B00548[];
extern u8 D_01B01C10[];
void func_01B00580(W3Task *t);
void func_01B007C0(W3Task *t);
void func_01B00808(W3Task *t);
void rcef_seq_spawn_target_waves_wait_motion(W3Task *t);
void func_01B00970(W3Task *t);
void func_01B009B8(W3Task *t);
void func_01B00A28(W3Task *t);
void func_01B00A68(W3Task *t);

int rcef_ovl_init(int eff_id)
{
    rcefMainInit(&D_00313CB0, eff_id, D_01B01C10, 0x01E40000, 0x000C0000, (u8 *)0x01D40000, 1, D_01B00540, (struct HeapMgr *)D_01B00548);
    rcefMainCreateTask(&D_00313CB0, func_01B00580);
    return 0;
}

int rcef_ovl_fini(void)
{
    rcefMainFini(&D_00313CB0);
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

int func_01B01A70(void)
{
    return 0;
}

int func_01B01A78(void)
{
    return 0;
}

int func_01B01A80(void)
{
    return 0;
}

int func_01B01A88(void)
{
    return 0;
}
