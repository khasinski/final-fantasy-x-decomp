/* MODLOAD - Sony SDK "Moldule_File_loader" 2.5: loads, starts, stops and unloads IOP modules.
 *
 * Every request is packed into a command block and run by one worker thread (the caller waits on an event
 * flag); calls made from the worker thread itself run directly. */
#include "modload.h"

typedef struct {
    const char *name;
    u16 version;
} ModuleId;

ModuleId Module = { "Moldule_File_loader", 0x0205 };

char modload_id[16] = "PsIImodload 2340";

/* File access callbacks (LDfilefunc); every one gets the user's opt pointer first. */
typedef struct {
    int (*beforeOpen)(void *opt, const char *filename, int flags);
    int (*afterOpen)(void *opt, int fd);
    int (*close)(void *opt, int fd);
    int (*setBufSize)(void *opt, int fd, u32 nbyte);
    int (*beforeRead)(void *opt, int fd, u32 nbyte);
    int (*read)(void *opt, int fd, void *buf, u32 nbyte);
    int (*lseek)(void *opt, int fd, int offset, int whence);
    int (*getfsize)(void *opt, int fd);
} LDfilefunc;

typedef struct {
    char position;
    char access;
    void *addr;
    int offset;
    LDfilefunc *functable;
    void *funcopt;
} LMWOoption;

typedef struct {
    char name[56];
    u16 version;
    u16 flags;
    int id;
    u32 entry_addr;
    u32 gp_value;
    u32 text_addr;
    u32 text_size;
    u32 data_size;
    u32 bss_size;
} ModuleStatus;

enum {
    CMD_LOAD, CMD_START, CMD_LOAD_BUFFER, CMD_LOAD_START, CMD_STOP, CMD_SELF_STOP, CMD_UNLOAD, CMD_SELF_UNLOAD
};

typedef struct {
    char command;
    char position;
    char access;
    int modid;
    int caller; /* stop: id of the calling module; self unload: the calling thread */
    const char *filename;
    void *buffer;
    int arglen;
    const char *args;
    void *addr;
    int offset;
    int *result;
    int *ret_ptr;
    int evflag;
    LDfilefunc *functable;
    void *funcopt;
} modload_cmd_t;

/* An area made by AllocLoadMemory: modules are placed in it one after another, each preceded by a node. */
typedef struct {
    list_t link;
    u32 size;
    u32 pad;
} loadmem_node_t;

typedef struct {
    list_t link;
    u32 pad[2];
    loadmem_node_t head;
} loadmem_t;

typedef struct {
    u32 e_ident[4];
    u16 e_type;
    u16 e_machine;
    u32 e_version;
    u32 e_entry;
    u32 e_phoff;
    u32 e_shoff;
    u32 e_flags;
    u16 e_ehsize;
    u16 e_phentsize;
    u16 e_phnum;
    u16 e_shentsize;
    u16 e_shnum;
    u16 e_shstrndx;
} Elf32_Ehdr;

typedef struct {
    u32 p_type;
    u32 p_offset;
    u32 p_vaddr;
    u32 p_paddr;
    u32 p_filesz;
    u32 p_memsz;
    u32 p_flags;
    u32 p_align;
} Elf32_Phdr;

typedef struct {
    u32 sh_name;
    u32 sh_type;
    u32 sh_flags;
    u32 sh_addr;
    u32 sh_offset;
    u32 sh_size;
    u32 sh_link;
    u32 sh_info;
    u32 sh_addralign;
    u32 sh_entsize;
} Elf32_Shdr;

typedef struct {
    u32 r_offset;
    u8 r_type;
    u8 r_sym[3];
} Elf32_Rel;

static int op_before_open(void *opt, const char *filename, int flags);
static int op_after_open(void *opt, int fd);
static int op_close(void *opt, int fd);
static int op_set_buf_size(void *opt, int fd, u32 nbyte);
static int op_before_read(void *opt, int fd, u32 nbyte);
static int op_read(void *opt, int fd, void *buf, u32 nbyte);
static int op_lseek(void *opt, int fd, int offset, int whence);
static int op_getfsize(void *opt, int fd);

static LDfilefunc default_filefunc = {
    op_before_open, op_after_open, op_close, op_set_buf_size, op_before_read, op_read, op_lseek, op_getfsize
};

/* Not static: the original keeps it as a common symbol, after every .bss. */
struct {
    int thid;
    int sema;
    int evflag;
    void *check_kelf_path;
    void *secrman[3];
    list_t loadmem;
} ml;

extern char _exp_modload[];

#define GET_GP(v) __asm__ __volatile__("move %0,$gp" : "=r"(v))
#define SET_GP(v) __asm__ __volatile__("move $gp,%0" : : "r"(v))
#define GET_RA(v) __asm__ __volatile__("move %0,$31" : "=r"(v))

