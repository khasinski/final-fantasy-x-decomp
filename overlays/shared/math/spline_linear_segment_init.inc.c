/* One function shared by containers 09142, 09232, 09575; the includer declares the types and externs. */
void spline_init_linear_segment(float *table, float (*dst)[4], int n, float x0, float y0, float z0, float x1, float y1, float z1)
{
    int i;
    float (*p)[4] = dst;
    for (i = 0; i < n; i++, p++) {
        float t = (float)i / (float)(n - 1);
        (*p)[0] = x0 + (x1 - x0) * t;
        (*p)[1] = y0 + (y1 - y0) * t;
        (*p)[2] = z0 + (z1 - z0) * t;
        (*p)[3] = 1.0f;
    }
    op_spline_xyz_table(table, dst[0], n);
}
