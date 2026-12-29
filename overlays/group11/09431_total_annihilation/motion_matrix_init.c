#include "shared/ego/ego.h"

#include "shared/battle/resident_api.h"
#include "ego_nodes.h"
typedef struct EgoMovMat {
    EgoClass *klass;              /* 0x000 */
    struct EgoMovMat *prev;   /* 0x004 */
    struct EgoMovMat *next;   /* 0x008 */
    struct EgoMovMat *tail;   /* 0x00C */
    struct EgoMovMat *head;   /* 0x010 */
    struct EgoMovMat *parent; /* 0x014 */
    u16 child_count;          /* 0x018 */
    u8 visit_id;              /* 0x01A */
    u8 b1B;                   /* 0x01B */
    u8 pad1C[0x04];           /* 0x01C */
    float localMatrix[4][4];          /* 0x020 */
    float localRotation[4][4];          /* 0x060 */
    float worldMatrix[4][4];          /* 0x0A0 */
    float worldRotation[4][4];          /* 0x0E0 */
    float v120[3];            /* 0x120 */
    void *p12C;               /* 0x12C */
    float v130[4];            /* 0x130 */
    struct EgoMovMat *p140;   /* 0x140 */
    void *p144;               /* 0x144 */
    void *p148;               /* 0x148 */
    u8 b14C;                  /* 0x14C */
    u8 pad14D[3];             /* 0x14D */
    float f150;               /* 0x150 */
    struct EgoMovMat *p154;   /* 0x154 */
} EgoMovMat;

typedef struct InitMsg20610 {
    EgoMovMat *node;
    EgoMovMat *parent;
    EgoMovMat *p08;
    EgoMovMat *p0C;
} InitMsg20610;

extern EgoClass g_ego_mov_mat_class; /* EgoMovMat */

static inline void link_node(EgoMovMat *n, EgoMovMat *parent)
{
    n->visit_id = 0xFF;
    n->head = n;
    n->tail = n;
    n->parent = parent;
    n->b1B = 0;
    if (parent != 0) {
        n->prev = parent;
        n->next = parent->head;
        if (parent->head == parent) {
            parent->tail = n;
        } else {
            parent->head->prev = n;
        }
        parent->head = n;
        parent->child_count++;
    }
}

void EgoMovMat_init(InitMsg20610 *msg)
{
    EgoMovMat *n = msg->node;

    link_node(n, msg->parent);
    n->p144 = g_ego_unit_scale;
    n->p140 = msg->p08;
    n->p154 = msg->p0C;
    n->p148 = g_root_rot;
    n->p12C = g_root_mat;
    n->b14C = 0;
    n->f150 = 0.0f;
    n->worldMatrix[1][0] = 0.0f;
    n->worldMatrix[1][2] = 0.0f;
    n->worldMatrix[1][3] = 0.0f;
    n->v120[2] = 0.0f;
    n->v120[1] = 0.0f;
    n->v120[0] = 0.0f;
    n->worldMatrix[1][1] = 1.0f;
    sceVu0UnitMatrix(n->localRotation);
    sceVu0CopyMatrix(n->worldRotation, n->localRotation);
    sceVu0CopyMatrix(n->localMatrix, n->localRotation);
    sceVu0CopyVector(n->v130, g_ego_unit_scale + 0x20);
    msg->node->klass = &g_ego_mov_mat_class;
}

void EgoMovMat_free(void *msg)
{
}
