#include "shared/target/target_list_scene.h"

#include "shared/battle/resident_api.h"
#include "target_mode.h"
extern void Ch_GetPos(struct Chr *, float *, float *, float *);
extern float Ch_GetJimen(struct Chr *);
extern s8 Ch_GetGravMode(struct Chr *chr);
extern void Ch_SetPos3(struct Chr *, float, float, float);
extern void Ch_SetPos(struct Chr *, float, float);

void effect_target_get_pos(int a0, float *out, int mode)
{
    float tmp[4];
    struct Chr *chr = effect_target_get_handle(a0);

    Ch_GetPos(chr, &out[0], &out[1], &out[2]);
    switch (mode) {
    case 0:
        break;
    case 1:
        Ch_OptposGet(chr, 6, tmp);
        out[1] = tmp[1];
        break;
    case 2:
        {
            float h = Ch_GetFixHeight(chr);
            Ch_OptposGet(chr, 6, tmp);
            out[1] = tmp[1] - h * 0.5f;
        }
        break;
    case 3:
        out[1] = Ch_GetJimen(chr);
        break;
    }
    out[3] = 1.0f;
}

void effect_target_set_pos(int a0, float *v)
{
    if (g_targets_mode == 0) {
        MsSetChrPos(effect_target_get_chr_id(a0), v);
    } else {
        struct Chr *chr = effect_target_get_handle(a0);
        if (Ch_GetGravMode(chr) == 0) {
            Ch_SetPos3(chr, v[0], v[1], v[2]);
        } else {
            Ch_SetPos(chr, v[0], v[2]);
        }
    }
}
