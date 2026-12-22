/* One function shared by containers 09487, 09730: the includer defines SHARED_FN and declares the types and externs. */
int SHARED_FN(Slot80 *p)
{
    HeapCfg *cfg = D_01B007B0;
    PppPdt **arr = cfg->parts;
    float s;
    float y;

    g_PppCurrentHeapMgr = h;
    _pppStartPart(p, 0x1000, arr[2], 1);
    sceVu0CopyVector(&p->pose.position.x, D_01B00A00);
    y = D_01B0075C;
    s = D_01B00748 * D_01B00758;
    p->pose.position.y += y;
    p->pose.angles[3] = 1;
    p->pose.scale[3] = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.scale[0] = s;
    p->pose.scale[1] = s;
    p->pose.scale[2] = s;
    return 1;
}
