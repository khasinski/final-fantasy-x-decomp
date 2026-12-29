/* One function shared by containers 09708, 09710: the includer defines SHARED_FIRST_CHR, SHARED_FIRST_SURFACE_Y, SHARED_SECOND_CHR and SHARED_SECOND_SURFACE_Y and declares the types and externs. */
int lake_ripple_light_update(Slot80 *slot)
{
    float m[4][4];

    if (slot - g_ripple_light_parts == 0) {
        lake_build_surface_mtx_bone3(m, SHARED_FIRST_CHR, SHARED_FIRST_SURFACE_Y, slot->pose.scale[0]);
    } else {
        lake_build_surface_mtx_bone3(m, SHARED_SECOND_CHR, SHARED_SECOND_SURFACE_Y, slot->pose.scale[0]);
    }
    sceVu0CopyMatrix(&g_pppWorldMatrix, m);
    sceVu0MulMatrix(&g_pppWorldViewMatrix, &g_pppCameraMatrix, &g_pppWorldMatrix);
    sceVu0MulMatrix(&g_pppWorldScreenMatrix, &g_pppScreenMatrix, &g_pppWorldViewMatrix);
    return RunLoopingPart(slot, 5);
}
