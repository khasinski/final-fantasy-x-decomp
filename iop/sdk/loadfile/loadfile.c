#include "loadfile.h"

typedef struct {
    const char *name;
    unsigned short version;
} ModuleInfo;

/* request packets sent by the EE */
typedef struct {
    int arg_len;     /* 0x000 (for LOAD_ELF: the entry point, unused) */
    int unused;      /* 0x004 */
    char path[252];  /* 0x008 */
    char args[252];  /* 0x104 (for LOAD_ELF: the section name) */
} LoadModulePkt;

typedef struct {
    void *addr;      /* 0x000 */
    int type;        /* 0x004 */
    u32 value;       /* 0x008 */
} AddrPkt;

typedef struct {
    int id;          /* 0x000 module id or buffer address */
    int arg_len;     /* 0x004 */
    char name[252];  /* 0x008 */
    char args[252];  /* 0x104 */
} ModulePkt;

extern int loadfile_build_version;

static void *loadfile_load_module(LoadModulePkt *pkt);
static void *loadfile_load_elf(LoadModulePkt *pkt);
static void *loadfile_set_addr(AddrPkt *pkt);
static void *loadfile_get_addr(AddrPkt *pkt);
static void *loadfile_load_kelf_module(LoadModulePkt *pkt);
static void *loadfile_load_kelf(LoadModulePkt *pkt);
static void *loadfile_load_buffer(ModulePkt *pkt);
static void *loadfile_stop_module(ModulePkt *pkt);
static void *loadfile_unload_module(ModulePkt *pkt);
static void *loadfile_search_by_name(ModulePkt *pkt);
static void *loadfile_search_by_address(ModulePkt *pkt);
static int loadfile_thread(void);
static void *loadfile_rpc_server(int fno, void *buffer, int length);

ModuleInfo Module = { "LoadModuleByEE", 0x0201 };

static void *(*loadfile_functions[])() = {
    loadfile_load_module,
    loadfile_load_elf,
    loadfile_set_addr,
    loadfile_get_addr,
    loadfile_load_kelf_module,
    loadfile_load_kelf,
    loadfile_load_buffer,
    loadfile_stop_module,
    loadfile_unload_module,
    loadfile_search_by_name,
    loadfile_search_by_address,
};

static SifRpcDataQueue_t rpc_queue;
static SifRpcServerData_t rpc_server;
static int rpc_buffer[128];
static int rpc_result[3];

int _start(void)
{
    iop_thread_t param;
    int *bm;
    int id;

    FlushDcache();
    bm = QueryBootMode(3);
    if (bm != NULL) {
        int mode = bm[1];

        if (mode & 1) {
            printf(" No SIF service(loadfile)\n");
            return 1;
        }
        if (mode & 2) {
            printf(" No LoadFile service\n");
            return 1;
        }
    }
    CpuEnableIntr();
    param.attr = 0x02000000;
    param.thread = loadfile_thread;
    param.priority = 88;
    param.stacksize = 0x1000;
    param.option = 0;
    id = CreateThread(&param);
    if (id > 0) {
        StartThread(id, NULL);
        return 0;
    }
    return 1;
}

static int loadfile_thread(void)
{
    printf("Load File service.(99/11/05)\n");
    sceSifInitRpc(0);
    sceSifSetRpcQueue(&rpc_queue, GetThreadId());
    sceSifRegisterRpc(&rpc_server, 0x80000006, loadfile_rpc_server, rpc_buffer, NULL, NULL, &rpc_queue);
    sceSifRpcLoop(&rpc_queue);
    return 0;
}

static void *loadfile_load_module(LoadModulePkt *pkt)
{
    if (IsIllegalBootDevice(pkt->path)) {
        rpc_result[0] = -201;
        return rpc_result;
    }
    printf("loadmodule: fname %s args %d arg %s\n", pkt->path, pkt->arg_len, pkt->args);
    rpc_result[0] = LoadStartModule(pkt->path, pkt->arg_len, pkt->args, &rpc_result[1]);
    printf("loadmodule: id %d, ret %d\n", rpc_result[0], rpc_result[1]);
    return rpc_result;
}

static void *loadfile_load_kelf_module(LoadModulePkt *pkt)
{
    rpc_result[0] = LoadStartKelfModule(pkt->path, pkt->arg_len, pkt->args, &rpc_result[1]);
    return rpc_result;
}

