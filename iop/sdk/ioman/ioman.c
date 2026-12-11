#include "ioman.h"

#define MAX_FILES 32
#define MAX_DEVICES 16

typedef struct _dev_node {
    struct _dev_node *next;
    iop_device_t *device;
} dev_node_t;

static iop_file_t *new_file(void);
static iop_file_t *get_file(int fd);
static char *parse_name(const char *name, iop_device_t **device, int *unit);
static void show_devices(void);
static void tty_init(int reboot);
static void stdio_open(void);
static int tty_add(void);
static int do_stat(int op, const char *name, void *stat, unsigned int mask);
static int do_rename(int op, const char *old, const char *new);
static int do_path(int op, const char *name, int arg);

static char invalid_lseek_msg[] = "invalid lseek arg\r\n";
static char unsupported_msg[] = "io request for unsupported operation\r\n";
static char adddrv_error_msg[] = "AddDrv()/DelDrv() recursive/mutithread call error !!";
static int show_devices_flag = 1;

/* Small commons: the linker puts them in .sbss.
 * DEBT(ORDER): ld allocates commons in the order of its symbol hash table, so the layout depends on the
 * names; these give the original order (busy flag, free nodes, errno, device list). */
int adddeldrv_busy;
dev_node_t *free_dev_nodes;
int ioman_errno;
dev_node_t *dev_list;

static iop_file_t file_table[MAX_FILES];
static dev_node_t dev_nodes[MAX_DEVICES];

int _start(void)
{
    int i;

    if (RegisterLibraryEntries(_exp_ioman))
        return 1;
    SetRebootTimeLibraryHandlingMode(_exp_ioman, 2);
    adddeldrv_busy = 0;
    bzero(dev_nodes, sizeof(dev_nodes));
    dev_list = NULL;
    free_dev_nodes = dev_nodes;
    for (i = 0; i < MAX_DEVICES - 1; i++)
        dev_nodes[i].next = &dev_nodes[i + 1];
    bzero(file_table, sizeof(file_table));
    tty_init(0);
    return 0;
}

int iomanShutdown(int arg)
{
    dev_node_t *node;

    if (arg == 0) {
        for (node = dev_list; node != NULL; node = node->next) {
            node->device->ops->deinit(node->device);
            node->device = NULL;
        }
    }
    return 0;
}

static void tty_init(int reboot)
{
    DelDrv("tty");
    if (reboot == 0) {
        tty_add();
        stdio_open();
    }
}

static void stdio_open(void)
{
    close(0);
    close(1);
    if (open("tty00:", 3) == 0)
        open("tty00:", 2);
}

int open(const char *name, int flags, ...)
{
    iop_device_t *device;
    int unit;
    iop_file_t *f;
    char *filename;
    va_list ap;
    int mode;
    int ret;

    va_start(ap, flags);
    mode = va_arg(ap, int);
    va_end(ap);
    f = new_file();
    if (f == NULL) {
        ioman_errno = EMFILE;
        return -EMFILE;
    }
    filename = parse_name(name, &device, &unit);
    if (filename == (char *)-1) {
        ioman_errno = ENODEV;
        f->device = NULL;
        return -ENODEV;
    }
    f->mode = flags;
    f->unit = unit;
    f->device = device;
    ret = device->ops->open(f, filename, flags, mode);
    if (ret < 0) {
        ioman_errno = -ret;
        f->device = NULL;
        return ret;
    }
    return f - file_table;
}

int lseek(int fd, int offset, int whence)
{
    iop_file_t *f;
    int ret;

    f = get_file(fd);
    if (f == NULL) {
        ioman_errno = EBADF;
        return -EBADF;
    }
    switch (whence) {
    case 0:
    case 1:
    case 2:
        ret = f->device->ops->lseek(f, offset, whence);
        if (ret < 0)
            ioman_errno = -ret;
        break;
    default:
        write(1, invalid_lseek_msg, strlen(invalid_lseek_msg));
        ioman_errno = EINVAL;
        return -EINVAL;
    }
    return ret;
}

s64 lseek64(int fd, s64 offset, int whence)
{
    iop_file_t *f;
    s64 ret;

    f = get_file(fd);
    if (f == NULL) {
        ioman_errno = EBADF;
        return -EBADF;
    }
    if ((f->device->type & 0xf0000000) != IOP_DT_FSEXT) {
        ioman_errno = EUNSUP;
        return -EUNSUP;
    }
    switch (whence) {
    case 0:
    case 1:
    case 2:
        ret = f->device->ops->lseek64(f, offset, whence);
        if (ret < 0)
            ioman_errno = -(int)ret;
        break;
    default:
        write(1, invalid_lseek_msg, strlen(invalid_lseek_msg));
        ioman_errno = EINVAL;
        return -EINVAL;
    }
    return ret;
}

