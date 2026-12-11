#include "sysclib.h"

typedef struct {
    const char *name;
    unsigned short version;
} ModuleInfo;

typedef struct {
    unsigned int magic;
    void *next;
    unsigned short version;
    unsigned short mode;
    char name[8];
} LibraryHeader;

ModuleInfo Module = { "System_C_lib", 0x0202 };

extern LibraryHeader _exp_sysclib;
extern LibraryHeader _exp_stdio;

int sysclibInit(void);

int _start(void)
{
    return sysclibInit();
}

/* The placeholder "stdio" library is registered one version below its real one, so that STDIO replaces it. */
int sysclibInit(void)
{
    _exp_stdio.version--;
    if (RegisterLibraryEntries(&_exp_sysclib) == 0 && RegisterLibraryEntries(&_exp_stdio) == 0)
        return 0;
    return 1;
}
