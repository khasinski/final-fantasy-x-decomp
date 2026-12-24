#ifndef FFX_09431_TOTAL_ANNIHILATION_H
#define FFX_09431_TOTAL_ANNIHILATION_H

#include "ffx/oef2.h"
#include "ego_objects.h"
#include "ego_tgts.h"
#include "position_trail.h"
#include "ffx/shape_animation.h"

/* Objects of Total Annihilation. */

/* Free list of equal nodes, see include/ffx/types_op.h. */
struct Pool {
    u8 count, size;
    u16 stride;
    void *free;
    int pad[2];
};

/* EgoRing with points: a ring buffer that forgets its oldest entries. */
typedef struct {
    EgoNode node;
    void *points;
    u16 capacity, stride;       /* 0x20 */
    u16 index, count, cursor;   /* 0x24 next entry to write, entries in use, oldest entry */
} PointRing;

/* The entries in use, oldest first. They continue in the second span where the buffer wraps. */
typedef struct {
    PointRing *ring;
    u16 count[2];
    EgoFloat4 *points[2];
} PointSpans;

/* Room for new entries. */
typedef struct {
    PointRing *ring;
    u16 requested;
    u16 count[2];
    EgoFloat4 *points[2];
} PointReservation;

/* Emitter of a laser: it moves over the ground and leaves its points in a ring buffer. */
typedef struct EgoLzrMv {
    PointRing ring;
    EgoFloat4 position;         /* 0x30 */
    EgoFloat4 velocity;         /* 0x40 */
    EgoInt4 rotation;           /* 0x50 */
    EgoInt4 spin;               /* 0x60 */
    void *source;               /* 0x70 EgoStdMat; of one type with the points, as the order in EgoLzrMv_init shows */
    float alpha;                /* 0x74 opacity of the next points */
    u32 w78;
    u16 h7C, active;            /* 0x7C */
    u16 enabled, h82;           /* 0x80 */
} EgoLzrMv;

/* Beam that is drawn along the points of an emitter, with sprites that fly off it. */
typedef struct EgoLzr {
    EgoNode node;
    u8 pad1C[4];
    EgoFloat4 offsets[48];      /* 0x20 from the point of the beam; w = scale */
    SpriteFrameCursor animation[48]; /* 0x320 */
    EgoLzrMv *emitter;          /* 0x3E0 */
    float f3E4;
    float opacity;              /* 0x3E8 */
    u8 spriteCount;             /* 0x3EC */
    ShapeAnimation *sprite;     /* 0x3F0 */
    u32 center, edge;           /* 0x3F4 colors of the ribbon */
    int placedCount;            /* 0x3FC sprites that have their offset already */
} EgoLzr;

/* Point where the beam meets the ground. */
typedef struct EgoLinePos {
    EgoVec position;
    EgoLzrMv *emitter;          /* 0x30 */
    int w34;
    u8 pad38[0x58];
} EgoLinePos;

/* Arguments of EgoLzrMv_init, EgoLzr_init, EgoLinePos_init and EgoLzrMv_get_ground_point. */
typedef struct {
    EgoLzrMv *emitter;
    EgoNode *parent;
    EgoFloat4 *points;
    u16 capacity, stride;
    EgoStdMat *source;
} EgoLzrMvInit;

typedef struct {
    EgoLzr *beam;
    EgoNode *parent;
    EgoLzrMv *emitter;
    ShapeAnimation *sprite;
} EgoLzrInit;

typedef struct {
    EgoLinePos *position;
    EgoNode *parent;
    EgoLzrMv *emitter;
} EgoLinePosInit;

typedef struct {
    EgoLzrMv *emitter;
    EgoFloat4 *out;
} EgoLzrMvQuery;

