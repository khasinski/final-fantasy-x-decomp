extern float D_01B00AC0;
extern void doom_mdc_delhide_init(void);

int doom_fade_init(void)
{
    doom_mdc_delhide_init();
    D_01B00AC0 = 1.0f;
    return 1;
}
