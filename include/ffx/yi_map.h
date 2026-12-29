#ifndef FFX_Q3_H
#define FFX_Q3_H

#include "common.h"
#include "ffx/vec4.h"
#include "ffx/rcef_obj.h"
#include "ffx/types.h"
#include "ffx/globals.h"
#include "ffx/funcs.h"

/* JP omits the debug traps but keeps the surrounding control flow. */
#ifdef FFX_TARGET_JP
#define YI_BREAK() ((void)0)
#else
#define YI_BREAK() BREAK()
#endif

extern int g_MovieFrameNo;

extern int g_MovieDispMode;

extern sceCdRMode g_MovieCdModeTable; /* read mode of the movie stream */

extern struct MovWork *g_MovieDecodeWork;

extern s8 g_CdDiskOpenCheck;

extern u8 *g_CdReadBuffer;

extern s8 g_CdReadErrDisp;

extern char g_CdMediaNameDvdFile[]; /* "DVD FILE" */

extern u8 g_CdHddAvailable;

extern int g_CdInitStandbyFlag;

extern s8 g_HddErr;

extern s8 g_HddMounted;

extern int g_HddInstallError;

extern void (*g_SaMenuTask)(void);
void menu_task_set(void (*callback)(void));

extern sptr g_SaMenuFtcBuf;

extern int g_SaMenuCurRecordFlag;

extern char g_SaBuildStamp[]; /* build stamp "Nov  8 2001  12:36:33" (__DATE__ "  " __TIME__) */

/* One picture of a texture swap group: the packet that uploads it, and its palette if it has one. */
typedef struct YiTexSwapFrame {
    u32 w00;
    void *p04;
    void *packet;
    u32 qwc;
    void *clut;
    u16 h14;
    u16 csa;
    u16 colors;     /* 0x10 or 0x100 */
    u16 clutIndex;
} YiTexSwapFrame;

typedef struct YiTexSwapGroup {
    u32 flags;      /* bit 0: upload the current frame (yiTexSwapSetFrame) */
    u32 frame;
    u32 animCount;
    u32 anims[4];   /* started by yiAnimAttachDefault */
    u32 frameCount;
    YiTexSwapFrame frames[64];
} YiTexSwapGroup;

/* VIF packet of a map object, in the list of its YiDObj; see yiPacketNodeInit and yiMapFileRead. */
typedef struct YiPacketNode {
    float v00[4];
    float v10[4];
    float v20[4];
    u16 h30;
    u16 h32;
    u16 dobj;       /* index of the object; unsigned: all eight loads of it are lhu (yiRender_draw, yiPacketNodeSave) */
    u16 h36;
    float f38;
    float f3C;      /* depth, set and sorted by yiRender_draw */
    u32 w40;        /* yiRender_draw adds it up in w67F2C of the work area */
    void *packet;
    u32 qwc;        /* length of the packet in quadwords */
    struct YiPacketNode *next;
    struct YiPacketNode *prev;
    struct YiPacketNode *link;      /* next node to draw */
    struct YiPacketNode *prevDrawn; /* the node before it in the same draw list or depth bucket */
    u8 pad_5C[4];
} YiPacketNode;

/* Map object ("DObj", see yiSetMatrixDObj); YiRenderWork.w687B8 of them are in use. */
typedef struct YiDObj {
    u32 vifCode[4]; /* sent to VIF1 with the matrix: three NOPs and an UNPACK of it (yiObjInit) */
    Blk64 m10[1]; /* 64-byte block copied as a whole by yiGetMatrixDObj & co. (a Blk64, see ffx/v1.h) */
    float v50[4];
    float v60[4];
    float v70[4];
    u16 h80;
    u16 h82;
    u16 h84;
    u16 h86;
    s32 w88;
    u32 animCount;
    u16 anims[4]; /* started by yiAnimAttachDefault */
    float f98[2]; /* set as a pair by animations of type 2 */
    u8 rgbaA0[4];
    u8 rgbaA4[4];
    YiPacketNode *head;
    u32 nodeCount;  /* length of the list */
    float fadeScale;
    u8 pad_B4[12];
} YiDObj;

typedef struct {
    u8 pad0[8];
    u32 h8;
} YiAnimHdr;

