#include "p9_overlay.h"

/* Effect slot lookup (family F9, TU rank 344, file09206). */

extern int D_01B115A8;
extern EffectCamera D_01B115B0[];

EffectCamera *effect_camera_get_slot(int i)
{
    if (i == -1) {
        i = D_01B115A8;
    }
    return &D_01B115B0[i];
}
