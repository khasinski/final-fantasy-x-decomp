/* tu_286 0x266a48-0x266eb8: low; unk_266A48; the callback list is one module with _266EB8 and _266EE8; the split at 0x266eb8 was made for scheduler flags that the code does not need (config/tu_map.tsv) */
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
        printf(g_NkzIllegalPcNumberFmt, a);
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
        printf(g_NkzIllegalPcNumberFmt, a);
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
        printf(g_NkzIllegalPcNumberFmt, a);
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
        printf(g_NkzIllegalPcNumberFmt, a);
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
        printf(g_NkzIllegalPcNumberFmt, a);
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
        printf(g_NkzIllegalPcNumberFmt, a);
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
        printf(g_NkzIllegalPcNumberFmt, a);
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
        printf(g_NkzIllegalPcNumberFmt, a);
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
    u8 unused[0x20]; /* DEBT(PADDING): the original frame has 32 unused bytes (without them 12 off, all stack offsets) */
    int i;

    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    frame = tbl->frame;
    n = tbl->prev;
    for (i = 0; i < tbl->count; i++) {
        n->callback(n->context, i, frame);
        n = n->prev;
    }
    tbl->frame++;
}

void pppCallbackListInit(ObjTable *tbl)
{
    tbl->next = (ListNode *)tbl;
    tbl->prev = (ListNode *)tbl;
    tbl->count = 0;
    tbl->frame = 0;
}
