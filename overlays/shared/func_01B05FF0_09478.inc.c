/* One function shared by containers 09478, 09654: the includer defines SHARED_FN and declares the types and externs. */
void SHARED_FN(void)
{
    int i;

    Ch_Dispose(effect_target_get_handle(0));
    g_fn_7be8(0x3018);
    for (i = 1; i < g_cnt_aa8[1]; i++) {
        effect_target_draw_flags_restore(i);
    }
    if (g_state_db20->cleanedUp == 0) {
        g_fn_7460(1);
        effect_target_set_org_mtx(-1, 0);
        effect_motion_seq_end(g_sym_dae0, 0);
        g_fn_73a8(1);
        g_fn_af98();
    }
}
