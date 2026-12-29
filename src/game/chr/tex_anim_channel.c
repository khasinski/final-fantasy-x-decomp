/* The rest of the new texture animation, whose main part is in tex_anim.c. One function moves a channel to a given
 * key image; the mouth movement of ch_calc.c uses it to switch the mouth between two images on channel 1, which
 * stands for all channels of the mouth type. The other selects the animation of a slot with its flags and restarts
 * all 64 channels when the animation changes. */
#include "common.h"
#include "ffx/yi_map.h"
#include "ffx/tex_anim.h"

typedef struct {
    s32 count;
    Chr *owner;
    TexAnimChannel ent[64];
    s8 map[64]; /* the first 32 entries are TexAnimWorkNew.map, the loop reads on */
} TexAnimChannels;

static inline void set_channel_value(TexAnimChannel *entry, int key)
{
    entry->keyIndex = key;
    entry->elapsed = 0;
    entry->extraDuration = 0;
    entry->stepX = 0.0f;
    entry->stepY = 0.0f;
    entry->offsetX = 0.0f;
    entry->offsetY = 0.0f;
    entry->timer = 0;
    entry->phase = 0;
}

void TexAnim_ResetPos(int slot, int channel, int key)
{
    TexAnimSlot *r = &g_TexAnimSlots[slot];

    if (r->header) {
        TexAnimChannels *work = r->work;
        TexAnimChannel *entry;

        if (channel == TEX_CHANNEL_MOUTH) {
            int mouth = TEX_CHANNEL_MOUTH;
            int i;

            for (i = 0; i < 64; i++) {
                if (work->map[i] == mouth) {
                    entry = &work->ent[i];
                    set_channel_value(entry, key);
                }
            }
        } else {
            entry = &work->ent[channel];
            set_channel_value(entry, key);
        }
    }
}

void tex_anim_no_set_new(int slot, int channel, int animation, int flags) {
    if (channel == TEX_CHANNEL_LOOP) {
        TexAnimSlot *r = &g_TexAnimSlots[slot];

        if (r->header != 0) {
            r->flags[animation] = flags;
            if (r->animation == 0 || r->animation != animation) {
                TexAnimChannel *ent = ((TexAnimWorkNew *)r->work)->ent;
                int i;

                r->animation = animation;
                for (i = 0; i < 64; i++, ent++) {
                    ent->keyIndex = 0;
                    ent->elapsed = 0;
                    ent->extraDuration = 0;
                    ent->timer = 0;
                    ent->offsetX = 0.0f;
                    ent->offsetY = 0.0f;
                    ent->phase = 0;
                }
            }
        }
    }
}
