/* One function shared by containers 09487, 09730: the includer defines SHARED_FN and declares the types and externs. */
void SHARED_FN(float (*dst)[4], struct Chr *a1)
{
    float mat[4][4];
    float v[4];
    float d;

    func_00107378(a1, mat);
    func_01B04BB8(mat);
    d = func_001109E0(a1);
    func_002DD998(v, mat[2], -(d + D_01B0074C));
    func_002DD020(mat[3], mat[3], v);
    mat[3][1] += D_01B00750;
    func_002DD0C0(dst, mat);
    func_002DD0B0(D_01B00A00, dst[3]);
}
