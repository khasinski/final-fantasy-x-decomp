#ifndef FFX_TYPES_ATEL_H
#define FFX_TYPES_ATEL_H

#include "ffx/atel_ids.h"

/* ======== types from the 0x127880-0x13xxxx field-script opcode handlers (w1) ======== */

/*
 * ATEL dispatch gives each callback the active Actor and its binding's
 * AtelOpState. Invoke and result handlers also receive the operand stack
 * (ScriptCtx). Poll handlers only need the actor and pending state.
 * The type names describe the use. DEBT(NAME): ScrBlobQ, Pair32 and T6_LtPt only describe the shape of the
 * data, and the meaning of the members named by letter and offset is unknown.
 */

/* Movement and rotation use separate slots. Several bindings can share one slot. */
typedef struct AtelPosition {
    float x, y, z;
} AtelPosition;

typedef struct AtelAngles {
    float yaw, pitch, roll;
} AtelAngles;

/* Script variable shared by actor movement and camera spline commands.
   The 16-byte header is followed by count four-component control points. */
typedef struct ScriptSpline {
    s32 count;
    u8 flags;
    u8 pad05[11];
    Vec4 points[0];
} ScriptSpline;

/* Battle playback buffers reserve slot zero for the script header. */
typedef union SplineBuffer {
    ScriptSpline path;
    float slots[33][4];
} SplineBuffer;

enum AtelMoveModeId {
    ATEL_MOVE_IDLE = 0,
    ATEL_MOVE_XZ = 1,
    ATEL_MOVE_XYZ = 2,
    ATEL_MOVE_ACCEL_XZ = 3,
    ATEL_MOVE_ACCEL_XYZ = 4,
    ATEL_MOVE_SPLINE = 5,
    ATEL_MOVE_SPLINE_ALT = 6,
    ATEL_MOVE_LINEAR = 7,
    ATEL_MOVE_ARC = 9
};

/* A movement uses seven mode bits. A rotation uses five. */
enum AtelMoveFlags {
    ATEL_MOVE_MODE = 0x007F,
    ATEL_MOVE_OPTIONS = 0xFF80,
    ATEL_MOVE_SNAP_DIRECTION = 0x0200,
    ATEL_MOVE_CHECK_HEIGHT = 0x0400,
    ATEL_MOVE_SNAP_POSITION = 0x0800,
    ATEL_MOVE_REACHED = 0x1000,
    ATEL_MOVE_TRACK_ACTOR = 0x2000,
    ATEL_MOVE_STOP_TURN = 0x4000,
    ATEL_MOVE_FACE_TARGET = 0x8000
};

enum AtelRotationFlags {
    ATEL_ROT_MODE = 0x001F,
    ATEL_ROT_CHECK_ROLL = 0x0040,
    ATEL_ROT_CHECK_PITCH = 0x0080,
    ATEL_ROT_ALT_SPEED = 0x0200,
    ATEL_ROT_NEGATIVE = 0x0400,
    ATEL_ROT_POSITIVE = 0x0800,
    ATEL_ROT_SYNC_DIRECTION = 0x1000,
    ATEL_ROT_TRACK_ACTOR = 0x2000,
    ATEL_ROT_KEEP_ACTIVE = 0x4000,
    ATEL_ROT_FACE_TARGET = 0x8000,
    ATEL_ROT_OPTIONS = 0xFFE0
};

/* Interpolation modes divide progress by the duration in frames.
 * Other modes replace it with a per-frame increment during setup. */
typedef struct ActorMovement {
    u16 targetActor;
    u16 flags;
    s16 frameLimit;
    s16 elapsedFrames;
    float progress;
    float durationOrStep;
    float speed;
    ScriptSpline *spline;
    float startSpeedY; /* of an arc */
    AtelPosition start;
    AtelPosition target;
    float acceleration, arrivalRadius, yawStep, pitchStep;
    float yaw, turnAngle; /* set by scripts, never read */
} ActorMovement; /* size 0x4C */

typedef struct ActorRotation {
    u16 targetActor;
    u16 flags;
    s16 frameLimit;
    s16 elapsedFrames;
    float progress;
    float durationOrStep;
    float speed, alternateSpeed, pitchStep, rollStep;
    AtelAngles target;
    AtelAngles delta;
    AtelAngles saved;
} ActorRotation; /* size 0x44 */

/* AtelInitBasicWork clears bits 0 and 15. Neither is tested or set again.
 * AtelCallNative records group 6 dispatches without a camera in bit 21. No reader tests it. */
