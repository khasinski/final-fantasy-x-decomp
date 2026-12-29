#ifndef FFX_TYPES_OP_H
#define FFX_TYPES_OP_H

#include "ffx/effect_overlay.h"

/* ======== types from the 0x278000-0x2A0718 event-script VM support (w9) ======== */

/* Destination of the two parameter W lanes in shape and model draws. */
enum { OPP_SCALE = 1, OPP_ALPHA, OPP_OFFSET_U, OPP_OFFSET_V };

/* ope_anm and the trail setup start with the same draw flags.
 * The last frame and the script can independently request repetition. */
enum {
    OPP_SHAPE_DEFAULT_FLAGS = 0x80,
    OPP_SHAPE_LOCAL_OFFSET = 0x100,
    OPP_TRAIL_HOLD_PHASE = 0x4000,
    OPP_SHAPE_REPEAT = 0x8000,
    OPP_SHAPE_ENDED = 0x8000,
    OPP_FRAME_TICKS = 0x200
};

/* Fixed-size node pool with an intrusive free list; nodes follow a 0x10 byte header. */
typedef struct KeThBP KeThBP;
typedef struct KeThVtx KeThVtx;

typedef struct Pool {
    u8 count;                   /* number of nodes */
    u8 size;                    /* node size selector, see KeThResHd_Init */
    u16 stride;                 /* bytes per node */
    KeThBP *free;               /* head of the free list */
    int pad[2];
} Pool;

/* Index free-list: next[i] chains unused slot indices, 0xFFFF ends the chain. */
typedef struct IdPool {
    u16 *next;
    u16 count;
    u16 head;
} IdPool;

typedef struct Pair {
    void *ptr;
    u8 flag;
} Pair;

typedef union OppAnimColor {
    int word;
    u16 half[2];
    u8 channel[4];
    s8 delta[4];
} OppAnimColor;

/* Script thread (actor) record used by the 0x29xxxx/0x2Axxxx opcode handlers. */
enum {
    OPUS_TASK_COUNT = 4,
    OPUS_EXEC_LIST_COUNT = 3,
    OPUS_VISIBILITY_COUNT = 32,
    OPUS_MODE_MASK = 0xF000, /* command-specific selector in ScriptThread.flags */
    OPUS_ALT_MATRIX = 0x80,
    OPUS_PARTICLE_DRAW = 3,
    OPUS_BLUR_DRAW = 7,
    OPUS_ANIM_LIST_DRAW = 9,
    OPUS_POOL_DRAW = 0x80
};

/* Commands attach one work buffer to a slot. Draw selector 3 releases
 * its particle slot through the pool callback instead of the script heap. */
typedef union OpusSlotWork {
    void *ptr;
    u8 *bytes;
    struct PppMngFull *particle;
    struct OpuSplBuf *spline;
    struct OpPointFifo *fifo;
    struct OppAnimList *animations;
    struct OpWeaponTrail *trail;
    struct OpPaletteSnapshot *palette;
    struct SavedLight *lights;
    struct EncGrid *grid;
    struct EncWork *surface;
    struct EncModels *models;
    struct OpuMimicWork *mimic;
} OpusSlotWork;

typedef struct OpusSlotFlags {
    u16 events;                 /* set, clear and test by mask in script commands */
    u8 mode;                    /* vector update and particle packet selection */
    u8 drawOffMask;             /* tested against owu_chr_drawoff_back */
} OpusSlotFlags;

enum {
    OPUS_GLOBAL_PACKET = 1,
    OPUS_SKIP_INTEGRATION = 2,
    OPUS_SKIP_POSITION_UPDATE = 4
};

/* Commands address individual floats and packed words. Slot inheritance
 * copies all four lanes, including each draw mode's scalar parameter. */
typedef struct OpusParameterVector {
    float xyz[3];
    float w;
} __attribute__((aligned(16))) OpusParameterVector;

/* The update selector determines how the two command halfwords are read. */
typedef union OpusMotionOperands {
    s16 id[2]; /* slot serials resolved by opus_no_get */
    struct {
        s8 angleOffset;
        s8 radiusOffset;
        s8 heightOffset;
        s8 pad;
    } circle;
    struct {
        s16 source;
        s8 factorOffset;
        s8 pad;
    } spline;
} OpusMotionOperands;

