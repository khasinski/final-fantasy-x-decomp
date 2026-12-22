/* tu_286 0x266a48-0x266eb8: low; unk_266A48; split at 0x266eb8: flag split: func_00266EB8 needs -fno-schedule-insns -fno-schedule-insns2 (config/cflags.txt), the functions before it do not (config/tu_map.tsv) */
#include "common.h"
#include "ffx/particle_vector.h"
#include "ffx/particle_abm_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/status_history.h"
#include "ffx/particle_light.h"
#include "ffx/particle_tables.h"
#include "ffx/particle_work_ext.h"

int NkzAeonGainStr(int a, int b)
{
    int n = b;

    switch (a) {
    case 8:
        n = b / 2;
        break;
    case 9:
        n = b / 2;
        break;
    case 10:
        n = b / 2;
        break;
    case 11:
        n = b / 2;
        break;
    case 12:
        n = b / 2;
        break;
    case 13:
        n = b / 2;
        break;
    case 14:
        n = b / 2;
        break;
    case 15:
        n = b / 2;
        break;
    case 16:
        n = b / 2;
        break;
    case 17:
        n = b / 2;
        break;
    default:
        func_002EF240(g_NkzIllegalPcNumberFmt, a);
        n = 100;
        break;
    }
    if (n == 0) {
        n = 1;
    }
    return n;
}

int NkzAeonGainDef(int a, int b)
{
    int n = b;

    switch (a) {
    case 8:
        n = b / 2;
        break;
    case 9:
        n = b / 2;
        break;
    case 10:
        n = b / 2;
        break;
    case 11:
        n = b / 2;
        break;
    case 12:
        n = b / 2;
        break;
    case 13:
        n = b / 2;
        break;
    case 14:
        n = b / 2;
        break;
    case 15:
        n = b / 2;
        break;
    case 16:
        n = b / 2;
        break;
    case 17:
        n = b / 2;
        break;
    default:
        func_002EF240(g_NkzIllegalPcNumberFmt, a);
        n = 100;
        break;
    }
    if (n == 0) {
        n = 1;
    }
    return n;
}

int NkzAeonGainMag(int a, int b)
{
    int n = b;

    switch (a) {
    case 8:
        n = b / 2;
        break;
    case 9:
        n = b / 2;
        break;
    case 10:
        n = b / 2;
        break;
    case 11:
        n = b / 2;
        break;
    case 12:
        n = b / 2;
        break;
    case 13:
        n = b / 2;
        break;
    case 14:
        n = b / 2;
        break;
    case 15:
        n = b / 2;
        break;
    case 16:
        n = b / 2;
        break;
    case 17:
        n = b / 2;
        break;
    default:
        func_002EF240(g_NkzIllegalPcNumberFmt, a);
        n = 100;
        break;
    }
    if (n == 0) {
        n = 1;
    }
    return n;
}

int NkzAeonGainMDef(int a, int b)
{
    int n = b;

    switch (a) {
    case 8:
        n = b / 2;
        break;
    case 9:
        n = b / 2;
        break;
    case 10:
        n = b / 2;
        break;
    case 11:
        n = b / 2;
        break;
    case 12:
        n = b / 2;
        break;
    case 13:
        n = b / 2;
        break;
    case 14:
        n = b / 2;
        break;
    case 15:
        n = b / 2;
        break;
    case 16:
        n = b / 2;
        break;
    case 17:
        n = b / 2;
        break;
    default:
        func_002EF240(g_NkzIllegalPcNumberFmt, a);
        n = 100;
        break;
    }
    if (n == 0) {
        n = 1;
    }
    return n;
}

int NkzAeonGainAgi(int a, int b)
{
    int n = b;

    switch (a) {
    case 8:
        n = b / 2;
        break;
    case 9:
        n = b / 2;
        break;
    case 10:
        n = b / 2;
        break;
    case 11:
        n = b / 2;
        break;
    case 12:
        n = b / 2;
        break;
    case 13:
        n = b / 2;
        break;
    case 14:
        n = b / 2;
        break;
    case 15:
        n = b / 2;
        break;
    case 16:
        n = b / 2;
        break;
    case 17:
        n = b / 2;
        break;
    default:
        func_002EF240(g_NkzIllegalPcNumberFmt, a);
        n = 100;
        break;
    }
    if (n == 0) {
        n = 1;
    }
    return n;
}

int NkzAeonGainEva(int a, int b)
{
    int n = b;

    switch (a) {
    case 8:
        n = b / 2;
        break;
    case 9:
        n = b / 2;
        break;
    case 10:
        n = b / 2;
        break;
    case 11:
        n = b / 2;
        break;
    case 12:
        n = b / 2;
        break;
    case 13:
        n = b / 2;
        break;
    case 14:
        n = b / 2;
        break;
    case 15:
        n = b / 2;
        break;
    case 16:
        n = b / 2;
        break;
    case 17:
        n = b / 2;
        break;
    default:
        func_002EF240(g_NkzIllegalPcNumberFmt, a);
        n = 100;
        break;
    }
    if (n == 0) {
        n = 1;
    }
    return n;
}

int NkzAeonGainAcc(int a, int b)
{
    int n = b;

    switch (a) {
    case 8:
        n = b / 2;
        break;
    case 9:
        n = b / 2;
        break;
    case 10:
        n = b / 2;
        break;
    case 11:
        n = b / 2;
        break;
    case 12:
        n = b / 2;
        break;
    case 13:
        n = b / 2;
        break;
    case 14:
        n = b / 2;
        break;
    case 15:
        n = b / 2;
        break;
    case 16:
        n = b / 2;
        break;
    case 17:
        n = b / 2;
        break;
    default:
        func_002EF240(g_NkzIllegalPcNumberFmt, a);
        n = 100;
        break;
    }
    if (n == 0) {
        n = 1;
    }
    return n;
}

int NkzAeonGainLuck(int a, int b)
{
    int n = b;

    switch (a) {
    case 8:
        n = b / 2;
        break;
    case 9:
        n = b / 2;
        break;
    case 10:
        n = b / 2;
        break;
    case 11:
        n = b / 2;
        break;
    case 12:
        n = b / 2;
        break;
    case 13:
        n = b / 2;
        break;
    case 14:
        n = b / 2;
        break;
    case 15:
        n = b / 2;
        break;
    case 16:
        n = b / 2;
        break;
    case 17:
        n = b / 2;
        break;
    default:
        func_002EF240(g_NkzIllegalPcNumberFmt, a);
        n = 100;
        break;
    }
    if (n == 0) {
        n = 1;
    }
    return n;
}

int NkzGetWeaponSellPrice(int a, int b)
{
    int n = b / 4;

    if (n == 0) {
        n = 1;
    }
    return n;
}

int NkzGetItemSellPrice(int a, int b)
{
    int n = b / 4;

    if (n == 0) {
        n = 1;
    }
    return n;
}

void pppCallbackListRun(ObjTable *tbl)
{
    ListNode *n;
    int frame;
    u8 unused[0x20]; /* DEBT(PADDING): the original frame has 32 more bytes */
    int i;

    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    frame = tbl->u.head.frame;
    n = tbl->prev;
    for (i = 0; i < tbl->u.head.count; i++) {
        n->callback(n->u.context, i, frame);
        n = n->prev;
    }
    tbl->u.head.frame++;
}

void pppCallbackListInit(ListNode *n)
{
    n->next = n;
    n->prev = n;
    n->u.head.count = 0;
    n->u.head.frame = 0;
}
