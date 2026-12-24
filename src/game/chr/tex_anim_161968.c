#include "common.h"
#include "ffx/yi_map.h"
#include "ffx/tex_anim.h"

typedef struct {
    s32 count;
    Chr *owner;
    TexAnimChannel ent[64];
    s8 flags[64];
} TexAnimChannels;

static inline void set_channel_value(TexAnimChannel *entry, int value)
{
    entry->keyIndex = value;
    entry->elapsed = 0;
    entry->extraDuration = 0;
    entry->stepX = 0.0f;
    entry->stepY = 0.0f;
    entry->offsetX = 0.0f;
    entry->offsetY = 0.0f;
    entry->timer = 0;
    entry->phase = 0;
}

void TexAnim_ResetPos(int slot, int channel, int value)
{
    TexAnimSlot *r = &g_TexAnimSlots[slot];

    if (r->header) {
        TexAnimChannels *work = r->work;
        TexAnimChannel *entry;

        if (channel == 1) {
            s8 *end;
            TexAnimChannel *current;
            int active;
            s8 *flag;

            end = work->flags + 64;
            /* DEBT(ORDER): keep the end pointer in a register before setting up the two cursors. */
            __asm__("");
            current = work->ent;
            active = 1;
            flag = work->flags;
            do {
                if (*flag++ == active) {
                    entry = current;
                    set_channel_value(entry, value);
                }
                current++;
            } while ((sptr)flag < (sptr)end);
        } else {
            entry = &work->ent[channel];
            set_channel_value(entry, value);
        }
    }
}

void tex_anim_no_set_new(int a0, int a1, int a2, int a3) {
    if (a1 == 4) {
        TexAnimSlot *r = &g_TexAnimSlots[a0];

        if (r->header != 0) {
            r->flags[a2] = a3;
            if (r->animation == 0 || r->animation != a2) {
                TexAnimChannel *ent = ((TexAnimWorkNew *)r->work)->ent;
                int i;

                r->animation = a2;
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
