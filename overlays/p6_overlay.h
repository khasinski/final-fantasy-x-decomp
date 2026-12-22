#ifndef FFX_P6_OVERLAY_H
#define FFX_P6_OVERLAY_H

/* Package P6: shared battle-camera/effect library TUs found in ~116 group 0x11 containers
 * (families F2, F7, F14 of docs/overlay-families.tsv). Symbols are named by their address
 * in the reference container file09047. */

#include "common.h"
#include "ffx/particle_slot.h"
#include "ffx/script_slot.h"

/* resident (SCES_504.90) */
int func_001B4E18(int id);
int MsGetChrFly(int id);
int MsGetEff2Chr(int id);
u8 *MsGetTargetList(int id, int *n);
int MsGetChrBtlPos(int id, float *v);
float MsGetChrGround(int id);
int Sg_GetCurExecFrames(void);
void func_001A9EE0(void *m);
void func_001AACA0(void *m);
void func_002DCE38(void *a, void *b, void *c);
void func_002DD0C0(void *src, void *dst);

extern int D_006A3BC4;
extern u8 D_006A3970[];
extern u8 D_006A3A70[];

#include "p6_node.h"

typedef struct P6IVec {
    int x, y, z, w;
} __attribute__((aligned(16))) P6IVec;

/* 0x30-byte transform component nodes, see func_01B02980 */
typedef struct P6Node30 {
    P6Node node;            /* 0x00 */
    u8 pad1C[4];
    P6Vec v;                /* 0x20 position / scale (w = uniform scale factor) */
} P6Node30;

typedef struct P6RotNode30 {
    P6Node node;            /* 0x00 */
    u8 pad1C[4];
    P6IVec v;               /* 0x20 rotation angles, 0x10000 = full turn */
} P6RotNode30;

struct P6Obj150;

/* 0x150-byte transform object (D_01B00690 in file09047) bound to three P6Node30 components */
typedef struct P6Obj150 {
    P6Node node;            /* 0x000 */
    u8 pad01C[4];
    P6Vec m20[4];           /* 0x020 local matrix (rotation * scale, row 3 = position) */
    P6Vec m60[4];           /* 0x060 local rotation matrix */
    P6Vec mA0[4];           /* 0x0A0 world matrix */
    P6Vec mE0[4];           /* 0x0E0 world rotation matrix */
    union {
        P6IVec rot;         /* 0x120 world rotation angles */
        struct {
            int pad[3];
            struct P6Obj150 *parent; /* 0x12C (aliases rot.w) */
        } p;
    } u120;
    P6Vec scale;            /* 0x130 world scale */
    P6Node30 *n0;           /* 0x140 position */
    P6Node30 *n2;           /* 0x144 scale */
    P6RotNode30 *n1;        /* 0x148 rotation */
    u8 order;               /* 0x14C rotation order, index into the euler-to-matrix table */
} P6Obj150;

typedef struct P6LinkArg {
    P6Obj150 *obj;
    P6Node *ringParent;
    struct P6Obj150 *parent;
    P6Node30 *n0;
    P6RotNode30 *n1;
    P6Node30 *n2;
} P6LinkArg;

/* F2 particle (ppp) effect element */
typedef struct P6PartRes {
    HeapCfg config;
    P6Vec scale[0];         /* 0x20, one initial scale per part */
} P6PartRes;

typedef struct P6PartObj {
    P6Node node;
    P6Vec scale;            /* 0x20 */
    P6Vec startColor;       /* 0x30 */
    P6Vec targetColor;      /* 0x40 */
    P6Obj150 *transform;    /* 0x50 */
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
} P6PartObj;

typedef struct P6PartRef {
    P6PartObj *obj;
} P6PartRef;

typedef struct P6PartArg {
    P6PartObj *obj;
    P6Node *parent;         /* 0x04 */
    P6Obj150 *transform;    /* 0x08 */
    P6PartRes *res;
    struct HeapMgr *heap;   /* 0x10 */
    int idx;
} P6PartArg;

typedef struct {
    P6PartObj *obj;
    int val;
} P6PartControl;

/* Older scene declarations call the queue P6Task and its item P6TaskObj. */
typedef EgoListItm P6Link;
typedef EgoTaskTag P6Task;
typedef EgoTask P6TaskObj;

/* F2 positional sound emitter */
typedef struct P6SeObj {
    P6Node node;            /* 0x00 */
    P6Obj150 *frame;        /* 0x1C */
    P6Node30 *pos;          /* 0x20 */
    struct PtrHolder8 *se;  /* 0x24 bank-six sound entry */
    int w28;                /* 0x28 */
    int flags;              /* 0x2C bit0: start pending, bit1: non-positional */
    int delay;              /* 0x30 */
    int vol;                /* 0x34 */
} P6SeObj;

/* resident vector / matrix helpers */
void func_002DCE08(void *dst, void *m, void *v);
void func_002DD050(void *dst, void *a, void *b);
void func_002DD068(void *dst, void *src, float s);
void func_002DD0B0(void *dst, void *src);

#endif
