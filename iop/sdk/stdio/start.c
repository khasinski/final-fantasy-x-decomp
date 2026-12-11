/* STDIO (IOPRP234.IMG) - Sony SDK "Stdio" 2.2: module entry */
typedef struct {
    const char *name;
    unsigned short version;
} ModuleInfo;

ModuleInfo Module = { "Stdio", 0x0202 };

extern int RegisterLibraryEntries(void *);         /* loadcore 6 */
extern char _exp_stdio[];

int stdio_init(void);

int _start(void)
{
    return stdio_init();
}

int stdio_init(void)
{
    return RegisterLibraryEntries(_exp_stdio) != 0;
}
