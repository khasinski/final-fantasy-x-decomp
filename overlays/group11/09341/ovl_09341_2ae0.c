#include "ego_chr_ovr.h"

extern s32 Ch_TextureSetImageBase(void *, int, int);
extern int Ch_TextureSetClutBase(void *, int, int);

int EgoChrOvr_cleanup(EgoChrOvr **a)
{
    void *s0 = (*a)->chr->chr;

    Ch_TextureSetImageBase(s0, -1, -1);
    return Ch_TextureSetClutBase(s0, -1, -1);
}
