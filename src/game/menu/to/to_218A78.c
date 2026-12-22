/* tu_243 0x218a78-0x21d048: low; ~TOBtlDrawInfoWin (config/tu_map.tsv) */
#define MsMenuCheckChrLive _hdr_MsMenuCheckChrLive
#include "common.h"
#include "ffx/battle_menu_ext.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_to_ext.h"
#include "ffx/menu_popup.h"
#include "ffx/menu_layout.h"
#include "ffx/menu_caption.h"
#include "ffx/menu_panel.h"
#include "ffx/text.h"
#include "ffx/menu_track.h"
#include "ffx/globals.h"
#undef MsMenuCheckChrLive

void TOMkpBtlRatioNumber(float f, int x, int y, u32 c);
void TOBtlSetInfoWinMes(int id);

extern u16 D_00692502;

extern char D_00570E30[];
extern void TOBtlDrawGradientBarThreePart(int x, int y, int w, int h, int c);
void TOBtlDrawInfoWinElementLamp(int id, int kind, int x, int y);
void TOBtlDrawInfoWinStatus(int a, int x, int y);

void TOBtlDrawInfoWin(int id, int x, int y)
{
    s16 h;
    s16 y1;
    s16 x1;
    int y2;
    int f0;
    int f1;
    int f2;
    int f3;

    if (D_003249AC != 0) {
        f0 = TOBtlElementLampFlags(id, 0);
        f1 = TOBtlElementLampFlags(id, 1);
        f2 = TOBtlElementLampFlags(id, 2);
        f3 = TOBtlElementLampFlags(id, 3);
        h = 0x16;
        if (f0 != 0) {
            h = 0x26;
        }
        if (f1 != 0) {
            h += 0x10;
        }
        if (f2 != 0) {
            h += 0x10;
        }
        if (f3 != 0) {
            h += 0x10;
        }
        if (TOGetFFXLang() == 0 && func_001BD360() == 0) {
            if (D_00692508.statusCount > 0) {
                h += 0x12;
            }
        } else {
            if (D_00692508.statusCount > 0) {
                h += 0x18;
            }
        }
        TODrawScissorXYWH(0, 0, 0x1FF, 0x19F);
        TOMkpBtlWindowFrame(x, y, 0xA9, h);
        TOMkpShapeXY(0x1AA, x + 0x24, y);
        y1 = y + 3;
        x1 = x + 3;
        y2 = y1 + 2;
        TOMkpShapeXY(0xE9, x1 + 2, y2);
        TOMkpValueFont3d80(MsGetRamChrHP(id), x1 + 0x54, y2, 0);
        TOMkpFont3d80String(D_00570E30, x1 + 0x5A, y2);
        TOMkpValueFont3d80(MsGetRamChrHPmax(id), x1 + 0xA0, y2, 0);
        {
            int tmp = y1 + 0x10;
            y1 = tmp;
        }
        if (f0 != 0) {
            TOBtlDrawGradientBarThreePart(x1, y1, 0xA3, 0x10, 0);
            TOBtlDrawGradientBarThreePart(x1, y1, 0xA3, 1, 6);
            TOBtlDrawInfoWinElementLamp(id, 0, x1, y1);
            y1 += 0x10;
        }
        if (f1 != 0) {
            TOBtlDrawGradientBarThreePart(x1, y1, 0xA3, 0x10, 1);
            TOBtlDrawGradientBarThreePart(x1, y1, 0xA3, 1, 6);
            TOBtlDrawInfoWinElementLamp(id, 1, x1, y1);
            y1 += 0x10;
        }
        if (f2 != 0) {
            TOBtlDrawGradientBarThreePart(x1, y1, 0xA3, 0x10, 2);
            TOBtlDrawGradientBarThreePart(x1, y1, 0xA3, 1, 6);
            TOBtlDrawInfoWinElementLamp(id, 2, x1, y1);
            y1 += 0x10;
        }
        if (f3 != 0) {
            TOBtlDrawGradientBarThreePart(x1, y1, 0xA3, 0x10, 3);
            TOBtlDrawGradientBarThreePart(x1, y1, 0xA3, 1, 6);
            TOBtlDrawInfoWinElementLamp(id, 3, x1, y1);
            y1 += 0x10;
        }
        if (D_00692508.statusCount > 0) {
            y1 += 2;
            if (TOGetFFXLang() == 0 && func_001BD360() == 0) {
                TOBtlDrawGradientBarThreePart(x1, y1, 0xA3, 0x10, 5);
            } else {
                TOBtlDrawGradientBarThreePart(x1, y1, 0xA3, 0x16, 5);
            }
            ((int (*)(int, int, int))TOBtlDrawInfoWinStatus)(id, x1, y1 + 2);
        }
    }
}


void TOBtlInitInfoWinMes(void)
{
    int i;

    D_003249AD = 0;
    D_00692502 = 0xFF;
    D_006925B2 = (u16)D_00692478[0] + 0x50;
    D_006925B4 = 0xC;
    D_006925B6 = (u16)D_00692478[0] + 0x50;
    D_006925B8 = 0xC;
    D_006925BA = 0x1AE;
    D_006925BC = 0x24;
    D_006925B0 = 0;
    for (i = 0; i < 4; i++) {
        D_00692560[i].state = 0;
        D_00692560[i].originX = D_006925B2;
        D_00692560[i].originY = D_006925B4;
        D_00692560[i].windowWidth = D_006925BA - D_006925B6;
        D_00692560[i].x = D_006925B6;
        D_00692560[i].y = D_006925B8;
        D_00692560[i].textWidth = 0;
        D_00692560[i].text = 0;
    }
}

void TOBtlCtrlInfoWinMes(void)
{
    BattleMessagePopup tmp[4];
    int i;
    int n;

    if (D_003249C0[D_00325020].isTarget != 1) {
        D_003249AD = 0;
        return;
    }
    if (MsMenuCheckLook() == -1 && (u16)(toTarget.selectedId - 0x14) < 8) {
        if (D_00692502 != (u16)toTarget.selectedId) {
            TOBtlSetInfoWinMes((u16)toTarget.selectedId);
            D_00692502 = (u16)toTarget.selectedId;
        }
        D_003249AD = 1;
    } else {
        D_003249AD = 0;
    }
    if (MsMenuCheckChrLive((u16)toTarget.selectedId) == 1 && (u16)(toTarget.selectedId - 0x14) < 8) {
        if (D_00692502 != (u16)toTarget.selectedId) {
            TOBtlSetInfoWinMes((u16)toTarget.selectedId);
            D_00692502 = (u16)toTarget.selectedId;
        }
        D_003249AD = 1;
    }
    if (D_00692560[0].state == 8) {
        return;
    }
    func_002EF0D0(tmp, 0, sizeof(tmp));
    for (i = 0; i < 4; i++) {
        if (D_00692560[i].state != 0) {
            D_00692560[i].x -= 2;
        }
    }
    for (i = 0; i < 3; i++) {
        if (D_00692560[i].state == 2 && D_00692560[i].x + D_00692560[i].textWidth < D_006925BA - 0x14) {
            D_00692560[i + 1].state = 2;
            D_00692560[i + 1].x = D_006925BA;
            D_00692560[i + 1].text = D_00692560[i].text;
            D_00692560[i + 1].y = D_00692560[i].y;
            D_00692560[i + 1].textWidth = D_00692560[i].textWidth;
            D_00692560[i].state = 3;
        }
    }
    for (i = 0; i < 4; i++) {
        if (D_00692560[i].state == 3 && D_00692560[i].x + D_00692560[i].textWidth < D_006925B6) {
            D_00692560[i].state = 0;
        }
    }
    n = 0;
    for (i = 0; i < 4; i++) {
        if (D_00692560[i].state != 0) {
            tmp[n] = D_00692560[i];
            n++;
        }
    }
    __builtin_memcpy(D_00692560, tmp, sizeof(tmp));
    D_006925B0 = n;
}

