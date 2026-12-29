#ifndef OVL_09138_EXTERNS_H
#define OVL_09138_EXTERNS_H

#include "shared/ego/objects.h"

/* Shared extern declarations for overlay container 09138. */
extern unsigned char g_target_ids;
extern EgoStdMat g_root_mat;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;
extern EgoIVec g_target_ang;
extern struct HeapMgr g_particle_heap_mgr;
extern ModelLight g_bg_light;
extern EgoPartRes *g_particle_cfg;

/* Work of the scene: each of the three particle parts has a position, a scale and a matrix. */
typedef struct {
    EgoTask task;
    u8 pad18[8];
    EgoNdPart strikePart;       /* 0x020 */
    EgoNdPart hitPart;          /* 0x120 */
    EgoNdPart afterPart;        /* 0x220 */
    EgoVec afterPos;            /* 0x320 */
    EgoVec hitPos;              /* 0x350 */
    EgoVec strikePos;           /* 0x380 */
    EgoVec strikeScale;         /* 0x3B0 */
    EgoVec hitScale;            /* 0x3E0 */
    EgoVec afterScale;          /* 0x410 */
    EgoStdMat strikeMat;        /* 0x440 */
    EgoStdMat hitMat;           /* 0x590 */
    EgoStdMat afterMat;         /* 0x6E0 */
    float time;                 /* 0x830 seconds */
    float hitTime;              /* 0x834 */
    u16 state;
} ThundagaWork;

#endif /* OVL_09138_EXTERNS_H */