int read(int fd, void *ptr, int size)
{
    iop_file_t *f;
    int ret;

    f = get_file(fd);
    if (f == NULL || !(f->mode & 1)) {
        ioman_errno = EBADF;
        return -EBADF;
    }
    ret = f->device->ops->read(f, ptr, size);
    if (ret < 0)
        ioman_errno = -ret;
    return ret;
}

int write(int fd, void *ptr, int size)
{
    iop_file_t *f;
    int ret;

    f = get_file(fd);
    if (f == NULL || !(f->mode & 2)) {
        ioman_errno = EBADF;
        return -EBADF;
    }
    ret = f->device->ops->write(f, ptr, size);
    if (ret < 0)
        ioman_errno = -ret;
    return ret;
}

int close(int fd)
{
    iop_file_t *f;
    int ret;

    f = get_file(fd);
    if (f == NULL) {
        ioman_errno = EBADF;
        return -EBADF;
    }
    if (!(f->mode & FIO_O_DIROPEN))
        ret = f->device->ops->close(f);
    else
        ret = f->device->ops->dclose(f);
    f->mode = 0;
    f->device = NULL;
    if (ret < 0) {
        ioman_errno = -ret;
        return ret;
    }
    return fd;
}

int ioctl(int fd, int cmd, void *arg)
{
    iop_file_t *f;
    int ret;

    f = get_file(fd);
    if (f == NULL) {
        ioman_errno = EBADF;
        return -EBADF;
    }
    ret = f->device->ops->ioctl(f, cmd, arg);
    if (ret < 0)
        ioman_errno = -ret;
    return ret;
}

int ioctl2(int fd, int cmd, void *arg, int arglen, void *buf, int buflen)
{
    iop_file_t *f;
    int ret;

    f = get_file(fd);
    if (f == NULL) {
        ioman_errno = EBADF;
        return -EBADF;
    }
    if ((f->device->type & 0xf0000000) != IOP_DT_FSEXT) {
        ioman_errno = EUNSUP;
        return -EUNSUP;
    }
    ret = f->device->ops->ioctl2(f, cmd, arg, arglen, buf, buflen);
    if (ret < 0)
        ioman_errno = -ret;
    return ret;
}

int dopen(const char *name)
{
    iop_device_t *device;
    int unit;
    iop_file_t *f;
    char *filename;
    int ret;

    f = new_file();
    if (f == NULL) {
        ioman_errno = EMFILE;
        return -EMFILE;
    }
    filename = parse_name(name, &device, &unit);
    if (filename == (char *)-1) {
        ioman_errno = ENODEV;
        f->device = NULL;
        return -ENODEV;
    }
    f->mode = FIO_O_DIROPEN;
    f->unit = unit;
    f->device = device;
    ret = device->ops->dopen(f, filename);
    if (ret < 0) {
        ioman_errno = -ret;
        f->device = NULL;
        return ret;
    }
    return f - file_table;
}

int dread(int fd, void *buf)
{
    iop_file_t *f;
    int ret;

    f = get_file(fd);
    if (f == NULL || !(f->mode & FIO_O_DIROPEN)) {
        ioman_errno = EBADF;
        return -EBADF;
    }
    ret = f->device->ops->dread(f, buf);
    if (ret < 0)
        ioman_errno = -ret;
    return ret;
}

int remove(const char *name)
{
    iop_device_t *device;
    int unit;
    iop_file_t *f;
    char *filename;
    int ret;

    f = new_file();
    if (f == NULL) {
        ioman_errno = EMFILE;
        return -EMFILE;
    }
    filename = parse_name(name, &device, &unit);
    if (filename == (char *)-1) {
        ioman_errno = ENODEV;
        f->device = NULL;
        return -ENODEV;
    }
    f->unit = unit;
    f->device = device;
    ret = device->ops->remove(f, filename);
    f->mode = 0;
    f->device = NULL;
    if (ret < 0) {
        ioman_errno = -ret;
        return ret;
    }
    return 0;
}

int mkdir(const char *name, int mode)
{
    return do_path(4, name, mode);
}

int rmdir(const char *name)
{
    return do_path(5, name, 0);
}

