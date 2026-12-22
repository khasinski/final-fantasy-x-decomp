/* Shared pool count getter (12 B, 09109 @ 0x01B04BE0, 74 open containers). */

extern int g_pool_cnt;

int animated_particle_pool_get_active_count(void)
{
    return g_pool_cnt;
}