int SearchModuleByAddress(void *addr);
int IsIllegalBootDevice(const char *path);
static int modload_thread(modload_cmd_t *cmd);
static int modload_exec(modload_cmd_t *cmd);
static int find_loadmem(void *area);
static int post_boot_callback(int unused);
static ModuleInfo_t *load_file(modload_cmd_t *cmd, int *ret);
static ModuleInfo_t *load_buffer(void *buffer, int position, void *addr, int offset, int *ret);
static int start_module(ModuleInfo_t *mi, const char *name, int arglen, const char *args, int *result);
static int stop_module(ModuleInfo_t *mi, int command, int caller, int arglen, const char *args, int *result);
static int unload_module(ModuleInfo_t *mi);
static ModuleInfo_t *find_module(int id);
static int file_read(LDfilefunc *ops, void *opt, int fd, int offset, void *buf, int size, int *ret);
static int alloc_module_memory(void *image, FileInfo_t *fi, int position, void *addr, int offset, int *ret);
static void free_module(ModuleInfo_t *mi, int flags);
static int file_open(LDfilefunc *ops, void *opt, const char *filename, int flags);
static void split_args(char *s, int *argc, char **argv, int max);

int _start(int argc, char **argv)
{
    iop_thread_t th;
    iop_sema_t sema;
    iop_event_t ev;
    u8 *boot;

    if (RegisterLibraryEntries(_exp_modload) < 0)
        return 1;
    boot = QueryBootMode(4);
    if (boot != 0 && boot[0] == 2)
        RegisterPostBootCallback(post_boot_callback, 1, 0);
    th.attr = 0x02000000;
    th.thread = modload_thread;
    th.priority = 8;
    th.stacksize = 0x1000;
    th.option = 0;
    ml.thid = CreateThread(&th);
    sema.attr = 0;
    sema.initial = 1;
    sema.max = 1;
    sema.option = 0;
    ml.sema = CreateSema(&sema);
    ev.attr = 0;
    ev.bits = 0;
    ev.option = 0;
    ml.evflag = CreateEventFlag(&ev);
    list_init(&ml.loadmem);
    return 0;
}

void *AllocLoadMemory(int type, u32 size, void *addr)
{
    loadmem_t *area = AllocSysMemory(type, size, addr);

    if (area == 0)
        return 0;
    memset(area, -1, sizeof(loadmem_t));
    list_init(&area->head.link);
    area->head.size = sizeof(loadmem_node_t);
    list_insert_before(&ml.loadmem, &area->link);
    return area;
}

int FreeLoadMemory(void *area)
{
    if (find_loadmem(area) != 0)
        return -1;
    if (!list_empty(&((loadmem_t *)area)->head.link))
        return -205;
    list_remove(area);
    return FreeSysMemory(area);
}

int LoadModuleWithOption(const char *filename, const LMWOoption *option)
{
    modload_cmd_t cmd;
    int position = option->position;
    int access = option->access;

    if (position >= 0 && position <= 2)
        ;
    else
        return -218;
    if (!((access >= 1 && access <= 2) || access == 4))
        return -219;
    cmd.command = CMD_LOAD;
    cmd.position = option->position;
    cmd.access = option->access;
    cmd.filename = filename;
    cmd.buffer = 0;
    cmd.addr = option->addr;
    cmd.offset = option->offset;
    cmd.functable = option->functable ? option->functable : &default_filefunc;
    cmd.funcopt = option->funcopt;
    return modload_exec(&cmd);
}

int LoadModuleAddress(const char *filename, void *addr, int offset)
{
    modload_cmd_t cmd;

    cmd.command = CMD_LOAD;
    if (addr != 0)
        cmd.position = 2;
    else
        cmd.position = 0;
    cmd.access = 1;
    cmd.filename = filename;
    cmd.buffer = 0;
    cmd.addr = addr;
    cmd.offset = offset;
    cmd.functable = &default_filefunc;
    cmd.funcopt = 0;
    return modload_exec(&cmd);
}

int LoadModule(const char *filename)
{
    return LoadModuleAddress(filename, 0, 0);
}

int LoadModuleBufferAddress(void *buffer, void *addr, int offset)
{
    modload_cmd_t cmd;

    cmd.command = CMD_LOAD_BUFFER;
    if (addr != 0)
        cmd.position = 2;
    else
        cmd.position = 0;
    cmd.buffer = buffer;
    cmd.access = 0;
    cmd.filename = 0;
    cmd.addr = addr;
    cmd.offset = offset;
    return modload_exec(&cmd);
}

int LoadModuleBuffer(void *buffer)
{
    return LoadModuleBufferAddress(buffer, 0, 0);
}

int LoadStartModule(const char *filename, int arglen, const char *args, int *result)
{
    modload_cmd_t cmd;

    cmd.command = CMD_LOAD_START;
    cmd.access = 1;
    cmd.filename = filename;
    cmd.position = 0;
    cmd.buffer = 0;
    cmd.addr = 0;
    cmd.offset = 0;
    cmd.arglen = arglen;
    cmd.args = args;
    cmd.result = result;
    cmd.functable = &default_filefunc;
    cmd.funcopt = 0;
    return modload_exec(&cmd);
}

int StartModule(int modid, const char *name, int arglen, const char *args, int *result)
{
    modload_cmd_t cmd;

    cmd.command = CMD_START;
    cmd.modid = modid;
    cmd.filename = name;
    cmd.arglen = arglen;
    cmd.args = args;
    cmd.result = result;
    return modload_exec(&cmd);
}

