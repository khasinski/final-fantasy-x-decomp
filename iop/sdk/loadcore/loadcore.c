/* LOADCORE - boot sequence, boot modes, module list and library (export/import table) linking */
#include "loadcore.h"

extern char _ftext[], _etext[], _end[];
extern Library _exp_loadcore;

/* gp is read and written with inline assembly; the read goes through $a0 */
#define SetGp(value) asm("move $28,%0" : : "r"(value))
#define GetGp(var)                           \
    {                                        \
        register u32 a0 asm("$4");           \
        asm("move $4,$28" : : : "$4");       \
        (var) = a0;                          \
    }

static LoadcoreData lc;
/* where the next post-boot callback goes; NULL once the boot sequence is over */
static struct {
    PostBootEntry *next;
} post_boot;
static u32 boot_modes[17];

static int same_name(Library *a, Library *b);
static int major_diff(Library *a, Library *b);
static int minor_diff(Library *a, Library *b);
static int same_name2(Library *a, Library *b);
static int major_diff2(Library *a, Library *b);
static void restore_stubs(Library *imp);
static int check_import_table(Library *imp);
static int link_import_table(Library *imp);
static int patch_stubs(Library *imp, Library *exp);
static int remove_client(Library *exp, Library *imp);
static void wset(u32 *p, u32 *end, u32 value);
static int strlen(const char *s);
static void *memmove(void *dst, const void *src, int n);

void loadcore_main(BootParams *params)
{
    FileInfo fi;
    BootParams boot;
    int i;
    int self;
    Module *sysmem;
    Module *loaded;
    u32 *modules;
    u32 *callbacks;
    u32 *pp;
    u32 *arg;
    u32 *next;
    u32 addr;
    u32 base;
    int ret;
    int kind;

    boot.ram_mb = params->ram_mb;
    boot.boot_info = params->boot_info;
    boot.boot_string = params->boot_string;
    boot.sysmem_exports = params->sysmem_exports;
    boot.reserved_addr = params->reserved_addr;
    boot.reserved_size = params->reserved_size;
    boot.module_count = params->module_count;
    boot.modules = params->modules;

    lc.let_prev = lc.let_next = boot.sysmem_exports;
    BOOTMODE_START = boot_modes;
    BOOTMODE_END = boot_modes;
    lc.let_next->next = NULL;
    lc.unused = NULL;
    lc.module_count = 2;
    lc.unlinked = NULL;
    lc.module_index = 3;
    for (i = 0; i < 17; i++)
        boot_modes[i] = 0;
    i = (u16)boot.boot_info | 0x40000;
    RegisterBootMode((u32 *)&i);

    self = (int)_ftext - 48;
    sysmem = lc.modules = (Module *)((char *)lc.let_prev - 48);
    sysmem->id = 1;
    sysmem->flags = 3;
    sysmem->next = (Module *)self;
    ((Module *)self)->id = 2;
    ((Module *)self)->flags = 3;
    LinkImports(_ftext, _etext - _ftext);
    RegisterLibraryEntries(&_exp_loadcore);
    AllocSysMemory(2, (int)_end - ((self >> 8) << 8), (void *)(((self >> 8) << 8) & 0x1fffffff));
    if (boot.reserved_addr != NULL)
        boot.reserved_addr = AllocSysMemory(2, boot.reserved_size, boot.reserved_addr);

    {
        u32 *top = __builtin_alloca(16);
        u32 *bottom = (u32 *)((u32)top - 0xe00);

        bottom = (u32 *)((u32)bottom & 0x1fffff00);
        wset(bottom, top, 0x11111111);
        if ((u32)bottom < QueryMemSize())
            AllocSysMemory(2, QueryMemSize() - (u32)bottom, bottom);
    }

    if (boot.boot_string != NULL) {
        int len = strlen(boot.boot_string);
        u32 *mode = __builtin_alloca(len + 9);

        memmove(mode + 2, boot.boot_string, len + 1);
        boot.boot_string = (char *)(mode + 2);
        mode[0] = 0x01050000;
        mode[1] = (u32)(mode + 2);
        RegisterBootMode(mode);
    }

    modules = __builtin_alloca((boot.module_count + 1) * 4);
    memmove(modules, boot.modules, (boot.module_count + 1) * 4);
    boot.modules = modules;
    addr = 0;
    callbacks = __builtin_alloca(boot.module_count * 8);
    post_boot.next = (PostBootEntry *)callbacks;
    callbacks[0] = 0;
    i = -1;
    for (pp = modules + 2; *pp != 0;) {
        if (*pp & 1) {
            if ((*pp & 0xf) == 1)
                addr = *pp >> 2;
            pp++;
            continue;
        }
        i = (i + 1) & 0xf;
        switch (ReadModuleHeader((void *)*pp, &fi)) {
        case MODULE_COFF:
        case MODULE_ELF:
            base = (((fi.text_start - 48) >> 8) << 8) & 0x1fffffff;
            if (AllocSysMemory(2, fi.mem_size + fi.text_start - base, (void *)base) == NULL)
                goto fail;
            break;
        case MODULE_COFF_REL:
        case MODULE_IRX:
            if (addr == 0)
                fi.text_start = (u32)AllocSysMemory(0, fi.mem_size + 48, NULL);
            else
                fi.text_start = (u32)AllocSysMemory(2, fi.mem_size + 48, (void *)addr);
            if (fi.text_start == 0)
                goto fail;
            fi.text_start += 48;
            break;
        default:
            goto fail;
        }
        LoadModuleImage((void *)*pp, &fi);
        if (LinkImports((void *)fi.text_start, fi.text_size) != 0) {
            FreeSysMemory((void *)(((fi.text_start - 48) >> 8) << 8));
        } else {
            FlushIcache();
            /* DEBT(REG): the two "do { } while (0)" wrappers (function-like macros in the original?)
               only make the uses of "ret" count as loop-nested, which gives it $s0 ahead of "pp". */
            do {
                SetGp(fi.gp);
                ret = ((int (*)(int, int, u32 *, int))fi.entry)(0, 0, pp, 0);
            } while (0);
            kind = ret & 3;
            if (kind == 1) {
                UnlinkImports((void *)fi.text_start, fi.text_size);
                FreeSysMemory((void *)(((fi.text_start - 48) >> 8) << 8));
            } else {
                loaded = (Module *)(fi.text_start - 48);
                LinkModule(loaded);
                loaded->flags = 3;
                if (kind == 2)
                    loaded->flags = 0x13;
                do {
                    if ((ret & ~3) != 0)
                        RegisterPostBootCallback((PostBootCallback)(ret & ~3), 2, NULL);
                } while (0);
            }
        }
        pp++;
        addr = 0;
    }
    if (boot.reserved_addr != NULL)
        FreeSysMemory(boot.reserved_addr);

    for (i = 0; i < 4; i++) {
        if (i == 3)
            post_boot.next = NULL;
        for (pp = callbacks; pp[0] != 0; pp += 2) {
            next = pp + 2;
            if ((pp[0] & 3) == i) {
                SetGp(pp[1]);
                arg = callbacks;
                if ((pp[0] & 3) == 3)
                    arg = next;
                ((PostBootCallback)(pp[0] & ~3))(arg, 1);
            }
        }
        if (i == 2) {
            while (callbacks < pp) {
                pp -= 2;
                if ((pp[0] & 3) == 3)
                    break;
                pp[0] = 0;
            }
        }
    }
fail:
    for (;;)
        *(volatile char *)0x80000000 = 2;
}

