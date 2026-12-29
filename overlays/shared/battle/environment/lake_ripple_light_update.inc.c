/* One function shared by containers 09708, 09710: the includer defines SHARED_FN and SHARED_S*, the overlay symbols it uses, and declares the types and externs. */
int SHARED_FN(Slot80 *p)
{
    float m[4][4];

    if (p - SHARED_S1 == 0) {
        SHARED_S2(m, SHARED_S3, SHARED_S4, p->pose.scale[0]);
    } else {
        SHARED_S2(m, SHARED_S5, SHARED_S6, p->pose.scale[0]);
    }
    sceVu0CopyMatrix(&g_pppWorldMatrix, m);
    sceVu0MulMatrix(&g_pppWorldViewMatrix, &g_pppCameraMatrix, &g_pppWorldMatrix);
    sceVu0MulMatrix(&g_pppWorldScreenMatrix, &g_pppScreenMatrix, &g_pppWorldViewMatrix);
    return RunLoopingPart(p, 5);
}