typedef struct {
    s32 w00;
    u32 w04;
    float rot[3];
    float pos[3];
} YiAnimKey;

typedef struct {
    u16 h00;
    u16 h02;
    u32 w04;
    s32 w08;
    u8 pad0C[4];
    float f10[4];
    float f20[4];
    float f30[4];
    float f40[4];
} YiAnimInterpKey;

typedef struct {
    u16 flags;
    u16 loop;
    u16 type;
    u16 targetId;
    u16 animIndex;
    u16 keyIndex;
    uptr w0C;
    u32 w10;
    u32 keyStart;
    u32 sampleTime;
    u8 pad1C[8];
    YiAnimInterpKey *interpKey;
} YiAnimEnt;

/* Embedded at 0x9F1FC in the renderer. The five resource tables share an animation index. */
typedef struct {
    u32 w00;
    u32 activeCount;
    YiAnimEnt entries[64];
    u32 count;      /* animations loaded by yiMapFileRead */
    YiAnimHdr *headers[64];
    YiAnimKey *keys[64];
    u32 keyCounts[64];
    u32 aD0C[64];
    u32 aE0C[64];
} YiAnimInfo;

/* MAP1 file offsets are relative to the header. Zero denotes an absent section. */
enum { YI_MAP_SECTIONS = 28 };
typedef struct YiMapHeader {
    u8 magic[4];
    s32 w04;
    u8 reserved[8];
    s32 ofs[YI_MAP_SECTIONS];
} YiMapHeader;




typedef struct YiTexturePage { /* 0x28-byte GS memory block of the yiImage resource manager (YiRenderWork.res) */
    s32 used;
    u32 bp;     /* GS buffer pointer of the block */
    u32 tbw;
    u32 psm;
    u32 w;
    u32 h;
    s32 w18;
    struct YiImage *list; /* images placed in this block */
    u64 d20; /* saved and restored by yiTexHeaderSave and yiTexHeaderLoad */
} YiTexturePage;

/* The saved form of a YiTexturePage: first 0x40 bytes of a texture chunk (type 2) in a map file. */
typedef struct YiTexHeaderChunk {
    s32 used;
    u32 bp;
    s32 tbw;
    u32 psm;
    u32 w;
    u32 h;
    u8 pad18[0x20];
    u64 d20;
} YiTexHeaderChunk;

enum { YI_PALETTE_COUNT = 72, YI_PALETTE_COLORS = 256 };

typedef struct YiPaletteRow {
    u8 header[0x60];
    u32 colors[YI_PALETTE_COLORS];
} YiPaletteRow;

typedef struct YiPaletteTransform {
    float hsv[4];               /* mode 4 */
    float mul[3], add[3];       /* mode 8 */
} YiPaletteTransform;

typedef struct YiRgba {
    u8 c[4];
} YiRgba;

/* 4x4 matrix, 8-byte aligned: copied with 64-bit moves */
typedef Matrix4 YiMatrix;

/* One of YiRenderWork.objects, and its parts */
typedef struct YiSub180618 {
    u32 w00;
    u32 imgIdx;         /* 0: none, else index + 1 in YiRenderWork.images */
    u8 pad_08[6];
    u16 h0E;            /* count of v20 */
    u8 pad_10[0x10];
    float v20[16][4];
} YiSub180618;

typedef struct YiObj180618 {
    u8 pad_00[0x14];
    s32 w14;            /* 1: left out of the bounds */
    u8 pad_18[8];
    YiSub180618 *subs;
    u32 count;
} YiObj180618;

/* What yiPushRenderState keeps of a YiDObj */
typedef struct YiSavedDObj {
    float f98;
    u8 pad_04[0xC];
    float v50[4];
    float v60[4];
    Blk64 m10[1];
} YiSavedDObj;

/* The copy that yiPushRenderState makes and yiPopRenderState puts back */
typedef struct YiSavedState {
    s32 renderFlags;
    u8 pad_04[0xC];
    float f68230[4];
    float f68240[4];
    YiRgba fogColor;
    float fogLimit;
    float fogNear;
    float fogFar;
    float f68380[4];
    YiSavedDObj ent[128];
} YiSavedState;

/* A matrix as yiRender_draw sends it to VU1: one quadword of VIF codes in front (yiPkUnpackMatrix) */
typedef struct YiMatrixPacket {
    u32 head[4];
    float m[4][4];
    u8 pad_50[0x10];
} YiMatrixPacket;

