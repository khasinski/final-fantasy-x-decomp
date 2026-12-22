/* One function shared by containers 09044, 09065, 09168, 09169, 09192, 09198, 09214, 09327, 09335, 09466, 09613, 09651, 09652, 09750, 09754: the includer defines SHARED_FN and SHARED_S*, the overlay symbols it uses, and declares the types and externs. */
void SHARED_FN(V6HeapOwner *o)
{
    HeapCfg *c;
    s16 i;
    int key;

    c = o->u.cfg;
    BindParticleResources(&SHARED_S1, c);
    g_PppCurrentHeapMgr = &SHARED_S1;
    key = (o->keyHigh << 16) + o->keyLow;
    for (i = 0; i < 64; i++) {
        if (SHARED_S2[i] == key) {
            goto found; /* goto: search hit: skip free-slot scan and error path */
        }
    }
    for (i = 0; i < 64; i++) {
        if (SHARED_S2[i] == 0) {
            goto alloc; /* goto: search hit: skip error path and free step */
        }
    }
    SHARED_S3(SHARED_S4);
    func_002EA328(1);
found:
    g_PppCurrentHeapMgr = &SHARED_S1;
    _pppAllFreePObject(&SHARED_S5[i]);
alloc:
    g_PppCurrentHeapMgr = &SHARED_S1;
    SHARED_S2[i] = key;
    o->slot = &SHARED_S5[i];
    _pppStartPart(&SHARED_S5[i], 0x1000, PARTICLE_PART(o->u.cfg->parts, o->partIndex), 1);
}
