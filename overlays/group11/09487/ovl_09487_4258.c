#include "common.h"
#include "p7_overlay.h"

extern float D_01B00AA0;
extern int D_01B00AC4;


int death_fury_screen_darken_step(void)
{
    float v[4];
    int c[4];
    float a;

    if (D_01B00AC4 != 0) {
        D_01B00AA0 += 0.035000002f;
        D_01B00AA0 = (D_01B00AA0 < 0.30000001192092896f) ? 0.30000001192092896f : ((D_01B00AA0 > 1.0f) ? 1.0f : D_01B00AA0);
        if (D_01B00AA0 == 1.0f) {
            return 0;
        }
    } else {
        D_01B00AA0 -= 0.046666666865348816f;
        D_01B00AA0 = (D_01B00AA0 < 0.30000001192092896f) ? 0.30000001192092896f : ((D_01B00AA0 > 1.0f) ? 1.0f : D_01B00AA0);
    }
    a = D_01B00AA0;
    c[0] = 0x80;
    c[1] = 0x80;
    c[2] = 0x80;
    c[3] = 0x80;
    v[0] = a;
    v[1] = a;
    v[2] = a;
    v[3] = a;
    yiSetColorScale(v);
    yiSetColorOffset(c);
    return 1;
}