/* Shared by yiGetRenderStatus, yiRenderEnable and yiRenderDisable. */
enum YiRenderFlags {
    YI_RENDER_ENABLED          = 0x1,
    YI_RENDER_COLOR_TRANSFORM  = 0x4,
    YI_RENDER_IGNORE_FOG_LIMIT = 0x8,
    YI_RENDER_DOBJ_FIRST_PASS  = 0x10, /* native 8001 toggles the type 1 pass before sorting */
    YI_RENDER_OBJECTS_BUSY     = 0x20,
    YI_RENDER_TEXTURES_BUSY    = 0x40,
    YI_RENDER_READ_PENDING     = 0x80,
    YI_RENDER_UPDATE_PALETTE   = 0x100,
    YI_RENDER_REUSE_PALETTE    = 0x200,
    YI_RENDER_SKIP_LAST_PASS   = 0x400, /* the separate list of packet nodes with flag 0x10 */
    YI_RENDER_LOCK_MATRICES    = 0x800,
    YI_RENDER_BATTLE_MAP       = 0x1000,
    YI_RENDER_FIELD_MAP        = 0x2000,
    YI_RENDER_PRE_BG           = 0x4000,
    YI_RENDER_DOBJ_COLORS      = 0x40000,
    YI_RENDER_SCREEN_EFFECT    = 0x1000000,
    YI_RENDER_KEEP_ZBUF        = 0x2000000
};

