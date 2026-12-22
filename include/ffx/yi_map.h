#ifndef FFX_Q3_H
#define FFX_Q3_H

#include "common.h"
#include "ffx/rcef_obj.h"
#include "ffx/types.h"
#include "ffx/globals.h"
#include "ffx/funcs.h"

extern int g_MovieFrameNo;

extern int g_MovieDispMode;

extern u8 g_MovieCdModeTable[]; /* DEBT(TYPE): element type unknown, only its address is used */

extern struct MovWork *g_MovieDecodeWork;

extern u8 D_0030DE25;

extern u8 *g_CdReadBuffer;

extern s8 g_CdReadErrDisp;

extern char g_CdMediaNameDvdFile[]; /* "DVD FILE" */

extern u8 D_0030DE41;

extern int D_0030DE44;

extern s8 D_0030DE50;

extern s8 g_HddMounted;

extern int g_HddInstallError;

extern void (*g_SaMenuTask)(void);
void menu_task_set(void (*callback)(void));

extern sptr g_SaMenuFtcBuf;

extern int g_SaMenuCurRecordFlag;

extern char g_SaBuildStamp[]; /* build stamp "Nov  8 2001  12:36:33" (__DATE__ "  " __TIME__) */

typedef struct Q3Grp { /* DEBT(NAME): 0x720-byte group, walked by yiAnimAttachDefault */
    u32 w00;
    u32 w04;
    u32 n;
    u32 id[0x1C5];
} Q3Grp;

typedef struct Q3Ent2 { /* DEBT(NAME): 0xC0-byte entries; entry count is read from Sys597F00.w687B8 */
    u64 d00; /* only known to make the entry 8-byte aligned (yiAnimAttachDefault addressing) */
    u8 pad_08[8];
    Blk64 m10[1]; /* 64-byte block copied as a whole by yiGetMatrixDObj & co. (a Blk64, see ffx/v1.h) */
    float v50[4];
    float v60[4];
    u8 pad_70[0x10];
    u16 h80;
    u8 pad_82[2];
    u16 h84;
    u16 h86;
    u8 pad_88[4];
    u32 n8C;      /* count of id90 */
    u16 id90[4];  /* DEBT(PADDING): length unknown */
    float f98;
    u8 pad_9C[4];
    u8 rgbaA0[4];
    u8 rgbaA4[4];
    u8 pad_A8[8];
    float fadeScale;
    u8 pad_B4[12];
} Q3Ent2;

/* MAP1 file offsets are relative to the header. Zero denotes an absent section. */
enum { YI_MAP_SECTIONS = 28 };
typedef struct YiMapHeader {
    u8 magic[4];
    s32 w04;
    u8 reserved[8];
    s32 ofs[YI_MAP_SECTIONS];
} YiMapHeader;




typedef struct Q3Res { /* 0x28-byte GS memory block of the yiImage resource manager (Sys597F00.res) */
    s32 used;
    u32 bp;     /* GS buffer pointer of the block */
    s32 tbw;
    u32 psm;
    u32 w;
    u32 h;
    s32 w18;
    struct YiImage *list; /* images placed in this block */
    u64 d20; /* DEBT(TYPE): unused here, but the entry is 8-byte aligned (address codegen of the res[] accesses) */
} Q3Res;

enum { YI_PALETTE_COUNT = 72, YI_PALETTE_COLORS = 256 };

typedef struct YiPaletteRow {
    u8 header[0x60];
    u32 colors[YI_PALETTE_COLORS];
} YiPaletteRow;

typedef struct YiPaletteTransform {
    float hsv[4];               /* mode 4 */
    float mul[3], add[3];       /* mode 8 */
} YiPaletteTransform;