typedef struct ActorFlags {
    unsigned b0 : 1;
    unsigned enabled : 1;            /* Native_00a8_WorkerEnable */
    unsigned battleResumed : 1;      /* clear while a battle holds the workers of the event (Atel_SetRunInBattle) */
    unsigned acceptsSignals : 1;     /* checked by AtelDecodeSignal */
    unsigned initDone : 1;           /* the init function returned (AtelExecInitFunc) */
    unsigned userControlled : 1;     /* Native_00ee_WorkerIsUserControlled */
    unsigned touching : 1;           /* result of the last touch test */
    unsigned triggerEnabled : 1;     /* Native_0056_TriggerSetActive */
    unsigned insideBox : 1;          /* Atel_CheckBoxTrigger */
    unsigned ucEnabled : 1;          /* AtelSetActorUcEnable */
    unsigned execState : 3;          /* how the last run of the bytecode ended */
    unsigned triggerMode : 2;        /* Native_007f_SetTriggerMode */
    unsigned b15 : 1;
    unsigned triggerDirty : 1;
    unsigned crossingSide : 2;
    unsigned ucCtrlCharEnabled : 1;  /* AtelSetActorUcEnableCtrlChar */
    unsigned cameraAttached : 1;     /* Native_0002_AttachCamera */
    unsigned cameraOpUnattached : 1;
    unsigned runInBattle : 1;        /* Native_0177_WorkerSetRunInBattle */
    unsigned activeCycles : 2;
    unsigned queuedCycles : 2;
    unsigned minimapVisible : 1;     /* Native_00ef_MinimapSetOwnVisible */
    unsigned propagateCycle : 1;
    unsigned savedMotionGroups : 2;
    unsigned runInBattleEnd : 1;     /* Native_013e_WorkerSetRunInBattleEnd */
} ActorFlags;

typedef union ActorFlagWord {
    ActorFlags b;
    s32 w; /* whole word, for tests and updates of several bits */
    u32 u; /* whole word, for unsigned reads */
} ActorFlagWord;

typedef union GameFlags {
    s32 w;
    u32 u;
    u8 byte;
    struct {
        unsigned active : 1;
        unsigned userControl : 1;
        unsigned closeMessage : 1;
        unsigned initDone : 1;
        unsigned debugNoEncounter : 1;
        unsigned controlCharacter : 1;
        unsigned savedActor : 1;
        unsigned eventJump : 1;
        unsigned skipWalk : 1;
        unsigned b9 : 1;
        unsigned selecting : 1;
        unsigned blockOnChoice : 1;
        unsigned hyoukaMenu : 1;
        unsigned b13 : 1;
        unsigned b14 : 1;
        unsigned guideMap : 1;
        unsigned cameraWater : 1;
        unsigned inWater : 1;
        unsigned overrideWater : 1;
        unsigned waterKick : 1;
        unsigned positionSet : 1;
        unsigned disableHyouka : 1;
        unsigned interactLove : 1;
        unsigned minimapCtrlTop : 1;
        unsigned battleState : 2;
        unsigned rewardMessage : 1;
        unsigned forceMap : 1;
        unsigned hideMap : 1;
        unsigned blitzMap : 1;
        unsigned drawMap : 1;
        unsigned ucRecovery : 1;
    } init;
} GameFlags;

/* The high nibble selects the scalar type. Bits 25..27 select the
 * base address. The low 24 bits are a byte displacement, even for arrays. */
enum AtelVarKind {
    ATEL_VAR_U8, ATEL_VAR_S8, ATEL_VAR_U16, ATEL_VAR_S16,
    ATEL_VAR_U32, ATEL_VAR_S32, ATEL_VAR_FLOAT, ATEL_VAR_BYTE7
};

enum AtelVarBank {
    ATEL_BANK_SAVE, ATEL_BANK_EXTERNAL, ATEL_BANK_OFFSETS,
    ATEL_BANK_LOCAL, ATEL_BANK_EMBEDDED, ATEL_BANK_REGISTERS, ATEL_BANK_SHARED
};

enum {
    ATEL_VAR_KIND_SHIFT = 28,
    ATEL_VAR_BANK_SHIFT = 25,
    ATEL_VAR_BANK_MASK = 7,
    ATEL_VAR_ADDRESS_MASK = 0x0FFFFFFF,
    ATEL_VAR_CLEAR_BANK = 0xF0FFFFFF, /* clear bits 24..27 after stripping the scalar type */
    ATEL_SAVE_VAR_BYTES = 0x1000
};

typedef struct AtelVarDescriptor {
    u32 operand;
    u16 count;     /* Total element count, including all rows. */
    u16 rowStride; /* Bytecode computes column + row * rowStride in elements. */
} AtelVarDescriptor;

