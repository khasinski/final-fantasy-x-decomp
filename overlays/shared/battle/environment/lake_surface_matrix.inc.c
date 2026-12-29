/* 09089, 09708, 09710: the matrix of the water surface at a character. It looks along the level part of the second axis of bone 3 and stands
 * where the bone is, but at `height`. The includer defines lake_build_surface_mtx_bone3 and the three functions chr_get_elem_mtx_normalized to mtx_make_scale_uniform. */
struct Chr;

void lake_build_surface_mtx_bone3(void *out, struct Chr *chr, float height, float scale)
{
    float surface_mtx[4][4];
    float bone_mtx[4][4];
    float scale_mtx[4][4];
    float dir[4];

    chr_get_elem_mtx_normalized(chr, 3, bone_mtx);
    sceVu0CopyVector(dir, bone_mtx[1]);
    dir[1] = 0.0f;
    mtx_look_dir(surface_mtx, dir);
    sceVu0CopyVector(surface_mtx[3], bone_mtx[3]);
    surface_mtx[3][1] = height;
    mtx_make_scale_uniform(scale_mtx, scale);
    sceVu0MulMatrix(out, surface_mtx, scale_mtx);
}
