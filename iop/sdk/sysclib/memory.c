#include "sysclib.h"

void *memchr(const void *s, int c, int n)
{
    const unsigned char *p = s;

    if (p != NULL) {
        for (; n > 0; n--) {
            if (*p == (unsigned char)c)
                return (void *)p;
            p++;
        }
    }
    return NULL;
}

int memcmp(const void *a, const void *b, int n)
{
    const unsigned char *p = a;
    const unsigned char *q = b;
    unsigned int c1, c2;

    for (; n > 0; n--, q++) {
        c1 = *p++;
        c2 = *q;
        if (c1 != c2)
            return (c1 < c2) ? -1 : 1;
    }
    return 0;
}

void *memcpy(void *dst, const void *src, int n)
{
    char *d;
    const char *s = src;

    if (dst == NULL)
        return NULL;
    if ((((int)dst | (int)src | n) & 3) == 0)
        return wmemcopy(dst, src, n);
    for (d = dst; n > 0; n--)
        *d++ = *s++;
    return dst;
}

void *memmove(void *dst, const void *src, int n)
{
    char *d = dst;
    const char *s = src;

    if (dst == NULL)
        return NULL;
    if (d >= s) {
        for (n--; n >= 0; n--)
            d[n] = s[n];
    } else {
        for (; n > 0; n--)
            *d++ = *s++;
    }
    return dst;
}

void *memset(void *dst, int c, int n)
{
    char *d;

    if (dst != NULL) {
        if (c == 0 && (((int)dst | n) & 3) == 0)
            return wmemset(dst, 0, n);
        for (d = dst; n > 0; n--)
            *d++ = c;
    }
    return dst;
}

int bcmp(const void *a, const void *b, int n)
{
    return memcmp(a, b, n);
}

void bcopy(const void *src, void *dst, int n)
{
    memmove(dst, src, n);
}

void bzero(void *dst, int n)
{
    memset(dst, 0, n);
}