/* Each slot is allocated and cleared in 0x100-byte units. */
typedef struct ScriptSub {
    /* PC of each task. The high address bit selects the second interpreter pass. All four are cleared as one quadword. */
    u16 *tasks[OPUS_TASK_COUNT] __attribute__((aligned(16)));
    u8 waitTicks[OPUS_TASK_COUNT];
    u16 effectIndex;            /* index into owu_eff_status */
    u8 pad16[2];
    u8 characterId;
    u8 matrixFlags;             /* rotation order and OPUS_ALT_MATRIX */
    u16 serial;
    u16 parentIndex;
    u8 resourceIndex;           /* selects OpusPool.resources and scopes slot serials */
    u8 pad1F[1];
    u16 *returnPc[OPUS_TASK_COUNT]; /* one saved return address per task */
    OpusParameterVector params[2]; /* 0x30 and 0x40, advanced by velocity on each tick */
    OpusParameterVector velocity[2];
    OpusParameterVector acceleration[2]; /* opu_s_div ramps selected velocities to zero */
    float pos[4];
    OpusMotionOperands motion;
    float interpolationStartX; /* selector 11 keeps Y and Z in params[1] */
    union {
        u16 *p;
        u16 operands[2];
        s16 *drawArgs;
        s8 drawModes[3];        /* W lanes, then the XYZ rotation switch from ope_anm */
        struct OppAnimList *animations;
        struct MdcBreakWork *breakWork;
        u32 trailColor;
        int afterimageId;
        int w;
        s16 h;
        s8 b;
        u8 ub[4];               /* two 3-bit fields stored by ope_md */
    } scratch;                  /* 0xA8, accessed at several widths */
    u16 *overlayPc;             /* jump target saved by opu_et_ovl */
    OpusSlotFlags flags;
    union {
        u8 loopcnt[6];
        struct {
            u8 padB4[4];
            s16 id;
        } local;
    } control;
    u8 updateSelector;          /* index into jtbl_00373518 */
    u8 drawSelector;            /* OPUS_POOL_DRAW selects the pool callback table */
    OpusSlotWork work;
    union {
        MatrixRows localMatrix;
        struct {
            u8 padC0[2];
            s16 alphaMode;
            u8 padC4[4];
            u32 color;
            u8 padCC[4];
            u16 count;
            u16 firstBone;
            u16 secondBone;
        } shadow;
        struct {
            u16 flags;
            union {
                u16 alphaBlend;
                struct {
                    u8 low, high;
                } alpha;
            } mode;
            union {
                s32 word;
                s16 half[2];
            } params;
            OppAnimColor color;
            u8 padCC[4];
            ModelTextureOffsets textureOffsets;
            u8 padD4[0xC];
            union {
                int *resource;
                struct {
                    ShapeAnimation *animation;
                    ShapeFrame *current;
                    OpShapePacket *packet;
                    u16 index;
                    u16 delay;
                    u16 tick;
                    s16 scale;
                    s16 rotation;
                } anim;
                struct {
                    OpShapePacket **packets;
                    u32 phase;
                    u16 count;
                } yodare;
            } playback;
            u8 padF8[8];
        } draw;
        struct {
            u16 flags;
            u8 padC2[6];
            u8 color[4];
            u8 padCC[4];
            HeapCfg *config;
            u8 partIndex;
            u8 padD5[7];
            float scale;
        } particle;
    } data;
} ScriptSub;

struct OpusPool;
struct ScriptThread;
typedef void OpusDraw(struct ScriptThread *, struct OpusPool *);
typedef OpusDraw *OpusDrawHandler;
/* Like the particle operations of a pool, its draw callbacks are dispatched as int. No caller reads the result. */
typedef int (*OpusPoolDrawHandler)(struct ScriptThread *, struct OpusPool *);
typedef u16 *OpusCommand(struct ScriptThread *, u16 *);
typedef OpusCommand *OpusCommandHandler;
/* DEBT(TYPE): Dispatch as void to match the callers. Most motion callbacks
 * return the unchanged PC, but the spline callback has no result. */
typedef void (*OpusUpdateHandler)(struct ScriptThread *, u16 *);

extern OpusCommandHandler g_OpusCommandHandlerTable[];
extern OpusUpdateHandler jtbl_00373518[];
extern OpusDrawHandler g_OppDrawHandlerTable[];

struct Oef2Hdr;
struct PppMngFull;