extern u8 *_to_MsGetMenuChrInfo(s32, s32) __asm__("MsGetMenuChrInfo");
extern void _to_TOMkpBaseMesFontPlain(u8 *, int, int) __asm__("TOMkpBaseMesFontPlain");
extern R4Fx _to_limit_timer __asm__("D_00692658");

void TOBtlDrawInfoWinMes(void)
{
    int i;

    if (D_003249AD != 0 && (MsGetSaveMenu()->options.flags >> 10) & 1) {
        TODrawScissorXY2(D_006925B6, D_006925B8, D_006925BA, D_006925BC);
        for (i = 0; i < 4; i++) {
            if (D_00692560[i].state != 0) {
                TOMkpBaseMesFontPlain(D_00692560[i].text, D_00692560[i].x, D_00692560[i].y);
            }
        }
        TODrawScissorXYWH(0, 0, 0x1FF, 0x19F);
    }
}


void TOBtlSetInfoWinParam(int id)
{
    s16 w;
    s16 h;
    int bits;
    int i;
    u8 *cnt;
    u8 *info;

    func_002EF0D0(&D_00692508, 0, sizeof(InfoWinParam));
    D_00692508.character = id;
    D_00692508.framesLeft = 0x14;
    D_00692508.statusIndex = 0;
    D_00692508.statusCount = 0;
    D_00692508.hp = MsGetRamChrHP(id);
    D_00692508.maxHp = MsGetRamChrHPmax(id);
    bits = MsMenuBitStatus(D_00692508.character);
    for (i = 0; i < 0xC; i++) {
        if ((bits >> i) & 1) {
            D_00692508.statusText[D_00692508.statusCount++] = i + 0x1006;
        }
    }
    cnt = MsMenuCountStatus(D_00692508.character);
    for (i = 0; i < 0xD; i++) {
        if (cnt[i] != 0) {
            D_00692508.statusText[D_00692508.statusCount++] = i + 0x1012;
        }
    }
    bits = MsMenuBitStatus2(D_00692508.character);
    for (i = 0; i < 0xF; i++) {
        if ((bits >> i) & 1) {
            D_00692508.statusText[D_00692508.statusCount++] = i + 0x1020;
        }
    }
    info = MsGetMenuChrInfo(id, 1);
    _TOGetMessageWH(0, info, &w, &h, 0, 0);
    D_00692560[0].state = 2;
    D_00692560[0].textWidth = w;
    D_00692560[0].text = info;
    D_006925B0 = 1;
}

void TOBtlSetInfoWinMes(int a)
{
    s16 size[2];
    u8 *text;

    TOBtlInitInfoWinMes();
    text = MsGetMenuChrInfo(a, 1);
    _TOGetMessageWH(0, text, &size[0], &size[1], 0, 0);
    if (size[0] < D_00692560[0].windowWidth) {
        D_00692560[0].state = 8;
    } else {
        D_00692560[0].state = 2;
    }
    D_006925B0 = 1;
    D_00692560[0].x = D_006925B2;
    D_00692560[0].y = D_006925B4;
    D_00692560[0].textWidth = size[0];
    D_00692560[0].text = text;
}

int TOBtlElementLampFlags(int id, int kind)
{
    int r;

    switch (kind) {
    case 0:
        r = U3_ID_CALL(MsMenuWeakElement, id);
        break;
    case 1:
        r = U3_ID_CALL(MsMenuAbsElement, id);
        break;
    case 2:
        r = U3_ID_CALL(MsMenuInvElement, id);
        break;
    case 3:
        r = U3_ID_CALL(MsMenuHalfElement, id);
        break;
    }
    return r;
}

void TOBtlDrawInfoWinElementLamp(int id, int kind, int x, int y)
{
    V4Rect4 icon = D_00570E38;
    V4Rect4 mark = D_00570E40;
    u32 f = TOBtlElementLampFlags(id, kind);

    TOMkpShapeXY(icon.v[kind], x + 0x18, y);
    if (!(f & 1)) {
        TOMkpShapeXY(mark.v[0], x + 0x18, y);
    }
    if (!((f >> 2) & 1)) {
        TOMkpShapeXY(mark.v[1], x + 0x18, y);
    }
    if (!((f >> 3) & 1)) {
        TOMkpShapeXY(mark.v[2], x + 0x18, y);
    }
    if (!((f >> 1) & 1)) {
        TOMkpShapeXY(mark.v[3], x + 0x18, y);
    }
}

void TOBtlDrawInfoWinStatus(int a, int x, int y)
{
    int w[2];
    u8 *text;

    if (--D_00692508.framesLeft == -1) {
        D_00692508.framesLeft = 0x14;
        if (++D_00692508.statusIndex == D_00692508.statusCount) {
            D_00692508.statusIndex = 0;
        }
    }
    text = MsMenuGetText(1, D_00692508.statusText[D_00692508.statusIndex], 1);
    if (TOGetFFXLang() == 0 && func_001BD360() == 0) {
        TOTextWidth12Out(text, &w[0]);
        TOMkpStrFontMCode(text, x + (0xA9 - w[0]) / 2, y);
    } else {
        _TOGetMessageWH(0, text, (s16 *)&w[0], (s16 *)&w[1], 0, 0);
        TOMkpBaseMesFontPlain(text, x + (0xA9 - w[0]) / 2, y);
    }
}

typedef struct {
    u8 c[7][4][4];
} LibraBarPal;

extern LibraBarPal D_00570E48;

void TOBtlDrawGradientBarThreePart(int x, int y, int w, int h, int col)
{
    R4Quad q;
    LibraBarPal pal = D_00570E48;
    s16 mid = w - 0x50;
    int x2;

    TOSetPolyG4A_XYWH(&q, x, y, 0x28, h);
    TOSetPolyG4A_RGBA(&q, 0, pal.c[col][0][0], pal.c[col][0][1], pal.c[col][0][2], pal.c[col][0][3]);
    TOSetPolyG4A_RGBA(&q, 1, pal.c[col][1][0], pal.c[col][1][1], pal.c[col][1][2], pal.c[col][1][3]);
    TOSetPolyG4A_RGBA(&q, 2, pal.c[col][0][0], pal.c[col][0][1], pal.c[col][0][2], pal.c[col][0][3]);
    TOSetPolyG4A_RGBA(&q, 3, pal.c[col][1][0], pal.c[col][1][1], pal.c[col][1][2], pal.c[col][1][3]);
    TODrawPolyG4A(&q);

    x2 = x + 0x28;
    TOSetPolyG4A_XYWH(&q, x2, y, mid, h);
    TOSetPolyG4A_RGBA(&q, 0, pal.c[col][1][0], pal.c[col][1][1], pal.c[col][1][2], pal.c[col][1][3]);
    TOSetPolyG4A_RGBA(&q, 1, pal.c[col][2][0], pal.c[col][2][1], pal.c[col][2][2], pal.c[col][2][3]);
    TOSetPolyG4A_RGBA(&q, 2, pal.c[col][1][0], pal.c[col][1][1], pal.c[col][1][2], pal.c[col][1][3]);
    TOSetPolyG4A_RGBA(&q, 3, pal.c[col][2][0], pal.c[col][2][1], pal.c[col][2][2], pal.c[col][2][3]);
    TODrawPolyG4A(&q);

    TOSetPolyG4A_XYWH(&q, x2 + mid, y, 0x28, h);
    TOSetPolyG4A_RGBA(&q, 0, pal.c[col][2][0], pal.c[col][2][1], pal.c[col][2][2], pal.c[col][2][3]);
    TOSetPolyG4A_RGBA(&q, 1, pal.c[col][3][0], pal.c[col][3][1], pal.c[col][3][2], pal.c[col][3][3]);
    TOSetPolyG4A_RGBA(&q, 2, pal.c[col][2][0], pal.c[col][2][1], pal.c[col][2][2], pal.c[col][2][3]);
    TOSetPolyG4A_RGBA(&q, 3, pal.c[col][3][0], pal.c[col][3][1], pal.c[col][3][2], pal.c[col][3][3]);
    TODrawPolyG4A(&q);
}

