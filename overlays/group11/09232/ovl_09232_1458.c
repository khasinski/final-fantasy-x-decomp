extern float g_reaper_alpha;
extern void doom_mdc_delhide_init(void);

int doom_fade_init(void)
{
    doom_mdc_delhide_init();
    g_reaper_alpha = 1.0f;
    return 1;
}
