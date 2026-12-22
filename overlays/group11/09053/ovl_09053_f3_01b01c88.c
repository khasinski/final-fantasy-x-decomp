#include "p7_overlay.h"

/* F3 TU rank 61. */

void func_01B01C88(int idx, int a1, int a2, float *out)
{
    Ch_ElemGetPos(func_01B01630(idx), a1, (struct Vec4 *)a2, (struct Vec4 *)out);
    out[3] = 1.0f;
}

void func_01B01CE8(int idx, int a1, float *out)
{
    Ch_OptposGet(func_01B01630(idx), a1, out);
    out[3] = 1.0f;
}