void TOBtlSetLibraWindowParam(int v)
{
    int i;
    u8 *p;
    u16 b;

    D_006925C0.info.framesLeft = 20;
    D_006925C0.info.character = v;
    D_006925C0.info.statusIndex = 0;
    D_006925C0.info.statusCount = 0;
    D_006925C0.info.hp = MsGetRamChrHP(v);
    D_006925C0.info.maxHp = MsGetRamChrHPmax(v);
    p = MsMenuDefBitStatus(v);
    for (i = 0; i < 12; i++) {
        if (i == 11) {
            if (p[11] == 0) {
                D_006925C0.info.statusText[D_006925C0.info.statusCount++] = 0x1011;
            }
        } else {
            if (p[i] == 0xFF) {
                D_006925C0.info.statusText[D_006925C0.info.statusCount++] = i + 0x1006;
            }
        }
    }
    p = MsMenuDefCountStatus(v);
    for (i = 0; i < 13; i++) {
        if (p[i] == 0xFF) {
            D_006925C0.info.statusText[D_006925C0.info.statusCount++] = i + 0x1012;
        }
    }
    b = MsMenuDefBitStatus2(v);
    for (i = 0; i < 15; i++) {
        if (i != 9 && ((b >> i) & 1)) {
            D_006925C0.info.statusText[D_006925C0.info.statusCount++] = i + 0x1020;
        }
    }
}

s16 TOBtlLibraGetState(void)
{
    return D_006925C0.phase;
}

extern char D_00570EB8[];
extern char D_00570EC0[];
extern char D_00570EC8[];
extern char D_00570ED0[];
extern char D_00570ED8[];
extern char D_00570EE0[];
extern char D_00570EE8[];
extern char D_00570EF0[];
extern char D_00570EF8[];
extern char D_00570F00[];
extern char D_00570F08[];
extern s16 D_0069261E __asm__("D_0069261C+2");
extern s16 D_00692620;
extern s16 D_00692622;
extern s16 D_00692624;
extern s16 D_00692626;
extern s16 D_00692628;
extern s16 D_0069262A;
extern s16 D_0069262C;
extern s16 D_0069262E;
extern s16 D_00692630;
extern s16 D_00692632;
extern s16 D_00692634;
extern s16 D_00692636;
extern s16 D_00692638;
extern s16 D_0069263A;
extern s16 D_0069263C;
extern s16 D_0069263E;
extern s16 D_00692640;
extern s16 D_00692642;
extern s16 D_00692644;
extern s16 D_00692646;
extern s16 D_00692648;
extern s16 D_0069264A;
extern s16 D_0069264C;
extern s16 D_0069264E;
extern s16 D_00692650;
extern s16 D_00692652;

void TOBtlInitLibraWindow(void)
{
    TOSeqGetRect(2, D_00570EB8, &D_0069261A, &D_0069261C, &D_0069261E, &D_00692620);
    TOSeqGetRect(2, D_00570EC0, &D_00692622, &D_00692624, &D_00692626, &D_00692628);
    TOSeqGetPoint(2, D_00570EC8, &D_0069262A, &D_0069262C);
    TOSeqGetPoint(2, D_00570ED0, &D_0069262E, &D_00692630);
    TOSeqGetPoint(2, D_00570ED8, &D_00692632, &D_00692634);
    TOSeqGetPoint(2, D_00570EE0, &D_00692636, &D_00692638);
    TOSeqGetPoint(2, D_00570EE8, &D_0069263A, &D_0069263C);
    TOSeqGetPoint(2, D_00570EF0, &D_0069263E, &D_00692640);
    TOSeqGetPoint(2, D_00570EF8, &D_00692642, &D_00692644);
    TOSeqGetRect(2, D_00570F00, &D_00692646, &D_00692648, &D_0069264A, &D_0069264C);
    TOSeqGetRect(2, D_00570F08, &D_0069264E, &D_00692650, &D_00692652, &D_00692654);
    func_002EF0D0(&D_006925C0, 0, sizeof(LibraState));
    D_006925C0.phase = 0;
}

void TOBtlCtrlLibraWindow(void)
{
    switch (D_006925C0.phase) {
    case 0:
        break;
    case 1:
        TOSeqStartSceneDrawContinue(2, D_00570F10);
        D_006925C0.phase++;
        break;
    case 2:
        if (TOSeqCheckTermScene(2, D_00570F10) == 1) {
            D_006925C0.phase++;
        }
        break;
    case 4:
        if (!(D_003238E4 & 0x20)) {
            break;
        }
        SndPlayClick(1);
        /* fallthrough */
    case 3:
    case 6:
        D_006925C0.phase++;
        break;
    case 7:
        TOSeqStopScene(2, D_00570F10);
        D_006925C0.phase++;
        break;
    case 8:
        D_006925C0.phase = 0;
        break;
    }
}

void TOBtlDrawLibraWindow(void)
{
    switch (D_006925C0.phase) {
    case 0:
    case 1:
    case 2:
        break;
    case 3:
    case 4:
    case 5:
    case 6:
        _TOBtlDrawLibraLeft(D_0069261A, D_0069261C);
        _TOBtlDrawLibraRight(D_0069261A, D_0069261C);
        break;
    case 7:
    case 8:
        break;
    }
}

void TOBtlOpenLibraWindow(int v)
{
    D_006925C0.phase = 1;
    D_006925C0.info.character = v;
    TOBtlSetLibraWindowParam(v);
}

void TOBtlLibraSetState6(void)
{
    D_006925C0.phase = 6;
}


void _TOBtlDrawLibraLeft(s32 x, s32 y)
{
    s16 dim[2];
    int px;
    int py;
    int py1;
    int i;

    _TOGetMessageWH(0, MsGetRamChrName(D_006925C0.info.character), &dim[0], &dim[1], 0, 0);
    TOMkpBaseMesFont(MsGetRamChrName(D_006925C0.info.character), x + D_00692622 + (D_00692626 - dim[0]) / 2, y + D_00692624, 0);
    px = x + D_0069262A;
    py = y + D_0069262C;
    func_001F0328(px, py, 0x9D, 0xE, 0x42000000, 0x42000000);
    TOMkpShapeXY(0xE9, px, py);
    py1 = py + 1;
    TOMkpValueFont3d80(MsGetRamChrHP(D_006925C0.info.character), px + 0x50, py1, 0);
    TOMkpFont3d80String(D_00570E30, px + 0x55, py1);
    TOMkpValueFont3d80(MsGetRamChrHPmax(D_006925C0.info.character), px + 0x9B, py1, 0);
    TOMkpShapeXY(0x1F8, D_0069261A + D_0069262E, D_0069261C + D_00692630);
    TOMkpValueFontMClutRight(MsGetRamChrStr(D_006925C0.info.character), x + D_00692632, y + D_00692634, 0);
    TOMkpShapeXY(0x1F9, D_0069261A + D_00692636, D_0069261C + D_00692638);
    TOMkpValueFontMClutRight(MsGetRamChrMag(D_006925C0.info.character), x + D_0069263A, y + D_0069263C, 0);
    px = x + D_0069263E;
    py = y + D_00692640;
    for (i = 0; i < 4; i++) {
        TOBtlDrawGradientBarThreePart(px, py, 0xA3, 0x10, i);
        TOBtlDrawGradientBarThreePart(px, py, 0xA3, 1, 6);
        TOBtlDrawInfoWinElementLamp(D_006925C0.info.character, i, px, py);
        py += 0x10;
    }
    TOBtlDrawGradientBarThreePart(px, py, 0xA3, 1, 6);
    TOMkpShapeXY(0x1FA, x + D_00692642, y + D_00692644);
    if (D_006925C0.info.statusCount > 0) {
        u8 *text;
        D_006925C0.info.framesLeft--;
        if (D_006925C0.info.framesLeft == -1) {
            D_006925C0.info.framesLeft = 20;
            D_006925C0.info.statusIndex++;
            if (D_006925C0.info.statusIndex == D_006925C0.info.statusCount) {
                D_006925C0.info.statusIndex = 0;
            }
        }
        text = MsMenuGetText(1, D_006925C0.info.statusText[D_006925C0.info.statusIndex], 1);
        _TOGetMessageWH(0, text, &dim[0], &dim[1], 0, 0);
        TOMkpBaseMesFont(text, x + D_00692646 + (D_0069264A - dim[0]) / 2, y + D_00692648, 0);
    }
}

