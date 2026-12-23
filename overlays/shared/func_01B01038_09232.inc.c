/* One function shared by containers 09232, 09734: the includer defines SHARED_FN and SHARED_S*, the overlay symbols it uses, and declares the types and externs. */
void SHARED_FN(float *s3, void *s4) {
    float m[16];
    float v40[4];
    float v50[4];
    float v60[4];
    float v70[4];
    float v80[4];
    float v90[4];
    float vA0[4];
    s32 r[2];
    float f20;

    Ch_GetRootGlobalMatrix(s4, m);
    sceVu0CopyVector(v40, &m[12]);
    r[0] = SHARED_S1(SHARED_S2);
    r[1] = SHARED_S1(SHARED_S3);
    if (r[0] == 1 && r[1] == 1) {
        sceVu0CopyVector(v50, &m[8]);
        sceVu0Normalize(v50, v50);
        sceVu0ScaleVectorXYZ(v50, v50, -1.0f);
    } else if (r[0] == 0 && r[1] == 0) {
        sceVu0CopyVector(v50, &m[8]);
        sceVu0Normalize(v50, v50);
        sceVu0ScaleVectorXYZ(v50, v50, -1.0f);
    } else {
        MsGetChrPos(SHARED_S3, v90);
        MsGetChrPos(SHARED_S2, vA0);
        sceVu0SubVector(v50, vA0, v90);
        sceVu0Normalize(v50, v50);
    }
    f20 = SHARED_S4(SHARED_S3) + g_target_thickness_bias;
    Ch_GetFixHeight(s4);
    Ch_OptposGet(s4, 16, v60);
    sceVu0ScaleVectorXYZ(v70, v50, f20 + g_reaper_target_distance);
    sceVu0AddVector(s3, v40, v70);
    MsGetMapCenter(v80);
    s3[1] += g_reaper_anchor_offset_y;
    MsEffectSetCameraBufFloat(0, g_reaper_target_distance);
    MsEffectSetCameraBufFloat(1, f20);
    MsEffectSetCameraBufFloat(2, s3[0]);
    MsEffectSetCameraBufFloat(3, s3[1]);
    MsEffectSetCameraBufFloat(4, s3[2]);
}
