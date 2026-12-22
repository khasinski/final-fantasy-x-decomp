/* One function shared by containers 09194, 09647: the includer defines SHARED_FN and declares the types and externs. */
static __inline__ void SHARED_FN(float *dst)
{
    float pos[4];
    float sum[4];
    float origin[4];
    s32 i;
    s32 n;

    n = 0;
    sceVu0CopyVector(origin, D_01B00FB0);
    sum[0] = 0.0f;
    sum[1] = 0.0f;
    sum[2] = 0.0f;
    sum[3] = 1.0f;
    for (i = 0; i < D_01B00684; i++) {
        if (MsEffectGetTargetFlag(D_01B00690[i])) {
            MsGetChrBtlPos(D_01B00690[i], pos);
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
