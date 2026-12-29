/* One function shared by containers 09418, 09525; the includer declares the types and externs. */
void debug_draw_axis_cross(void)
{
    float pts[6][4];
    float mtx[16];
    float *p = (float *)&g_debug_cursor_pos;

    pts[0][0] = pts[1][0] = pts[2][0] = pts[3][0] = pts[4][0] = pts[5][0] = p[0];
    pts[0][1] = pts[1][1] = pts[2][1] = pts[3][1] = pts[4][1] = pts[5][1] = p[1];
    pts[0][2] = pts[1][2] = pts[2][2] = pts[3][2] = pts[4][2] = pts[5][2] = p[2];
    pts[0][0] -= 50.0f;
    pts[1][0] += 50.0f;
    pts[2][1] -= 50.0f;
    pts[3][1] += 50.0f;
    pts[4][2] -= 50.0f;
    pts[5][2] += 50.0f;
    sceVu0MulMatrix(mtx, g_pppScreenMatrix, g_pppCameraMatrix);
    debug_draw_subdivided_line(mtx, pts[0], pts[1], 0x3F800000FF8080FFULL);
    debug_draw_subdivided_line(mtx, pts[2], pts[3], 0x3F800000FF80FF80ULL);
    debug_draw_subdivided_line(mtx, pts[4], pts[5], 0x3F800000FF80FFFFULL);
}
