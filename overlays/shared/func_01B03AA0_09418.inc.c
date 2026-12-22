/* One function shared by containers 09418, 09525: the includer defines SHARED_FN and SHARED_S*, the overlay symbols it uses, and declares the types and externs. */
void SHARED_FN(float *a0, u_long128 *pts, int n)
{
    float mtx[16];
    u_long128 *cur = &pts[SHARED_S1];

    SHARED_S2 = *cur;
    SHARED_S3(&SHARED_S2, 0, 0);
    if (SHARED_S4 != 0) {
        if (SHARED_S5 & 0x100) {
            SHARED_S6((float (*)[4])pts, n);
        } else if (SHARED_S7 < 2) {
            if (SHARED_S5 & 2) {
                SHARED_S1++;
                if (SHARED_S1 >= n) {
                    SHARED_S1 = 0;
                }
            reload:
                cur = &pts[SHARED_S1];
                SHARED_S2 = *cur;
            } else if (SHARED_S5 & 1) {
                SHARED_S1--;
                if (SHARED_S1 < 0) {
                    SHARED_S1 = n - 1;
                }
                goto reload; /* goto: shared point-reload tail with previous branch */
            }
        }
        *cur = SHARED_S2;
        func_002EF240(SHARED_S8, ((float *)cur)[0], ((float *)cur)[1], ((float *)cur)[2]);
        op_spline_xyz_table(a0, (float *)pts, n);
    }
    SHARED_S9();
    sceVu0MulMatrix(mtx, g_pppScreenMatrix, g_pppCameraMatrix);
    op_spline_draw_path3(pts, a0, n, mtx, SHARED_S10);
}
