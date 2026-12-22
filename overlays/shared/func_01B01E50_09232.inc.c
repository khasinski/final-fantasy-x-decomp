/* One function shared by containers 09232, 09395, 09487, 09730: the includer defines SHARED_FN and SHARED_S*, the overlay symbols it uses, and declares the types and externs. */
int SHARED_FN(void)
{
    Sg_PLightAllocate(4);
    Sg_PLightDefine(0, 0.0f, 0.0f, 0.0f, 0xFF, 0xFF, 0xFF, 0, 100.0f);
    Sg_PLightDefine(1, 0.0f, 0.0f, 0.0f, 1, 1, 1, 1, 100.0f);
    Sg_PLightDefine(2, 0.0f, 0.0f, 0.0f, 1, 1, 1, 2, 100.0f);
    Sg_PLightDefine(3, 0.0f, 0.0f, 0.0f, 1, 1, 1, 3, 100.0f);
    Ch_PLightSetEnable((struct Chr *)SHARED_S1, 0xF);
    Ch_SetCalcNorm(SHARED_S1, 1);
    return 1;
}
