/* One function shared by containers 09044, 09065, 09168, 09169, 09192, 09198, 09214, 09327, 09335, 09466, 09613, 09651, 09652, 09750, 09754: the includer defines SHARED_DEBUG_PRINTF and declares the types and externs. */
void opus_ovl_part_start(ScriptSub *sub)
{
    HeapCfg *c;
    s16 i;
    int key;

    c = sub->data.particle.config;
    BindParticleResources(&g_particle_heap_mgr, c);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    key = (sub->resourceIndex << 16) + sub->serial;
    for (i = 0; i < 64; i++) {
        if (g_particle_slot_keys[i] == key) {
            goto found; /* goto: search hit: skip free-slot scan and error path */
        }
    }
    for (i = 0; i < 64; i++) {
        if (g_particle_slot_keys[i] == 0) {
            goto alloc; /* goto: search hit: skip error path and free step */
        }
    }
    SHARED_DEBUG_PRINTF(g_msg_opus_no_particle_slot);
    func_002EA328(1);
found:
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppAllFreePObject(&g_particle_slots[i]);
alloc:
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    g_particle_slot_keys[i] = key;
    {
        Slot80 **particle = &sub->work.particle;
        *particle = &g_particle_slots[i];
    }
    _pppStartPart(&g_particle_slots[i], 0x1000, PARTICLE_PART(sub->data.particle.config->parts, sub->data.particle.partIndex), 1);
}
