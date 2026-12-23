extern float D_01B00AC0;
extern void effect_chr_build_mdc_delhide(void);

int reaper_fade_init(void)
{
    effect_chr_build_mdc_delhide();
    D_01B00AC0 = 1.0f;
    return 1;
}
