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
    float center[4];     /* for the frustum test */
    float v10[4];
    float radius[4];
    u16 flags;
    u16 h32;
    u16 dobj;       /* index of the object; unsigned: all eight loads of it are lhu (yiRender_draw, yiPacketNodeSave) */
    u16 pass;            /* second argument of yiRender_draw */
    float f38;
    float depth;    /* set and sorted by yiRender_draw */
    u32 drawWeight; /* yiRender_draw adds it up in drawnWeight of the work area */
    void *packet;
    u32 qwc;        /* length of the packet in quadwords */
    struct YiPacketNode *next;
    struct YiPacketNode *prev;
    struct YiPacketNode *link;      /* next node to draw */
    struct YiPacketNode *prevDrawn; /* the node before it in the same draw list or depth bucket */
    u8 pad_5C[4];
} YiPacketNode;

/* Map object ("DObj", see yiSetMatrixDObj); YiRenderWork.dobjCount of them are in use. */
typedef struct YiDObj {
    u32 vifCode[4]; /* sent to VIF1 with the matrix: three NOPs and an UNPACK of it (yiObjInit) */
    Blk64 matrix[1]; /* 64-byte block copied as a whole by yiGetMatrixDObj & co. (a Blk64, see ffx/v1.h) */
    float rotation[4];
    float translation[4];
    float v70[4];
    u16 flags;
    u16 kind;            /* 1: drawn in the first pass */
    u16 maskBit;         /* bit of drawMask */
    u16 rotationOrder;   /* 0-5, see yiRotMatrixSeq */
    s32 w88;
    u32 animCount;
    u16 anims[4]; /* started by yiAnimAttachDefault */
    float uvOffset[2]; /* set as a pair by animations of type 2 */
    u8 colorAdd[4];
    u8 colorMul[4];
    YiPacketNode *head;
    u32 nodeCount;  /* length of the list */
    float fadeScale;
    u8 pad_B4[12];
} YiDObj;

typedef struct {
    u8 pad0[8];
    u32 type;
} YiAnimHdr;

typedef struct {
    s32 w00;
    u32 halfDuration;    /* in units of two ticks */
    float rot[3];
    float pos[3];
} YiAnimKey;

typedef struct {
    u16 flags;
    u16 interpolation;   /* 0 linear, 1 Hermite, 2 constant */
    u32 duration;
    s32 w08;
    u8 pad0C[4];
    float tangentFrom[4];
    float tangentTo[4];
    float from[4];
    float to[4];
} YiAnimInterpKey;

