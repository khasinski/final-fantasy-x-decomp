/* One function shared by containers 09418, 09525: the includer defines SHARED_POINT_MESSAGE, SHARED_SPLINE_PACKET and SHARED_SPLINE_POINT_INDEX and declares the types and externs. */
void debug_spline_editor_update(float *table, u_long128 *pts, int n)
{
    float mtx[16];
    u_long128 *cur = &pts[SHARED_SPLINE_POINT_INDEX];

    g_debug_cursor_pos = *cur;
    effect_debug_pad_transform_ctrl(&g_debug_cursor_pos, 0, 0);
    if (g_debug_pad_held != 0) {
        if (g_debug_pad_trig & 0x100) {
            debug_print_vec4_array((float (*)[4])pts, n);
        } else if (g_debug_move_mode < 2) {
            if (g_debug_pad_trig & 2) {
                SHARED_SPLINE_POINT_INDEX++;
                if (SHARED_SPLINE_POINT_INDEX >= n) {
                    SHARED_SPLINE_POINT_INDEX = 0;
                }
            reload:
                cur = &pts[SHARED_SPLINE_POINT_INDEX];
                g_debug_cursor_pos = *cur;
            } else if (g_debug_pad_trig & 1) {
                SHARED_SPLINE_POINT_INDEX--;
                if (SHARED_SPLINE_POINT_INDEX < 0) {
                    SHARED_SPLINE_POINT_INDEX = n - 1;
                }
                goto reload; /* goto: shared point-reload tail with previous branch */
            }
        }
        *cur = g_debug_cursor_pos;
        printf(SHARED_POINT_MESSAGE, ((float *)cur)[0], ((float *)cur)[1], ((float *)cur)[2]);
        op_spline_xyz_table(table, (float *)pts, n);
    }
    debug_draw_axis_cross();
    sceVu0MulMatrix(mtx, g_pppScreenMatrix, g_pppCameraMatrix);
    op_spline_draw_path3(pts, table, n, mtx, SHARED_SPLINE_PACKET);
}
