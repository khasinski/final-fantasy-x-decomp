#ifndef FFX_EGO_MOV_MAT_H
#define FFX_EGO_MOV_MAT_H

#include "ego_init.h"

/* Matrix that can move over to another parent, see EgoMovMat_visit. */
typedef struct EgoMovMat {
    EgoStdMat base;             /* 0x000 */
    EgoStdMat *newParent;       /* 0x150 */
    u8 pad154[0x0C];
    EgoFloat4 m160[4];          /* 0x160 */
    EgoFloat4 position;         /* 0x1A0 */
    u8 pad1B0[0x0C];
    EgoChr *character;          /* 0x1BC */
} EgoMovMat;

extern void EgoMovMat_init_scaled(void *);
extern void EgoMovMat_set_target_scale(void *);
extern void EgoMovMat_visit(void *);
extern void EgoMovMat_free(void *);

static __inline__ void ego_mov_mat_init_scaled(EgoMovMat *mat, EgoNode *ringParent, EgoStdMat *parent, EgoIVec *rotation,
                                               EgoVec *scale, EgoChr *character)
{
    struct {
        EgoMovMat *mat;
        EgoNode *ringParent;
        EgoStdMat *parent;
        EgoIVec *rotation;
        EgoVec *scale;
        EgoChr *character;
    } m;
    m.mat = mat;
    m.ringParent = ringParent;
    m.parent = parent;
    m.rotation = rotation;
    m.scale = scale;
    m.character = character;
    EgoMovMat_init_scaled(&m);
}

/* Moves the matrix over to another parent; at `blend` 1 at once. */
static __inline__ void ego_mov_mat_set_parent(EgoMovMat *mat, EgoStdMat *parent, float blend)
{
    struct { EgoMovMat *mat; EgoStdMat *parent; float blend; } m;
    m.mat = mat;
    m.parent = parent;
    m.blend = blend;
    EgoMovMat_set_target_scale(&m);
}

static __inline__ void ego_mov_mat_visit(EgoMovMat *mat, u8 mark)
{
    EgoIter m;
    m.cur = &mat->base.node;
    m.mark = mark;
    EgoMovMat_visit(&m);
}

static __inline__ void ego_mov_mat_free(EgoMovMat *mat)
{
    EgoMovMat *m = mat;
    EgoMovMat_free(&m);
}

#endif