typedef struct Sys597F00 { /* DEBT(NAME): named after g_YiRenderWork; large object, only these members are known */
    u8 pad_00000[0x10];
    YiPaletteRow source[YI_PALETTE_COUNT];
    u8 pad_13B10[0x20];
    YiPaletteRow output[YI_PALETTE_COUNT];
    u8 pad_27630[0x67F20 - 0x27630];
    s32 w67F20;
    u32 w67F24;
    u8 pad_67F28[0x10];
    u32 mode;
    u8 pad_67F3C[4];
    s32 w67F40;
    s32 paletteMode;
    s32 w67F48;
    s32 w67F4C;
    u8 pad_67F50[0x40];
    struct {
        float m[4][4];
    } __attribute__((aligned(8))) m67F90;
    u8 pad_67FD0[0x30];
    float f68000[3];
    u8 pad_6800C[0x204];
    float f68210[4]; /* scale vector: yiGetBattleCenter multiplies by all four, c_172DA0 sets three */
    u8 pad_68220[0x10];
    float f68230[4];
    float f68240[4];
    u8 pad_68250[0x10];
    s32 w68260; /* count of v68270 */
    u8 pad_68264[0xC];
    float v68270[16][4]; /* DEBT(PADDING): length from the gap up to b68370 */
    u8 b68370;
    u8 b68371;
    u8 b68372;
    u8 b68373;
    float f68374;
    float f68378;
    float f6837C;
    float f68380;
    float f68384;
    float f68388;
    s32 w6838C;
    float f68390;
    u8 pad_68394[4];
    float f68398;
    float f6839C;
    u8 pad_683A0[8];
    u8 b683A8;
    u8 b683A9;
    u8 b683AA;
    u8 b683AB;
    u8 pad_683AC[8];
    u32 objectCount;
    struct YiObj180618 *objects[256];
    s32 w687B8;
    u8 pad_687BC[0x4];
    Q3Ent2 ent[1100];
    u8 pad_9C0C0[0x2710];
    u32 imageCount;
    struct YiImage *images;
    s32 w9E7D8;
    u8 pad_9E7DC[4];
    Q3Res res[64]; /* GS memory blocks, count in w9E7D8 */
    void *preBgData;
    struct FpPdtTbl *particleData;
    struct FpPdtTbl *ownedParticleData;
    YiMapHeader *mapFile;
    u8 pad_9F1F0[0x8];
    u32 w9F1F8;
    u8 pad_9F1FC[0xF0C];
    u32 wA0108;   /* count of grp */
    Q3Grp grp[64]; /* DEBT(PADDING): count guessed */
    u8 pad_BC90C[0x204];
    void *wBCB10;
    s32 wBCB14;
    u8 pad_BCB18[0x4];
    u32 wBCB1C; /* capacity of the wBCB10 buffer in 16-byte units */
    void *wBCB20;
    s32 wBCB24;
    u8 pad_BCB28[0x24];
    YiPaletteTransform palette;
    u8 pad_BCB74[0x426C];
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
} Sys597F00;

extern Sys597F00 g_YiRenderWork;

extern u8 g_YiColorScale[]; /* DEBT(TYPE): element type unknown, only its address is used */

extern u8 g_YiColorShift[]; /* DEBT(TYPE): element type unknown, only its address is used */

extern u8 g_YiFogCoef[]; /* DEBT(TYPE): element type unknown, only its address is used */

extern int g_SgVCount;

extern int g_YiClutAllocCount;

extern int g_MsCameraPriorityMask;

extern sptr g_MovieWorkBase;

extern int D_00307F2C;

extern u8 g_RcbgWorldMatrix[]; /* DEBT(TYPE): element type unknown, only its address is used */

void rcefObjClearMode(RcefObj *o);

extern int g_MovieCdCbStatus;

extern int g_MovieCdError;

extern u16 g_SaMenuPadTrg;

extern SgDBuffDc *g_YiGsPrintDbuff;

extern int D_0030E9E4;

typedef struct Q3Link { /* DEBT(NAME): guessed: node with a link at 0x14 */
    u8 pad_00[0x14];
    struct Q3Link *link14;
} Q3Link;

extern int g_MsScreenWidth;

extern int g_MsScreenHeight;

extern char g_CdAssertDvdModeOnlyPcFileTblSet[]; /* assert text "PcFileTblSet  DVD MODE ONLY" */

extern char g_CdSrcFileName[]; /* "libmscd.c" */

extern char g_CdAssertDvdModeOnlyPcLoad[]; /* assert text "PCload  DVD MODE ONLY" */

extern u8 g_SaReadBuf[]; /* DEBT(TYPE): element type unknown, only its address is used */

extern int D_0030D414;

extern u8 *D_0030DDF0;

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

typedef struct Rec597490 { /* DEBT(NAME): named after D_00597490, 0x18 byte entries */
    u64 q00;
    u64 q08;
    s8 b10;
    u8 pad_11[7];
} Rec597490;

extern TexAnimSlot D_0078D898[64];

extern Rec597490 D_00597490[];

extern s8 g_HddInstallInfo;

typedef struct Q3Tab { /* DEBT(NAME): table of words indexed by a halfword at 6 */
    u8 pad_00[6];
    s16 idx;
    u8 pad_08[4];
    int *tab;
} Q3Tab;

extern char g_YiMemorySrcFileName[]; /* "yiMemory.c", source file name handed to the allocator */

extern u8 g_CdDefaultReadModeSpindle;

extern SaTaskGroup *g_CdTaskGroup;

typedef struct Obj17A110 { /* DEBT(NAME): named after its chunk; only cleared members are known */
    u8 v00[0x10];  /* three 16-byte blocks copied with yiCopyVec4 */
    u8 v10[0x10];
    u8 v20[0x10];
    s16 h30;
    s16 h32;
    s16 h34;
    s16 h36;
    float f38;
    u8 pad_3C[8];
    s32 w44;
    s32 w48;
    s32 w4C;
    s32 w50;
    s32 w54;
    s32 w58;
} Obj17A110;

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
    u8 pad08[8];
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
    s32 wA08;
    YiAnimHdr *headers[64];
    YiAnimKey *keys[64];
    u32 keyCounts[64];
    u32 aD0C[64];
    u32 aE0C[64];
} YiAnimInfo;