void loadcore_reinit(void)
{
}

/* Appends a boot mode record: a header word (id in byte 2, payload length in byte 3) and its payload. */
void RegisterBootMode(u32 *mode)
{
    u32 *p = BOOTMODE_END;
    int len = ((u8 *)mode)[3] + 1;
    int i;

    if (boot_modes + 16 < p + len)
        return;
    for (i = 0; i < len; i++)
        *p++ = *mode++;
    *p = 0;
    BOOTMODE_END = p;
}

u32 *QueryBootMode(int id)
{
    u32 *p = BOOTMODE_START;

    while (*p != 0) {
        if (id == ((u8 *)p)[2])
            return p;
        p += ((u8 *)p)[3] + 1;
    }
    return NULL;
}

int RegisterPostBootCallback(PostBootCallback func, int mode, int *result)
{
    int arg = 1;
    int ret;
    u32 gp;

    if (post_boot.next == NULL) {
        ret = func(&arg, 0);
        if (result != NULL)
            *result = ret;
        return 0;
    }
    GetGp(gp);
    post_boot.next->func = (u32)func + (mode & 3);
    post_boot.next->gp = gp;
    post_boot.next[1].func = 0;
    post_boot.next++;
    return 1;
}

void LinkModule(Module *mod)
{
    Module *p = (Module *)&lc.modules;
    Module *q;

    while (p->next != NULL) {
        q = p->next;
        if (!(q < mod))
            break;
        p = q;
    }
    mod->next = p->next;
    p->next = mod;
    mod->id = lc.module_index++;
    lc.module_count++;
}

