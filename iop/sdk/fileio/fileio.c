/* FILEIO - "Multi Threaded Fileio module": RPC server 0x80000001, runs ioman calls for the EE.
 *
 * Every request starts with three words the EE gets back unchanged in the reply. open creates a thread
 * with a message box for the new descriptor; close/read/write/lseek/lseek64 are queued to that thread.
 * Every other call runs in a thread of its own. Replies are sent as SIF command 0x80000011. */
#include "iop.h"

/* Module id; the server answers call 255 with the build number at its end. */
char fileio_id[16] = "PsIIfileio  2340";

#define FIO_CMD_REPLY    0x80000011
#define FIO_CMD_POWEROFF 0x80000013
#define FIO_MAX_THREADS  32
#define FIO_REQ_SIZE     0xc40

enum {
    FIO_OPEN, FIO_CLOSE, FIO_READ, FIO_WRITE, FIO_LSEEK, FIO_IOCTL, FIO_REMOVE, FIO_MKDIR, FIO_RMDIR,
    FIO_DOPEN, FIO_DCLOSE, FIO_DREAD, FIO_GETSTAT, FIO_CHSTAT, FIO_FORMAT, FIO_ADDDRV, FIO_DELDRV,
    FIO_RENAME, FIO_CHDIR, FIO_SYNC, FIO_MOUNT, FIO_UMOUNT, FIO_LSEEK64, FIO_DEVCTL, FIO_SYMLINK,
    FIO_READLINK, FIO_IOCTL2
};

typedef struct {
    int tag0, tag1, tag2;
} fio_tag_t;

typedef struct {
    int tag0;
    int fno;
    int tag1;
    int tag2;
} fio_reply_head_t;

/* (Expression macros: a do/while wrapper would leave loop notes that stop the scheduler.) */
#define FIO_REPLY_HEAD(reply, req, n) \
    ((reply).head.tag0 = (req)->tag.tag0, (reply).head.fno = (n), \
     (reply).head.tag1 = (req)->tag.tag1, (reply).head.tag2 = (req)->tag.tag2)

#define FIO_CLEAR_PAD(reply) ((reply).pad[2] = 0, (reply).pad[1] = 0, (reply).pad[0] = 0)

typedef struct {
    fio_reply_head_t head;
    int result;
    int pad[3];
} fio_reply_t;

typedef struct {
    fio_reply_head_t head;
    long long result;
    int pad[2];
} fio_reply64_t;

typedef struct {
    fio_reply_head_t head;
    int result;
    int head_size;
    int tail_size;
    u32 head_addr;
    u32 tail_addr;
    u8 head_buf[64];
    u8 tail_buf[64];
} fio_read_reply_t;

typedef struct {
    fio_reply_head_t head;
    int result;
    int ee_buf;
    u8 data[324];
} fio_dirent_reply_t;

typedef struct {
    fio_reply_head_t head;
    int result;
    int ee_buf;
    u32 buflen;
    u8 buf[1024];
} fio_buf_reply_t;

typedef struct { fio_tag_t tag; int flags; int mode; char name[1024]; int ee_fd; } fio_open_req_t;
typedef struct { fio_tag_t tag; int fd; int ee_fd; } fio_close_req_t;
typedef struct { fio_tag_t tag; int fd; u32 addr; int size; int pad; int ee_fd; } fio_read_req_t;
typedef struct { fio_tag_t tag; int fd; u32 addr; int size; int head_size; u8 head_buf[16]; int ee_fd; } fio_write_req_t;
typedef struct { fio_tag_t tag; int fd; int offset; int whence; int ee_fd; } fio_lseek_req_t;
typedef struct { fio_tag_t tag; int fd; long long offset; int whence; int ee_fd; } fio_lseek64_req_t;
typedef struct { fio_tag_t tag; int fd; int cmd; u8 arg[1024]; int ee_buf; u32 buflen; u32 arglen; } fio_ioctl_req_t;
typedef struct { fio_tag_t tag; char name[1024]; } fio_name_req_t;
typedef struct { fio_tag_t tag; int mode; char name[1024]; } fio_mkdir_req_t;
typedef struct { fio_tag_t tag; char dev[1024]; char blockdev[1024]; u8 arg[1024]; int arglen; } fio_format_req_t;
typedef struct { fio_tag_t tag; int fd; int ee_buf; } fio_fd_req_t;
typedef struct { fio_tag_t tag; int ee_buf; char name[1024]; } fio_getstat_req_t;
typedef struct { fio_tag_t tag; u32 mask; u8 stat[64]; char name[1024]; } fio_chstat_req_t;
typedef struct { fio_tag_t tag; char name[1024]; char other[1024]; } fio_name2_req_t;
typedef struct { fio_tag_t tag; int pad; int flag; char dev[1024]; } fio_sync_req_t;
typedef struct { fio_tag_t tag; char fs[1024]; char dev[1024]; u8 arg[1024]; int flag; int arglen; } fio_mount_req_t;
typedef struct { fio_tag_t tag; char name[1024]; u8 arg[1024]; int cmd; u32 arglen; int ee_buf; u32 buflen; } fio_devctl_req_t;
typedef struct { fio_tag_t tag; u32 buflen; int ee_buf; char path[1024]; } fio_readlink_req_t;

