/* Shared 09339-family -O0 init helper (136 B, 6 containers). */
#include "ego.h"

typedef struct {
    EgoClass *klass;
    u8 pad04[0x28];
    float f2c;
    u32 w30;
    u32 w34;
} EgoOptpos;

typedef struct {
    EgoOptpos *obj;
    u32 w04;
    u32 w08;
    u32 w0c;
} OvlArgs_09339_33c8;

extern EgoClass g_ego_optpos_class; /* EgoOptpos */
extern void EgoNode_attach(OvlArgs_09339_33c8 *);

void EgoOptpos_init(OvlArgs_09339_33c8 *a0)
{
    a0->obj->klass = &g_ego_optpos_class;
    EgoNode_attach(a0);
    a0->obj->f2c = 1.0f;
    a0->obj->w30 = a0->w08;
    a0->obj->w34 = a0->w0c;
}