void _TOBtlDrawLibraRight(s32 a, s32 b)
{
    s16 dimensions[2];
    s32 widthDiff;
    s32 heightDiff;
    u8 *text;

    text = _to_MsGetMenuChrInfo((s32) D_006925C2, 2);
    _TOGetMessageWH(0, text, &dimensions[0], &dimensions[1], 0, 0);
    /* DEBT(ORDER): independent width/height differences retain original scheduling. */
    widthDiff = D_00692652 - dimensions[0];
    /* DEBT(CAST): unsigned halfword read followed by signed height conversion. */
    heightDiff = D_00692654 - (s16) (u16) dimensions[1];
    _to_TOMkpBaseMesFontPlain(text, a + D_0069264E + widthDiff / 2, b + D_00692650 + heightDiff / 2);
}

void TOBtlInitLimitTimer(void)
{
    R4Fx *fx = &_to_limit_timer;

    fx->w8 = 0;
    fx->wC = 0;
    fx->f10 = 0;
    fx->f14 = 0;
    fx->f18 = 0;
    TOSeqGetPoint(2, D_00570F78, &fx->x4, &fx->x6);
    fx->on = 0;
    if (SndIsSepPlay(0x8000004E) != 0) {
        SndSepStop(0x8000004E);
    }
}

void TOBtlSetLimitTimerPos(s16 a, s16 b)
{
    D_00692658.x = a;
    D_00692658.y = b;
}

void TOBtlSetLimitTimerDuration(float f)
{
    D_00692658.duration = f;
    D_00692658.remaining = f;
    D_00692658.displayed = f;
    D_00692658.state = 1;
}

void TOBtlCtrlLimitTimer(void)
{
    int r;

    if (D_00692658.state == 2) {
        D_00692658.elapsedFrames += 1.0f;
        if (TOGetFFXVideoMode() == 0) {
            D_00692658.remaining = D_00692658.duration - D_00692658.elapsedFrames / 30.0f;
        } else {
            D_00692658.remaining = D_00692658.duration - D_00692658.elapsedFrames / 25.0f;
        }
        if (D_00692658.remaining <= 0.0) {
            D_00692658.remaining = 0.0f;
            D_00692658.displayed = 0.0f;
        } else {
            r = func_001ACEA0() % 10;
            D_00692658.displayed = (float)((int)(D_00692658.remaining * 10.0f) * 10 + r) / 100.0f;
        }
    }
}


void TOBtlDrawLimitTimer(void)
{
    if (D_00692658.state != 0) {
        if (D_00692658.displayed < 1.0) {
            TOMkpBtlRatioNumber(D_00692658.displayed, D_00692658.x, D_00692658.y, 0x80008080);
            __asm__(""); /* DEBT(ORDER): prevent a sibling jump. */
            return;
        } else {
            TOMkpBtlRatioNumber(D_00692658.displayed, D_00692658.x, D_00692658.y, 0x80808080);
            return;
        }
    }
}

void TOBtlStartLimitTimer(void)
{
    if (D_00692658.state != 2) {
        D_00692658.state = 2;
        if (SndIsSepPlay(0x8000004E) != 0) {
            return;
        }
        SndSepPlaySimple(0x8000004E);
    }
}

void TOBtlStopLimitTimer(void)
{
    D_00692658.state = 1;
    if (SndIsSepPlay(0x8000004E)) {
        SndSepStop(0x8000004E);
    }
}

void TOBtlStandbyLimitTimer(void)
{
    D_00692658.state = 1;
    if (SndIsSepPlay(0x8000004E)) {
        SndSepStop(0x8000004E);
    }
}

void TOBtlClearLimitTimer(void)
{
    D_00692658.state = 0;
    if (SndIsSepPlay(0x8000004E)) {
        SndSepStop(0x8000004E);
    }
}

float TOBtlGetLimitTimerNowTime(void)
{
    return D_0069266C;
}

float TOBtlGetLimitTimerStartTime(void)
{
    return D_00692668;
}

s16 TOBtlGetAuronLimitWindowStatus(void)
{
    return D_00692678.state;
}

void TOBtlInitAuronLimitWindow(void)
{
    TOSeqGetNum(2, D_00570F80, &D_00692656);
    TOInitPadData();
    TOBtlInitLimitTimer();
    func_002EF0D0(&D_00692678, 0, sizeof(D_00692678));
    D_00692678.state = 0;
    TOSeqGetPoint(2, D_00570F88, &D_00692678.h2, &D_00692678.h4);
    D_00692678.h8 = 0;
    D_00692678.h6 = 4;
}

void TOBtlCtrlAuronLimitWindow(void)
{
    switch (D_00692678.state) {
    case 0:
        break;
    case 1:
        D_0069066C = 0;
        TOSeqStartSceneDrawContinue(2, D_00570F90);
        D_00692678.state++;
        break;
    case 2:
        if (TOSeqCheckTermScene(2, D_00570F90) == 1) {
            TOSeqStartScene(2, D_00570F98);
            D_00692678.state++;
        }
        break;
    case 3:
        TOBtlStandbyLimitTimer();
        D_00692678.state++;
        break;
    case 4:
        TOBtlStartLimitTimer();
        if (TOBtlGetLimitTimerNowTime() <= 0.0f) {
            D_00692678.state = 7;
            break;
        }
        if (D_003238E4 != 0) {
            if (D_003238E4 == D_00692678.w10[D_00692678.h8]) {
                D_00692678.h8++;
            } else {
                SndPlayClick(0x69);
                D_00692678.h8 = 0;
            }
            if (D_00692678.h8 >= D_00692678.wC) {
                D_00692678.state = 5;
            }
        }
        break;
    case 5:
        TOBtlStopLimitTimer();
        D_0069066C = 1;
        TOSeqStartScene(2, D_00570FA0);
        SndPlayClick(0x68);
        D_00692678.state = 6;
        break;
    case 6:
        if (TOSeqCheckTermScene(2, D_00570FA0) == 1) {
            TOSeqStopScene(2, D_00570F90);
            TOSeqStopScene(2, D_00570F98);
            D_00692678.state = 9;
        }
        break;
    case 7:
        TOBtlStopLimitTimer();
        D_0069066C = 0;
        D_00692678.state = 8;
        break;
    case 8:
        TOSeqStopScene(2, D_00570F90);
        TOSeqStopScene(2, D_00570F98);
        D_00692678.state = 9;
        break;
    case 9:
        D_00692678.state++;
        break;
    case 10:
        MsMenuLimitSetRequest(2, D_0069066C, TOBtlGetLimitTimerNowTime(), TOBtlGetLimitTimerStartTime());
        TOBtlInitLimitTimer();
        D_00692678.state = 0;
        break;
    }
}

void TOBtlDrawAuronLimitWindow(void)
{
    s16 size[2];
    u8 *text;
    int i;

    switch (D_00692678.state) {
    case 0:
    case 1:
    case 2:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
        break;
    case 3:
    case 4:
        for (i = D_00692678.h8; i < D_00692678.wC; i++) {
            TOMkpPadButtonData(D_00692678.w10[i], D_00692678.h2 + i * 30, D_00692678.h4);
        }
        text = MsGetRomBtlText(0x3011, 0);
        _TOGetMessageWH(0, text, &size[0], &size[1], 0, 0);
        TOMkpBaseMesFont(text, (0x200 - size[0]) / 2, D_00692656, 0);
        break;
    }
}