/* A request queued to the thread that owns the descriptor. */
typedef struct {
    void *next;
    u8 priority;
    int fno;
    int mbxid;
    u8 data[FIO_REQ_SIZE - 16];
} fio_msg_t;

static int fio_debug = 0;

/* Transfer buffers for read/write: at most four at a time, the first one allocated is kept. */
static int rwbuf_count = 0;
static void *rwbuf_first = 0;
static int rwbuf_first_size = 0;
static int rwbuf_first_used = 0;

static int fio_thread_ids[FIO_MAX_THREADS] = { [0 ... FIO_MAX_THREADS - 1] = -1 };

void *fio_ee_reply_addr;
int fio_mbx_ids[32];

static int rwbuf_evflg;
static void *rwbuf_tab[4];
static int fio_result[4];
static SifRpcDataQueue_t fio_queue;
static SifRpcServerData_t fio_server;
static u8 fio_rpc_buf[FIO_REQ_SIZE];

static void *rwbuf_alloc(int *size)
{
    u32 bits;
    int state;
    void *buf;
    int i, j, sz;

    WaitEventFlag(rwbuf_evflg, 1, 0x10, &bits);
    CpuSuspendIntr(&state);
    if (rwbuf_first != 0 && rwbuf_first_size != 0 && rwbuf_first_used == 0) {
        buf = rwbuf_first;
        rwbuf_first_used = 1;
        rwbuf_count++;
        sz = rwbuf_first_size;
    } else {
        *size = 0;
        for (i = 0, sz = 0x4000; i < 8; i++, sz /= 2) {
            buf = AllocSysMemory(1, sz, 0);
            if (buf != 0) {
                rwbuf_count++;
                if (rwbuf_first == 0 || rwbuf_first_size == 0) {
                    rwbuf_first = buf;
                    rwbuf_first_size = sz;
                    rwbuf_first_used = 1;
                }
                for (j = 0; j < 4; j++) {
                    if (rwbuf_tab[j] == 0) {
                        rwbuf_tab[j] = buf;
                        break;
                    }
                }
                break;
            }
        }
        if (i == 8) {
            SetEventFlag(rwbuf_evflg, 1);
            CpuResumeIntr(state);
            return 0;
        }
    }
    *size = sz;
    if (rwbuf_count < 4)
        SetEventFlag(rwbuf_evflg, 1);
    CpuResumeIntr(state);
    return buf;
}

static void rwbuf_free(void *buf)
{
    int state;
    int j;

    CpuSuspendIntr(&state);
    if (buf == rwbuf_first && buf != 0) {
        rwbuf_first_used = 0;
        rwbuf_count--;
        SetEventFlag(rwbuf_evflg, 1);
    } else if (FreeSysMemory(buf) == 0) {
        rwbuf_count--;
        for (j = 0; j < 4; j++) {
            if (rwbuf_tab[j] == buf) {
                rwbuf_tab[j] = 0;
                break;
            }
        }
        SetEventFlag(rwbuf_evflg, 1);
    }
    CpuResumeIntr(state);
}

static void *fio_req_alloc(void)
{
    int state;
    void *p;

    CpuSuspendIntr(&state);
    p = AllocSysMemory(1, FIO_REQ_SIZE, 0);
    CpuResumeIntr(state);
    return p;
}

static void fio_req_free(void *p)
{
    int state;

    CpuSuspendIntr(&state);
    FreeSysMemory(p);
    CpuResumeIntr(state);
}

static int fio_open(void *arg)
{
    fio_open_req_t *req = arg;
    SifCmdHeader_t cmd;
    fio_reply_t reply;
    int fd, id;

    if (fio_debug > 0)
        printf("open name %s flag 0x%x mode 0x%x\n", req->name, req->flags, req->mode);
    fd = open(req->name, req->flags, req->mode);
    FIO_REPLY_HEAD(reply, req, FIO_OPEN);
    reply.result = fd;
    FIO_CLEAR_PAD(reply);
    id = sceSifSendCmd(FIO_CMD_REPLY, &cmd, sizeof(cmd), &reply, fio_ee_reply_addr, sizeof(reply));
    while (sceSifDmaStat(id) >= 0)
        ;
    return fd;
}