typedef struct OpusPoolCallbacks {
    void (*prepareParticle)(ScriptSub *);
    int (*startParticle)(ScriptSub *);
    int (*runParticle)(ScriptSub *);
    void (*saveParticleData)(int); /* the overlays also release their particles here */
    int (*releaseParticles)(int);
    void (*releaseSub)(ScriptSub *);
    void (*clearTable8Refs)(struct Oef2Hdr *); /* +0x58, opus_ovl_part_unload_oef2 */
    int (*restoreParticleData)(int);
    void (*initMemory)(struct OpusPool *);
} OpusPoolCallbacks;

/* Only runParticle has a consumed result among the particle operations.
 * The initializer, start and bulk release use the int dispatch ABI
 * but leave the return register unspecified. */
typedef struct OpusCallbacks {
    BattleEffectOverlay effect;
    OpusPoolCallbacks pool;
    union {
        void (*stub)(void);
        /* DEBT(TYPE): 09168 and 09169 use an overlay-local object here. */
        void (*bindParticles)(void *, struct PppMngFull *, int, int);
    } callback64;
    u32 reserved68[3];
    OpTimedHandler timed;
    OpusPoolDrawHandler *draw;     /* slot draw selector has bit 7 set */
    OpusCommandHandler *commands;  /* opcode has bit 8 set */
} OpusCallbacks;

#if defined(_R5900) || defined(__R5900__)
typedef char OpusCallbacksLayout[
    offsetof(OpusCallbacks, pool) == 0x40 &&
    offsetof(OpusCallbacks, pool.clearTable8Refs) == 0x58 &&
    offsetof(OpusCallbacks, callback64) == 0x64 &&
    offsetof(OpusCallbacks, timed) == 0x74 &&
    offsetof(OpusCallbacks, draw) == 0x78 &&
    offsetof(OpusCallbacks, commands) == 0x7C &&
    sizeof(OpusCallbacks) == 0x80 ? 1 : -1];
#endif

extern OpusCallbacks g_OpusCallbacks;

/* Three execution lists and one draw list share the same 0x100-byte slots. */
typedef struct IdList {
    u16 kind;
    s16 serial;
    u32 flags;
    u16 *entryPc;
    u8 *memory;
    s16 *lists[OPUS_EXEC_LIST_COUNT];
    s16 *draw_list;
    ScriptSub *subs;
    struct OpusPool *owner;
    void *workBuffer;          /* 0x28: model conversion and draw scratch space */
    void *buffer2C;            /* initialized alongside workBuffer */
    u8 pad30[4];
    u16 count;
    u16 max_used;
} IdList;

enum {
    OP_POOL_RESIDENT = 0,
    OP_POOL_OVERLAY = 1,
    OP_RESOURCE_COUNT = 16,
    OP_NO_RESOURCE = 0xFF
};

typedef union OpusResource {
    struct Oef2Hdr *effect;
    struct OppAnmBlk *animation;
} OpusResource;

typedef struct OpusPool {
    IdList slots;
    u16 cur_used;
    u8 genkoCounter;            /* op_et_battle_genko_counter_get, capped at 250 */
    s8 breakSlots;              /* one bit per active MDC break buffer */
    u8 pad3C[4];
    float initialVector[4];
    OpusCallbacks *callbacks;
    u8 *packetCursor;
    u8 *packetBase;             /* NULL selects the shared packet buffer at g_OpEffectPacketBufPtr */
    int camera;
    OpusResource resources[OP_RESOURCE_COUNT];
    u8 *buffer;
    int bufferSize;
    void *heap;
    int heapSize;
    int packetSize;
    u8 padB4[4];
    u16 debugMagicNum;          /* if set, replaces the last used magic in script tests (debug mode) */
} OpusPool;

/* opu_init clears a full header before the four variable-length ID lists.
 * The copy in ScriptThread contains only the live OpusPool fields. */
typedef union OpusPoolHeader {
    OpusPool pool;
    u_long128 clear[16];
} OpusPoolHeader;

enum { OPUS_RESIDENT_CAPACITY = 512, OPUS_HEAP_SIZE = 0x60000 };

typedef s16 OpusResidentList[OPUS_RESIDENT_CAPACITY];

typedef struct OpusResidentStorage {
    OpusPoolHeader header;
    OpusResidentList execution[OPUS_EXEC_LIST_COUNT];
    OpusResidentList draw;
    ScriptSub subs[OPUS_RESIDENT_CAPACITY];
} OpusResidentStorage;

