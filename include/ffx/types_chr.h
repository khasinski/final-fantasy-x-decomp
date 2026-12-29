#ifndef FFX_TYPES_CHR_H
#define FFX_TYPES_CHR_H

#include "ffx/disc_ptr.h"

/* ======== types from the 0x100000-0x127880 chr/entity accessors (w0) ======== */

/* Accessor-only object layouts, one per source chunk. Only the members touched by
 * the matched accessors are known; everything else is padding.
 * DEBT(NAME): members still named by type and offset (b=byte h=half w=word f=float v=vector) have no proven meaning yet. */
typedef struct Chr Chr;

typedef struct ParamTbl ParamTbl;

typedef struct ChrSlot ChrSlot;

typedef struct ChrEnt ChrEnt;

/* One motion channel, nine per bone: rotation, translation and scale (Ch_MotionSetupFcurve, SG_StepChannels, Ch_AnimCopy2).
 * Angles have 4096 steps for a full turn, a scale of 1 is 0x1000. */
typedef struct ChrFcurve {
    struct ChrFcurve *next; /* list of the animated channels, Chr.activeChannels */
    s8 kind; /* 0: 0, 1: 0x1000, 2: one constant, 3: animated */
    s8 isAngle;
    u16 repeat; /* frames that go on with the same delta */
    s8 *data; /* packed deltas */
    s8 *cursor;
    s32 w10; /* not used */
    s16 delta;
    s16 value;
    s16 previousValue; /* of the frame before */
    s16 savedValue; /* value before SG_RewindChannels */
    s16 target; /* value at the current time */
    s16 current; /* follows target, Ch_MotionCalcHokan */
    u8 pad20[4];
    s8 changed; /* current is not yet copied to the bone */
    u8 pad25[3];
} ChrFcurve;


/* Eight-byte alignment allows the EE to copy a vector in two doublewords. */
typedef struct ChrVector { float x, y, z, w; } __attribute__((aligned(8))) ChrVector;

typedef struct ChrHdr ChrHdr;

typedef struct {
    u8 *copy;
    u8 *source;
    s32 size; /* Bytes including the 0x20-byte header. */
    s32 count;
} ChrClut;

typedef struct { float cur, dst; s32 frames; } FloatTween; /* Linear interpolation advanced by FloatTween_Step. */

/* One GIF A+D entry: GS register data followed by the register address (GsAdPacket with a view of XYZ2/XYZF2 data).
 * The DMA tag and the GIF tag of a packet are written through it too. */
typedef struct GsAdEntry {
    union {
        struct {
            s16 x;
            s16 y;
            s32 z;
        } xyz;
        s64 raw;
    } data;
    union {
        s64 d;
        s32 w[2];
    } reg;
} GsAdEntry;

typedef struct ChrParam ChrParam;

typedef struct {
    u16 parent;
    s16 rotX; /* 1/100 degree */
    s16 rotY;
    s16 rotZ;
    s16 transX;
    s16 transY;
    s16 transZ;
    s16 scaleX; /* 4096 = 1 */
    s16 scaleY;
    s16 scaleZ;
} ChrBoneInit;

typedef struct {
    u16 bone;
    u16 model;
    u16 baseBone;
    s16 weight16; /* 1: 16 bit weights, 0: 8 bit */
    u32 records; /* u16[] */
} ChrNormEntry;

