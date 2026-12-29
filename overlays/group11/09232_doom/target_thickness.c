#include "common.h"
#include "shared/battle/resident_api.h"
#include "reaper_state.h"

extern s32 MsGetChrModelID(s32);

float doom_get_target_thickness(s32 chr_id) {
    s32 id = MsGetChrModelID(chr_id);
    void *p = MsGetChrHandle(chr_id);
    float ret;

    switch (id) {
        case 0x1015:
            ret = Ch_GetThicknessBtl(p) + 18.0f;
            break;
        case 0x102D:
            ret = Ch_GetThicknessBtl(p) + 45.0f;
            break;
        case 0x1127:
            ret = Ch_GetThicknessBtl(p) + 20.0f;
            break;
        case 0x108C:
            ret = Ch_GetThicknessBtl(p) + 110.0f;
            break;
        case 0x111A:
            ret = Ch_GetThicknessBtl(p) + 25.0f;
            break;
        case 0x112C:
            ret = Ch_GetThicknessBtl(p) + 40.0f;
            break;
        default:
            ret = Ch_GetThicknessBtl(p);
            break;
    }
    return ret;
}
