/* tu_245 0x21f9a8-0x21fdd8: low; ~TOBtlInitActiveChrCursor (config/tu_map.tsv) */
#include "common.h"
#include "ffx/menu_aeon.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_to_ext.h"
#include "ffx/menu_popup.h"
#include "ffx/menu_layout.h"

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
    D_00692980[0] = 0;
    D_00692980[1] = 0;
    D_00692980[2] = 0.1f;
    D_00692980[3] = 1.0f;
    D_00692990[0] = -1.1f;
    D_00692990[1] = -2.2f;
    D_00692990[2] = 0.1f;
    D_00692990[3] = 1.0f;
    D_006929A0[0] = 1.1f;
    D_006929A0[1] = -2.2f;
    D_006929A0[2] = 0.1f;
    D_006929A0[3] = 1.0f;
    TOSeqGetColor(2, D_00571178, &g_TOBtlActiveChrCursorColorA);
    TOSeqGetColor(2, D_00571180, &g_TOBtlActiveChrCursorColorB);
    TOSeqGetColor(2, D_00571188, &D_00692BF8);
    TOSeqGetColor(2, D_00571190, &D_00692BFC);
}

void TOBtlCtrlActiveChrCursor(void)
{
    g_TOBtlActiveChrCursorAng.ang += 0.10471976f;
    if (g_TOBtlActiveChrCursorAng.ang > 3.1415927f) {
        g_TOBtlActiveChrCursorAng.ang -= 6.2831855f;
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
    sceVu0RotMatrix(D_00692A10, g_TOBtlActiveChrCursorUnitMtx, &g_TOBtlActiveChrCursorAng);
    sceVu0TransMatrix(D_00692A10, D_00692A10, g_TOBtlActiveChrHeadPos);
    sceVu0MulMatrix(D_00692A50, g_TOBtlCameraMtx, D_00692A10);
    sceVu0MulMatrix(D_00692AD0, g_TOBtlScreenMtx, D_00692A50);
    if (MsRotTransPers(g_TOBtlActiveChrCursorScrTop, D_00692AD0, g_TOBtlActiveChrCursorVtxTop, 1) <= 0.0f) return;
    if (MsRotTransPers(g_TOBtlActiveChrCursorScrLeft, D_00692AD0, g_TOBtlActiveChrCursorVtxLeft, 1) <= 0.0f) return;
    if (MsRotTransPers(g_TOBtlActiveChrCursorScrRight, D_00692AD0, g_TOBtlActiveChrCursorVtxRight, 1) <= 0.0f) return;
    if (MsGetActiveCursorFlag(g_TOBtlActiveChrIdx) == 1) return;

    x[0] = (g_TOBtlActiveChrCursorScrTop[0] >> 4) - 0x700;
    x[1] = (g_TOBtlActiveChrCursorScrLeft[0] >> 4) - 0x700;
    x[2] = (g_TOBtlActiveChrCursorScrRight[0] >> 4) - 0x700;
    y[0] = (g_TOBtlActiveChrCursorScrTop[1] >> 4) - 0x730;
    y[1] = (g_TOBtlActiveChrCursorScrLeft[1] >> 4) - 0x730;
    y[2] = (g_TOBtlActiveChrCursorScrRight[1] >> 4) - 0x730;
    for (i = 0; i < 3; i++) {
        if ((unsigned)(x[i] - 1) >= 0x1FE) return;
        if ((unsigned)(y[i] - 1) >= 0x19F) return;
    }
    TODrawScissorXYWH(0, 0, 0x1FF, 0x19F);
    TOMkpActiveChrCursor(x[0], y[0], x[1], y[1], x[2], y[2], g_TOBtlActiveChrCursorColorA, g_TOBtlActiveChrCursorColorB);
}
