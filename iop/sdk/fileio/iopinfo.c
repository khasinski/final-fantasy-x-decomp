/* FILEIO - "iop infomation service": RPC server 0x80000007 (its thread is never started by _start). */
#include "iop.h"

static int info_result[4];
static u8 info_rpc_buf[0x40];
static SifRpcDataQueue_t info_queue;
static SifRpcServerData_t info_server;

static void info_get_boot_mode(void *arg, int size, int *result)
{
    u16 *boot = QueryBootMode(6);

    if (boot == 0)
        *result = 0x800;
    else
        *result = *boot & 0xfffc;
}

static void *info_rpc(u32 fno, void *data, int size)
{
    switch (fno) {
    case 1:
        info_get_boot_mode(data, size, info_result);
        break;
    default:
        printf("sce_iopinfo: unrecognized code %x\n", fno);
        break;
    }
    return info_result;
}

int iopinfo_thread(void *arg)
{
    if (!sceSifCheckInit())
        sceSifInit();
    printf("iop infomation service (00/02/29)\n");
    sceSifInitRpc(0);
    sceSifSetRpcQueue(&info_queue, GetThreadId());
    sceSifRegisterRpc(&info_server, 0x80000007, info_rpc, info_rpc_buf, 0, 0, &info_queue);
    sceSifRpcLoop(&info_queue);
    return 0;
}
