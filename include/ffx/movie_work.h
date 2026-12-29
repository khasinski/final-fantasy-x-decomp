#ifndef FFX_V1_H
#define FFX_V1_H

/* JP runs the stream loop directly and switches to the task stack for decoding and UI calls. */
#ifdef FFX_TARGET_JP
#define MOVIE_CALL(work, fn) SaCallOnStack((work)->taskStack, sizeof((work)->taskStack), fn, 0)
#else
#define MOVIE_CALL(work, fn) fn()
#endif

/* yiRenderDefaults_init clears the numbered fields, sets scale to 1 and fills
 * eight color bytes with 0x80. No other code accesses this record. */
/* DEBT(TYPE): record layout inferred from initializer and indexed halfwords. */
typedef struct YiRenderDefaults {
    s32 w00, w04, w08;
    s16 values[4];
    u8 pad14[8];
    s16 h1C;
    u8 pad1E[6];
    s32 w24;
    u8 pad28[4];
    s32 w2C;
    u8 pad30[4];
    s32 w34;
    u8 pad38[4];
    s32 w3C, w40;
    u8 color[8];
    float scale;
} YiRenderDefaults;

struct YiRenderWork;
struct MovieStrWork;

/* The movie code passes a second argument that the function does not have. */
#define SET_DISP_MODE(mode) EE_PROTO(void (*)(int, int), Sg_SetDispMode)(mode EE_ONLY(, 0))


/* ---- sa_task.c (task groups, c_170BC4/c_171C98); ELF strings "sa_task.c", "i!=TASK_GRUPE_MAX" ---- */
extern char g_SaTaskSrcFileName[]; /* "sa_task.c" */

/* ---- misc ---- */
void MovieDebug_PrintStub(s32 x, s32 y, char *str); /* debug text print, stubbed out */

/* c_1402F8 */
float AtelGetPolarMoveSpeedScale(void);
void Math_PolarToVector(float *out, float a, float b, float c);
/* c_173EA0 */
extern char g_YiFieldParticleBinPathFmt[]; /* "host0:/ffx/proj/map/f_particle/m%03d.bin" */
extern char g_YiFieldParticlePdtPathFmt[]; /* "host0:/ffx/proj/map/f_particle/m%03d.pdt" */
extern char g_YiBattleFieldParticleBinPathFmt[]; /* "host0:/ffx/proj/map/f_particle/b%03d.bin" */
extern char g_YiBattleFieldParticlePdtPathFmt[]; /* "host0:/ffx/proj/map/f_particle/b%03d.pdt" */
void yiLoadFieldParticle(char *bin, char *pdt);
void Yn_PreBgChangeStage(int n);
void pppFpFree(void);
void *yiLibReadmalloc(char *path);
int yiLibFilesize(char *path);
void sceVu0AddVector(float *d, float *a, float *b);
void sceVu0TransMatrix(Blk64 *d, Blk64 *a, float *b);
void yiRotMatrixSeq(Blk64 *m, float *v, int id);

/* c_172DA0 */
void yiRenderEnable(int v);
void yiRender_init(struct YiRenderWork *s, int a, int b, int c);
void yiRender_reset(struct YiRenderWork *s);
void Yn_BgInit(void);
void *yiMalloc(int size);
int sa_task_buff_size_get(int n);
SaTaskGroup *sa_task_init(int n);
SaTaskGroup *sa_task_init2(int n, SaTaskGroup *t, int owned);
void *yiMalloc64(int size);
void yiTexReadCallback(CdReadRequest *req);
int yiOmd_BuildInBounds(struct YiRenderWork *s, void *buf, u32 size, void *aux, u32 flags, void *matrix, float *min, float *max, int debug);

/* c_159A88 */
extern s8 g_MovieIdCdTable[];
extern const u8 g_YiAsciiFont8x16[0x660]; /* 8x16 ASCII bitmap font (102 glyphs x 16 bytes, in .text) */
void MovieClearFlags(int bits);
void SndSetStraightStreamVolumeDirect(int volume);
void SndDataSendStraightStream(void *pcm, void *ac3, void *unused, int block);

