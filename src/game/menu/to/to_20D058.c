/* tu_233 0x20d058-0x20dfc8: low; ~TOSetEnvMovieMessage (config/tu_map.tsv) */
/* Two parts. The first draws the subtitles over a movie when the subtitle option is on: it borrows work memory of the
 * movie player, draws message window 0 and restores the screen settings at the end; called by the files in movie/.
 * The second runs the 2D animation scenes of the menu and battle windows: eight slots in each of three groups, where
 * scenes are started and stopped by name, updated and drawn through the scene player in tk_20EC90.c. */
#include "common.h"
#include "ffx/gs_psm.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_to_ext.h"
#include "ffx/menu_caption.h"
#include "ffx/menu_panel.h"
#include "ffx/menu_track.h"
#include "ffx/menu_layout.h"
#include "ffx/menu_popup.h"
#include "ffx/menu_screens.h"

void TOSetEnvMovieMessage(void)
{
    R4Pmode pmode;

    if (Sg_GetDispMode()) {
        pmode.word = 0x42; /* en2 and amod */
        pmode.bits.alp = 0;
        GS_PMODE = pmode.word;
    }
}

void TOInitMovieMessage(int movieWidth, int movieHeight)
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
                TOTransImageLH(g_TOMovieMsgImageBuf, 0x2100, SCE_GS_PSMT8H, 0, 0, 0x200, 0x80);
                g_TOMovieMessageFlagC = 1;
                TOSetMessageWindowMode(1);
                g_TOMovieMessageX = movieWidth;
                g_TOMovieMessageY = movieHeight;
            }
        }
    }
}

void TODrawMovieMessage(void)
{
    s32 unused[4]; /* DEBT(PADDING): the original frame has 16 unused bytes here */
    s32 frameCount;
    SgDBuffDc *buffers;

    Sg_GetDBuffDC(&frameCount);
    if (Sg_GetDispMode() != 0) {
        TODapsDraw();
    }
    if (g_TOMovieMessageEnable != 0 && ((MsGetSaveMenu()->options.flags >> 9) & 1) && Sg_GetDispMode() != 0) {
        TOTransTexture();
        buffers = Sg_GetDBuffDC(&frameCount);
        TOSetPktBuffAdrs(g_TOMovieMsgPktBuf, g_TOMovieMsgPktBufSize, (g_TOMovieMsgPktBufSize / 4) * 3);
        TOOpenPktbuff();
        if (Sg_GetDispMode() == 6) {
            TOMakePktScissor(0, 0, MENU_SCREEN_W - 1, MENU_SCREEN_H - 1);
        } else {
            TOMakePktFrame(0x108, 8, SCE_GS_PSMCT32, 0);
            TOMakePktXYOffset(MENU_ORIGIN_X * 16, MENU_ORIGIN_Y * 16);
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
            if ((frameCount & 1) == 0) {
                TOMakePktFrame(buffers->page[0].draw[0].bits.frame.FBP, buffers->page[0].draw[0].bits.frame.FBW, buffers->page[0].draw[0].bits.frame.PSM, (s32)buffers->page[0].draw[0].bits.frame.FBMSK);
            } else {
                TOMakePktFrame(buffers->page[1].draw[0].bits.frame.FBP, buffers->page[1].draw[0].bits.frame.FBW, buffers->page[1].draw[0].bits.frame.PSM, (s32)buffers->page[1].draw[0].bits.frame.FBMSK);
            }
            TOMakePktXYOffset(MENU_ORIGIN_X * 16, MENU_ORIGIN_Y * 16);
            TOMakePktScissor(0, 0, 0x27F, 0x19F);
            TOMkpMovieMessageImage(0x2100, 0, 0x120, 0x280, 0x80);
            if ((frameCount & 1) == 0) {
                TOMakePktXYOffset(buffers->page[0].draw[0].bits.xyoffset.OFX, buffers->page[0].draw[0].bits.xyoffset.OFY);
            } else {
                TOMakePktXYOffset(buffers->page[1].draw[0].bits.xyoffset.OFX, buffers->page[1].draw[0].bits.xyoffset.OFY);
            }
            TOClosePktbuff();
            TODrawKick();
        }
        toPad.scanRequest = 1;
    }
}

/* PMODE as bit fields of a word: with the byte fields of R4Pmode the code differs. */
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