void UnlinkModule(Module *mod)
{
    Module *p;

    if (mod == NULL)
        return;
    p = (Module *)&lc.modules;
    while (p->next != NULL) {
        if (p->next == mod) {
            p->next = p->next->next;
            lc.module_count--;
            return;
        }
        p = p->next;
    }
}

Module *FindImageInfo(u32 addr)
{
    Module *mod;

    for (mod = lc.modules; mod != NULL; mod = mod->next) {
        if (addr >= mod->text_start && addr < mod->text_start + mod->text_size + mod->data_size + mod->bss_size)
            return mod;
    }
    return NULL;
}

int RegisterLibraryEntries(Library *exp)
{
    Library *lib;
    Library *imp;
    Library *next;
    Library *found;
    Library **tail;

    if (exp == NULL || (u32)exp->next != EXPORT_MAGIC)
        return -214;
    found = NULL;
    for (lib = lc.let_next; lib != NULL; lib = lib->next) {
        if (same_name(exp, lib) && major_diff(exp, lib) == 0) {
            if (minor_diff(exp, lib) <= 0)
                return -212;
            /* a newer minor version takes over the clients of the old one */
            tail = &lib->clients;
            imp = lib->clients;
            lib->clients = NULL;
            while (imp != NULL) {
                next = imp->clients;
                if (!(imp->flags & LIB_NOAUTOLINK)) {
                    imp->clients = found;
                    found = imp;
                } else {
                    *tail = imp;
                    tail = &imp->clients;
                    imp->clients = NULL;
                }
                imp = next;
            }
        }
    }
    imp = (Library *)&lc.unused;
    while (imp->clients != NULL) {
        if (same_name2(exp, imp->clients) && major_diff2(exp, imp->clients) == 0) {
            next = imp->clients->clients;
            imp->clients->clients = found;
            found = imp->clients;
            imp->clients = next;
        } else {
            imp = imp->clients;
        }
    }
    exp->clients = NULL;
    while (found != NULL) {
        next = found->clients;
        patch_stubs(found, exp);
        found->clients = exp->clients;
        exp->clients = found;
        found = next;
    }
    exp->flags &= ~LIB_NOAUTOLINK;
    exp->next = lc.let_next;
    lc.let_next = exp;
    FlushIcache();
    return 0;
}

int RegisterNonAutoLinkEntries(Library *exp)
{
    if (exp == NULL || (u32)exp->next != EXPORT_MAGIC)
        return -214;
    exp->flags |= LIB_NOAUTOLINK;
    exp->next = lc.let_next;
    lc.let_next = exp;
    FlushIcache();
    return 0;
}

int ReleaseLibraryEntries(Library *exp)
{
    int unused[4];
    Library *p = (Library *)&lc;

    while (p->next != NULL && p->next != exp)
        p = p->next;
    if (p->next != exp)
        return -213;
    if (exp->clients == NULL) {
        exp->clients = NULL;
        p->next = exp->next;
        exp->next = (Library *)EXPORT_MAGIC;
        /* DEBT(ORDER): the empty asm keeps the scheduler from hoisting
         * the return value above the stores (the original most likely
         * had a compiled-out debug call here, which also explains the
         * unused 16-byte frame). */
        asm("");
        return 0;
    }
    return -215;
}

u32 *QueryLibraryEntryTable(Library *imp)
{
    Library *lib;

    for (lib = lc.let_next; lib != NULL; lib = lib->next) {
        if (same_name2(lib, imp) && major_diff2(lib, imp) == 0)
            return lib->entries;
    }
    return NULL;
}

/* Links every import table found in the given memory range. */
int LinkImports(void *addr, u32 size)
{
    Library *imp;
    int n;

    for (n = size >> 2, imp = addr; n > 0; n--, imp = (Library *)((u32 *)imp + 1)) {
        if ((u32)imp->next == IMPORT_MAGIC && check_import_table(imp) && (imp->flags & 7) == 0) {
            if (link_import_table(imp)) {
                UnlinkImports(addr, size);
                return -1;
            }
        }
    }
    return 0;
}

/* Unlinks the import tables and unregisters the export tables in the given memory range. */
int UnlinkImports(void *addr, u32 size)
{
    Library *end = (Library *)((u32 *)addr + (size >> 2));
    Library *lib;
    Library *imp;

    for (lib = lc.let_next; lib != NULL; lib = lib->next) {
        for (imp = lib->clients; imp != NULL; imp = imp->clients) {
            if (imp >= (Library *)addr && imp < end) {
                if (remove_client(lib, imp))
                    return -1;
                imp->flags &= ~7;
                restore_stubs(imp);
            }
        }
        if (lib >= (Library *)addr && lib < end)
            ReleaseLibraryEntries(lib);
    }
    imp = (Library *)&lc.unused;
    while (imp->clients != NULL) {
        if (imp->clients >= (Library *)addr && imp->clients < end) {
            Library *next;

            imp->clients->flags &= ~7;
            restore_stubs(imp->clients);
            next = imp->clients->clients;
            imp->clients->clients = NULL;
            imp->clients = next;
        } else {
            imp = imp->clients;
        }
    }
    return 0;
}

