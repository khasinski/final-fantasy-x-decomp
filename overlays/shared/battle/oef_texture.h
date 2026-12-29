#ifndef FFX_OVL_OEF_TEXTURE_H
#define FFX_OVL_OEF_TEXTURE_H

#include "ffx/oef2.h"

static inline Oef2Texture *oef2Texture(Oef2Hdr *base, int index)
{
    return op_oef2_a_get(base, OEF2_TABLE_TEXTURES, index);
}

#endif