/* Header of a model file. Its u32 address words are relocated in place, read them with DISC_PTR. */
struct ChrHdr {
    u32 mappedBase;
    u16 version;
    u16 modelCount;
    u16 envelopeCount;
    u16 boneCount;
    u16 materialCount;
    u16 pad0E;
    u32 models;      /* ChrSlotData[modelCount] */
    u32 positionEnvelopes;      /* ChrNormEntry[envelopeCount] */
    u32 materials;      /* addresses of the materials */
    u32 boneInit; /* ChrBoneInit[boneCount] */
    u16 normalEnvelopeCount;
    u16 pad22;
    u32 normalEnvelopes;      /* ChrNormEntry[envelopeCount] */
    u8 pad28[4];
    u16 collisionCount;
    u16 pad2E;
    u32 collisions;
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
    u8 b10;
    s8 alphaMode, alphaFix; /* both halves of the GS ALPHA register */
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
    s16 group;
    u16 count;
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
    s32 id;
    ChrHdr *hdr;
    u8 pad08[0xC];
    ChrParamSub *textures;
    u32 texturesCount; /* count of the archive entry, not read */
    float thickness;
    float thicknessBtl;
    float thicknessBtlCam;
    float fixHeight;
    float camHeight;
    float dataScale;
    float scale; /* start value for Ch_SetScaleAll */
    float motionScale; /* unit of the translations in a motion */
    float invDataScale; /* 1000 / dataScale */
    u8 b40; /* not used */
    u8 b41;
    s8 mouthAxis; /* bone axis that Ch_Mouth turns */
    s8 mouthReverse;
    float mouthRotX;
    float mouthRotY;
    float mouthRotZ;
    float f50; /* not used */
    s32 version;
    float specSize;
    float specCoefficient;
    u8 specR;
    u8 specG;
    u8 specB;
    u8 specA;
    u8 useSpecular; /* 1: needs the specular texture */
    u8 shadowTexture;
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
    s8 isFallback; /* the block of model 1 stands in for a model that is not loaded */
    u8 padF9[3];
    ChrViewerSlot viewer;
    MotionTblOld1 *oldMotions;
    MotionTblOld2 *boneRemapTable;
    s16 boneRemapCount;
    u8 pad112[2];
    u32 *boneRemaps; /* addresses of ChrBoneRemap */
    u8 pad118[4];
    void *work11C;
    u8 *effectSource;
    struct Oef2Hdr *residentEffect;
    s32 effectSize;
};

/* Chr.hideFlags: who hides the character. */
enum ChrHideFlag {
    CHR_HIDE_EVENT = 1,
    CHR_HIDE_EFFECT = 2,
    CHR_HIDE_OFF_SCREEN = 8,
    CHR_HIDE_BATTLE = 0x10,
    CHR_HIDE_DISTANCE = 0x20
};

/* Bit numbers of Chr.flags. */
enum ChrFlagBit {
    CHR_FLAG_CALC_NORMALS,        /* recalculate the normals in every frame */
    CHR_FLAG_NORMALS_IN_TURN_ID,  /* as the next one, set for the models in g_ChrFlag2Ids */
    CHR_FLAG_NORMALS_IN_TURN,     /* a few such characters get new normals per frame, in turn */
    CHR_FLAG_NORMALS_REQUESTED,   /* once, within the budget of g_ChrCalcNormalRequest */
    CHR_FLAG_NORMALS_ONCE,        /* once, without a budget */
    CHR_FLAG_PUSHED,              /* moved away from another character */
    CHR_FLAG_CLIP_MOTION,         /* plays motionClip; no walking motions and no sequence */
    CHR_FLAG_NO_MAP_ID,           /* does not collide with the ground and walls */
    CHR_FLAG_NO_BODY_HIT,         /* does not push other characters */
    CHR_FLAG_PLAYER,
    CHR_FLAG_SMOOTH_TURN,         /* rot approaches dir in steps */
    CHR_FLAG_CLIP,                /* not drawn when it is off the screen */
    CHR_FLAG_SKINNED,             /* the vertices fit the current pose */
    CHR_FLAG_EFFECT_DRAWS,        /* an effect draws it, the character pass skips it */
    CHR_FLAG_PLAYER_PUSH,         /* the moving player touches it */
    CHR_FLAG_PLAYER_PUSH_LAST,    /* PLAYER_PUSH of the last frame */
    CHR_FLAG_HOKAN_ACTIVE,        /* interpolate only the active channels */
    CHR_FLAG_RUNNING,             /* speed above runSpeed */
    CHR_FLAG_MAP_SHADE,           /* shaded by the map triangle below */
    CHR_FLAG_CULL,
    CHR_FLAG_KEEP_FPS,            /* steps follow the real frame time */
    CHR_FLAG_HAS_CLOTH,           /* a model has cloth groups */
    CHR_FLAG_CLOTH_ON,
    CHR_FLAG_CLOTH_RESET,         /* the cloth takes over the next position without speed */
    CHR_FLAG_ANIMATED,            /* its motion ran in this frame */
    CHR_FLAG_MOVED,               /* its position changed in this frame */
    CHR_FLAG_STAND_MOTION,        /* the standing motion was chosen; never read */
    CHR_FLAG_MOVE_MOTION,         /* the walking or running motion was chosen */
    CHR_FLAG_ON_SCREEN,
    CHR_FLAG_UNDER_WATER,         /* 8.5 units below the water surface */
    CHR_FLAG_HEIGHT_HIT,          /* no push if the other one is above or below */
    CHR_FLAG_RAW_CLIP,            /* motionClip holds plain samples */
    CHR_FLAG_EFFECT_DRAW_ON,      /* op_et_chr_draw_on was called */
    CHR_FLAG_WIND,                /* own wind in place of the global one */
    CHR_FLAG_CHOCOBO,             /* blocked by map triangles with attribute 13 */
    CHR_FLAG_CLIP_MODE,           /* argument of Sg_CalcViewClipMatrix */
    CHR_FLAG_SHADOW_READY,        /* drawn in this frame, so the shadow pass can use it */
    CHR_FLAG_PACKET_FREED,        /* Ch_ModelPurgePacket released the drawing buffers */
    CHR_FLAG_DRAWN,               /* in the draw list of this frame */
    CHR_FLAG_FIXED_TEXTURE,       /* Ch_TextureUploadFixed */
    CHR_FLAG_TEXTURE_ANIM,
    CHR_FLAG_BATTLE_TEXTURE_ANIM, /* battle motion 16 starts a texture animation */
    CHR_FLAG_INITIALIZING,        /* its memory must not move */
    CHR_FLAG_MAKING_PACKET        /* its memory must not move */
};