typedef struct {
    u16 flags;
    u16 loop;
    u16 type;
    u16 targetId;
    u16 animIndex;
    u16 keyIndex;
    uptr chr;            /* type 4: the character and its bone */
    u32 element;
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
    s32 flags;  /* bit 0: the characters stand in water (AtelGetMapWaterFlag) */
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
typedef struct YiImageObjectPart {
    u32 w00;
    u32 imgIdx;         /* 0: none, else index + 1 in YiRenderWork.images */
    u8 pad_08[6];
    u16 pointCount;
    u8 pad_10[0x10];
    float points[16][4]; /* around the object, for yiRender_calcBounds */
} YiImageObjectPart;

typedef struct YiImageObject {
    u8 pad_00[0x14];
    s32 noBounds;       /* 1: left out of the bounds */
    u8 pad_18[8];
    YiImageObjectPart *subs;
    u32 count;
} YiImageObject;

/* What yiPushRenderState keeps of a YiDObj */
typedef struct YiSavedDObj {
    float uvOffset;
    u8 pad_04[0xC];
    float rotation[4];
    float translation[4];
    Blk64 matrix[1];
} YiSavedDObj;

/* The copy that yiPushRenderState makes and yiPopRenderState puts back */
typedef struct YiSavedState {
    s32 renderFlags;
    u8 pad_04[0xC];
    float colorMul[4];
    float colorAdd[4];
    YiRgba fogColor;
    float fogLimit;
    float fogNear;
    float fogFar;
    float fogParams[4];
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
    u32 vu1ParamPacket[16][4];
    u32 gsParamPacket[4][16][4]; /* one for each value of the second argument of yiRender_draw */
    YiMatrixPacket screenPacket;
    YiMatrixPacket cameraPacket;
    YiMatrixPacket cameraRotPacket;
    YiMatrixPacket cameraAltPacket;
    YiMatrixPacket pkt67D40;
    YiMatrixPacket scalePacket;
    YiMatrixPacket lightPacket;
    YiMatrixPacket lightColorPacket;
    YiMatrixPacket anglePacket; /* of angleMatrix */
    s32 renderFlags;
    u32 drawMask; /* mask of the maskBit values of the objects to draw (yiSetDrawMask) */
    u8 pad_67F28[4];
    u32 drawnWeight;
    u32 drawnNodeCount;
    u32 w67F34;
    u32 mode;
    u8 pad_67F3C[4];
    s32 rippleArg;
    s32 paletteMode;
    s32 loadedObjects;  /* index of the map */
    s32 loadedTextures;
    YiMatrix screenMatrix;
    YiMatrix cameraMatrix;    /* times cameraMulMatrix, like the two copies below it */
    YiMatrix cameraRotMatrix; /* without the translation */
    YiMatrix cameraMatrixAlt; /* for the objects with bit 0x40 of flags */
    YiMatrix cameraMulMatrix;
    float angleMatrix[4][4]; /* rotation by angleX and angleY */
    YiMatrix lightMatrix;      /* sceVu0NormalLightMatrix, see yiGetLightInfo */
    YiMatrix lightColorMatrix; /* sceVu0LightColorMatrix */
    float v68150[4];
    float v68160[4];
    float v68170[4];
    u8 pad_68180[0x34];
    u32 w681B4;
    u32 w681B8;
    u32 w681BC;
    float clipCenter[4]; /* sent to VU1, like clipScale and fogSlope */
    float clipScale[4]; /* 1 / largest distance from clipCenter */
    float boundsMin[4]; /* yiRender_calcBounds */
    float boundsMax[4];
    float boundsSize[4];
    float scaleFactor[4]; /* scale vector: yiGetBattleCenter multiplies by all four, c_172DA0 sets three */
    u8 b68220[4];
    u8 pad_68224[0xC];
    float colorMul[4];
    float colorAdd[4];
    float battleCenter[4]; /* divided by scaleFactor */
    s32 vectorCount;
    u8 pad_68264[0xC];
    float vectors[16][4];
    YiRgba fogColor;
    float fogLimit;
    float fogNear;
    float fogFar;
    float fogSlope;
    float fogMax;
    float fogOffset;
    s32 fogPad;
    float screenDepth;
    u8 pad_68394[4];
    float screenCenterX; /* GS coordinates, 2048 is the middle */
    float screenCenterY;
    float cullMargin;    /* shift of the screen center */
    YiRgba c683A4;
    YiRgba backColor[3]; /* only the first one is used by yiSetBackColor */
    u32 objectCount;
    YiImageObject *objects[256];
    u32 dobjCount;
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
    u32 zbufferAddress;
    YiAnimInfo anim;
    u32 texSwapCount;   /* count of grp */
    YiTexSwapGroup grp[64];
    u8 pad_BC90C[0x204];
    u8 *readBuffer;
    u8 *readCursor;
    u8 *readBufferEnd; /* end of the readBuffer buffer */
    u32 readBufferQwc; /* capacity of the readBuffer buffer in 16-byte units */
    u8 *packetBuffer; /* buffer of the packets built in the frame */
    u8 *packetCursor; /* its first free byte */
    u8 *packetBufferEnd; /* its end */
    u32 packetBufferQwc; /* its size in quadwords */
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
    u32 rippleFlags;
    float rippleFadeHeight;
    float ripplePhaseX;
    float ripplePhaseY;
    u32 wC0DF0;
    u32 wC0DF4;
    float ripplePhaseSpeed;
    float rippleFrequency;
    float rippleAmplitude;
    float rippleFadeDz; /* second value of the fade line, only set; "dz" in the debug text of the script command */
    s32 rippleAlpha;
    u8 rippleR;
    u8 rippleG;
    u8 rippleB;
    u8 pad_C0E0F[0x1];
    s32 rippleFrame;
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

/* Head of a map file, and its chunk of type 7: YiRenderWork.vectors. */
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
/* MovieStrWork.flags. MovieStartById takes MOVIE_FLAG_KEEP_LAST and MOVIE_FLAG_KEEP_MODE from its caller. */
#define MOVIE_FLAG_PLAYING        0x4     /* a picture was decoded */
#define MOVIE_FLAG_CLOSE          0x8     /* the play loop shall end */
#define MOVIE_FLAG_PAUSED         0x40
#define MOVIE_FLAG_LOOP           0x80
#define MOVIE_FLAG_HOLD_START     0x100   /* wait before the first picture */
#define MOVIE_FLAG_PREPARED       0x200   /* the first data is loaded */
#define MOVIE_FLAG_LAST_PICTURE   0x1000
#define MOVIE_FLAG_KEEP_LAST      0x2000  /* show the last picture until MOVIE_FLAG_CLOSE */
#define MOVIE_FLAG_PAUSE_REQUEST  0x4000  /* the game stands still, see MovieMainUpdate */
#define MOVIE_FLAG_FINISHED       0x8000
#define MOVIE_FLAG_KEEP_MODE      0x10000 /* 512x416 movies: stay in display mode 0 */

/* State of a read buffer. */
#define MOVIE_BUFFER_EMPTY   0
#define MOVIE_BUFFER_READING 1
#define MOVIE_BUFFER_READY   2

/* A picture of the movie file consists of three parts, each with a 16-byte header: picture, sound, camera. */
typedef struct MovieFrameHeader {
    s32 payloadSize;
    u8 pad04[4];
    u8 predicted;           /* 0: only intra blocks */
    u8 quantIntra;          /* quantiser steps */
    u8 quantPredicted;
    u8 mbWidth, mbHeight;   /* size in macroblocks */
    u8 keepUploadTags;
    u8 alternateScan;
    u8 quantType;           /* bit 0 quantiser scale type, bits 1-2 precision of the intra DC values */
} MovieFrameHeader;

typedef struct MovieSoundHeader {
    u32 codec;              /* 0 no sound, MOVIE_SOUND_*, or the number of bytes */
    s32 codedBytes;         /* of the delta-coded samples */
    s32 payloadSize;
    s32 ac3Bytes;           /* AC3 data at the end */
} MovieSoundHeader;

typedef struct MovieCameraHeader {
    s32 payloadSize;
    u8 pad04[12];
} MovieCameraHeader;

#define MOVIE_SOUND_DELTA   0x40    /* AudioDeltaDecode */
#define MOVIE_SOUND_PACKED  0x50    /* AudioSaDecode: the same, compressed with sa_decode */
#define MOVIE_SOUND_PACKED2 0x51
/* The other codecs are told apart by their size. */
#define MOVIE_ADPCM_BYTES   0x1C30  /* decoder state, then 25 stereo pairs of blocks of 0x90 bytes */
#define MOVIE_AC3_BYTES     ((int)sizeof(MovieAc3Block))
#define MOVIE_AC3_SHORT_BYTES 0x1C00 /* four AC3 frames */
#define MOVIE_PCM_60HZ_BYTES 0x6400
#define MOVIE_PCM_50HZ_BYTES 0x7800

#define MOVIE_GUARD_WORD 0x12345678

/* JP streams fixed-size PCM blocks. Later players reserve room for the
 * larger block size and keep the active size in the stream state. */
#ifdef FFX_TARGET_JP
#define MOVIE_PCM_CAPACITY 0x6400
#define MOVIE_PCM_BYTES(s) MOVIE_PCM_CAPACITY
#else
#define MOVIE_PCM_CAPACITY 0x7800
#define MOVIE_PCM_BYTES(s) ((s)->pcmBytes)
#endif
typedef struct MovieStrWork {
    u8 quantMatrix[2][0x40];     /* intra and non-intra, in the scan order of the IPU */
    u8 taskStack[0x10000];       /* for MovieViewer_PlayLoop */
    u8 quantFile[2][0x40];       /* start of the size file: the two matrices, then the frame sizes up to a 0 */
    s32 frameBytes[0x7730];
    u8 decodedPcm[2 * MOVIE_PCM_CAPACITY]; /* handed to AudioDecodeBlocks by MovieViewer_Audio */
    u8 waitingPcm[2][MOVIE_PCM_CAPACITY]; /* PCM that waits for the stream, see audioDma */
    MovieAc3Block waitingAc3[2]; /* the AC3 data that belongs to it */
    /* These six addresses divide the buffer at pictureMemory, see MovieViewer_AllocBuffers. */
    sptr rowPixels[2];          /* a row of macroblocks in the format of the screen; one is filled while the other is sent */
    sptr referenceFrame;        /* the picture for motion prediction, 0x300 bytes per macroblock */
    sptr packedFrame;           /* the picture as input of the color conversion, 0x180 bytes per macroblock */
    sptr uploadTags;
    sptr guardWord;             /* address of MOVIE_GUARD_WORD, behind the last buffer */
    /* Camera data prepared by set_movie_camera_data. */
    float viewMatrix[16] __attribute__((aligned(16)));
    float screenMatrix[16];
    float lastViewMatrix[16];   /* of the picture before, for mapLock */
    float lastScreenMatrix[16];
    float eye[4];
    float lookAt[4];
    float up[4];
    float screenDepth;          /* distance of the projection plane in pixels */
    s32 mbWidth; /* size of the picture in macroblocks */
    s32 mbHeight;
    s32 width; /* and in pixels */
    s32 height;
    s32 keepUploadTags; /* send the upload tags of the row before again */
    s32 frame;
    s32 lastFrame; /* MovieMainUpdate stops a movie that shows the same picture for 600 updates */
    s32 stalledUpdates;
    s32 drawBuffer; /* 0 or 1, the half of the display memory that is drawn */
    s32 unused50538;
    s32 playBuffer; /* the read buffer that is played next */
    s32 readBuffer; /* the one that is filled next */
    s32 file;
    s32 framesRead; /* pictures that are read or being read */
    s32 bufferFirstFrame[5];
    u8 *buffers[5];
    s32 bufferOffset[5]; /* start of the data in the buffer, as reads start at a sector */
#ifdef FFX_TARGET_JP
    u8 bufferState[5];
#else
    s32 bufferState[5];
#endif
    u8 *data; /* the next part of the picture, in a read buffer */
    s32 unused505A0;
    s8 unused505A4;
    s32 unused505A8;
    s8 unused505AC;
    s32 adpcmState[2][2]; /* two ADPCM decoder state words per channel, taken from the block header */
    u32 flags;
    char dataPath[0x80]; /* the two arguments of MovieStr_InitFileSource */
    char sizePath[0x80];
    s32 unused506C4;
    s32 soundTrack; /* 0 stereo, 1 with AC3; also picks one of two PCM or ADPCM tracks */
    s32 fadeStep; /* 0-4, the volume rises over the first pictures */
    s32 volume;
    s32 sentVolume;
    s32 unused506D8;
    s32 pictureReady;
    s32 offsetY;
    s32 dataSector;
    s32 dataBytes;
    s32 sizeSector;
    s32 sizeBytes;
    u8 *pictureMemory;
    s32 readLimit; /* most bytes per read */
    s32 bufferBytes;
    u8 pad_50700[8];
    s32 totalFrames;
    s32 unused5070C;
    s32 unused50710;
    s32 dolby; /* send AC3 data to the digital output */
    u8 pad_50718[4];
    s32 unused5071C;
    s32 soundBlock; /* number of the current sound block */
    s32 pendingBlock[2]; /* numbers of the blocks in waitingPcm, or -1 */
    s32 lastSentBlock;
    union {
        SqsStreamStatus status;
        s32 words[8];
    } stream;
    s32 blocksBeforeStart;
#ifdef FFX_TARGET_JP
    s8 bufferCount;
#else
    s32 bufferCount;
    s32 pcmBytes;
#endif
    s8 fromDisc;
    s8 fromHdd;
    s8 unused5075E;
    s8 dispMode;
    s8 appliedDispMode;
    s8 output16;
    s8 dither;
    s8 singleBuffer;
    s8 group;
    s8 soundStarted;
    s8 soundOff;
    s8 mono; /* != 0: mix the stereo halves (AudioMixHalves) */
    s8 pendingAc3[2];
    s8 pendingPcm[2];
    s8 cameraUsesFov; /* 0: a fixed screen depth of 1024 */
    s8 hasCamera;
    s8 output32; /* send 32-bit pixels, not 24-bit ones */
    s8 orderErrors; /* sound blocks out of order, too many and too late */
    s8 overflowErrors;
    s8 underrunErrors;
    u8 unused50772;
    s8 mapLock; /* for one movie: 1 waits for a picture number, 2 draws the map with the camera of the movie */
#ifdef FFX_TARGET_JP
    u8 pad_4B761[0x1F];
#else
    u8 pad_50774[0xC];
#endif
    u8 readMemory[1]; /* the read buffers start here */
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
extern s32 g_MovieDebugArg1;
extern s32 g_MovieDebugArg0;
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
