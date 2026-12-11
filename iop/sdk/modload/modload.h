/* MODLOAD - shared declarations: IOP kernel imports and loadcore structures. */
#ifndef MODLOAD_H
#define MODLOAD_H

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct list {
    struct list *next;
    struct list *prev;
} list_t;

extern void list_init(list_t *head);
extern int list_empty(list_t *head);
extern void list_remove(list_t *item);
extern void list_insert_before(list_t *pos, list_t *item);

/* loadcore's record of a loaded module; it sits 48 bytes below the module's text. */
typedef struct ModuleInfo {
    struct ModuleInfo *next;
    char *name;
    u16 version;
    u16 newflags; /* low 4 bits: state, 0x10: removable, 0x20: lives in an AllocLoadMemory area */
    int id;
    int (*entry)(int, char **, int, struct ModuleInfo *);
    void *gp;
    u32 text_start;
    u32 text_size;
    u32 data_size;
    u32 bss_size;
} ModuleInfo_t;

typedef struct {
    u32 ModuleType;
    u32 EntryPoint;
    u32 gp;
    u32 text_start;
    u32 text_size;
    u32 data_size;
    u32 bss_size;
    u32 MemSize;
    u32 mod_id;
    u32 pad;
} FileInfo_t;

/* A registered library: header, then the export table. */
typedef struct LibraryEntry {
    struct LibraryEntry *next;
    void *caller;
    u16 version;
    u16 flags;
    char name[8];
    void (*exports[3])(int);
} LibraryEntry_t;

typedef struct {
    LibraryEntry_t *let_next;
    LibraryEntry_t *let_prev;
    void *non_linked[2];
    ModuleInfo_t *image_info;
} lc_internals_t;

typedef struct {
    u32 attr;
    u32 option;
    void *thread;
    u32 stacksize;
    u32 priority;
} iop_thread_t;

typedef struct {
    u32 attr;
    u32 option;
    int initial;
    int max;
} iop_sema_t;

typedef struct {
    u32 attr;
    u32 option;
    u32 bits;
} iop_event_t;

extern void *AllocSysMemory(int, u32, void *);          /* sysmem 4 */
extern int FreeSysMemory(void *);                        /* sysmem 5 */
extern u32 QueryMemSize(void);                           /* sysmem 6 */
extern int QueryBlockTopAddress(void *);                 /* sysmem 9 */
extern int Kprintf(const char *, ...);                   /* sysmem 14 */
extern lc_internals_t *GetLoadcoreInternalData(void);    /* loadcore 3 */
extern void FlushIcache(void);                           /* loadcore 4 */
extern int RegisterLibraryEntries(void *);               /* loadcore 6 */
extern int LinkLibraryEntries(u32, u32);                 /* loadcore 8 */
extern int UnLinkLibraryEntries(u32, u32);               /* loadcore 9 */
extern void *QueryBootMode(int);                         /* loadcore 12 */
extern void LinkModule(ModuleInfo_t *);                  /* loadcore 16 */
extern void UnLinkModule(ModuleInfo_t *);                /* loadcore 17 */
extern int RegisterPostBootCallback(int (*)(int), int, int *); /* loadcore 20 */
extern void loadcore_21(void *);                         /* loadcore 21: takes a table from the boot ROM */
extern int ProbeExecutableObject(void *, FileInfo_t *);  /* loadcore 22 */
extern void LoadExecutableObject(void *, FileInfo_t *);  /* loadcore 23 */
extern ModuleInfo_t *SearchModuleCBByAddr(void *);       /* loadcore 24 */
extern void loadcore_25(u32, void *, u32, u32, u32);     /* loadcore 25: applies ELF relocation entries */
extern void loadcore_26(FileInfo_t *, ModuleInfo_t *);   /* loadcore 26: fills the module record */
extern void *memcpy(void *, const void *, u32);          /* sysclib 12 */
extern void *memset(void *, int, u32);                   /* sysclib 14 */
extern int strcmp(const char *, const char *);           /* sysclib 22 */
extern char *strcpy(char *, const char *);               /* sysclib 23 */
extern u32 strlen(const char *);                         /* sysclib 27 */
extern char *strncpy(char *, const char *, u32);         /* sysclib 30 */
extern void *wmemset(void *, u32, u32);                  /* sysclib 41 */
extern int printf(const char *, ...);                    /* stdio 4 */
extern int open(const char *, int, ...);                 /* ioman 4 */
extern int close(int);                                   /* ioman 5 */
extern int read(int, void *, int);                       /* ioman 6 */
extern int lseek(int, int, int);                         /* ioman 8 */
extern int CpuSuspendIntr(int *);                        /* intrman 17 */
extern int CpuResumeIntr(int);                           /* intrman 18 */
extern int QueryIntrContext(void);                       /* intrman 23 */
extern int CreateThread(iop_thread_t *);                 /* thbase 4 */
extern int DeleteThread(int);                            /* thbase 5 */
extern int StartThread(int, void *);                     /* thbase 6 */
extern int TerminateThread(int);                         /* thbase 10 */
extern int ChangeThreadPriority(int, int);               /* thbase 14 */
extern int GetThreadId(void);                            /* thbase 20 */
extern int CheckThreadStack(void);                       /* thbase 21 */
extern int SleepThread(void);                            /* thbase 24 */
extern int CreateEventFlag(iop_event_t *);               /* thevent 4 */
extern int SetEventFlag(int, u32);                       /* thevent 6 */
extern int WaitEventFlag(int, u32, int, u32 *);          /* thevent 10 */
extern int CreateSema(iop_sema_t *);                     /* thsemap 4 */
extern int SignalSema(int);                              /* thsemap 6 */
extern int WaitSema(int);                                /* thsemap 8 */

#endif
