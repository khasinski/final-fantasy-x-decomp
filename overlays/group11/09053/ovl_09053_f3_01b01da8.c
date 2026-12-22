#include "p7_overlay.h"

/* F3 TU rank 70: func_01B01D68 matrix scaled by 1000 / effect_target_get_data_scale (rows 0..2). */

void func_01B01DA8(int idx, int a1, float *m)
{
    float s;

    func_01B01D68(idx, a1, m);
    s = 1000.0f / effect_target_get_data_scale(idx);
    sceVu0ScaleVectorXYZ(m, m, s);
    sceVu0ScaleVectorXYZ(m + 4, m + 4, s);
    sceVu0ScaleVectorXYZ(m + 8, m + 8, s);
}