/* Lightning from the point of the beam to the target. */
typedef struct {
    EgoTask task;
    u32 state;                  /* 0x18; bit 13: finished */
    int timer;                  /* 0x1C */
    struct Pool pool;                  /* 0x20 */
    u8 particles[0x30A0];
    EgoVec scale;               /* 0x30D0 */
    EgoIVec rotation;           /* 0x3100 */
    EgoStdMat mat;              /* 0x3130 */
    SceneTranslation origin;    /* 0x3280 */
    ParticleNode path;          /* 0x32D0 */
    u8 pad3328[8];
    LinkedEffectNode end;       /* 0x3330 */
    EgoNdPart part;             /* 0x3380 */
} LaserArc;

typedef struct {
    EgoTask task;
    u32 state;                  /* 0x18 */
    int timer;                  /* 0x1C */
    int fadeTimer;              /* 0x20 */
    u8 pad24[0x1C];
    EgoFloat4 points[64];       /* 0x40 */
    EgoVec scale;               /* 0x440 */
    EgoStdMat mat;              /* 0x470 */
    EgoNdPart part;             /* 0x5C0 */
    EgoLzrMv emitter;           /* 0x6C0 */
    EgoLzr beam;                /* 0x750 */
    EgoLinePos hit;             /* 0xB50 */
    LaserArc arc;               /* 0xBE0 */
} Laser;

/* Entry of a target group, seen from the start of the group: the EgoChr begins at 0x20.
 * DEBT(TYPE): targets->chrs[i].id gives the original code when the vectors of EgoChr are aligned to 16 bytes (P5Vec of
 * effect_character.h is not). Without that the compiler adds the offset of the member before that of the index. */
typedef struct {
    u8 pad00[0x20];
    EgoChr chr;
} LaserTarget;

#define LASER_TARGET(group, index) ((LaserTarget *)((u8 *)(group) + (index) * sizeof(EgoChr)))

/* Bolt that strikes one target, or all of them. */
typedef struct {
    EgoTask task;
    u32 state;                  /* 0x18; 0x2000: free */
    int hitAll;                 /* 0x1C */
    int timer;                  /* 0x20 */
    int direction;              /* 0x24 */
    EgoChr *target;             /* 0x28 */
    EgoTgts *targets;      /* 0x2C */
    struct Pool pool;           /* 0x30 */
    u8 particles[0x650];
    EgoVec position;            /* 0x690 */
    EgoVec scale;               /* 0x6C0 */
    EgoVec hitPos;              /* 0x6F0 */
    EgoVec hitScale;            /* 0x720 */
    EgoIVec rotation;           /* 0x750 */
    EgoStdMat mat;              /* 0x780 */
    EgoStdMat hitMat;           /* 0x8D0 */
    EgoNdPart part;             /* 0xA20 */
    EgoNdPart hitPart;          /* 0xB20 */
    ParticleNode path;          /* 0xC20 */
    u8 padC78[8];
} Bolt;

/* Volley of bolts from both sides of the caster. */
typedef struct {
    EgoTask task;
    u32 state;                  /* 0x18 */
    int wait;                   /* 0x1C frames until the next bolt */
    int remaining;              /* 0x20 frames until the end */
    int sequence;               /* 0x24 */
    int finalPending;           /* 0x28 the bolt that strikes all targets is still to come */
    EgoChr *caster;             /* 0x2C */
    EgoTgts *targets;      /* 0x30 */
    u8 pad34[0x0C];
    Bolt bolts[8];              /* 0x40 */
    EgoIVec sideRot[2];         /* 0x6440 */
    EgoIVec rotation;           /* 0x64A0 */
    EgoVec sideScale[2];        /* 0x64D0 */
    EgoVec sidePos[2];          /* 0x6530 */
    EgoVec targetPos[3];        /* 0x6590 */
    EgoStdMat sideMat[2];       /* 0x6620 */
    EgoStdMat mat;              /* 0x68C0 */
    EgoNdPart sidePart[2];      /* 0x6A10 */
    LinkedEffectNode ends[3];   /* 0x6C10 */
} BoltVolley;

/* Matrix of an object that moves with `velocity`. */
typedef struct EgoMovMat {
    EgoStdMat base;
    float roll;                 /* 0x150 */
    EgoVec *velocity;           /* 0x154 */
} EgoMovMat;

