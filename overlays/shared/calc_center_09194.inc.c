/* One function shared by containers 09194, 09647: the includer defines SHARED_FN and declares the types and externs. */
static __inline__ void SHARED_FN(float *dst)
{
    float pos[4];
    float sum[4];
    float origin[4];
    s32 i;
    s32 n;

    n = 0;
    sceVu0CopyVector(origin, g_caster_start_pos);
    sum[0] = 0.0f;
    sum[1] = 0.0f;
    sum[2] = 0.0f;
    sum[3] = 1.0f;
    for (i = 0; i < g_target_count; i++) {
        if (MsEffectGetTargetFlag(g_target_ids[i])) {
            MsGetChrBtlPos(g_target_ids[i], pos);
            OVL_VEC3_SUB(pos, pos, origin);
            OVL_VEC3_ADD(sum, sum, pos);
            n++;
        }
    }
    {
        float inv = 1.0f / n;
        VU0_KE_SCALE_XYZ(pos, sum, inv);
    }
    OVL_VEC3_ADD(dst, origin, pos);
    dst[3] = 1.0f;
}
