#ifndef FFX_TYPES_CHR_H
#define FFX_TYPES_CHR_H

#include "ffx/disc_ptr.h"

/* ======== types from the 0x100000-0x127880 chr/entity accessors (w0) ======== */

/* Accessor-only object layouts, one per source chunk. Only the members touched by
 * the matched accessors are known; everything else is padding.
 * DEBT(NAME): the object is the character/entity struct of src/chr/chr.c (name guessed); member names are offset-derived (b=byte h=half w=word f=float + hex offset). */
typedef struct Chr Chr;

typedef struct ParamTbl ParamTbl;

typedef struct ChrSlot ChrSlot;

typedef struct ChrEnt ChrEnt;

/* Nine links per bone. Remapping adjusts the stored addresses before use.
 * DEBT(NAME): snapshot field names inferred from SG_RewindChannels. */
typedef struct ChrUpdateLink {
    struct ChrUpdateLink *next;
    s8 b04;
    s8 b05;
    u16 h06;
    s8 *value08;
    s8 *previous0C;
    s32 w10;
    s16 h14;
    s16 flags16;
    s16 previous18;
    s16 saved1A;
    s16 h1C;
    s16 h1E;
    u8 pad20[4];
    s8 b24;
    u8 pad25[3];
} ChrUpdateLink;


typedef struct { s64 lo, hi; } V128; /* DEBT(TYPE): 16-byte value copied as two doublewords (vector/quad) */

typedef struct ChrHdr ChrHdr;

typedef struct {
    u8 *copy;
    u8 *source;
    s32 size; /* Bytes including the 0x20-byte header. */
    s32 count;
} ChrClut;

typedef struct { float cur, dst; s32 frames; } FloatTween; /* Linear interpolation advanced by FloatTween_Step. */

typedef struct GsPt {
    union {
        struct {
            s16 x;
            s16 y;
            s32 z;
        } v;
        s64 raw;
    } q;
    union {
        s64 d;
        s32 w[2];
    } id;
} Cmd16, GsPt; /* DEBT(NAME): 16-byte command record, guessed */

typedef struct ChrParam ChrParam;

typedef struct {
    u16 h00;
    s16 h02;
    s16 h04;
    s16 h06;
    s16 h08;
    s16 h0A;
    s16 h0C;
    s16 h0E;
    s16 h10;
    s16 h12;
} ChrBoneInit;

typedef struct {
    u16 h00;
    u16 h02;
    u16 h04;
    s16 h06;
    u32 records; /* u16[] */
} ChrNormEntry;

/* Header of a model file. Its u32 address words are relocated in place, read them with DISC_PTR. */
struct ChrHdr {
    u8 pad00[0x4];
    u16 h04;
    u16 h06;
    u16 h08;
    u16 h0A;
    u8 pad0C[0x4];
    u32 w10;      /* ChrSlotData[h06] */
    u32 p14;      /* ChrNormEntry[h08], positions */
    u32 w18;      /* addresses of the materials */
    u32 boneInit; /* ChrBoneInit[h0A] */
    u8 pad20[4];
    u32 p24;      /* ChrNormEntry[h08], normals */
    u8 pad28[4];
    u16 h2C;
};

typedef struct {
    unsigned long TBP0 : 14;
    unsigned long TBW : 6;
    unsigned long PSM : 6;
    unsigned long TW : 4;
    unsigned long TH : 4;
    unsigned long TCC : 1;
    unsigned long TFX : 2;
    unsigned long CBP : 14;
    unsigned long CPSM : 4;
    unsigned long CSM : 1;
    unsigned long CSA : 5;
    unsigned long CLD : 3;
} ChrTex0Bits;

typedef struct ChrTextureInfo {
    u16 clutIndex;
    u16 imageIndex;
    u16 h4, h6;
    u16 width, height;         /* power-of-two dimensions for texture coordinates */
    u16 imageWidth, imageHeight;
    u8 b10, b11, b12;
    u8 pad13[5];
    union { ChrTex0Bits bits; u32 words[2]; u64 value; } tex0;
} ChrTextureInfo;

struct ChrTextureUpload;

typedef struct ChrTextureImage {
    /* 0x00 */ u16 psm;
    /* 0x02 */ u16 blocks;
    /* 0x04 */ u16 x;
    /* 0x06 */ u16 y;
    /* 0x08 */ u16 w;
    /* 0x0A */ u16 h;
    /* 0x0C */ u32 data;
} ChrTextureImage;

typedef struct ChrPaletteSource {
    s32 count;
    u32 data; /* u8[] */
} ChrPaletteSource;

typedef struct ChrTextureLink {
    u8 imageIndex;
    u8 clutIndex;
    u16 format;
    u16 width, height;
    u16 offsets;
    u8 pad0A[6];
} ChrTextureLink;

