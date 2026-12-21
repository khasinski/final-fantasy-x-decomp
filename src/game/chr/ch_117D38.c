/* tu_024 0x117d38-0x117d78: medium; ~Ch (config/tu_map.tsv) */
#include "common.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_fx_slot.h"
#include "ffx/chr_gs_packet.h"

void Ch_TextureSetAnim(Chr *chr, int group, int index)
{
    if (chr->textureAnim != 0) {
        tex_anim_no_set(chr->textureAnimSlot, group, index);
    }
}

void Ch_TextureSetAnimTimer(Chr *chr, int value)
{
    if (chr->textureAnim != 0) {
        tex_anim_timer(chr->textureAnimSlot, value);
    }
}