/* c_15ACC0 */
extern s8 g_MovieCdReadPending;
int MovieCdGetReadStatus(void);
void CdReadSectors(int sector, int sectors, sptr buf, sceCdRMode *mode, struct MovieStrWork *s);
int hdd_MovieDiscWait(int drawing, struct MovieStrWork *s);
int func_206C650(int drawing, struct MovieStrWork *s); /* DEBT(NAME): target outside the main image */
int hdd_DiskChangedCached(struct MovieStrWork *s);
int hdd_StreamRead(int bytes, u8 *dst, int *offset, struct MovieStrWork *s);
void audioDma(s16 *pcm, void *ac3, struct MovieStrWork *s);
int sceCdStatus(void);
int sceCdDiskReady(int a);
void read_err_disp_set(u8 v);
void sa_read_flag_init(void);
int movie_hdd_file_open(int i, u64 sector);
void audioStop(struct MovieStrWork *s);
extern int g_MovieCdReadPos[2];
extern int g_MovieCdSectorRemain;
extern int g_MovieCdReqLsn;
extern int g_MovieCdLastLsn;
extern int g_MovieCdReqSectors;
extern int g_MovieCdLastSectors;
void AudioDecodeBlocks(u8 *src, u8 *dst, u8 *ac3, struct MovieStrWork *s);
/* IPU scratchpad layout initialized by IpuInitBlockPointers. */
typedef struct MovWork {
    u8 *blk[4];
    s32 motionX, motionY;
    u8 pad18[0x28];
    u64 q40, q48;
    u64 sampleLimit[2]; /* eight times 0x7F00, see saPackSample */
    u8 *decodedPtr, *outputPtr, *referencePtr;
    u8 pad6C[4];
    u8 decoded[0x300];
    u8 output[0x180];
    u8 reference[4][0x300];
#ifdef FFX_TARGET_JP
    u8 decoderStack[0x1000];
#else
    u8 decoderStack[0x1800];
#endif
} MovWork;

void MovieStr_SetWork(MovWork *work);
void IpuInitBlockPointers(void);
extern u8 g_MovZigzagScanTable[64];
extern u8 g_MovAlternateScanTable[64];

/* c_157938, c_166358 */
extern char g_MovieAssertBuffOrgNotNull[]; /* "movie_buff_org!=NULL" */
extern char g_MovieSrcFileName[]; /* "moviefunc.ac" */
extern s8 g_MovieCameraMatrixActive;
extern s8 g_MovieMessageActive;
extern char g_HddPartitionNameFmt[]; /* "hdd0:%s,%s" */
extern char g_HddMountInMsg[]; /* "hdd_mount_in" */
extern char g_HddPfsMountPoint[]; /* "pfs0:" */
extern char g_HddMountOutErrMsg[]; /* "hdd_mount_out_err" */
extern char g_HddMountOutOkMsg[]; /* "hdd_mount_out_ok" */
extern char g_HddUnmountInMsg[]; /* "hdd_unmount_in" */
extern char g_HddUnmountOutOkMsg[]; /* "hdd_unmount_out_ok" */
extern char g_HddUnmountOutErrMsg[]; /* "hdd_unmount_out_err" */
extern s8 g_HddPassNameF[8];
int sceMount(char *dev, char *path, int flag, void *arg, int len); /* mount */
void hdd_set_pass_names_x(void);
void hdd_set_pass_names(void);
char *GetSaveProductCode(void);
extern char g_HddReadReqPath[0x40]; /* path of the async read job */
extern u8 *g_HddReadReqBuf;
extern int g_HddReadReqSize;
extern s64 g_HddReadReqOffset;
extern int D_0058FE68;
extern int D_0058FE6C;
extern int g_HddHeadCount;
int hdd_rmode_get(int i);
void TOMovieMessageEnd(void);
extern SaTaskGroup *g_MovieTaskGroup;
extern char g_HddFormatCheckInMsg[];
extern char g_HddFormatCheckOutMsg[];
int sceDevctl(char *dev, int cmd, void *arg, int arglen, void *buf, int buflen); /* devctl */
void TkyiAssert(const char *msg);
long __divdi3(long a, long b); /* as in s6.h: 64-bit divide */
extern s64 g_HddInstallTotal;
extern s64 g_HddInstallDone;
int sceDopen(char *path); /* dopen */
int sceDread(int fd, void *ent); /* dread */
int sceDclose(int fd); /* dclose */
/* Directory entry filled by sceDread: the iox_dirent_t of the IOP (iop/sdk/hdd/hdd.h), a 0x40-byte status block and the name. */
typedef struct DirEnt {
    u32 mode;
    u32 attr;
    u32 size;
    u8 ctime[8], atime[8], mtime[8];
    u32 hisize;
    u32 private_[6];
    char name[0x100];
    u32 unknown;
} DirEnt;

#endif
