#ifndef SDK_STDIO_H
#define SDK_STDIO_H

typedef char *va_list;
#define va_start(ap, last) ((ap) = (va_list)__builtin_next_arg(last))

extern int read(int, void *, int);                 /* ioman 6 */
extern int write(int, void *, int);                /* ioman 7 */
extern int ioman_22(int);                          /* ioman 22: bit 0 = echo input on this descriptor */
extern int look_ctype_table(int);                  /* sysclib 8 */
extern int prnt(void (*)(void *, int), void *, const char *, va_list); /* sysclib 18 */

int fdputc(int c, int fd);
int fdgetc(int fd);

#endif