int StopModule(int modid, int arglen, const char *args, int *result)
{
    modload_cmd_t cmd;
    void *ra;
    int caller;

    GET_RA(ra);
    if (QueryIntrContext())
        return -100;
    caller = SearchModuleByAddress(ra);
    if (caller < 0) {
        Kprintf("StopModule(): panic !!! call from unknown Module !!!\n");
        return -209;
    }
    cmd.command = CMD_STOP;
    cmd.modid = modid;
    cmd.caller = caller;
    cmd.filename = 0;
    cmd.arglen = arglen;
    cmd.args = args;
    cmd.result = result;
    return modload_exec(&cmd);
}

int UnloadModule(int modid)
{
    modload_cmd_t cmd;

    cmd.command = CMD_UNLOAD;
    cmd.modid = modid;
    cmd.filename = 0;
    cmd.arglen = 0;
    cmd.args = 0;
    cmd.result = 0;
    return modload_exec(&cmd);
}

int SelfStopModule(int arglen, const char *args, int *result)
{
    modload_cmd_t cmd;
    void *ra;
    int modid;

    GET_RA(ra);
    if (QueryIntrContext())
        return -100;
    modid = SearchModuleByAddress(ra);
    if (modid < 0) {
        Kprintf("SelfStopModule(): panic !!! call from unknown Module !!!\n");
        return -100;
    }
    cmd.command = CMD_SELF_STOP;
    cmd.modid = modid;
    cmd.caller = modid;
    cmd.filename = 0;
    cmd.arglen = arglen;
    cmd.args = args;
    cmd.result = result;
    return modload_exec(&cmd);
}

/* Does not return: the worker thread deletes the calling thread once the module is gone. */
void SelfUnloadModule(void)
{
    modload_cmd_t cmd;
    int ret;
    u32 bits;
    void *ra;
    int thid, modid, err;

    GET_RA(ra);
    if (QueryIntrContext()) {
        Kprintf("SelfUnloadModule(): panic !!! illegal context !!!\n");
        goto fail;
    }
    thid = GetThreadId();
    if (thid < 0) {
        Kprintf("SelfUnloadModule(): panic !!! can't get ThreadID !!!\n");
        goto fail;
    }
    modid = SearchModuleByAddress(ra);
    if (modid < 0) {
        Kprintf("SelfUnloadModule(): panic !!! call from unknown Module !!!\n");
        goto fail;
    }
    cmd.command = CMD_SELF_UNLOAD;
    cmd.modid = modid;
    cmd.caller = thid;
    cmd.filename = 0;
    cmd.arglen = 0;
    cmd.args = 0;
    cmd.result = 0;
    cmd.ret_ptr = &ret;
    if (thid == ml.thid) {
        Kprintf("SelfUnloadModule(): panic !!! Unexpected case !!!\n");
        goto fail;
    }
    cmd.evflag = ml.evflag;
    err = WaitSema(ml.sema);
    if (err < 0) {
        Kprintf("SelfUnloadModule(): panic !!! Unload fail semerror=%d !!!\n", err);
        goto fail;
    }
    StartThread(ml.thid, &cmd);
    ChangeThreadPriority(0, 123);
    WaitEventFlag(ml.evflag, 1, 0x11, &bits);
    SignalSema(ml.sema);
    Kprintf("SelfUnloadModule(): panic !!! Unload fail error=%d !!!\n", ret);
fail:
    for (;;) {
        SleepThread();
        Kprintf("Thread 0x%x. Unload Fail\n", GetThreadId());
    }
}

int SearchModuleByName(const char *name)
{
    int state;
    ModuleInfo_t *mi;
    int id = 0;

    CpuSuspendIntr(&state);
    for (mi = GetLoadcoreInternalData()->image_info; mi != 0; mi = mi->next) {
        if (strcmp(name, mi->name) == 0 && id < mi->id)
            id = mi->id;
    }
    CpuResumeIntr(state);
    return id ? id : -202;
}

int SearchModuleByAddress(void *addr)
{
    int state;
    ModuleInfo_t *mi;
    int id = -202;

    CpuSuspendIntr(&state);
    mi = SearchModuleCBByAddr(addr);
    CpuResumeIntr(state);
    if (mi != 0)
        id = mi->id;
    return id;
}

int LoadStartKelfModule(void)
{
    return -1;
}

int GetModuleIdListByName(const char *name, int *readbuf, int readbufsize, int *modulecount)
{
    int state;
    ModuleInfo_t *mi;
    int total = 0;
    int n = 0;

    CpuSuspendIntr(&state);
    for (mi = GetLoadcoreInternalData()->image_info; mi != 0; mi = mi->next) {
        if (name != 0 && strcmp(name, mi->name) != 0)
            continue;
        if (n < readbufsize) {
            n++;
            *readbuf++ = mi->id;
        }
        total++;
    }
    CpuResumeIntr(state);
    if (modulecount != 0)
        *modulecount = total;
    return n;
}

int GetModuleIdList(int *readbuf, int readbufsize, int *modulecount)
{
    return GetModuleIdListByName(0, readbuf, readbufsize, modulecount);
}

int ReferModuleStatus(int modid, ModuleStatus *status)
{
    int state;
    ModuleInfo_t *mi;

    CpuSuspendIntr(&state);
    for (mi = GetLoadcoreInternalData()->image_info; mi != 0; mi = mi->next) {
        if (modid == mi->id) {
            status->name[0] = 0;
            if (mi->name != 0)
                strncpy(status->name, mi->name, 56);
            status->name[55] = 0;
            status->version = mi->version;
            status->id = mi->id;
            status->flags = mi->newflags;
            status->entry_addr = (u32)mi->entry;
            status->gp_value = (u32)mi->gp;
            status->text_addr = mi->text_start;
            status->text_size = mi->text_size;
            status->data_size = mi->data_size;
            status->bss_size = mi->bss_size;
            CpuResumeIntr(state);
            return 0;
        }
    }
    CpuResumeIntr(state);
    return -202;
}

