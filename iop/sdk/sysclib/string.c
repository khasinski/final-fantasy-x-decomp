#include "sysclib.h"

static int digit_value(char c)
{
    int value;

    if (isdigit(c))
        value = c - '0';
    else if (isalpha(c))
        value = tolower(c) - 'a' + 10;
    else
        value = 9999999;
    return value;
}

char *strcat(char *dst, const char *src)
{
    char *ret;

    if (dst == NULL || src == NULL)
        return NULL;
    if (dst + strlen(dst) != src + strlen(src)) {
        ret = dst;
        while (*dst++)
            ;
        dst--;
        while ((*dst++ = *src++))
            ;
        return ret;
    }
    return NULL;
}

char *strchr(const char *s, int c)
{
    if (s == NULL)
        return NULL;
    do {
        if (*s == (char)c)
            return (char *)s;
    } while (*s++);
    return NULL;
}

int strcmp(const char *a, const char *b)
{
    if (a == NULL || b == NULL) {
        if (a == b)
            return 0;
        if (a == NULL)
            return -1;
        return 1;
    }
    while (*a == *b++) {
        if (*a++ == 0)
            return 0;
    }
    return *a - *--b;
}

char *strcpy(char *dst, const char *src)
{
    char *ret;

    if (dst == NULL || src == NULL)
        return NULL;
    ret = dst;
    while ((*dst++ = *src++))
        ;
    return ret;
}

int strcspn(const char *s, const char *reject)
{
    const char *start = s;
    const char *r;

    for (; *s; s++) {
        for (r = reject; *r && *r != *s; r++)
            ;
        if (*r)
            break;
    }
    return s - start;
}

char *index(const char *s, int c)
{
    if (s == NULL)
        return NULL;
    do {
        if (*s == (char)c)
            return (char *)s;
    } while (*s++);
    return NULL;
}

char *rindex(const char *s, int c)
{
    const char *start = s;

    if (s == NULL)
        return NULL;
    while (*s++)
        ;
    s--;
    do {
        if (*s == (char)c)
            return (char *)s;
    } while (start < s--);
    return NULL;
}

int strlen(const char *s)
{
    int n = 0;

    if (s == NULL)
        return 0;
    while (*s++)
        n++;
    return n;
}

char *strncat(char *dst, const char *src, int n)
{
    char *ret;

    if (dst == NULL || src == NULL)
        return NULL;
    ret = dst;
    while (*dst++)
        ;
    dst--;
    while ((*dst++ = *src++)) {
        if (--n < 0) {
            dst[-1] = 0;
            break;
        }
    }
    return ret;
}

int strncmp(const char *a, const char *b, int n)
{
    if (a == NULL || b == NULL) {
        if (a == b)
            return 0;
        if (a == NULL)
            return -1;
        return 1;
    }
    while (--n >= 0 && *a == *b++) {
        if (*a++ == 0)
            return 0;
    }
    if (n < 0)
        return 0;
    return *a - *--b;
}

char *strncpy(char *dst, const char *src, int n)
{
    char *ret;
    int i;

    if (dst == NULL || src == NULL)
        return NULL;
    for (i = 0, ret = dst; i < n; i++) {
        if ((*dst++ = *src++) == 0) {
            while (++i < n)
                *dst++ = 0;
            return ret;
        }
    }
    return ret;
}

char *strpbrk(const char *s, const char *accept)
{
    const char *a;

    for (; *s; s++) {
        for (a = accept; *a;) {
            if (*a++ == *s)
                return (char *)s;
        }
    }
    return NULL;
}

char *strrchr(const char *s, int c)
{
    const char *start = s;

    if (s == NULL)
        return NULL;
    while (*s++)
        ;
    s--;
    do {
        if (*s == (char)c)
            return (char *)s;
    } while (start < s--);
    return NULL;
}

int strspn(const char *s, const char *accept)
{
    const char *start = s;
    const char *a;

    for (; *s; s++) {
        for (a = accept; *a && *a != *s; a++)
            ;
        if (!*a)
            break;
    }
    return s - start;
}

char *strstr(const char *haystack, const char *needle)
{
    const char *h, *n;

    if (*needle == 0)
        return (char *)haystack;
    for (; *haystack; haystack++) {
        h = haystack;
        n = needle;
        for (;;) {
            if (*n == 0)
                return (char *)haystack;
            if (*h == 0)
                return NULL;
            if (*h++ != *n)
                break;
            n++;
        }
    }
    return NULL;
}

char *strtok(char *s, const char *delim)
{
    static char *save = NULL;
    const char *d;
    char *tok;
    char c;
    int found;

    if (s == NULL && (s = save) == NULL)
        return NULL;
    while ((c = *s++) != 0) {
        found = 0;
        for (d = delim; *d; d++) {
            if (*d == c) {
                found = 1;
                break;
            }
        }
        if (!found)
            break;
    }
    if (c == 0) {
        save = NULL;
        return NULL;
    }
    tok = s - 1;
    while ((c = *s++) != 0) {
        for (d = delim; *d;) {
            if (*d++ == c) {
                s[-1] = 0;
                save = s;
                return tok;
            }
        }
    }
    save = NULL;
    return tok;
}

long strtol(const char *s, char **endp, int base)
{
    int sign = 1;
    long result = 0;
    int d;

    if (s == NULL)
        return 0;
    while (isspace(*s))
        s++;
    while (*s == '-') {
        s++;
        sign = -sign;
    }
    if (base < 2 || base > 36)
        base = 0;
    if (base == 0)
        base = 10;
    if (*s == '0') {
        s++;
        switch (*s) {
        case 'X':
        case 'x':
            s++;
            base = 16;
            break;
        case 'B':
        case 'b':
            s++;
            base = 2;
            break;
        }
    } else if (toupper(*s) == 'O') {
        s++;
        base = 8;
    }
    while ((d = digit_value(*s++)) < base)
    {
        result *= base;
        result += d;
    }
    s--;
    if (endp != NULL)
        *endp = (char *)s;
    return result * sign;
}

char *atob(char *s, int *result)
{
    char *end;

    *result = strtol(s, &end, 10);
    return end;
}

unsigned long strtoul(const char *s, char **endp, int base)
{
    unsigned long result = 0;
    unsigned int d;

    if (s == NULL)
        return 0;
    while (isspace(*s))
        s++;
    if (base < 2 || base > 36)
        base = 0;
    if (base == 0)
        base = 10;
    if (*s == '0') {
        s++;
        switch (*s) {
        case 'X':
        case 'x':
            s++;
            base = 16;
            break;
        case 'B':
        case 'b':
            s++;
            base = 2;
            break;
        }
    } else if (toupper(*s) == 'O') {
        s++;
        base = 8;
    }
    while ((d = digit_value(*s++)) < base)
    {
        result *= base;
        result += d;
    }
    s--;
    if (endp != NULL)
        *endp = (char *)s;
    return result;
}