static void fio_close(void *arg)
{
    fio_close_req_t *req = arg;
    SifCmdHeader_t cmd;
    fio_reply_t reply;
    int id;

    if (fio_debug > 0)
        printf("close fd = %d\n", req->fd);
    FIO_REPLY_HEAD(reply, req, FIO_CLOSE);
    reply.result = close(req->fd);
    FIO_CLEAR_PAD(reply);
    id = sceSifSendCmd(FIO_CMD_REPLY, &cmd, sizeof(cmd), &reply, fio_ee_reply_addr, sizeof(reply));
    while (sceSifDmaStat(id) >= 0)
        ;
}

static void fio_lseek(void *arg)
{
    fio_lseek_req_t *req = arg;
    SifCmdHeader_t cmd;
    fio_reply_t reply;
    int id;

    FIO_REPLY_HEAD(reply, req, FIO_LSEEK);
    reply.result = lseek(req->fd, req->offset, req->whence);
    FIO_CLEAR_PAD(reply);
    id = sceSifSendCmd(FIO_CMD_REPLY, &cmd, sizeof(cmd), &reply, fio_ee_reply_addr, sizeof(reply));
    while (sceSifDmaStat(id) >= 0)
        ;
}

/* Reads straight into EE memory in 64-byte aligned blocks; the unaligned head and tail travel in the reply. */
static void fio_read(void *arg)
{
    SifDmaTransfer_t dma;
    SifCmdHeader_t cmd;
    fio_read_reply_t reply;
    int bufsize;
    int state;
    u8 *buf;
    int fd;
    u32 head_addr, tail_addr;
    u32 addr, p, end;
    int size, head, mid, tail, total, n, i, id, cmdid;
    int ret = 0;
    fio_read_req_t *req = arg;

    buf = rwbuf_alloc(&bufsize);
    if (buf == 0) {
        Kprintf("Error:Cannot alloc r/w buffer\n");
        ret = -12;
        tail = 0;
        head = 0;
        total = 0;
        tail_addr = 0;
        head_addr = 0;
        goto send;
    }
    size = req->size;
    fd = req->fd;
    addr = req->addr;
    total = 0;
    if (size < 64) {
        head = size;
        p = 0;
        mid = 0;
        tail = 0;
        head_addr = addr;
        tail_addr = 0;
    } else {
        if ((addr & 0x3f) == 0) {
            head = 0;
        } else {
            u32 base = (addr >> 6) << 6;
            u32 prev = addr - 64;

            head = base - prev;
        }
        head_addr = addr;
        p = addr + head;
        end = addr + size;
        mid = ((end >> 6) << 6) - p;
        tail_addr = p + mid;
        tail = end - tail_addr;
    }
    id = 0;
    if (head > 0) {
        ret = read(fd, reply.head_buf, head);
        if (head != ret) {
            head = 0;
            if (ret > 0)
                head = ret;
            total += head;
            goto send;
        }
        total += ret;
    }
    while (mid > 0) {
        n = mid;
        if (bufsize < mid)
            n = bufsize;
        while (sceSifDmaStat(id) >= 0)
            ;
        ret = read(fd, buf, n);
        if (n != ret) {
            int aligned;
            u8 *src;
            int blocks;

            if (ret <= 0)
                goto send;
            /* Short read: send the whole 64-byte blocks and return the rest in the reply.
             * (The block count passes through tail; the copy is left dead in the original code.) */
            tail = ret >> 6;
            blocks = tail;
            tail = ret - (blocks << 6);
            aligned = blocks << 6;
            tail_addr = p + aligned;
            src = buf;
            for (i = 0; i < tail; i++)
                reply.tail_buf[i] = src[aligned + i];
            if (aligned != 0) {
                dma.src = buf;
                dma.dest = (void *)p;
                dma.size = aligned;
                dma.attr = 0;
                CpuSuspendIntr(&state);
                sceSifSetDma(&dma, 1);
                CpuResumeIntr(state);
            }
            total += ret;
            goto send;
        }
        dma.src = buf;
        dma.dest = (void *)p;
        dma.size = ret;
        dma.attr = 0;
        CpuSuspendIntr(&state);
        id = sceSifSetDma(&dma, 1);
        total += ret;
        mid -= ret;
        CpuResumeIntr(state);
        p += ret;
    }
    if (tail > 0) {
        ret = read(fd, reply.tail_buf, tail);
        if (tail != ret) {
            tail = 0;
            if (ret > 0)
                tail = ret;
        }
        total += tail;
    }
send:
    reply.head_addr = head_addr;
    reply.tail_addr = tail_addr;
    reply.head_size = head;
    reply.tail_size = tail;
    FIO_REPLY_HEAD(reply, req, FIO_READ);
    if (ret >= 0)
        reply.result = total;
    else
        reply.result = ret;
    cmdid = sceSifSendCmd(FIO_CMD_REPLY, &cmd, sizeof(cmd), &reply, fio_ee_reply_addr, sizeof(reply));
    while (sceSifDmaStat(cmdid) >= 0)
        ;
    rwbuf_free(buf);
}