/* The worker thread: runs one command, then wakes the caller. */
static int modload_thread(modload_cmd_t *cmd)
{
    ModuleInfo_t *mi;
    int ret;

    switch (cmd->command) {
    case CMD_LOAD:
        mi = load_file(cmd, &ret);
        ChangeThreadPriority(0, 8);
        if (ret != 0) {
            *cmd->ret_ptr = ret;
            break;
        }
        *cmd->ret_ptr = mi->id;
        break;
    case CMD_LOAD_BUFFER:
        ret = 0;
        mi = load_buffer(cmd->buffer, cmd->position, cmd->addr, cmd->offset, &ret);
        if (ret != 0) {
            *cmd->ret_ptr = ret;
            break;
        }
        *cmd->ret_ptr = mi->id;
        break;
    case CMD_START:
        mi = find_module(cmd->modid);
        if (mi == 0) {
            *cmd->ret_ptr = -202;
            break;
        }
        *cmd->ret_ptr = mi->id;
        ret = start_module(mi, cmd->filename, cmd->arglen, cmd->args, cmd->result);
        if (ret != 0)
            *cmd->ret_ptr = ret;
        break;
    case CMD_LOAD_START:
        mi = load_file(cmd, &ret);
        ChangeThreadPriority(0, 8);
        if (ret != 0) {
            *cmd->ret_ptr = ret;
            break;
        }
        *cmd->ret_ptr = mi->id;
        ret = start_module(mi, cmd->filename, cmd->arglen, cmd->args, cmd->result);
        if (ret != 0)
            *cmd->ret_ptr = ret;
        break;
    case CMD_STOP:
    case CMD_SELF_STOP:
        mi = find_module(cmd->modid);
        if (mi == 0) {
            *cmd->ret_ptr = -202;
            break;
        }
        *cmd->ret_ptr = mi->id;
        ret = stop_module(mi, cmd->command, cmd->caller, cmd->arglen, cmd->args, cmd->result);
        if (ret != 0)
            *cmd->ret_ptr = ret;
        break;
    case CMD_UNLOAD:
    case CMD_SELF_UNLOAD:
        mi = find_module(cmd->modid);
        if (mi == 0) {
            *cmd->ret_ptr = -202;
        } else {
            *cmd->ret_ptr = mi->id;
            ret = unload_module(mi);
            if (ret != 0)
                *cmd->ret_ptr = ret;
        }
        if (cmd->command == CMD_SELF_UNLOAD && *cmd->ret_ptr >= 0) {
            int thid = cmd->caller;

            ChangeThreadPriority(0, 1);
            TerminateThread(thid);
            DeleteThread(thid);
            SignalSema(ml.sema);
            return 0;
        }
        break;
    }
    if (cmd->evflag != 0) {
        ChangeThreadPriority(0, 1);
        SetEventFlag(cmd->evflag, 1);
    }
    return 0;
}

static int modload_exec(modload_cmd_t *cmd)
{
    int ret;
    u32 bits;
    int thid, err;

    if (QueryIntrContext())
        return -100;
    thid = GetThreadId();
    if (thid < 0)
        return thid;
    cmd->ret_ptr = &ret;
    if (thid == ml.thid) {
        cmd->evflag = 0;
        modload_thread(cmd);
    } else {
        cmd->evflag = ml.evflag;
        err = WaitSema(ml.sema);
        if (err < 0)
            return err;
        StartThread(ml.thid, cmd);
        WaitEventFlag(ml.evflag, 1, 0x11, &bits);
        SignalSema(ml.sema);
    }
    return ret;
}

static ModuleInfo_t *find_module(int id)
{
    ModuleInfo_t *mi;

    for (mi = GetLoadcoreInternalData()->image_info; mi != 0; mi = mi->next) {
        if (id == mi->id)
            return mi;
    }
    return 0;
}

static int find_loadmem(void *area)
{
    list_t *p;

    for (p = ml.loadmem.next; p != &ml.loadmem; p = p->next) {
        if (p == area)
            return 0;
    }
    return -1;
}

/* Boot mode 4 type 2: after boot, load the "updater" named by boot mode 5 and run it. */
static int post_boot_callback(int unused)
{
    char *argv[16];
    modload_cmd_t cmd;
    int argc;
    int ret;
    void *saved_gp;
    int flag;
    u32 *boot;
    ModuleInfo_t *mi;

    GET_GP(saved_gp);
    flag = 0;
    boot = QueryBootMode(4);
    if (boot != 0)
        flag = *(u16 *)boot >> 8;
    boot = QueryBootMode(5);
    if (boot == 0) {
        printf("Reboot fail! need file name argument\n");
        return 0;
    }
    memset(argv, 0, sizeof(argv));
    split_args((char *)boot[1], &argc, argv, 15);
    if (flag == 0) {
        cmd.position = 2;
        cmd.access = 1;
        cmd.filename = argv[0];
        cmd.addr = (void *)0x100000;
        cmd.offset = 0;
        cmd.functable = &default_filefunc;
        cmd.funcopt = 0;
        mi = load_file(&cmd, &ret);
    } else {
        mi = 0;
        ret = -1;
    }
    if (ret != 0) {
        printf("updater '%s' can't load\n", argv[0]);
        __asm__("break 1");
        return 0;
    }
    SET_GP(mi->gp);
    ret = mi->entry(argc, argv, 0, mi);
    SET_GP(saved_gp);
    printf("return from updater '%s' return value = %d\n", argv[0], ret);
    __asm__("break 1");
    return 0;
}