typedef struct TexAnimHeader {
    s8 kind;
    u8 channelCount;
    s8 version;
    u8 pad03;
    s32 texturesOffset;
    s32 dataOffset;
} TexAnimHeader;

/* Texture file. Ch_TexDataMapping relocates its u32 address words in place, read them with the macros below. */
typedef struct ChrParamSub {
    u32 mappedBase; /* the address the file is relocated for */
    u16 linkCount;
    u16 pad06;
    u16 paletteCount;
    u16 pad0A;
    u16 imageCount;
    u16 pad0E;
    u16 version;
    u16 pad12;
    u32 links;     /* ChrTextureLink[linkCount] */
    u32 palettes;  /* ChrPaletteSource[paletteCount] */
    u32 images;    /* ChrTextureImage[imageCount] */
    u32 animation; /* TexAnimHeader, from version 0x1126. */
} ChrParamSub;

#define CHR_TEX_LINKS(s) DISC_GET(ChrTextureLink, (s)->links)
#define CHR_TEX_PALETTES(s) DISC_GET(ChrPaletteSource, (s)->palettes)
#define CHR_TEX_IMAGES(s) DISC_GET(ChrTextureImage, (s)->images)

typedef struct ChrBoneRemap {
    u16 h00, count;
    u8 pad04[4];
    u16 indices[1];
} ChrBoneRemap;

typedef struct ChrMotionClip {
    s16 frameCount;
    s16 pad02;
    s16 *samples;
} ChrMotionClip;

typedef struct ChrViewerSlot {
    ChrMotionClip clip;
    char *name;
} ChrViewerSlot;

typedef struct MotionTblOld1 MotionTblOld1;
typedef struct MotionTblOld2 MotionTblOld2;

/* One of 40 model blocks. The archive and legacy motion paths share this layout. */
struct ChrParam {
    s32 w0;
    ChrHdr *hdr;
    u8 pad08[0xC];
    ChrParamSub *sub14;
    u32 w18;
    float f1C;
    float f20;
    float f24;
    float f28;
    float f2C;
    float f30;
    float f34;
    float f38;
    float f3C;
    u8 b40;
    u8 b41;
    u8 b42;
    u8 b43;
    float f44;
    float f48;
    float f4C;
    float f50;
    s32 w54;
    float f58;
    float f5C;
    u8 b60;
    u8 b61;
    u8 b62;
    u8 b63;
    u8 b64;
    u8 b65;
    u8 pad66[2];
    void *work68;
    ParamTbl *tbl6C;
    union {
        s32 flagsWord; /* Word updates preserve the first three bytes of name. */
        struct {
            u8 flags;
            char name[0x20];
            char section[0x20];
        } text;
    } identity;
    char *tag;
    u8 motionName[0x40];
    s8 bF8;
    u8 padF9[3];
    ChrViewerSlot viewer;
    MotionTblOld1 *p108;
    MotionTblOld2 *p10C;
    s16 h110;
    u8 pad112[2];
    u32 *p114; /* addresses of ChrBoneRemap */
    u8 pad118[4];
    void *work11C;
    u8 *effectSource;
    struct Oef2Hdr *residentEffect;
    s32 effectSize;
};

/* Eight-byte alignment allows the EE to copy a vector in two doublewords. */
typedef struct U0Vec { float x, y, z, w; } __attribute__((aligned(8))) U0Vec;

typedef union ChrVector {
    V128 packed;
    U0Vec value;
} ChrVector;

typedef union ChrFlagWord {
    s64 raw;
    struct {
        u32 pad0 : 5;
        u32 b5 : 1;
        u32 pad6 : 1;
        u32 b7 : 1;
        u32 b8 : 1;
        u32 b9 : 1;
        u32 pad10 : 4;
        u32 b14 : 1;
        u32 b15 : 1;
        u32 pad16 : 14;
        u32 b30 : 1;
    } collision;
} ChrFlagWord;

enum {
    CHR_TWEEN_SHADE_R,
    CHR_TWEEN_SHADE_G,
    CHR_TWEEN_SHADE_B,
    CHR_TWEEN_ALPHA,
    CHR_TWEEN_SHADE_SCALE,
    CHR_TWEEN_LINKED_SCALE,
    CHR_TWEEN_EFFECT,
    CHR_TWEEN_COUNT
};

typedef struct ChrBoneS16Vec {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} ChrBoneS16Vec;

typedef struct ChrBoneRaw120 {
    ChrBoneS16Vec rot;
    ChrBoneS16Vec pos;
    ChrBoneS16Vec scl;
} ChrBoneRaw120;