/* The first bytes come with the request, the rest is fetched from EE memory through the transfer buffer. */
static void fio_write(void *arg)
{
    fio_reply_t reply;
    SifRpcReceiveData_t rdata;
    SifCmdHeader_t cmd;
    int bufsize;
    void *buf;
    int fd, size, head, total, n, id;
    u32 addr;
    int ret = 0;
    fio_write_req_t *req = arg;

    buf = rwbuf_alloc(&bufsize);
    if (buf == 0) {
        Kprintf("Error:Cannot alloc r/w buffer\n");
        total = 0;
        ret = -12;
        goto send;
    }
    size = req->size;
    head = req->head_size;
    fd = req->fd;
    total = 0;
    if (head > 0) {
        ret = write(fd, req->head_buf, head);
        if (ret != head) {
            if (ret > 0)
                total = ret;
            goto send;
        }
        total = ret;
    }
    addr = req->addr + head;
    size -= head;
    while (size != 0) {
        n = size;
        if (bufsize < size)
            n = bufsize;
        sceSifGetOtherData(&rdata, (void *)addr, buf, n, 0);
        ret = write(fd, buf, n);
        if (ret != n) {
            if (ret > 0)
                total += ret;
            goto send;
        }
        total += ret;
        size -= ret;
        addr += ret;
    }
send:
    FIO_REPLY_HEAD(reply, req, FIO_WRITE);
    reply.result = ret;
    if (ret >= 0)
        reply.result = total;
    FIO_CLEAR_PAD(reply);
    id = sceSifSendCmd(FIO_CMD_REPLY, &cmd, sizeof(cmd), &reply, fio_ee_reply_addr, sizeof(reply));
    while (sceSifDmaStat(id) >= 0)
        ;
    rwbuf_free(buf);
}

static void fio_ioctl_thread(fio_ioctl_req_t *req)
{
    fio_buf_reply_t reply;
    SifCmdHeader_t cmd;
    int id;

    FIO_REPLY_HEAD(reply, req, FIO_IOCTL);
    reply.ee_buf = req->ee_buf;
    reply.buflen = req->buflen;
    if (req->arglen == 0)
        reply.result = ioctl(req->fd, req->cmd, 0);
    else
        reply.result = ioctl(req->fd, req->cmd, req->arg);
    id = sceSifSendCmd(FIO_CMD_REPLY, &cmd, sizeof(cmd), &reply, fio_ee_reply_addr, sizeof(reply));
    while (sceSifDmaStat(id) >= 0)
        ;
    fio_req_free(req);
    ExitThread();
}

static void fio_ioctl2_thread(fio_ioctl_req_t *req)
{
    fio_buf_reply_t reply;
    SifCmdHeader_t cmd;
    int id;

    FIO_REPLY_HEAD(reply, req, FIO_IOCTL2);
    reply.ee_buf = req->ee_buf;
    reply.buflen = req->buflen;
    if (req->arglen == 0)
        reply.result = ioctl2(req->fd, req->cmd, 0, 0, reply.buf, reply.buflen);
    else
        reply.result = ioctl2(req->fd, req->cmd, req->arg, req->arglen, reply.buf, reply.buflen);
    id = sceSifSendCmd(FIO_CMD_REPLY, &cmd, sizeof(cmd), &reply, fio_ee_reply_addr, sizeof(reply));
    while (sceSifDmaStat(id) >= 0)
        ;
    fio_req_free(req);
    ExitThread();
}

static void fio_remove_thread(fio_name_req_t *req)
{
    fio_reply_t reply;
    SifCmdHeader_t cmd;
    int id;

    FIO_REPLY_HEAD(reply, req, FIO_REMOVE);
    reply.result = remove(req->name);
    FIO_CLEAR_PAD(reply);
    id = sceSifSendCmd(FIO_CMD_REPLY, &cmd, sizeof(cmd), &reply, fio_ee_reply_addr, sizeof(reply));
    while (sceSifDmaStat(id) >= 0)
        ;
    fio_req_free(req);
    ExitThread();
}

static void fio_mkdir_thread(fio_mkdir_req_t *req)
{
    fio_reply_t reply;
    SifCmdHeader_t cmd;
    int id;

    FIO_REPLY_HEAD(reply, req, FIO_MKDIR);
    reply.result = mkdir(req->name, req->mode);
    FIO_CLEAR_PAD(reply);
    id = sceSifSendCmd(FIO_CMD_REPLY, &cmd, sizeof(cmd), &reply, fio_ee_reply_addr, sizeof(reply));
    while (sceSifDmaStat(id) >= 0)
        ;
    fio_req_free(req);
    ExitThread();
}