static int start_module(ModuleInfo_t *mi, const char *name, int arglen, const char *args, int *result)
{
    int state;
    void *saved_gp;
    char *buf, *p;
    char **argv;
    int argc, res;

    GET_GP(saved_gp);
    if ((mi->newflags & 0xf) != 1)
        return -206;
    for (p = (char *)args, argc = 1; p < args + arglen; argc++)
        p += strlen(p) + 1;
    buf = __builtin_alloca(arglen + strlen(name) + 1);
    argv = __builtin_alloca((argc + 1) * sizeof(char *));
    strcpy(buf, name);
    argv[0] = buf;
    argc = 1;
    p = buf;
    p += strlen(p) + 1;
    if (arglen > 0) {
        argv[1] = p;
        memcpy(p, args, arglen);
        for (; p < argv[1] + arglen; argc++) {
            argv[argc] = p;
            p += strlen(p) + 1;
        }
    }
    argv[argc] = 0;
    mi->newflags = (mi->newflags & 0xfff0) | 2;
    SET_GP(mi->gp);
    res = mi->entry(argc, argv, 0, mi);
    SET_GP(saved_gp);
    ChangeThreadPriority(0, 8);
    if (result != 0)
        *result = res;
    mi->newflags &= 0xfff0;
    switch (res & 3) {
    case 0:
        mi->newflags |= 3;
        break;
    case 2:
        mi->newflags |= 0x13;
        break;
    case 1:
    default:
        CpuSuspendIntr(&state);
        UnLinkLibraryEntries(mi->text_start, mi->text_size);
        UnLinkModule(mi);
        free_module(mi, mi->newflags);
        CpuResumeIntr(state);
        break;
    }
    return 0;
}

static int stop_module(ModuleInfo_t *mi, int command, int caller, int arglen, const char *args, int *result)
{
    void *saved_gp;
    char *buf, *p;
    char **argv;
    int argc, res;

    GET_GP(saved_gp);
    switch (mi->newflags & 0xf) {
    case 1:
    case 2:
        return -207;
    case 4:
    case 5:
        return -216;
    case 6:
    case 7:
        return -208;
    }
    if (!(mi->newflags & 0x10))
        return -211;
    if (command == CMD_STOP && caller == mi->id)
        return -209;
    for (p = (char *)args, argc = 1; p < args + arglen; argc++)
        p += strlen(p) + 1;
    buf = __builtin_alloca(arglen + 1);
    argv = __builtin_alloca((argc + 1) * sizeof(char *));
    strcpy(buf, command == CMD_STOP ? "other" : "self");
    argv[0] = buf;
    argc = 1;
    p = buf;
    p += strlen(p) + 1;
    if (arglen > 0) {
        argv[1] = p;
        memcpy(p, args, arglen);
        for (; p < argv[1] + arglen; argc++) {
            argv[argc] = p;
            p += strlen(p) + 1;
        }
    }
    argv[argc] = 0;
    mi->newflags &= ~0xf;
    mi->newflags |= (command == CMD_STOP) ? 4 : 5;
    SET_GP(mi->gp);
    res = mi->entry(-argc, argv, 0, mi);
    SET_GP(saved_gp);
    ChangeThreadPriority(0, 8);
    if (result != 0)
        *result = res;
    mi->newflags &= 0xfff0;
    switch (res & 3) {
    case 0:
        mi->newflags |= 3;
        return -209;
    case 1:
        mi->newflags |= (command == CMD_STOP) ? 6 : 7;
        return 0;
    case 2:
    default:
        mi->newflags |= 0x13;
        return -209;
    }
}

static int unload_module(ModuleInfo_t *mi)
{
    int state;
    int intr;

    if (!(mi->newflags & 0x10) && (mi->newflags & 0xf) != 1)
        return -211;
    state = mi->newflags & 0xf;
    if (!((state >= 6 && state <= 7) || state == 1))
        return -210;
    CpuSuspendIntr(&intr);
    UnLinkLibraryEntries(mi->text_start, mi->text_size);
    UnLinkModule(mi);
    free_module(mi, mi->newflags);
    CpuResumeIntr(intr);
    return 0;
}

/* Returns 0 only for "rom", "host", "cdrom" and "atfile" followed by a digit or a colon (the names are
 * compared in scrambled form). */
int IsIllegalBootDevice(const char *path)
{
    const char *p = path;
    int c1, c2;
    u32 w;

    do {
        w = *p++;
    } while (w == ' ');
    c1 = *p++;
    c2 = *p++;
    w = (w << 8) | c1;
    w = (w << 8) | c2;
    w = (w << 8) | *p;
    w ^= 0x72e7c42f;
    if ((w >> 8) == 0x88a9)
        goto found;
    p++;
    if (w == 0x1a88b75b)
        goto found;
    if (w == 0x1183b640 && *p++ == 'm')
        goto found;
    if (w == 0x1393a246 && *p++ == 'l' && *p++ == 'e')
        goto found;
    return 1;
found:
    return !((u32)(*p - '0') < 11);
}

