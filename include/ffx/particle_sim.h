#ifndef FFX_PARTICLE_SIM_H
#define FFX_PARTICLE_SIM_H

#include "ffx/types.h"

typedef struct R2ObjA8 {
    u32 id;
    void (*destroy)(struct R2ObjA8 *);
    void (*update)(struct R2ObjA8 *);
    void (*draw)(struct R2ObjA8 *);
    u32 flags;
    struct S2Vt *model;
    struct R2Obj1A44 *particles;
    u8 pad1C[4];
    float anchors[2][4][4];
    int anchorSet[2];
    int pendingAnchors;
    float time;
} R2ObjA8;

R2ObjA8 *rcbgPSimNew(void);
void rcbgPSimDelete(R2ObjA8 *sim);
void rcbgPSimCreate(R2ObjA8 *sim, struct S2Vt *model);
void rcbgPSimCreateFromOMD(R2ObjA8 *sim, sptr model, float scale);
void rcbgPSimAddNail(R2ObjA8 *sim, int which, s32 *indices, int count);
void rcbgPSimAddDamp(R2ObjA8 *sim, float damping);
void rcbgPSimAddGravity(R2ObjA8 *sim, float *gravity);
void rcbgPSimAddWind(R2ObjA8 *sim, const Vec4 *direction, const Vec4 *variation, float windInterval);
void rcbgPSimProc(R2ObjA8 *sim);
void rcbgPSimDraw(R2ObjA8 *sim);
void rcbgPSimSetInitCnt(R2ObjA8 *sim, int count);
void rcbgPSimSetReady(R2ObjA8 *sim);
OpMdDrawReq *rcbgPSimGetDrawRequest(R2ObjA8 *sim);

#endif
