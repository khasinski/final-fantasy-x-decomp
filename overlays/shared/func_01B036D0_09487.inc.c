/* One function shared by containers 09487, 09730: the includer defines SHARED_FN and declares the types and externs. */
void SHARED_FN(float (*dst)[4], struct Chr *a1)
{
    float mat[4][4];
    float v[4];
    float d;

    Ch_GetRootGlobalMatrix(a1, mat);
    mtx_normalize_3x3(mat);
    d = Ch_GetThicknessBtl(a1);
    sceVu0ScaleVectorXYZ(v, mat[2], -(d + D_01B0074C));
    sceVu0AddVector(mat[3], mat[3], v);
    mat[3][1] += D_01B00750;
    sceVu0CopyMatrix(dst, mat);
    sceVu0CopyVector(D_01B00A00, dst[3]);
}