typedef struct {
    EgoTask task;
    u32 state;                  /* 0x18; 0x2000: free */
    int timer;                  /* 0x1C */
    int side;                   /* 0x20 -1 or 1 */
    float speed;                /* 0x24 */
    float turn;                 /* 0x28 */
    EgoChr *target;             /* 0x2C */
    EgoShake *shake;            /* 0x30 */
    EgoFloat4 targetPos;        /* 0x40 */
    EgoVec position;            /* 0x50 */
    EgoVec scale;               /* 0x80 */
    EgoVec velocity;            /* 0xB0 added to the position */
    EgoVec acceleration;        /* 0xE0 added to the velocity */
    EgoIVec rotation;           /* 0x110 */
    EgoIVec spin;               /* 0x140 added to the rotation */
    EgoStdMat mat;              /* 0x170 */
    EgoMovMat movMat;           /* 0x2C0 */
    EgoNdPart part;             /* 0x420 */
    EgoOmd mesh;                /* 0x520 */
    PositionTrail trail;        /* 0x550 */
} Missile;

typedef struct {
    EgoTask task;
    u32 state;                  /* 0x18 */
    int wait;                   /* 0x1C frames until the next missile */
    int remaining;              /* 0x20 */
    int sequence;               /* 0x24 */
    int pending;                /* 0x28 missiles that are chosen by damage */
    int weights[3];             /* 0x2C pending for each target */
    float probs[3];             /* 0x38 */
    EgoChr *caster;             /* 0x44 */
    EgoTgts *targets;      /* 0x48 */
    EgoShake *shake;            /* 0x4C */
    EgoFloat4 position;         /* 0x50 */
    Missile missiles[16];       /* 0x60 */
    EgoIVec rotation;           /* 0x8A60 */
    EgoBonePos bonePos;         /* 0x8A90 */
    EgoStdMat mat;              /* 0x8AE0 */
    EgoSe se;                   /* 0x8C30 */
} Barrage;

/* Shows the damage of the missiles one after another, on the targets by turns. */
typedef struct {
    EgoTask task;
    u32 state;                  /* 0x18 */
    int timer;                  /* 0x1C */
    int interval;               /* 0x20 */
    int pending;                /* 0x24 */
    int weights[3];             /* 0x28 pending for each target */
    float probs[3];             /* 0x34 */
    EgoTgts *targets;      /* 0x40 */
} DamageSequence;

/* Both lasers and the three charges in front of the caster. */
typedef struct {
    EgoTask task;
    u32 state;                  /* 0x18 */
    int timer;                  /* 0x1C */
    int index;                  /* 0x20 charge that comes next */
    EgoShake *shake;            /* 0x24 */
    EgoTgts *targets;      /* 0x28 */
    EgoVec position;            /* 0x30 */
    EgoVec chargePos[3];        /* 0x60 */
    EgoVec chargeScale[3];      /* 0xF0 */
    EgoIVec rotation;           /* 0x180 */
    EgoIVec turn;               /* 0x1B0 */
    EgoStdMat mat;              /* 0x1E0 */
    EgoStdMat chargeMat[3];     /* 0x330 */
    EgoBoneMat bone;            /* 0x720 */
    EgoNdPart chargePart[3];    /* 0x880 */
    EgoSe se;                   /* 0xB80 */
    Laser lasers[2];            /* 0xBC0 */
} DualLaser;

extern struct Oef2Hdr *g_effect_oef2;
extern ParticlePathTiming g_bolt_path_params;
extern int g_damage_motion_kinds[2];
extern float g_bolt_side_offset_x[2];
extern int g_bolt_side_roll[2];
extern ParticlePathTiming g_arc_path_params;
extern int g_laser_burst_delay_frames[3];
extern float g_laser_burst_offset_x[3];
extern s32 g_caster_id;                  /* battle id of the caster */
extern EgoVec g_root_pos;               /* origin */
extern EgoVec g_ego_unit_scale;               /* scale 1 */
extern EgoIVec g_root_rot;              /* rotation 0 */
extern EgoStdMat g_root_mat;            /* world */
extern EgoTaskTag g_task_tag;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;
extern struct HeapMgr g_particle_heap_mgr;
extern EgoPartRes *g_particle_cfg;