static int do_stat(int op, const char *name, void *stat, unsigned int mask)
{
    iop_device_t *device;
    int unit;
    iop_file_t *f;
    char *filename;
    int ret;

    f = new_file();
    if (f == NULL) {
        ioman_errno = EMFILE;
        return -EMFILE;
    }
    filename = parse_name(name, &device, &unit);
    if (filename == (char *)-1) {
        ioman_errno = ENODEV;
        f->device = NULL;
        return -ENODEV;
    }
    f->unit = unit;
    f->device = device;
    if (op == 1)
        ret = device->ops->chstat(f, filename, stat, mask);
    else if (op == 2)
        ret = device->ops->getstat(f, filename, stat);
    else
        ret = ENODEV;
    f->mode = 0;
    f->device = NULL;
    if (ret < 0) {
        ioman_errno = -ret;
        return ret;
    }
    return 0;
}

int getstat(const char *name, void *stat)
{
    return do_stat(2, name, stat, 0);
}

int chstat(const char *name, void *stat, unsigned int mask)
{
    return do_stat(1, name, stat, mask);
}

int format(const char *dev, const char *blockdev, void *arg, int arglen)
{
    iop_device_t *device;
    int unit;
    iop_file_t *f;
    char *filename;
    int ret;

    f = new_file();
    if (f == NULL) {
        ioman_errno = EMFILE;
        return -EMFILE;
    }
    filename = parse_name(dev, &device, &unit);
    if (filename == (char *)-1) {
        ioman_errno = ENODEV;
        f->device = NULL;
        return -ENODEV;
    }
    f->unit = unit;
    f->device = device;
    ret = device->ops->format(f, filename, blockdev, arg, arglen);
    f->mode = 0;
    f->device = NULL;
    if (ret < 0) {
        ioman_errno = -ret;
        return ret;
    }
    return 0;
}

static int do_rename(int op, const char *old, const char *new)
{
    iop_device_t *device;
    int unit;
    iop_device_t *device2;
    int unit2;
    iop_file_t *f;
    char *filename;
    char *filename2;
    int ret;

    f = new_file();
    if (f == NULL) {
        ioman_errno = EMFILE;
        return -EMFILE;
    }
    filename = parse_name(old, &device, &unit);
    if (filename == (char *)-1) {
        ioman_errno = ENODEV;
        f->device = NULL;
        return -ENODEV;
    }
    if (index(new, ':') != NULL) {
        filename2 = parse_name(new, &device2, &unit2);
        if (filename2 == (char *)-1 || device2 != device || unit != unit2) {
            ioman_errno = EXDEV;
            f->device = NULL;
            return -EXDEV;
        }
    } else {
        filename2 = (char *)new;
    }
    if ((device->type & 0xf0000000) != IOP_DT_FSEXT) {
        ioman_errno = EUNSUP;
        f->device = NULL;
        return -EUNSUP;
    }
    f->unit = unit;
    f->device = device;
    if (op == 7)
        ret = device->ops->rename(f, filename, filename2);
    else if (op == 8)
        ret = device->ops->symlink(f, filename, filename2);
    else
        ret = ENODEV;
    f->mode = 0;
    f->device = NULL;
    if (ret < 0) {
        ioman_errno = -ret;
        return ret;
    }
    return 0;
}

int rename(const char *old, const char *new)
{
    return do_rename(7, old, new);
}

int symlink(const char *old, const char *new)
{
    return do_rename(8, old, new);
}

int chdir(const char *name)
{
    return do_path(0x103, name, 0);
}

static int do_path(int op, const char *name, int arg)
{
    iop_device_t *device;
    int unit;
    iop_file_t *f;
    char *filename;
    int ret;

    f = new_file();
    if (f == NULL) {
        ioman_errno = EMFILE;
        return -EMFILE;
    }
    filename = parse_name(name, &device, &unit);
    if (filename == (char *)-1) {
        ioman_errno = ENODEV;
        f->device = NULL;
        return -ENODEV;
    }
    if ((op & 0x100) && (device->type & 0xf0000000) != IOP_DT_FSEXT) {
        ioman_errno = EUNSUP;
        f->device = NULL;
        return -EUNSUP;
    }
    f->unit = unit;
    f->device = device;
    if (op == 0x103)
        ret = device->ops->chdir(f, filename);
    else if (op == 4)
        ret = device->ops->mkdir(f, filename, arg);
    else if (op == 5)
        ret = device->ops->rmdir(f, filename);
    else if (op == 0x106)
        ret = device->ops->sync(f, filename, arg);
    else
        ret = ENODEV;
    f->mode = 0;
    f->device = NULL;
    if (ret < 0) {
        ioman_errno = -ret;
        return ret;
    }
    return 0;
}

