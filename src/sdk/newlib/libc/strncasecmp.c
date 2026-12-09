#include "common.h"
#include "ffx/v7.h"

int func_002F0978(const char *s1, const char *s2, u32 n)
{
    if (n == 0) {
        return 0;
    }
    while (n-- != 0 && v7_tolower(*s1) == v7_tolower(*s2)) {
        if (n == 0 || *s1 == '\0' || *s2 == '\0') {
            break;
        }
        s1++;
        s2++;
    }
    return v7_tolower(*(u8 *)s1) - v7_tolower(*(u8 *)s2);
}