extern OpusResidentStorage g_OpusResidentStorage;

/* Commands share the first three vectors. The visibility command clears
 * the first two quadwords and marks one byte for each targeted actor. */
typedef union OpusCommandResult {
    Vec4 vectors[3];
    float values[3][4];
    u32 bits[4];
    s32 words[4];
    ScriptSub *unit;
    struct ScriptThread *self;
    s8 targeted[OPUS_VISIBILITY_COUNT];
    ShapeDrawParams shape __attribute__((packed)); /* retain thread alignment */
} OpusCommandResult;

typedef struct ScriptThread {
    OpusCommandResult result;
    float translation[4];
    /* The parent or bone matrix of a command, or up to four work vectors. */
    union {
        MatrixRows values;
        Vec4 vectors[4];
    } workMatrix;
    MatrixRows modelMatrix;            /* matrices built by opu_mdmap */
    MatrixRows drawMatrix;
    /* Character transforms and draw setup reuse this scratch area.
       Keep the thread's four-byte alignment despite the packed UV pair. */
    union {
        MatrixRows matrix;
        OpMdDrawReq draw __attribute__((packed));
        u8 bytes[0x110];
    } scratch;
    u8 yieldTicks;              /* nonzero ends command dispatch, 1 resumes next tick */
    u8 pad211[1];
    s16 updatesPaused;
    s16 slotIndex;
    s16 taskIndex;
    s16 listCursor;
    u16 flags;
    u8 listIndex;
    s8 secondPass;
    s8 inBattle;                /* MsBattleChrStart selects live character dimensions */
    s8 skipFirstPass;
    ScriptSub *sub;
    s16 *activeList;
    u8 pad228[0x58];
    MatrixRows localMatrix;
    MatrixRows screenMatrix;
    OpusPool pool;              /* copied in and out as a whole OpusPoolHeader */
} ScriptThread;

/* Scratchpad bytes of a thread, a multiple of 16 on every host. 0x400 on the EE. */
#define OPUS_THREAD_SIZE ((offsetof(ScriptThread, pool) + sizeof(OpusPoolHeader) + 15) & ~15)

/* Stops all four tasks of a slot. The original clears them as one quadword. */
static inline void opusClearTasks(ScriptSub *sub)
{
#if defined(_R5900) || defined(__R5900__)
    u_long128 *tasks = (u_long128 *)sub->tasks;

    *tasks = 0;
#else
    __builtin_memset(sub->tasks, 0, sizeof(sub->tasks));
#endif
}

/* Each tick adds step to value. Animation setup writes both halves at once. */
typedef union {
    s32 word;
    struct {
        s16 value;
        s16 step;
    } parts;
} OppAnimScalar;

/* Each animation vector is transferred as one quadword. The VU integrates
 * XYZ, then scalar and packed-byte operations restore the fourth lanes. */
typedef union OppAnimPosition {
    u_long128 quad;
    struct {
        float xyz[3];
        OppAnimColor color;
    } parts;
} OppAnimPosition;

typedef union OppAnimVelocity {
    u_long128 quad;
    struct {
        float xyz[3];
        OppAnimColor colorStep;
    } parts;
} OppAnimVelocity;

typedef union OppAnimAcceleration {
    u_long128 quad;
    struct {
        float xyz[3];
        OppAnimScalar angle;
    } parts;
} OppAnimAcceleration;

typedef struct AnimWork {
    u8 *pc;
    ShapeAnimation *animation;
    union {
        int word;
        struct {
            u8 flags;
            u8 commandDelay;
            u8 frameDelay;
            u8 frame;
        } state;
    } control;
    OppAnimScalar scale;
    OppAnimPosition position;
    OppAnimVelocity velocity;
    OppAnimAcceleration acceleration;
    float finishArgs[3];         /* position or bone parameters, selected by finishMode */
    u16 subIndex;
    u8 finishMode;
    u8 loopCount;
} AnimWork;

typedef struct OppAnimList {
    u16 count;
    u16 writeCursor;
    union {
        u32 word;
        s16 half[2];
    } drawParams;
    OppAnimColor color;
    u8 pad0C[0x14];
    AnimWork entries[0];
} OppAnimList;

typedef u8 *OppAnimCommand(ScriptThread *, OpusPool *, u8 *, AnimWork *);
typedef OppAnimCommand *OppAnimHandler;

