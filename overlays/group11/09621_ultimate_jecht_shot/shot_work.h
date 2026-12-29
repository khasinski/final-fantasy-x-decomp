#ifndef FFX_09621_JECHT_SHOT_H
#define FFX_09621_JECHT_SHOT_H

#include "ego_bg_val_l.h"
#include "shared/ego/camera/camera.h"
#include "shared/ego/math/mov_mat.h"
#include "shared/ego/objects.h"
#include "shared/ego/camera/screen_shake.h"
#include "shared/ego/character/tgts.h"
#include "vu0.h"

/* The meteor of Jecht Shot: it falls, is kicked at the targets and breaks into pieces. */

typedef struct {
    EgoTask task;
    u32 state;                  /* 0x018 */
    int timer;                  /* 0x01C */
    int turnX, turnY;           /* 0x020 speeds of the rotation */
    float base;                 /* 0x028 distance or share, see the states */
    float speed, turn;          /* 0x02C */
    u8 pad34[0xC];
    EgoFloat4 center;           /* 0x040 of the targets */
    EgoFloat4 way;              /* 0x050 from there to the focus */
    EgoCam camera;              /* 0x060 */
    EgoVec focus;               /* 0x1A0 */
    EgoVec body;                /* 0x1D0 */
    EgoVec flareScale;          /* 0x200 */
    EgoVec flarePosition;       /* 0x230 */
    EgoIVec rotation;           /* 0x260 */
    EgoIVec bodyRotation;       /* 0x290 */
    EgoStdMat frame;            /* 0x2C0 around the focus */
    EgoStdMat bodyFrame;        /* 0x410 */
    EgoStdMat flareFrame;       /* 0x560 */
    SceneTranslation eye;       /* 0x6B0 */
    SceneTranslation target;    /* 0x700 */
    EgoNdPart flare;            /* 0x750 */
    EgoSe sound;                /* 0x850 */
    EgoChr *actor;              /* 0x888 */
    ScreenShake *shake;         /* 0x88C */
} JechtShotCamera;

typedef struct {
    EgoTask task;
    int timer;                  /* 0x18 */
    int index;                  /* 0x1C */
    u32 state;                  /* 0x20; 20000: finished */
    float speed;                /* 0x24 */
    float alpha;                /* 0x28 */
    EgoChr *model;              /* 0x2C */
    EgoFloat4 *toMeteor;        /* 0x30 matrix from the world to the broken meteor */
    u8 pad34[0xC];
    EgoFloat4 matrix[4];        /* 0x40 of the bone at the start; row 3: position */
    EgoFloat4 replacement[4];   /* 0x80 matrix of the bone now */
    EgoFloat4 velocity;         /* 0xC0 */
    EgoInt4 rotation;           /* 0xD0 */
    EgoInt4 spin;               /* 0xE0 */
} DebrisPiece;

typedef struct {
    EgoFloat4 matrix[4];        /* 0x000 from the world to the broken meteor */
    EgoFloat4 start;            /* 0x040 */
    EgoFloat4 target;           /* 0x050 */
    u32 state;                  /* 0x060 */
    int timer;                  /* 0x064 */
    float progress, size;       /* 0x068 0 to 1 on the way, and of the full size */
    float speed, sizeSpeed;     /* 0x070 */
    float modelSize, glowSize;  /* 0x078 full sizes */
    float accel, sizeAccel;     /* 0x080 */
    EgoStdMat *hand;            /* 0x088 */
    EgoStdMat *frame;           /* 0x08C */
    EgoTask task;               /* 0x090 */
    u8 padA8[8];
    EgoChr model;               /* 0x0B0 */
    SceneTranslation center;    /* 0x150 */
    EgoVec modelScale;          /* 0x1A0 */
    EgoVec offset;              /* 0x1D0 */
    EgoVec scale;               /* 0x200 */
    EgoVec endOffset;           /* 0x230 */
    EgoVec endScale;            /* 0x260 */
    EgoVec initialScale;        /* 0x290 */
    EgoIVec sourceRotation;     /* 0x2C0 */
    EgoIVec rotation;           /* 0x2F0 */
    EgoIVec spin;               /* 0x320 */
    EgoMovMat tracking;         /* 0x350 */
    EgoStdMat transforms[4];    /* 0x510 */
    EgoNdPart parts[3];         /* 0xA50 */
    EgoSe sound;                /* 0xD50 */
    ScreenShake *shake;         /* 0xD88 */
    u8 padD8C[4];
    DebrisPiece pieces[20];     /* 0xD90 */
} Meteor;

/* The energy that gathers at the hand of the caster and bursts. */
typedef struct {
    EgoTask task;
    int timer;                  /* 0x018 */
    u32 state;                  /* 0x01C; 20000: finished */
    EgoVec scale;               /* 0x020 */
    EgoVec burstScale;          /* 0x050 */
    EgoStdMat frame;            /* 0x080 */
    EgoStdMat burstFrame;       /* 0x1D0 */
    EgoNdPart glow;             /* 0x320 */
    EgoNdPart burst;            /* 0x420 */
} ImpactBurst;