/* Loads a whole object file into a temporary buffer and lets loadcore place it. */
static ModuleInfo_t *load_whole_file(modload_cmd_t *cmd, int fd, int size, FileInfo_t *fi, int *flags, int *ret);
static void *read_whole_file(LDfilefunc *ops, void *opt, int fd, int *ret, int size, int type);

static ModuleInfo_t *load_whole_file(modload_cmd_t *cmd, int fd, int size, FileInfo_t *fi, int *flags, int *ret)
{
    int state;
    void *image;
    LDfilefunc *ops = cmd->functable;
    void *opt = cmd->funcopt;

    image = read_whole_file(ops, opt, fd, ret, size, cmd->position != 1);
    if (image != 0) {
        CpuSuspendIntr(&state);
        *flags = alloc_module_memory(image, fi, cmd->position, cmd->addr, cmd->offset, ret);
        CpuResumeIntr(state);
        if (*flags != 0) {
            LoadExecutableObject(image, fi);
            CpuSuspendIntr(&state);
            FreeSysMemory(image);
            CpuResumeIntr(state);
            return (ModuleInfo_t *)(fi->text_start - 48);
        }
        FreeSysMemory(image);
    }
    return 0;
}

/* Loads a relocatable ELF piece by piece: text and data straight to their place, relocations either
 * section by section (access 2) or entry by entry (access 4). */
static ModuleInfo_t *load_elf_file(modload_cmd_t *cmd, int fd, FileInfo_t *fi, int *flags, int *ret)
{
    struct {
        Elf32_Ehdr eh;
        Elf32_Phdr ph[2];
        u8 rest[28];
    } hdr;
    Elf32_Rel rel[4]; /* only two are used */
    int state;
    void *tmp;
    u32 bss;
    Elf32_Shdr *shdr;
    ModuleInfo_t *mi;
    LDfilefunc *ops = cmd->functable;
    void *opt = cmd->funcopt;
    int shsize, i, j, n, count;
    u32 maxrel;
    void *relbuf;

    tmp = 0;
    if (file_read(ops, opt, fd, 0, &hdr, sizeof(hdr), ret) != 0)
        return 0;
    CpuSuspendIntr(&state);
    *flags = alloc_module_memory(&hdr, fi, cmd->position, cmd->addr, cmd->offset, ret);
    CpuResumeIntr(state);
    if (*flags == 0) {
        ops->close(opt, fd);
        return 0;
    }
    bss = fi->text_start + fi->text_size + fi->data_size;
    mi = (ModuleInfo_t *)(fi->text_start - 48);
    shsize = hdr.eh.e_shentsize * hdr.eh.e_shnum;
    if (fi->ModuleType == 1) {
        ops->close(opt, fd);
        *ret = -201;
        goto fail;
    }
    if (CheckThreadStack() < shsize + 768)
        goto no_memory;
    shdr = __builtin_alloca(shsize);
    if (file_read(ops, opt, fd, hdr.ph[1].p_offset, (void *)fi->text_start, hdr.ph[1].p_filesz, ret) != 0)
        goto fail;
    if (file_read(ops, opt, fd, hdr.eh.e_shoff, shdr, shsize, ret) != 0)
        goto fail;
    if (fi->ModuleType != 3) {
        fi->EntryPoint += fi->text_start;
        fi->gp += fi->text_start;
        if (fi->mod_id + 1 != 0)
            fi->mod_id += fi->text_start;
        maxrel = 0;
        for (i = 1; i < hdr.eh.e_shnum; i++) {
            if (shdr[i].sh_type == 9 || shdr[i].sh_type == 4) {
                if (maxrel < shdr[i].sh_size)
                    maxrel = shdr[i].sh_size;
            }
        }
        switch (cmd->access) {
        case 2:
            if (fi->bss_size < maxrel) {
                relbuf = tmp = AllocSysMemory(1, maxrel, 0);
                if (relbuf == 0) {
                no_memory:
                    ops->close(opt, fd);
                    *ret = -400;
                    goto fail;
                }
            } else {
                relbuf = (void *)bss;
            }
            for (i = 1; i < hdr.eh.e_shnum; i++) {
                if (shdr[i].sh_type == 9) {
                    if (file_read(ops, opt, fd, shdr[i].sh_offset, relbuf, shdr[i].sh_size, ret) != 0)
                        goto fail;
                    loadcore_25(fi->text_start, relbuf, shdr[i].sh_size / shdr[i].sh_entsize,
                                shdr[shdr[i].sh_info].sh_addr, shdr[shdr[i].sh_info].sh_size);
                }
            }
            ops->close(opt, fd);
            if (tmp != 0) {
                CpuSuspendIntr(&state);
                FreeSysMemory(tmp);
                CpuResumeIntr(state);
            }
            break;
        case 4:
            *ret = ops->setBufSize(opt, fd, maxrel);
            if (*ret != 0)
                goto close_fail;
            for (i = 1; i < hdr.eh.e_shnum; i++) {
                if (shdr[i].sh_type == 9) {
                    if (file_read(ops, opt, fd, shdr[i].sh_offset, 0, 0, ret) != 0)
                        goto fail;
                    *ret = ops->beforeRead(opt, fd, shdr[i].sh_size);
                    if (*ret != 0)
                        goto close_fail;
                    count = shdr[i].sh_size / shdr[i].sh_entsize;
                    for (j = 0; j < count; j += n) {
                        n = 1;
                        if (file_read(ops, opt, fd, -1, &rel[0], sizeof(Elf32_Rel), ret) != 0)
                            goto fail;
                        /* A HI16 entry is applied together with the LO16 entry that follows it. */
                        if (rel[0].r_type == 5) {
                            n = 2;
                            if (file_read(ops, opt, fd, -1, &rel[1], sizeof(Elf32_Rel), ret) != 0)
                                goto fail;
                        }
                        loadcore_25(fi->text_start, &rel[0], n, shdr[shdr[i].sh_info].sh_addr,
                                    shdr[shdr[i].sh_info].sh_size);
                    }
                }
            }
            ops->close(opt, fd);
            break;
        }
    } else {
        ops->close(opt, fd);
    }
    if (fi->bss_size != 0)
        wmemset((void *)bss, 0, fi->bss_size);
    loadcore_26(fi, mi);
    return mi;

close_fail:
    ops->close(opt, fd);
fail:
    CpuSuspendIntr(&state);
    if (tmp != 0)
        FreeSysMemory(tmp);
    if (mi != 0)
        free_module(mi, *flags);
    CpuResumeIntr(state);
    return 0;
}

