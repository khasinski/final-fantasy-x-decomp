/* tu_062 0x135b90-0x135e88: low; ~Atel (config/tu_map.tsv) */
#include "common.h"
#include "ffx/atel_expansion.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"

void AtelClearCallbackQue(int i) {
    AtelCallbackEntry *e = D_0058CF48[i].entries;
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
        if (D_0058CF48[i].entries[n].fn == 0) {
            D_0058CF48[i].entries[n].fn = fn;
            D_0058CF48[i].entries[n].state = 0;
            func_002F0C10(D_0058CF48[i].entries[n].name, name, ATEL_CALLBACK_NAME_BYTES - 1);
            D_0058CF48[i].entries[n].name[ATEL_CALLBACK_NAME_BYTES - 1] = 0;
            D_0058CF48[i].entries[n + 1].fn = 0;
            break;
        }
    }
}

void AtelRegistCallbackQue(int i, AtelQueueCallback fn) {
    AtelRegistCallbackQue2(i, fn, D_0056A510);
}

s32 AtelExecCallbackQue(s32 i) {
    AtelCallbackEntry *dst = D_0058CF48[i].entries;
    int n;
    s32 ret;

    if (dst->fn != 0) {
        if (dst->fn(&D_0058CF48[i].entries[0].state) != 0) {
            AtelCallbackEntry *src = &D_0058CF48[i].entries[1];

            for (n = 0; n < ATEL_QUEUE_CAPACITY; n++) {
                dst->fn = src->fn;
                dst->state = src->state;
                func_002F072C(dst->name, src->name);
                src++;
                dst++;
            }
            D_0058CF48[i].entries[ATEL_QUEUE_CAPACITY].fn = 0;
        }
        ret = (D_0058CF48[i].entries[0].fn == 0);
    } else {
        ret = 1;
    }
    return ret;
}

int AtelCheckCallbackQue(int i) {
    return D_0058CF48[i].entries[0].fn != 0;
}

int AtelGetCallbackQueState(int i) {
    if (D_0058CF48[i].entries[0].fn != 0) {
        return D_0058CF48[i].entries[0].state;
    }
    return 0;
}

char *AtelGetCallbackQueName(int i) {
    if (D_0058CF48[i].entries[0].fn != 0) {
        return D_0058CF48[i].entries[0].name;
    }
    return D_0056A518;
}

s32 AtelCountCallbackQue(s32 arg0) {
    AtelCallbackEntry *entry;
    s32 index;
    s32 count;

    count = 0;
    index = 0;
    entry = D_0058CF48[arg0].entries;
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

void func_00135E28(s32 a)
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
