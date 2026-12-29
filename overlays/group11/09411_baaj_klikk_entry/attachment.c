/* 09411 bone position copy helper (84 B, 09411 @ 0x01B00CC8). */

#include "shared/battle/effect_types.h"
#include "vu0.h"

struct Chr;
extern struct Chr *effect_target_get_handle(int);
extern void Ch_OptposGetMatrix(struct Chr *a, s32 b, sptr c, void *d);

void klikk_appear_attach_opt2_cb(P8PObj *spray)
{
    Ch_OptposGetMatrix(effect_target_get_handle(-1), 2, 0, spray->basis.matrix);
    spray->mode = 2;
    MMI_COPY_VEC_A3(&spray->trans, &spray->basis.mtx[3]);
}