/* Motions of the caster. */
typedef struct {
    EgoFloat4 start;            /* 0x00 position */
    EgoTask task;               /* 0x10 */
    u32 state;                  /* 0x28; 20000: finished */
    int timer;                  /* 0x2C */
    int angle;                  /* 0x30 still to turn */
    int turn;                   /* 0x34 change of the angle, then frames of the last turn */
    int startAngle;             /* 0x38 */
    u8 pad3C[4];
    float forward, up;          /* 0x40 speeds */
    EgoChr *actor;              /* 0x48 */
    EgoStdMat *frame;           /* 0x4C */
} CasterMotion;

/* Motions of one target. */
typedef struct {
    EgoTask task;
    int timer;                  /* 0x18 */
    u32 state;                  /* 0x1C; 20000: finished */
    EgoChr *target;             /* 0x20 */
} TargetHit;

/* The whole scene; the camera has a task of its own. */
typedef struct {
    EgoTask task;
    u32 state;                  /* 0x0018 */
    int time;                   /* 0x001C */
    int timer;                  /* 0x0020 */
    u8 pad24[0xC];
    EgoTgts targets;            /* 0x0030 */
    EgoChr *actor;              /* 0x0570 */
    u8 pad574[0xC];
    EgoVec position;            /* 0x0580 of the effect */
    EgoVec scale;               /* 0x05B0 */
    EgoVec handScale;           /* 0x05E0 */
    EgoVec bodyPosition;        /* 0x0610 */
    EgoVec bodyScale;           /* 0x0640 */
    EgoIVec bodyRotation;       /* 0x0670 */
    EgoBoneMat handBone;        /* 0x06A0 */
    EgoBoneMat footBone;        /* 0x0800 */
    SceneTranslation left;      /* 0x0960 */
    SceneTranslation right;     /* 0x09B0 */
    EgoNdPart leftGlow;         /* 0x0A00 */
    EgoNdPart rightGlow;        /* 0x0B00 */
    EgoNdPart effect;           /* 0x0C00 */
    EgoStdMat leftFrame;        /* 0x0D00 */
    EgoStdMat rightFrame;       /* 0x0E50 */
    EgoStdMat effectFrame;      /* 0x0FA0 */
    EgoStdMat bodyFrame;        /* 0x10F0 */
    EgoBgValL light;            /* 0x1240 */
    ColorTransition flash;      /* 0x1330 */
    EgoSe sound;                /* 0x1390 */
    EgoSe finish;               /* 0x13C8 */
    ScreenShake *shake;         /* 0x1400 */
    u8 pad1404[0xC];
    CasterMotion motion;        /* 0x1410 */
    Meteor meteor;              /* 0x1460 */
    ImpactBurst burst;          /* 0x34B0 */
    TargetHit hits[8];          /* 0x39D0 */
} JechtShot;

#if defined(__R5900__)
typedef char JechtShotLayout[offsetof(JechtShot, light) == 0x1240 && offsetof(JechtShot, hits) == 0x39D0 ? 1 : -1];
typedef char MeteorLayout[sizeof(DebrisPiece) == 0xF0 && offsetof(Meteor, pieces) == 0xD90 ? 1 : -1];
#endif

extern struct Oef2Hdr *g_effect_oef2;
extern struct Oef2Hdr *g_tex_se_oef2;
extern int g_caster_id;
extern int g_target_count;
extern u8 g_target_ids[];
extern EgoFloat4 g_root_pos_v;
extern EgoVec g_root_pos;
extern EgoVec g_ego_unit_scale;
extern EgoIVec g_root_rot;
extern EgoStdMat g_root_mat;
extern EgoNode g_scene_root;
extern EgoNode g_precam_scene_root;
extern EgoNode g_effect_root;
extern BlurNode g_screen_blur;
extern u8 g_ego_visit_mark;                   /* visit mark of this frame */
extern EgoFloat4 g_meteor_pos;
extern EgoFloat4 g_camera_pos;             /* position of the camera */
extern struct HeapMgr g_particle_heap_mgr;
extern EgoPartRes *g_particle_cfg;

extern void sceVu0AddVector(void *, void *, void *);
extern void sceVu0SubVector(void *, void *, void *);
extern void sceVu0ScaleVector(void *, void *, float);
extern void sceVu0CopyVector(void *, void *);

extern void EgoCtrl_visit(void *);
extern void EgoTaskTag_run_tasks(void *);

/* Runs the tasks of a list. */
static __inline__ void ego_task_tag_run_tasks(EgoTaskTag *tag)
{
    EgoTaskTag *m = tag;
    EgoTaskTag_run_tasks(&m);
}

/* Visits all objects below `node`; objects that carry `mark` were visited already. */
static __inline__ void ego_ctrl_visit(EgoNode *node, u8 mark)
{
    struct { EgoNode *node; u8 done, mark; } m;
    m.node = node;
    m.mark = mark;
    EgoCtrl_visit(&m);
}

/* Vector helpers; each returns the vector that was written. */
static __inline__ EgoFloat4 *chr_get_btl_pos(int id, EgoFloat4 *out)
{
    MsGetChrBtlPos(id, (float *)out);
    return out;
}

static __inline__ EgoFloat4 *vec_copy(EgoFloat4 *out, EgoFloat4 *in)
{
    sceVu0CopyVector(out, in);
    return out;
}

#endif
