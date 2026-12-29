/* The start of the bubble at the head of Tidus: one function of 09521 and 09530. The includer defines SHARED_FN and has
 * included splash_part.h. */
int SHARED_FN(void)
{
    effect_debug_log(g_msg_s1_bubble_init);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    start_splash_part(&g_bubble_part, 0, 0.0125f);
    return 1;
}
