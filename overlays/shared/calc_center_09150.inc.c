/* One function shared by containers 09150, 09431, 09468, 09489: the includer defines SHARED_FN and SHARED_S*, the overlay symbols it uses, and declares the types and externs. */
static __inline__ void SHARED_FN(float *dst)
{
    float pos[4];
    float sum[4];
    float origin[4];
    s32 i;
    s32 n;

    n = 0;
    sceVu0CopyVector(origin, SHARED_S1);
    sum[0] = 0.0f;
    sum[1] = 0.0f;
    sum[2] = 0.0f;
    sum[3] = 1.0f;
    for (i = 0; i < SHARED_S2; i++) {
        if (MsEffectGetTargetFlag(SHARED_S3[i])) {
            MsGetChrBtlPos(SHARED_S3[i], pos);
            OVL_VEC3_OP("vsub", pos, pos, origin);
            OVL_VEC3_OP("vadd", sum, sum, pos);
            n++;
        }
    }
    {
        float inv = 1.0f / n;
        VU0_KE_SCALE_XYZ(pos, sum, inv);
    }
    OVL_VEC3_OP("vadd", dst, origin, pos);
    dst[3] = 1.0f;
}
