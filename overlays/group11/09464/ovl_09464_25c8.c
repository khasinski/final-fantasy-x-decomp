#include "effect.h"
#include "ovl_resident.h"
#include "externs.h"

typedef struct {
    void *task;
} TaskArg_09464;

extern u16 D_01B016D8;
extern float D_01B016DC;

extern void MsEffectEndMotion(s32, s32);
extern s32 MsTestCheckMotion(s32);

void ovl_09464_25c8(TaskArg_09464 *ctx)
{
    switch (D_01B016D8) {
    case 0:
        D_01B016D8++;
        /* fallthrough */
    case 1:
        MsEffectSetMotion(D_01B00418, 0xB8);
        D_01B016DC = 0.0f;
        D_01B016D8 = 2;
        break;
    case 2:
        if (MsTestCheckMotion(D_01B00418) != 0) {
            MsEffectSetMotion(D_01B00418, 0xB9);
            func_01B021B0(&D_01B00E90);
            D_01B016D8 = 3;
        }
        break;
    case 3:
        if (D_01B016DC >= 0.8f) {
            MsEffectSetMotion(D_01B00418, 0xBA);
            D_01B016D8++;
        }
        break;
    case 4:
        if (MsTestCheckMotion(D_01B00418) != 0) {
            TaskArg_09464 arg;
            MsEffectEndMotion(D_01B00418, 0);
            arg.task = ctx->task;
            EgoListItm_unlink(&arg);
        }
        break;
    }
    D_01B016DC += (1.0f / 30.0f);
}
