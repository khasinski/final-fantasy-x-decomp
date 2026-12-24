/* The entry points of an overlay of the rcef system. The including file declares g_effect_oef2_packet, g_particle_prop_ops_tbl and
 * g_particle_heap_mgr and defines
 *   RCEF_FIRST_SEQ        the sequence that the first task starts with
 *   RCEF_PAR_HEAP_SIZE    size of the heap of the particles, if it is not 0x80000. The heap ends at 0x01F00000, the draw buffer lies
 *                         0x100000 before its start. */
#ifndef RCEF_PAR_HEAP_SIZE
#define RCEF_PAR_HEAP_SIZE 0x80000
#endif
#define RCEF_PAR_HEAP (0x01F00000 - RCEF_PAR_HEAP_SIZE)

int rcef_ovl_init(int eff_id)
{
    rcefMainInit(&g_RcefMainCtx, eff_id, g_effect_oef2_packet, RCEF_PAR_HEAP, RCEF_PAR_HEAP_SIZE, (u8 *)(RCEF_PAR_HEAP - 0x100000), 1,
                 g_particle_prop_ops_tbl, (struct HeapMgr *)g_particle_heap_mgr);
    rcefMainCreateTask(&g_RcefMainCtx, RCEF_FIRST_SEQ);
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

int rcef_ovl_callback14_stub(void) { return 0; }
int rcef_ovl_callback18_stub(void) { return 0; }
int rcef_ovl_callback3c_stub(void) { return 0; }
int rcef_ovl_callback20_stub(void) { return 0; }
