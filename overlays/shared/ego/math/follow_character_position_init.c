/* EE Battle-Effect Overlay: group 0x11, file 09141 (shared -O0 helper)
 * .text: 0x01B07190..0x01B071E8 (1 function, 88B).
 */
#include "common.h"

typedef struct {
    u8 pad00[0x2C];
    float w;          /* 0x2C */
    u8 pad30;
    u8 flags;             /* 0x31 */
} EgoChrPos;

typedef struct {
    EgoChrPos *node; /* 0x00 */
} EgoChrPosInit;

extern void EgoNode_attach(EgoChrPosInit *arg);

void EgoChrPos_init_base(register EgoChrPosInit *arg)
{
    EgoNode_attach(arg);
    arg->node->w = 1.0f;
    arg->node->flags = 0;
}