struct ChrSlot {
    const ChrSlot *parent;
    s32 index;
    u8 pad08[8];
    float matrix10[4][4];
    float matrix50[4][4];
    u8 u90[0x30];
    float pos[4];
    void *wD0, *wD4; /* replacement matrices */
    u8 padD8[0x10];
    float fE8;
    u8 padEC[4];
    float rotation[3], fFC;
    float translation[3], f10C;
    float scale[3], f11C;
    ChrBoneRaw120 raw120;
    u8 pad138[8];
};

/* A motion group file holds ChrVmRes objects with their ChrVmHdr and ChrVmRec arrays.
 * The u32 address words are relocated in place, read them with DISC_PTR. */

/* Animation command stream and the interpreter state at Chr +0x718. */
typedef struct ChrVmRec { /* 16 bytes */
    u8 pad00[8];
    u32 tab; /* s16[] */
    u32 arg;
} ChrVmRec;

typedef struct ChrVmHdr {
    u16 h0;
    u8 pad02[6];
    u32 ofs;  /* s16[] */
    u32 base; /* s8[] */
} ChrVmHdr;

typedef struct ChrVmRes {
    s32 w0;
    u16 h4;
    u16 h6;
    s16 h8;
    s16 hA;
    u32 entries; /* ChrVmHdr[h8] */
    u32 recs;    /* ChrVmRec[hA] */
} ChrVmRes;

typedef struct ChrVm {
    ChrVmHdr *hdr;
    ChrVmRes *res;
    s8 *pc;
    s32 frameStart;
    s32 frameEnd;
    s32 frameLength;
    s16 h18;
    s16 h1A;
    s16 h1C;
    s16 h1E;
    s32 sequence;
    s32 w24;
    u8 b28;
    u8 pad29;
    s8 b2A;
    s8 b2B;
    s8 b2C;
    u8 pad2D;
    s16 h2E;
    s16 h30;
    s8 b32;
    u8 pad33;
} ChrVm;

/* Event records are followed by extraWords 32-bit payload words. */
typedef struct ChrMotionEvent {
    s8 kind;
    s8 extraWords;
    s16 startFrame, endFrame;
    s16 value;
} ChrMotionEvent;

typedef void (*ChrMotionCallback)(s32 context, s32 value);

struct Chr {
    u16 h00;
    s8 active;
    u8 pad03[0x1];
    char *w04; /* model name */
    Chr *drawNext;
    u8 pad0C[0x4];
    ChrVector position;
    ChrVector previousPosition;
    ChrVector lastDrawPosition;
    float mapPosition[4];
    float displacement[4];
    float f60;
    float f64;
    float f68;
    u8 pad6C[0x4];
    float f70;
    float f74;
    float f78;
    u8 pad7C[0x4];
    float normal[4];
    float triangle[3][4];
    float fC0;
    float fC4;
    float fC8;
    u8 padCC[0x44];
    float *orgMatrix; /* Optional 16-float transform supplied by the caller. */
    float f114;
    u8 pad118[8];
    float matrix120[4][4];
    float f160;
    float f164;
    float f168;
    float f16C;
    float f170;
    float f174;
    float f178;
    float f17C;
    float f180;
    float cameraDistance;
    float f188;
    s8 b18C;
    s8 b18D;
    s8 gravityMode;
    s8 b18F;
    s8 b190;
    s8 fieldMode;              /* Ch_SetFieldMode */
    s8 b192;
    s8 b193;
    s8 b194;
    u8 pad195[0x3];
    s32 w198;
    s32 w19C;
    ChrFlagWord flags;
    Chr *p1A8;
    s32 w1AC;
    float v1B0[4];
    float f1C0;
    s32 w1C4;
    ChrEnt * ents;
    ChrHdr * hdr;
    ChrParam * param;
    u8 pad1D4[0xC];
    ChrSlot rootBone;
    ChrSlot * slots;
    void *p324;
    FloatTween tweens[CHR_TWEEN_COUNT];
    u8 pad37C[4];
    float lightColors[4][4];
    float lightDirections[4][4];
    u8 pad400[4];
    s32 w404;
    u8 pad408[0x8];
    u8 b410;
    s8 neckMode;
    u8 pad412[0xA];
    float f41C;
    u8 pad420[0x4];
    float f424;
    float f428;
    float f42C;
    u8 pad430[0xA0];
    union {
        struct {
            float f4D0;
            float f4D4;
        } f;
        Chr *target;
        Cmd16 cmd;
    } neck;
    s8 b4E0;
    u8 pad4E1[0xF];
    float f4F0;
    float collisionRadius;
    float f4F8;
    float f4FC;
    float f500;
    float f504;
    float f508;
    float f50C;
    float f510;
    u8 pad514[8];
    float optHeight;
    float f520;
    float f524;
    float f528;
    float collisionTop;
    ChrVector optPositions[22];
    ChrVector previous6A0;
    ChrVector v6A0;
    ChrVector v6B0;
    ChrVector v6C0;
    ChrVector v6D0;
    s32 w6E0;
    s32 w6E4;
    u8 *work6E8; /* link records followed by CLUT uploads and image uploads */
    ChrTextureInfo *textureLinks;
    struct ChrTextureUpload *clutUploads;
    s16 clutCount;
    s16 clutBlocks;
    struct ChrTextureUpload *imageUploads;
    s16 imageCount;
    s16 imageBlocks;
    s32 textureLinkCount;
    u8 pad704[0x4];
    TexAnimHeader *textureAnim;
    s32 textureAnimSlot;
    ChrClut *cluts;
    s8 clutEnabled;
    u8 pad715[3];
    ChrVm vm;
    s32 w74C;
    s32 w750;
    ChrUpdateLink *p754;
    ChrUpdateLink *p758;
    s16 h75C;
    s16 h75E, h760, h762;
    ChrBoneRemap *boneRemap;
    s32 w768[20];
    u8 pad7B8[0x7E8 - 0x7B8];
    s32 w7E8;
    s32 w7EC;
    s32 w7F0;
    sptr w7F4; /* address of the current motion group */
    s8 b7F8;
    s8 b7F9, b7FA;
    u8 pad7FB;
    s16 eventCount, previousEventFrame;
    ChrMotionEvent *events;
    ChrMotionCallback eventCallback;
    s32 eventContext;
    ChrMotionClip *motionClip;
    float f810;
    float f814;
    float f818;
    s16 h81C;
    s16 h81E;
    float f820;
    float f824;
    union {
        u64 flags2;
        struct {
            float f828;
            u8 pad82C[0x2];
            s16 h82E;
        } s;
    } u828;
    s32 surface; /* cached triangle flags, read as u32 to extract RGB555 */
    u8 pad834[0xC];
};

