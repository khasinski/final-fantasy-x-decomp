/* One function shared by containers 09142, 09232, 09575; the includer declares the types and externs. */
void effect_debug_draw_line_3d(void *mtx, float *p0, float *p1, u64 rgba)
{
    float cur[4];
    float step[4];
    float proj[4];
    ClipVert vcur;
    ClipVert vprev;
    int i;

    step[0] = (p1[0] - p0[0]) * 0.125f;
    step[1] = (p1[1] - p0[1]) * 0.125f;
    step[2] = (p1[2] - p0[2]) * 0.125f;
    cur[0] = p0[0];
    cur[1] = p0[1];
    cur[2] = p0[2];
    cur[3] = 1.0f;
    effect_debug_line_pkt_alloc();
    i = 9;
    do {
        sceVu0ApplyMatrix(proj, mtx, cur);
        if (proj[3] > 0.0f) {
            sceVu0DivVectorXYZ(proj, proj, proj[3]);
            if (sceVu0ClipScreen(proj) == 0) {
                vu0_ftoi4_xy(&vcur.x, proj);
                vcur.screenW = proj[3];
                vcur.clipped = 0;
            } else {
                vcur.clipped = 1;
            }
        } else {
            vcur.clipped = 1;
        }
        if (i != 9 && vcur.clipped == 0 && vprev.clipped == 0) {
            effect_debug_emit_line_xyz(vprev.x, vprev.y, vprev.z, vcur.x, vcur.y, vcur.z, rgba);
        }
        i--;
        vprev = vcur;
        cur[0] += step[0];
        cur[1] += step[1];
        cur[2] += step[2];
    } while (i != 0);
    effect_debug_line_pkt_free();
}
