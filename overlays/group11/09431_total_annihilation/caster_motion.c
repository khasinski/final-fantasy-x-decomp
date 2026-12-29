#include "common.h"

#include "shared/battle/resident_api.h"
typedef struct {
    u8 pad00[84];
    s32 obj;
} Inner1a198;

typedef struct {
    u8 pad00[24];
    s32 state;
    u8 pad1c[24];
    s32 timer;
    u8 pad38[4];
    Inner1a198 *sub;
} Data1a198;

typedef struct {
    void *ctx0;
    Data1a198 *data;
} Arg1a198;

extern void EgoListItm_unlink(void **a0);

void total_annihilation_caster_motion_task(Arg1a198 *arg)
{
    Data1a198 *data = arg->data;
    Inner1a198 *sub = data->sub;

    for (;;) {
        switch (data->state) {
        case 0:
            MsEffectSetMotion(sub->obj, 186);
            data->state++;
            break;
        case 1:
            if (MsEffectCheckMotion(sub->obj) != 0) {
                MsEffectSetMotion(sub->obj, 187);
                data->timer = 0;
                data->state++;
            }
            break;
        case 2:
            if (data->timer < 89) {
                break;
            }
            data->state = 10;
            continue;
        case 10:
            MsEffectSetMotion(sub->obj, 188);
            data->state++;
            break;
        case 11:
            if (MsEffectCheckMotion(sub->obj) != 0) {
                data->state = 20;
                continue;
            }
            break;
        case 20:
            MsEffectSetMotion(sub->obj, 190);
            data->state++;
            break;
        case 21:
            if (MsEffectCheckMotion(sub->obj) != 0) {
                void *tmp;
                tmp = arg->ctx0;
                EgoListItm_unlink(&tmp);
                data->state = 20000;
            }
            break;
        }
        data->timer++;
        break;
    }
}
