/* One function shared by containers 09437, 09494: the includer defines SHARED_FN and declares the types and externs. */
void SHARED_FN(void)
{
    Ovl09494Work *w = D_01B0A310;
    float a;
    float b;
    int h;

    func_01B03918(2, &w->v1C10);
    a = w->f1F10 + 2.3561945f;
    if (a > 3.1415927f) {
        a -= 6.2831855f;
    } else if (a < -3.1415927f) {
        a += 6.2831855f;
    }
    h = func_01B03630(2);
    b = 4.712389f - a;
    if (b > 3.1415927f) {
        b -= 6.2831855f;
    } else if (b < -3.1415927f) {
        b += 6.2831855f;
    }
    Ch_SetDirF(h, b);
}
