/* One function shared by containers 09351, 09649: the includer defines SHARED_FN and SHARED_S*, the overlay symbols it uses, and declares the types and externs. */
void SHARED_FN(void)
{
    Vec4Q v0;
    Vec4Q v1;
    Vec4Q v2;
    float ang;

    SHARED_S1(-1, &v0, 0);
    SHARED_S2(&v1);
    SHARED_S3(&v2, &v0, &v1);
    ang = -v2.f[1] + 1.5707964f;
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    v2.f[1] = ang;
    MsSetChrTargetDir((int)SHARED_S4(-1), 1, v2.f[1]);
}