void TOBtlOpenAuronLimitWindow(int kind)
{
    int sel = 0;

    switch (kind) {
    case 0x22:
        sel = 0;
        break;
    case 0x32:
        sel = 1;
        break;
    case 0x42:
        sel = 2;
        break;
    case 0x52:
        sel = 3;
        break;
    }
    TOBtlSetLimitTimerDuration(NkzGetAuronLimitTime(sel));
    D_00692678.w10 = (u16 *)NkzGetAuronLimitButtonData(sel);
    for (D_00692678.wC = 0; D_00692678.w10[D_00692678.wC] != 0xFFFF; D_00692678.wC++) {
    }
    D_00692678.state = 1;
}

void TOBtlCloseAuronLimitWindow(void)
{
    D_00692678.state = 9;
}

s16 TOBtlGetTidusLimitWindowStatus(void)
{
    return D_00692690.state;
}

void TOBtlInitTidusLimitWindow(void)
{
    TOSeqGetNum(2, D_00570F80, &D_00692656);
    TOInitPadData();
    TOBtlInitLimitTimer();
    func_002EF0D0(&D_00692690, 0, sizeof(D_00692690));
    D_00692690.state = 0;
    TOSeqGetPoint(2, D_00571010, &D_00692690.h2, &D_00692690.h4);
    TOSeqGetNum(2, D_00571018, &D_00692690.h6);
    TOSeqGetColor(2, D_00571020, &D_00692690.w14);
}

void TOBtlCtrlTidusLimitWindow(void)
{
    switch (D_00692690.state) {
    case 0:
        break;
    case 1:
        D_0069066D = 0;
        TOSeqStartSceneDrawContinue(2, D_00571028);
        D_00692690.state++;
        break;
    case 2:
        if (TOSeqCheckTermScene(2, D_00571028) == 1) {
            D_00692690.state++;
        }
        break;
    case 3:
        TOBtlStandbyLimitTimer();
        D_00692690.state++;
        break;
    case 4: {
        int t1;
        int t0;

        TOBtlStartLimitTimer();
        t1 = TkGetControlerTrigHist(0, 0, -1);
        t0 = TkGetControlerTrigHist(0, 0, 0);
        if (TOBtlGetLimitTimerNowTime() <= 0.0f) {
            D_00692690.state = 7;
            break;
        }
        {
            register S4PanelA *p __asm__("$4") = &D_00692690; /* DEBT(REG): pass the panel address in a0 */
            if (t1 & 0x20) {
                if (p->hE >= p->h8 && p->hE <= p->hA) {
                    D_00692690.state = 5;
                    break;
                }
                SndPlayClick(3);
                D_00692690.h10 = (D_00692690.h10 < 0) ? -D_00692690.h10 : D_00692690.h10;
                D_00692690.hE = D_00692690.h2;
            } else if (t0 & 0x20) {
                if (p->hE >= p->h8 && p->hE <= p->hA) {
                    D_00692690.state = 5;
                    break;
                }
                SndPlayClick(3);
                D_00692690.h10 = (D_00692690.h10 < 0) ? -D_00692690.h10 : D_00692690.h10;
                D_00692690.hE = D_00692690.h2;
            }
        }
        D_00692690.hE += D_00692690.h10;
        if (D_00692690.hE > D_00692690.h2 + D_00692690.h6) {
            D_00692690.hE = (D_00692690.h2 + D_00692690.h6) - (D_00692690.hE - (D_00692690.h2 + D_00692690.h6));
            D_00692690.h10 *= -1;
        }
        if (D_00692690.hE < D_00692690.h2) {
            D_00692690.hE = D_00692690.h2 + (D_00692690.h2 - D_00692690.hE);
            D_00692690.h10 *= -1;
        }
        break;
    }
    case 5:
        TOBtlStopLimitTimer();
        D_0069066D = 1;
        TOSeqStartScene(2, D_00570FA0);
        SndPlayClick(0x68);
        D_00692690.state = 6;
        break;
    case 6:
        if (TOSeqCheckTermScene(2, D_00570FA0) == 1) {
            TOSeqStopScene(2, D_00571028);
            D_00692690.state = 9;
        }
        break;
    case 7:
        TOBtlStopLimitTimer();
        D_0069066D = 0;
        D_00692690.state = 8;
        break;
    case 8:
        TOSeqStopScene(2, D_00571028);
        D_00692690.state = 9;
        break;
    case 9:
        D_00692690.state++;
        break;
    case 10:
        MsMenuLimitSetRequest(0, D_0069066D, TOBtlGetLimitTimerNowTime(), TOBtlGetLimitTimerStartTime());
        TOBtlInitLimitTimer();
        D_00692690.state = 0;
        break;
    }
}

void TOBtlDrawTidusLimitWindow(void)
{
    s16 size[2];
    u8 *text;

    switch (D_00692690.state) {
    case 0:
    case 1:
    case 2:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
        break;
    case 3:
    case 4:
        TOMkpShapeThreePartBar(D_00692690.h2, D_00692690.h4, D_00692690.h6);
        func_001F0328(D_00692690.h8, D_00692690.h4, D_00692690.hC, 9, D_00692690.w14, D_00692690.w14);
        TOMkpShapeXY(0x1DD, D_00692690.hE, D_00692690.h4);
        text = MsGetRomBtlText(0x3010, 0);
        _TOGetMessageWH(0, text, &size[0], &size[1], 0, 0);
        TOMkpBaseMesFont(text, (0x200 - size[0]) / 2, D_00692656, 0);
        break;
    }
}

void TOBtlOpenTidusLimitWindow(int kind)
{
    int sel = 0;

    switch (kind) {
    case 0x20:
        sel = 0;
        break;
    case 0x30:
        sel = 1;
        break;
    case 0x40:
        sel = 2;
        break;
    case 0x50:
        sel = 3;
        break;
    }
    TOBtlSetLimitTimerDuration(NkzGetTidusLimitTime(sel));
    D_00692690.h10 = func_00265F78(sel);
    D_00692690.hE = D_00692690.h2;
    D_00692690.hC = func_00265FB8(sel);
    D_00692690.h8 = D_00692690.h2 + D_00692690.h6 / 2 - D_00692690.hC / 2;
    D_00692690.hA = D_00692690.h2 + D_00692690.h6 / 2 + D_00692690.hC / 2;
    D_00692690.state = 1;
}

void TOBtlCloseTidusLimitWindow(void)
{
    D_00692690.state = 9;
}

s16 TOBtlGetLuluLimitWindowStatus(void)
{
    return D_006926A8.state;
}

void TOBtlInitLuluLimitWindow(void)
{
    TOSeqGetNum(2, D_00570F80, &D_00692656);
    TOInitPadData();
    TOBtlInitLimitTimer();
    func_002EF0D0(&D_006926A8, 0, sizeof(D_006926A8));
    D_006926A8.state = 0;
    TOSeqGetPoint(2, D_00571090, &D_006926A8.h2, &D_006926A8.h4);
    D_006926A8.h6 = 0xC0;
    TOSeqGetColor(2, D_00571098, &D_006926A8.w8);
    TOSeqGetColor(2, D_005710A0, &D_006926A8.wC);
    TOSeqGetPoint(2, D_005710A8, &D_006926A8.h10, &D_006926A8.h12);
}