LoadcoreData *GetLoadcoreInternalData(void)
{
    return &lc;
}

void SetNonAutoLinkFlag(Library *exp)
{
    exp->flags |= LIB_NOAUTOLINK;
}

void UnsetNonAutoLinkFlag(Library *exp)
{
    exp->flags &= ~LIB_NOAUTOLINK;
}

int SetRebootTimeLibraryHandlingMode(Library *exp, int mode)
{
    Library *p;

    if (exp == NULL)
        return -214;
    p = (Library *)&lc;
    while (p->next != NULL && p->next != exp)
        p = p->next;
    if (p->next != exp && (u32)exp->next != EXPORT_MAGIC)
        return -213;
    exp->flags = (exp->flags & ~LIB_REBOOT_MASK) | (mode & LIB_REBOOT_MASK);
    return 0;
}

static int same_name(Library *a, Library *b)
{
    return a->name[0] == b->name[0] && a->name[1] == b->name[1];
}

static int major_diff(Library *a, Library *b)
{
    return (a->version >> 8) - (b->version >> 8);
}

static int minor_diff(Library *a, Library *b)
{
    return (a->version & 0xff) - (b->version & 0xff);
}

static int same_name2(Library *a, Library *b)
{
    return b->name[0] == a->name[0] && b->name[1] == a->name[1];
}

static int major_diff2(Library *a, Library *b)
{
    return (a->version >> 8) - (b->version >> 8);
}

/* Turns the stubs of an import table back into "jr ra". */
static void restore_stubs(Library *imp)
{
    u32 *stub = imp->entries;

    while (stub[0] != 0 && stub[1] >> 26 == OP_ADDIU) {
        stub[0] = INSN_JR_RA;
        stub += 2;
    }
}

static int check_import_table(Library *imp)
{
    u32 *stub;

    if ((u32)imp->next != IMPORT_MAGIC)
        return 0;
    stub = imp->entries;
    while (stub[0] != 0) {
        if (stub[1] >> 26 != OP_ADDIU)
            return 0;
        if (stub[0] != INSN_JR_RA && stub[0] >> 26 != OP_J)
            return 0;
        stub += 2;
    }
    return stub[1] == 0 && imp->entries < stub;
}

static int link_import_table(Library *imp)
{
    Library *lib;

    for (lib = lc.let_next; lib != NULL; lib = lib->next) {
        if (!(lib->flags & LIB_NOAUTOLINK) && same_name2(lib, imp) && major_diff2(lib, imp) == 0) {
            patch_stubs(imp, lib);
            imp->clients = lib->clients;
            lib->clients = imp;
            FlushIcache();
            return 0;
        }
    }
    return -1;
}

/* Patches the stubs of an import table to jump to the functions of an export table. */
static int patch_stubs(Library *imp, Library *exp)
{
    u32 *stub = imp->entries;
    u32 count = 0;
    u32 *entries = exp->entries;
    u32 ordinal;

    while (entries[count] != 0)
        count++;
    while (stub[0] != 0 && stub[1] >> 26 == OP_ADDIU) {
        ordinal = stub[1] & 0xffff;
        if (ordinal < count)
            stub[0] = ((entries[ordinal] >> 2) & 0x3ffffff) | INSN_J;
        else
            stub[0] = INSN_JR_RA;
        stub += 2;
    }
    imp->flags = (imp->flags & ~4) | LIB_LINKED;
    return 0;
}

static int remove_client(Library *exp, Library *imp)
{
    Library *p;

    if (exp->clients == imp) {
        exp->clients = imp->clients;
        return 0;
    }
    for (p = exp->clients; p->clients != NULL; p = p->clients) {
        if (p->clients == imp) {
            p->clients = imp->clients;
            imp->clients = NULL;
            return 0;
        }
    }
    return -1;
}

static void wset(u32 *p, u32 *end, u32 value)
{
    do {
        *p++ = value;
    } while (p < end);
}

static int strlen(const char *s)
{
    int n = 0;

    if (s == NULL)
        return 0;
    while (*s++ != 0)
        n++;
    return n;
}

static void *memmove(void *dst, const void *src, int n)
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
