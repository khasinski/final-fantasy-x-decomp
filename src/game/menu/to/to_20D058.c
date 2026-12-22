/* tu_233 0x20d058-0x20dfc8: low; ~TOSetEnvMovieMessage (config/tu_map.tsv) */
#define TOOpenPktbuff _hdr_TOOpenPktbuff
#include "common.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_to_ext.h"
#include "ffx/menu_caption.h"
#include "ffx/menu_panel.h"
#include "ffx/menu_track.h"
#include "ffx/menu_layout.h"
#include "ffx/menu_popup.h"
#undef TOOpenPktbuff
void TOOpenPktbuff(void);

void TOSetEnvMovieMessage(void)
{
    R4Pmode v;

    if (Sg_GetDispMode()) {
        *(u64 *)&v = 0x42; /* DEBT(CAST): whole-register init of the bit-field view */
        v.alp = 0;
        GS_PMODE = *(u64 *)&v;
    }
}

void TOInitMovieMessage(int x, int y)
{
    if ((MsGetSaveMenu()->options.flags >> 9) & 1) {
        g_TOMovieMessageEnable = 1;
        if (Sg_GetDispMode()) {
            g_TOMovieMsgWorkBase = MovieGetMsgWorkBase();
            g_TOMovieMsgWorkSize = MovieGetMsgWorkSize();
            g_TOMovieMsgImageBuf = (void *)g_TOMovieMsgWorkBase;
            g_TOMovieMsgImageBufSize = 0x20000;
            g_TOMovieMsgPktBufSize = 0x40000;
            g_TOMovieMsgPktBuf = g_TOMovieMsgWorkBase + 0x20000;
            if (Sg_GetDispMode() != 6) {
                g_TOMovieMessageFlagB = 1;
                TOTransImageLH(g_TOMovieMsgImageBuf, 0x2100, 0x1B, 0, 0, 0x200, 0x80);
                g_TOMovieMessageFlagC = 1;
                TOSetMessageWindowMode(1);
                g_TOMovieMessageX = x;
                g_TOMovieMessageY = y;
            }
        }
    }
}

void _to_TOMkpMovieMessageImage(s32, s32, s32, s32, s32) __asm__("TOMkpMovieMessageImage");

void TODrawMovieMessage(void)
{
    s32 unused[4];
    s32 dc;
    SgDBuffDc *db;

    Sg_GetDBuffDC(&dc);
    if (Sg_GetDispMode() != 0) {
        TODapsDraw();
    }
    if (g_TOMovieMessageEnable != 0 && ((MsGetSaveMenu()->options.flags >> 9) & 1) && Sg_GetDispMode() != 0) {
        TOTransTexture();
        db = Sg_GetDBuffDC(&dc);
        TOSetPktBuffAdrs(g_TOMovieMsgPktBuf, g_TOMovieMsgPktBufSize, (g_TOMovieMsgPktBufSize / 4) * 3);
        TOOpenPktbuff();
        if (Sg_GetDispMode() == 6) {
            TOMakePktScissor(0, 0, 0x1FF, 0x19F);
        } else {
            TOMakePktFrame(0x108, 8, 0, 0);
            TOMakePktXYOffset(0x7000, 0x7300);
            TOMakePktScissor(0, 0, 0x1FF, 0x7F);
            TOMakePktDirectBoxXYWH(0, 0, 0x200, 0x80, 0, 0, 0, 0);
        }
        TOBtlInitGS();
        TODrawWindow(0);
        TODrawMessage(0);
        TOClosePktbuff();
        TODrawKick();
        if (Sg_GetDispMode() != 0 && Sg_GetDispMode() != 6) {
            TOOpenPktbuff();
            if ((dc & 1) == 0) {
                TOMakePktFrame(db->page[0].draw[0].bits.frame.FBP, db->page[0].draw[0].bits.frame.FBW, db->page[0].draw[0].bits.frame.PSM, (s32)db->page[0].draw[0].bits.frame.FBMSK);
            } else {
                TOMakePktFrame(db->page[1].draw[0].bits.frame.FBP, db->page[1].draw[0].bits.frame.FBW, db->page[1].draw[0].bits.frame.PSM, (s32)db->page[1].draw[0].bits.frame.FBMSK);
            }
            TOMakePktXYOffset(0x7000, 0x7300);
            TOMakePktScissor(0, 0, 0x27F, 0x19F);
            _to_TOMkpMovieMessageImage(0x2100, 0, 0x120, 0x280, 0x80);
            if ((dc & 1) == 0) {
                TOMakePktXYOffset(db->page[0].draw[0].bits.xyoffset.OFX, db->page[0].draw[0].bits.xyoffset.OFY);
            } else {
                TOMakePktXYOffset(db->page[1].draw[0].bits.xyoffset.OFX, db->page[1].draw[0].bits.xyoffset.OFY);
            }
            TOClosePktbuff();
            TODrawKick();
        }
        *(s8 *)&D_003238D0 = 1;
    }
}

