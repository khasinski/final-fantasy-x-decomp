#include "common.h"
#include "p7_overlay.h"

struct Chr;

float doom_get_target_thickness(int a0)
{
    int id = MsGetChrModelID(a0);
    struct Chr *h = MsGetChrHandle(a0);

    switch (id) {
    case 0x1015:
        return Ch_GetThicknessBtl(h) + 18.0f;
    case 0x102D:
        return Ch_GetThicknessBtl(h) + 45.0f;
    case 0x1127:
        return Ch_GetThicknessBtl(h) + 20.0f;
    case 0x108C:
        return Ch_GetThicknessBtl(h) + 110.0f;
    case 0x111A:
        return Ch_GetThicknessBtl(h) + 25.0f;
    case 0x112C:
        return Ch_GetThicknessBtl(h) + 40.0f;
    default:
        return Ch_GetThicknessBtl(h);
    }
}
