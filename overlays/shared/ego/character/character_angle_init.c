/* EE Battle-Effect Overlay: group 0x11, file 09141 (shared -O0 helper)
 * .text: 0x01B08398..0x01B08400 (1 function, 104B).
 */
#include "shared/ego/ego.h"

typedef struct {
    EgoClass *klass;           /* 0x00 */
    u8 pad04[0x1C];
    s32 pitch;            /* 0x20 */
    s32 yaw;          /* 0x24 */
    unsigned long rollAndW[1];  /* 0x28 */
} EgoChrAng;

typedef struct {
    EgoChrAng *node; /* 0x00 */
} EgoChrAngInit;

extern EgoClass g_ego_chr_ang_class; /* EgoChrAng */
extern void EgoChrAng_init_base(EgoChrAngInit *arg);

void EgoChrAng_init(EgoChrAngInit *arg)
{
    EgoChrAng_init_base(arg);
    arg->node->klass = &g_ego_chr_ang_class;
    arg->node->pitch = 0;
    *arg->node->rollAndW = 0;
}
