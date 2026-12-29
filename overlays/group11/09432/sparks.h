#ifndef OVL_09432_EGO_SPARK_H
#define OVL_09432_EGO_SPARK_H

#include "shared/ego/objects.h"

/* One spark: a particle under its own matrix. `state` 20000 means that the slot is free. */
typedef struct EgoSpark {
    EgoTask task;
    u32 state;                  /* 0x018 */
    u8 pad1C[4];
    EgoStdMat transform;        /* 0x020 */
    EgoVec position;            /* 0x170 */
    EgoVec scale;               /* 0x1A0 */
    EgoNdPart part;             /* 0x1D0 */
} EgoSpark;

/* Sparks, a flash and a sound around one bone of a character. */
typedef struct EgoSparkShower {
    EgoTask task;
    u32 state;                  /* 0x018 */
    int timer;                  /* 0x01C */
    int count;                  /* 0x020 sparks so far */
    EgoChr *chr;                /* 0x024 */
    u8 pad28[8];
    ColorTransition flash;      /* 0x030 */
    EgoSe se;                   /* 0x090 */
    u8 padC8[8];
    EgoSpark sparks[12];        /* 0x0D0 */
} EgoSparkShower;

/* Task that plays one motion of the character after the other; see ego_actor_motion_wait_task. */
typedef struct EgoActorMotion {
    EgoTask task;
    u32 state;                  /* 0x18 */
    int timer;                  /* 0x1C */
    EgoChr *chr;                /* 0x20 */
} EgoActorMotion;

/* Task that moves a transform up, then sideways; see ego_rise_and_drift_task. The field names are guessed from their use. */
typedef struct EgoRiseAndDrift {
    EgoTask task;
    u32 state;                  /* 0x18 */
    int timer;                  /* 0x1C */
    int spinSpeed;              /* 0x20 added to the angle every frame */
    float speed;                /* 0x24 up at first, then to the side */
    float riseSpeed;            /* 0x28 while it moves to the side */
    EgoStdMat *transform;       /* 0x2C */
} EgoRiseAndDrift;

#if defined(__R5900__)
typedef char EgoSparkLayout[
    offsetof(EgoSpark, part) == 0x1D0 && sizeof(EgoSpark) == 0x2D0 &&
    offsetof(EgoSparkShower, sparks) == 0xD0 && sizeof(EgoSparkShower) == 0x2290 &&
    offsetof(EgoActorMotion, chr) == 0x20 && offsetof(EgoRiseAndDrift, transform) == 0x2C ? 1 : -1];
#endif

extern EgoVec g_root_pos;       /* default position */
extern EgoIVec g_root_rot;      /* default rotation */
extern EgoStdMat g_root_mat;    /* world */
extern EgoTaskTag g_task_tag;
extern EgoNode g_scene_root;      /* parent of the transforms */
extern EgoNode g_effect_root;      /* parent of the drawn objects */
extern struct HeapMgr g_particle_heap_mgr;
extern EgoPartRes *g_particle_cfg;

void ego_spark_spawn(EgoSpark *spark, EgoFloat4 *position, float size);
void ego_rise_and_drift_start(EgoRiseAndDrift *drift, EgoStdMat *transform);

#endif
