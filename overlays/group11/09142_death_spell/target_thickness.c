#include "common.h"
#include "shared/battle/resident_api.h"

extern s32 MsGetChrModelID(s32);
extern float Ch_GetThicknessBtl(void *);

float death_get_target_thickness(s32 chr_id)
{
    s32 id = MsGetChrModelID(chr_id);
    void *p = MsGetChrHandle(chr_id);
    float ret;

    switch (id) {
        case 0x1015:
            ret = Ch_GetThicknessBtl(p) + 20.0f;
            break;
        case 0x1077:
            ret = Ch_GetThicknessBtl(p) - 40.0f;
            break;
        case 0x1127:
            ret = Ch_GetThicknessBtl(p) + 20.0f;
            break;
        default:
            ret = Ch_GetThicknessBtl(p);
            break;
    }
    return ret;
}
