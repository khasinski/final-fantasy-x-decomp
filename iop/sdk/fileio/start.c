/* FILEIO - Sony SDK "FILEIO_service" 2.11: entry point, starts the file I/O and IOP heap RPC threads. */
typedef struct {
    const char *name;
    unsigned short version;
} ModuleInfo;

ModuleInfo Module = { "FILEIO_service", 0x020b };

typedef struct {
    unsigned int attr;
    unsigned int option;
    int (*thread)(void *);
    unsigned int stacksize;
    unsigned int priority;
} iop_thread_t;

extern void FlushDcache(void);        /* loadcore 5 */
extern int *QueryBootMode(int);       /* loadcore 12 */
extern int CpuEnableIntr(void);       /* intrman 9 */
extern int CreateThread(iop_thread_t *); /* thbase 4 */
extern int StartThread(int, void *);  /* thbase 6 */
extern int printf(const char *, ...); /* stdio 4 */

extern int fileio_thread(void *);
extern int iopheap_thread(void *);

int _start(void)
{
    iop_thread_t th;
    int *boot;
    int thid;

    FlushDcache();
    boot = QueryBootMode(3);
    if (boot != 0) {
        int flags = boot[1];

        if (flags & 1) {
            printf(" No SIF service(fileio)\n");
            return 1;
        }
        if (flags & 2) {
            printf(" No FILEIO service\n");
            return 1;
        }
    }
    CpuEnableIntr();
    th.attr = 0x02000000;
    th.thread = fileio_thread;
    th.priority = 96;
    th.stacksize = 0x1000;
    th.option = 0;
    thid = CreateThread(&th);
    if (thid > 0)
        StartThread(thid, 0);
    else
        return 1;
    th.attr = 0x02000000;
    th.thread = iopheap_thread;
    th.priority = 96;
    th.stacksize = 0x800;
    th.option = 0;
    thid = CreateThread(&th);
    if (thid > 0)
        StartThread(thid, 0);
    else
        return 1;
    return 0;
}
