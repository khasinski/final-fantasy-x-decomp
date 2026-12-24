/* tu_062 0x135b90-0x135e88: low; ~Atel (config/tu_map.tsv) */
/* Callback queues of the Atel module: two queues with room for 15 named steps each. A step runs once per call until
 * it returns nonzero, then the next one moves to the front. The end of a battle puts its steps for music, sounds, map
 * and characters into queue 0, and equipment menus use it to refresh the equipment; AtelExecCtrlEvent and
 * AtelExecMenuCtrl run it. */
#include "common.h"
#include "ffx/atel_expansion.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"

void AtelClearCallbackQue(int i) {
    AtelCallbackEntry *e = g_AtelCallbackQueues[i].entries;
    int j;

    for (j = ATEL_QUEUE_SLOTS - 1; j >= 0; j--) {
        e->fn = 0;
        e->state = 0;
        e->name[0] = 0;
        e++;
    }
}

void AtelClearCallbackQueAll(void) {
    int i;

    for (i = 0; i < ATEL_QUEUE_COUNT; i++) {
        AtelClearCallbackQue(i);
    }
}

void AtelRegistCallbackQue2(int i, AtelQueueCallback fn, char *name) {
    int n;

    for (n = 0; n < ATEL_QUEUE_CAPACITY; n++) {
        if (g_AtelCallbackQueues[i].entries[n].fn == 0) {
            g_AtelCallbackQueues[i].entries[n].fn = fn;
            g_AtelCallbackQueues[i].entries[n].state = 0;
            strncpy(g_AtelCallbackQueues[i].entries[n].name, name, ATEL_CALLBACK_NAME_BYTES - 1);
            g_AtelCallbackQueues[i].entries[n].name[ATEL_CALLBACK_NAME_BYTES - 1] = 0;
            g_AtelCallbackQueues[i].entries[n + 1].fn = 0;
            break;
        }
    }
}

void AtelRegistCallbackQue(int i, AtelQueueCallback fn) {
    AtelRegistCallbackQue2(i, fn, g_AtelCallbackQueDefaultName);
}

s32 AtelExecCallbackQue(s32 i) {
    AtelCallbackEntry *dst = g_AtelCallbackQueues[i].entries;
    int n;
    s32 ret;

    if (dst->fn != 0) {
        if (dst->fn(&g_AtelCallbackQueues[i].entries[0].state) != 0) {
            AtelCallbackEntry *src = &g_AtelCallbackQueues[i].entries[1];

            for (n = 0; n < ATEL_QUEUE_CAPACITY; n++) {
                dst->fn = src->fn;
                dst->state = src->state;
                strcpy(dst->name, src->name);
                src++;
                dst++;
            }
            g_AtelCallbackQueues[i].entries[ATEL_QUEUE_CAPACITY].fn = 0;
        }
        ret = (g_AtelCallbackQueues[i].entries[0].fn == 0);
    } else {
        ret = 1;
    }
    return ret;
}

int AtelCheckCallbackQue(int i) {
    return g_AtelCallbackQueues[i].entries[0].fn != 0;
}

int AtelGetCallbackQueState(int i) {
    if (g_AtelCallbackQueues[i].entries[0].fn != 0) {
        return g_AtelCallbackQueues[i].entries[0].state;
    }
    return 0;
}

char *AtelGetCallbackQueName(int i) {
    if (g_AtelCallbackQueues[i].entries[0].fn != 0) {
        return g_AtelCallbackQueues[i].entries[0].name;
    }
    return g_AtelCallbackQueNoneName;
}

s32 AtelCountCallbackQue(s32 arg0) {
    AtelCallbackEntry *entry;
    s32 index;
    s32 count;

    count = 0;
    index = 0;
    entry = g_AtelCallbackQueues[arg0].entries;
    if (entry->fn != 0) {
        count = 1;
        do {
            index += 1;
            if (index >= ATEL_QUEUE_SLOTS) {
                break;
            }
            entry++;
            if (entry->fn == 0) {
                break;
            }
            count += 1;
        } while (1);
    }
    return count;
}

void AtelWalkCallbackQueStub(s32 a)
{
    s32 remaining;

    remaining = AtelCountCallbackQue(a);
    if (remaining > 0)
    {
        do
        {
            remaining -= 1;
        } while (remaining != 0);
    }
}

int AtelIsCallbackQue(void) {
    return AtelCheckCallbackQue(0);
}
