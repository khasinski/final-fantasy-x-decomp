/* MODLOAD - ReBootStart: shuts the resident libraries down and jumps back into the boot ROM. */
#include "modload.h"

extern void *romdir_find(void *start, void *end, void *name);

static void copy_string(char *dst, const char *src)
{
    while ((*dst++ = *src++) != 0)
        ;
}

/* Calls the shutdown entry of the registered libraries. mode 2: only those flagged 2 or 4; otherwise all
 * but those whose flags are exactly 2. */
static void terminate_libraries(const char *msg, int flags, int mode)
{
    LibraryEntry_t *lib, *next;
    int debug = flags & 0x80000000;

    if (debug)
        Kprintf(msg);
    for (lib = GetLoadcoreInternalData()->let_next; lib != 0; lib = next) {
        /* DEBT(ORDER): the constant sits in a variable set before the copy of the debug flag only so that
         * the two are moved out of the loop in the original order. */
        int kind = lib->flags & 6;
        int flagged = 2;
        int verbose = debug;
        void (**exports)(int);

        next = lib->next;
        if (mode == flagged) {
            if (kind == 0)
                continue;
        } else if (kind == flagged) {
            continue;
        }
        exports = lib->exports;
        if (exports[0] != 0 && exports[1] != 0 && exports[2] != 0) {
            if (verbose)
                Kprintf("  %.8s %x \n", lib->name, exports[2]);
            exports[2](0);
        }
    }
}

#define ROM_TABLES ((u32 **)0xbfc02000)
#define DEV_CTRL   (*(volatile u32 *)0xbf801450)

/* Runs in kernel mode. */
static void reboot(const char *command, u32 flags)
{
    char name[12];
    u32 **tables = ROM_TABLES;
    int prid;
    u32 *p;
    void (*iopboot)(u32, u32, u32, u32);

    terminate_libraries(" ReBootStart:di: Terminate resident Libraries\n", flags, 0);
    __asm__("mfc0 %0,$15\n\tnop" : "=r"(prid));
    if (!(flags & 1)) {
        if (prid < 16 || (DEV_CTRL & 8))
            p = tables[2];
        else
            p = tables[3];
        while (p[0] != 0) {
            *(u32 *)p[0] = p[1];
            p += 2;
        }
    }
    if (!(flags & 2)) {
        if (prid < 16 || (DEV_CTRL & 8))
            p = tables[4];
        else
            p = tables[5];
        loadcore_21(p);
    }
    ((u32 *)name)[2] = 0;
    ((u32 *)name)[1] = 0;
    ((u32 *)name)[0] = 0;
    copy_string(name, "IOPBOOT");
    iopboot = romdir_find((void *)0xbfc00000, (void *)0xbfc10000, name);
    if (command[0] == 0) {
        iopboot((QueryMemSize() + 256) >> 20, 1, 0, 0);
    } else {
        copy_string((char *)0x480, command);
        iopboot((QueryMemSize() + 256) >> 20, (flags & 0xff00) | 2, 0x480, 0);
    }
}

/* Syscall 12: calls func(arg1, arg2) in kernel mode. */
static void call_in_kernel(void (*func)(const char *, u32), const char *arg1, u32 arg2)
{
    __asm__("li $2,12\n\tsyscall");
}

void ReBootStart(const char *command, u32 flags)
{
    ChangeThreadPriority(0, 7);
    terminate_libraries(" ReBootStart:ei: Terminate resident Libraries\n", flags, 2);
    call_in_kernel(reboot, command, flags);
}
