/* One function shared by containers 09436, 09493: the includer defines SHARED_FN and SHARED_S*, the overlay symbols it uses, and declares the types and externs. */
void SHARED_FN(P8PObj *ctx)
{
    sceVu0FMATRIX m;
    sceVu0FVECTOR v;
    void *s0;
    float s;

    s0 = SHARED_S1(-1, 0);
    Ch_ElemGetMatrix(s0, 0, m);
    s = 1000.0f / Ch_GetDataScale(s0);
    sceVu0ScaleVectorXYZ(m[0], m[0], s);
    sceVu0ScaleVectorXYZ(m[1], m[1], s);
    sceVu0ScaleVectorXYZ(m[2], m[2], s);
    v[0] = 0.0f;
    v[1] = 7.0f;
    v[2] = 0.0f;
    v[3] = 1.0f;
    sceVu0ApplyMatrix(ctx->trans.f, m, v);
}