static void fio_rmdir_thread(fio_name_req_t *req)
{
    fio_reply_t reply;
    SifCmdHeader_t cmd;
    int id;

    FIO_REPLY_HEAD(reply, req, FIO_RMDIR);
    reply.result = rmdir(req->name);
    FIO_CLEAR_PAD(reply);
    id = sceSifSendCmd(FIO_CMD_REPLY, &cmd, sizeof(cmd), &reply, fio_ee_reply_addr, sizeof(reply));
    while (sceSifDmaStat(id) >= 0)
        ;
    fio_req_free(req);
    ExitThread();
}

static void fio_format_thread(fio_format_req_t *req)
{
    fio_reply_t reply;
    SifCmdHeader_t cmd;
    int id;

    FIO_REPLY_HEAD(reply, req, FIO_FORMAT);
    reply.result = format(req->dev, req->blockdev, req->arg, req->arglen);
    FIO_CLEAR_PAD(reply);
    id = sceSifSendCmd(FIO_CMD_REPLY, &cmd, sizeof(cmd), &reply, fio_ee_reply_addr, sizeof(reply));
    while (sceSifDmaStat(id) >= 0)
        ;
    fio_req_free(req);
    ExitThread();
}

static void fio_adddrv_thread(fio_fd_req_t *req)
{
    fio_reply_t reply;
    SifCmdHeader_t cmd;
    int id;

    FIO_REPLY_HEAD(reply, req, FIO_ADDDRV);
    reply.result = AddDrv((void *)req->fd);
    FIO_CLEAR_PAD(reply);
    id = sceSifSendCmd(FIO_CMD_REPLY, &cmd, sizeof(cmd), &reply, fio_ee_reply_addr, sizeof(reply));
    while (sceSifDmaStat(id) >= 0)
        ;
    fio_req_free(req);
    ExitThread();
}

static void fio_deldrv_thread(fio_name_req_t *req)
{
    fio_reply_t reply;
    SifCmdHeader_t cmd;
    int id;

    FIO_REPLY_HEAD(reply, req, FIO_DELDRV);
    reply.result = DelDrv(req->name);
    FIO_CLEAR_PAD(reply);
    id = sceSifSendCmd(FIO_CMD_REPLY, &cmd, sizeof(cmd), &reply, fio_ee_reply_addr, sizeof(reply));
    while (sceSifDmaStat(id) >= 0)
        ;
    fio_req_free(req);
    ExitThread();
}

static void fio_dopen_thread(fio_name_req_t *req)
{
    fio_reply_t reply;
    SifCmdHeader_t cmd;
    int id;

    FIO_REPLY_HEAD(reply, req, FIO_DOPEN);
    reply.result = dopen(req->name);
    FIO_CLEAR_PAD(reply);
    id = sceSifSendCmd(FIO_CMD_REPLY, &cmd, sizeof(cmd), &reply, fio_ee_reply_addr, sizeof(reply));
    while (sceSifDmaStat(id) >= 0)
        ;
    fio_req_free(req);
    ExitThread();
}

static void fio_dclose_thread(fio_fd_req_t *req)
{
    fio_reply_t reply;
    SifCmdHeader_t cmd;
    int id;

    FIO_REPLY_HEAD(reply, req, FIO_DCLOSE);
    reply.result = dclose(req->fd);
    FIO_CLEAR_PAD(reply);
    id = sceSifSendCmd(FIO_CMD_REPLY, &cmd, sizeof(cmd), &reply, fio_ee_reply_addr, sizeof(reply));
    while (sceSifDmaStat(id) >= 0)
        ;
    fio_req_free(req);
    ExitThread();
}

static void fio_dread_thread(fio_fd_req_t *req)
{
    fio_dirent_reply_t reply;
    SifCmdHeader_t cmd;
    int id;

    FIO_REPLY_HEAD(reply, req, FIO_DREAD);
    reply.result = dread(req->fd, reply.data);
    reply.ee_buf = req->ee_buf;
    id = sceSifSendCmd(FIO_CMD_REPLY, &cmd, sizeof(cmd), &reply, fio_ee_reply_addr, sizeof(reply));
    while (sceSifDmaStat(id) >= 0)
        ;
    fio_req_free(req);
    ExitThread();
}

static void fio_getstat_thread(fio_getstat_req_t *req)
{
    fio_dirent_reply_t reply;
    SifCmdHeader_t cmd;
    int id;

    FIO_REPLY_HEAD(reply, req, FIO_GETSTAT);
    reply.result = getstat(req->name, reply.data);
    reply.ee_buf = req->ee_buf;
    id = sceSifSendCmd(FIO_CMD_REPLY, &cmd, sizeof(cmd), &reply, fio_ee_reply_addr, sizeof(reply));
    while (sceSifDmaStat(id) >= 0)
        ;
    fio_req_free(req);
    ExitThread();
}

