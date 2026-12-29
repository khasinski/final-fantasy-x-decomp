extern float g_reaper_alpha;
extern void effect_chr_build_mdc_delhide(void);

int reaper_fade_init(void)
{
    effect_chr_build_mdc_delhide();
    g_reaper_alpha = 1.0f;
    return 1;
}
