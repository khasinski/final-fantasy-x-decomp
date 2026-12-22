#ifndef FFX_TYPES_PARTICLE_H
#define FFX_TYPES_PARTICLE_H

/* The renderer indexes the color history by particle age. */
typedef struct Particle {   /* 0xA0 bytes */
    u32 flags;              /* bit 0: alive */
    u16 time, frame;
    u32 age;
    u8 padC[4];
    Vec4 position;
    Vec4 vel;
    Vec4 scale;
    Vec4 scaleStep;
    Vec4 rotation;
    float transform[4][4];
} Particle;

typedef struct ParticleExt { /* 0xB0 bytes, with per-particle acceleration */
    u32 flags;
    u16 time, frame;
    u32 age;
    u8 padC[4];
    Vec4 position;
    Vec4 vel;
    Vec4 acceleration;
    Vec4 scale;
    Vec4 scaleStep;
    Vec4 rotation;
    float transform[4][4];
} ParticleExt;

typedef struct ParticleFrameCursor {
    u16 elapsed;
    union { u16 word; u8 index; } frame;
} ParticleFrameCursor;

/* DEBT(TYPE): the speed load must alias float stores for the original schedule. */
typedef union ParticleSpeed {
    u16 h;
    float f;
} ParticleSpeed;

typedef struct ParticleTransform {
    Vec4 translation;
    Vec4 scale;
    u8 mode;
    u8 flipMask;
} ParticleTransform;

/* Slot zero of the trail renderers combines the point ring and frame clock. */
typedef struct ParticleTrail {
    u8 count;
    u8 cur;
    u16 time;
    u16 frame;
    u8 pad06[10];
    Vec4 points[0];
} ParticleTrail;

typedef struct ParticleTrailKey {
    u8 pad00[4];
    u32 id;
    u16 rate;
    u8 pad0A[6];
    s16 color[4];
    float endScale;
    float spacing;
    u16 copies;
    u8 flag800, flag400, secondMatrix;
} ParticleTrailKey;

typedef struct ParticleGradientKey {
    u8 pad00[4];
    u32 id;
    u16 rate;
    u8 pad0A[2];
    float startScale, endScale;
    u8 startColor[4], endColor[4];
    float spacing;
    u16 copies;
    u8 drawFirst;
    u8 flag800, flag400, secondMatrix;
} ParticleGradientKey;

typedef struct ParticleDrawKey {
    u8 burst, interval;
    u8 flag800, flag400, secondMatrix;
    u8 pad5[11];
    ParticleTransform local;
} ParticleDrawKey;

typedef struct PtEmitter {
    u32 frame, id;
    int count;
    ParticleSpeed speed;
    float spread[4];
    u8 spreadMode;
    u8 pad21[0x1F];
    Vec4 velocity;
    float velocityRange[4];
    Vec4 acceleration;
    Vec4 scale;
    float scaleRange[4];
    Vec4 scaleStep, scaleAccel;
    float rotationRange[4];
    ParticleDrawKey draw;
} PtEmitter;

typedef struct PtEmitterB {
    u32 frame, id;
    int count;
    ParticleSpeed speed;
    float spread[4];
    u8 spreadMode;
    u8 pad21[0xF];
    Vec4 velocity;
    float velocityRange[4];
    Vec4 acceleration;
    Vec4 scale;
    float scaleRange[4];
    Vec4 scaleStep, scaleAccel;
    float rotationRange[4];
    ParticleDrawKey draw;
} PtEmitterB;

/* Four halfword channels recorded per age and scaled by the draw callback. */
typedef struct ParticleColor16 {
    u16 channel[4];
} ParticleColor16;

typedef struct T6_PSysW {
    Vec4 matrix[4];
    Particle *parts;            /* 0xA0-byte particles, flag word first */
    void *aux;
    int delay;
    u32 next;
    ParticleColor16 *colors;
    u32 nrec;
    int done;
} T6_PSysW, PtOwner;

typedef struct T6_PSysB {
    Vec4 matrix[4];
    Particle *parts;
    int delay;
    u32 next;
    ParticleColor16 *colors;
    u32 nrec;
    int done;
} T6_PSysB, PtOwnerB;

/* Each allocation has a 16-byte header. The last block is a used sentinel. */
typedef struct HBlk {
    struct HBlk *next;
    struct HBlk *prev;
    int used;
    int pad;
} HBlk;

typedef struct HHead {
    HBlk *cur;
    HBlk *first;
    HBlk *last;
    int used;
} HHead;

typedef struct HeapMgr {
    HHead main;
    HHead sub;
    struct T6_LtRes *res;
    DISC_WORD(ShapeAnimation) *tbl;
    struct T6_LtGrp *grp;
} HeapMgr;

typedef struct {
    ParticleFrameCursor cursor;
    float fraction;
} KeLnsItem;

/* Position is relative to the sphere center. The intersection parameter
   is measured in units of one displacement vector. */
typedef struct BallLine {
    Vec4 origin;
    Vec4 displacement;
    float radius;
    float t;
} __attribute__((aligned(16))) BallLine;

typedef struct ParticleModelMatrix {
    Vec4 basis[3];
    float x, y, z, w;
} ParticleModelMatrix;

typedef struct ParticleLensWork {
    Vec4 transform[4];
    union {
        Vec4 rows[4];
        struct {
            Vec4 axes[3];
            float x, y, z, intensity;
        } offset;
    } basis;
    float position[3];
    u8 phase;
    u8 intervalMinusOne;
    u8 rangeBias;
    u8 directional;
    /* KeVu0CopyVecXYZ replaces xyz and preserves the angular limit in W. */
    struct {
        float xyz[3];
        float angularLimit;
    } direction;
    u8 padA0[4];
    float distanceXY;
    float range;
    float attenuation;
} ParticleLensWork;

