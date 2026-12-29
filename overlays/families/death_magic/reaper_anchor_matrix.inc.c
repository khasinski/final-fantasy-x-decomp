/* One function shared by containers 09487, 09730; the includer declares the types and externs. */
void reaper_compute_anchor_mtx(float (*dst)[4], struct Chr *chr)
{
    float mat[4][4];
    float v[4];
    float thickness;

    Ch_GetRootGlobalMatrix(chr, mat);
    mtx_normalize_3x3(mat);
    thickness = Ch_GetThicknessBtl(chr);
    sceVu0ScaleVectorXYZ(v, mat[2], -(thickness + g_reaper_anchor_back_dist));
    sceVu0AddVector(mat[3], mat[3], v);
    mat[3][1] += g_reaper_anchor_offset_y;
    sceVu0CopyMatrix(dst, mat);
    sceVu0CopyVector(g_reaper_anchor_pos, dst[3]);
}