int sync(const char *dev, int flag)
{
    return do_path(0x106, dev, flag);
}

int mount(const char *fsname, const char *devname, int flag, void *arg, int arglen)
{
    iop_device_t *device;
    int unit;
    iop_file_t *f;
    char *filename;
    int ret;

    f = new_file();
    if (f == NULL) {
        ioman_errno = EMFILE;
        return -EMFILE;
    }
    filename = parse_name(fsname, &device, &unit);
    if (filename == (char *)-1) {
        ioman_errno = ENODEV;
        f->device = NULL;
        return -ENODEV;
    }
    if ((device->type & 0xf0000000) != IOP_DT_FSEXT) {
        ioman_errno = EUNSUP;
        f->device = NULL;
        return -EUNSUP;
    }
    f->unit = unit;
    f->device = device;
    ret = device->ops->mount(f, filename, devname, flag, arg, arglen);
    f->mode = 0;
    f->device = NULL;
    if (ret < 0) {
        ioman_errno = -ret;
        return ret;
    }
    return 0;
}

int umount(const char *fsname)
{
    iop_device_t *device;
    int unit;
    iop_file_t *f;
    char *filename;
    int ret;

    f = new_file();
    if (f == NULL) {
        ioman_errno = EMFILE;
        return -EMFILE;
    }
    filename = parse_name(fsname, &device, &unit);
    if (filename == (char *)-1) {
        ioman_errno = ENODEV;
        f->device = NULL;
        return -ENODEV;
    }
    if ((device->type & 0xf0000000) != IOP_DT_FSEXT) {
        ioman_errno = EUNSUP;
        f->device = NULL;
        return -EUNSUP;
    }
    f->unit = unit;
    f->device = device;
    ret = device->ops->umount(f, filename);
    f->mode = 0;
    f->device = NULL;
    if (ret < 0) {
        ioman_errno = -ret;
        return ret;
    }
    return 0;
}

int devctl(const char *name, int cmd, void *arg, int arglen, void *buf, int buflen)
{
    iop_device_t *device;
    int unit;
    iop_file_t *f;
    char *filename;
    int ret;

    f = new_file();
    if (f == NULL) {
        ioman_errno = EMFILE;
        return -EMFILE;
    }
    filename = parse_name(name, &device, &unit);
    if (filename == (char *)-1) {
        ioman_errno = ENODEV;
        f->device = NULL;
        return -ENODEV;
    }
    if ((device->type & 0xf0000000) != IOP_DT_FSEXT) {
        ioman_errno = EUNSUP;
        f->device = NULL;
        return -EUNSUP;
    }
    f->unit = unit;
    f->device = device;
    ret = device->ops->devctl(f, filename, cmd, arg, arglen, buf, buflen);
    f->mode = 0;
    f->device = NULL;
    if (ret < 0)
        ioman_errno = -ret;
    return ret;
}

int readlink(const char *name, char *buf, int buflen)
{
    iop_device_t *device;
    int unit;
    iop_file_t *f;
    char *filename;
    int ret;

    f = new_file();
    if (f == NULL) {
        ioman_errno = EMFILE;
        return -EMFILE;
    }
    filename = parse_name(name, &device, &unit);
    if (filename == (char *)-1) {
        ioman_errno = ENODEV;
        f->device = NULL;
        return -ENODEV;
    }
    if ((device->type & 0xf0000000) != IOP_DT_FSEXT) {
        ioman_errno = EUNSUP;
        f->device = NULL;
        return -EUNSUP;
    }
    f->unit = unit;
    f->device = device;
    ret = device->ops->readlink(f, filename, buf, buflen);
    f->mode = 0;
    f->device = NULL;
    if (ret < 0)
        ioman_errno = -ret;
    return ret;
}

static void ioabort(const char *msg, const char *reason)
{
    Kprintf("ioabort exit:%s %s\n", msg, reason);
}

static iop_file_t *new_file(void)
{
    iop_file_t *f;
    int state;

    CpuSuspendIntr(&state);
    for (f = file_table; f < file_table + MAX_FILES; f++) {
        if (f->device == NULL) {
            f->device = (iop_device_t *)-20;
            CpuResumeIntr(state);
            return f;
        }
    }
    CpuResumeIntr(state);
    ioabort("out of file descriptors", "[too many open]");
    return NULL;
}