/* All offsets are relative to the script blob. The event compiler shares
 * descriptor and constant tables across namespaces, with separate entry
 * and jump tables for each namespace. */
typedef struct ActorHdr {
    u8 type;
    u8 pad01;
    u16 varDescriptorCount;
    u16 intConstantCount;
    u16 floatConstantCount;
    u16 entryPointCount;
    u16 jumpTargetCount;
    u16 h0C, h0E;
    int localBytes;
    int varDescriptorsOffset;
    int intConstantsOffset;
    int floatConstantsOffset;
    int entryPointsOffset;
    int jumpTargetsOffset;
    int offsetTableOffset;
    int localsOffset;
    /* Event bank 4 starts after bytecode, aligned to 64 bytes.
     * Its initial values are stored in the script, including array data. */
    int embeddedDataOffset;
} ActorHdr;

enum {
    ATEL_SOUND_SLOTS = 16,
    ATEL_SOUND_SEGMENT = 1,
    ATEL_SOUND_ACTOR = 2,
    ATEL_SOUND_LISTEN_AT_ACTOR = 4,
    ATEL_SOUND_DISTANCE_XZ = 0x8000
};

/* Shared by ATEL sound slots, event resources and footstep playback. */
typedef struct Snd3dParam {
    u16 flags;
    u8 farVolume, nearVolume;
    float panScale;
    float volumeNear, volumeFar;
    float panNear, panFar;
} Snd3dParam;

typedef struct Snd3dWork {
    s32 sep;
    Snd3dParam *param;
    union {
        u16 actorId;
        struct {
            float start[3];
            float end[3];
        } pos;
    } source;
    u8 pan, volume;
    u8 pad22[2];
} Snd3dWork;

typedef struct AtelSoundRecord {
    Snd3dParam params;
    Snd3dWork work;
} AtelSoundRecord;

typedef struct AtelSoundTable {
    s32 count;
    AtelSoundRecord records[1];
} AtelSoundTable;

/* File headers consumed by the EE sound transfer routines. */
typedef struct SqsMusicHeader {
    u32 magic; /* "BGM " */
    u32 w04, w08, w0C;
    s32 size;
} SqsMusicHeader;

typedef struct SqsSeBlockHeader {
    char magic[8]; /* "SeBlock " */
    u32 w08;
    s32 size;
} SqsSeBlockHeader;

typedef struct SqsStreamStatus {
    int playbackIndex;
    int writeHalf;
    int blockIndex;
    int playbackAtWrite;
    int firstWord;
    int iopStatus;
    int missedHalf; /* Also addressed directly at g_SqsStraightStreamMissedHalf. */
} SqsStreamStatus;

typedef struct AtelSepHeader {
    s32 sizes[8]; /* Top two bits of the first size encode format flags. */
} AtelSepHeader;

typedef struct AtelTextEntry {
    u16 offset;
    u16 options;
    u16 secondaryOffset;
    u16 h06;
} AtelTextEntry;

typedef struct AtelDebugEntry {
    void *buffer;
    char *source;
    int size;
} AtelDebugEntry;

typedef struct AtelDbgWork {
    int count;
    AtelDebugEntry entries[8];
} AtelDbgWork;

typedef struct AtelEventHeader {
    char magic[4];
    int scriptOffset;
    int textOffset;
    int sepOffset;
    int transferOffset;
    int alternateTextOffset;
} AtelEventHeader;

/* Battle exit supplies the packed key to Atel_RequestBattleEndEntries. */
typedef struct AtelBattleEndSignal {
    s32 battleKey;
    u16 receiver;
    u16 entry;
    u32 w08, w0C; /* Both zero in the PAL event tables. */
} AtelBattleEndSignal;

typedef struct AtelBattleEndTable {
    u32 count;
    AtelBattleEndSignal signals[1];
} AtelBattleEndTable;

typedef struct ScrBlobQ {
    u32 codeBytes;
    int cameraOffset;
    int cameraEnd;
    int initOffset;
    int byteSize;
    u16 lineCount;
    u16 backgroundCount;
    u16 cameraActorId;
    u16 h1A;
    u16 eventLineCount;
    u16 saveArea; /* high bit selects a dictionary of area IDs */
    int sharedVarsOffset;
    int battleEndSignalsOffset;
    union {
        float value;
        s32 dictionaryOffset;
    } data28;
    int expansionOffset;
    int codeOffset;
    u16 namespaceCount;
    u16 actorCount;
    int actorOffsets[1];
} ScrBlobQ;

/* Each system event selects a level and an entry in the receiver's script.
 * A script can replace the default entry table in its own variable bank. */
