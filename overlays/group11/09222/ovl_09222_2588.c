#include "common.h"

#include "ovl_msg_types.h"
#include "externs.h"
extern u8 D_01B00E90[];
extern u16 D_01B016D8;
extern float D_01B016DC;

extern void MsEffectEndMotion(s32, s32);
extern int MsEffectSetMotionAlias(s32, s32);
extern s32 MsTestCheckMotion(s32);
extern void seed_cannon_shot_start(void *);

void seed_cannon_scene_task(Arg4 *ctx)
{
    switch (D_01B016D8) {
    case 0:
        MsEffectSetMotionAlias(D_01B00418, 0xB2);
        D_01B016DC = 0.0f;
        D_01B016D8 = 2;
        break;
    case 2:
        D_01B016DC += (1.0f / 30.0f);
        if (D_01B016DC >= 0.85f) {
            seed_cannon_shot_start(D_01B00E90);
            D_01B016D8 = 3;
        }
        break;
    case 3:
        if (MsTestCheckMotion(D_01B00418) != 0) {
            Arg4 arg;
            MsEffectEndMotion(D_01B00418, 0);
            arg.p00 = ctx->p00;
            EgoListItm_unlink(&arg);
        }
        break;
    }
}
