#include "rcef_overlay.h"
extern int D_01B00540[];
extern u8 D_01B00548[];
extern u8 D_01B01C70[];
void aqua_breath_init_bone4a_seq(W3Task *t);
void aqua_breath_ready_seq(W3Task *t);
void aqua_breath_windup_m178_30f_seq(W3Task *t);
void rcef_seq_spawn_target_waves_wait_motion(W3Task *t);
void aqua_breath_sustain_m179_60f_seq(W3Task *t);
void aqua_breath_recover_m180_seq(W3Task *t);
void aqua_breath_finish_seq(W3Task *t);
void aqua_breath_task_end_seq(W3Task *t);

int rcef_ovl_init(int eff_id)
{
    rcefMainInit(&D_00313CB0, eff_id, D_01B01C70, 0x01E40000, 0x000C0000, (u8 *)0x01D40000, 1, D_01B00540, (struct HeapMgr *)D_01B00548);
    rcefMainCreateTask(&D_00313CB0, aqua_breath_init_bone4a_seq);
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

int func_01B01AD0(void)
{
    return 0;
}

int func_01B01AD8(void)
{
    return 0;
}

int func_01B01AE0(void)
{
    return 0;
}

int func_01B01AE8(void)
{
    return 0;
}
