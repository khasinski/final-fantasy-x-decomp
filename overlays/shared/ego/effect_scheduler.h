#ifndef FFX_P6_OVERLAY_H
#define FFX_P6_OVERLAY_H

/* Package P6: shared battle-camera/effect library TUs found in ~116 group 0x11 containers
 * (families F2, F7, F14 of docs/overlay-families.tsv). Symbols are named by their address
 * in the reference container file09047. */

#include "common.h"
#include "ffx/particle_slot.h"
#include "ffx/script_slot.h"

/* resident (SCES_504.90) */
int MsGetChrModelID(int id);
int MsGetChrFly(int id);
int MsGetEff2Chr(int id);
u8 *MsGetTargetList(int id, int *n);
int MsGetChrBtlPos(int id, float *v);
float MsGetChrGround(int id);
int Sg_GetCurExecFrames(void);
void MsCopyCameraMatrix(void *m);
void MsCopyScreenMatrix(void *m);
void sceVu0MulMatrix(void *a, void *b, void *c);
void sceVu0CopyMatrix(void *src, void *dst);

extern int g_pppUpdatePaused;
extern u8 g_pppCameraMatrix[];
extern u8 g_pppScreenMatrix[];

#include "shared/ego/node/node.h"

typedef struct EgoInt4 {
    int x, y, z, w;
} __attribute__((aligned(16))) EgoInt4;

/* 0x30-byte transform component nodes, see ego_root_mat_init */
typedef struct EgoVec {
    EgoNode node;            /* 0x00 */
    u8 pad1C[4];
    EgoFloat4 v;                /* 0x20 position / scale (w = uniform scale factor) */
} EgoVec;

typedef struct EgoIVec {
    EgoNode node;            /* 0x00 */
    u8 pad1C[4];
    EgoInt4 v;               /* 0x20 rotation angles, 0x10000 = full turn */
} EgoIVec;

struct EgoStdMat;

/* 0x150-byte transform object (D_01B00690 in file09047) bound to three EgoVec components */
typedef struct EgoStdMat {
    EgoNode node;                /* 0x000 */
    u8 pad01C[4];
    EgoFloat4 localMatrix[4];    /* 0x020 local matrix (rotation * scale, row 3 = position) */
    EgoFloat4 localRotation[4];  /* 0x060 local rotation matrix */
    EgoFloat4 worldMatrix[4];    /* 0x0A0 world matrix */
    EgoFloat4 worldRotation[4];  /* 0x0E0 world rotation matrix */
    struct {
        int x, y, z;
    } rot;                       /* 0x120 world rotation angles */
    struct EgoStdMat *parent;    /* 0x12C */
    EgoFloat4 scale;             /* 0x130 world scale */
    EgoVec *positionNode;        /* 0x140 position */
    EgoVec *scaleNode;           /* 0x144 scale */
    EgoIVec *rotationNode;       /* 0x148 rotation */
    u8 order;                    /* 0x14C rotation order, index into the euler-to-matrix table */
} EgoStdMat;

typedef struct EgoStdMatInit {
    EgoStdMat *obj;
    EgoNode *ringParent;
    EgoStdMat *parent;
    EgoVec *positionNode;
    EgoIVec *rotationNode;
    EgoVec *scaleNode;
} EgoStdMatInit;

#if defined(__R5900__)
typedef char EgoTransformLayout[
    sizeof(EgoVec) == 0x30 && sizeof(EgoIVec) == 0x30 &&
    offsetof(EgoStdMat, parent) == 0x12C &&
    offsetof(EgoStdMat, positionNode) == 0x140 &&
    offsetof(EgoStdMat, order) == 0x14C &&
    sizeof(EgoStdMat) == 0x150 ? 1 : -1];
#endif

/* F2 particle (ppp) effect element */
typedef struct EgoPartRes {
    HeapCfg config;
    EgoFloat4 scale[0];         /* 0x20, one initial scale per part */
} EgoPartRes;

typedef struct EgoNdPart {
    EgoNode node;
    EgoFloat4 scale;            /* 0x20 */
    EgoFloat4 startColor;       /* 0x30 */
    EgoFloat4 targetColor;      /* 0x40 */
    EgoStdMat *transform;    /* 0x50 */
    struct HeapMgr *heap;   /* 0x54 */
    u8 pad58[0x08];
    Slot80 particle;        /* 0x60 */
    PartCallback *partCallbacks; /* 0xE0 */
    s16 remaining;          /* 0xE4 */
    s16 duration;           /* 0xE6 */
    u32 flags;              /* 0xE8 */
    int delay;              /* 0xEC */
    u8 padF0[4];
    void *context;          /* 0xF4 */
} EgoNdPart;

typedef struct EgoPartRef {
    EgoNdPart *obj;
} EgoPartRef;

typedef struct EgoPartArg {
    EgoNdPart *obj;
    EgoNode *parent;         /* 0x04 */
    EgoStdMat *transform;    /* 0x08 */
    EgoPartRes *res;
    struct HeapMgr *heap;   /* 0x10 */
    int idx;
} EgoPartArg;

typedef struct {
    EgoNdPart *obj;
    int val;
} EgoPartControl;

/* F2 positional sound emitter */
typedef struct EgoSe {
    EgoNode node;            /* 0x00 */
    EgoStdMat *frame;        /* 0x1C */
    EgoVec *pos;          /* 0x20 */
    struct PtrHolder8 *se;  /* 0x24 bank-six sound entry */
    int volumeScale;        /* 0x28 256 = as the cue says */
    int flags;              /* 0x2C bit0: start pending, bit1: non-positional */
    int delay;              /* 0x30 */
    int pan;                /* 0x34 of a sound without a place; 64 = centre */
} EgoSe;

/* resident vector / matrix helpers */
void sceVu0ApplyMatrix(void *dst, void *m, void *v);
void sceVu0MulVector(void *dst, void *a, void *b);
void sceVu0ScaleVector(void *dst, void *src, float s);
void sceVu0CopyVector(void *dst, void *src);

#endif