extern void EgoLzrMv_init(EgoLzrMvInit *);
extern void EgoLzr_init(EgoLzrInit *);
extern void EgoLinePos_init(EgoLinePosInit *);
extern void EgoLzrMv_detach(void *);
extern void EgoLzrMv_free(void *);
extern void EgoLzr_detach(void *);
extern void EgoLzr_free(void *);
extern void EgoLinePos_detach(void *);
extern void EgoLinePos_free(void *);

static __inline__ void ego_lzr_mv_init(EgoLzrMv *emitter, EgoNode *parent, EgoFloat4 *points, u16 capacity, u16 stride,
                                       EgoStdMat *source)
{
    EgoLzrMvInit m;
    m.emitter = emitter;
    m.parent = parent;
    m.points = points;
    m.capacity = capacity;
    m.stride = stride;
    m.source = source;
    EgoLzrMv_init(&m);
}

static __inline__ void ego_lzr_init(EgoLzr *beam, EgoNode *parent, EgoLzrMv *emitter, ShapeAnimation *sprite)
{
    EgoLzrInit m;
    m.beam = beam;
    m.parent = parent;
    m.emitter = emitter;
    m.sprite = sprite;
    EgoLzr_init(&m);
}

static __inline__ void ego_line_pos_init(EgoLinePos *position, EgoNode *parent, EgoLzrMv *emitter)
{
    EgoLinePosInit m;
    m.position = position;
    m.parent = parent;
    m.emitter = emitter;
    EgoLinePos_init(&m);
}

static __inline__ void ego_line_pos_detach(EgoLinePos *position)
{
    EgoLinePos *m = position;
    EgoLinePos_detach(&m);
}

static __inline__ void ego_line_pos_free(EgoLinePos *position)
{
    EgoLinePos *m = position;
    EgoLinePos_free(&m);
}

static __inline__ void ego_lzr_detach(EgoLzr *beam)
{
    EgoLzr *m = beam;
    EgoLzr_detach(&m);
}

static __inline__ void ego_lzr_free(EgoLzr *beam)
{
    EgoLzr *m = beam;
    EgoLzr_free(&m);
}

static __inline__ void ego_lzr_mv_detach(EgoLzrMv *emitter)
{
    EgoLzrMv *m = emitter;
    EgoLzrMv_detach(&m);
}

static __inline__ void ego_lzr_mv_free(EgoLzrMv *emitter)
{
    EgoLzrMv *m = emitter;
    EgoLzrMv_free(&m);
}

extern void EgoAddVec_init(void *);
extern void EgoMovMat_init(void *);
extern void EgoAddVec_detach_thunk(void *);
extern void EgoAddVec_free(void *);
extern void EgoAddIVec_detach_thunk(void *);
extern void EgoAddIVec_free_thunk(void *);
extern void EgoMovMat_detach(void *);
extern void EgoMovMat_free(void *);

/* The vector is added to `target` in every frame. (Structures for one pointer too: the order of the stores shows it.) */
static __inline__ void ego_add_vec_init(EgoVec *vec, EgoVec *target)
{
    struct { EgoVec *vec, *target; } m;
    m.vec = vec;
    m.target = target;
    EgoAddVec_init(&m);
}

static __inline__ void ego_mov_mat_init(EgoMovMat *mat, EgoNode *parent, EgoVec *position, EgoVec *velocity)
{
    struct { EgoMovMat *mat; EgoNode *parent; EgoVec *position, *velocity; } m;
    m.mat = mat;
    m.parent = parent;
    m.position = position;
    m.velocity = velocity;
    EgoMovMat_init(&m);
}