typedef struct { s8 b0; s8 kind; s16 off; } RegEntry; /* DEBT(NAME): guessed 4-byte table record, only .off known */

typedef struct EffectVtx {
    u16 v, n; /* position and normal indices */
    u16 u, t;
} EffectVtx;

typedef struct ChrStripBlock {
    u8 quadwords;
    u8 vertexOffset;
    u8 stripCount;
    u8 vertexCount;
    u8 lengths[0];
} ChrStripBlock;

typedef struct ChrModelPart {
    u8 flags;
    u8 material;
    u8 texture;
    u8 b3;
    u16 count; /* strip blocks or individual vertices */
    u16 h6;
    u32 data; /* address of the strip blocks or vertices */
} ChrModelPart;

typedef struct ChrSlotData {
    u16 boneIndex;
    u16 h2;
    u16 vertexCount;
    u16 partCount;
    u8 pad08[8];
    u32 parts; /* ChrModelPart[partCount] */
    u8 pad14[2];
    u16 h16;
    u16 h18;
} ChrSlotData;

struct ChrEnt { /* size 0x30 */
    ChrSlotData *data;
    Vec4 *normals;
    Vec4 *positions;
    void *work0C;
    u8 pad10[4];
    float f14;
    s8 b18;
    u8 pad19[0x17];
};

typedef struct { s32 w0, w4, w8; } Triple; /* DEBT(NAME) */

typedef struct { u16 key; s16 val; float offset[3]; } ParamEntry;

/* Archive entries start at +0x10. address is relocated in place, what it points to depends on the slot. */
typedef struct ParamTblEntry {
    u32 address;
    u32 count;
} ParamTblEntry;

struct ParamTbl {
    u32 base;
    u32 count;
    u8 pad08[8];
    ParamTblEntry entries[0];
};

typedef struct { s8 flag; u8 pad1[7]; s32 ra; s32 arg; } Rec16; /* DEBT(NAME): Ch function-history entry: 7-char tag (flag = first char), caller ra, D_00307F2C */

typedef struct Handle { /* size 0x10 */
    s32 w0;
    s8 b4;
    u8 b5;
    s8 b6;
    s8 b7;
    union {
        s32 w;
        struct {
            unsigned char st : 3;
            unsigned char rest : 5;
        } b;
    } u8;
    void *payload;
} Handle; /* DEBT(NAME): resource handle record, guessed from func_001111xx users */

typedef struct SgPointLight {
    float x, y, z, positionW;
    float color[3], colorW;
    float radius;
    float attenuation;
    s8 enabled;
    s8 light;
    u8 pad2A[6];
} SgPointLight; /* size 0x30 */

#endif /* FFX_TYPES_CHR_H */