enum { ATEL_SYSTEM_EVENT_COUNT = 8 };

typedef struct AtelSystemEntries {
    u16 entry[ATEL_SYSTEM_EVENT_COUNT];
} AtelSystemEntries;

enum AtelSystemRequestMode {
    ATEL_REQUIRE_FREE_LEVEL,
    ATEL_REQUIRE_FREE_ENTRY,
    ATEL_QUEUE_SIGNAL
};

typedef struct AtelSignalRequest {
    int sender;
    int receiver;
    int kind;
    int level;
    int entry;
} AtelSignalRequest;

/* Multi-bin controllers take the script location from the request. */
typedef struct AtelScriptSignal {
    AtelSignalRequest request;
    int controller;
    int bin;
    int index;
} AtelScriptSignal;

typedef struct AtelBasicInitInfo {
    int initialize;
    int id;
    int controller;
    int bin;
    int index;
    ActorHdr *hdr;
    ScrBlobQ *blob;
    int scriptFlags;
} AtelBasicInitInfo;

typedef struct AtelInteractionRange {
    float facingAngle;
    float radius;
} AtelInteractionRange;

typedef struct ActorState {
    float x, y, z;
    float speed;
    float px, py, pz;
    float halfHeight; /* Nonpositive disables vertical bounds. */
    float moveYaw;
    float movePitch;
    u16 targetActor;
    u8 pad2A[2];
    float interactionHalfHeight; /* Negative disables the height check. */
    /* The same three floats describe a character or a trigger shape. */
    union {
        struct { float pitch, yaw, roll; } rotation;
        AtelPosition lineEnd;
        struct { float halfWidth, yaw, halfDepth; } box;
    } pose;
    AtelInteractionRange interaction;
    float f44;
    float contactRadius;
    float f4C;
} ActorState;

/* Atel operand stack. Values and type tags use the same stack index. */
enum {
    ATEL_STACK_INTEGER = 1,
    ATEL_STACK_FLOAT = 2,
    ATEL_STACK_SLOTS = 20,
    /* The push handlers reject a depth of 19. */
    ATEL_STACK_LIMIT = ATEL_STACK_SLOTS - 1
};

/* Scripts also keep addresses on the stack, so an integer slot is as wide as a pointer. */
typedef union AtelStackValue {
    sptr integer;
    float real;
} AtelStackValue;

typedef struct ScriptCtx {
    int argc;
    AtelStackValue values[ATEL_STACK_SLOTS];
    u8 tag[ATEL_STACK_SLOTS];
} ScriptCtx;

/* Each binding keeps one 16-byte slot across invoke, poll and result.
 * Signal waits reuse it while the external operation is inactive. */
typedef struct AtelMessageState {
    s32 window;
    s16 selection;
    u16 count;
    s32 saved[2];
} AtelMessageState;

typedef union AtelOpState {
    struct { s32 v0, v1; } args;
    struct { s32 window, waitForClose; } close;
    struct { s32 worker, minLevel; } waitSignal;
    struct { u16 entry, actor, level; } signal;
    AtelMessageState message;
    struct { s32 screen; } battleMessage;
    struct { s32 screen; } screenShake;
    struct {
        union { s32 value; u16 id; } effect;
        s32 wait;
    } particle;
    struct { s32 character, phase; } characterLoad;
    struct { s32 flags; u8 *path; } movie;
    struct {
        s32 window, wait;
        u16 inventoryFull, phase;
        s32 equipment;
    } reward;
    struct {
        s32 window, wait;
        s32 character;
        u16 command, phase;
    } learn;
    struct {
        s32 phase;
        s32 dictionary;
        u16 slot;
        u8 port, mode;
        s8 result;
        u8 firstAttempt, retries, found;
    } card;
    struct { s32 phase, group, delay; } sound;
} AtelOpState;

enum AtelPollFlags {
    ATEL_POLL_DONE = 1,
    ATEL_POLL_CLEAR_FLAG_3 = 2,
    ATEL_POLL_CONTINUE = 4
};

typedef struct ActorBind {
    /* Four entries are reserved. Opcode 0x33 rejects a call at depth 3. */
    u32 returnOffsets[4];
    u16 callActors[4];
    char *pc;
    u8 b1C;
    s8 callDepth;
    u8 externalState;
    u8 waitKind;
    int intRegs[2];
    float floatReg;
    AtelOpState pending;
    u16 index;
    u16 bin;
    u16 controller;
    u8 pad42[2];
    ActorMovement *movement;
    ActorRotation *rotation;
} ActorBind;

