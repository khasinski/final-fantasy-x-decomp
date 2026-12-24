/* tu_070 0x13a5d8-0x13a7e0: low; ~Atel (config/tu_map.tsv) */
/* Four helpers of the event script system. One adds up the bytes that the actors, lines, backgrounds and namespaces
 * of a script binary need, for the event setup and the battle script setup; one returns the position data of an actor
 * by its type. The other two serve the message natives: they limit the start and cancel choices of a window before it
 * opens, and close it. */
#include "common.h"
#include "ffx/atel_expansion.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"

int AtelGetActorBufferSize(ScrBlobQ *bin)
{
    int actors = AtelGetActorNumber(bin);
    int lines = AtelGetLineNumber(bin);
    int event_lines = AtelGetELineNumber(bin);
    int backgrounds = AtelGetBgNumber(bin);
    int namespaces = AtelGetNamespaceNumber(bin);
    namespaces -= actors;
    actors -= event_lines + lines + backgrounds;
    actors *= ATEL_ACTOR_BYTES;
    lines *= ATEL_LINE_BYTES;
    event_lines *= ATEL_EVENT_LINE_BYTES;
    backgrounds *= ATEL_BACKGROUND_BYTES;
    namespaces *= ATEL_NAMESPACE_BYTES;
    actors += lines;
    actors += event_lines;
    actors += backgrounds;
    return actors + namespaces;
}

ActorState *AtelGetPosWorkAdrs(Actor *a) {
    switch (a->hdr->type) {
    case 5:
    case 6:
        return &a->work.compact.position;
    case 4:
        return 0;
    default:
        return &a->st558;
    }
}

void AtelCloseMesWinWork(int id) {
    AtelMessageWindow *e = AtelGetMesWinWork(id);
    int kind = e->status;

    e->initialChoice = -1;
    e->cancelChoice = -1;
    if (kind != 0) {
        if (kind != 3) {
            e->status = 3;
            TOCloseMessageWindow(id);
        }
    }
}

int AtelSetUpMesWin(AtelMessageWindow *q, int flags) {
    int lo;
    int hi;

    if (flags & 2) {
        lo = q->options & 0xF;
        hi = q->options >> 8;
        if (lo == 0) {
            q->initialDigit = 0;
            flags &= ~0x40;
            q->cancelDigit = 0;
        } else {
            if (q->initialDigit >= lo) {
                q->initialDigit = lo - 1;
            }
            if (q->cancelDigit >= lo) {
                q->cancelDigit = lo - 1;
            }
        }
        if (hi == 0) {
            q->initialChoice = 0;
            flags &= ~2;
            q->cancelChoice = 0;
        } else {
            if (q->initialChoice >= hi) {
                q->initialChoice = hi - 1;
            }
            if (q->cancelChoice >= hi) {
                q->cancelChoice = hi - 1;
            }
        }
    }
    return flags;
}