/* The work of the yiRender functions, only one: g_YiRenderWork. Not all members are known. */
typedef struct YiRenderWork {
    u8 pad_00000[0x10];
    YiPaletteRow source[YI_PALETTE_COUNT];
    s32 clutPacketQwc; /* length of the CLUT upload packet including the quadword before source */
    u8 pad_13B14[0xC];
    u32 outputHead[4]; /* sent together with output, like the quadword before source */
    YiPaletteRow output[YI_PALETTE_COUNT];
    u8 textureHead[0x80]; /* sent together with textureData */
    u8 textureData[0x40000]; /* copy of the texture memory from block 0x3C00 on (yiStoreVramToTextureData) */
    u8 pad_676B0[0x10];
    u32 pkt676C0[16][4];
    u32 pkt677C0[4][16][4]; /* one for each value of the second argument of yiRender_draw */
    YiMatrixPacket screenPacket;
    YiMatrixPacket cameraPacket;
    YiMatrixPacket cameraRotPacket;
    YiMatrixPacket cameraAltPacket;
    YiMatrixPacket pkt67D40;
    YiMatrixPacket pkt67DA0;
    YiMatrixPacket lightPacket;
    YiMatrixPacket lightColorPacket;
    YiMatrixPacket pkt67EC0; /* of m68090 */
    s32 renderFlags;
    u32 w67F24; /* bit mask of the h84 of the objects to draw (yiSetDrawMask) */
    u8 pad_67F28[4];
    u32 w67F2C;
    u32 w67F30;
    u32 w67F34;
    u32 mode;
    u8 pad_67F3C[4];
    s32 w67F40;
    s32 paletteMode;
    s32 w67F48;
    s32 w67F4C;
    YiMatrix screenMatrix;
    YiMatrix cameraMatrix;    /* times cameraMulMatrix, like the two copies below it */
    YiMatrix cameraRotMatrix; /* without the translation */
    YiMatrix cameraMatrixAlt; /* for the objects with bit 0x40 of h80 */
    YiMatrix cameraMulMatrix;
    float m68090[4][4]; /* rotation by angleX and angleY */
    YiMatrix lightMatrix;      /* sceVu0NormalLightMatrix, see yiGetLightInfo */
    YiMatrix lightColorMatrix; /* sceVu0LightColorMatrix */
    float v68150[4];
    float v68160[4];
    float v68170[4];
    u8 pad_68180[0x34];
    u32 w681B4;
    u32 w681B8;
    u32 w681BC;
    float v681C0[4]; /* sent to VU1, like v681D0 and f68380 */
    float v681D0[4];
    float boundsMin[4]; /* yiRender_calcBounds */
    float boundsMax[4];
    float boundsSize[4];
    float scaleFactor[4]; /* scale vector: yiGetBattleCenter multiplies by all four, c_172DA0 sets three */
    u8 b68220[4];
    u8 pad_68224[0xC];
    float f68230[4];
    float f68240[4];
    float battleCenter[4]; /* divided by scaleFactor */
    s32 w68260; /* count of v68270 */
    u8 pad_68264[0xC];
    float v68270[16][4];
    YiRgba fogColor;
    float fogLimit;
    float fogNear;
    float fogFar;
    float f68380;
    float f68384;
    float f68388;
    s32 w6838C;
    float f68390;
    u8 pad_68394[4];
    float f68398;
    float f6839C;
    float f683A0;
    YiRgba c683A4;
    YiRgba backColor[3]; /* only the first one is used by yiSetBackColor */
    u32 objectCount;
    YiObj180618 *objects[256];
    u32 w687B8;
    u8 pad_687BC[0x4];
    YiDObj ent[128];
    u32 nodeCount;
    u8 pad_6E7C4[0xC];
    YiPacketNode nodes[2048];
    u32 imageCount;
    struct YiImage *images;
    s32 texturePageCount;
    u8 pad_9E7DC[4];
    YiTexturePage res[64]; /* GS memory blocks, count in texturePageCount */
    void *preBgData;
    struct FpPdtTbl *particleData;
    struct FpPdtTbl *ownedParticleData;
    YiMapHeader *mapFile;
    u32 w9F1F0;
    u32 w9F1F4;
    u32 w9F1F8;
    YiAnimInfo anim;
    u32 wA0108;   /* count of grp */
    YiTexSwapGroup grp[64];
    u8 pad_BC90C[0x204];
    u8 *wBCB10;
    u8 *wBCB14;
    u8 *wBCB18; /* end of the wBCB10 buffer */
    u32 wBCB1C; /* capacity of the wBCB10 buffer in 16-byte units */
    u8 *wBCB20; /* buffer of the packets built in the frame */
    u8 *wBCB24; /* its first free byte */
    u8 *wBCB28; /* its end */
    u32 wBCB2C; /* its size in quadwords */
    u_long128 *chain; /* DMA tags of the frame */
    u_long128 *chainEnd;
    u_long128 *chainLimit;
    u32 chainCount;
    u32 chainCapacity;
    float angleX; /* degrees */
    float angleY;
    YiPaletteTransform palette;
    u8 pad_BCB74[0xC];
    YiSavedState saved;
    u8 pad_C03D0[0xA10];
    u32 wC0DE0;
    float fC0DE4;
    float fC0DE8;
    float fC0DEC;
    u32 wC0DF0;
    u32 wC0DF4;
    float fC0DF8;
    float fC0DFC;
    float fC0E00;
    float fC0E04;
    s32 wC0E08;
    u8 bC0E0C;
    u8 bC0E0D;
    u8 bC0E0E;
    u8 pad_C0E0F[0x1];
    s32 wC0E10;
    s32 wC0E14;
    s32 wC0E18;
} YiRenderWork;

/* The packet writer clears this block when it goes back to fill the
 * archive length and chunk count. Its individual fields are unused here. */
typedef struct {
    u32 w00;
    u32 w04;
    u32 w08;
    u16 h0C[4];
    u16 h14[4];
    u32 pad1C;
} YiArcExtra;

/* Head of a map file, and its chunk of type 7: the vectors v68270. */
typedef struct YiArcHeader {
    u32 magic;
    int version;                /* 0x100 or 0x110 */
    u32 size;
    u32 chunkCount;
    u8 pad10[0x10];
    YiArcExtra extra;
} YiArcHeader;

typedef struct YiVectorChunk {
    u8 pad0[4];
    int count;
    u8 pad8[0x38];
    float v[16][4];
} YiVectorChunk;

extern YiRenderWork g_YiRenderWork;

/* prebuilt packets: a DMA tag with the length, then VIF codes */
extern u32 g_YiVifBaseOffsetPacket[];
extern u32 g_YiVifFlushPacket[];
extern u32 g_YiVifFlushEndPacket[];
extern u32 g_YiRenderVu1ProgramPacket[];
extern u32 g_YiEmptyGifTag[4];

extern YiPacketNode *g_YiRenderSortBuckets[0x200]; /* by depth */