void TOBtlCtrlLuluLimitWindow(void)
{
    DirSeq8 cw = D_005710B0;
    DirSeq8 ccw = D_005710B8;
    int dir = 0xFF;
    int i;

    switch (D_006926A8.state) {
    case 0:
        break;
    case 1:
        TOSeqStartSceneDrawContinue(2, D_005710C0);
        D_006926A8.state++;
        break;
    case 2:
        if (TOSeqCheckTermScene(2, D_005710C0) == 1) {
            TOSeqStartScene(2, D_005710C8);
            D_006926A8.state++;
        }
        break;
    case 3:
        TOBtlStartLimitTimer();
        D_006926A8.state++;
        break;
    case 4:
        if (TOBtlGetLimitTimerNowTime() <= 0.0f) {
            D_006926A8.state = 6;
            break;
        }
        for (i = 0; i < 2; i++) {
            u8 ax;
            u8 ay;

            if (i == 0) {
                ax = TkGetControlerAnalogHist(0, 0, 0, -1);
                ay = TkGetControlerAnalogHist(0, 0, 1, -1);
            } else {
                ax = TkGetControlerAnalogHist(0, 0, 0, 0);
                ay = TkGetControlerAnalogHist(0, 0, 1, 0);
            }
            if (ax >= 0xA0 && ay < 0x60) {
                dir = 4;
            } else if (ax >= 0xA0 && ay >= 0xA0) {
                dir = 5;
            } else if (ax < 0x60 && ay >= 0xA0) {
                dir = 6;
            } else if (ax < 0x60 && ay < 0x60) {
                dir = 7;
            }
            if (dir != 0xFF) {
                if (D_006926A8.count == 0) {
                    D_006926A8.seq[0] = dir;
                    D_006926A8.count++;
                } else if (D_006926A8.seq[D_006926A8.count - 1] != dir) {
                    D_006926A8.seq[D_006926A8.count++] = dir;
                }
            }
        }
        if (D_006926A8.count >= 5) {
            s8 first = D_006926A8.seq[0];

            if (func_002EEE88(D_006926A8.seq, &cw.d[first - 4], 5) == 0
                || func_002EEE88(D_006926A8.seq, &ccw.d[7 - first], 5) == 0) {
                TOSeqStartScene(2, D_005710D0);
                if (D_006926A8.b17 >= 0x10) {
                    D_006926A8.b17 = 0x10;
                } else {
                    D_006926A8.b16++;
                    if (D_006926A8.b16 >= D_006926D8[D_006926A8.b17]) {
                        D_006926A8.b17++;
                    }
                }
            }
            func_002EEFCC(D_006926A8.seq, &D_006926A8.seq[4], 0xC);
            D_006926A8.count = 0;
        }
        if (D_006926A8.h14 < (D_006926A8.h6 / 16) * D_006926A8.b17) {
            D_006926A8.h14 += 3;
        } else {
            D_006926A8.h14 = (D_006926A8.h6 / 16) * D_006926A8.b17;
        }
        break;
    case 5:
        break;
    case 6:
        TOBtlStopLimitTimer();
        TOBtlInitLimitTimer();
        MsMenuLimitSetRequest(5, D_006926A8.b17, TOBtlGetLimitTimerNowTime(), TOBtlGetLimitTimerStartTime());
        D_006926A8.state = 7;
        break;
    case 7:
        D_006926A8.state++;
        break;
    case 8:
        TOSeqStopScene(2, D_005710C0);
        TOSeqStopScene(2, D_005710C8);
        D_006926A8.state++;
        break;
    case 9:
        D_006926A8.state = 0;
        break;
    }
}

void TOBtlDrawLuluLimitWindow(void)
{
    s16 size[2];
    u8 *text;

    switch (D_006926A8.state) {
    case 0:
    case 1:
    case 2:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        break;
    case 3:
    case 4:
        TOMkpBtlLimitLuluMidareCounter(D_006926A8.b17, D_006926A8.h10, D_006926A8.h12, 0x80808080);
        TODrawBoxXYWHC2FW(D_006926A8.h2, D_006926A8.h4, D_006926A8.h14, 9, D_006926A8.w8, D_006926A8.wC, D_006926A8.h6);
        TOMkpShapeThreePartBar(D_006926A8.h2, D_006926A8.h4, D_006926A8.h6);
        text = MsGetRomBtlText(0x3012, 0);
        _TOGetMessageWH(0, text, &size[0], &size[1], 0, 0);
        TOMkpBaseMesFont(text, (0x200 - size[0]) / 2, D_00692656, 0);
        break;
    }
}

void TOBtlOpenLuluLimitWindow(s32 id)
{
    s32 kind = id - 0x3078;

    TOBtlSetLimitTimerDuration(NkzGetLuluLimitTime(kind));
    NkzSetLuluLimitTbl(kind);
    D_006926A8.b17 = 1;
    D_006926A8.b16 = *D_006926D8;
    D_006926A8.h14 = 3;
    D_006926A8.state = 1;
}

void TOBtlCloseLuluLimitWindow(void)
{
    D_006926A8.state = 7;
}

void TOBtlSetLuluLimitTbl(u8 *s)
{
    int i;

    for (i = 0; i < 16; i++) {
        if (i == 0) {
            D_006926D8[0] = s[0] - '0';
        } else {
            int n = s[i] - '0';

            D_006926D8[i] = D_006926D8[i - 1] + n;
        }
    }
}

void TOBtlInitWakkaLimitWindow(void)
{
    TOInitPadData();
    TOSeqGetNum(2, D_00570F80, &D_00692656);
    D_003249AE = 0;
}

void TOBtlOpenWakkaLimitWindow(void)
{
    TOBtlCloseSignWindow();
    TOSeqStartSceneDrawContinue(2, D_00571138);
    D_003249AE = 1;
}

void TOBtlCloseWakkaLimitWindow(void)
{
    TOSeqStopScene(2, D_00571138);
    D_003249AE = 0;
}

int TOBtlGetWakkaLimitWindowStatus(void)
{
    if (D_003249AE == 1) {
        return TOSeqCheckTermScene(2, D_00571138);
    }
    return 0;
}

void TOBtlStartWakkaSuccessAnm(void)
{
    TOSeqStartScene(2, D_00570FA0);
    SndPlayClick(0x68);
}

int TOBtlGetWakkaSuccessAnmStatus(void)
{
    return TOSeqCheckTermScene(2, D_00570FA0);
}

void TOBtlDrawWakkaLimitWindow(void)
{
    s16 size[2];
    u8 *text;

    if (D_003249AE != 0) {
        TOTransTexture();
        TOTransImageHL(TOGetBtlMenuTexAdrs(), 0x3F00, 0x13, 0, 0, 0x100, 0x100);
        TOSetPktBuffAdrs(0x1F00000, 0x100000, 0xF0000);
        TOOpenPktbuff();
        TOSeqDraw(2, 4);
        if (TOSeqGetSceneStatus(2, D_00571138) == 3) {
            text = MsGetRomBtlText(0x3013, 0);
            _TOGetMessageWH(0, text, &size[0], &size[1], 0, 0);
            TOMkpBaseMesFont(text, (0x200 - size[0]) / 2, D_00692656, 0);
        }
        TOClosePktbuff();
        TODrawKick();
    }
}

void func_0021BDC0(BattleMenuWindow *wk) {
}

void TOBtlPadScrollUp(BattleMenuWindow *o)
{
    R4Rgb3 t = D_00571140;

    o->h3C -= TOGetLineFeedHeight();
    o->draw = func_0021BDC0;
}

void TOBtlPadScrollDown(BattleMenuWindow *o)
{
    R4Rgb3 t = D_00571140;

    if (D_003249B4 == 0) {
        D_00690674 = o->h3C;
    }
    o->h3C += TOGetLineFeedHeight();
    o->draw = func_0021BDC0;
}

void TODrawCommandValue(int owner, int id, int kind, int x, int y, int c)
{
    u8 *base;
    int text;
    BattleActionData *t = MsGetComData(id, &base);

    switch (kind) {
    case 0x100:
        text = MsGetCommandMP(owner, t);
        break;
    case 0x200:
        text = MsGetSaveItemNum(id);
        break;
    }
    if (text != 0) {
        TOMkpValueFontLClutRightType(2, text, x, y, c);
    }
}

typedef struct {
    u8 pad00[0xC];
    s32 hp;
    s32 hp_disp;
    s32 hp_step;
    u8 hp_flag;
    u8 pad19[0xB];
    s32 mp;
    s32 mp_disp;
    s32 mp_step;
    u8 mp_flag;
    u8 pad31[3];
    s32 lim;
    s32 lim_disp;
    s16 timer;
    s16 pad3E;
    s16 st_cnt;
    u16 st_buf[0x27];
} BtlStatusWinEnt;

extern u16 D_006926E8[3];
extern BtlStatusWinEnt D_006926F0[3];
int TOBtlMakeStatusBuff(int id, u16 *buf);

