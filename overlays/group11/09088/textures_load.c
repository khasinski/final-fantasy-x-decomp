#include "common.h"
#include "shared/battle/resident_api.h"
#include "ffx/oef2.h"


void effect_load_tex_clut_counts(void *res, int textureCount, int clutCount)
{
    int i;
    for (i = 0; i < textureCount; i++) {
        op_oef2_texture_load(op_oef2_a_get(res, OEF2_TABLE_TEXTURES, i), 0);
    }
    for (i = 0; i < clutCount; i++) {
        op_oef2_clut_load(op_oef2_a_get(res, OEF2_TABLE_CLUTS, i), 0);
    }
}

void effect_load_tex_clut_offset(void *res, int base, int textureCount, int clutCount)
{
    int i;
    for (i = 0; i < textureCount; i++) {
        op_oef2_texture_load(op_oef2_a_get(res, OEF2_TABLE_TEXTURES, base + i), 0);
    }
    for (i = 0; i < clutCount; i++) {
        op_oef2_clut_load(op_oef2_a_get(res, OEF2_TABLE_CLUTS, base + i), 0);
    }
}

void effect_load_tex_clut_lists(void *res, s16 *textures, s16 *cluts)
{
    if (textures != 0) {
        while (*textures != -1) {
            op_oef2_texture_load(op_oef2_a_get(res, OEF2_TABLE_TEXTURES, *textures++), 0);
        }
    }
    if (cluts != 0) {
        while (*cluts != -1) {
            op_oef2_clut_load(op_oef2_a_get(res, OEF2_TABLE_CLUTS, *cluts++), 0);
        }
    }
}
