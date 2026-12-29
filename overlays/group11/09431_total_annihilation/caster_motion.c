#include "common.h"

#include "shared/battle/resident_api.h"
typedef struct {
    u8 pad00[84];
    s32 chr_id;
} CasterCharacter;

typedef struct {
    u8 pad00[24];
    s32 state;
    u8 pad1c[24];
    s32 timer;
    u8 pad38[4];
    CasterCharacter *character;
} CasterMotionWork;

typedef struct {
    void *task;
    CasterMotionWork *data;
} CasterMotionCall;

extern void EgoListItm_unlink(void **msg);

void total_annihilation_caster_motion_task(CasterMotionCall *arg)
{
    CasterMotionWork *data = arg->data;
    CasterCharacter *character = data->character;

    for (;;) {
        switch (data->state) {
        case 0:
            MsEffectSetMotion(character->chr_id, 186);
            data->state++;
            break;
        case 1:
            if (MsEffectCheckMotion(character->chr_id) != 0) {
                MsEffectSetMotion(character->chr_id, 187);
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
            MsEffectSetMotion(character->chr_id, 188);
            data->state++;
            break;
        case 11:
            if (MsEffectCheckMotion(character->chr_id) != 0) {
                data->state = 20;
                continue;
            }
            break;
        case 20:
            MsEffectSetMotion(character->chr_id, 190);
            data->state++;
            break;
        case 21:
            if (MsEffectCheckMotion(character->chr_id) != 0) {
                void *task;
                task = arg->task;
                EgoListItm_unlink(&task);
                data->state = 20000;
            }
            break;
        }
        data->timer++;
        break;
    }
}
