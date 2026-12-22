/* EE Battle-Effect Overlay: group 0x11, file 09141 (shared -O0 helper)
 * .text: 0x01B08398..0x01B08400 (1 function, 104B).
 */
#include "ego.h"

typedef struct {
    EgoClass *klass;           /* 0x00 */
    u8 pad04[0x1C];
    s32 w20;            /* 0x20 */
    s32 pad24;          /* 0x24 */
    unsigned long d28[1];  /* 0x28 */
} EgoChrAng;

typedef struct {
    EgoChrAng *p; /* 0x00 */
} Ovl9141Arg8398;

extern EgoClass D_01B01110; /* EgoChrAng */
extern void EgoIVec_init(Ovl9141Arg8398 *arg);

void EgoChrAng_init(Ovl9141Arg8398 *arg)
{
    EgoIVec_init(arg);
    arg->p->klass = &D_01B01110;
    arg->p->w20 = 0;
    *(unsigned long *)((u8 *)arg->p + 0x28) = 0; /* DEBT(CAST): -O0 requires explicit addiu; direct member access shrinks .text by 4B */
}