/* The first handles mirror the battle roster. When battle ends, live
 * handles move into the remaining slots and their indices are remapped. */
enum {
    OP_BATTLE_HANDLES = 32,
    OP_EXTRA_HANDLES = 208,
    OP_CHARACTER_COUNT = OP_BATTLE_HANDLES + OP_EXTRA_HANDLES,
    OP_CHARACTER_UNMAPPED = 0xFFFF,
    OP_SCRIPT_NO_CHARACTER = 0xFF
};

typedef struct OpCharacterRemap {
    u16 newIndex[OP_CHARACTER_COUNT]; /* indexed by the previous handle slot */
} OpCharacterRemap;

/* Both RGBA factors default to 0x80 per channel. The renderer multiplies
 * their RGB components and divides by 128 squared. */
enum { OP_STATUS_STONE = 1 };
typedef struct OpCharacterStatus {
    Chr *chr;
    int key;
    struct Oef2Hdr *effect;
    u16 flags;
    u16 characterIndex;
    u32 primaryRgba;
    u8 mdcSlot[2];              /* low and overlay heaps, 0xFF if unassigned */
    u8 previousFieldMode;      /* last mode sampled for script transitions */
    u8 statusFlags;
    u32 secondaryRgba;
    u8 pad1C[4];
} OpCharacterStatus;

/* Hue wraps at 0x300. Saturation is in units of 1/256. */
typedef struct OpHsv {
    s16 h, s, v, a;
} OpHsv;

typedef struct OpPaletteSnapshot {
    u16 paletteCount;
    u16 colorCount[15];
    OpHsv colors[0];
} OpPaletteSnapshot;

/* opu_et_end dispatches by the high nibble. Character effects use bits
 * 8..15 for an entry or sequence, and the low byte for the status index.
 * A plain battle key uses the handle instead (op_et_chr_slot). */
#define OP_KEY_TYPE_MASK 0xF0000000U
enum {
    OP_KEY_WEAPON = 0x30000000,
    OP_KEY_BIND = 0x40000000,
    OP_KEY_BIND2 = 0x50000000,
    OP_KEY_STATUS = 0x60000000
};

enum { OP_EFFECT_STATUS_COUNT = 0x200 };

/* Script thread slot table (0x20 byte records). */
typedef struct OpEffectStatus {
    int key;
    ScriptSub *sub;
    u8 targetCount;
    u8 sourceCount;
    u8 padA[2];
    int flags;
    u8 targets[8];
    u8 sources[4];
    u8 resourceIndex;
    u8 terminationSent;
    u8 pad1E[2];
} OpEffectStatus;

enum { OP_MONSTER_COUNT = 8, OP_MONSTER_TEX_SLOTS = 2, OP_WEAPON_COUNT = 4 };

/* ops_init_work clears 0x100 bytes. Each of the eight resource handles
 * owns two texture/palette pairs, reloaded together by op_tex_pool_load. */
typedef struct HandlePool {
    struct Oef2Hdr *cur;
    struct Oef2Hdr *ovl;
    struct Oef2Hdr *encounter;
    u8 flags[OP_WEAPON_COUNT];
    struct Oef2Hdr *weapon[OP_WEAPON_COUNT]; /* 0x10 */
    u8 pad20[0x20];
    struct Oef2Hdr *resources[OP_MONSTER_COUNT]; /* 0x40 */
    union {
        u8 bits[OP_MONSTER_COUNT]; /* opus_get_monster_gstex and opus_get_monster_gsclut */
        s8 used[OP_MONSTER_COUNT]; /* opu_tc_load tests bit 7 */
    } textureMask;              /* 0x60 */
    u8 weaponSequence[OP_WEAPON_COUNT]; /* 0x68 */
    s8 weaponLevel[OP_WEAPON_COUNT];    /* 0x6C */
    u8 pad70[0x10];
    struct Oef2Texture *tex[OP_MONSTER_COUNT][OP_MONSTER_TEX_SLOTS]; /* 0x80 */
    struct Oef2Clut *clut[OP_MONSTER_COUNT][OP_MONSTER_TEX_SLOTS];   /* 0xC0 */
} HandlePool;

enum {
    OEF2_CUE_SEP = 1,
    OEF2_CUE_STREAM = 2,
    OEF2_CUE_CAPACITY = 32
};