typedef struct AtelSignalLink {
    struct AtelSignalLink *next;
    struct AtelSignalLink *prev;
} AtelSignalLink;

typedef struct AtelSignal {
    struct AtelSignal *next;
    struct AtelSignal *prev;
    u16 entry;
    u16 sender;
    union {
        u32 raw;
        struct { u16 receiver, flags; } half;
        struct { u8 pad[3], kind; } bytes;
        struct {
            unsigned receiver : 16;
            unsigned level : 4;
            unsigned state : 3;
            unsigned fresh : 1;
            unsigned kind : 8;
        } bits;
    } meta;
    u16 index;
    u16 bin;
    u16 controller;
} AtelSignal;

/* Free nodes use the same first two words as a queued signal. */
typedef union AtelSignalNode { AtelSignalLink link; AtelSignal signal; } AtelSignalNode;

enum {
    ATEL_CROSSING_TARGETS = 8,
    ATEL_SIGNAL_NODES = 16,
    ATEL_COMPACT_SIGNAL_NODES = 8,
    ATEL_CROSSING_UNUSED = 0xFFFF,
    ATEL_CROSSING_NONPOSITIVE = 0,
    ATEL_CROSSING_POSITIVE = 1,
    ATEL_CROSSING_UNSET = 3
};

/* A crossing updates the side before dispatching the target's script entry. */
typedef struct AtelCrossingTarget {
    u16 actorId;
    u16 signalEntry;
    u8 side;
    u8 pad5[3];
} AtelCrossingTarget;

typedef struct AtelExtraSignalPool {
    AtelCrossingTarget targets[ATEL_CROSSING_TARGETS];
    AtelSignalNode nodes[ATEL_SIGNAL_NODES];
} AtelExtraSignalPool;

enum { ATEL_ACTOR_SLOTS = 9, ATEL_COMPACT_SLOTS = 2 };

/* Types 5 and 6 have two bindings and reuse the rest of the work area. */
typedef union ActorWork {
    ActorBind bindings[ATEL_ACTOR_SLOTS];
    struct {
        ActorBind bindings[ATEL_COMPACT_SLOTS];
        AtelSignalNode signalNodes[ATEL_COMPACT_SIGNAL_NODES];
        ActorState position;
        u8 pad2D4[0x2E4 - 0x2D4];
        AtelExtraSignalPool *extraPool;
    } compact;
} ActorWork;

typedef struct ActorClipFlags { unsigned enabled : 1; unsigned mode : 1; unsigned rest : 30; } ActorClipFlags;

typedef union ActorAttachment {
    Chr *character;
    int value;
} ActorAttachment;

/* The menu uses the two attachment slots for weapon and armor. Script
 * accessors also address the character and binding arrays as four words. */
typedef struct ActorAttachments {
    union {
        ActorAttachment entries[4];
        struct {
            Chr *characters[2];
            int elementIds[2];
        } parts;
    } bindings;
    u16 modelIds[2];
    ActorClipFlags clipFlags[2];
} ActorAttachments;

enum { ATEL_INT_REGS = 4, ATEL_FLOAT_REGS = 10, ATEL_ACTOR_ARGS = 4 };

/* Type 1 actors clear these together. The script writes the four indexed
 * words in one opcode and accesses the last word independently. */
typedef struct ActorScriptValues {
    s32 args[ATEL_ACTOR_ARGS];
    s32 scalar;
} ActorScriptValues;

enum {
    ATEL_PARTICLE_SLOTS = 4,
    ATEL_PARTICLE_HAS_POSITION = 0x8000
};

/* The binding survives battle so AtelRecoverFPFromBattle can reattach the effect. */
typedef struct AtelParticleBinding {
    u16 idAndFlags;
    u16 target; /* Character attachment index or map/effect target ID. */
    AtelPosition position;
} AtelParticleBinding;

/* Binding 3 also stores an ID, but its target type is unknown. */
enum {
    ATEL_BIND_NONE = 0,
    ATEL_BIND_CHARACTER = 1,
    ATEL_BIND_CAMERA = 2,
    ATEL_BIND_GROUP = 4,
    ATEL_BIND_DOBJ = 5
};

/* Event actor link flags exchanged during battle entry and recovery. */
enum {
    ATEL_RELEASE_CHARACTER = 0x01,
    ATEL_RELEASE_MOTION_GROUPS = 0x02,
    ATEL_LINK_RELOAD_CHARACTER = 0x04,
    ATEL_RELEASE_ATTACHMENT_0 = 0x10,
    ATEL_RELEASE_ATTACHMENT_1 = 0x20,
    ATEL_LINK_RESTORE_HIDE = 0x40
};

