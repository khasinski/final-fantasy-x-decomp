/* SYSCLIB (IOPRP234.IMG) - Sony SDK "System_C_lib" 2.2 */
#ifndef SYSCLIB_H
#define SYSCLIB_H

#define NULL ((void *)0)

/* <stdarg.h> of gcc 2.8.1 for MIPS (va-mips.h): the argument is read from the end of its slot */
typedef char *va_list;
#define __va_rounded_size(type) (((sizeof(type) + sizeof(int) - 1) / sizeof(int)) * sizeof(int))
#define va_start(ap, last) ((ap) = (va_list)__builtin_next_arg(last))
#define va_arg(ap, type) \
    ((type *)(void *)((ap) = (char *)((__alignof__(type) > 4 ? ((int)(ap) + 8 - 1) & -8 : ((int)(ap) + 4 - 1) & -4) \
                                      + __va_rounded_size(type))))[-1]
#define va_end(ap)

/* ctype classes */
#define _U 0x01
#define _L 0x02
#define _N 0x04
#define _S 0x08
#define _P 0x10
#define _C 0x20
#define _X 0x40

typedef void (*print_callback_t)(void *context, int c);

/* The table lookup itself is defined with an int argument (it does not narrow it); see ctype.c. */
#ifndef SYSCLIB_CTYPE_C
char look_ctype_table(char c);
#endif
void *get_ctype_table(void);
char toupper(char c);
char tolower(char c);

#define isascii(c) ((unsigned)(c) <= 0x7f)
#define isupper(c) (look_ctype_table(c) & _U)
#define islower(c) (look_ctype_table(c) & _L)
#define isalpha(c) (look_ctype_table(c) & (_U | _L))
#define isdigit(c) (look_ctype_table(c) & _N)
#define isspace(c) (look_ctype_table(c) & _S)

void *memchr(const void *s, int c, int n);
int memcmp(const void *a, const void *b, int n);
void *memcpy(void *dst, const void *src, int n);
void *memmove(void *dst, const void *src, int n);
void *memset(void *dst, int c, int n);
int bcmp(const void *a, const void *b, int n);
void bcopy(const void *src, void *dst, int n);
void bzero(void *dst, int n);
void *wmemcopy(void *dst, const void *src, int n);
void *wmemset(void *dst, int c, int n);

int prnt(print_callback_t cb, void *context, const char *format, va_list ap);
int sprintf(char *str, const char *format, ...);
int vsprintf(char *str, const char *format, va_list ap);

char *strcat(char *dst, const char *src);
char *strchr(const char *s, int c);
int strcmp(const char *a, const char *b);
char *strcpy(char *dst, const char *src);
int strcspn(const char *s, const char *reject);
char *index(const char *s, int c);
char *rindex(const char *s, int c);
int strlen(const char *s);
char *strncat(char *dst, const char *src, int n);
int strncmp(const char *a, const char *b, int n);
char *strncpy(char *dst, const char *src, int n);
char *strpbrk(const char *s, const char *accept);
char *strrchr(const char *s, int c);
int strspn(const char *s, const char *accept);
char *strstr(const char *haystack, const char *needle);
char *strtok(char *s, const char *delim);
long strtol(const char *s, char **endp, int base);
char *atob(char *s, int *result);
unsigned long strtoul(const char *s, char **endp, int base);

extern int RegisterLibraryEntries(void *); /* loadcore 6 */

#endif
