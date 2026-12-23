#ifndef OVL_09432_EGO_SPARK_H
#define OVL_09432_EGO_SPARK_H

#include "ego_objects.h"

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

#if defined(__R5900__)
typedef char EgoSparkLayout[
    offsetof(EgoSpark, part) == 0x1D0 && sizeof(EgoSpark) == 0x2D0 &&
    offsetof(EgoSparkShower, sparks) == 0xD0 && sizeof(EgoSparkShower) == 0x2290 ? 1 : -1];
#endif

extern EgoVec D_01B008B0;       /* default position */
extern EgoIVec D_01B00910;      /* default rotation */
extern EgoStdMat D_01B00940;    /* world */
extern EgoTaskTag D_01B00B50;
extern EgoNode D_01B00B68;      /* parent of the transforms */
extern EgoNode D_01B00B88;      /* parent of the drawn objects */
extern struct HeapMgr D_01B0FA50;
extern EgoPartRes *D_01B0FA7C;

void ego_spark_spawn(EgoSpark *spark, EgoFloat4 *position, float size);

#endif