static void fio_chstat_thread(fio_chstat_req_t *req)
{
    fio_reply_t reply;
    SifCmdHeader_t cmd;
    int id;

    FIO_REPLY_HEAD(reply, req, FIO_CHSTAT);
    reply.result = chstat(req->name, req->stat, req->mask);
    FIO_CLEAR_PAD(reply);
    id = sceSifSendCmd(FIO_CMD_REPLY, &cmd, sizeof(cmd), &reply, fio_ee_reply_addr, sizeof(reply));
    while (sceSifDmaStat(id) >= 0)
        ;
    fio_req_free(req);
    ExitThread();
}

static void fio_rename_thread(fio_name2_req_t *req)
{
    fio_reply_t reply;
    SifCmdHeader_t cmd;
    int id;

    FIO_REPLY_HEAD(reply, req, FIO_RENAME);
    reply.result = rename(req->name, req->other);
    FIO_CLEAR_PAD(reply);
    id = sceSifSendCmd(FIO_CMD_REPLY, &cmd, sizeof(cmd), &reply, fio_ee_reply_addr, sizeof(reply));
    while (sceSifDmaStat(id) >= 0)
        ;
    fio_req_free(req);
    ExitThread();
}

static void fio_chdir_thread(fio_name_req_t *req)
{
    fio_reply_t reply;
    SifCmdHeader_t cmd;
    int id;

    FIO_REPLY_HEAD(reply, req, FIO_CHDIR);
    reply.result = chdir(req->name);
    FIO_CLEAR_PAD(reply);
    id = sceSifSendCmd(FIO_CMD_REPLY, &cmd, sizeof(cmd), &reply, fio_ee_reply_addr, sizeof(reply));
    while (sceSifDmaStat(id) >= 0)
        ;
    fio_req_free(req);
    ExitThread();
}

static void fio_sync_thread(fio_sync_req_t *req)
{
    fio_reply_t reply;
    SifCmdHeader_t cmd;
    int id;

    FIO_REPLY_HEAD(reply, req, FIO_SYNC);
    reply.result = sync(req->dev, req->flag);
    FIO_CLEAR_PAD(reply);
    id = sceSifSendCmd(FIO_CMD_REPLY, &cmd, sizeof(cmd), &reply, fio_ee_reply_addr, sizeof(reply));
    while (sceSifDmaStat(id) >= 0)
        ;
    fio_req_free(req);
    ExitThread();
}

static void fio_mount_thread(fio_mount_req_t *req)
{
    fio_reply_t reply;
    SifCmdHeader_t cmd;
    int id;

    FIO_REPLY_HEAD(reply, req, FIO_MOUNT);
    reply.result = mount(req->fs, req->dev, req->flag, req->arg, req->arglen);
    FIO_CLEAR_PAD(reply);
    id = sceSifSendCmd(FIO_CMD_REPLY, &cmd, sizeof(cmd), &reply, fio_ee_reply_addr, sizeof(reply));
    while (sceSifDmaStat(id) >= 0)
        ;
    fio_req_free(req);
    ExitThread();
}

static void fio_umount_thread(fio_name_req_t *req)
{
    fio_reply_t reply;
    SifCmdHeader_t cmd;
    int id;

    FIO_REPLY_HEAD(reply, req, FIO_UMOUNT);
    reply.result = umount(req->name);
    FIO_CLEAR_PAD(reply);
    id = sceSifSendCmd(FIO_CMD_REPLY, &cmd, sizeof(cmd), &reply, fio_ee_reply_addr, sizeof(reply));
    while (sceSifDmaStat(id) >= 0)
        ;
    fio_req_free(req);
    ExitThread();
}

static void fio_lseek64(void *arg)
{
    fio_lseek64_req_t *req = arg;
    fio_reply64_t reply;
    SifCmdHeader_t cmd;
    int id;

    FIO_REPLY_HEAD(reply, req, FIO_LSEEK64);
    reply.result = lseek64(req->fd, req->offset, req->whence);
    reply.pad[1] = 0;
    reply.pad[0] = 0;
    id = sceSifSendCmd(FIO_CMD_REPLY, &cmd, sizeof(cmd), &reply, fio_ee_reply_addr, sizeof(reply));
    while (sceSifDmaStat(id) >= 0)
        ;
}

static void fio_devctl_thread(fio_devctl_req_t *req)
{
    fio_buf_reply_t reply;
    SifCmdHeader_t cmd;
    int id;

    FIO_REPLY_HEAD(reply, req, FIO_DEVCTL);
    reply.ee_buf = req->ee_buf;
    reply.buflen = req->buflen;
    if (req->arglen == 0)
        reply.result = devctl(req->name, req->cmd, 0, 0, reply.buf, reply.buflen);
    else
        reply.result = devctl(req->name, req->cmd, req->arg, req->arglen, reply.buf, reply.buflen);
    id = sceSifSendCmd(FIO_CMD_REPLY, &cmd, sizeof(cmd), &reply, fio_ee_reply_addr, sizeof(reply));
    while (sceSifDmaStat(id) >= 0)
        ;
    fio_req_free(req);
    ExitThread();
}

