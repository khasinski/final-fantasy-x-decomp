/* One function shared by containers 09487, 09730: the includer defines SHARED_FN and declares the types and externs. */
int SHARED_FN(Slot80 *p)
{
    DISC_WORD(PppPdt) *arr = DISC_PTR(DISC_WORD(PppPdt), D_01B007B0->parts);
    float s;

    SelectParticleHeap(&D_01B007B8);
    _pppStartPart(p, 0x1000, DISC_PTR(PppPdt, arr[3]), 1);
    D_01B00AB0[0] = 0.0f;
    D_01B00AB0[1] = 4.999995231628418f;
    D_01B00AB0[2] = -8.5999275f;
    D_01B00AB0[3] = 1.0f;
    sceVu0CopyVector(&p->pose.position.x, D_01B00A00);
    s = D_01B00748 * D_01B00760;
    p->pose.scale[3] = 1.0f;
    p->pose.angles[3] = 1;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.scale[0] = s;
    p->pose.scale[1] = s;
    p->pose.scale[2] = s;
    return 1;
}