/* The bit fields repeat bits of enum ChrFlagBit. */
typedef union ChrFlagWord {
    s64 raw;
    struct {
        u32 pad0 : 5;
        u32 pushed : 1;
        u32 pad6 : 1;
        u32 noMapId : 1;
        u32 noBodyHit : 1;
        u32 player : 1;
        u32 pad10 : 4;
        u32 playerPush : 1;
        u32 playerPushLast : 1;
        u32 pad16 : 14;
        u32 heightHit : 1;
    } collision;
    struct { /* the same word written as 64-bit fields (Ch_CalcMain) */
        unsigned long pad0 : 17;
        unsigned long running : 1;
        unsigned long pad18 : 11;
        unsigned long underWater : 1;
    } motion;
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
    u8 baseMatrix[0x30];
    float pos[4];
    void *replaceMatrix, *quatMatrix; /* replacement matrices */
    u8 padD8[0x10];
    float quatRatio;
    u8 padEC[4];
    float rotation[3], rotationW;
    float translation[3], translationW;
    float scale[3], scaleW;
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
    u16 id;
    u8 pad02[6];
    u32 ofs;  /* s16[] */
    u32 base; /* s8[] */
} ChrVmHdr;

typedef struct ChrVmRes {
    s32 w0;
    u16 h4;
    u16 h6;
    s16 sequenceCount;
    s16 recCount;
    u32 entries; /* ChrVmHdr[sequenceCount] */
    u32 recs;    /* ChrVmRec[recCount] */
} ChrVmRes;