static int open_file(LDfilefunc *ops, void *opt, const char *filename, int *size);

static ModuleInfo_t *load_file(modload_cmd_t *cmd, int *ret)
{
    FileInfo_t fi;
    int size;
    int flags;
    int state;
    ModuleInfo_t *mi;
    int fd;

    *ret = -201;
    if (cmd->filename == 0)
        return 0;
    if (IsIllegalBootDevice(cmd->filename))
        return 0;
    fd = open_file(cmd->functable, cmd->funcopt, cmd->filename, &size);
    if (fd < 0) {
        *ret = fd;
        return 0;
    }
    *ret = 0;
    mi = 0;
    switch (cmd->access) {
    case 1:
        mi = load_whole_file(cmd, fd, size, &fi, &flags, ret);
        break;
    case 2:
    case 4:
        mi = load_elf_file(cmd, fd, &fi, &flags, ret);
        break;
    }
    if (mi == 0)
        return 0;
    CpuSuspendIntr(&state);
    if (LinkLibraryEntries(fi.text_start, fi.text_size) < 0) {
        free_module(mi, flags);
        *ret = -200;
        CpuResumeIntr(state);
        return 0;
    }
    FlushIcache();
    mi->newflags = flags;
    LinkModule(mi);
    CpuResumeIntr(state);
    return mi;
}

static int open_file(LDfilefunc *ops, void *opt, const char *filename, int *size)
{
    int fd;

    fd = file_open(ops, opt, filename, 1);
    if (fd < 0)
        return -203;
    *size = ops->getfsize(opt, fd);
    if (*size <= 0) {
        close(fd);
        return -204;
    }
    return fd;
}

static void *read_whole_file(LDfilefunc *ops, void *opt, int fd, int *ret, int size, int type)
{
    int state;
    void *buf;

    *ret = 0;
    CpuSuspendIntr(&state);
    buf = AllocSysMemory(type, size, 0);
    CpuResumeIntr(state);
    if (buf == 0) {
        *ret = -400;
        ops->close(opt, fd);
        return 0;
    }
    if (file_read(ops, opt, fd, 0, buf, size, ret) != 0) {
        CpuSuspendIntr(&state);
        FreeSysMemory(buf);
        CpuResumeIntr(state);
        return 0;
    }
    ops->close(opt, fd);
    return buf;
}

/* Seeks (offset >= 0) and reads; on failure closes the file and sets *ret. */
static int file_read(LDfilefunc *ops, void *opt, int fd, int offset, void *buf, int size, int *ret)
{
    if (offset >= 0) {
        if (ops->lseek(opt, fd, offset, 0) < 0)
            goto fail;
    }
    if (size > 0) {
        if (ops->read(opt, fd, buf, size) != size)
            goto fail;
    }
    return 0;
fail:
    ops->close(opt, fd);
    *ret = -204;
    return -1;
}

static ModuleInfo_t *load_buffer(void *buffer, int position, void *addr, int offset, int *ret)
{
    FileInfo_t fi;
    int state;
    ModuleInfo_t *mi;
    int flags, link;

    CpuSuspendIntr(&state);
    flags = alloc_module_memory(buffer, &fi, position, addr, offset, ret);
    if (flags != 0) {
        LoadExecutableObject(buffer, &fi);
        link = LinkLibraryEntries(fi.text_start, fi.text_size);
        mi = (ModuleInfo_t *)(fi.text_start - 48);
        if (link >= 0) {
            FlushIcache();
            mi->newflags = flags;
            LinkModule(mi);
            CpuResumeIntr(state);
            return mi;
        }
        free_module(mi, flags);
        *ret = -200;
    }
    CpuResumeIntr(state);
    return 0;
}

