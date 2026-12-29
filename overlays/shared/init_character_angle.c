/* EE Battle-Effect Overlay: group 0x11, file 09141 (shared -O0 helper)
 * .text: 0x01B08398..0x01B08400 (1 function, 104B).
 */
#include "shared/ego/ego.h"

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

extern EgoClass g_ego_chr_ang_class; /* EgoChrAng */
extern void EgoChrAng_init_base(Ovl9141Arg8398 *arg);

void EgoChrAng_init(Ovl9141Arg8398 *arg)
{
    EgoChrAng_init_base(arg);
    arg->p->klass = &g_ego_chr_ang_class;
    arg->p->w20 = 0;
    *arg->p->d28 = 0;
}