static void fio_symlink_thread(fio_name2_req_t *req)
{
    fio_reply_t reply;
    SifCmdHeader_t cmd;
    int id;

    FIO_REPLY_HEAD(reply, req, FIO_SYMLINK);
    reply.result = symlink(req->name, req->other);
    FIO_CLEAR_PAD(reply);
    id = sceSifSendCmd(FIO_CMD_REPLY, &cmd, sizeof(cmd), &reply, fio_ee_reply_addr, sizeof(reply));
    while (sceSifDmaStat(id) >= 0)
        ;
    fio_req_free(req);
    ExitThread();
}

static void fio_readlink_thread(fio_readlink_req_t *req)
{
    fio_buf_reply_t reply;
    SifCmdHeader_t cmd;
    int id;

    FIO_REPLY_HEAD(reply, req, FIO_READLINK);
    reply.ee_buf = req->ee_buf;
    reply.buflen = req->buflen;
    reply.result = readlink(req->path, reply.buf, reply.buflen);
    id = sceSifSendCmd(FIO_CMD_REPLY, &cmd, sizeof(cmd), &reply, fio_ee_reply_addr, sizeof(reply));
    while (sceSifDmaStat(id) >= 0)
        ;
    fio_req_free(req);
    ExitThread();
}

/* Owns one open descriptor: opens it, then serves the requests queued to its message box until close. */
static void fio_open_thread(void *arg)
{
    fio_msg_t *req = arg;
    void *recv;
    fio_msg_t *msg;
    int mbxid = req->mbxid;
    int fd;

    fd = fio_open(req->data);
    fio_req_free(req);
    if (fd >= 0) {
        for (;;) {
            ReceiveMbx(&recv, mbxid);
            msg = recv;
            if (fio_debug > 0)
                printf("ReceiveMbx mbxid= %08x fno= %d addr %08x\n", mbxid, msg->fno, msg);
            switch (msg->fno) {
            case FIO_READ:
                fio_read(msg->data);
                break;
            case FIO_WRITE:
                fio_write(msg->data);
                break;
            case FIO_LSEEK:
                fio_lseek(msg->data);
                break;
            case FIO_LSEEK64:
                fio_lseek64(msg->data);
                break;
            case FIO_CLOSE:
                fio_close(msg->data);
                fio_req_free(msg);
                goto closed;
            }
            fio_req_free(msg);
        }
    }
closed:
    DeleteMbx(mbxid);
    ExitThread();
}

static void *fio_thread_func(u32 fno)
{
    switch (fno) {
    case FIO_OPEN:
        return fio_open_thread;
    case FIO_IOCTL:
        return fio_ioctl_thread;
    case FIO_REMOVE:
        return fio_remove_thread;
    case FIO_MKDIR:
        return fio_mkdir_thread;
    case FIO_RMDIR:
        return fio_rmdir_thread;
    case FIO_DOPEN:
        return fio_dopen_thread;
    case FIO_DCLOSE:
        return fio_dclose_thread;
    case FIO_DREAD:
        return fio_dread_thread;
    case FIO_GETSTAT:
        return fio_getstat_thread;
    case FIO_CHSTAT:
        return fio_chstat_thread;
    case FIO_FORMAT:
        return fio_format_thread;
    case FIO_ADDDRV:
        return fio_adddrv_thread;
    case FIO_DELDRV:
        return fio_deldrv_thread;
    case FIO_RENAME:
        return fio_rename_thread;
    case FIO_CHDIR:
        return fio_chdir_thread;
    case FIO_SYNC:
        return fio_sync_thread;
    case FIO_MOUNT:
        return fio_mount_thread;
    case FIO_UMOUNT:
        return fio_umount_thread;
    case FIO_DEVCTL:
        return fio_devctl_thread;
    case FIO_SYMLINK:
        return fio_symlink_thread;
    case FIO_READLINK:
        return fio_readlink_thread;
    case FIO_IOCTL2:
        return fio_ioctl2_thread;
    default:
        printf("sce_fileio: unrecognized code %x\n", fno);
        return 0;
    }
}

