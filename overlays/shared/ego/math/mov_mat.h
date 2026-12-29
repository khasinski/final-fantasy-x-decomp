#ifndef FFX_EGO_MOV_MAT_H
#define FFX_EGO_MOV_MAT_H

#include "shared/ego/task_and_control_init.h"

/* Matrix that can move over to another parent, see EgoMovMat_visit. */
typedef struct EgoMovMat {
    EgoStdMat base;             /* 0x000 */
    EgoStdMat *newParent;       /* 0x150 */
    u8 pad154[0x0C];
    EgoFloat4 turn[4];          /* 0x160 rotation from the former parent to the present one */
    EgoFloat4 position;         /* 0x1A0 under the parent */
    u8 pad1B0[4];
    float scaleFactor;          /* 0x1B4 for the scale; at a move also for the position */
    float newScaleFactor;       /* 0x1B8 takes effect at the move */
    EgoChr *character;          /* 0x1BC */
} EgoMovMat;

/* 0x14D, behind the rotation order of EgoStdMat: the next visit moves the matrix over. */
#define EGO_MOV_MAT_MOVING(mat) ((&(mat)->base.order)[1])

typedef struct {
    EgoMovMat *mat;
    EgoStdMat *parent;
    float scaleFactor;
} EgoMovMatMove;

extern void EgoMovMat_init_scaled(void *);
extern void EgoMovMat_set_target_scale(EgoMovMatMove *);
extern void EgoMovMat_visit(EgoIter *);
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

/* Moves the matrix over to another parent with the next visit. */
static __inline__ void ego_mov_mat_set_parent(EgoMovMat *mat, EgoStdMat *parent, float scaleFactor)
{
    EgoMovMatMove m;
    m.mat = mat;
    m.parent = parent;
    m.scaleFactor = scaleFactor;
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