/* view frustum, set by yiRender_setfrustum */
extern float g_YiFrustumRatioX;
extern float g_YiFrustumRatioY;
extern float g_YiFrustumCosX;
extern float g_YiFrustumCosY;
extern float g_YiFrustumNegCosX;
extern float g_YiFrustumNegCosY;

void yiCopyRecordFourVec4(YiAnimInterpKey *d, YiAnimInterpKey *s);

extern float g_YiColorScale[4]; /* vector, set and read with sceVu0CopyVector */

extern float g_YiColorShift[4]; /* vector, set and read with sceVu0CopyVector */

extern float g_YiFogCoef[4]; /* vector, read with sceVu0CopyVector */

extern int g_SgVCount;

extern int g_YiClutAllocCount;

extern int g_MsCameraPriorityMask;

extern sptr g_MovieWorkBase;

extern int g_SgFrameCount;

extern float g_RcbgWorldMatrix[16];

void rcefObjClearMode(RcefObj *o);

extern int g_MovieCdCbStatus;

extern int g_MovieCdError;

extern u16 g_SaMenuPadTrg;

extern SgDBuffDc *g_YiGsPrintDbuff;

extern int D_0030E9E4;

extern int g_MsScreenWidth;

extern int g_MsScreenHeight;

extern char g_CdAssertDvdModeOnlyPcFileTblSet[]; /* assert text "PcFileTblSet  DVD MODE ONLY" */

extern char g_CdSrcFileName[]; /* "libmscd.c" */

extern char g_CdAssertDvdModeOnlyPcLoad[]; /* assert text "PCload  DVD MODE ONLY" */

extern u8 g_SaReadBuf[0x4000]; /* stack for the completion callback, see sa_read_callback */

extern int g_MovieDebugUpdateMode;

extern int g_HddInstallBusy;

typedef union ChrMovieBuf {
    struct {
        u8 pixels[0x40000];
        u8 displayTags[0x6060];
        u8 inputTags[0x80];
        u8 pad460E0[8];
        s32 frame;
        u32 flags;
        s32 frameReady;
        TexAnimHeader *file;
        struct SaTaskGroup *task;
        s8 stop;
        u8 pad460FD[3];
    } state;
    u8 bytes[0x46100];
} ChrMovieBuf;

typedef struct TexAnimSlot {
    TexAnimHeader *header;
    void *work; /* Address of ChrMovieBuf, TexAnimWorkOld or TexAnimWorkNew. */
    s32 animation;
    s8 kind, version, speed;
    u8 flags[32];
    u8 pad2F;
} TexAnimSlot;

/* One of the disc files that can be installed on the hard disk, see hdd_head_init. */
typedef struct HddHead {
    u64 lba;    /* first sector on the disc */
    u64 size;   /* in bytes */
    s8 rmode;   /* hdd_rmode_set, hdd_rmode_get */
    u8 pad_11[7];
} HddHead;

extern TexAnimSlot g_TexAnimSlots[64];

extern HddHead g_HddHeads[];

extern s8 g_HddInstallInfo;

extern char g_YiMemorySrcFileName[]; /* "yiMemory.c", source file name handed to the allocator */

extern sceCdRMode g_CdDefaultReadMode; /* read mode of all normal reads */

extern SaTaskGroup *g_CdTaskGroup;

int yiAnimInfo_init(YiAnimInfo *info);

/* memory-mapped EE register (DMA channel registers at 0x1000A000 / 0x1000B400) */

extern s8 g_ChrMovieActive;

extern s8 g_ChrMovieIndex;

extern char g_KernelEmptyText[];

extern int g_RcdtTm2PsmTable[];

extern s16 g_AudioStartCount;

extern u32 *g_CdFileSectorTable;

extern int g_CdSectorBase;

extern s8 g_SaMenuRequest;

extern int g_KernelPostRequestArg;

extern int g_KernelPostRequestKind;

extern s8 g_SaMenuMoveAllowed;

extern u16 g_SaMenuPadRep;

extern s8 g_HddMode;

void yiRender_destroy(YiRenderWork *s);

void yiRender_resettex(YiRenderWork *s);

void yiRender_resetobj(YiRenderWork *s);

extern u8 g_YiImageEmptyName;


