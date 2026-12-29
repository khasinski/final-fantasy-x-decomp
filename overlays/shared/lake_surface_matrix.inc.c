/* 09089, 09708, 09710: the matrix of the water surface at a character. It looks along the level part of the second axis of bone 3 and stands
 * where the bone is, but at `height`. The includer defines SHARED_FN and the three functions SHARED_S1 to SHARED_S3. */
struct Chr;

void SHARED_FN(void *out, struct Chr *chr, float height, float scale)
{
    float surface_mtx[4][4];
    float bone_mtx[4][4];
    float scale_mtx[4][4];
    float dir[4];

    SHARED_S1(chr, 3, bone_mtx);
    sceVu0CopyVector(dir, bone_mtx[1]);
    dir[1] = 0.0f;
    SHARED_S2(surface_mtx, dir);
    sceVu0CopyVector(surface_mtx[3], bone_mtx[3]);
    surface_mtx[3][1] = height;
    SHARED_S3(scale_mtx, scale);
    sceVu0MulMatrix(out, surface_mtx, scale_mtx);
}
