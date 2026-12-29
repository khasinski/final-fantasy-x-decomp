#include "character_matrix.h"
#include "shared/ego/node/attach.h"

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

void EgoChrMat2_init(EgoChrMat2Init *args)
{
    EgoChrMat2Ctor *node = (EgoChrMat2Ctor *)args->obj;
    EgoChr *character;

    EgoLinkChild(&node->node, args->parent);
    character = args->character;
    node->order = 0;
    node->parentMat = &g_root_mat;
    ((EgoNode *)args->obj)->klass = &g_ego_chr_mat2_class;
    node->character = character;
    node->rotation = 0;
    node->scaleZero = 0.0f;
    node->position = 0;
}
