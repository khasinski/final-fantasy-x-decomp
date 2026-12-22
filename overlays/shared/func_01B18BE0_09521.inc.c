/* One function shared by containers 09521, 09530: the includer defines SHARED_FN and SHARED_S*, the overlay symbols it uses, and declares the types and externs. */
int SHARED_FN(void)
{
    SHARED_S1(SHARED_S2);
    g_PppCurrentHeapMgr = &SHARED_S3;
    _pppStartPart(&SHARED_S4, 0x1000, PARTICLE_PART(SHARED_S5->parts, 0), 1);
    SHARED_S4.pose.position.x = 0.0f;
    SHARED_S4.pose.position.y = 0.0f;
    SHARED_S4.pose.position.z = 0.0f;
    SHARED_S4.pose.position.w = 1.0f;
    SHARED_S4.pose.angles[0] = 0;
    SHARED_S4.pose.angles[1] = 0;
    SHARED_S4.pose.angles[2] = 0;
    SHARED_S4.pose.angles[3] = 1;
    SHARED_S4.pose.scale[2] = SHARED_S4.pose.scale[1] = SHARED_S4.pose.scale[0] = 0.0125f;
    SHARED_S4.pose.scale[3] = 1.0f;
    return 1;
}
