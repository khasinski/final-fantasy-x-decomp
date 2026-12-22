/* One function shared by containers 09487, 09730: the includer defines SHARED_FN and declares the types and externs. */
int SHARED_FN(Slot80 *a0)
{
    HeapCfg *cfg = D_01B007B0;
    DISC_WORD(PppPdt) *parts = DISC_PTR(DISC_WORD(PppPdt), cfg->parts);
    float s;

    SelectParticleHeap(&D_01B007B8);
    _pppStartPart(a0, 0x1000, DISC_PTR(PppPdt, parts[0]), 1);
    sceVu0CopyVector(&a0->pose.position.x, D_01B00A00);
    {
        float y = a0->pose.position.y + 1.0f;
        float f = D_01B00748;
        /* DEBT(REG): Keep one in $2 to avoid an extra move. */
        register int one __asm__("$2") = 1;
        a0->pose.angles[3] = one;
        a0->pose.angles[0] = 0;
        a0->pose.angles[1] = 0;
        a0->pose.position.y = y;
        a0->pose.angles[2] = 0;
        s = (float)((double)f * 0.057000000000000005);
    }
    a0->pose.scale[2] = a0->pose.scale[1] = a0->pose.scale[0] = s;
    a0->pose.scale[3] = 1.0f;
    return 1;
}
