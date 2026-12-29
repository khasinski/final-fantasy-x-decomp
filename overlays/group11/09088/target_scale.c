#include "shared/target/target_list_scene.h"

extern float Ch_GetScaleX(struct Chr *);
extern float Ch_GetScaleY(struct Chr *);
extern float Ch_GetScaleZ(struct Chr *);

void effect_target_get_scale(int idx, float *out)
{
    struct Chr *chr = effect_target_get_handle(idx);
    out[0] = Ch_GetScaleX(chr) * 0.01f;
    out[1] = Ch_GetScaleY(chr) * 0.01f;
    out[2] = Ch_GetScaleZ(chr) * 0.01f;
}