void TOBtlInitStatusWin(void)
{
    s32 count;
    u16 *ids;
    int i;

    func_002EF0D0(D_006926F0, 0, sizeof(D_006926F0));
    ids = TOGetSaveWindow(0, 0x12, &count);
    for (i = 0; i < 3; i++) {
        D_006926E8[i] = ids[i];
    }
    for (i = 0; i < 3; i++) {
        if (D_006926E8[i] != 0xFF) {
            int v;
            int g;
            int gmax;

            D_006926F0[i].hp_disp = D_006926F0[i].hp = MsGetRamChrHP(D_006926E8[i]);
            D_006926F0[i].hp_step = 0;
            D_006926F0[i].hp_flag = 0;

            D_006926F0[i].mp_disp = D_006926F0[i].mp = MsGetRamChrMP(D_006926E8[i]);
            D_006926F0[i].mp_step = 0;
            D_006926F0[i].mp_flag = 0;

            g = MsGetChrLimitGauge(D_006926E8[i]);
            gmax = MsGetChrLimitGaugeMax(D_006926E8[i]);
            D_006926F0[i].lim_disp = D_006926F0[i].lim = (g * D_00324354) / gmax;
            D_006926F0[i].st_cnt = TOBtlMakeStatusBuff(D_006926E8[i], D_006926F0[i].st_buf);
            D_006926F0[i].timer = 0x14;
        }
    }
}

void TOBtlSetStatusWinMode(s8 v);
s32 TOBtlGetChrParamFontColor(int hp, int maxHp);

void TOBtlCtrlStatusWin(void)
{
    u8 *dummy;
    s32 count;
    u16 *ids;
    int i;

    if (D_003252A4 == 0xFF) {
        TOBtlSetStatusWinMode(3);
    } else {
        BattleActionData *com = MsGetComData(D_003249C0[D_00325020].commandId, &dummy);
        u8 b = com->menuTargetFlags;
        if (b & 1) {
            int mode = (b >> 1) & 3;
            if (D_006928A0 != mode) {
                TOBtlInitStatusWin();
            }
            TOBtlSetStatusWinMode(mode);
        } else {
            TOBtlInitStatusWin();
            TOBtlSetStatusWinMode(3);
        }
    }

    ids = TOGetSaveWindow(0, 0x12, &count);
    if (func_002EEE88(ids, D_006926E8, 6) != 0) {
        TOBtlInitStatusWin();
    }

    for (i = 0; i < 3; i++) {
        if (D_006926E8[i] != 0xFF) {
            int hp = MsGetRamChrHP(D_006926E8[i]);
            int mp = MsGetRamChrMP(D_006926E8[i]);
            int hp_max = MsGetRamChrHPmax(D_006926E8[i]);
            MsGetRamChrMPmax(D_006926E8[i]);

            if (hp != D_006926F0[i].hp) {
                int diff = hp - D_006926F0[i].hp;
                D_006926F0[i].hp_flag = 10;
                D_006926F0[i].hp_step = diff / 10;
                D_006926F0[i].hp = hp;
            }
            if ((s8)D_006926F0[i].hp_flag > 0) {
                D_006926F0[i].hp_disp += D_006926F0[i].hp_step;
                D_006926F0[i].hp_flag--;
            } else {
                D_006926F0[i].hp_disp = hp;
                D_006926F0[i].hp_step = 0;
                D_006926F0[i].hp_flag = 0;
            }
            D_006926F0[i].pad19[0] = TOBtlGetChrParamFontColor(D_006926F0[i].hp_disp, hp_max);

            if (mp != D_006926F0[i].mp) {
                int diff = mp - D_006926F0[i].mp;
                D_006926F0[i].mp_flag = 10;
                D_006926F0[i].mp_step = diff / 10;
                D_006926F0[i].mp = mp;
            }
            if ((s8)D_006926F0[i].mp_flag > 0) {
                D_006926F0[i].mp_disp += D_006926F0[i].mp_step;
                D_006926F0[i].mp_flag--;
            } else {
                D_006926F0[i].mp_disp = mp;
                D_006926F0[i].mp_step = 0;
                D_006926F0[i].mp_flag = 0;
            }
            D_006926F0[i].pad31[0] = 0;

            if (MsGetChrLimitGaugeMax(D_006926E8[i]) > 0) {
                int g = MsGetChrLimitGauge(D_006926E8[i]);
                int gmax = MsGetChrLimitGaugeMax(D_006926E8[i]);
                D_006926F0[i].lim = (g * D_00324354) / gmax;
            } else {
                D_006926F0[i].lim = 0;
            }
            if (D_006926F0[i].lim_disp < D_006926F0[i].lim) {
                D_006926F0[i].lim_disp += 6;
            }
            if (D_006926F0[i].lim_disp > D_006926F0[i].lim) {
                D_006926F0[i].lim_disp = D_006926F0[i].lim;
            }
        }
    }
}

extern s32 D_00324314;
extern s32 D_00324318;
extern s32 D_0032431C;
extern s32 D_00324320;

void ToMakeBtlEasyEdgeFontChrName(int x0, int y0, int x1, int y1, u32 c0, u32 c1);
void TOBtlDrawStatusLimitGauge(int val, int x, int y);

