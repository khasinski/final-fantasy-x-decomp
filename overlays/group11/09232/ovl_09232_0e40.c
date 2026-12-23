#include "common.h"
#include "ovl_resident.h"

extern s32 MsGetChrModelID(s32);
extern float Ch_GetThicknessBtl(void *);

float doom_get_target_thickness(s32 a0) {
    s32 id = MsGetChrModelID(a0);
    void *p = MsGetChrHandle(a0);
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
