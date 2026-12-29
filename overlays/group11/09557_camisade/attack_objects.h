#ifndef FFX_09557_CAMISADE_H
#define FFX_09557_CAMISADE_H

#include "ffx/oef2.h"
#include "shared/ego/character/tgts.h"
#include "shared/ego/objects.h"
#include "shared/ego/camera/screen_shake.h"

/* Objects of Camisade: the caster jumps, and lands on the target. */

/* Position of a character. */
typedef struct {
    EgoVec base;
    float offX, offY, offZ;     /* 0x30 */
    EgoChr *chr;                /* 0x3C */
    int bone;                   /* 0x40 */
    u8 mode;                    /* 0x44 */
} EgoChrPos2;

/* Velocity of a position that bounces off the ground. */
typedef struct {
    EgoVec base;
    float bounce;               /* 0x30 vertical part of the speed that is left */
    float friction;             /* 0x34 the same for the horizontal part */
    float ground;               /* 0x38 height of the ground */
    u8 pad3C[4];
} EgoVecGdHit;

typedef struct {
    EgoVecGdHit *vec;
    EgoVec *target;
} EgoVecGdHitInit;

/* Matrix with its components, and the particles that follow it. */
typedef struct {
    EgoTask task;
    u32 state;                  /* 0x018; 20000: finished */
    int timer;                  /* 0x01C */
    EgoStdMat mat;              /* 0x020 */
    EgoVec position;            /* 0x170 */
    EgoVec scale;               /* 0x1A0 */
    EgoIVec rotation;           /* 0x1D0 */
    EgoNdPart part;             /* 0x200 */
} Burst;

/* Plays the motions of the caster; the scene writes `state` to start one. */
typedef struct {
    EgoTask task;
    u32 state;                  /* 0x18 */
    int timer;                  /* 0x1C */
    float frames, totalFrames;  /* 0x20 of the way back */
    u8 pad28[8];
    EgoFloat4 start;            /* 0x30 */
    EgoFloat4 way;              /* 0x40 */
    EgoChr *caster;             /* 0x50 */
    EgoVec *position;           /* 0x54 */
    u8 pad58[8];
} CasterMotion;

typedef struct {
    EgoTask task;
    u32 state;                  /* 0x0018 */
    EgoFloat4 way;              /* 0x0020 from the caster to a point before the target */
    EgoFloat4 jumpStart;        /* 0x0030 */
    EgoFloat4 start;            /* 0x0040 */
    int frame;                  /* 0x0050 */
    int timer;                  /* 0x0054 */
    float progress;             /* 0x0058 */
    float speed;                /* 0x005C */
    EgoTgts targets;            /* 0x0060 */
    EgoChr caster;              /* 0x05A0 */
    EgoVec position;            /* 0x0640 of the caster */
    EgoVec scale;               /* 0x0670 */
    EgoVec targetPos;           /* 0x06A0 */
    EgoVec targetScale;         /* 0x06D0 */
    EgoIVec rotation;           /* 0x0700 */
    EgoVecGdHit velocity;       /* 0x0730 */
    EgoVec acceleration;        /* 0x0770 */
    EgoStdMat mat;              /* 0x07A0 */
    EgoStdMat targetMat;        /* 0x08F0 */
    EgoSe casterSe;             /* 0x0A40 */
    EgoSe fallSe;               /* 0x0A78 */
    EgoSe landingSe;            /* 0x0AB0 */
    EgoChrPos2 bonePos;         /* 0x0AF0 */
    CasterMotion motion;        /* 0x0B40 */
    Burst leapBurst;            /* 0x0BA0 */
    Burst landingBurst;         /* 0x0EA0 */
    Burst impactHit;            /* 0x11A0 */
    Burst chargeBurst;          /* 0x14A0 */
} SceneController;

#if defined(__R5900__)
typedef char CamisadeLayout[sizeof(Burst) == 0x300 && offsetof(SceneController, chargeBurst) == 0x14A0 ? 1 : -1];
#endif

extern Oef2Hdr *g_effect_oef2;
extern int g_caster_id;
extern u8 g_target_ids;
extern EgoVec g_root_pos;
extern EgoStdMat g_root_mat;
extern EgoTaskTag g_task_tag;
extern u8 g_ego_visit_mark;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;
extern ScreenShake g_screen_shake;
extern ModelLight g_bg_light;
extern struct HeapMgr g_particle_heap_mgr;
extern EgoPartRes *g_particle_cfg;

extern void EgoVec_visit(void *);
extern void EgoIVec_visit(void *);
extern void EgoVecGdHit_init(EgoVecGdHitInit *);
extern void EgoAddVec_init(void *);
extern void EgoChrPos2_init(void *);

/* The two visit functions compute the value now; objects that carry `mark` were visited already. */
static __inline__ void ego_vec_visit(EgoVec *vec, u8 mark)
{
    struct { EgoVec *vec; u8 done, mark; } m;
    m.vec = vec;
    m.mark = mark;
    EgoVec_visit(&m);
}

static __inline__ void ego_ivec_visit(EgoIVec *vec, u8 mark)
{
    struct { EgoIVec *vec; u8 done, mark; } m;
    m.vec = vec;
    m.mark = mark;
    EgoIVec_visit(&m);
}

/* The vector is added to `target` in every frame. */
static __inline__ void ego_vec_gd_hit_init(EgoVecGdHit *vec, EgoVec *target)
{
    EgoVecGdHitInit m;
    m.vec = vec;
    m.target = target;
    EgoVecGdHit_init(&m);
}

static __inline__ void ego_add_vec_init(EgoVec *vec, EgoVec *target)
{
    struct { EgoVec *vec, *target; } m;
    m.vec = vec;
    m.target = target;
    EgoAddVec_init(&m);
}

static __inline__ void ego_chr_pos2_init(EgoChrPos2 *position, EgoNode *parent, EgoChr *chr)
{
    struct { EgoChrPos2 *position; EgoNode *parent; EgoChr *chr; } m;
    m.position = position;
    m.parent = parent;
    m.chr = chr;
    EgoChrPos2_init(&m);
}

extern void camisade_cindy_anim_task(EgoTaskCall *);
extern void camisade_charge_burst_task(EgoTaskCall *);
extern void camisade_leap_burst_task(EgoTaskCall *);
extern void camisade_landing_burst_task(EgoTaskCall *);
extern void camisade_impact_hit_task(EgoTaskCall *);
extern void camisade_cindy_anim_start(CasterMotion *, EgoChr *, EgoVec *, EgoFloat4 *);
extern void camisade_charge_burst_start(Burst *, EgoFloat4 *, EgoIVec *);
extern void camisade_leap_burst_start(Burst *, EgoFloat4 *, EgoIVec *);
extern void camisade_landing_burst_start(Burst *, EgoVec *, EgoIVec *);
extern void camisade_impact_hit_start(Burst *, EgoChr *, EgoChr *);

#endif