typedef struct ChrVm {
    ChrVmHdr *hdr;
    ChrVmRes *res;
    s8 *pc;
    s32 frameStart;
    s32 frameEnd;
    s32 frameLength;
    s16 loopsLeft; /* 0: endless */
    s16 nextLoop; /* Ch_MotionSetLoop, replaces the loop count of the next motion, -1: none */
    s16 playing; /* 0: the motion has ended */
    s16 waitFrames; /* sequence code 3 */
    s32 sequence;
    s32 restart; /* set by Ch_ResetMotion, the same sequence may start again */
    u8 ended; /* sequence code 5, never read */
    u8 pad29;
    s8 waitMotion; /* 1: a sequence is running, Ch_GetWaitMotion */
    s8 seqLevel; /* Ch_MotionSetSeqLevel, sequence code 6 waits for it */
    s8 fixedPc; /* 1: pc is g_ChrMotionEndCode, Ch_MoveMgrp must not move it */
    u8 pad2D;
    s16 hokanFrames; /* frames of the blend into the next motion */
    s16 nextHokan; /* hokanFrames for the next sequence, 0: the default 4 */
    s8 noMotion; /* 1: the sequence has not started a motion yet */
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

/* Bits of Chr.clothState.flags */
enum {
    CHR_CLOTH_MOVES_Y = 32,       /* the cloth follows vertical movement */
    CHR_CLOTH_MOTION_CHANGED = 33,
    CHR_CLOTH_SETTLE = 34,        /* run the extra passes */
    CHR_CLOTH_GROUND_PLANE = 35   /* collide with the ground */
};

struct Chr {
    u16 id;
    s8 active;
    u8 pad03[0x1];
    char *name; /* model name */
    Chr *drawNext;
    u8 pad0C[0x4];
    ChrVector position;
    ChrVector previousPosition;
    ChrVector lastDrawPosition;
    float mapPosition[4];
    float displacement[4];
    float scaleX;
    float scaleY;
    float scaleZ;
    u8 pad6C[0x4];
    float offsetX;
    float offsetY;
    float offsetZ;
    u8 pad7C[0x4];
    float normal[4];
    float triangle[3][4];
    float shadeEffectR;
    float shadeEffectG;
    float shadeEffectB;
    u8 padCC[0x44];
    float *orgMatrix; /* Optional 16-float transform supplied by the caller. */
    float orgMatrixScale; /* Ch_SetOrgMatrixScale */
    u8 pad118[8];
    float matrix120[4][4];
    float speed; /* Ch_SetSp */
    float rot; /* Ch_SetRot */
    float rotX;
    float rotXTarget;
    float rotXStep;
    float dir; /* Ch_SetDir */
    float groundY; /* Ch_SetJimen, Ch_GetJimen */
    float runSpeed; /* above it the character runs, Ch_MoveSetChgRun */
    float clipZ; /* Ch_SetClipZ, compared with cameraDistance */
    float cameraDistance;
    float shadowHeight; /* Ch_ShadowSetHeight */
    s8 hideFlags; /* CHR_HIDE_* */
    s8 hideCalc; /* calculate it although it is hidden, Ch_SetHideCalc */
    s8 gravityMode;
    s8 shadowMode;
    s8 soundId;
    s8 fieldMode;              /* Ch_SetFieldMode */
    s8 motionType; /* Ch_SetMotionType */
    s8 drawSituation; /* Ch_DrawSetSituation */
    s8 pointLightEnable; /* Ch_PLightSetEnable */
    u8 pad195[0x3];
    s32 battleChrNum; /* Ch_SetBattleChrNum */
    s32 eventCharId; /* argument of Ch_Allocate2, id for AtelGetEventCharHandleFromID */
    ChrFlagWord flags;
    Chr *bindTarget; /* Ch_BindToElem */
    s32 bindElement;
    float bindOffset[4];
    float bindScale;
    s32 bindTargetId; /* eventCharId of bindTarget or -1 */
    ChrEnt * ents;
    ChrHdr * hdr;
    ChrParam * param;
    u8 pad1D4[0xC];
    ChrSlot rootBone;
    ChrSlot * slots;
    void *collisionWork;
    FloatTween tweens[CHR_TWEEN_COUNT];
    u8 pad37C[4];
    float lightColors[4][4];
    float lightDirections[4][4];
    u8 pad400[4];
    s32 effectLevel;
    u8 pad408[0x8];
    u8 neckEnable;
    s8 neckMode;
    u8 pad412[0xA];
    float neckWeight;
    u8 pad420[0x4];
    float neckSpeed;
    float neckLimitMin;
    float neckLimitMax;
    u8 pad430[0xA0];
    union {
        struct {
            float y;
            float z;
        } rot;
        Chr *target;
        ChrVector position;
    } neck;
    s8 mouthAutoTalk;
    u8 pad4E1[0xF];
    float thickness;
    float collisionRadius;
    float thicknessBtlCam;
    float fixHeight;
    float camHeight;
    float hiju; /* Ch_SetHiju, not read */
    float groundDistance; /* height above the ground, follows bottomDistance or thickness */
    float weight; /* Ch_SetWeight, a negative one is not pushed away */
    float grav; /* falling speed, Ch_GetGrav, Ch_AddGrav */
    u8 pad514[8];
    float optHeight;
    float bottomDistance; /* height between position and bottom */
    float screenSize; /* larger side on the screen, Ch_CalcScreenBounds */
    float hitHeight; /* Ch_SetHitHeight */
    float collisionTop;
    ChrVector optPositions[22];
    ChrVector previousBottom;
    ChrVector bottom;
    ChrVector top;
    ChrVector cameraRef;
    ChrVector lightTarget; /* near the top, direction of point lights */
    s32 drawOrderZ; /* screen z, sort key of Ch_CompareDrawOrder */
    s32 shadowDirH; /* degrees, 0 takes g_ChrShadowDirAngle */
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
    s32 motionFrame; /* 8.8 fixed point, Ch_MotionGetFrame */
    s32 appliedFrame; /* motionFrame at the last Ch_MotionApply */
    ChrFcurve *channels; /* nine per bone */
    ChrFcurve *activeChannels; /* list of the animated ones */
    s16 motionSpeed; /* 0x100 is normal speed, Ch_SetMotionSpeed */
    s16 hokanFrames, frameStep, currentStep;
    ChrBoneRemap *boneRemap;
    s32 moves[20]; /* motion numbers, Ch_MotionSetMoves */
    u8 pad7B8[0x7E8 - 0x7B8];
    s32 channelFrame; /* frame the channels were stepped to */
    s32 motionFps; /* 0x1E00 is 30 frames a second */
    s32 missingSequence; /* last sequence reported as missing, -1: none */
    sptr motionGroup; /* address of the current motion group */
    s8 boneCopyMode; /* 1, 2 or 3: bones 24 or 42 pass their pose on to the next ones */
    s8 b7F9, b7FA;
    u8 pad7FB;
    s16 eventCount, previousEventFrame;
    ChrMotionEvent *events;
    ChrMotionCallback eventCallback;
    s32 eventContext;
    ChrMotionClip *motionClip;
    float windDirH;
    float windDirV;
    float windSpeed;
    s16 clothFast; /* Ch_ClothSetFast */
    s16 clothFastRepeat;
    float clothFollowY; /* how much the cloth follows the body */
    float clothFollowXZ;
    union {
        u64 flags; /* CHR_CLOTH_* are bit numbers */
        struct {
            float maxFollow; /* 0: no limit */
            u8 pad82C[0x2];
            s16 triangleIndex; /* in g_SgIdTriangles or -1, Ch_IdGetPNum */
        } s;
    } clothState;
    s32 surface; /* cached triangle flags, read as u32 to extract RGB555 */
    u8 pad834[0xC];
};

/* Entries of g_SgRegTable with a known use */
enum {
    SG_REG_MAP_DIR0 = 5, SG_REG_MAP_NAME0, SG_REG_MAP_DIR1, SG_REG_MAP_NAME1,
    SG_REG_RESOURCE9_OFF, /* the inverse of Sg_SetResource9 */
    SG_REG_MAP_DIR2 = 12, SG_REG_MAP_NAME2, SG_REG_MAP_SELECT
};
typedef struct { s8 id; s8 size; s16 off; } RegEntry; /* value in g_SgRegBytes: 1 byte, 2 bytes or a string of up to `size` bytes */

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
    u32 positions; /* packed vertexCount triples */
    u32 normals;   /* packed normalCount triples */
    u32 parts; /* ChrModelPart[partCount] */
    u8 pad14[2];
    u16 normalCount;
    u16 groupCount;
    u16 pad1A;
    u32 groups; /* cloth groups in 0x28-byte model records */
    u8 pad20[8];
} ChrSlotData;

