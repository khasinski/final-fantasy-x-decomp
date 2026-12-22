#include "common.h"

#include "../../types/OvlSub.h"

typedef struct {
    u8 pad00[0x88];
    OvlSub *sub;
} Ovl09341Obj_2ae0;

typedef struct {
    Ovl09341Obj_2ae0 *obj;
} Arg4_09341;

extern s32 Ch_TextureSetImageBase(void *, int, int);
extern int Ch_TextureSetClutBase(void *, int, int);

int ovl_09341_2ae0(Arg4_09341 *a)
{
    void *s0 = a->obj->sub->p58;

    Ch_TextureSetImageBase(s0, -1, -1);
    return Ch_TextureSetClutBase(s0, -1, -1);
}