/* System motion groups 0 and 2 have separate reload steps. */
enum {
    ATEL_SAVED_MGRP_0 = 1,
    ATEL_SAVED_MGRP_2 = 2
};

#define ATEL_PC_NONE 0xFFFFFFFFU

typedef struct Actor {
    /* 0x000 */ ActorHdr *hdr;
    /* 0x004 */ ScrBlobQ *blob;
    /* 0x008 */ int scriptFlags;
    /* 0x00C */ union {
        void *debugBuffers[8];
        struct {
            u8 pad0C[0xC];
            u16 h18;
        } fields;
    } data;
    /* 0x02C */ u16 signalEntry;
    /* 0x02E */ u16 id;
    /* 0x030 */ u16 h30;
    /* 0x032 */ u8 slotIdx;
    /* 0x033 */ u8 eventLinkFlags;
    /* 0x034 */ ActorFlagWord flags34;
    /* 0x038 */ union {
        s32 raw;
        struct {
            unsigned forcePosition : 1;
            unsigned b1 : 1;
            unsigned keepBattlePos : 1;
            unsigned keepBattleMotion : 1;
            unsigned bindEffect : 1;
            unsigned bindWalk : 1;
            unsigned bindBreath : 1;
            unsigned bindWater : 1;
            unsigned keepBattlePosParty : 1;
            unsigned removeElement0 : 1;
            unsigned removeElement1 : 1;
            unsigned keepResourceHidden : 1;
            unsigned forceShow : 1;
            unsigned pad : 19;
        } bits;
    } flags38;
    /* 0x03C */ int cameraHandle;
    /* 0x040 */ u32 boundPcId;
    /* 0x044 */ AtelSystemEntries *systemEntries;
    /* 0x048 */ int intRegs[ATEL_INT_REGS];
    /* 0x058 */ float floatRegs[ATEL_FLOAT_REGS];
    /* 0x080 */ struct {
        AtelSignal *first;
        AtelSignal *prev;
    } signals;
    /* 0x088 */ AtelSignalLink freeSignals;
    /* 0x090 */ AtelSignal *activeSignal;
    /* 0x094 */ float frameScale;
    /* 0x098 */ float frameAccumulator;
    /* 0x09C */ Chr *character;
    /* 0x0A0 */ s32 savedHideEvent; /* hide-event state saved by AtelEventRemoveForBattle */
    /* 0x0A4 */ Chr *savedCharacter;
    /* 0x0A8 */ u16 bindingId;
    /* 0x0AA */ u8 bindingType;
    /* 0x0AB */ u8 systemEventMask;
    /* 0x0AC */ union {
        u32 raw;
        struct { u16 lo, hi; } half;
        struct { s8 savedFieldMode; u8 bAD, bAE, soundId; } bytes;
        struct {
            unsigned pad0 : 16;
            unsigned controller : 4;
            unsigned bin : 4;
            unsigned pad24 : 8;
        } origin;
    } config;
    /* 0x0B0 */ s8 savedGravityMode;
    /* 0x0B1 */ u8 padB1[7];
    /* 0x0B8 */ char *localVars;
    /* 0x0BC */ u32 guideMapFlagsOverride;
    /* 0x0C0 */ u8 battleCharacterId;
    /* 0x0C1 */ u8 padC1[3];
    /* 0x0C4 */ ScriptCtx stack;
    /* 0x12C */ ActorWork work;
    /* 0x3D8 */ AtelSignalNode signalNodes[ATEL_SIGNAL_NODES];
    /* 0x558 */ ActorState position; /* position work of the other actor types */
    /* 0x5A8 */ u8 pad5A8[0x5B8 - 0x5A8];
    /* 0x5B8 */ ActorMovement movements[ATEL_ACTOR_SLOTS];
    /* 0x864 */ ActorRotation rotations[ATEL_ACTOR_SLOTS];
    /* 0xAC8 */ u8 padAC8[0xAE0 - 0xAC8];
    /* 0xAE0 */ ActorScriptValues scriptValues;
    /* 0xAF4 */ ActorAttachments attachments;
    /* 0xB10 */ s32 recoveryFlags;
    /* 0xB14 */ u16 attachmentMask;
    /* 0xB16 */ u16 movementDelayFrames;
    /* 0xB18 */ AtelParticleBinding particles[ATEL_PARTICLE_SLOTS];
} Actor;

typedef char *(*AtelVarResolver)(Actor *actor, u32 offset);