static iop_file_t *get_file(int fd)
{
    if ((unsigned int)fd >= MAX_FILES)
        return NULL;
    if (file_table[fd].device == NULL)
        return NULL;
    return &file_table[fd];
}

static iop_device_t *find_device(const char *name, int complain)
{
    dev_node_t *node;
    int state;

    CpuSuspendIntr(&state);
    for (node = dev_list; node != NULL; node = node->next) {
        if (strcmp(name, node->device->name) == 0) {
            CpuResumeIntr(state);
            return node->device;
        }
    }
    if (complain) {
        Kprintf("Unknown device '%s'\n", name);
        show_devices();
    }
    CpuResumeIntr(state);
    return NULL;
}

static char *parse_name(const char *name, iop_device_t **device, int *unit)
{
    char devname[32];
    char *colon;
    char *p;
    int len;

    while (*name == ' ')
        name++;
    colon = index(name, ':');
    if (colon == NULL) {
        Kprintf("Unknown device '%s'\n", name);
        return (char *)-1;
    }
    len = colon - name;
    *unit = 0;
    strncpy(devname, name, len);
    p = devname + len;
    *p = 0;
    if (isdigit(p[-1])) {
        while (isdigit(p[-1]))
            p--;
        *unit = strtol(p, NULL, 10);
    }
    *p = 0;
    *device = find_device(devname, 1);
    if (*device == NULL)
        return (char *)-1;
    return colon + 1;
}

static int unsupported(void)
{
    write(1, unsupported_msg, strlen(unsupported_msg));
    return -1;
}

static int nulldev(void)
{
    return 0;
}

int AddDrv(iop_device_t *device)
{
    dev_node_t *node;
    int state;

    CpuSuspendIntr(&state);
    if (adddeldrv_busy) {
        Kprintf(adddrv_error_msg);
        goto fail;
    }
    if (find_device(device->name, 0) != NULL || free_dev_nodes == NULL) {
    fail:
        CpuResumeIntr(state);
        return -1;
    }
    adddeldrv_busy = 1;
    CpuResumeIntr(state);
    node = free_dev_nodes;
    node->device = device;
    free_dev_nodes = node->next;
    if (device->ops->init(device) >= 0) {
        node->next = dev_list;
        dev_list = node;
        show_devices_flag = 1;
        adddeldrv_busy = 0;
        return 0;
    }
    node->device = NULL;
    node->next = free_dev_nodes;
    free_dev_nodes = node;
    adddeldrv_busy = 0;
    return -1;
}

int DelDrv(const char *name)
{
    dev_node_t *node;
    dev_node_t *prev;
    int state;

    CpuSuspendIntr(&state);
    if (adddeldrv_busy) {
        Kprintf(adddrv_error_msg);
        CpuResumeIntr(state);
        return -1;
    }
    adddeldrv_busy = 1;
    CpuResumeIntr(state);
    prev = (dev_node_t *)&dev_list;
    for (node = dev_list; node != NULL; node = node->next) {
        if (strcmp(name, node->device->name) == 0)
            break;
        prev = node;
    }
    if (node != NULL && node->device->ops->deinit(node->device) >= 0) {
        node->device = NULL;
        prev->next = node->next;
        node->next = free_dev_nodes;
        free_dev_nodes = node;
        adddeldrv_busy = 0;
        return 0;
    }
    adddeldrv_busy = 0;
    return -1;
}

int GetDevType(int fd)
{
    iop_file_t *f;

    f = get_file(fd);
    if (f == NULL) {
        ioman_errno = EBADF;
        return -EBADF;
    }
    return f->device->type;
}

static void show_devices(void)
{
    dev_node_t *node;

    if (show_devices_flag) {
        Kprintf("Known devices are ");
        for (node = dev_list; node != NULL; node = node->next)
            Kprintf(" %s:(%s) ", node->device->name, node->device->desc);
        Kprintf("\n");
    }
    show_devices_flag = 0;
}

static iop_device_ops_t tty_ops = {
    (void *)nulldev, (void *)nulldev, (void *)nulldev, (void *)nulldev, (void *)nulldev, (void *)nulldev,
    (void *)nulldev, (void *)nulldev, (void *)nulldev, (void *)nulldev, (void *)nulldev, (void *)nulldev,
    (void *)nulldev, (void *)nulldev, (void *)nulldev, (void *)nulldev, (void *)nulldev,
};

static iop_device_t tty_device = { "tty", 1, 1, "CONSOLE", &tty_ops };

static int tty_add(void)
{
    return AddDrv(&tty_device);
}