/* One half of the AC3 stream buffer: five frames of 0x700 bytes. */
typedef struct MovieAc3Block {
    u8 b[0x2300];
} MovieAc3Block;

/* The work of the movie player in movie_str.c: g_MovieWork, g_MovieStrWork. (MovieWork belongs to the movies played from memory.) */
/* JP streams fixed-size PCM blocks. Later players reserve room for the
 * larger block size and keep the active size in the stream state. */
#ifdef FFX_TARGET_JP
#define MOVIE_PCM_CAPACITY 0x6400
#define MOVIE_PCM_BYTES(s) MOVIE_PCM_CAPACITY
#else
#define MOVIE_PCM_CAPACITY 0x7800
#define MOVIE_PCM_BYTES(s) ((s)->w50758)
#endif
typedef struct MovieStrWork {
    u8 quantMatrix[2][0x40];     /* intra and non-intra, in the scan order of the IPU */
    u8 taskStack[0x10000];       /* for MovieViewer_PlayLoop */
    u8 quantFile[2][0x40];       /* start of the size file: the two matrices, then the frame sizes up to a 0 */
    s32 frameBytes[0x7730];
    u8 buf2DDC0[2 * MOVIE_PCM_CAPACITY]; /* handed to AudioDecodeBlocks by MovieViewer_Audio */
    u8 buf3CDC0[2][MOVIE_PCM_CAPACITY]; /* PCM that waits for the stream, see audioDma */
    MovieAc3Block buf4BDC0[2]; /* the AC3 data that belongs to it */
    sptr w503C0[2]; /* the six addresses divide the buffer at p506F4, see MovieViewer_AllocBuffers */
    sptr w503C8;
    sptr w503CC;
    sptr w503D0;
    sptr w503D4; /* a check word at the end */
    /* Camera data prepared by set_movie_camera_data. */
    float m0[16] __attribute__((aligned(16)));
    float m1[16];
    float m2[16];
    float m3[16];
    float v0[4];
    float v1[4];
    float v2[4];
    float f50510;
    s32 w50514; /* size of the picture in macroblocks */
    s32 w50518;
    s32 w5051C; /* and in pixels */
    s32 w50520;
    s32 w50524;
    s32 w50528;
    s32 w5052C;
    s32 w50530;
    s32 w50534;
    s32 w50538;
    s32 w5053C;
    s32 w50540;
    s32 w50544;
    s32 w50548;
    s32 w5054C[5];
    u8 *p50560[5];
    s32 w50574[5];
#ifdef FFX_TARGET_JP
    u8 w50588[5];
#else
    s32 w50588[5];
#endif
    u8 *p5059C;
    s32 w505A0;
    s8 b505A4;
    s32 w505A8;
    s8 b505AC;
    s32 w505B0[2][2]; /* two ADPCM decoder state words per channel, taken from the block header */
    u32 w505C0;
    char b505C4[0x80]; /* the two arguments of MovieStr_InitFileSource */
    char b50644[0x80];
    s32 w506C4;
    s32 w506C8;
    s32 w506CC;
    s32 w506D0;
    s32 w506D4;
    s32 w506D8;
    s32 w506DC;
    s32 w506E0;
    s32 w506E4;
    s32 w506E8;
    s32 w506EC;
    s32 w506F0;
    u8 *p506F4;
    s32 w506F8;
    s32 w506FC;
    u8 pad_50700[8];
    s32 w50708;
    s32 w5070C;
    s32 w50710;
    s32 w50714;
    u8 pad_50718[4];
    s32 w5071C;
    s32 w50720;
    s32 w50724[2];
    s32 w5072C;
    union {
        SqsStreamStatus status;
        s32 words[8];
    } stream;
    s32 w50750;
#ifdef FFX_TARGET_JP
    s8 w50754;
#else
    s32 w50754;
    s32 w50758;
#endif
    s8 b5075C;
    s8 b5075D;
    s8 b5075E;
    s8 b5075F;
    s8 b50760;
    s8 b50761;
    s8 b50762;
    s8 b50763;
    s8 b50764;
    s8 b50765;
    s8 b50766;
    s8 b50767; /* != 0: mix the stereo halves (AudioMixHalves) */
    s8 b50768[2];
    s8 b5076A[2];
    s8 b5076C;
    s8 b5076D;
    s8 b5076E;
    s8 b5076F;
    s8 b50770;
    s8 b50771;
    u8 b50772;
    s8 b50773;
#ifdef FFX_TARGET_JP
    u8 pad_4B761[0x1F];
#else
    u8 pad_50774[0xC];
#endif
    u8 buf50780[1]; /* the read buffers p50560 start here */
} MovieStrWork;

