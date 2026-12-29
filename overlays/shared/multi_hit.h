#ifndef FFX_MULTI_HIT_H
#define FFX_MULTI_HIT_H

#include "shared/ego/objects.h"
#include "shared/ego/character/tgts.h"

/* Overdrives that strike several times. The director shares the hits out among the targets and starts
 * them one after another in six slots. */

/* One hit with a single particle; MultiHitBurst (09726) adds a second one. State 255: the slot is free. */
typedef struct MultiHitStrike {
    EgoTask task;
    u8 pad018[8];
    EgoNdPart part;             /* 0x020 */
    EgoVec position;            /* 0x120 */
    EgoVec scale;               /* 0x150 */
    EgoStdMat transform;        /* 0x180 */
    float time;                 /* 0x2D0 seconds */
    float size;                 /* 0x2D4 */
    int w2D8;
    int state;                  /* 0x2DC */
    EgoChr *target;             /* 0x2E0 */
    EgoSe se;                   /* 0x2E4 */
} MultiHitStrike;

#if defined(__R5900__)
typedef char MultiHitLayout[
    offsetof(MultiHitStrike, time) == 0x2D0 && offsetof(MultiHitStrike, se) == 0x2E4 &&
    sizeof(MultiHitStrike) == 0x320 ? 1 : -1];
#endif

extern void EgoSe_detach_thunk(void *);
extern void EgoSe_free_thunk(void *);

static __inline__ void ego_se_detach_thunk(EgoSe *se)
{
    EgoSe *m = se;
    EgoSe_detach_thunk(&m);
}

static __inline__ void ego_se_free_thunk(EgoSe *se)
{
    EgoSe *m = se;
    EgoSe_free_thunk(&m);
}

/* Ambient factors and colour that the light of the battle map fades to. */
#define SET_LIGHT_LEVEL(light, level) \
    ((light)->factors[0] = (light)->factors[1] = (light)->factors[2] = (light)->factors[3] = (level), \
     (light)->color[0] = (light)->color[1] = (light)->color[2] = (level))

#endif
