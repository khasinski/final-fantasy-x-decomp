/* The bubble at the head of Tidus: one function of 09521 and 09530. The includer defines SPLASH_BUBBLE_UPDATE. */
int SPLASH_BUBBLE_UPDATE(void)
{
    Ch_ElemGetPos(g_tidus_chr, 0x66, 0, (struct Vec4 *)g_bubble_pos);
    g_bubble_pos[1] -= 0.2f;
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    g_bubble_part.pose.position.x = g_bubble_pos[0];
    g_bubble_part.pose.position.y = g_bubble_pos[1];
    g_bubble_part.pose.position.z = g_bubble_pos[2];
    pppSetMatrix(&g_bubble_part);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppRunPart(&g_bubble_part, PARTICLE_STEP_CALLBACKS);
    return 1;
}
