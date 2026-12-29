/* One function shared by containers 09232, 09395, 09487, 09730; the includer declares the types and externs. */
int effect_plight_init_4(void)
{
    Sg_PLightAllocate(4);
    Sg_PLightDefine(0, 0.0f, 0.0f, 0.0f, 100.0f, 0xFF, 0xFF, 0xFF, 0);
    Sg_PLightDefine(1, 0.0f, 0.0f, 0.0f, 100.0f, 1, 1, 1, 1);
    Sg_PLightDefine(2, 0.0f, 0.0f, 0.0f, 100.0f, 1, 1, 1, 2);
    Sg_PLightDefine(3, 0.0f, 0.0f, 0.0f, 100.0f, 1, 1, 1, 3);
    Ch_PLightSetEnable(g_reaper_chr, 0xF);
    Ch_SetCalcNorm(g_reaper_chr, 1);
    return 1;
}
