/* IOMAN (IOPRP234.IMG) - Sony SDK "IO/File_Manager" 2.2 */
#ifndef IOMAN_H
#define IOMAN_H

#define NULL ((void *)0)

typedef unsigned char u8;
typedef unsigned int u32;
typedef long long s64;

typedef char *va_list;
#define __va_rounded_size(type) (((sizeof(type) + sizeof(int) - 1) / sizeof(int)) * sizeof(int))
#define va_start(ap, last) ((ap) = (va_list)__builtin_next_arg(last))
#define va_arg(ap, type) \
    ((type *)(void *)((ap) = (char *)((__alignof__(type) > 4 ? ((int)(ap) + 8 - 1) & -8 : ((int)(ap) + 4 - 1) & -4) \
                                      + __va_rounded_size(type))))[-1]
#define va_end(ap)

#define ENODEV 19
#define EXDEV 18
#define EBADF 9
#define EINVAL 22
#define EMFILE 24
#define EUNSUP 48

#define IOP_DT_FSEXT 0x10000000 /* device type: has the extended operations */
#define FIO_O_DIROPEN 8         /* file mode of an open directory */

struct _iop_device;

typedef struct _iop_file {
    int mode;                   /* 0x00 */
    int unit;                   /* 0x04 */
    struct _iop_device *device; /* 0x08 */
    void *privdata;             /* 0x0c */
} iop_file_t;

typedef struct _iop_device_ops {
    int (*init)(struct _iop_device *);                                         /* 0x00 */
    int (*deinit)(struct _iop_device *);                                       /* 0x04 */
    int (*format)(iop_file_t *, const char *, const char *, void *, int);      /* 0x08 */
    int (*open)(iop_file_t *, const char *, int, int);                         /* 0x0c */
    int (*close)(iop_file_t *);                                                /* 0x10 */
    int (*read)(iop_file_t *, void *, int);                                    /* 0x14 */
    int (*write)(iop_file_t *, void *, int);                                   /* 0x18 */
    int (*lseek)(iop_file_t *, int, int);                                      /* 0x1c */
    int (*ioctl)(iop_file_t *, int, void *);                                   /* 0x20 */
    int (*remove)(iop_file_t *, const char *);                                 /* 0x24 */
    int (*mkdir)(iop_file_t *, const char *, int);                             /* 0x28 */
    int (*rmdir)(iop_file_t *, const char *);                                  /* 0x2c */
    int (*dopen)(iop_file_t *, const char *);                                  /* 0x30 */
    int (*dclose)(iop_file_t *);                                               /* 0x34 */
    int (*dread)(iop_file_t *, void *);                                        /* 0x38 */
    int (*getstat)(iop_file_t *, const char *, void *);                        /* 0x3c */
    int (*chstat)(iop_file_t *, const char *, void *, unsigned int);           /* 0x40 */
    /* extended operations, only for IOP_DT_FSEXT devices */
    int (*rename)(iop_file_t *, const char *, const char *);                   /* 0x44 */
    int (*chdir)(iop_file_t *, const char *);                                  /* 0x48 */
    int (*sync)(iop_file_t *, const char *, int);                              /* 0x4c */
    int (*mount)(iop_file_t *, const char *, const char *, int, void *, int);  /* 0x50 */
    int (*umount)(iop_file_t *, const char *);                                 /* 0x54 */
    s64 (*lseek64)(iop_file_t *, s64, int);                                    /* 0x58 */
    int (*devctl)(iop_file_t *, const char *, int, void *, int, void *, int);  /* 0x5c */
    int (*symlink)(iop_file_t *, const char *, const char *);                  /* 0x60 */
    int (*readlink)(iop_file_t *, const char *, char *, int);                  /* 0x64 */
    int (*ioctl2)(iop_file_t *, int, void *, int, void *, int);                /* 0x68 */
} iop_device_ops_t;

typedef struct _iop_device {
    const char *name;      /* 0x00 */
    u32 type;              /* 0x04 */
    u32 version;           /* 0x08 */
    const char *desc;      /* 0x0c */
    iop_device_ops_t *ops; /* 0x10 */
} iop_device_t;

int open(const char *name, int flags, ...);
int close(int fd);
int read(int fd, void *ptr, int size);
int write(int fd, void *ptr, int size);
int lseek(int fd, int offset, int whence);
int ioctl(int fd, int cmd, void *arg);
int remove(const char *name);
int mkdir(const char *name, int mode);
int rmdir(const char *name);
int dopen(const char *name);
int dread(int fd, void *buf);
int getstat(const char *name, void *stat);
int chstat(const char *name, void *stat, unsigned int mask);
int format(const char *dev, const char *blockdev, void *arg, int arglen);
int AddDrv(iop_device_t *device);
int DelDrv(const char *name);
int rename(const char *old, const char *new);
int chdir(const char *name);
int sync(const char *dev, int flag);
int mount(const char *fsname, const char *devname, int flag, void *arg, int arglen);
int umount(const char *fsname);
s64 lseek64(int fd, s64 offset, int whence);
int devctl(const char *name, int cmd, void *arg, int arglen, void *buf, int buflen);
int symlink(const char *old, const char *new);
int readlink(const char *name, char *buf, int buflen);
int ioctl2(int fd, int cmd, void *arg, int arglen, void *buf, int buflen);

extern char _exp_ioman[];

/* imports */
extern int Kprintf(const char *, ...);                 /* sysmem 14 */
extern int RegisterLibraryEntries(void *);             /* loadcore 6 */
extern void SetRebootTimeLibraryHandlingMode(void *, int); /* loadcore 27 */
extern int CpuSuspendIntr(int *);                      /* intrman 17 */
extern int CpuResumeIntr(int);                         /* intrman 18 */
extern char look_ctype_table(char);                    /* sysclib 8 */
extern void bzero(void *, int);                        /* sysclib 17 */
extern int strcmp(const char *, const char *);         /* sysclib 22 */
extern char *index(const char *, int);                 /* sysclib 25 */
extern int strlen(const char *);                       /* sysclib 27 */
extern char *strncpy(char *, const char *, int);       /* sysclib 30 */
extern long strtol(const char *, char **, int);        /* sysclib 36 */

#define isdigit(c) (look_ctype_table(c) & 4)

#endif