/* Each opcode group is indexed by the low twelve bits of the operation ID. */
typedef void (*AtelInvoke)(Actor *, AtelOpState *, ScriptCtx *);
typedef int (*AtelPoll)(Actor *, AtelOpState *);
typedef float (*AtelFloatResult)(Actor *, AtelOpState *, ScriptCtx *);
typedef sptr (*AtelIntResult)(Actor *, AtelOpState *, ScriptCtx *);

typedef struct AtelOperation {
    AtelInvoke invoke;
    AtelPoll poll;
    AtelFloatResult floatResult;
    AtelIntResult intResult;
} AtelOperation;

/* Script-side window settings. The low nibble of options counts input
 * digits and the high byte counts choices (AtelSetUpMesWin). */
typedef struct AtelMessageWindow {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ s16 width;
    /* 0x06 */ s16 height;
    /* 0x08 */ char *message;
    /* 0x0C */ char *alternateMessage;
    /* 0x10 */ union { u32 w; u8 c[4]; } col;
    /* 0x14 */ u16 status;
    /* 0x16 */ u16 options;
    /* 0x18 */ int messageType;
    /* 0x1C */ u8 alignment;
    /* 0x1D */ u8 flags;
    /* 0x1E */ s8 initialChoice;
    /* 0x1F */ s8 cancelChoice;
    /* 0x20 */ s8 mode;
    /* 0x21 */ s8 requiredChoices;
    /* 0x22 */ u8 initialDigit;
    /* 0x23 */ u8 cancelDigit;
    /* 0x24 */ int initialValue;
#ifndef FFX_ATEL_SHORT_WINDOW
    /* 0x28 */ int extraTypeFlags;
#endif
} AtelMessageWindow;

typedef struct CamInfo {
    s16 mapIndex;
    u8 pad2[4];
    s16 entrance;
    float yaw;
    float x, y, z;
    u8 pad18[8];
} CamInfo;

typedef struct Pair32 {
    sptr w0; /* address of a script variable or 0 */
    s32 w4;
} Pair32;

typedef void (*AtelExecHook)(Actor *, ActorBind *);
/* Opcode 0x40 replaces the saved byte until the breakpoint is cleared. */
typedef struct AtelBreakpoint {
    int key;
    int subkey;
    char *address;
    u8 padC[2];
    u8 savedOpcode;
    u8 resume;
} AtelBreakpoint;
typedef union OpShapeTex0 {
    s64 value;
    u32 words[2];
} OpShapeTex0;

typedef struct OpShapePacket {
    u16 flags;
    s16 count;
    s32 attrOffset;
    u8 pad08[8];
    OpShapeTex0 tex0;
    u8 pad18[8];
    s16 vertices[0];
} OpShapePacket;

/* Frame offsets count bytes from the start of the animation. */
static inline OpShapePacket *shapePacketAt(void *animation, s32 offset)
{
    return (OpShapePacket *)((u8 *)animation + offset);
}

/* Flag 0x20 selects the explicit ordering-table index instead of packet depth. */
typedef struct __attribute__((aligned(8))) ShapeParams {
    s16 p0, p1;
    s16 otIndex;
    s16 depthBias;
} ShapeParams;

/* Shared by ATEL, animated effects and particle trails. */
typedef struct ShapeDrawParams {
    u16 field00;
    u16 flags;
    u32 color; /* red, green, blue, alpha; see SHAPE_RGBA */
    ShapeParams params;
    void *matrix;
    void *packet;
    u8 field18;
    u8 pad19[3];
    void *secondMatrix;
} ShapeDrawParams;

/* The four colour channels of a ShapeDrawParams, as bytes. */
#define SHAPE_RGBA(draw) ((u8 *)&(draw).color)

/* Standalone callers and particle players reserve a trailing quadword. */
typedef struct ShapeDrawWork {
    ShapeDrawParams draw;
    u8 pad20[16];
} ShapeDrawWork;

typedef struct RcefAnimation {
    u32 flags;
    ShapeAnimation *animation;
    u8 pad08[8];
    ShapeDrawParams draw;
    u8 pad30[16];
    s16 elapsed;
    s16 frame;
    s16 step;
    u8 pad46[2];
    void *matrix;
    float *color;
    float transformed[16];
} RcefAnimation;

/* Byte offsets are relative to the bank. Zero denotes an absent effect.
   Each effect starts with two channel lengths followed by packed keys. */
typedef struct AtelRumbleBank {
    s32 offsets[64];
} AtelRumbleBank;

typedef struct AtelRumbleEffect {
    u16 lengths[2];
} AtelRumbleEffect;

typedef struct AtelRumbleKey {
    u8 strength;
    u8 duration;
} AtelRumbleKey;

struct EvGameState;
typedef void (*AtelCtrlHook)(struct EvGameState *);