void TOMovieMessageEnd(void)
{
    ToGsPmode pmode;

    TOClearMessageSlot(0);
    g_TOMovieMessageEnable = 0;
    if (g_TOMovieMessageFlagB != 0) {
        pmode.EN1 = 0;
        pmode.EN2 = 1;
        pmode.MMOD = 0;
        pmode.AMOD = 1;
        pmode.SLBG = 0;
        pmode.ALP = 0x80;
        GS_PMODE = *(u64 *)&pmode;
        if (g_TOMovieMessageFlagC == 1) {
            TOTransImageHL(g_TOMovieMsgImageBuf, 0x2100, SCE_GS_PSMT8H, 0, 0, 0x200, 0x80);
        }
        TOSetMessageWindowMode(0);
        g_TOMovieMessageFlagB = 0;
        g_TOMovieMessageFlagC = 0;
    }
}

void TODebugClearPrintFlag(void)
{
#ifdef FFX_TARGET_SEP28
    g_TODebugPrintFlag++;
    g_TODebugPrintFlag %= 4;
#else
    g_TODebugPrintFlag = 0;
#endif
}

int TODebugGetPadPrintFlag(void)
{
#ifdef FFX_TARGET_SEP28
    return g_TODebugPrintFlag;
#else
    return 0;
#endif
}

/* Starts, watches and stops the scenes of a bank, then moves the used slots to the front. */
void TOSeqCtrl(int bank)
{
    Ent32 active[8];
    int slot;
    Ent32 *out;

    for (slot = 0; slot < 8; slot++) {
        switch (g_TOSeqSlots[bank][slot].state) {
        case 1:
            TkMenuStartScene(bank, g_TOSeqSlots[bank][slot].scene);
            g_TOSeqSlots[bank][slot].state = 2;
            /* fall through */
        case 2:
            if (g_TOSeqSlots[bank][slot].loop == 1) {
                g_TOSeqSlots[bank][slot].state = 3;
            } else if (TkMenuIsTermScene(bank, g_TOSeqSlots[bank][slot].scene) != 0) {
                g_TOSeqSlots[bank][slot].state = 4;
            }
            break;
        case 3:
            break;
        case 4:
            TkMenuStopScene(bank, g_TOSeqSlots[bank][slot].scene);
            g_TOSeqSlots[bank][slot].state = 0;
            break;
        }
    }
    memset(active, 0, sizeof(active));
    out = active;
    for (slot = 0; slot < 8; slot++) {
        if (g_TOSeqSlots[bank][slot].state != 0) {
            *out++ = g_TOSeqSlots[bank][slot];
        }
    }
    __builtin_memcpy(g_TOSeqSlots[bank], active, sizeof(active));
}

void TOSeqDraw(int bank, int layer)
{
    int slot;

    for (slot = 0; slot < 8; slot++) {
        if (g_TOSeqSlots[bank][slot].state == 2 || g_TOSeqSlots[bank][slot].state == 3) {
            TOMenuExecLayerHandle(bank, layer, g_TOSeqSlots[bank][slot].scene);
        }
    }
}

#ifdef FFX_MSG_LEGACY
void TkMenuExecLayer(int bank, int layer);
#endif

void TOSeqDrawLayer(int bank, int layer)
{
#ifdef FFX_MSG_LEGACY
    TkMenuExecLayer(bank, layer);
#else
    TOSeqDraw(bank, layer);
#endif
}

/* Asks for a scene by name. 0: it is in a slot already, unknown, or no slot is free. */
int TOSeqStartScene(int bank, const char *name)
{
    int slot;

    for (slot = 0; slot < 8; slot++) {
        if (strcmp(name, g_TOSeqSlots[bank][slot].name) == 0) {
            return 0;
        }
    }
    for (slot = 0; slot < 8; slot++) {
        if (g_TOSeqSlots[bank][slot].state == 0) {
            if ((g_TOSeqSlots[bank][slot].scene = TkMenuGetSceneHandle(bank, name)) == 0) {
                return 0;
            }
            g_TOSeqSlots[bank][slot].state = 1;
            strcpy(g_TOSeqSlots[bank][slot].name, name);
            break;
        }
    }
    return slot != 8;
}

/* The same; TOSeqStopExecScene and TOSeqInitScene leave this one alone. */
int TOSeqStartSceneNoErase(int bank, const char *name)
{
    int slot;

    for (slot = 0; slot < 8; slot++) {
        if (strcmp(name, g_TOSeqSlots[bank][slot].name) == 0) {
            return 0;
        }
    }
    for (slot = 0; slot < 8; slot++) {
        if (g_TOSeqSlots[bank][slot].state == 0) {
            if ((g_TOSeqSlots[bank][slot].scene = TkMenuGetSceneHandle(bank, name)) == 0) {
                return 0;
            }
            g_TOSeqSlots[bank][slot].state = 1;
            g_TOSeqSlots[bank][slot].keep = 1;
            strcpy(g_TOSeqSlots[bank][slot].name, name);
            break;
        }
    }
    return slot != 8;
}

