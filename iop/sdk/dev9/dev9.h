/* DEV9.IRX - Sony SDK "dev9" 1.3 (CXD9566 PCMCIA / CXD9611 expansion bay controller driver) */
#ifndef DEV9_H
#define DEV9_H

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

#define DEV9_REG16(off) (*(volatile u16 *)(0xbf800000 | (off)))
#define IOP_REG32(off) (*(volatile u32 *)(0xbf800000 | (off)))
#define SPD_REG8(off) (*(volatile u8 *)(0xb0000000 | (off)))
#define SPD_REG16(off) (*(volatile u16 *)(0xb0000000 | (off)))
#define AIF_REG16(off) (*(volatile u16 *)(0xb4000000 | (off)))

typedef int (*dev9_intr_cb_t)(int flag);
typedef void (*dev9_card_cb_t)(int removed);

/* dev9.c */
extern int dev9type;
extern dev9_card_cb_t dev9_card_cb;
void dev9SetStat(int stat);
void dev9IntrEnable(int mask);
int dev9SsbusMode(int mode);
int dev9DeviceProbe(void);
int dev9DeviceReset(void);
void dev9Shutdown(void);
int dev9FindManfid(u32 manfid);
void dev9SetCardCallback(dev9_card_cb_t cb);

/* speed.c */
void dev9RegisterIntrCb(int intr, dev9_intr_cb_t cb);
int dev9DmaTransfer(int ctrl, void *buf, int bcr, int dir);
int dev9Init(void);
int speedDeviceInit(void);

/* pcmcia.c */
void pcmciaSetStat(int stat);
void pcmciaIntrEnable(int mask);
int pcmciaSsbusMode(int mode);
int pcmciaDeviceProbe(void);
int pcmciaDeviceReset(void);
void pcmciaOff(void);
int pcmciaFindManfid(u32 manfid);
int pcmciaInit(void);

/* expbay.c */
void expbayIntrEnable(int mask);
int expbayDeviceProbe(void);
int expbayDeviceReset(void);
void expbayOff(void);
int expbayInit(void);

extern char _exp_dev9[];

/* imports */
extern int printf(const char *, ...);                       /* stdio 4 */
extern int RegisterLibraryEntries(void *);                  /* loadcore 6 */
extern int *QueryBootMode(int);                             /* loadcore 12 */
extern int DelayThread(int);                                /* thbase 33 */
extern int CreateSema(void *);                              /* thsemap 4 */
extern int SignalSema(int);                                 /* thsemap 6 */
extern int WaitSema(int);                                   /* thsemap 8 */
extern int AddDrv(void *);                                  /* ioman 20 */
extern int DelDrv(const char *);                            /* ioman 21 */
extern int RegisterIntrHandler(int, int, int (*)(void *), void *); /* intrman 4 */
extern int EnableIntr(int);                                 /* intrman 6 */
extern int CpuDisableIntr(void);                            /* intrman 8 */
extern int CpuEnableIntr(void);                             /* intrman 9 */
extern int CpuSuspendIntr(int *);                           /* intrman 17 */
extern int CpuResumeIntr(int);                              /* intrman 18 */

#endif
