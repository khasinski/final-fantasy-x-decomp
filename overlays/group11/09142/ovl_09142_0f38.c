#include "common.h"
#include "ovl_resident.h"

extern s32 MsGetChrModelID(s32);
extern float Ch_GetThicknessBtl(void *);

float func_01B00F38(s32 a0)
{
    s32 id = MsGetChrModelID(a0);
    void *p = MsGetChrHandle(a0);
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