/* The same for a scene that is drawn until it is stopped. */
int TOSeqStartSceneDrawContinue(int bank, const char *name)
{
    int slot;

    for (slot = 0; slot < 8; slot++) {
        if (strcmp(name, g_TOSeqSlots[bank][slot].name) == 0) {
            return 0;
        }
    }
    for (slot = 0; slot < 8; slot++) {
        if (g_TOSeqSlots[bank][slot].state == 0) {
            if ((g_TOSeqSlots[bank][slot].scene = TkMenuGetSceneHandle(bank, name)) == 0) {
                return 0;
            }
            g_TOSeqSlots[bank][slot].state = 1;
            g_TOSeqSlots[bank][slot].loop = 1;
            strcpy(g_TOSeqSlots[bank][slot].name, name);
            break;
        }
    }
    return slot != 8;
}

int TOSeqStopScene(int bank, const char *name)
{
    int slot;

    for (slot = 0; slot < 8; slot++) {
        if ((u16)(g_TOSeqSlots[bank][slot].state - 1) < 3 && strcmp(name, g_TOSeqSlots[bank][slot].name) == 0) {
            g_TOSeqSlots[bank][slot].state = 4;
            g_TOSeqSlots[bank][slot].name[0] = 0;
            break;
        }
    }
    return slot != 8;
}

/* Stops the running scenes, except those started with NoErase. */
void TOSeqStopExecScene(int bank)
{
    Ent32 *entry = g_TOSeqSlots[bank];
    int j;

    for (j = 0; j < 8; j++) {
        if (entry->keep != 1 && (u16)(entry->state - 2) < 2) {
            entry->state = 4;
            entry->name[0] = 0;
        }
        entry++;
    }
}

/* The same, with the scenes that have not begun yet. */
void TOSeqInitScene(int bank)
{
    Ent32 *entry = g_TOSeqSlots[bank];
    int j;

    for (j = 0; j < 8; j++) {
        if (entry->keep != 1 && (u16)(entry->state - 1) < 3) {
            entry->state = 4;
            entry->name[0] = 0;
        }
        entry++;
    }
}

void TOSeqInitAllScene(int bank)
{
    Ent32 *entry = g_TOSeqSlots[bank];
    int j;

    for (j = 0; j < 8; j++) {
        if ((u16)(entry->state - 1) < 3) {
            entry->state = 4;
            entry->name[0] = 0;
        }
        entry++;
    }
}

int TOSeqHasScene(int bank, const char *name)
{
    int slot;

    for (slot = 0; slot < 8; slot++) {
        if (strcmp(name, g_TOSeqSlots[bank][slot].name) == 0) {
            return 1;
        }
    }
    return 0;
}

void TOSeqClearSlots(void)
{
    Ent32 *entry;
    int bank;
    int j;

    for (bank = 0; bank < 3; bank++) {
        entry = g_TOSeqSlots[bank];
        for (j = 7; j >= 0; j--) {
            entry->state = 0;
            entry->name[0] = 0;
            entry++;
        }
    }
}

#ifndef FFX_TARGET_SEP28
/* Frees the slots without stopping their scenes. */
void TOSeqBuffFlashScene(int bank)
{
    Ent32 *entry = g_TOSeqSlots[bank];
    int j;

    for (j = 7; j >= 0; j--) {
        entry->state = 0;
        entry->name[0] = 0;
        entry++;
    }
}
#endif

int TOSeqGetSceneStatus(int bank, const char *name)
{
    int slot;

    for (slot = 0; slot < 8; slot++) {
        if (strcmp(name, g_TOSeqSlots[bank][slot].name) == 0) {
            return g_TOSeqSlots[bank][slot].state;
        }
    }
    return 0;
}

int TOSeqCheckTermScene(int bank, const char *name)
{
    int ended;
    int slot;

    for (slot = 0, ended = 1; slot < 8; slot++) {
        if (strcmp(name, g_TOSeqSlots[bank][slot].name) == 0) {
            if (TkMenuIsTermScene(bank, g_TOSeqSlots[bank][slot].scene) == 0) {
                ended = 0;
            }
            return ended;
        }
    }
    return 0;
}

void TOSeqSetScenePosByName(int bank, const char *name, int x, int y)
{
    int slot;

    for (slot = 0; slot < 8; slot++) {
        if (strcmp(name, g_TOSeqSlots[bank][slot].name) == 0) {
            TkMenuSetSceneOffset(bank, g_TOSeqSlots[bank][slot].scene, x, y);
        }
    }
}
