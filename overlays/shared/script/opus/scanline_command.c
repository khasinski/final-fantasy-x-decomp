#include "shared/draw/mesh/shard_types.h"

#ifdef FFX_EFFECT_EARLY_SPRITES
void opus_scanline_sprites_draw_split(u_long64 *tex);
#else
void opus_scanline_sprites_draw_split(u_long64 *tex, int alpha);
void opus_scanline_sprites_draw_wave(ScriptSub *sub, int alpha);
#endif

s16 *opus_cmd_scanline_sprites(ScriptThread *th, s16 *pc)
{
    ScriptSub *sub = th->sub;
    void *res = th->pool.resources[sub->resourceIndex].effect;

    switch ((s16)th->flags & 0xF000) {
    case 0x1000:
#ifdef FFX_EFFECT_EARLY_SPRITES
        /* The two-word command predates the alpha argument and wave mode. */
        opus_scanline_sprites_draw_split(op_oef2_a_get(res, OEF2_TABLE_TEXTURES, pc[1]));
        pc += 2;
        break;
#else
        opus_scanline_sprites_draw_split(op_oef2_a_get(res, OEF2_TABLE_TEXTURES, pc[1]), pc[2]);
        pc += 3;
        break;
    case 0x2000:
        opus_scanline_sprites_draw_wave(sub, pc[1]);
        pc += 2;
        break;
#endif
    }
    return pc;
}
