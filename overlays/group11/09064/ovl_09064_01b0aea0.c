#include "common.h"
#include "ovl_resident.h"
#include "externs.h"

extern int D_01B0A9E0;
extern int D_01B00468;
extern void *D_01B00470[];
extern void *D_01B00338[];
extern int D_01B0A7B8;

extern void scan_draw_layered_blur(int, float);

int scan_blur_fade_step(void)
{
    if (D_01B00350 == 0) {
        if (D_01B0A9E0 >= 6) {
            D_01B00348 += 0.025000001f;
            if (D_01B00348 > 1.0f) {
                D_01B00348 = 1.0f;
            }
        }
    } else {
        D_01B00348 -= 0.025000001f;
        if (D_01B00348 < 0.0f) {
            D_01B00348 = 0.0f;
        }
    }
    scan_draw_layered_blur(D_01B0A7B0, D_01B00348);
    if (D_01B00350 != 0) {
        int i;
        for (i = 0; i < D_01B00468; i++) {
            Ch_DrawSetSituation(D_01B00470[i], 0);
        }
        for (i = 0; i < 2; i++) {
            if (D_01B00338[i] != 0) {
                Ch_DrawSetSituation(D_01B00338[i], 0);
            }
        }
        D_01B0A7B8 = 1;
        return 0;
    }
    return 1;
}
