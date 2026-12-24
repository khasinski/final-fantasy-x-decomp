/* tu_076 0x143910-0x143bd0: low; unk_143910 (config/tu_map.tsv) */
/* Script debugger support: up to four breakpoints per script controller. Setting one saves the opcode at that address
 * and writes opcode 0x40 there; clearing it writes the saved opcode back. On opcode 0x40 the script interpreter stops
 * the actor, and for event and menu scripts the whole controller stops running. Nothing outside this file calls these
 * functions. */
#include "common.h"
#include "ffx/atel_expansion.h"
#include "ffx/atel_movie.h"

int AtelFindBreakPointer(int id, int b, int a) {
    AtelBreakpoint *e;
    int i;

    AtelGetBasicWork(id);
    e = g_AtelCurCtrlWork->breakpoints;
    for (i = 0; i < 4; i++, e++) {
        if (e->key == a && e->subkey == b) {
            return i;
        }
    }
    return -1;
}

int AtelFindBreakPointerFromPC(int id, int off) {
    char *p = AtelGetCodeAddress(AtelGetBasicWork(id), off);
    AtelBreakpoint *e = g_AtelCurCtrlWork->breakpoints;
    int i;

    for (i = 0; i < 4; i++, e++) {
        if (e->key >= 0 && e->address == p) {
            return i;
        }
    }
    return -1;
}

void AtelRegistBreakPointer(int id, int slot, int a, int b, int c) {
    Actor *work;
    int prev;
    char *p;
    int max = 3;

    if (slot < 0) {
        slot = 0;
    }
    if (slot > max) {
        slot = max;
    }
    work = AtelGetBasicWork(id);
    prev = g_AtelCurCtrlWork->breakpoints[slot].key;
    g_AtelCurCtrlWork->breakpoints[slot].key = c;
    g_AtelCurCtrlWork->breakpoints[slot].subkey = b;
    g_AtelCurCtrlWork->breakpoints[slot].resume = 0;
    if (c >= 0) {
        p = AtelGetCodeAddress(work, a);
        g_AtelCurCtrlWork->breakpoints[slot].address = p;
        g_AtelCurCtrlWork->breakpoints[slot].savedOpcode = *p;
        *p = 0x40;
    } else if (prev >= 0) {
        p = g_AtelCurCtrlWork->breakpoints[slot].address;
        *p = g_AtelCurCtrlWork->breakpoints[slot].savedOpcode;
    }
}

void AtelClearBreakPointer(int id, int slot) {
    AtelRegistBreakPointer(id, slot, 0, 0, -1);
}

int AtelFindFreeBreakPointer(void) {
    int i;

    for (i = 0; i < 4; i++) {
        if (g_AtelCurCtrlWork->breakpoints[i].key < 0) {
            return i;
        }
    }
    return -1;
}

int AtelClearBreakPointerFromPC(int id, int off) {
    int i = 0;
    char *p = AtelGetCodeAddress(AtelGetBasicWork(id), off);
    AtelBreakpoint *e;

    e = g_AtelCurCtrlWork->breakpoints;
    do {
        if (e->key >= 0 && e->address == p) {
            AtelClearBreakPointer(id, i);
        }
        i++;
        e++;
    } while (i < 4);
    return -1;
}