void yiAnimInfo_init(YiAnimInfo *info);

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

extern u8 D_005661F4;

void yiRender_destroy(Sys597F00 *s);

void yiRender_resettex(Sys597F00 *s);

void yiRender_resetobj(Sys597F00 *s);

extern u8 g_YiImageEmptyName;

typedef struct Obj190E38 { /* DEBT(NAME): named after its chunk */
    u8 pad_00[0x14];
    s32 w14;
    u8 pad_18[8];
} Obj190E38;


typedef struct S58FE54 { /* DEBT(NAME): named after g_MovieWork; large object, only these words are known */
    u8 pad_00000[0x10100];
    s32 w10100[1];
    u8 pad_10104[0x2DDC0 - 0x10104];
    u8 buf2DDC0[0xF000]; /* handed to AudioDecodeBlocks by MovieViewer_Audio */
    u8 pad_3CDC0[0x503E0 - 0x3CDC0];
    /* Camera data prepared by set_movie_camera_data. */
    float m0[16];
    float m1[16];
    float m2[16];
    float m3[16];
    float v0[4];
    float v1[4];
    float v2[4];
    float f50510;
    u8 pad_50514[8];
    s32 w5051C;
    u8 pad_50520[8];
    s32 w50528;
    s32 w5052C;
    s32 w50530;
    s32 w50534;
    u8 pad_50538[0xC];
    s32 w50544;
    s32 w50548;
    s32 w5054C[1];
    u8 pad_50550[0x4C];
    u8 *p5059C;
    u8 pad_505A0[0x20];
    u32 w505C0;
    u8 pad_505C4[0x104];
    s32 w506C8;
    s32 w506CC;
    s32 w506D0;
    s32 w506D4;
    u8 pad_506D8[4];
    s32 w506DC;
    u8 pad_506E0[4];
    s32 w506E4;
    s32 w506E8;
    u8 pad_506EC[0xC];
    s32 w506F8;
    u8 pad_506FC[0xC];
    s32 w50708;
    u8 pad_5070C[8];
    s32 w50714;
    u8 pad_50718[8];
    s32 w50720;
    s32 w50724;
    s32 w50728;
    s32 w5072C;
    u8 pad_50730[0x20];
    s32 w50750;
    u8 pad_50754[4];
    s32 w50758;
    s8 b5075C;
    s8 b5075D;
    u8 pad_5075E[1];
    s8 b5075F;
    s8 b50760;
    s8 b50761;
    u8 pad_50762[2];
    s8 b50764;
    s8 b50765;
    s8 b50766;
    s8 b50767; /* != 0: mix the stereo halves (AudioMixHalves) */
    s8 b50768;
    s8 b50769;
    s8 b5076A;
    s8 b5076B;
    s8 b5076C;
    s8 b5076D;
    s8 b5076E;
    u8 b5076F;
    u8 pad_50770[2];
    u8 b50772;
    s8 b50773;
} S58FE54;

void set_movie_matrix_sub(S58FE54 *work);
void set_movie_camera_data(float *data, int width, int height, S58FE54 *work);

extern int g_MovieReady;

extern S58FE54 *g_MovieWork;

extern char g_MovieSyncWaitMsg[]; /* "SYNC WAIT !!!" */

typedef struct Obj190E70 { /* DEBT(NAME): named after its chunk; owns a buffer at 0xC */
    u8 pad_00[0xC];
    void *buf;
} Obj190E70;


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

typedef struct Obj199038 { /* DEBT(NAME): named after its chunk; 0x120 bytes */
    s32 w00;
    u8 pad_04[0xF8];
    float fFC;
    u8 pad_100[0x20];
} Obj199038;

extern char g_RcfxWindSrcName[]; /* "rcfxWind.c", source file name handed to the allocator */

extern char g_RcfxGravitySrcName[]; /* "rcfxGravity.c", source file name handed to the allocator */

extern int g_GuideFlags;

void yiScreff_init(Sys597F00 *s);
void yiRender_initfog(Sys597F00 *s);
void yiScreff_draw(Sys597F00 *s);
void yiScreff_entry(Sys597F00 *s, int a);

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

/* DEBT(TYPE): reset globals; pointer views follow the existing m2c context. */
extern sptr g_HelpPictureBuf;
extern s32 g_SaMenuListCount;
extern s32 g_SaMenuCurList;
extern sptr g_SaMenuTexBuf;
extern sptr g_MsgExpandBuf;
extern void *g_SaMenuShapeRects;
extern s32 g_HelpMemUsed;
extern void *g_SaMenuLists;
extern sptr g_SaMenuData; /* address of the loaded map record block (used as an integer base) */
extern sptr g_SaMenuValueSlots;
extern void *g_SaMenuTexts;
extern void *g_SaMenuValuePairs;
extern s16 g_SaMenuPad;

sptr chr_texanim_draw_sub_old(int index, sptr value);
sptr chr_texanim_draw_sub_new(int index, sptr value);

#endif