/* Samples of the controlled actor used for movement and encounter distance. */
typedef struct AtelActorMotion {
    float current[4];
    float previous[4];
} AtelActorMotion;

typedef struct EvGameState {
    GameFlags flags;
    u16 femaleLoveGain, maleLoveGain;
    u8 debugMode, pad09;
    u16 controlledActorId, actorCount, savedActorId;
    u16 namespaceCount, h12, lineCount, backgroundCount, eventLineCount, controllerId;
    u8 *actorWork;
    Actor *(*getActor)(int id);
    int actorWorkSize;
    void (*onOpcode)(int id, u32 op);
    union AtelSaveVars *saveVars;
    char *externalVars;
    AtelTextEntry *messages;
#ifndef FFX_TARGET_JP
    AtelTextEntry *alternateMessages;
    u8 pad3C[8];
#endif
    AtelRumbleBank *rumbleBank;
    ScrBlobQ *script;
    AtelCtrlHook onEvent;
    AtelCtrlHook onInit;
    AtelVarResolver resolveLocal;
    AtelExecHook beforeExec;
    AtelExecHook afterExec;
    int (*allowSignal)(void);
    AtelBreakpoint breakpoints[4];
    struct {
        unsigned b0 : 8;
        unsigned b1 : 8;
        u8 pad[6];
    } subA4[32];
    Pair32 pairs1A4[8];
    u8 interactionActive, pad1E5, interactionEvent, lastLoveParamId;
    u16 interactionActorId;
    u8 ucRecoveryFrames, pad1EB;
    /* Lines and boxes rank by squared radius, characters by squared distance. */
    float interactionScore;
    float interactionRadiusBonus;
    u32 activeFrames;
    ScrBlobQ **scripts;
    s32 *scriptFlags;
    int w200;
    AtelSepHeader *sepHeader;
    float cameraWaterLevel;
    int initPass;
    union {
        s32 w;
        struct {
            unsigned encounters : 1;
            unsigned jumpPending : 1;
            unsigned pauseRequested : 1;
            unsigned pauseEnabled : 1;
            unsigned inputReady : 1;
            unsigned b5 : 1;
            unsigned resetEnabled : 1;
            unsigned pad : 25;
        } b;
    } eventFlags;
    s32 voiceWait; /* frames, negative: SndCalcVoiceWait decides */
    AtelActorMotion motion;
} EvGameState;
extern EvGameState *g_AtelCurCtrlWork;

/* Each queue reserves its last slot for a null callback. */
enum {
    ATEL_QUEUE_COUNT = 2,
    ATEL_QUEUE_CAPACITY = 15,
    ATEL_QUEUE_SLOTS = ATEL_QUEUE_CAPACITY + 1,
    ATEL_CALLBACK_NAME_BYTES = 8
};

/* Queue callbacks update their state in place and return nonzero when done. */
typedef int (*AtelQueueCallback)(int *state);
typedef struct AtelCallbackEntry {
    AtelQueueCallback fn;
    int state;
    char name[ATEL_CALLBACK_NAME_BYTES];
} AtelCallbackEntry;

typedef struct AtelCallbackQueue {
    AtelCallbackEntry entries[ATEL_QUEUE_SLOTS];
} AtelCallbackQueue;

/* An operand holds a variable ID until the VM resolves it in place. */
typedef union AtelVarRef {
    int id;
    void *address;
    float *real;
    int *integer;
    char *text;
    char **strings;
} AtelVarRef;

typedef struct T6_LtPt { s16 x; s16 y; s16 z; } T6_LtPt;

/* Transform callbacks copy XY as a pair and leave W untouched. */
typedef struct ScriptTranslation {
    s64 xy;
    float z, w;
} ScriptTranslation;

typedef union ScriptPosition {
    Vec4 vector;
    ScriptTranslation paired;
} ScriptPosition;

/* Property slots start at offset 0xA0 from the script object. */
struct ScriptWork {
    struct ScriptWork *next;
    struct ScriptWork *user;    /* script that spawned this object */
    struct T6_PrCls *cls;
    s32 frameTime;              /* advances by 0x1000 per unpaused frame */
    Vec4 matrix[3];             /* basis vectors of the local transform */
    ScriptPosition position;    /* 0x40: translation of the local transform */
    float screenMatrix[4][4];   /* matrix times the view and screen matrices */
    T6_LtPt *pts;               /* 0x90: optional point table override */
    void *normals;              /* 0x94: optional normal table override */
    u8 pad98[8];
    char data[0];               /* variable-length work area */
};

#endif /* FFX_TYPES_ATEL_H */
