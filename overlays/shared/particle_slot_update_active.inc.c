/* One function shared by containers 09748, 09749, 09751, 09752: the includer defines SHARED_FN and SHARED_S*, the overlay symbols it uses, and declares the types and externs. */
void SHARED_FN(OefParticleSlot *o)
{
    if (o->effect.enabled != 0) {
        pppSetMatrix(&o->runtime);
        sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
        sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
        g_PppCurrentHeapMgr = &SHARED_S1;
        if (_pppRunPart(&o->runtime, PARTICLE_STEP_CALLBACKS) != 0) {
            o->effect.enabled = 0;
        }
    }
}
