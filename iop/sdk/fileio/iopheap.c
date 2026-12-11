/* FILEIO - "iop heap service": RPC server 0x80000003, lets the EE allocate IOP memory and load files into it. */
#include "iop.h"

static int heap_result[4];
static SifRpcDataQueue_t heap_queue;
static SifRpcServerData_t heap_server;
static u8 heap_rpc_buf[0x100];

typedef struct {
    void *addr;
    char name[252];
} heap_load_arg_t;

static void heap_load(heap_load_arg_t *arg, int size, int *result)
{
    int fd, len, ret;

    fd = open(arg->name, 1);
    if (fd < 0) {
        printf("load heap :error \n");
        ret = -1;
    } else {
        len = lseek(fd, 0, 2);
        lseek(fd, 0, 0);
        if (len != read(fd, arg->addr, len))
            ret = -2;
        else
            ret = 0;
        close(fd);
    }
    *result = ret;
}

static void heap_alloc(int *arg, int size, void **result)
{
    int state;
    void *p;

    CpuSuspendIntr(&state);
    p = AllocSysMemory(0, arg[0], 0);
    CpuResumeIntr(state);
    *result = p;
}

static void heap_alloc_at(int *arg, int size, void **result)
{
    int state;
    void *p;

    CpuSuspendIntr(&state);
    p = AllocSysMemory(arg[1], arg[0], (void *)arg[2]);
    CpuResumeIntr(state);
    *result = p;
}

static void heap_free(void **arg, int size, int *result)
{
    int state;

    CpuSuspendIntr(&state);
    *result = FreeSysMemory(arg[0]);
    CpuResumeIntr(state);
}

static void *heap_rpc(u32 fno, void *data, int size)
{
    switch (fno) {
    case 3:
        heap_load(data, size, heap_result);
        break;
    case 1:
        heap_alloc(data, size, (void **)heap_result);
        break;
    case 2:
        heap_free(data, size, heap_result);
        break;
    case 4:
        heap_alloc_at(data, size, (void **)heap_result);
        break;
    default:
        printf("sce_iopmem: unrecognized code %x\n", fno);
        break;
    }
    return heap_result;
}

int iopheap_thread(void *arg)
{
    if (!sceSifCheckInit())
        sceSifInit();
    printf("iop heap service (99/11/03)\n");
    sceSifInitRpc(0);
    sceSifSetRpcQueue(&heap_queue, GetThreadId());
    sceSifRegisterRpc(&heap_server, 0x80000003, heap_rpc, heap_rpc_buf, 0, 0, &heap_queue);
    sceSifRpcLoop(&heap_queue);
    return 0;
}