struct ChrEnt { /* size 0x30 */
    ChrSlotData *data;
    Vec4 *normals;
    Vec4 *positions;
    void *work0C;
    s32 clothVertexCount;
    float alpha;
    s8 hidden;
    u8 pad19[0x17];
};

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

typedef struct { s8 name[8]; s32 ra; s32 arg; } ChrFunctionHistory; /* entry of Ch_FunctionHistoryPush: 7 characters of the name, return address, g_SgFrameCount */

/* One of the 100 resources of cache.c (g_CacheHandles), found by kind and id. */
typedef struct CacheEntry { /* size 0x10 */
    s32 id;
    s8 kind;   /* 1 character ("CHR"), 2 motion group ("MOT") */
    u8 inUse;  /* Cache_Use, Cache_Unuse */
    s8 notYet; /* still being read, Cache_Entry_NotYet */
    s8 locked; /* Cache_SetLock: Cache_SweepBG does not move it */
    union {
        s32 w;
        struct {
            unsigned char age : 3;  /* 5 when used last, Cache_ClearCheck counts down to 0, 7 keeps the entry (Cache_Lock) */
            unsigned char wait : 5; /* Cache_SweepBG calls until it may move the block, 8 after Cache_Unuse */
        } b;
    } state;
    void *payload; /* 0 in a free entry */
} CacheEntry;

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
