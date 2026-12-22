/* One function shared by containers 09713, 09713: the includer defines SHARED_FN and declares the types and externs. */
int SHARED_FN(void)
{
    int i;

    D_01B00858 = ((double)D_01B00858 < 0.0) ? 0.0f : (((double)D_01B00858 > 9.0) ? 9.0f : D_01B00858);
    for (i = 0; i < 10; i++) {
        func_01B04678(D_01B00660[i], 20.0f);
    }
    func_01B033E8(D_01B00660[(int)D_01B00858], 0, 0, 1.0f, 0, 0.0f);
    op_spline_xyz(&D_01B00B40, D_01B00660, &D_01B00B50, 3, D_01B00B2C);
    if (D_01B00868 == 0.0f) {
        D_01B00B2C += 1.0f / D_01B0085C;
    }
    if ((double)D_01B00B2C > 1.0) {
        return 0;
    }
    return 1;
}