static int overlaps(u32 start, u32 size, u32 other, u32 other_size)
{
    if (start >= other && start < other + other_size)
        return 1;
    start = start + size - 1;
    if (start >= other && start < other + other_size)
        return 1;
    return 0;
}

/* Reserves room for a module in an AllocLoadMemory area: offset 1 = after the last one, else at that offset. */
static void *loadmem_alloc(FileInfo_t *fi, void *mem, u32 offset, int *ret)
{
    loadmem_t *area = mem;
    loadmem_node_t *next, *node, *prev;
    u32 size = fi->MemSize + 64;
    list_t *p;

    if (offset == 1) {
        next = &area->head;
        prev = (loadmem_node_t *)next->link.prev;
        node = (loadmem_node_t *)((char *)prev + prev->size);
    } else {
        if (offset < 32 || (offset & 0xf) != 0) {
            *ret = -217;
            return 0;
        }
        node = (loadmem_node_t *)((char *)area + offset);
        for (p = area->head.link.next; next = (loadmem_node_t *)p, p != &area->head.link; p = p->next) {
            if (node < next)
                break;
        }
        prev = (loadmem_node_t *)next->link.prev;
    }
    if (overlaps((u32)node, size, (u32)prev, prev->size) || overlaps((u32)node, size, (u32)next, next->size)) {
        *ret = -205;
        return 0;
    }
    list_insert_before(&next->link, &node->link);
    node->size = size;
    return node + 1;
}

/* Finds out the kind of object and gets memory for it. Returns the module flags (1, or 0x21 inside a
 * load memory area), 0 on failure. */
static int alloc_module_memory(void *image, FileInfo_t *fi, int position, void *addr, int offset, int *ret)
{
    int flags = 1;
    u32 base;

    switch (ProbeExecutableObject(image, fi)) {
    case 1:
    case 3:
        /* fixed address */
        base = (((fi->text_start - 48) >> 8) << 8) & 0x1fffffff;
        if (AllocSysMemory(2, fi->MemSize + fi->text_start - base, (void *)base) != 0)
            break;
        if (QueryBlockTopAddress((void *)base) > 0) {
            *ret = -205;
            return 0;
        } else {
            *ret = -400;
            return 0;
        }
    case 4:
        /* relocatable */
        if (position != 2) {
            fi->text_start = (u32)AllocSysMemory(position, fi->MemSize + 48, 0);
        } else if (offset == 0) {
            fi->text_start = (u32)AllocSysMemory(2, fi->MemSize + 48, addr);
        } else if (find_loadmem(addr) == 0) {
            fi->text_start = (u32)loadmem_alloc(fi, addr, offset, ret);
            if (fi->text_start == 0)
                return 0;
            flags = 0x21;
        } else {
            fi->text_start = 0;
        }
        if (fi->text_start == 0) {
            *ret = -400;
            return 0;
        }
        fi->text_start += 48;
        break;
    default:
        *ret = -201;
        return 0;
    }
    return flags;
}

static void free_module(ModuleInfo_t *mi, int flags)
{
    if (!(flags & 0x20))
        FreeSysMemory((void *)(((u32)mi >> 8) << 8));
    else
        list_remove((list_t *)((char *)mi - 16));
}

static int file_open(LDfilefunc *ops, void *opt, const char *filename, int flags)
{
    int fd;

    ops->beforeOpen(opt, filename, flags);
    fd = open(filename, flags);
    ops->afterOpen(opt, fd);
    return fd;
}

static int op_before_open(void *opt, const char *filename, int flags)
{
    return 0;
}

static int op_after_open(void *opt, int fd)
{
    return 0;
}

static int op_close(void *opt, int fd)
{
    return close(fd);
}

static int op_set_buf_size(void *opt, int fd, u32 nbyte)
{
    return 0;
}

static int op_before_read(void *opt, int fd, u32 nbyte)
{
    return 0;
}

static int op_read(void *opt, int fd, void *buf, u32 nbyte)
{
    return read(fd, buf, nbyte);
}

static int op_lseek(void *opt, int fd, int offset, int whence)
{
    return lseek(fd, offset, whence);
}

static int op_getfsize(void *opt, int fd)
{
    int size = lseek(fd, 0, 2);

    if (size < 0)
        return size;
    lseek(fd, 0, 0);
    return size;
}

static char *skip_blanks(char *s)
{
    while (*s == ' ' || *s == '\t' || *s == '\n')
        *s++ = 0;
    return s;
}

static char *skip_word(char *s)
{
    while (*s != 0 && *s != ' ' && *s != '\t' && *s != '\n')
        s++;
    return s;
}

static void split_args(char *s, int *argc, char **argv, int max)
{
    int n;

    s = skip_blanks(s);
    for (n = 0; *s != 0 && n < max;) {
        *argv++ = s;
        s = skip_word(s);
        n++;
        if (*s == 0)
            break;
        *s++ = 0;
        s = skip_blanks(s);
    }
    *argc = n;
}

void SetSecrmanCallbacks(void *card_boot, void *disk_boot, void *load)
{
    ml.secrman[0] = card_boot;
    ml.secrman[1] = disk_boot;
    ml.secrman[2] = load;
}

void SetCheckKelfPathCallback(void *check)
{
    ml.check_kelf_path = check;
}

void GetCheckKelfPathCallback(void **check, void **load)
{
    *check = ml.check_kelf_path;
    *load = ml.secrman[2];
}
