/* LOADCORE (IOPRP234.IMG) - Sony SDK "Module_Manager" 2.2 */
#ifndef LOADCORE_H
#define LOADCORE_H

#define NULL ((void *)0)

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

#define EXPORT_MAGIC 0x41c00000
#define IMPORT_MAGIC 0x41e00000

#define INSN_JR_RA 0x03e00008
#define INSN_J 0x08000000
#define OP_J 2
#define OP_ADDIU 9

/* library flags */
#define LIB_NOAUTOLINK 1 /* export table: is not linked to automatically */
#define LIB_LINKED 2     /* import table: stubs are patched */
#define LIB_REBOOT_MASK 6

/* An export table or an import table; both start with the same header.
   Registered export tables are chained through "next", their clients (import tables) through "clients". */
typedef struct _library {
    struct _library *next; /* magic until the table is registered */
    struct _library *clients;
    u16 version;
    u16 flags;
    u32 name[2];
    u32 entries[1]; /* exports: function addresses; imports: "jr ra; li zero,ordinal" stubs */
} Library;

/* The 48 bytes in front of every loaded module. */
typedef struct _module {
    struct _module *next;
    char *name;
    u16 version;
    u16 flags;
    int id;
    u32 entry;
    u32 gp;
    u32 text_start;
    u32 text_size;
    u32 data_size;
    u32 bss_size;
    u32 unused[2];
} Module;

typedef struct {
    char *name;
    u16 version;
} ModuleId;

typedef struct {
    int type;
    u32 entry;
    u32 gp;
    u32 text_start;
    u32 text_size;
    u32 data_size;
    u32 bss_size;
    u32 mem_size;
    ModuleId *mod_id;
} FileInfo;

#define MODULE_COFF 1
#define MODULE_COFF_REL 2
#define MODULE_ELF 3
#define MODULE_IRX 4

/* a module's request to be called again after all modules are loaded */
typedef struct {
    u32 func; /* function address | phase */
    u32 gp;
} PostBootEntry;

typedef struct {
    Library *let_next;
    Library *let_prev;
    Library *unused;
    Library *unlinked; /* import tables waiting for their library */
    Module *modules;
    int module_count;
    int module_index;
} LoadcoreData;

/* what the boot loader passes to the first two modules */
typedef struct {
    int ram_mb;
    int boot_info;
    char *boot_string;
    Library *sysmem_exports;
    void *reserved_addr;
    int reserved_size;
    int module_count;
    u32 *modules;
} BootParams;

typedef int (*PostBootCallback)(void *arg, int flag);

/* the boot mode table lives at a fixed address */
#define BOOTMODE_START (*(u32 **)0x3f0)
#define BOOTMODE_END (*(u32 **)0x3f4)

void RegisterBootMode(u32 *mode);
u32 *QueryBootMode(int id);
int RegisterPostBootCallback(PostBootCallback func, int mode, int *result);
void LinkModule(Module *mod);
void UnlinkModule(Module *mod);
Module *FindImageInfo(u32 addr);
int RegisterLibraryEntries(Library *exp);
int RegisterNonAutoLinkEntries(Library *exp);
int ReleaseLibraryEntries(Library *exp);
u32 *QueryLibraryEntryTable(Library *imp);
int LinkImports(void *addr, u32 size);
int UnlinkImports(void *addr, u32 size);
LoadcoreData *GetLoadcoreInternalData(void);
void SetNonAutoLinkFlag(Library *exp);
void UnsetNonAutoLinkFlag(Library *exp);
int SetRebootTimeLibraryHandlingMode(Library *exp, int mode);

int ReadModuleHeader(void *image, FileInfo *fi);
int LoadModuleImage(void *image, FileInfo *fi);
void CopyModInfo(FileInfo *fi, Module *mod);
void ApplyElfRelSection(u32 base, u32 *rel, int count, u32 addr, u32 size);

void FlushIcache(void);
void FlushDcache(void);
void SetCacheCtrl(u32 value);

/* sysmem */
void *AllocSysMemory(int mode, u32 size, void *addr);
int FreeSysMemory(void *addr);
u32 QueryMemSize(void);

#endif