typedef struct {
    unsigned EN1 : 1;
    unsigned EN2 : 1;
    unsigned CRTMD : 3;
    unsigned MMOD : 1;
    unsigned AMOD : 1;
    unsigned SLBG : 1;
    unsigned ALP : 8;
    unsigned p0 : 16;
    unsigned int p1;
} ToGsPmode;

extern s8 _to_g_TOMovieMessageEnable __asm__("g_TOMovieMessageEnable");
extern s8 _to_g_TOMovieMessageFlagB __asm__("g_TOMovieMessageFlagB");
extern s8 _to_g_TOMovieMessageFlagC __asm__("g_TOMovieMessageFlagC");

int TOMovieMessageEnd(void)
{
    ToGsPmode pmode;

    TOClearMessageSlot(0);
    _to_g_TOMovieMessageEnable = 0;
    if (_to_g_TOMovieMessageFlagB != 0) {
        pmode.EN1 = 0;
        pmode.EN2 = 1;
        pmode.MMOD = 0;
        pmode.AMOD = 1;
        pmode.SLBG = 0;
        pmode.ALP = 0x80;
        *(volatile u64 *)0x12000000 = *(u64 *)&pmode; /* volatile: GS PMODE (HW MMIO) */
        if (_to_g_TOMovieMessageFlagC == 1) {
            TOTransImageHL(g_TOMovieMsgImageBuf, 0x2100, 0x1B, 0, 0, 0x200, 0x80);
        }
        TOSetMessageWindowMode(0);
        _to_g_TOMovieMessageFlagB = 0;
        _to_g_TOMovieMessageFlagC = 0;
    }
}

void TODebugClearPrintFlag(void)
{
    g_TODebugPrintFlag = 0;
}

int TODebugGetPadPrintFlag(void)
{
    return 0;
}

void TOSeqCtrl(int i)
{
    Ent32 tmp[8];
    int j;
    Ent32 *dst;

    for (j = 0; j < 8; j++) {
        switch (g_TOSeqSlots[i][j].h0) {
        case 1:
            TkMenuStartScene(i, g_TOSeqSlots[i][j].w1C);
            g_TOSeqSlots[i][j].h0 = 2;
        case 2:
            if (g_TOSeqSlots[i][j].h4 == 1) {
                g_TOSeqSlots[i][j].h0 = 3;
            } else if (TkMenuIsTermScene(i, g_TOSeqSlots[i][j].w1C) != 0) {
                g_TOSeqSlots[i][j].h0 = 4;
            }
            break;
        case 3:
            break;
        case 4:
            TkMenuStopScene(i, g_TOSeqSlots[i][j].w1C);
            g_TOSeqSlots[i][j].h0 = 0;
            break;
        }
    }
    func_002EF0D0(tmp, 0, sizeof(tmp));
    dst = tmp;
    for (j = 0; j < 8; j++) {
        if (g_TOSeqSlots[i][j].h0 != 0) {
            *dst++ = g_TOSeqSlots[i][j];
        }
    }
    __builtin_memcpy(g_TOSeqSlots[i], tmp, sizeof(tmp));
}

void TOSeqDraw(int i, int b)
{
    int j;

    for (j = 0; j < 8; j++) {
        if (g_TOSeqSlots[i][j].h0 == 2 || g_TOSeqSlots[i][j].h0 == 3) {
            TOMenuExecLayerHandle(i, b, g_TOSeqSlots[i][j].w1C);
        }
    }
}

void TOSeqDrawLayer(int i, int b)
{
    TOSeqDraw(i, b);
}

int TOSeqStartScene(int i, const char *name)
{
    int j;

    for (j = 0; j < 8; j++) {
        if (func_002F05E8(name, &g_TOSeqSlots[i][j].b8) == 0) {
            return 0;
        }
    }
    for (j = 0; j < 8; j++) {
        if (g_TOSeqSlots[i][j].h0 == 0) {
            if ((g_TOSeqSlots[i][j].w1C = TkMenuGetSceneHandle(i, name)) == 0) {
                return 0;
            }
            g_TOSeqSlots[i][j].h0 = 1;
            func_002F072C((char *)&g_TOSeqSlots[i][j].b8, name);
            break;
        }
    }
    return j != 8;
}