typedef struct ParticleLensUpdate {
    ParticleLensWork *work;
    Vec4 *position;
    Vec4 *view;
    void *projection;
} ParticleLensUpdate;

typedef struct {
    ParticleLensWork *lens;
    DISC_WORD(ShapeAnimation) *anim;
    u8 count;
    u8 flags;
    s16 spacing;
    s16 start;
    u8 invertAlpha;
    u8 padF;
    KeLnsItem items[0];
} KeLnsSlot;

typedef struct AttachWork {
    ParticleLensWork *lens;
    DISC_WORD(ShapeAnimation) *anim;
    ParticleFrameCursor cursor;
    u16 hC;
    u8 bE;
} AttachWork;

typedef union ParticleDrawColor {
    u32 word;
    u8 channel[4];
} ParticleDrawColor;

typedef struct ParticleAttachDraw {
    AttachWork *work;
    ParticleDrawColor color;
    void *matrix;
    float scale;
    float *axisScale;
} ParticleAttachDraw;

typedef struct ParticleLineDraw {
    KeLnsSlot *slot;
    ParticleDrawColor color;
    void *matrix;
    float scale;
    float length;
    float *axisScale;
} ParticleLineDraw;

typedef struct ParticleTimedDraw {
    AttachWork *work;
    ParticleDrawColor color;
    void *matrix;
    float scale;
    u16 duration;
    u16 mode; /* fade duration or two per-axis scale modes */
    float *axisScale;
} ParticleTimedDraw;

typedef struct ParticleAttachMessage {
    ScriptMsg animation;
    u8 color[4];
    float scale;
} ParticleAttachMessage;

typedef struct ParticleTimedMessage {
    ParticleAttachMessage draw;
    u16 duration;
    u16 mode;
} ParticleTimedMessage;

typedef struct ParticleLineMessage {
    ParticleAttachMessage draw;
    u16 start;
    u16 spacing;
    u16 length;
    u8 seed;
    u8 invertAlpha;
} ParticleLineMessage;

/* Offsets are relative to ScriptWork.data. Readers use the first live
 * object of the class. Spawn events write into the newly created child. */
typedef struct ScriptWorkRef {
    u32 classIndex;
    s32 offset;
} ScriptWorkRef;

/* The random callbacks test a mask. Timed callbacks reload a countdown. */
typedef union ParticleEmissionGate {
    u8 randomMask;
    u8 interval;
} ParticleEmissionGate;

typedef struct ParticlePointBurst {
    u8 count;
    ParticleEmissionGate gate;
    u8 randomOrder;
} ParticlePointBurst;

typedef struct ParticleTimedPoints {
    u16 nextPoint;
    u8 remaining;
} ParticleTimedPoints;

/* Both point arrays use the vertex index from the position group. */
typedef struct ParticlePairedPointKey {
    s32 frame;
    s16 positionGroup;
    s16 directionGroup;
    ParticlePointBurst burst;
    u8 pad0B;
    ScriptWorkRef position;
    ScriptWorkRef direction;
} ParticlePairedPointKey;

typedef struct ParticleDirectionKey {
    s32 frame;
    s16 groupIndex;
    u8 pad6[2];
    float scale;
    ParticlePointBurst burst;
    u8 padF;
    ScriptWorkRef position;
    ScriptWorkRef direction;
} ParticleDirectionKey;

typedef struct ParticleOrientationKey {
    s32 frame;
    s16 groupIndex;
    ParticlePointBurst burst;
    u8 pad9[3];
    ScriptWorkRef position;
    ScriptWorkRef orientation;
} ParticleOrientationKey;

typedef struct ParticleNormalKey {
    s32 frame;
    s16 groupIndex;
    s16 pad06;
    float scale;
    ParticlePointBurst burst;
    u8 pad0F;
    ScriptWorkRef position;
    ScriptWorkRef direction;
    ScriptWorkRef normal;
} ParticleNormalKey;

/* The selected point callback determines the event layout. The orientation
 * key has no scale word, so its burst and destination fields occur earlier. */
typedef union ParticlePointEvent {
    ParticleDirectionKey direction;
    ParticleOrientationKey orientation;
    ParticleNormalKey normal;
} ParticlePointEvent;

typedef struct ParticleHomingKey {
    s32 frameTime;
    float blend;
    ScriptWorkRef target;
} ParticleHomingKey;

typedef struct ParticlePullFieldKey {
    s32 frameTime;
    float radius;
    float strength;
} ParticlePullFieldKey;

typedef struct ParticlePullKey {
    s32 frameTime;
    ScriptWorkRef target;
} ParticlePullKey;

typedef struct ParticleSphereKey {
    s32 frameTime;
    float radius;
} ParticleSphereKey;

typedef struct ParticlePositionMessage {
    int frameTime;
    u8 pad4[0xC];
    float x, y, z;
} ParticlePositionMessage;

typedef struct ParticleInterpolateKey {
    u8 pad0[4];
    u8 count;
    u8 pad5[3];
    ScriptWorkRef position;
    u32 w10;
} ParticleInterpolateKey;

typedef struct HalfBox { short pad; short v2; } HalfBox;

typedef struct PtrHolderC { int pad[3]; HalfBox *pC; } PtrHolderC;

#endif /* FFX_TYPES_PARTICLE_H */
