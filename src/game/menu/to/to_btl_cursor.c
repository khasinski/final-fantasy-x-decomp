/* tu_245 0x21f9a8-0x21fdd8: low; ~TOBtlInitActiveChrCursor (config/tu_map.tsv) */
/* The rotating marker over the head of the character whose turn it is in the battle menu. A small 3D triangle turns
 * around the vertical axis, is projected with the battle camera and is drawn only if all its corners are on the
 * screen. The battle window code in to_btl_menu.c sets it up, turns it every frame and draws it. */
#include "common.h"
#include "ffx/menu_aeon.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_to_ext.h"
#include "ffx/menu_popup.h"
#include "ffx/menu_layout.h"
#include "ffx/menu_screens.h"

void TOBtlInitActiveChrCursor(void)
{
    g_TOBtlActiveChrCursorVtxTop[0] = 0;
    g_TOBtlActiveChrCursorVtxTop[1] = -0.3f;
    g_TOBtlActiveChrCursorVtxTop[2] = 0;
    g_TOBtlActiveChrCursorVtxTop[3] = 1.0f;
    g_TOBtlActiveChrCursorVtxLeft[0] = -1.0f;
    g_TOBtlActiveChrCursorVtxLeft[1] = -2.3f;
    g_TOBtlActiveChrCursorVtxLeft[2] = 0;
    g_TOBtlActiveChrCursorVtxLeft[3] = 1.0f;
    g_TOBtlActiveChrCursorVtxRight[0] = 1.0f;
    g_TOBtlActiveChrCursorVtxRight[1] = -2.3f;
    g_TOBtlActiveChrCursorVtxRight[2] = 0;
    g_TOBtlActiveChrCursorVtxRight[3] = 1.0f;
    g_TOBtlActiveChrCursorVtx2Top[0] = 0;
    g_TOBtlActiveChrCursorVtx2Top[1] = 0;
    g_TOBtlActiveChrCursorVtx2Top[2] = 0.1f;
    g_TOBtlActiveChrCursorVtx2Top[3] = 1.0f;
    g_TOBtlActiveChrCursorVtx2Left[0] = -1.1f;
    g_TOBtlActiveChrCursorVtx2Left[1] = -2.2f;
    g_TOBtlActiveChrCursorVtx2Left[2] = 0.1f;
    g_TOBtlActiveChrCursorVtx2Left[3] = 1.0f;
    g_TOBtlActiveChrCursorVtx2Right[0] = 1.1f;
    g_TOBtlActiveChrCursorVtx2Right[1] = -2.2f;
    g_TOBtlActiveChrCursorVtx2Right[2] = 0.1f;
    g_TOBtlActiveChrCursorVtx2Right[3] = 1.0f;
    TOSeqGetColor(2, g_TOBtlActiveChrCursorSeqDum75, &g_TOBtlActiveChrCursorColorA);
    TOSeqGetColor(2, g_TOBtlActiveChrCursorSeqDum76, &g_TOBtlActiveChrCursorColorB);
    TOSeqGetColor(2, g_TOBtlActiveChrCursorSeqDum77, &g_TOBtlActiveChrCursorColorC);
    TOSeqGetColor(2, g_TOBtlActiveChrCursorSeqDum78, &g_TOBtlActiveChrCursorColorD);
}

void TOBtlCtrlActiveChrCursor(void)
{
    g_TOBtlActiveChrCursorAng[1] += 0.10471976f;
    if (g_TOBtlActiveChrCursorAng[1] > 3.1415927f) {
        g_TOBtlActiveChrCursorAng[1] -= 6.2831855f;
    }
}

void TOBtlDrawActiveChrCursor(int character)
{
    int x[3], y[3];
    int i;

    MsGetChrHeadPos(character, g_TOBtlActiveChrHeadPos);
    MsCopyScreenMatrix(g_TOBtlScreenMtx);
    MsCopyCameraMatrix(g_TOBtlCameraMtx);
    sceVu0UnitMatrix(g_TOBtlActiveChrCursorUnitMtx);
    sceVu0RotMatrix(g_TOBtlActiveChrCursorWorldMtx, g_TOBtlActiveChrCursorUnitMtx, g_TOBtlActiveChrCursorAng);
    sceVu0TransMatrix(g_TOBtlActiveChrCursorWorldMtx, g_TOBtlActiveChrCursorWorldMtx, g_TOBtlActiveChrHeadPos);
    sceVu0MulMatrix(g_TOBtlActiveChrCursorViewMtx, g_TOBtlCameraMtx, g_TOBtlActiveChrCursorWorldMtx);
    sceVu0MulMatrix(g_TOBtlActiveChrCursorScreenMtx, g_TOBtlScreenMtx, g_TOBtlActiveChrCursorViewMtx);
    if (MsRotTransPers(g_TOBtlActiveChrCursorScrTop, g_TOBtlActiveChrCursorScreenMtx, g_TOBtlActiveChrCursorVtxTop, 1) <= 0.0f) return;
    if (MsRotTransPers(g_TOBtlActiveChrCursorScrLeft, g_TOBtlActiveChrCursorScreenMtx, g_TOBtlActiveChrCursorVtxLeft, 1) <= 0.0f) return;
    if (MsRotTransPers(g_TOBtlActiveChrCursorScrRight, g_TOBtlActiveChrCursorScreenMtx, g_TOBtlActiveChrCursorVtxRight, 1) <= 0.0f) return;
    if (MsGetActiveCursorFlag(g_TOBtlActiveChrIdx) == 1) return;

    x[0] = (g_TOBtlActiveChrCursorScrTop[0] >> 4) - MENU_ORIGIN_X;
    x[1] = (g_TOBtlActiveChrCursorScrLeft[0] >> 4) - MENU_ORIGIN_X;
    x[2] = (g_TOBtlActiveChrCursorScrRight[0] >> 4) - MENU_ORIGIN_X;
    y[0] = (g_TOBtlActiveChrCursorScrTop[1] >> 4) - MENU_ORIGIN_Y;
    y[1] = (g_TOBtlActiveChrCursorScrLeft[1] >> 4) - MENU_ORIGIN_Y;
    y[2] = (g_TOBtlActiveChrCursorScrRight[1] >> 4) - MENU_ORIGIN_Y;
    for (i = 0; i < 3; i++) {
        if ((unsigned)(x[i] - 1) >= 0x1FE) return;
        if ((unsigned)(y[i] - 1) >= 0x19F) return;
    }
    TODrawScissorXYWH(0, 0, MENU_SCREEN_W - 1, MENU_SCREEN_H - 1);
    TOMkpActiveChrCursor(x[0], y[0], x[1], y[1], x[2], y[2], g_TOBtlActiveChrCursorColorA, g_TOBtlActiveChrCursorColorB);
}