/* OEF2 table 6. Keep the struct tag used in overlay forward declarations. */
typedef struct PtrHolder8 {
    u8 type;
    u8 pad01[7];
    union {
        s32 offset; /* Before relocation, distance from SEP data to its bank. */
        u32 address; /* SepHeader or stream data */
    } data;
    union {
        s32 encoded; /* Negative values except INT_MIN reference another cue by low byte. */
        u32 address; /* SqsBankHdr */
    } bankRef;
} Oef2SoundCue;

typedef struct Oef2SoundQueue {
    Oef2SoundCue *pending[OEF2_CUE_CAPACITY];
    int flags[OEF2_CUE_CAPACITY];
    u16 head;
    u16 count;
    s8 phase;
    u8 pad105[3];
    Oef2SoundCue *streams[2];   /* NULL is idle, -1 waits for the channel */
} Oef2SoundQueue;

/* The test loader uses one mask bit per path pair. The buffer pairs
 * have a different order, with encounter before extra. */
enum {
    OP_TEST_BATTLE = 1 << 0,
    OP_TEST_MONSTER = 1 << 1,
    OP_TEST_WEAPON = 1 << 2,
    OP_TEST_EXTRA = 1 << 4,
    OP_TEST_ENCOUNTER = 1 << 5
};

typedef struct OpTestResource {
    struct Oef2Hdr *header;
    void *data;
} OpTestResource;

typedef struct OpTestPaths {
    char header[0x100];
    char data[0x100];
} OpTestPaths;

/* Shared input and effect test controls at g_OpDebugControls. */
typedef struct OpDebugControls {
    u8 pad0;
    s8 b1;
    s8 textEnabled;          /* debug text of op_num */
    s8 b3;
    s8 startAfterReload;     /* start the units again after the test files are read */
    s8 hideGui;              /* with the debug camera */
    s8 hideMenu;             /* with the debug camera */
    u8 pad7;
    s8 padEnabled;           /* the pad may control the effects */
    u8 b9;
    s8 printCommands;        /* opu_code_name_print */
    s8 flashOnCameraLimit;   /* opus_camera_limit */
    u8 pad0C[0x34];
    u16 resourceMask; /* OP_TEST_* resource mask */
    s16 textBlock; /* video memory of the debug text, in units of 256 */
    s16 maxCameraDistance;
    u8 pad46[0x3A];
    OpTestResource battle;
    OpTestResource monster;
    OpTestResource weapon;
    OpTestResource encounter;
    u8 padA0[8];
    OpTestResource extra;
    int battleIndex;
    int monsterIndex;
    int weaponIndex;
    int encounterIndex;
    u8 padC0[0x40];
    struct {
        OpTestPaths battle, monster, weapon;
        u8 reserved[sizeof(OpTestPaths)];
        OpTestPaths extra, encounter;
    } paths;
} OpDebugControls;


/* Byte indices in g_OpSysFlags.b, also addressed through individual
 * symbols such as g_OpEtTexLoadTrigger and g_OpWotTrigger. */
enum {
    OP_SYS_PRAY_WAIT = 1,
    OP_SYS_ET_TEXTURE_LOAD = 3,
    OP_SYS_FULL_FRAME_TEXTURE = 4,
    OP_SYS_BIND_DISABLED = 5,
    OP_SYS_VDISP_TEXTURE_LOAD = 6,
    OP_SYS_WOT = 7
};

/* The overlay and battle lifetimes overlap. op_ovl_effect_free leaves
 * the shared SEP references in place while the battle effect is live. */
typedef struct SysFlags {
    u8 b[8];
    u8 hasSavedFocus; /* opus_ffxfocus_off, opus_ffxfocus_free */
    u8 savedFocus;
    u8 overlayActive;
    u8 eventActive;
    u16 cameraLimitScale;    /* 0 = no limit, else 0x1000 plus a factor in 1/256, see opus_camera_limit */
    u8 conditionFlags;
    u8 hasSavedBackColor;
    int savedBackColor[4];
    u16 bindDefaultFlags;
    u8 battleActive;
    u8 battleStreamOn;
    /* ops_init_work clears the whole 0x40-byte region. The key is also
     * addressed directly at +0x24 as g_OpuKind1EffectKey by opu_init. */
    int kind1EffectKey;
    u8 pad28[0x18];
} SysFlags;

/* Message passed to the attach-style opcode handlers. */
typedef struct ScriptMsg {
    int id;
    int idx;
} ScriptMsg;

#endif /* FFX_TYPES_OP_H */