static __inline__ void ego_add_vec_detach(EgoVec *vec)
{
    struct { EgoVec *vec; } m;
    m.vec = vec;
    EgoAddVec_detach_thunk(&m);
}

static __inline__ void ego_add_vec_free(EgoVec *vec)
{
    struct { EgoVec *vec; } m;
    m.vec = vec;
    EgoAddVec_free(&m);
}

static __inline__ void ego_add_ivec_detach(EgoIVec *vec)
{
    struct { EgoIVec *vec; } m;
    m.vec = vec;
    EgoAddIVec_detach_thunk(&m);
}

static __inline__ void ego_add_ivec_free(EgoIVec *vec)
{
    struct { EgoIVec *vec; } m;
    m.vec = vec;
    EgoAddIVec_free_thunk(&m);
}

static __inline__ void ego_mov_mat_detach(EgoMovMat *mat)
{
    EgoMovMat *m = mat;
    EgoMovMat_detach(&m);
}

static __inline__ void ego_mov_mat_free(EgoMovMat *mat)
{
    EgoMovMat *m = mat;
    EgoMovMat_free(&m);
}

/* Moves the caster and plays its motions. */
typedef struct {
    EgoTask task;
    u32 state;                  /* 0x18; 20000: finished */
    u8 pad1C[0x18];
    int timer;                  /* 0x34 */
    u8 pad38[4];
    EgoChr *caster;             /* 0x3C */
} CasterMotion;

typedef struct {
    EgoTask task;
    u32 state;                  /* 0x18 */
    int frame;                  /* 0x1C */
    int timer;                  /* 0x20 */
    u8 pad24[0xC];
    EgoTgts targets;       /* 0x30 */
    EgoShake shake;             /* 0x570 */
    EgoSe se;                   /* 0x5A4 */
    EgoBonePos bonePos;         /* 0x5E0 */
    CasterMotion casterMotion;  /* 0x630 */
    BoltVolley boltVolley;      /* 0x670 */
    Barrage barrage;            /* 0x7370 */
    DamageSequence damage;      /* 0xFFE0 */
    DualLaser dualLaser;        /* 0x10030 */
} SceneController;

extern void total_annihilation_caster_motion_start(CasterMotion *, EgoChr *);
extern void total_annihilation_bolt_volley_start(BoltVolley *, EgoChr *, EgoTgts *, EgoVec *);
extern void total_annihilation_barrage_start(Barrage *, EgoChr *, EgoTgts *, EgoShake *);
extern void total_annihilation_damage_seq_start(DamageSequence *, EgoTgts *);
extern void total_annihilation_dual_laser_start(DualLaser *, EgoChr *, EgoFloat4 *, EgoShake *, EgoTgts *);
extern void total_annihilation_arc_task(EgoTaskCall *);
extern void total_annihilation_laser_task(EgoTaskCall *);
extern void total_annihilation_dual_laser_task(EgoTaskCall *);
extern void total_annihilation_arc_start(LaserArc *, EgoLinePos *, EgoBoneMat *);
extern void total_annihilation_laser_start(Laser *, EgoStdMat *, EgoBoneMat *);
extern void total_annihilation_damage_seq_task(EgoTaskCall *);
extern void total_annihilation_barrage_task(EgoTaskCall *);
extern void total_annihilation_missile_task(EgoTaskCall *);
extern void total_annihilation_missile_start(Missile *, float, EgoFloat4 *, EgoIVec *, int, int, EgoChr *,
                                             EgoStdMat *, EgoShake *);
extern void total_annihilation_orb_trail_start(PositionTrail *, EgoStdMat *);
extern void total_annihilation_bolt_task(EgoTaskCall *);
extern void total_annihilation_bolt_volley_task(EgoTaskCall *);
extern void total_annihilation_bolt_start(Bolt *, float, EgoFloat4 *, LinkedEffectNode *, int, int, EgoChr *, int,
                                          EgoTgts *);

#endif