static void *fio_rpc(u32 fno, void *data, int size)
{
    iop_thread_t th;
    iop_mbx_t mbx;
    iop_thread_info_t info;
    fio_msg_t *req, *msg;
    int i, slot, ee_fd, mbxid, thid;

    fio_result[0] = 1;
    if (fno == 255) {
        fio_ee_reply_addr = *(void **)data;
        fio_result[0] = *(int *)&fileio_id[12];
        return fio_result;
    }
    /* Find a free thread slot, reaping the threads that have finished. */
    for (i = 0, slot = -1; i < FIO_MAX_THREADS; i++) {
        if (fio_thread_ids[i] != -1) {
            ReferThreadStatus(fio_thread_ids[i], &info);
            if (info.status == 16) {
                DeleteThread(fio_thread_ids[i]);
                slot = i;
                fio_thread_ids[i] = -1;
            }
        } else {
            slot = i;
        }
    }
    if (slot == -1) {
        printf("fileio: Thread alloc fail\n");
        fio_result[0] = slot;
        goto done;
    }
    req = fio_req_alloc();
    if (req == 0)
        goto fail;
    switch (fno) {
    case FIO_OPEN:
        memcpy(req->data, data, size);
        mbx.attr = 0;
        mbx.option = 255;
        mbxid = CreateMbx(&mbx);
        req->mbxid = mbxid;
        if (mbxid < 0)
            goto fail_free;
        ee_fd = ((fio_open_req_t *)data)->ee_fd;
        if (fio_debug > 0)
            printf("SCE_OPEN: ee_fds= %d mbxid= %08x\n", ee_fd, mbxid);
        fio_mbx_ids[ee_fd] = req->mbxid;
        req->fno = fno;
        break;
    case FIO_CLOSE:
    case FIO_READ:
    case FIO_WRITE:
    case FIO_LSEEK:
    case FIO_LSEEK64:
        memcpy(req->data, data, size);
        msg = req;
        if (fno == FIO_CLOSE)
            ee_fd = ((fio_close_req_t *)data)->ee_fd;
        else if (fno == FIO_READ)
            ee_fd = ((fio_read_req_t *)data)->ee_fd;
        else if (fno == FIO_WRITE)
            ee_fd = ((fio_write_req_t *)data)->ee_fd;
        else if (fno == FIO_LSEEK)
            ee_fd = ((fio_lseek_req_t *)data)->ee_fd;
        else if (fno == FIO_LSEEK64)
            ee_fd = ((fio_lseek64_req_t *)data)->ee_fd;
        else
            ee_fd = 0;
        msg->mbxid = fio_mbx_ids[ee_fd];
        msg->priority = 0;
        msg->fno = fno;
        fio_thread_ids[slot] = -1;
        if (fio_debug > 0)
            printf("SendMbx ee_fds= %d mbxid= %08x fno= %d addr= %08x\n", ee_fd, msg->mbxid, fno, msg);
        if (SendMbx(msg->mbxid, msg) != 0)
            goto fail_free;
    done:
        return fio_result;
    default:
        memcpy(req, data, size);
        break;
    }
    th.attr = 0x02000000;
    th.thread = fio_thread_func(fno);
    th.priority = 96;
    th.stacksize = 0x1800;
    th.option = 0;
    if (th.thread == 0)
        goto fail_free;
    thid = CreateThread(&th);
    if (thid < 0)
        goto fail_free;
    fio_thread_ids[slot] = thid;
    if (StartThread(thid, req) >= 0)
        goto done;
fail_free:
    fio_req_free(req);
fail:
    fio_result[0] = -1;
    return fio_result;
}

/* Waits for the CD/DVD drive's power-off event and tells the EE about it. */
static void fio_poweroff_thread(void *arg)
{
    SifCmdHeader_t cmd;
    int evid;
    u32 bits;
    int id;

    while (devctl("cdrom0:", 0x4391, 0, 0, &evid, sizeof(evid)) < 0) {
        if (fio_debug > 0)
            printf("FILEIO:PowerOff event flag get fail\n");
        DelayThread(128000);
    }
    for (;;) {
        ClearEventFlag(evid, ~0x10);
        WaitEventFlag(evid, 0x10, 0, &bits);
        id = sceSifSendCmd(FIO_CMD_POWEROFF, &cmd, sizeof(cmd), 0, 0, 0);
        while (sceSifDmaStat(id) >= 0)
            ;
    }
}

int fileio_thread(void *arg)
{
    iop_event_t ev;
    iop_thread_t th;
    iop_thread_info_t info;

    if (!sceSifCheckInit())
        sceSifInit();
    printf("Multi Threaded Fileio module.(99/11/15) \n");
    sceSifInitRpc(0);
    ev.attr = 2;
    ev.bits = 0;
    ev.option = 0;
    rwbuf_evflg = CreateEventFlag(&ev);
    SetEventFlag(rwbuf_evflg, 1);
    ReferThreadStatus(0, &info);
    th.attr = 0x02000000;
    th.thread = fio_poweroff_thread;
    th.stacksize = 0x800;
    th.option = 0;
    th.priority = info.initPriority;
    StartThread(CreateThread(&th), 0);
    sceSifSetRpcQueue(&fio_queue, GetThreadId());
    sceSifRegisterRpc(&fio_server, 0x80000001, fio_rpc, fio_rpc_buf, 0, 0, &fio_queue);
    sceSifRpcLoop(&fio_queue);
    return 0;
}
