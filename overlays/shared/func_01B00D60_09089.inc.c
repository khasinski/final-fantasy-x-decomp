/* One function shared by containers 09089, 09710: the includer defines SHARED_FN and SHARED_S*, the overlay symbols it uses, and declares the types and externs. */
void SHARED_FN(void *out, void *a1, float f0, float f1)
{
    float m0[4][4];
    float m1[4][4];
    float m2[4][4];
    float v0[4];

    SHARED_S1(a1, 3, m1);
    sceVu0CopyVector(v0, m1[1]);
    v0[1] = 0.0f;
    SHARED_S2(m0, v0);
    sceVu0CopyVector(m0[3], m1[3]);
    m0[3][1] = f0;
    SHARED_S3(m2, f1);
    sceVu0MulMatrix(out, m0, m2);
}