void set_movie_matrix_sub(MovieStrWork *work);
void set_movie_camera_data(float *data, int width, int height, MovieStrWork *work);

extern int g_MovieReady;

extern MovieStrWork *g_MovieWork;
extern MovieStrWork *g_MovieStrWork; /* the same, set by MovieViewer_Init */

extern char g_MovieSyncWaitMsg[]; /* "SYNC WAIT !!!" */


extern int g_MovieMode;

extern char g_HddNameBuf[];

extern char g_HddModuleFilePathFmt[];

extern s8 g_HddInstallState;

extern int g_MovieDolbyFlag;

extern int g_MovieSavedRenderStatus;

extern char g_RcbgModelSrcFileName[]; /* "rcbgModel.c", source file name handed to the allocator */

extern char g_RcbgGuideSrcFileName[]; /* "rcbgGuide.c", source file name handed to the allocator */

extern char g_RcbgPSimSrcFileName[]; /* "rcbgPSim.c", source file name handed to the allocator */

extern char g_RcbgTrxSrcFileName[]; /* "rcbgTrx.c", source file name handed to the allocator */

extern char g_RcdtChunkSrcFileName[]; /* "rcdtChunk.c", source file name handed to the allocator */

extern char g_RcdtParseSrcFileName[]; /* "rcdtParse.c", source file name handed to the allocator */

extern char g_RcfxParticleSrcName[]; /* "rcfxParticle.c", source file name handed to the allocator */

extern char g_RcfxDampSrcName[]; /* "rcfxDamp.c", source file name handed to the allocator */

extern char g_RcfxWindSrcName[]; /* "rcfxWind.c", source file name handed to the allocator */

extern char g_RcfxGravitySrcName[]; /* "rcfxGravity.c", source file name handed to the allocator */

extern int g_GuideFlags;

void yiScreff_init(YiRenderWork *s);
void yiRender_initfog(YiRenderWork *s);
void yiScreff_draw(YiRenderWork *s);
void yiScreff_entry(YiRenderWork *s, int a);

/* Data used by the newly recovered script/debug helpers. */
extern s32 D_0030D3F4;
extern s32 D_0030D3F8;
extern s32 g_CdReadId;
extern s8 D_0030DDFC;
extern s32 g_CdReadElapsedTicks;
extern s32 g_CdReadLastSize;
extern s32 g_HddMenuTexVramBase;
extern s32 g_CdSavedReadSector;
extern s32 g_CdSavedReadSize;
extern void *g_CdSavedReadBuffer;

/* The help menu, see sa_menu_start. SetFileTables sets the pointers to the parts of the loaded file. */
typedef union SaMenuValue {
    s32 w;
    u16 h;
} SaMenuValue;

typedef struct SaMenuList {
    s32 off;   /* first record, from g_SaMenuData */
    s16 cnt;   /* of the records */
    s16 pad;
} SaMenuList;

extern u8 *g_HelpPictureBuf;
extern s32 g_SaMenuListCount;
extern s32 g_SaMenuCurList;
extern sptr g_SaMenuTexBuf; /* address, for SaMenu_loadSbinTextures */
extern u8 *g_MsgExpandBuf;
extern struct ToSprRect *g_SaMenuShapeRects;
extern s32 g_HelpMemUsed;
extern SaMenuList *g_SaMenuLists;
extern sptr g_SaMenuData; /* address of the loaded map record block (used as an integer base) */
extern SaMenuValue *g_SaMenuValueSlots;
extern s32 *g_SaMenuTexts; /* offsets from g_SaMenuData */
extern s32 (*g_SaMenuValuePairs)[2]; /* {slot, value} to set in g_SaMenuValueSlots */
extern s16 g_SaMenuPad;

sptr chr_texanim_draw_sub_old(int index, sptr value);
sptr chr_texanim_draw_sub_new(int index, sptr value);

#endif
