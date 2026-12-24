/* One function shared by containers 09044, 09065, 09168, 09169, 09192, 09198, 09214, 09327, 09335, 09466, 09613, 09651, 09652, 09750, 09754: the includer defines SHARED_FN and SHARED_S*, the overlay symbols it uses, and declares the types and externs. */
int SHARED_FN(ScriptSub *o)
{
    Slot80 *s = o->work.particle;
    HeapCfg *c = o->data.particle.config;
    HeapMgr *m = &SHARED_S1;
    int r;

    g_PppCurrentHeapMgr = m;
    BindParticleResources(m, c);
    r = _pppRunPart(s, PARTICLE_STEP_CALLBACKS);
    if (r != 0) {
        g_PppCurrentHeapMgr = m;
        SHARED_S2[s->slotIndex] = 0;
        _pppAllFreePObject(s);
    }
    return r;
}
