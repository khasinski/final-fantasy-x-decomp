/* One function shared by containers 09748, 09749, 09751, 09752; the includer declares the types and externs. */
void particle_slot_update_active(OefParticleSlot *slot)
{
    if (slot->effect.enabled != 0) {
        pppSetMatrix(&slot->runtime);
        sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
        sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        if (_pppRunPart(&slot->runtime, PARTICLE_STEP_CALLBACKS) != 0) {
            slot->effect.enabled = 0;
        }
    }
}
