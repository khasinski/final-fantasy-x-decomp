#include "common.h"

#include "ovl_resident.h"
extern float D_01B00A80;
extern s32 D_01B00AA8;

int reaper_render_enable_init(void)
{
    yiRenderEnable(4);
    D_01B00A80 = 1.0f;
    return 1;
}

int doom_screen_darken_update(void)
{
    float v[4];
    int c[4];
    float a;

    if (D_01B00AA8 >= 176) {
        D_01B00A80 += 0.035000002f;
        D_01B00A80 = (D_01B00A80 < 0.30000001192092896f) ? 0.30000001192092896f : ((D_01B00A80 > 1.0f) ? 1.0f : D_01B00A80);
        if (D_01B00A80 == 1.0f) {
            return 0;
        }
    } else {
        D_01B00A80 -= 0.046666666865348816f;
        D_01B00A80 = (D_01B00A80 < 0.30000001192092896f) ? 0.30000001192092896f : ((D_01B00A80 > 1.0f) ? 1.0f : D_01B00A80);
    }
    a = D_01B00A80;
    v[0] = a;
    v[1] = a;
    v[2] = a;
    v[3] = a;
    c[0] = 0x80;
    c[1] = 0x80;
    c[2] = 0x80;
    c[3] = 0x80;
    yiSetColorScale(v);
    yiSetColorOffset(c);
    return 1;
}
