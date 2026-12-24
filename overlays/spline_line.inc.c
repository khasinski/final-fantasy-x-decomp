/* Points of a straight line from (x0, y0, z0) to (x1, y1, z1), and the spline table for them.
 * The includer defines SPLINE_INIT_LINE, the name of the function. */
void SPLINE_INIT_LINE(float *table, float (*pts)[4], int n,
                      float x0, float y0, float z0,
                      float x1, float y1, float z1)
{
    int i;
    float (*p)[4] = pts;

    for (i = 0; i < n; i++, p++) {
        float t = (float)i / (float)(n - 1);
        (*p)[0] = x0 + (x1 - x0) * t;
        (*p)[1] = y0 + (y1 - y0) * t;
        (*p)[2] = z0 + (z1 - z0) * t;
        (*p)[3] = 1.0f;
    }
    op_spline_xyz_table(table, pts[0], n);
}