int TOSeqStartSceneNoErase(int i, const char *name)
{
    int j;

    for (j = 0; j < 8; j++) {
        if (func_002F05E8(name, &g_TOSeqSlots[i][j].b8) == 0) {
            return 0;
        }
    }
    for (j = 0; j < 8; j++) {
        if (g_TOSeqSlots[i][j].h0 == 0) {
            if ((g_TOSeqSlots[i][j].w1C = TkMenuGetSceneHandle(i, name)) == 0) {
                return 0;
            }
            g_TOSeqSlots[i][j].h0 = 1;
            g_TOSeqSlots[i][j].h2 = 1;
            func_002F072C((char *)&g_TOSeqSlots[i][j].b8, name);
            break;
        }
    }
    return j != 8;
}

int TOSeqStartSceneDrawContinue(int i, const char *name)
{
    int j;

    for (j = 0; j < 8; j++) {
        if (func_002F05E8(name, &g_TOSeqSlots[i][j].b8) == 0) {
            return 0;
        }
    }
    for (j = 0; j < 8; j++) {
        if (g_TOSeqSlots[i][j].h0 == 0) {
            if ((g_TOSeqSlots[i][j].w1C = TkMenuGetSceneHandle(i, name)) == 0) {
                return 0;
            }
            g_TOSeqSlots[i][j].h0 = 1;
            g_TOSeqSlots[i][j].h4 = 1;
            func_002F072C((char *)&g_TOSeqSlots[i][j].b8, name);
            break;
        }
    }
    return j != 8;
}

int TOSeqStopScene(int i, const char *name)
{
    int j;

    for (j = 0; j < 8; j++) {
        if ((u16)(g_TOSeqSlots[i][j].h0 - 1) < 3 && func_002F05E8(name, &g_TOSeqSlots[i][j].b8) == 0) {
            g_TOSeqSlots[i][j].h0 = 4;
            g_TOSeqSlots[i][j].b8 = 0;
            break;
        }
    }
    return j != 8;
}

void TOSeqStopExecScene(int i)
{
    Ent32 *p = g_TOSeqSlots[i];
    int j;

    for (j = 0; j < 8; j++) {
        if (p->h2 != 1 && (u16)(p->h0 - 2) < 2) {
            p->h0 = 4;
            p->b8 = 0;
        }
        p++;
    }
}

void TOSeqInitScene(int i)
{
    Ent32 *p = g_TOSeqSlots[i];
    int j;

    for (j = 0; j < 8; j++) {
        if (p->h2 != 1 && (u16)(p->h0 - 1) < 3) {
            p->h0 = 4;
            p->b8 = 0;
        }
        p++;
    }
}

void TOSeqInitAllScene(int i)
{
    Ent32 *p = g_TOSeqSlots[i];
    int j;

    for (j = 0; j < 8; j++) {
        if ((u16)(p->h0 - 1) < 3) {
            p->h0 = 4;
            p->b8 = 0;
        }
        p++;
    }
}

int TOSeqHasScene(int i, const char *name)
{
    int j;

    for (j = 0; j < 8; j++) {
        if (func_002F05E8(name, &g_TOSeqSlots[i][j].b8) == 0) {
            return 1;
        }
    }
    return 0;
}

void TOSeqClearSlots(void)
{
    Ent32 *p;
    int i;
    int j;

    for (i = 0; i < 3; i++) {
        p = g_TOSeqSlots[i];
        for (j = 7; j >= 0; j--) {
            p->h0 = 0;
            p->b8 = 0;
            p++;
        }
    }
}

void TOSeqBuffFlashScene(int i)
{
    Ent32 *p = g_TOSeqSlots[i];
    int j;

    for (j = 7; j >= 0; j--) {
        p->h0 = 0;
        p->b8 = 0;
        p++;
    }
}

int TOSeqGetSceneStatus(int i, const char *name)
{
    int j;

    for (j = 0; j < 8; j++) {
        if (func_002F05E8(name, &g_TOSeqSlots[i][j].b8) == 0) {
            return g_TOSeqSlots[i][j].h0;
        }
    }
    return 0;
}

int TOSeqCheckTermScene(int i, const char *name)
{
    int ok;
    int j;

    for (j = 0, ok = 1; j < 8; j++) {
        if (func_002F05E8(name, &g_TOSeqSlots[i][j].b8) == 0) {
            if (TkMenuIsTermScene(i, g_TOSeqSlots[i][j].w1C) == 0) {
                ok = 0;
            }
            return ok;
        }
    }
    return 0;
}

void TOSeqSetScenePosByName(int i, const char *name, int c, int d)
{
    int j;

    for (j = 0; j < 8; j++) {
        if (func_002F05E8(name, &g_TOSeqSlots[i][j].b8) == 0) {
            TkMenuSetSceneOffset(i, g_TOSeqSlots[i][j].w1C, c, d);
        }
    }
}
