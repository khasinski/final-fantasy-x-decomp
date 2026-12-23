extern float g_filter_fade_frames;
extern int g_filter_alpha;

extern void Sg_FilterAdd(int, int, int, int);

/* DEBT(TYPE): The ring dispatcher passes the entry argument to on_start
 * and discards the result. The retail setter leaves v0 untouched. An int
 * definition with no return reproduces its scratch-register allocation. */
int effect_filter_fade_out_start(int entry_arg)
{
    g_filter_alpha = 128;
}

int effect_filter_fade_out_step(void)
{
    int t;
    g_filter_alpha = (int)((float)g_filter_alpha - (128.0f / g_filter_fade_frames));
    t = g_filter_alpha;
    g_filter_alpha = (t < 0) ? 0 : ((t > 128) ? 128 : t);
    Sg_FilterAdd(0x60, 0x60, 0x60, g_filter_alpha);
    return g_filter_alpha != 0;
}
