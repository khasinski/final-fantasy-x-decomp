#ifndef FFX_09522_SCENE_H
#define FFX_09522_SCENE_H

#include "ego_objects.h"
#include "ego_tgts.h"

/* Objects of Jecht Bomber: the scene darkens the map and squashes the target. */

/* The hit on the target. Its model stands on a matrix of the effect, whose origin sinks as `squash` gets smaller. */
typedef struct {
    EgoTask task;
    u32 state;                  /* 0x18; 20000: finished */
    u32 reaction;               /* 0x1C; motions of the target; 10: show the damage */
    s32 timer;
    s32 delay;                  /* 0x24; frames until the shake changes its direction */
    s32 direction;              /* 0x28; the lowest bit is the direction of the shake */
    float height;               /* 0x2C; of the target */
    float squash;               /* 0x30; 1: normal */
    float groundY;              /* 0x34 */
    float scaleY;               /* 0x38 */
    float speed;                /* 0x3C */
    EgoChr *target;             /* 0x40 */
    u8 pad44[12];
    EgoVec scale, origin;       /* 0x50, 0x80 */
    EgoIVec rotation;           /* 0xB0 */
    EgoStdMat transform;        /* 0xE0 */
} HitEffect;

typedef struct {
    EgoTask task;
    u32 state;
    s32 frame, timer;
    u8 pad24[12];
    EgoTgts targets;            /* 0x030 */
    EgoChr character;           /* 0x570 */
    EgoVec origin, scale;       /* 0x610, 0x640; of the first target */
    EgoIVec rotation;           /* 0x670 */
    EgoStdMat source;           /* 0x6A0; not used, the name is a guess */
    EgoStdMat target;           /* 0x7F0 */
    EgoNdPart part;             /* 0x940 */
    EgoSe sound;                /* 0xA40 */
    HitEffect hit;              /* 0xA80 */
} EffectScene;

extern struct Oef2Hdr *g_ovl_758;
extern s32 g_ovl_760;           /* id of the effect */
extern EgoVec g_ovl_880;
extern EgoStdMat g_ovl_910;
extern EgoTaskTag g_ovl_b20;
extern EgoNode g_ovl_b38;
extern EgoNode g_ovl_b58;
extern ModelLight g_ovl_b80;
extern struct HeapMgr g_ovl_d1d0;
extern EgoPartRes *g_ovl_d1fc;

extern float MsGetChrWidth(int);
extern float MsGetChrBtlPosHeight(int);

void jecht_bomber_hit_task(EgoTaskCall *);
void jecht_bomber_hit_start(HitEffect *, EgoChr *);

#endif