void TOBtlDrawStatusWin(void)
{
    s16 p00[2];
    s32 c10[2];
    s32 c20[2];
    s16 p30[2];
    s16 p40[4];
    u8 col[4];
    s16 p60[2];
    s16 p70[2];
    s16 p80[2];
    s16 p90[2];
    s16 pA0[4];
    s16 pB0[4];
    s16 w;
    s16 h;
    s16 width;
    int i;

    TOMakePktScissor(0, 0, 0x1FF, 0x19F);
    for (i = 0; i < 3; i++) {
        if (D_006926E8[i] != 0xFF) {
            p00[0] = D_0032430C;
            p00[1] = D_0032430E + i * D_00324312;
            width = D_00324310;
            c10[0] = D_00324314;
            c10[1] = D_00324318;
            c20[0] = D_0032431C;
            c20[1] = D_00324320;
            p30[0] = p00[0] + D_00324324;
            p30[1] = p00[1] + D_00324326;
            p40[0] = p00[0] + D_00324328;
            p40[1] = p00[1] + D_0032432A;
            p40[2] = D_0032432C;
            p40[3] = D_0032432A;
            col[0] = D_00324330;
            col[1] = D_00324331;
            col[2] = D_00324332;
            col[3] = D_00324333;
            p60[0] = D_00324334 + p40[0];
            p60[1] = D_00324336 + p40[1];
            p70[0] = D_00324338 + p40[0];
            p70[1] = D_0032433A + p40[1];
            p80[0] = D_0032433C + p40[0];
            p80[1] = D_0032433E + p40[1];
            p90[0] = D_00324340 + p40[0];
            p90[1] = D_00324342 + p40[1];
            pA0[0] = D_00324344 + p40[0];
            pA0[1] = D_00324346 + p40[1];
            pA0[2] = D_00324348;
            pA0[3] = D_0032434A;
            pB0[0] = D_00324350 + pA0[0];
            pB0[1] = D_00324352 + pA0[1];
            pB0[2] = D_00324354;
            pB0[3] = D_00324356;

            switch (D_006928A0) {
            case 3:
                if (D_003252A4 == D_006926E8[i]) {
                    TOMkpShapePair(0x199, 0x19A, p00[0], p00[1], width, c10[0], c10[1]);
                    ToMakeBtlEasyEdgeFontChrName(p00[0], p00[1], p00[0] + 0x32, p00[1], 0x00808080, 0x80A0A0A0);
                    ToMakeBtlEasyEdgeFontChrName(p00[0] + 0x32, p00[1], p00[0] + 0x32 + width, p00[1], 0x80A0A0A0, 0x80A0A0A0);
                    ToMakeBtlEasyEdgeFontChrName(p00[0], p00[1] + 0x13, p00[0] + 0x32, p00[1] + 0x13, 0x00808080, 0x80000000);
                    ToMakeBtlEasyEdgeFontChrName(p00[0] + 0x32, p00[1] + 0x13, p00[0] + 0x32 + width, p00[1] + 0x13, 0x80000000, 0x80000000);
                }
                if (TOGetFFXLang() == 0 && func_001BD360() == 0) {
                    w = TOGetTextWidth(MsGetSaveChrName(D_006926E8[i]), 1);
                    TOMkpMesFont1612Grey(MsGetSaveChrName(D_006926E8[i]), p30[0] - w, p30[1], D_006926F0[i].pad19[0], 1);
                } else {
                    _TOGetMessageWH(0, MsGetRamChrName(D_006926E8[i]), &w, &h, 0, 0);
                    TOMkpBaseMesFont(MsGetRamChrName(D_006926E8[i]), p30[0] - w, p30[1], D_006926F0[i].pad19[0]);
                }
                TOMkpShapeXY(0xE9, p60[0], p60[1]);
                TOMkpValueFontMClutRight(D_006926F0[i].hp_disp, p70[0], p70[1], D_006926F0[i].pad19[0]);
                TOMkpShapeXY(0xEA, p80[0], p80[1]);
                TOMkpValueFontMClutRight(D_006926F0[i].mp_disp, p90[0], p90[1], D_006926F0[i].pad31[0]);
                TOBtlDrawStatusLimitGauge(D_006926F0[i].lim_disp, pA0[0], pA0[1]);
                break;
            case 0:
                if ((toTarget.selectedMask >> D_006926E8[i]) & 1) {
                    TOMkpShapePair(0x199, 0x19A, p00[0], p00[1], width, c20[0], c20[1]);
                    ToMakeBtlEasyEdgeFontChrName(p00[0], p00[1], p00[0] + 0x32, p00[1], 0x00808080, 0x80A0A0A0);
                    ToMakeBtlEasyEdgeFontChrName(p00[0] + 0x32, p00[1], p00[0] + 0x32 + width, p00[1], 0x80A0A0A0, 0x80A0A0A0);
                    ToMakeBtlEasyEdgeFontChrName(p00[0], p00[1] + 0x13, p00[0] + 0x32, p00[1] + 0x13, 0x00808080, 0x80000000);
                    ToMakeBtlEasyEdgeFontChrName(p00[0] + 0x32, p00[1] + 0x13, p00[0] + 0x32 + width, p00[1] + 0x13, 0x80000000, 0x80000000);
                }
                if (TOGetFFXLang() == 0 && func_001BD360() == 0) {
                    w = TOGetTextWidth(MsGetSaveChrName(D_006926E8[i]), 1);
                    TOMkpMesFont1612Grey(MsGetSaveChrName(D_006926E8[i]), p30[0] - w, p30[1], D_006926F0[i].pad19[0], 1);
                } else {
                    _TOGetMessageWH(0, MsGetRamChrName(D_006926E8[i]), &w, &h, 0, 0);
                    TOMkpBaseMesFont(MsGetRamChrName(D_006926E8[i]), p30[0] - w, p30[1], D_006926F0[i].pad19[0]);
                }
                TOMkpShapeXY(0xE9, p60[0], p60[1]);
                TOMkpValueFontMClutRight(D_006926F0[i].hp_disp, p70[0], p70[1], D_006926F0[i].pad19[0]);
                TOMkpEasyStrFontM(D_00570E30, p70[0] + 8, p70[1]);
                ((void (*)(int, int, int))TOMkpValueFontMClutRight)(MsGetRamChrHPmax(D_006926E8[i]), p90[0], p90[1]);
                break;
            case 1:
                if ((toTarget.selectedMask >> D_006926E8[i]) & 1) {
                    TOMkpShapePair(0x199, 0x19A, p00[0], p00[1], width, c20[0], c20[1]);
                    ToMakeBtlEasyEdgeFontChrName(p00[0], p00[1], p00[0] + 0x32, p00[1], 0x00808080, 0x80A0A0A0);
                    ToMakeBtlEasyEdgeFontChrName(p00[0] + 0x32, p00[1], p00[0] + 0x32 + width, p00[1], 0x80A0A0A0, 0x80A0A0A0);
                    ToMakeBtlEasyEdgeFontChrName(p00[0], p00[1] + 0x13, p00[0] + 0x32, p00[1] + 0x13, 0x00808080, 0x80000000);
                    ToMakeBtlEasyEdgeFontChrName(p00[0] + 0x32, p00[1] + 0x13, p00[0] + 0x32 + width, p00[1] + 0x13, 0x80000000, 0x80000000);
                }
                if (TOGetFFXLang() == 0 && func_001BD360() == 0) {
                    w = TOGetTextWidth(MsGetSaveChrName(D_006926E8[i]), 1);
                    TOMkpMesFont1612Grey(MsGetSaveChrName(D_006926E8[i]), p30[0] - w, p30[1], D_006926F0[i].pad19[0], 1);
                } else {
                    _TOGetMessageWH(0, MsGetRamChrName(D_006926E8[i]), &w, &h, 0, 0);
                    TOMkpBaseMesFont(MsGetRamChrName(D_006926E8[i]), p30[0] - w, p30[1], D_006926F0[i].pad19[0]);
                }
                TOMkpShapeXY(0xEA, p60[0], p60[1]);
                TOMkpValueFontMClutRight(D_006926F0[i].mp_disp, p70[0], p70[1], D_006926F0[i].pad19[0]);
                TOMkpEasyStrFontM(D_00570E30, p70[0] + 8, p70[1]);
                ((void (*)(int, int, int))TOMkpValueFontMClutRight)(MsGetRamChrMPmax(D_006926E8[i]), p90[0], p90[1]);
                break;
            case 2:
                if ((toTarget.selectedMask >> D_006926E8[i]) & 1) {
                    TOMkpShapePair(0x199, 0x19A, p00[0], p00[1], width, c20[0], c20[1]);
                    ToMakeBtlEasyEdgeFontChrName(p00[0], p00[1], p00[0] + 0x32, p00[1], 0x00808080, 0x80A0A0A0);
                    ToMakeBtlEasyEdgeFontChrName(p00[0] + 0x32, p00[1], p00[0] + 0x32 + width, p00[1], 0x80A0A0A0, 0x80A0A0A0);
                    ToMakeBtlEasyEdgeFontChrName(p00[0], p00[1] + 0x13, p00[0] + 0x32, p00[1] + 0x13, 0x00808080, 0x80000000);
                    ToMakeBtlEasyEdgeFontChrName(p00[0] + 0x32, p00[1] + 0x13, p00[0] + 0x32 + width, p00[1] + 0x13, 0x80000000, 0x80000000);
                }
                if (TOGetFFXLang() == 0 && func_001BD360() == 0) {
                    w = TOGetTextWidth(MsGetSaveChrName(D_006926E8[i]), 1);
                    TOMkpMesFont1612Grey(MsGetSaveChrName(D_006926E8[i]), p30[0] - w, p30[1], D_006926F0[i].pad19[0], 1);
                } else {
                    _TOGetMessageWH(0, MsGetRamChrName(D_006926E8[i]), &w, &h, 0, 0);
                    TOMkpBaseMesFont(MsGetRamChrName(D_006926E8[i]), p30[0] - w, p30[1], D_006926F0[i].pad19[0]);
                }
                if (D_006926F0[i].st_cnt != 0) {
                    if (D_006926F0[i].timer-- <= 0) {
                        D_006926F0[i].timer = 0x14;
                        if (++D_006926F0[i].pad3E >= D_006926F0[i].st_cnt) {
                            D_006926F0[i].pad3E = 0;
                        }
                    }
                    if (TOGetFFXLang() == 0 && func_001BD360() == 0) {
                        TOMkpStrFontMCode(MsMenuGetText(1, D_006926F0[i].st_buf[D_006926F0[i].pad3E], 1), p60[0], p70[1]);
                    } else {
                        TOMkpBaseMesFontPlain(MsMenuGetText(1, D_006926F0[i].st_buf[D_006926F0[i].pad3E], 1), p60[0], p70[1]);
                    }
                }
                break;
            }
        }
    }
}

void TOBtlSetStatusWinMode(s8 v)
{
    D_006928A0 = v;
}