static void *loadfile_load_elf(LoadModulePkt *pkt)
{
    int epc, gp;

    if (IsIllegalBootDevice(pkt->path)) {
        rpc_result[0] = 0;
        return rpc_result;
    }
    printf("loadelf: fname %s secname %s\n", pkt->path, pkt->args);
    rpc_result[0] = loadelf_load(pkt->path, pkt->arg_len, pkt->args, &epc, &gp);
    if (rpc_result[0] < 0) {
        rpc_result[0] = 0;
    } else {
        rpc_result[0] = epc;
        rpc_result[1] = gp;
        rpc_result[2] = 0;
    }
    return rpc_result;
}

static void *loadfile_load_kelf(LoadModulePkt *pkt)
{
    int epc, gp;

    rpc_result[0] = loadelf_load_kelf(pkt->path, pkt->arg_len, pkt->args, &epc, &gp);
    if (rpc_result[0] < 0) {
        rpc_result[0] = 0;
    } else {
        rpc_result[0] = epc;
        rpc_result[1] = gp;
        rpc_result[2] = 0;
    }
    return rpc_result;
}

static void *loadfile_get_addr(AddrPkt *pkt)
{
    void *addr = pkt->addr;
    int type = pkt->type;

    printf("get val add %x type %x ", addr, type);
    if (type == 0)
        *(u8 *)rpc_result = *(volatile u8 *)addr;
    else if (type == 1)
        *(u16 *)rpc_result = *(volatile u16 *)addr;
    else if (type == 2)
        *(u32 *)rpc_result = *(volatile u32 *)addr;
    printf("ret %x\n", rpc_result[0]);
    return rpc_result;
}

static void *loadfile_set_addr(AddrPkt *pkt)
{
    void *addr = pkt->addr;
    int type = pkt->type;

    printf("set val add %x type %x ", addr, type);
    if (type == 0)
        *(volatile u8 *)addr = pkt->value;
    else if (type == 1)
        *(volatile u16 *)addr = pkt->value;
    else if (type == 2)
        *(volatile u32 *)addr = pkt->value;
    rpc_result[0] = 0;
    return rpc_result;
}

static void *loadfile_load_buffer(ModulePkt *pkt)
{
    int id;

    printf("loadbuffer: addrres %x args %d arg %s\n", pkt->id, pkt->arg_len, pkt->args);
    id = LoadModuleBuffer((void *)pkt->id);
    if (id < 0)
        rpc_result[0] = id;
    else
        rpc_result[0] = StartModule(id, "LBbyEE", pkt->arg_len, pkt->args, &rpc_result[1]);
    printf("loadbuffer: id %d, ret %d\n", rpc_result[0], rpc_result[1]);
    return rpc_result;
}

static void *loadfile_stop_module(ModulePkt *pkt)
{
    printf("stopmodule: module id %x args %d arg %s\n", pkt->id, pkt->arg_len, pkt->args);
    rpc_result[0] = StopModule(pkt->id, pkt->arg_len, pkt->args, &rpc_result[1]);
    printf("stopmodule: return %d, result %d\n", rpc_result[0], rpc_result[1]);
    return rpc_result;
}

static void *loadfile_unload_module(ModulePkt *pkt)
{
    printf("unloadmodule: module id %x\n", pkt->id);
    rpc_result[0] = UnloadModule(pkt->id);
    printf("unloadmodule: return %d\n", rpc_result[0]);
    return rpc_result;
}

static void *loadfile_search_by_name(ModulePkt *pkt)
{
    printf("searchbyname: module name %s\n", pkt->name);
    rpc_result[0] = SearchModuleByName(pkt->name);
    printf("searchbyname: return %d\n", rpc_result[0]);
    return rpc_result;
}

static void *loadfile_search_by_address(ModulePkt *pkt)
{
    printf("searchbyaddress: address %x\n", pkt->id);
    rpc_result[0] = SearchModuleByAddress((void *)pkt->id);
    printf("searchbyaddress: return %d\n", rpc_result[0]);
    return rpc_result;
}

static void *loadfile_rpc_server(int fno, void *buffer, int length)
{
    if ((u32)fno < 11)
        return loadfile_functions[fno](buffer);
    if (fno == 255) {
        rpc_result[0] = loadfile_build_version;
        return rpc_result;
    }
    return NULL;
}
