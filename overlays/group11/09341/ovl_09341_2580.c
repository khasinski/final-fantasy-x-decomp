#include "ego_chr_mat2.h"

/* Constructor view: float at 0x144 between two void * zeros preserves ROM store order
 * (12C, class, 150, 140, 148, 144) and exact 0x88 byte size (names/types/EgoChrMat2.md). */
typedef struct EgoChrMat2Ctor {
    EgoNode node;               /* 0x000 */
    u8 pad1C[0x110];
    EgoStdMat *parentMat;       /* 0x12C */
    u8 pad130[0x10];
    void *position;             /* 0x140 */
    float scaleZero;            /* 0x144 */
    void *rotation;             /* 0x148 */
    u8 order;                   /* 0x14C */
    u8 pad14D[3];
    EgoChr *character;          /* 0x150 */
} EgoChrMat2Ctor;

extern EgoStdMat g_root_mat;
extern EgoClass g_ego_chr_mat2_class; /* EgoChrMat2 */

void EgoChrMat2_init(EgoChrMat2Init *a)
{
    EgoChrMat2Ctor *a2 = (EgoChrMat2Ctor *)a->obj;
    EgoNode *v1 = a->parent;
    EgoChr *p08;

    a2->node.mark = 0xFF;
    a2->node.last = &a2->node;
    a2->node.first = &a2->node;
    a2->node.parent = v1;
    a2->node.b1B = 0;
    if (v1 != 0) {
        a2->node.next = v1;
        a2->node.prev = v1->last;
        if (v1->last == v1) {
            v1->first = &a2->node;
        } else {
            v1->last->next = &a2->node;
        }
        v1->last = &a2->node;
        v1->count++;
    }
    p08 = a->character;
    a2->order = 0;
    a2->parentMat = &g_root_mat;
    ((EgoNode *)a->obj)->klass = &g_ego_chr_mat2_class;
    a2->character = p08;
    a2->rotation = 0;
    a2->scaleZero = 0.0f;
    a2->position = 0;
}
