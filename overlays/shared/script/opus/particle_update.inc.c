/* One function shared by containers 09044, 09065, 09168, 09169, 09192, 09198, 09214, 09327, 09335, 09466, 09613, 09651, 09652, 09750, 09754; the includer declares the types and externs. */
int opus_ovl_part_run(ScriptSub *sub)
{
    Slot80 *s = sub->work.particle;
    HeapCfg *c = sub->data.particle.config;
    HeapMgr *m = &g_particle_heap_mgr;
    int r;

    g_PppCurrentHeapMgr = m;
    BindParticleResources(m, c);
    r = _pppRunPart(s, PARTICLE_STEP_CALLBACKS);
    if (r != 0) {
        g_PppCurrentHeapMgr = m;
        g_particle_slot_keys[s->slotIndex] = 0;
        _pppAllFreePObject(s);
    }
    return r;
}
