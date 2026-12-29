/* tu_110 0x1691c8-0x16cd98: low; ~TOMenuMainHelpSleep (config/tu_map.tsv) */
/* Help menu driven by a data file: lists of records for texts, shapes, numbers and pictures with links for the
 * cursor, conditions and sounds. The start function loads the file of the wanted page, one function moves the cursor
 * each frame and one draws the records; the help screen calls all three through function pointers. The HDD
 * installation page uses the same code. The small functions at the end read save data, pad buttons and HDD state. */
#include "common.h"
#include "ffx/menu_vram.h"
#include "ffx/dma_channel.h"
#include "ffx/yi_map.h"
#include "ffx/chr_menu_ext.h"
#include "ffx/atel_movie.h"
#include "ffx/tex_anim.h"
#include "ffx/globals.h"
#include "ffx/menu_to_ext.h"
#include "ffx/gs_regs.h"
#include "ffx/gs_psm.h"
#include "ffx/op_pad.h"
#include "ffx/message_codes.h"
#include "ffx/menu_screens.h"

int get_hdd_inst_info_thunk(void) {
    return get_hdd_inst_info();
}

void movie_reset(void)
{
    g_SaMenuData = 0;
    g_SaMenuTexBuf = 0;
    g_HelpPictureBuf = 0;
    g_SaMenuValueSlots = 0;
    g_SaMenuLists = 0;
    g_SaMenuListCount = 0;
    g_SaMenuShapeRects = 0;
    g_SaMenuTexts = 0;
    g_SaMenuValuePairs = 0;
    g_MsgExpandBuf = 0;
    g_HelpMemUsed = 0;
    g_KernelMonsterRecords = 0;
    g_SaMenuPadTrg = 0;
    g_SaMenuPad = 0;
    g_SaMenuPadRep = 0;
}

typedef struct {
    /* 0x00 */ s16 fnIdx; /* negative: no condition */
    /* 0x02 */ s16 arg;
    /* 0x04 */ s8 mode;   /* 0: free if the condition holds, 1: free if not */
    /* 0x08 */ s32 off;   /* record, from g_SaMenuData */
} SaMenuLink;

/* A union, not a plain float: gcc takes a store to it for a possible change of an int variable (w, h in menu_list_draw). */
typedef union {
    float f;
    s32 w;
} ToScrollOffset;

/* One record of the help menu file, 0x138 bytes. The names are guessed from the use in this file.
   A *Slot is an index into g_SaMenuValueSlots, negative for none; a *Func is an index into g_SaMenuCondFuncs. */
typedef struct {
    /* 0x00 */ u8 kind;           /* RECORD_TEXT ... */
    /* 0x01 */ u8 flags;          /* bit 0: current record at the start */
    /* 0x02 */ u8 padKind;        /* moves by 0: held keys, 1: new keys, 2: repeated keys */
    /* 0x04 */ s16 x;
    /* 0x06 */ s16 y;
    /* 0x08 */ s16 w;
    /* 0x0A */ s16 h;
    /* 0x0C */ s16 offsetX;       /* kind 2: from the current record */
    /* 0x0E */ s16 offsetY;
    /* 0x10 */ s16 drawX;         /* last position on the screen */
    /* 0x12 */ s16 drawY;
    /* 0x14 */ s16 pictureGroup;  /* file group on the disc */
    /* 0x16 */ s16 index;         /* first text, shape or picture; kind 3: function */
    /* 0x18 */ s16 indexSlot;     /* added to index */
    /* 0x1A */ s16 shownPicture;
    /* 0x1C */ u16 pairCount;     /* pairs of g_SaMenuValuePairs to set when the record becomes current */
    /* 0x1E */ s16 firstPair;
    /* 0x20 */ s16 hideFunc;      /* see MenuRecordCondition */
    /* 0x22 */ s16 hideArg;
    /* 0x24 */ s16 textArgSlot;
    /* 0x26 */ s16 xSlot;
    /* 0x28 */ s16 ySlot;
    /* 0x2A */ u8 step;           /* kind 6: loading step; kind 3: font of the number */
    /* 0x2B */ s8 hideMode;
    /* 0x2C */ u8 r, g, b, a;
    /* 0x30 */ SaMenuLink links[8]; /* by key, LINK_UP ... */
    /* 0x90 */ u8 pad90[0x60];
    /* 0xF0 */ s16 moveSound;
    /* 0xF2 */ s16 confirmSound;
    /* 0xF4 */ s16 cancelSound;
    /* 0xF6 */ s16 listSound;     /* move to another list */
    /* 0xF8 */ s16 blockedSound;
    /* 0xFA */ s8 requestKind;    /* g_KernelPostRequestKind */
    /* 0xFB */ s8 requestKey;     /* 0: none, 1: pad bit 0x40, 2: pad bit 0x20 */
    /* 0xFC */ s8 requestMode;
    /* 0xFE */ s16 requestArgSlot;
    /* 0x100 */ s16 requestFunc;
    /* 0x102 */ s16 requestFuncArg;
    /* 0x104 */ u8 valueFlags;    /* 1: the keys change a value, 2: it wraps around, 4: positive step */
    /* 0x105 */ s8 valueKeys;
    /* 0x106 */ s8 valuePadKind;
    /* 0x108 */ u16 valueMin;
    /* 0x10A */ u16 valueMax;
    /* 0x10C */ s16 valueSlot;
    /* 0x10E */ u8 pad10E[2];
    /* 0x110 */ s8 scrollMode;    /* SCROLL_NONE ... */
    /* 0x111 */ u8 pad111[3];
    /* 0x114 */ u16 scrollDelay;  /* frames left */
    /* 0x116 */ u16 scrollFrames; /* frames left, keys are off until 0 */
    /* 0x118 */ ToScrollOffset scrollX; /* what has been scrolled so far */
    /* 0x11C */ ToScrollOffset scrollY;
    /* 0x120 */ u16 startDelay;   /* see ResetRecords */
    /* 0x122 */ u16 startFrames;
    /* 0x124 */ float speedX;     /* added to scrollX in every frame */
    /* 0x128 */ float speedY;
    /* 0x12C */ u8 pad12C[0xC];
} SaMenuRecord;

typedef struct {
    void (*reset)(void);
    void (*step)(void);
    void (*draw)(void);
    void (*end)(void);
    void (*start)(u32);
    s32 dataFile;     /* file numbers in the group, names guessed from sa_menu_start */
    s32 textureFile;
    s32 fileGroup;    /* by language */
    s32 vramBase;     /* g_SaMenuVramBase */
    s32 textureHandle;
    sptr (**fn)(int); /* number or text address */
    void (**setFuncs)(int, int);
    s32 extraFile;    /* third file number, never read */
    void (**actionFuncs)(int);
} SaMenuSetup;

/* SaMenuRecord.kind */
enum { RECORD_TEXT = 0, RECORD_SHAPE = 1, RECORD_SHAPE_AT_CURSOR = 2, RECORD_NUMBER = 3, RECORD_CONFIRM_KEY = 4, RECORD_PICTURE = 6 };

/* SaMenuRecord.scrollMode */
enum { SCROLL_NONE = 0, SCROLL_ENDLESS = 1, SCROLL_SLIDE_IN = 2 };

/* Index of SaMenuRecord.links by the key that was pressed */
enum { LINK_UP = 0, LINK_DOWN = 1, LINK_LEFT = 2, LINK_RIGHT = 3, LINK_CIRCLE = 4, LINK_SQUARE = 5, LINK_TRIANGLE = 6, LINK_CROSS = 7 };

extern SaMenuRecord *g_SaMenuCurRecord;
extern SaMenuRecord *g_SaMenuShownList;
extern sptr g_SaMenuCurRecordOffset;
extern SaTaskGroup *g_SaMenuTaskGroup;
extern SaMenuSetup _to_g_HddMenuEnterFunc __asm__("g_HddMenuEnterFunc");
extern sptr (**g_SaMenuCondFuncs)(int);
void TOMenuHelpSetExtMode(int, int);
void TOMenuTermHelp(void);
void ResetRecords(void);
u8 *MsgExpandCodes(u8 *, u8 *, int, int *, int *);
u16 TOMenuGetControlPad(void);
u16 TOMenuGetControlPadTrg(void);
u16 TOMenuGetControlPadRep(void);
int SaMenu_loadSbinTextures(sptr);

static inline void setRecordValues(SaMenuRecord *record)
{
    if (record->pairCount != 0) {
        s32 *pair = g_SaMenuValuePairs[record->firstPair];
        int k;

        for (k = 0; k < record->pairCount; k++, pair += 2) {
            g_SaMenuValueSlots[pair[0]].w = pair[1];
        }
    }
}

void MenuCursorBlocked(void)
{
    u16 pad;
    int dir;
    SaMenuRecord *target;
    int i;

    g_SaMenuMoveAllowed = 0;
    if (g_SaMenuLists == 0) {
        return;
    }
    if (g_SaMenuCurRecord == 0) {
        return;
    }
    pad = 0;
    switch (g_SaMenuCurRecord->padKind) {
    case 0:
        pad = g_SaMenuPad;
        break;
    case 1:
        pad = g_SaMenuPadTrg;
        break;
    case 2:
        pad = g_SaMenuPadRep;
        break;
    }
    if (pad == 0) {
        return;
    }
    dir = -1;
    if (pad & OP_PAD_UP) dir = LINK_UP;
    if (pad & OP_PAD_DOWN) dir = LINK_DOWN;
    if (pad & OP_PAD_RIGHT) dir = LINK_RIGHT;
    if (pad & OP_PAD_LEFT) dir = LINK_LEFT;
    if (pad & OP_PAD_CIRCLE) dir = LINK_CIRCLE;
    if (pad & OP_PAD_CROSS) dir = LINK_CROSS;
    if (pad & OP_PAD_SQUARE) dir = LINK_SQUARE;
    if (pad & OP_PAD_TRIANGLE) dir = LINK_TRIANGLE;
    if (dir < 0) {
        return;
    }
    target = (SaMenuRecord *)(g_SaMenuData + g_SaMenuCurRecord->links[dir].off);
    if (target == 0) {
        return;
    }
    if (g_SaMenuLists == 0) {
        return;
    }
    for (i = 0; i < g_SaMenuListCount; i++) {
        SaMenuRecord *record = (SaMenuRecord *)(g_SaMenuData + g_SaMenuLists[i].off);
        int count = g_SaMenuLists[i].cnt;
        int j;

        for (j = 0; j < count; j++, record++) {
            if (record == target) {
                int blocked = 0;

                if (g_SaMenuCurRecord->links[dir].fnIdx >= 0) {
                    int value = _to_g_HddMenuEnterFunc.fn[g_SaMenuCurRecord->links[dir].fnIdx](g_SaMenuCurRecord->links[dir].arg);

                    if (g_SaMenuCurRecord->links[dir].mode == 0) {
                        if (value == 0) {
                            blocked = 1;
                        }
                    } else {
                        if (value != 0) {
                            blocked = 1;
                        }
                    }
                }
                if (blocked == 0) {
                    g_SaMenuMoveAllowed = 1;
                    return;
                }
            }
        }
    }
}

void MenuCursorStep(SaMenuValue *result)
{
    s32 oldIdx = g_SaMenuCurList;
    u16 pad;
    int dir;
    SaMenuRecord *target;
    int i;
    int played;
    int value;

    result->w = 0;
    if (g_SaMenuRequest != 0) {
        if (g_SaMenuRequest == 1) {
            TOMenuHelpSetExtMode(g_KernelPostRequestKind, g_KernelPostRequestArg);
            TOMenuTermHelp();
        }
        g_SaMenuRequest = 2;
        g_SaMenuPad = 0;
        g_SaMenuPadTrg = 0;
        g_SaMenuPadRep = 0;
        return;
    }
    if (g_SaMenuLists == 0) {
        return;
    }
    if (g_SaMenuCurRecord == 0) {
        return;
    }
    pad = 0;
    switch (g_SaMenuCurRecord->padKind) {
    case 0:
        pad = g_SaMenuPad;
        break;
    case 1:
        pad = g_SaMenuPadTrg;
        break;
    case 2:
        pad = g_SaMenuPadRep;
        break;
    }
    if (pad != 0) {
        dir = -1;
        if (pad & OP_PAD_UP) dir = LINK_UP;
        if (pad & OP_PAD_DOWN) dir = LINK_DOWN;
        if (pad & OP_PAD_RIGHT) dir = LINK_RIGHT;
        if (pad & OP_PAD_LEFT) dir = LINK_LEFT;
        if (pad & OP_PAD_CIRCLE) dir = LINK_CIRCLE;
        if (pad & OP_PAD_CROSS) dir = LINK_CROSS;
        if (pad & OP_PAD_SQUARE) dir = LINK_SQUARE;
        if (pad & OP_PAD_TRIANGLE) dir = LINK_TRIANGLE;
        played = 0;
        if (dir >= 0) {
            target = (SaMenuRecord *)(g_SaMenuData + g_SaMenuCurRecord->links[dir].off);
            if (target != 0 && g_SaMenuLists != 0) {
                i = 0; /* do while, not for: with a for loop the registers of the inner loop differ */
                if (g_SaMenuListCount > 0) {
                    do {
                        SaMenuRecord *record = (SaMenuRecord *)(g_SaMenuData + g_SaMenuLists[i].off);
                        int count = g_SaMenuLists[i].cnt;
                        int j;

                        for (j = 0; j < count; j++, record++) {
                            if (record == target) {
                                int blocked = 0;

                                if (g_SaMenuCurRecord->links[dir].fnIdx >= 0) {
                                    value = _to_g_HddMenuEnterFunc.fn[g_SaMenuCurRecord->links[dir].fnIdx](g_SaMenuCurRecord->links[dir].arg);

                                    if (g_SaMenuCurRecord->links[dir].mode == 0) {
                                        if (value == 0) {
                                            blocked = 1;
                                        }
                                    } else {
                                        if (value != 0) {
                                            blocked = 1;
                                        }
                                    }
                                }
                                if (blocked == 0) {
                                    if (g_SaMenuCurRecord->listSound != 0 && played == 0 && i != oldIdx) {
                                        played = 1;
                                        SndSepPlaySimple(g_SaMenuCurRecord->listSound | 0x80000000);
                                    }
                                    if (g_SaMenuCurRecord->moveSound != 0 && played == 0 && i == oldIdx) {
                                        SndSepPlaySimple(g_SaMenuCurRecord->moveSound | 0x80000000);
                                    }
                                    g_SaMenuCurRecord = target;
                                    g_SaMenuCurList = i;
                                    if (i != oldIdx) {
                                        ResetRecords();
                                    }
                                    g_SaMenuCurRecordOffset = g_SaMenuCurList - g_SaMenuData;
                                    setRecordValues(record);
                                    g_SaMenuPad = 0;
                                    g_SaMenuPadTrg = 0;
                                    g_SaMenuPadRep = 0;
                                    result->w = 1;
                                    return;
                                } else {
                                    if (g_SaMenuCurRecord->blockedSound != 0) {
                                        played = 1;
                                        SndSepPlaySimple(g_SaMenuCurRecord->blockedSound | 0x80000000);
                                    }
                                }
                            }
                        }
                        i++;
                    } while (i < g_SaMenuListCount);
                }
            }
        }
    }
    if (g_SaMenuRequest == 0) {
        switch (g_SaMenuCurRecord->requestKey) {
        case 0:
            break;
        case 1:
            if (g_SaMenuPadTrg & OP_PAD_CROSS) {
                int blocked = 0;

                if (g_SaMenuCurRecord->requestFunc >= 0) {
                    value = g_SaMenuCondFuncs[g_SaMenuCurRecord->requestFunc](g_SaMenuCurRecord->requestFuncArg);

                    if (g_SaMenuCurRecord->requestMode == 0) {
                        if (value == 0) {
                            blocked = 1;
                        }
                    } else {
                        if (value != 0) {
                            blocked = 1;
                        }
                    }
                }
                if (blocked == 0) {
                    g_KernelPostRequestKind = g_SaMenuCurRecord->requestKind;
                    g_KernelPostRequestArg = 0;
                    if (g_SaMenuCurRecord->requestArgSlot != -1) {
                        g_KernelPostRequestArg = g_SaMenuValueSlots[g_SaMenuCurRecord->requestArgSlot].w;
                    }
                    if (g_SaMenuCurRecord->confirmSound != 0) {
                        SndSepPlaySimple(g_SaMenuCurRecord->confirmSound | 0x80000000);
                    }
                    g_SaMenuRequest = 1;
                    result->w = 2;
                } else {
                    if (g_SaMenuCurRecord->blockedSound != 0) {
                        SndSepPlaySimple(g_SaMenuCurRecord->blockedSound | 0x80000000);
                    }
                }
            }
            break;
        case 2:
            if (g_SaMenuPadTrg & OP_PAD_CIRCLE) {
                int blocked = 0;

                if (g_SaMenuCurRecord->requestFunc >= 0) {
                    value = g_SaMenuCondFuncs[g_SaMenuCurRecord->requestFunc](g_SaMenuCurRecord->requestFuncArg);

                    if (g_SaMenuCurRecord->requestMode == 0) {
                        if (value == 0) {
                            blocked = 1;
                        }
                    } else {
                        if (value != 0) {
                            blocked = 1;
                        }
                    }
                }
                if (blocked == 0) {
                    g_KernelPostRequestKind = g_SaMenuCurRecord->requestKind;
                    g_KernelPostRequestArg = 0;
                    if (g_SaMenuCurRecord->requestArgSlot != -1) {
                        g_KernelPostRequestArg = g_SaMenuValueSlots[g_SaMenuCurRecord->requestArgSlot].w;
                    }
                    if (g_SaMenuCurRecord->cancelSound != 0) {
                        SndSepPlaySimple(g_SaMenuCurRecord->cancelSound | 0x80000000);
                    }
                    g_SaMenuRequest = 1;
                    result->w = 2;
                } else {
                    if (g_SaMenuCurRecord->blockedSound != 0) {
                        SndSepPlaySimple(g_SaMenuCurRecord->blockedSound | 0x80000000);
                    }
                }
            }
            break;
        }
    }
}

/* One step of the list. It starts again by calling itself when the current record has changed. */
static inline int menu_list_update(void)
{
    int jumped;
    SaMenuValue retry;
    SaMenuRecord *record;
    int count;
    int i;
    int idx;

    g_SaMenuCurRecordFlag = 0;
    if (g_SaMenuLists != 0) {
        idx = g_SaMenuCurList;
        record = (SaMenuRecord *)(g_SaMenuData + g_SaMenuLists[idx].off);
        count = g_SaMenuLists[idx].cnt;

        for (i = 0; i < count; i++, record++) {
            switch (record->scrollMode) {
            case SCROLL_NONE:
            case SCROLL_ENDLESS:
                break;
            case SCROLL_SLIDE_IN:
                if (record->scrollFrames != 0) {
                    g_SaMenuPad = 0;
                    g_SaMenuPadTrg = 0;
                    g_SaMenuPadRep = 0;
                }
                break;
            }
        }
    }
    MenuCursorBlocked();
    if (g_SaMenuRequest == 0 && g_SaMenuLists != 0) {
        int changed;
        int curIdx;

        idx = g_SaMenuCurList;
        record = (SaMenuRecord *)(g_SaMenuData + g_SaMenuLists[idx].off);
        count = g_SaMenuLists[idx].cnt;
        curIdx = idx;
        changed = (record != g_SaMenuShownList);
        if (g_SaMenuCurRecord == 0) {
            g_SaMenuCurRecordOffset = (sptr)record;
        } else {
            g_SaMenuCurRecordOffset = idx - g_SaMenuData;
        }
        g_SaMenuShownList = record;

        for (i = 0; i < count; i++, record++) {
            int textIndex;
            int textArg;

            textIndex = 0;
            if (record->indexSlot >= 0) {
                textIndex = g_SaMenuValueSlots[record->indexSlot].w;
            }
            textArg = 0;
            if (record->textArgSlot >= 0) {
                textArg = g_SaMenuValueSlots[record->textArgSlot].w;
            }
            if (record == g_SaMenuCurRecord) {
                g_SaMenuCurRecordFlag = 1;
            } else {
                g_SaMenuCurRecordFlag = 0;
            }
            if (record->kind != RECORD_TEXT) {
                if (record->kind == RECORD_PICTURE) {
                    if (changed != 0) {
                        record->step = 0;
                        record->shownPicture = -1;
                    }
                }
            } else {
                MsgExpandCodes(g_MsgExpandBuf, (u8 *)g_SaMenuData + (&g_SaMenuTexts[record->index])[textIndex], textArg, &jumped, 0);
                if (jumped != 0) {
                    for (idx = 0; idx < g_SaMenuListCount; idx++) {

                        record = (SaMenuRecord *)(g_SaMenuData + g_SaMenuLists[idx].off);
                        count = g_SaMenuLists[idx].cnt;
                        for (i = 0; i < count; i++, record++) {
                            if (record == g_SaMenuCurRecord) {
                                g_SaMenuCurList = idx;
                                g_SaMenuCurRecordOffset = idx - g_SaMenuData;
                                if (record->pairCount != 0) {
                                    s32 *initPairs = g_SaMenuValuePairs[record->firstPair];
                                    int k;
                                    for (k = 0; k < record->pairCount; k++, initPairs += 2) {
                                        g_SaMenuValueSlots[initPairs[0]].w = initPairs[1];
                                    }
                                }
                                if (curIdx != g_SaMenuCurList) {
                                    ResetRecords();
                                }
                                g_SaMenuPad = 0;
                                g_SaMenuPadTrg = 0;
                                g_SaMenuPadRep = 0;
                                return menu_list_update();
                            }
                        }
                    }
                    return menu_list_update();
                }
            }
        }

        record = g_SaMenuShownList;
        for (i = 0; i < count; i++, record++) {
            if (record->valueFlags & 1) {
                u16 pad = 0;

                switch (record->valuePadKind) {
                case 0:
                    pad = g_SaMenuPad;
                    break;
                case 1:
                    pad = g_SaMenuPadTrg;
                    break;
                case 2:
                    pad = g_SaMenuPad;
                    break;
                }
                if (pad != 0) {
                    int step;
                    int val;
                    u16 idx;
                    int minVal;
                    int maxVal;

                    step = (!(record->valueFlags & 4)) ? -1 : 1;
                    val = g_SaMenuValueSlots[record->valueSlot].w;
                    idx = record->valueSlot;

                    switch (record->valueKeys) {
                    case 0:
                        if (pad & OP_PAD_UP) val += step;
                        if (pad & OP_PAD_DOWN) val -= step;
                        break;
                    case 1:
                        if (pad & OP_PAD_LEFT) val += step;
                        if (pad & OP_PAD_RIGHT) val -= step;
                        break;
                    case 2:
                        if (pad & OP_PAD_L1) val += step;
                        if (pad & OP_PAD_R1) val -= step;
                        break;
                    case 3:
                        if (pad & OP_PAD_L2) val += step;
                        if (pad & OP_PAD_R1) val -= step; /* R1 again in the original, not R2 */
                        break;
                    }
                    minVal = record->valueMin;
                    maxVal = record->valueMax;
                    if (!(record->valueFlags & 2)) {
                        if (val < minVal) val = minVal;
                        if (val > maxVal) val = maxVal;
                    } else {
                        if (val < minVal) val = maxVal;
                        if (val > maxVal) val = minVal;
                    }
                    g_SaMenuValueSlots[(s16)idx].w = val;
                }
            }
        }
    }
    MenuCursorStep(&retry);
    if (retry.w == 1) {
        return menu_list_update();
    }
    return 0;
}

void menu_list_step(void)
{
    if (g_SaMenuTaskGroup != 0) {
        g_SaMenuTaskGroup->enter.fn();
    }
#ifdef FFX_MSG_US
    if (TODebugGetPadPrintFlag()) {
        extern s32 g_HddInstallStage;
        extern s32 g_HddInstallResult;
        TODapsSetPos(100, 160);
        TODapsPrintf("hdd debug mode=%d (%d)\n", g_HddInstallStage, g_HddInstallResult);
    }
#elif !defined(FFX_MSG_EARLY)
    TODebugGetPadPrintFlag();
#endif
    g_SaMenuPad = TOMenuGetControlPad();
    g_SaMenuPadTrg = TOMenuGetControlPadTrg();
    g_SaMenuPadRep = (TOMenuGetControlPadRep() & 0xFF0F) | (g_SaMenuPadTrg & 0xF0); /* TRIANGLE, CIRCLE, CROSS and SQUARE do not repeat */

    menu_list_update();
}

typedef struct {
    u8 source; /* 0: function, 1: value slot */
    u8 isText;
    u16 func;
    u16 arg;   /* or the slot */
    u8 font;   /* g_SaMenuNumFlag, 0: digits in the text */
    u8 pad7;
} SaMenuValueCode;

extern s32 g_SaMenuNumFlag;
extern s32 g_SaMenuNumValue;

void MenuTextCode(u8 **dstp, u8 **srcp, int textArg)
{
    u32 maxDigit;
    u8 *dst = *dstp;
    sptr strAddr;
    u8 *src = *srcp;
    int val = 0;
    int i;
    SaMenuValueCode cmd;

    memcpy(&cmd, src, 8);
    maxDigit = 5;
    src += 8;
    switch (cmd.isText) {
    case 0:
        switch (cmd.source) {
        case 0:
            val = g_SaMenuCondFuncs[cmd.func](cmd.arg);
            break;
        case 1:
            val = g_SaMenuValueSlots[cmd.arg].w;
            break;
        }
        if (cmd.font == 0) {
            u16 digits[32];
            int started;

            for (i = 0; i < 6; i++) {
                digits[i] = val % 10;
                val /= 10;
            }
            started = 0;
            for (i = maxDigit; i > 0; i--) {
                if (digits[i] == 0) {
                    if (started != 0) {
                        digits[i] += 0x30;
                    } else {
                        digits[i] = 0x3A;
                    }
                } else {
                    started = 1;
                    digits[i] += 0x30;
                }
            }
            digits[i] += 0x30;
            for (i = maxDigit; i >= 0; i--) {
                *dst++ = digits[i];
            }
        } else {
            g_SaMenuNumFlag = cmd.font;
            g_SaMenuNumValue = val;
        }
        break;
    case 1: {
        u8 *text;
        strAddr = g_SaMenuCondFuncs[cmd.func](cmd.arg + textArg);
        text = (u8 *)strAddr;

        for (i = 0; text[i] != 0; i++) {
            *dst++ = text[i];
        }
        break;
    }
    }
    *dstp = dst;
    *srcp = src;
}

typedef struct {
    u8 leftSource; /* 0: function, 1: value slot */
    u8 compare;    /* 0: ==, 1: !=, 2: >=, 3: <=, 4: >, 5: <, 6: & */
    u8 rightSource; /* 2: rightValue */
    u8 pad3;
    u16 leftFunc;
    u16 leftArg;   /* or the slot */
    u16 rightFunc;
    u16 rightArg;
    s32 rightValue;
} SaMenuIfCode;

typedef struct {
    u8 target;  /* 0: function, 1: value slot */
    u8 pad1;
    u16 arg;    /* or the slot */
    u16 func;
    u16 pad6;
    s32 value;
} SaMenuSetCode;

typedef struct {
    u16 action;
    s8 source;  /* 0: function, 1: value slot, 3: value */
    u8 pad3;
    u16 func;
    u16 arg;    /* or the slot */
    s32 value;
} SaMenuCallCode;

extern s32 g_MenuListTextCodeFlag;
extern void (**g_MsgSetCodeHandlers)(int, int);
extern void (**g_MsgCallCodeHandlers)(int);
extern char g_MsgBufferOverMsg[];

/* Control codes of the texts, the second byte in the upper half. The parameters follow the code: SaMenuIfCode,
   SaMenuValueCode, SaMenuSetCode, SaMenuCallCode; JUMP has the offset of a record, FRAME 4 bytes that are skipped.
   IF ... THEN ... ELSE ... END can be nested. */
enum {
    TEXT_CODE_IF = 0xF00B, TEXT_CODE_THEN = 0xF10B, TEXT_CODE_END = 0xF20B, TEXT_CODE_ELSE = 0xF30B,
    TEXT_CODE_VALUE = 0xF40B, TEXT_CODE_SET = 0xF60B, TEXT_CODE_JUMP = 0xF70B, TEXT_CODE_CALL = 0xF80B,
    TEXT_CODE_HIGHLIGHT = 0xF90B, TEXT_CODE_FRAME = 0xFA0B
};

/* jumped: set to 1 when the text goes to another record; 0: the codes that act are skipped.
   framed: set to 1 when the text wants a frame (TEXT_CODE_FRAME). */
u8 *MsgExpandCodes(u8 *dst, u8 *src, int textArg, int *jumped, int *framed)
{
    SaMenuIfCode cond;
    SaMenuSetCode setCmd;
    SaMenuCallCode callCmd;
    s8 stack[32];
    int depth = 0;
    int i;
    u8 c;

    if (framed != 0) {
        *framed = 0;
    }
    for (i = 0; i < 32; i++) {
        stack[i] = 0;
    }
    for (;;) {
        if ((sptr)dst - (sptr)g_MsgExpandBuf >= 0x4000) {
            yiAssert(0, g_AssertErrPrefix, g_MsgBufferOverMsg);
        }
        c = *src++;
        if (c == MESSAGE_END) {
            break;
        }
        if (c < 0x30 && c != MESSAGE_NEWLINE) {
            u8 second = *src++;
            u32 code = (second << 8) + c;

            if (code == TEXT_CODE_HIGHLIGHT) {
                g_MenuListTextCodeFlag = 1;
            } else if (c == MESSAGE_MACRO_CHARACTER && (u32)(second - 0x30) < 8) {
                *dst++ = c;
                *dst++ = second;
            } else if (c == MESSAGE_BUTTON && ((u32)(second - 0x30) < 0x1A || second == 0x60)) {
                *dst++ = c;
                *dst++ = second;
            } else if (code == TEXT_CODE_IF) {
                s32 lhs = 0;
                s32 rhs;
                int res;

                memcpy(&cond, src, 16);
                src += 16;
                switch (cond.leftSource) {
                case 0:
                    lhs = g_SaMenuCondFuncs[cond.leftFunc](cond.leftArg);
                    break;
                case 1:
                    lhs = g_SaMenuValueSlots[cond.leftArg].w;
                    break;
                }
                switch (cond.rightSource) {
                case 0:
                    rhs = g_SaMenuCondFuncs[cond.rightFunc](cond.rightArg);
                    break;
                case 1:
                    rhs = g_SaMenuValueSlots[cond.rightArg].w;
                    break;
                case 2:
                default:
                    rhs = cond.rightValue;
                    break;
                }
                switch (cond.compare) {
                default:
                case 0:
                    res = (rhs == lhs);
                    break;
                case 1:
                    res = (rhs != lhs);
                    break;
                case 2:
                    res = (lhs >= rhs);
                    break;
                case 3:
                    res = (lhs <= rhs);
                    break;
                case 4:
                    res = (lhs > rhs);
                    break;
                case 5:
                    res = (lhs < rhs);
                    break;
                case 6:
                    res = ((rhs & lhs) != 0) ? 1 : 0;
                    break;
                }
                stack[depth++] = res;
            } else if (code == TEXT_CODE_THEN) {
                if (stack[depth - 1] == 0) {
                    int nest = 0;

                    for (;;) {
                        c = *src++;
                        if (c == MESSAGE_END) {
                            goto done; /* DEBT(GOTO): preserve ee-gcc CFG */
                        }
                        if (c < 0x30 && c != MESSAGE_NEWLINE) {
                            second = *src++;
                            code = (second << 8) + c;
                            if (nest <= 0) {
                                if (code == TEXT_CODE_ELSE) {
                                    break;
                                }
                                if (code == TEXT_CODE_END) {
                                    stack[depth - 1] = 0;
                                    depth--;
                                    break;
                                }
                            }
                            if (code == TEXT_CODE_VALUE) {
                                src += 8;
                            } else if (code == TEXT_CODE_SET) {
                                src += 12;
                            } else if (code == TEXT_CODE_IF) {
                                nest++;
                                src += 16;
                            } else if (code == TEXT_CODE_JUMP) {
                                src += 4;
                            } else if (code == TEXT_CODE_CALL) {
                                src += 12;
                            } else if (code == TEXT_CODE_FRAME) {
                                src += 4;
                            } else if (code == TEXT_CODE_END) {
                                nest--;
                            }
                        }
                    }
                }
            } else if (code == TEXT_CODE_END) {
                stack[depth - 1] = 0;
                depth--;
            } else if (code == TEXT_CODE_ELSE) {
                if (stack[depth - 1] != 0) {
                    int nest = 0;

                    for (;;) {
                        c = *src++;
                        if (c == MESSAGE_END) {
                            goto done; /* DEBT(GOTO): preserve ee-gcc CFG */
                        }
                        if (c < 0x30 && c != MESSAGE_NEWLINE) {
                            second = *src++;
                            code = (second << 8) + c;
                            if (code == TEXT_CODE_IF) {
                                nest++;
                                src += 16;
                            } else {
                                if (nest <= 0 && code == TEXT_CODE_END) {
                                    stack[depth - 1] = 0;
                                    depth--;
                                    break;
                                }
                                if (code == TEXT_CODE_END) {
                                    nest--;
                                }
                                if (code == TEXT_CODE_VALUE) {
                                    src += 8;
                                } else if (code == TEXT_CODE_SET) {
                                    src += 12;
                                } else if (code == TEXT_CODE_JUMP) {
                                    src += 4;
                                } else if (code == TEXT_CODE_CALL) {
                                    src += 12;
                                } else if (code == TEXT_CODE_FRAME) {
                                    src += 4;
                                }
                            }
                        }
                    }
                }
            } else if (code == TEXT_CODE_VALUE) {
                MenuTextCode(&dst, &src, textArg);
            } else if (code == TEXT_CODE_SET) {
                if (jumped != 0) {
                    memcpy(&setCmd, src, 12);
                    switch (setCmd.target) {
                    case 0:
                        g_MsgSetCodeHandlers[setCmd.func](setCmd.arg, setCmd.value);
                        break;
                    case 1:
                        g_SaMenuValueSlots[setCmd.arg].w = setCmd.value;
                        break;
                    }
                }
                src += 12;
            } else if (code == TEXT_CODE_JUMP) {
                if (jumped != 0) {
                    int off;

                    memcpy(&off, src, 4);
                    *(sptr *)&g_SaMenuCurRecord = g_SaMenuData + off;
                    *jumped = 1;
                    return 0;
                }
                src += 4;
            } else if (code == TEXT_CODE_CALL) {
                if (jumped != 0) {
                    memcpy(&callCmd, src, 12);
                    switch (callCmd.source) {
                    case 0: {
                        int value = _to_g_HddMenuEnterFunc.fn[callCmd.func](callCmd.arg);
                        _to_g_HddMenuEnterFunc.actionFuncs[callCmd.action](value);
                        break;
                    }
                    case 1: {
                        int value = g_SaMenuValueSlots[callCmd.arg].w;
                        g_MsgCallCodeHandlers[callCmd.action](value);
                        break;
                    }
                    case 3: {
                        int value = callCmd.value;
                        g_MsgCallCodeHandlers[callCmd.action](value);
                        break;
                    }
                    case 2:
                    case 4:
                        g_MsgCallCodeHandlers[callCmd.action](0);
                        break;
                    }
                }
                src += 12;
            } else if (code == TEXT_CODE_FRAME) {
                if (framed != 0) {
                    *framed = 1;
                }
                src += 4;
            } else {
                *dst++ = c;
                *dst++ = second;
            }
        } else {
            *dst++ = c;
        }
    }
done:
    *dst++ = c;
    if (jumped != 0) {
        *jumped = 0;
    }
    return dst;
}


/* A picture of the help menu with 256 colours. */
typedef struct {
    /* 0x000 */ s32 w;
    /* 0x004 */ s32 h;
    /* 0x008 */ s32 w08[2];
    /* 0x010 */ u32 clut[0x100];
    /* 0x410 */ u8 pixels[1]; /* w * h */
} HddPicture;

void HddKabe_LoadImage(HddPicture *pic, s32 *outW, s32 *outH)
{
    u8 image[0x60];
    int vram = g_HddMenuTexVramBase;

    *outW = pic->w;
    *outH = pic->h;
    sceGsSetDefLoadImage(image, vram, 1, SCE_GS_PSMCT32, 0, 0, 0x10, 0x10);
    vram += 4;
    FlushCache(0);
    sceGsExecLoadImage(image, pic->clut);
    sceGsSyncPath(0, 0);
    sceGsSetDefLoadImage(image, vram, pic->w / 64, SCE_GS_PSMT8, 0, 0, pic->w, pic->h);
    FlushCache(0);
    sceGsExecLoadImage(image, pic->pixels);
    sceGsSyncPath(0, 0);
}

extern sptr (**g_SaMenuCondFuncs)(int);

int MenuRecordCondition(SaMenuRecord *record)
{
    int value;

    if (record->hideFunc < 0) {
        return 0;
    }
    value = g_SaMenuCondFuncs[record->hideFunc](record->hideArg);
    switch (record->hideMode) {
    case 0:
        if (value == 0) {
            return 1;
        }
        break;
    case 1:
        if (value != 0) {
            return 1;
        }
        break;
    }
    return 0;
}

extern u8 *g_HddProgressPicData, *g_HddWallPicData;
extern void *g_HddResourceData;
extern s32 g_KernelPostRequestArg, g_KernelPostRequestKind;
extern void hdd_DrawProgress(void);
extern void hdd_kabe_disp(void);
extern void menu_list_drawShape(u8 *, SaMenuRecord *, int, int);
extern void GsPkt_TexturedSprite(u8 *, s32, s32, int, int, int, int);
union ToGifQword;
void HddKabe_FramePacket(union ToGifQword *p, int x, int y, int w, int h);
extern u8 *TOAdpValueFontLClutRight(u8 *, int, int, int, int);
extern u8 *TOAddPktMesValue(u8 *, int, int, int, int);
extern u8 *TOAddPktBaseMesFontLClutRGBA(u8 *, int, u8 *, int, int, int, int, int, int, int);
extern u8 *TOAdpValueFontMClutRight(u8 *, int, int, int, int);
extern u8 *TOAdpValueFont3d80(u8 *, int, int, int, int);

typedef union {
    u_long128 q;
    u32 w[4];
} ToDmaQword;

/* Closes the packet between pkt and end with a DMAend tag, writes the DMAcnt tag in front of it and sends it. */
#define SEND_MENU_PACKET(ch, pkt, end, qwc) { \
    ((ToDmaQword *)(end))->q = 0; \
    ((ToDmaQword *)(end))->w[0] = DMA_TAG_END(0); \
    (qwc) = (u32)((end) - (pkt)) >> 4; \
    ((ToDmaQword *)(pkt))->q = 0; \
    ((ToDmaQword *)(pkt))->w[0] = ((qwc) - 1) | 0x10000000; \
    FlushCache(0); \
    sceDmaSend(ch, pkt); \
    sceGsSyncPath(0, 0); \
}

void menu_list_draw(void)
{
    int framed;
    int textW, textH;
    s32 w, h;
    int count;
    u32 qwc;
    int i;
    u8 *pkt;
    DmaChannel *ch;
    SaMenuRecord *record;

    pkt = Sg_PacketGetPtr();
    if (g_HddWallPicData != 0) {
        hdd_kabe_disp();
    }
    if (g_SaMenuLists != 0) {
        record = (SaMenuRecord *)(g_SaMenuData + g_SaMenuLists[g_SaMenuCurList].off);
        count = g_SaMenuLists[g_SaMenuCurList].cnt;
        sceGsSyncPath(0, 0);
        ch = sceDmaGetChan(2);
        for (i = 0; i < count; i++, record++) {
            int textIndex;
            int textArg;
            int slideX;
            int slideY;
            int x, y;
            u8 *end;

            textIndex = 0;
            if (record->indexSlot >= 0) {
                textIndex = g_SaMenuValueSlots[record->indexSlot].w;
            }
            textArg = 0;
            if (record->textArgSlot >= 0) {
                textArg = g_SaMenuValueSlots[record->textArgSlot].w;
            }
            slideY = 0;
            slideX = 0;
            if (record->xSlot >= 0) {
                slideX = g_SaMenuValueSlots[record->xSlot].w;
            }
            if (record->ySlot >= 0) {
                slideY = g_SaMenuValueSlots[record->ySlot].w;
            }
            if (record == g_SaMenuCurRecord) {
                g_SaMenuCurRecordFlag = 1;
            } else {
                g_SaMenuCurRecordFlag = 0;
            }
            if (record->kind == RECORD_SHAPE_AT_CURSOR) {
                if (g_SaMenuCurRecord != 0) {
                    SaMenuRecord *cur = g_SaMenuCurRecord;
                    x = record->offsetX + slideX + cur->drawX;
                    y = record->offsetY + slideY + cur->drawY;
                } else {
                    y = 0;
                    x = 0;
                }
            } else {
                int fx = record->x + (int)record->scrollX.f;
                int ox = slideX + record->offsetX;
                int fy = record->y + (int)record->scrollY.f;
                int oy = slideY + record->offsetY;
                x = fx + ox;
                y = fy + oy;
            }
            w = record->w;
            h = record->h;
            switch (record->scrollMode) {
            case SCROLL_NONE:
                record->scrollX.f = record->scrollY.f = 0.0f;
                break;
            case SCROLL_ENDLESS:
                record->scrollX.f += record->speedX;
                record->scrollY.f += record->speedY;
                if (x < -w) {
                    x += MENU_SCREEN_W + w;
                    record->scrollX.f += (float)w + (float)MENU_SCREEN_W;
                }
                if (x > MENU_SCREEN_W) {
                    x -= MENU_SCREEN_W + w;
                    record->scrollX.f -= (float)w + (float)MENU_SCREEN_W;
                }
                if (y < -h) {
                    y += MENU_SCREEN_H + h;
                    record->scrollY.f += (float)h + (float)MENU_SCREEN_H;
                }
                if (y > MENU_SCREEN_H) {
                    y -= MENU_SCREEN_H + h;
                    record->scrollY.f -= (float)h + (float)MENU_SCREEN_H;
                }
                break;
            case SCROLL_SLIDE_IN:
                if (record->scrollFrames != 0) {
                    x = (int)((float)x + record->speedX * (float)record->scrollFrames);
                    y = (int)((float)y + record->speedY * (float)record->scrollFrames);
                    if (record->scrollDelay != 0) {
                        record->scrollDelay--;
                    } else {
                        record->scrollFrames--;
                    }
                }
                break;
            }
            record->drawX = x;
            record->drawY = y;
            switch (record->kind) {
            case RECORD_TEXT:
                if (MenuRecordCondition(record) == 0) {
                    u8 *src = (u8 *)g_SaMenuData + (&g_SaMenuTexts[record->index])[textIndex];
                    g_MenuListTextCodeFlag = 0;
                    g_SaMenuNumFlag = 0;
                    MsgExpandCodes(g_MsgExpandBuf, src, textArg, 0, &framed);
                    if (*g_MsgExpandBuf != 0) {
                        if (framed != 0) {
                            TOGetEasyMesWHFontL(g_MsgExpandBuf, &textW, &textH);
                            HddKabe_FramePacket(pkt, x, y, textW, textH);
                            FlushCache(0);
                            sceDmaSend(ch, pkt);
                            sceGsSyncPath(0, 0);
                        }
                        end = TOAddPktBaseMesFontLClutRGBA(pkt + 0x10, 7, g_MsgExpandBuf, x, y, 0, 0x80, 0x80, 0x80, 0x80);
                        SEND_MENU_PACKET(ch, pkt, end, qwc);
                    }
                    {
                        int clut = g_MenuListTextCodeFlag ? 0x25 : 0;
                        switch (g_SaMenuNumFlag) {
                        case 0:
                            break;
                        case 1:
                            end = TOAdpValueFontMClutRight(pkt + 0x10, g_SaMenuNumValue, x + 0x3C, y, clut);
                            SEND_MENU_PACKET(ch, pkt, end, qwc);
                            break;
                        case 2:
                            end = TOAdpValueFont3d80(pkt + 0x10, g_SaMenuNumValue, x + 0x3C, y, clut);
                            SEND_MENU_PACKET(ch, pkt, end, qwc);
                            break;
                        }
                    }
                }
                break;
            case RECORD_SHAPE_AT_CURSOR:
                if (g_SaMenuCurRecord != 0 && MenuRecordCondition(record) == 0) {
                    menu_list_drawShape(pkt, record, x, y);
                    FlushCache(0);
                    sceDmaSend(ch, pkt);
                    sceGsSyncPath(0, 0);
                }
                break;
            case RECORD_SHAPE:
                if (MenuRecordCondition(record) == 0) {
                    menu_list_drawShape(pkt, record, x, y);
                    FlushCache(0);
                    sceDmaSend(ch, pkt);
                    sceGsSyncPath(0, 0);
                }
                break;
            case RECORD_NUMBER:
                if (MenuRecordCondition(record) == 0) {
                    int val = g_SaMenuCondFuncs[record->index](textIndex);
                    switch (record->step) {
                    case 0:
                        end = TOAdpValueFontLClutRight(pkt + 0x10, val, x, y, 0);
                        SEND_MENU_PACKET(ch, pkt, end, qwc);
                        break;
                    case 1:
                        end = TOAddPktMesValue(pkt + 0x10, val, x, y, 0);
                        SEND_MENU_PACKET(ch, pkt, end, qwc);
                        break;
                    }
                }
                break;
            case RECORD_CONFIRM_KEY:
                if ((g_SaMenuPadTrg & OP_PAD_CROSS) != 0 && g_SaMenuRequest == 0) {
                    g_KernelPostRequestKind = record->requestKind;
                    if (record->requestArgSlot == -1) {
                        g_KernelPostRequestArg = 0;
                    } else {
                        g_KernelPostRequestArg = g_SaMenuValueSlots[record->requestArgSlot].w;
                    }
                    if (record->confirmSound != 0) {
                        SndSepPlaySimple(record->confirmSound | (-2147483647 - 1));
                    }
                    g_SaMenuRequest = 1;
                }
                break;
            case RECORD_PICTURE:
                if (record->shownPicture != textIndex) {
                    record->shownPicture = textIndex;
                    record->step = 0;
                }
                if (MenuRecordCondition(record) == 0) {
                    switch (record->step) {
                    case 0:
                        if (g_CdSys.sync(1) != 0) {
                            break;
                        }
                        g_CdSys.selectGroup(record->pictureGroup);
                        g_CdSys.readFile(record->index + textIndex, g_HelpPictureBuf, 0, 0);
                        record->step = 1;
                    case 1:
                        if (g_CdSys.sync(1) != 0) {
                            break;
                        }
                        HddKabe_LoadImage((HddPicture *)g_HelpPictureBuf, &w, &h);
                        record->w = w;
                        record->h = h;
                        record->step = 2;
                    case 2:
                        GsPkt_TexturedSprite(pkt, g_HddMenuTexVramBase + 4, g_HddMenuTexVramBase, x, y, record->w, record->h);
                        FlushCache(0);
                        sceDmaSend(ch, pkt);
                        sceGsSyncPath(0, 0);
                        break;
                    }
                }
                break;
            case 5:
                break;
            }
        }
    }
    if (g_HddProgressPicData != 0) {
        hdd_DrawProgress();
    }
}

void SaMenu_End(void)
{
    extern s32 g_HddSystemCnfSize;
    extern u8 *dvd_hdd_copy_system_cnf_buff;

    g_SaMenuData = 0;
    g_SaMenuValueSlots = 0;
    g_SaMenuTexBuf = 0;
    g_SaMenuLists = 0;
    g_SaMenuListCount = 0;
    g_SaMenuShapeRects = 0;
    g_SaMenuTexts = 0;
    g_MsgExpandBuf = 0;
    g_KernelMonsterRecords = 0;
    g_HelpPictureBuf = 0;
    g_SaMenuFtcBuf = 0;
    g_HddProgressPicData = 0;
    g_HddResourceData = 0;
    g_HddWallPicData = 0;
    dvd_hdd_copy_system_cnf_buff = 0;
    g_HddSystemCnfSize = 0;
    if (g_SaMenuTaskGroup != 0) {
        g_SaMenuTaskGroup->leave.fn();
        g_SaMenuTaskGroup = 0;
    }
    g_SaMenuTask = 0;
}

typedef union {
    struct {
        u16 w;
        u16 h;
        u8 bpp;
        u8 pad5[3];
        s32 clutOff;
        s32 imgOff;
    } s;
    s32 raw[4];
} SaMenuTexEntry;

/* Head of the texture file; the offsets of its entries count from the head. */
typedef struct SaMenuTexFile {
    /* 0x00 */ s32 w00;
    /* 0x04 */ s32 count;
    /* 0x08 */ s32 w08[2];
    /* 0x10 */ SaMenuTexEntry entries[1]; /* of count */
} SaMenuTexFile;

typedef union {
    struct {
        s32 psm;
        s16 w;
        s16 h;
        s32 cbp;
        s32 tbp;
    } s;
    s32 raw[4];
} SaMenuTexture;

extern s32 g_SaMenuVramBase;
extern SaMenuTexture g_SaMenuTextures[];

int SaMenu_loadSbinTextures(sptr fileAddr)
{
    u8 image[0x60];
    SaMenuTexFile *file = (SaMenuTexFile *)fileAddr;
    SaMenuTexEntry *entries = file->entries;
    SaMenuTexEntry *entry;
    int vram = g_SaMenuVramBase;
    int i;

    sceGsSyncPath(0, 0);
    entry = entries;
    for (i = 0; i < file->count; i++, entry++) {
        g_SaMenuTextures[i].s.w = entry->s.w;
        g_SaMenuTextures[i].s.h = entry->s.h;
        g_SaMenuTextures[i].s.cbp = vram;
        sceGsSetDefLoadImage(image, vram, 1, SCE_GS_PSMCT32, 0, 0, 0x10, 0x10);
        vram += 4;
        FlushCache(0);
        sceGsExecLoadImage(image, (u8 *)file + entry->s.clutOff);
        sceGsSyncPath(0, 0);
    }
    entry = entries;
    for (i = 0; i < file->count; i++, entry++) {
        int psm;
        int w;
        u16 h;
        switch (entry->s.bpp) {
        case 4:
            psm = SCE_GS_PSMT4;
            break;
        case 8:
            psm = SCE_GS_PSMT8;
            break;
        case 16:
            psm = SCE_GS_PSMCT16;
            break;
        case 24:
            psm = SCE_GS_PSMCT24;
            break;
        case 32:
        default:
            psm = SCE_GS_PSMCT32;
            break;
        }
        g_SaMenuTextures[i].s.psm = psm;
        g_SaMenuTextures[i].s.tbp = vram;
        w = entry->s.w;
        h = entry->s.h;
        sceGsSetDefLoadImage(image, vram, w / 64, psm, 0, 0, w, entry->s.h);
        FlushCache(0);
        sceGsExecLoadImage(image, (u8 *)file + entry->s.imgOff);
        sceGsSyncPath(0, 0);
        vram += (s32)(w * h * entry->s.bpp) / 2048;
    }
    return vram;
}

/* Head of the file at g_SaMenuData; the offsets count from the head. */
typedef struct SaMenuHead {
    /* 0x00 */ s32 w00;
    /* 0x04 */ s32 listCount;
    /* 0x08 */ s32 listsOffset;      /* SaMenuList */
    /* 0x0C */ s32 shapeRectsOffset; /* struct ToSprRect */
    /* 0x10 */ s32 textsOffset;      /* s32, offsets of the texts */
    /* 0x14 */ s32 valuePairsOffset; /* s32 [2] */
} SaMenuHead;

void SetFileTables(void)
{
    SaMenuHead *head = (SaMenuHead *)g_SaMenuData;

    if (head != 0) {
        g_SaMenuLists = (SaMenuList *)((u8 *)head + head->listsOffset);
        g_SaMenuListCount = head->listCount;
        g_SaMenuShapeRects = (struct ToSprRect *)((u8 *)head + head->shapeRectsOffset);
        g_SaMenuTexts = (s32 *)((u8 *)head + head->textsOffset);
        g_SaMenuValuePairs = (s32 (*)[2])((u8 *)head + head->valuePairsOffset);
    }
}

void ResetRecords(void)
{
    int i;
    int count = g_SaMenuLists[g_SaMenuCurList].cnt;
    SaMenuRecord *record = (SaMenuRecord *)((u8 *)g_SaMenuData + g_SaMenuLists[g_SaMenuCurList].off);

    for (i = 0; i < count; i++, record++) {
        record->scrollDelay = record->startDelay;
        record->scrollFrames = record->startFrames;
        record->scrollX.w = 0;
        record->scrollY.w = 0;
    }
}

static inline void selectRecord(SaMenuRecord *record, int i)
{
    g_SaMenuCurRecord = record;
    g_SaMenuCurList = i;
    g_SaMenuCurRecordOffset = i - g_SaMenuData;
    setRecordValues(record);
}

void FindRecordFlagged(void)
{
    int i;

    g_SaMenuCurRecordOffset = 0;
    g_SaMenuShownList = 0;
    g_SaMenuCurRecord = 0;
    g_SaMenuCurList = 0;
    if (g_SaMenuLists == 0) {
        return;
    }
    for (i = 0; i < g_SaMenuListCount; i++) {
        SaMenuRecord *record = (SaMenuRecord *)(g_SaMenuData + g_SaMenuLists[i].off);
        int count = g_SaMenuLists[i].cnt;
        int j;

        ResetRecords();
        for (j = 0; j < count; j++, record++) {
            if (record->flags & 1) {
                selectRecord(record, i);
                return;
            }
        }
    }
}

void FindRecordAt(void)
{
    SaMenuRecord *target = (SaMenuRecord *)(g_SaMenuData + g_SaMenuCurRecordOffset);
    int i;

    g_SaMenuCurRecordOffset = 0;
    g_SaMenuShownList = 0;
    g_SaMenuCurRecord = 0;
    g_SaMenuCurList = 0;
    if (g_SaMenuLists == 0) {
        return;
    }
    for (i = 0; i < g_SaMenuListCount; i++) {
        SaMenuRecord *record = (SaMenuRecord *)(g_SaMenuData + g_SaMenuLists[i].off);
        int count = g_SaMenuLists[i].cnt;
        int j;

        ResetRecords();
        for (j = 0; j < count; j++, record++) {
            if (record == target) {
                selectRecord(record, i);
                return;
            }
        }
    }
}

extern char g_HelpMemGetAssertMsg[];

sptr HelpMem_Get(int keep, int size)
{
    int max = TOMenuGetHelpWorkSize();
    sptr ret;

    if (keep == 0) {
        g_HelpMemUsed = 0;
    }
    size = ((size + 0x3F) / 64) * 64;
    ret = TOMenuGetHelpWorkAdrs() + g_HelpMemUsed;
    g_HelpMemUsed += size;
    if (g_HelpMemUsed >= max) {
        yiAssert(0, g_AssertErrPrefix, g_HelpMemGetAssertMsg, g_HelpMemUsed, max);
    }
    return ret;
}

void HelpMem_Free(int size) {
    g_HelpMemUsed -= ((size + 0x3F) / 64) * 64;
    if (g_HelpMemUsed < 0) {
        yiAssert(0, g_AssertErrPrefix, g_HelpMemFreeAssertMsg);
    }
}

void menu_task_set(void (*task)(void)) {
    g_SaMenuTask = task;
}

int SaMenu_HasTask(void) {
    return g_SaMenuTask != 0;
}

void SaMenu_TaskLoop(void)
{
    for (;;) {
        if (g_SaMenuTask != 0) {
            g_SaMenuTask();
            g_SaMenuTask = 0;
        }
        task_wait(1);
    }
}

extern sptr (*g_SaMenuCondFuncTable[])(int);
extern void (*g_SaMenuSetFuncTable[])(int, int);
extern void (*g_SaMenuActionFuncTable[])(int);
extern s32 g_SaMenuTextureHandle;
extern u8 *dvd_hdd_copy_system_cnf_buff;
extern s32 g_HddWallNextProgress;
extern s32 g_HddWallFrameIndex;
extern s32 g_HddProgressFrame;
void TOMenuClearControlPadBuff(void);
struct FtcHdr;
int sa_task_buff_size_get(int);
SaTaskGroup *sa_task_init2(int n, SaTaskGroup *grp, int owned);
void SetFileTables(void);
void hdd_ins_size_check(void);

void sa_menu_start(u32 mode)
{
    u32 flag;
    int size;

    flag = mode & 0x8000;
    mode &= 0xFF; /* without the flag, which files to load */
    TOMenuClearControlPadBuff();
    g_SaMenuPadTrg = 0;
    g_SaMenuPad = 0;
    g_SaMenuPadRep = 0;
    switch (mode) {
    default:
    case 0:
        _to_g_HddMenuEnterFunc.dataFile = 1;
        _to_g_HddMenuEnterFunc.textureFile = 2;
        _to_g_HddMenuEnterFunc.extraFile = 3;
        _to_g_HddMenuEnterFunc.fn = g_SaMenuCondFuncTable;
        _to_g_HddMenuEnterFunc.setFuncs = g_SaMenuSetFuncTable;
        _to_g_HddMenuEnterFunc.actionFuncs = g_SaMenuActionFuncTable;
        break;
    case 1:
        _to_g_HddMenuEnterFunc.dataFile = 4;
        _to_g_HddMenuEnterFunc.textureFile = 5;
        _to_g_HddMenuEnterFunc.extraFile = 6;
        _to_g_HddMenuEnterFunc.fn = g_SaMenuCondFuncTable;
        _to_g_HddMenuEnterFunc.setFuncs = g_SaMenuSetFuncTable;
        _to_g_HddMenuEnterFunc.actionFuncs = g_SaMenuActionFuncTable;
        break;
    case 2:
        _to_g_HddMenuEnterFunc.dataFile = 7;
        _to_g_HddMenuEnterFunc.textureFile = 8;
        _to_g_HddMenuEnterFunc.extraFile = 9;
        _to_g_HddMenuEnterFunc.fn = g_SaMenuCondFuncTable;
        _to_g_HddMenuEnterFunc.setFuncs = g_SaMenuSetFuncTable;
        _to_g_HddMenuEnterFunc.actionFuncs = g_SaMenuActionFuncTable;
        break;
    case 3:
        _to_g_HddMenuEnterFunc.dataFile = 10;
        _to_g_HddMenuEnterFunc.textureFile = 11;
        _to_g_HddMenuEnterFunc.extraFile = 12;
        _to_g_HddMenuEnterFunc.fn = g_SaMenuCondFuncTable;
        _to_g_HddMenuEnterFunc.setFuncs = g_SaMenuSetFuncTable;
        _to_g_HddMenuEnterFunc.actionFuncs = g_SaMenuActionFuncTable;
        break;
    case 4:
        _to_g_HddMenuEnterFunc.dataFile = 13;
        _to_g_HddMenuEnterFunc.textureFile = 14;
        _to_g_HddMenuEnterFunc.extraFile = 0;
        _to_g_HddMenuEnterFunc.fn = g_SaMenuCondFuncTable;
        _to_g_HddMenuEnterFunc.setFuncs = g_SaMenuSetFuncTable;
        _to_g_HddMenuEnterFunc.actionFuncs = g_SaMenuActionFuncTable;
        break;
    }
    g_KernelEmptyText[0] = 0;
    g_KernelEmptyText[1] = 0;
    g_KernelEmptyText[2] = 0;
    g_KernelEmptyText[3] = 0;
    g_SaMenuTask = 0;
    g_SaMenuMoveAllowed = 0;
    g_SaMenuRequest = 0;
    g_KernelPostRequestArg = 0;
#ifndef FFX_MSG_EARLY
    if (MsGetSaveConfigEnglish() == 0) {
        _to_g_HddMenuEnterFunc.fileGroup = 0x30;
    } else {
        _to_g_HddMenuEnterFunc.fileGroup = 3;
    }
    g_CdSys.selectGroup(_to_g_HddMenuEnterFunc.fileGroup);
#else
    /* The early build reads the CD callback before the preselected group. */
    ((volatile SysVt *)&g_CdSys)->selectGroup(((volatile SaMenuSetup *)&_to_g_HddMenuEnterFunc)->fileGroup);
#endif
    size = g_CdSys.fileSize(_to_g_HddMenuEnterFunc.textureFile);
    g_SaMenuTexBuf = HelpMem_Get(0, size);
    g_CdSys.readFile(_to_g_HddMenuEnterFunc.textureFile, (void *)g_SaMenuTexBuf, 0, 0);
    g_CdSys.sync(0);
    _to_g_HddMenuEnterFunc.textureHandle = g_SaMenuTextureHandle = SaMenu_loadSbinTextures(g_SaMenuTexBuf);
    HelpMem_Free(size);
    g_SaMenuTexBuf = 0;

    g_SaMenuFtcBuf = HelpMem_Get(1, g_CdSys.fileSize(0x12));
    g_CdSys.readFile(0x12, (void *)g_SaMenuFtcBuf, 0, 0);
    g_CdSys.sync(0);
    TOFTCTransfer((struct FtcHdr *)g_SaMenuFtcBuf);

    {
        SaTaskGroup *group = sa_task_init2(1, (SaTaskGroup *)HelpMem_Get(1, sa_task_buff_size_get(1)), 0);
        g_SaMenuTaskGroup = group;
        group->call.start(SaMenu_TaskLoop, 1, 0);
    }

    g_SaMenuValueSlots = (SaMenuValue *)HelpMem_Get(1, 0x400);
    memset(g_SaMenuValueSlots, 0, 0x400);
    g_MsgExpandBuf = (u8 *)HelpMem_Get(1, 0x4000);
    memset(g_MsgExpandBuf, 0, 0x4000);

    g_KernelMonsterRecords = (KernelMonsterRecord *)0;
    g_HddProgressPicData = 0;
    g_HddResourceData = 0;
    g_HddWallPicData = 0;
    g_HddResourceSize = 0;
    dvd_hdd_copy_system_cnf_buff = 0;
    g_HddSystemCnfSize = 0;
    if (mode == 4) {
        g_HddProgressFrame = -1;
        g_HddWallNextProgress = 0;
        g_HddWallFrameIndex = 0;
        size = ((int (*)(int))((sptr *)&g_CdSys)[5])(0xF);
        g_HddResourceSize = size;
        g_HddResourceData = (void *)HelpMem_Get(1, size);
        g_CdSys.readFile(0xF, g_HddResourceData, 0, 0);
        g_CdSys.sync(0);

        g_HddProgressPicData = (u8 *)HelpMem_Get(1, g_CdSys.fileSize(0x10));
        g_CdSys.readFile(0x10, g_HddProgressPicData, 0, 0);
        g_CdSys.sync(0);

        g_HddWallPicData = (u8 *)HelpMem_Get(1, g_CdSys.fileSize(0x11));
        g_CdSys.readFile(0x11, g_HddWallPicData, 0, 0);
        g_CdSys.sync(0);

        g_CdSys.selectGroup(1);
        size = g_CdSys.fileSize(0xD);
        dvd_hdd_copy_system_cnf_buff = (u8 *)HelpMem_Get(1, size + 4);
        g_HddSystemCnfSize = size;
        dvd_hdd_copy_system_cnf_buff[0] = 0;
        g_CdSys.readFile(0xD, dvd_hdd_copy_system_cnf_buff, 0, 0);
        g_CdSys.sync(0);
        dvd_hdd_copy_system_cnf_buff[g_HddSystemCnfSize] = 0;
        g_CdSys.selectGroup(_to_g_HddMenuEnterFunc.fileGroup);
    } else {
        g_KernelMonsterRecords = (KernelMonsterRecord *)HelpMem_Get(1, g_CdSys.fileSize(0));
        g_CdSys.readFile(0, g_KernelMonsterRecords, 0, 0);
        g_CdSys.sync(0);
    }
    {
        sptr data = HelpMem_Get(1, g_CdSys.fileSize(_to_g_HddMenuEnterFunc.dataFile));
        int file = _to_g_HddMenuEnterFunc.dataFile;
        g_SaMenuData = data;
        g_CdSys.readFile(file, (void *)data, 0, 0);
    }
    g_CdSys.sync(0);
    g_HelpPictureBuf = (u8 *)HelpMem_Get(1, 0x42000);
    SetFileTables();
    if (mode == 4) {
        disk_open_check_set(1);
        hdd_ins_size_check();
    }
    if (flag == 0) {
        FindRecordFlagged();
    } else {
        FindRecordAt();
    }
}

sptr SaMenuGetFtcBuf(void) {
    return g_SaMenuFtcBuf;
}

typedef union ToGifQword {
    u_long128 q;
    struct {
        u64 d0;
        u64 d1;
    } ad;
    struct {
        u32 w0;
        u32 w1;
        u32 w2;
        u32 w3;
    } w;
} ToGifQword;

#define SET_AD(p, d_val, r_val) \
    { \
        ToGifQword *_q = (p); \
        _q->ad.d0 = (d_val); \
        _q->ad.d1 = (r_val); \
    }

#define SET_W4(p, a, b, c, d) \
    { \
        ToGifQword *_q = (p); \
        _q->w.w0 = (a); \
        _q->w.w1 = (b); \
        _q->w.w2 = (c); \
        _q->w.w3 = (d); \
    }

/* Texture coordinates of a vertex; q is the word of a float */
#define SET_UVQ(p, u, v, q) \
    { \
        (p)->w.w0 = ((u) << 4) + 8; \
        (p)->w.w1 = ((v) << 4) + 8; \
        { \
            ToGifQword *_q = (p); \
            _q->w.w2 = (q); \
            _q->w.w3 = 0; \
        } \
    }

typedef struct ToSprRect {
    s16 u0;
    s16 u1;
    s16 v0;
    s16 v1;
    s16 tex;
    s16 pad0A;
} ToSprRect;

void menu_list_drawShape(u8 *pkt, SaMenuRecord *record, int x, int y)
{
    ToGifQword *p = (ToGifQword *)pkt;
    ToSprRect *rect;
    int slotOffset;
    int w;
    int h;
    int tw;
    int th;
    int psm;
    int tbp;
    int cbp;
    int drawW;
    int drawH;

    slotOffset = 0;
    if (record->indexSlot >= 0) {
        slotOffset = g_SaMenuValueSlots[record->indexSlot].w;
    }
    rect = g_SaMenuShapeRects + record->index + slotOffset;
    psm = g_SaMenuTextures[rect->tex].s.psm;
    w = g_SaMenuTextures[rect->tex].s.w;
    h = g_SaMenuTextures[rect->tex].s.h;

    tw = 1;
    if (w > 16) tw = 5;
    if (w > 32) tw = 6;
    if (w > 64) tw = 7;
    if (w > 128) tw = 8;
    if (w > 256) tw = 9;
    if (w > 512) tw = 10;
    th = 1;
    if (h > 16) th = 5;
    if (h > 32) th = 6;
    if (h > 64) th = 7;
    if (h > 128) th = 8;
    if (h > 256) th = 9;
    if (h > 512) th = 10;

    tbp = g_SaMenuTextures[rect->tex].s.tbp;
    cbp = g_SaMenuTextures[rect->tex].s.cbp;
    drawW = record->w;
    drawH = record->h;
    p[0].q = 0;
    p[0].w.w0 = DMA_TAG_CNT(14);
    SET_AD(&p[1], SCE_GIF_SET_TAG(6, 0, 0, 0, 0, 1), 0xE);
    SET_AD(&p[2], 0, GS_REG_TEXFLUSH);
    SET_AD(&p[3], SCE_GS_SET_TEX0(tbp, w / 64, psm, tw, th, 1, 0, cbp, 0, 0, 0, 1), GS_REG_TEX0_1);
    SET_AD(&p[4], SCE_GS_SET_ALPHA(0, 1, 0, 1, 0), GS_REG_ALPHA_1);
    SET_AD(&p[5], SCE_GS_SET_TEST(1, 6, 1, 0, 0, 0, 1, 2), GS_REG_TEST_1);
    SET_AD(&p[6], 0, GS_REG_PABE);
    SET_AD(&p[7], 0, GS_REG_TEX1_1);
    SET_AD(&p[8], SCE_GIF_SET_TAG(1, 1, 1, MENU_PRIM_SPRITE, 0, 6), 0x413413);
    x += MENU_ORIGIN_X;
    y += MENU_ORIGIN_Y;

    {
        u32 one = 0x3F800000;
        SET_UVQ(&p[9], rect->u0, rect->v0, one);
        SET_W4(&p[10], record->r, record->g, record->b, record->a);
        SET_W4(&p[11], x << 4, y << 4, 0xFFFFFF, 0);
        SET_UVQ(&p[12], rect->u1, rect->v1, one);
        SET_W4(&p[13], record->r, record->g, record->b, record->a);
        SET_W4(&p[14], (x + drawW) << 4, (y + drawH) << 4, 0xFFFFFF, 0);
    }

    p[0].w.w0 = DMA_TAG_CNT(14);
    p[15].q = 0;
    p[15].w.w0 = DMA_TAG_END(0);
}

void GsPkt_TexturedSprite(u8 *pkt, s32 tbp, s32 cbp, int x, int y, int w, int h)
{
    ToGifQword *p = (ToGifQword *)pkt;
    int tw;
    int th;

    tw = 1;
    if (w > 16) tw = 5;
    if (w > 32) tw = 6;
    if (w > 64) tw = 7;
    if (w > 128) tw = 8;
    if (w > 256) tw = 9;
    if (w > 512) tw = 10;

    th = 1;
    if (h > 16) th = 5;
    if (h > 32) th = 6;
    if (h > 64) th = 7;
    if (h > 128) th = 8;
    if (h > 256) th = 9;
    if (h > 512) th = 10;

    p[0].q = 0;
    SET_AD(&p[1], SCE_GIF_SET_TAG(6, 0, 0, 0, 0, 1), 0xE);
    SET_AD(&p[2], 0, GS_REG_TEXFLUSH);
    /* SCE_GS_SET_TEX0 has another order of the fields, and that gives another code */
    SET_AD(&p[3], ((u64)tbp | ((u64)tw << 26) | ((u64)SCE_GS_PSMT8 << 20) |
            ((u64)(w / 64) << 14) | ((u64)th << 30) | (1ULL << 34) |
            ((u64)cbp << 37) | (1ULL << 61)), GS_REG_TEX0_1);
    SET_AD(&p[4], SCE_GS_SET_ALPHA(0, 1, 0, 1, 0), GS_REG_ALPHA_1);
    SET_AD(&p[5], SCE_GS_SET_TEST(1, 6, 1, 0, 0, 0, 1, 2), GS_REG_TEST_1);
    SET_AD(&p[6], 0, GS_REG_PABE);
    SET_AD(&p[7], 0, GS_REG_TEX1_1);
    SET_AD(&p[8], SCE_GIF_SET_TAG(1, 1, 1, MENU_PRIM_SPRITE, 0, 6), 0x413413);
    p[0].w.w0 = DMA_TAG_CNT(14);

    x += MENU_ORIGIN_X;
    y += MENU_ORIGIN_Y;

    {
        u32 z = 0xFFFFFF;
        SET_UVQ(&p[9], 0, 0, 0x3F800000);
        SET_W4(&p[10], 0x80, 0x80, 0x80, 0x80);
        SET_W4(&p[11], x << 4, y << 4, z, 0);
        SET_UVQ(&p[12], w, h, 0x3F800000);
        SET_W4(&p[13], 0x80, 0x80, 0x80, 0x80);
        SET_W4(&p[14], (x + w) << 4, (y + h) << 4, z, 0);
    }

    p[0].w.w0 = DMA_TAG_CNT(14);
    p[15].q = 0;
    p[15].w.w0 = DMA_TAG_END(0);
}

void HddKabe_FramePacket(ToGifQword *p, int x, int y, int w, int h)
{
    p[0].q = 0;
    SET_AD(&p[1], SCE_GIF_SET_TAG(4, 0, 0, 0, 0, 1), 0xE);
    SET_AD(&p[2], SCE_GS_SET_ALPHA(0, 1, 0, 1, 0), GS_REG_ALPHA_1);
    SET_AD(&p[3], SCE_GS_SET_TEST(1, 6, 1, 0, 0, 0, 1, 2), GS_REG_TEST_1);
    SET_AD(&p[4], 0, GS_REG_PABE);
    SET_AD(&p[5], 0, GS_REG_TEX1_1);
    SET_AD(&p[6], SCE_GIF_SET_TAG(1, 1, 1, GS_PRIM_TRIANGLE_STRIP | GS_PRIM_BLEND, 0, 8), 0x41414141);

    x += MENU_ORIGIN_X;
    y += MENU_ORIGIN_Y;

    SET_W4(&p[7], 0x20, 0x20, 0x20, 0x40);
    SET_W4(&p[8], (x - 4) << 4, (y - 4) << 4, 0xFFFFFF, 0);
    SET_W4(&p[9], 0x20, 0x20, 0x20, 0x40);
    SET_W4(&p[10], (x + w + 4) << 4, (y - 4) << 4, 0xFFFFFF, 0);
    SET_W4(&p[11], 0x20, 0x20, 0x20, 0x40);
    SET_W4(&p[12], (x - 4) << 4, (y + h + 6) << 4, 0xFFFFFF, 0);
    SET_W4(&p[13], 0x20, 0x20, 0x20, 0x40);
    SET_W4(&p[14], (x + w + 4) << 4, (y + h + 6) << 4, 0xFFFFFF, 0);

    p[15].q = 0;
    p[15].w.w0 = DMA_TAG_END(0);
    p[0].w.w0 = DMA_TAG_CNT(14);
}

PartySlot *MsGetSavePlayerPtr_thunk(int id) {
    return MsGetSavePlayerPtr(id);
}

int Ms_BattlesSinceEvent(void) {
    int count = MsGetSaveBattleCount();

    return count - TkGetEncountCounterEventStart();
}

int MsGetSaveBattleCount_thunk(void) {
    return MsGetSaveBattleCount();
}

int KernelPlayerBattles(int id) {
    return MsGetSavePlayerPtr_thunk(id)->battles;
}

int KernelPlayerKnockouts(int id) {
    return MsGetSavePlayerPtr_thunk(id)->knockouts;
}

int KernelPlayerKills(int id) {
    return MsGetSavePlayerPtr_thunk(id)->kills;
}

/* Slot record accessors: MsGetSaveCommand(chr, id) flag tests (ids 0x30xx) and KernelMonsterRecord field getters (g_KernelMonsterRecords[i]). */

int MsGetSaveItemNum_thunk(int id) {
    return MsGetSaveItemNum(id);
}

int MsImportantGet_thunk(int id) {
    return MsImportantGet(id);
}

int MsGetGIL_thunk(void) {
    return MsGetGIL();
}

s8 KernelEventByte(int index) {
    return ((s8 *)MsGetSaveEventFlag())[index];
}

s32 KernelEventBit(s32 bit) {
    return (((s8 *)MsGetSaveEventFlag())[bit / 8] >> (bit & 7)) & 1;
}

int AtelGetScenarioFlag_thunk(void) {
    return AtelGetScenarioFlag();
}

int AtelGetSphereMonitor_thunk(void) {
    return AtelGetSphereMonitor();
}

int MsGetMonsterCapture_thunk(int i) {
    return MsGetMonsterCapture(i);
}

int Thunk_hdd_rmode_get(int i) {
    return hdd_rmode_get(i);
}

int PadButtonBit5(void) {
    if (g_SaMenuPadTrg & OP_PAD_CIRCLE) {
        return 1;
    }
    return 0;
}

s32 PadShoulderHeld(void) {
    if (g_SaMenuMoveAllowed != 0 && ((g_SaMenuPadTrg | g_SaMenuPadRep) & (OP_PAD_UP | OP_PAD_RIGHT | OP_PAD_DOWN | OP_PAD_LEFT))) {
        return 1;
    }
    return 0;
}

int KernelJoined(int id) {
    return MsGetSavePlyJoin(id) == 1;
}

int PadButtonBit6(void) {
    if (g_SaMenuPadTrg & OP_PAD_CROSS) {
        return 1;
    }
    return 0;
}

int SaMenuGetCurRecordFlag(void) {
    return g_SaMenuCurRecordFlag;
}

#ifndef FFX_PARTIAL_EE
/* The menu records index these three tables independently. Conditions
 * return an EE register containing either an integer or a text address.
 * Some callbacks ignore the argument supplied by the dispatcher. */
typedef sptr (*SaMenuCondition)(int);
typedef void (*SaMenuSetter)(int, int);
typedef void (*SaMenuAction)(int);

int hdd_InstallError(void);
int hdd_InstallPercent(void);
int hdd_InstallResult(void);
int hdd_InstalledMb2(int unused);
s32 KernelGilAfter(int i);
u8 *KernelMonsterName(int i);

SaMenuCondition g_SaMenuCondFuncTable[478] PAL_DATA("sa_cond") = {
    [0x00] = (SaMenuCondition)Ms_BattlesSinceEvent,
    [0x01] = (SaMenuCondition)MsGetSaveBattleCount_thunk,
    [0x02] = KernelPlayerBattles,
    [0x03] = KernelPlayerKnockouts,
    [0x04] = KernelPlayerKills,
    [0x05] = MsGetSaveItemNum_thunk,
    [0x06] = MsImportantGet_thunk,
    [0x07] = (SaMenuCondition)MsGetGIL_thunk,
    [0x08] = (SaMenuCondition)KernelEventByte,
    [0x09] = KernelEventBit,
    [0x0A] = (SaMenuCondition)AtelGetScenarioFlag_thunk,
    [0x0B] = (SaMenuCondition)AtelGetSphereMonitor_thunk,
    [0x0C] = MsGetMonsterCapture_thunk,
    [0x0D] = Thunk_hdd_rmode_get,

    /* The save-command checks start at slot 0x10. The current record
     * flag, pad state and HDD queries occupy some slots in this range. */
    [0x10] = KernelSaveCommand_3000, KernelSaveCommand_3001, KernelSaveCommand_3002, KernelSaveCommand_3003,
    KernelSaveCommand_3004, KernelSaveCommand_3005, KernelSaveCommand_3006, KernelSaveCommand_3007,
    KernelSaveCommand_3008, KernelSaveCommand_3009, KernelSaveCommand_300a, KernelSaveCommand_300b,
    KernelSaveCommand_300c, KernelSaveCommand_300d, KernelSaveCommand_300e, KernelSaveCommand_300f,
    [0x20] = KernelSaveCommand_3010, KernelSaveCommand_3011, KernelSaveCommand_3012, KernelSaveCommand_3013,
    KernelSaveCommand_3014, KernelSaveCommand_3015, KernelSaveCommand_3016, KernelSaveCommand_3017,
    KernelSaveCommand_3018, KernelSaveCommand_3019, KernelSaveCommand_301a, KernelSaveCommand_301b,
    KernelSaveCommand_301c, KernelSaveCommand_301d, KernelSaveCommand_301e, KernelSaveCommand_301f,
    [0x30] = KernelSaveCommand_3020, KernelSaveCommand_3021, KernelSaveCommand_3022, KernelSaveCommand_3023,
    KernelSaveCommand_3024, KernelSaveCommand_3025, KernelSaveCommand_3026, KernelSaveCommand_3027,
    KernelSaveCommand_3028, KernelSaveCommand_3029, (SaMenuCondition)SaMenuGetCurRecordFlag, KernelSaveCommand_302b,
    KernelSaveCommand_302c, KernelSaveCommand_302d, KernelSaveCommand_302e, KernelSaveCommand_302f,
    [0x40] = KernelSaveCommand_3030, KernelSaveCommand_3031, KernelSaveCommand_3032, KernelSaveCommand_3033,
    KernelSaveCommand_3034, KernelSaveCommand_3035, KernelSaveCommand_3036, KernelSaveCommand_3037,
    KernelSaveCommand_3038, KernelSaveCommand_3039, KernelSaveCommand_303a, KernelSaveCommand_303b,
    KernelSaveCommand_303c, KernelSaveCommand_303d, KernelSaveCommand_303e, KernelSaveCommand_303f,
    [0x50] = KernelSaveCommand_3040, KernelSaveCommand_3041, KernelSaveCommand_3042, KernelSaveCommand_3043,
    KernelSaveCommand_3044, KernelSaveCommand_3045, KernelSaveCommand_3046, KernelSaveCommand_3047,
    KernelSaveCommand_3048, KernelSaveCommand_3049, KernelSaveCommand_304a, KernelSaveCommand_304b,
    KernelSaveCommand_304c, KernelSaveCommand_304d, KernelSaveCommand_304e, KernelSaveCommand_304f,
    [0x60] = KernelSaveCommand_3050, KernelSaveCommand_3051, KernelSaveCommand_3052, KernelSaveCommand_3053,
    KernelSaveCommand_3054, KernelSaveCommand_3055, KernelSaveCommand_3056, (SaMenuCondition)PadButtonBit6,
    KernelSaveCommand_3058, KernelSaveCommand_3059, KernelSaveCommand_305a, KernelSaveCommand_305b,
    KernelSaveCommand_305c, KernelSaveCommand_305d, KernelSaveCommand_305e, KernelSaveCommand_305f,
    [0x70] = KernelSaveCommand_3060, KernelSaveCommand_3061, KernelSaveCommand_3062, KernelSaveCommand_3063,
    KernelSaveCommand_3064, KernelSaveCommand_3065, KernelSaveCommand_3066, KernelSaveCommand_3067,
    KernelSaveCommand_3068, KernelSaveCommand_3069, KernelSaveCommand_306a, KernelSaveCommand_306b,
    KernelSaveCommand_306c, KernelSaveCommand_306d, KernelSaveCommand_306e, KernelSaveCommand_306f,
    [0x80] = KernelSaveCommand_3070, KernelSaveCommand_3071, KernelSaveCommand_3072, KernelSaveCommand_3073,
    KernelSaveCommand_3074, KernelSaveCommand_3075, KernelSaveCommand_3076, KernelSaveCommand_3077,
    [0x88] = (SaMenuCondition)hdd_InstallError,
    [0x89] = (SaMenuCondition)hdd_InstallPercent,
    [0x8A] = (SaMenuCondition)Thunk_hdd_head_sectors,
    [0x8B] = (SaMenuCondition)hdd_InstallResult,
    [0x8C] = hdd_InstalledMb2,
    [0x8D] = (SaMenuCondition)get_hdd_inst_info_thunk,

    [0x9B] = KernelSaveCommand_308b,
    KernelSaveCommand_308c, KernelSaveCommand_308d, KernelSaveCommand_308e, KernelSaveCommand_308f,
    [0xA0] = KernelSaveCommand_3090, KernelSaveCommand_3091, KernelSaveCommand_3092, KernelSaveCommand_3093,
    KernelSaveCommand_3094, KernelSaveCommand_3095, KernelSaveCommand_3096, KernelSaveCommand_3097,
    KernelSaveCommand_3098, KernelSaveCommand_3099, KernelSaveCommand_309a, KernelSaveCommand_309b,
    KernelSaveCommand_309c, KernelSaveCommand_309d, KernelSaveCommand_309e, KernelSaveCommand_309f,
    [0xB0] = KernelSaveCommand_30a0, KernelSaveCommand_30a1, KernelSaveCommand_30a2, KernelSaveCommand_30a3,
    KernelSaveCommand_30a4, KernelSaveCommand_30a5, KernelSaveCommand_30a6, KernelSaveCommand_30a7,
    KernelSaveCommand_30a8, KernelSaveCommand_30a9, KernelSaveCommand_30aa, KernelSaveCommand_30ab,
    KernelSaveCommand_30ac, KernelSaveCommand_30ad, KernelSaveCommand_30ae, KernelSaveCommand_30af,
    [0xC0] = KernelSaveCommand_30b0, KernelSaveCommand_30b1, KernelSaveCommand_30b2, KernelSaveCommand_30b3,
    KernelSaveCommand_30b4, KernelSaveCommand_30b5, KernelSaveCommand_30b6, KernelSaveCommand_30b7,
    KernelSaveCommand_30b8, KernelSaveCommand_30b9, KernelSaveCommand_30ba, KernelSaveCommand_30bb,
    KernelSaveCommand_30bc, KernelSaveCommand_30bd, KernelSaveCommand_30be, KernelSaveCommand_30bf,
    [0xD0] = KernelSaveCommand_30c0, KernelSaveCommand_30c1, KernelSaveCommand_30c2, KernelSaveCommand_30c3,
    KernelSaveCommand_30c4, KernelSaveCommand_30c5, KernelSaveCommand_30c6, KernelSaveCommand_30c7,
    KernelSaveCommand_30c8, KernelSaveCommand_30c9, KernelSaveCommand_30ca, KernelSaveCommand_30cb,
    KernelSaveCommand_30cc, KernelSaveCommand_30cd, KernelSaveCommand_30ce, KernelSaveCommand_30cf,
    [0xE0] = KernelSaveCommand_30d0, KernelSaveCommand_30d1, KernelSaveCommand_30d2, KernelSaveCommand_30d3,
    KernelSaveCommand_30d4, KernelSaveCommand_30d5, KernelSaveCommand_30d6, KernelSaveCommand_30d7,
    KernelSaveCommand_30d8, KernelSaveCommand_30d9, KernelSaveCommand_30da, KernelSaveCommand_30db,
    KernelSaveCommand_30dc, KernelSaveCommand_30dd, KernelSaveCommand_30de, KernelSaveCommand_30df,
    [0xF0] = KernelSaveCommand_30e0, KernelSaveCommand_30e1, KernelSaveCommand_30e2, KernelSaveCommand_30e3,
    KernelSaveCommand_30e4, KernelSaveCommand_30e5, KernelSaveCommand_30e6, KernelSaveCommand_30e7,
    KernelSaveCommand_30e8, KernelSaveCommand_30e9, KernelSaveCommand_30ea,
    [0xFB] = KernelMonsterGilCost,
    [0xFC] = KernelGilAfter,

    [0x10F] = KernelSaveCommand_30ff,
    KernelSaveCommand_3100, KernelSaveCommand_3101, KernelSaveCommand_3102, KernelSaveCommand_3103,
    KernelSaveCommand_3104, KernelSaveCommand_3105, KernelSaveCommand_3106, KernelSaveCommand_3107,
    KernelSaveCommand_3108, KernelSaveCommand_3109, KernelSaveCommand_311f, KernelSaveCommand_3120,
    [0x11C] = (SaMenuCondition)PadButtonBit5,
    [0x11D] = (SaMenuCondition)PadShoulderHeld,
    [0x11E] = KernelJoined,
    [0x123] = KernelSaveCommand_3113,
    KernelSaveCommand_3114, KernelSaveCommand_3115, KernelSaveCommand_3116, KernelSaveCommand_3117,
    KernelSaveCommand_3118, KernelSaveCommand_3119, KernelSaveCommand_311a, KernelSaveCommand_311b,
    KernelSaveCommand_311c, KernelSaveCommand_311d, KernelSaveCommand_311e,

    /* KernelMonsterRecord fields, item names and equipment ability names. */
    [0x136] = (SaMenuCondition)KernelMonsterName,
    KernelMonsterMaxHp,
    (SaMenuCondition)KernelMonsterStrength, (SaMenuCondition)KernelMonsterMagic,
    (SaMenuCondition)KernelMonsterElementAbsorb, (SaMenuCondition)KernelMonsterElementNull,
    (SaMenuCondition)KernelMonsterElementResist, (SaMenuCondition)KernelMonsterElementWeak,
    (SaMenuCondition)KernelMonsterDeathResist, (SaMenuCondition)KernelMonsterZombieResist,
    (SaMenuCondition)KernelMonsterStoneResist, (SaMenuCondition)KernelMonsterPoisonResist,
    (SaMenuCondition)KernelMonsterPowerBreakResist, (SaMenuCondition)KernelMonsterMagicBreakResist,
    (SaMenuCondition)KernelMonsterArmorBreakResist, (SaMenuCondition)KernelMonsterMentalBreakResist,
    (SaMenuCondition)KernelMonsterConfuseResist, (SaMenuCondition)KernelMonsterBerserkResist,
    (SaMenuCondition)KernelMonsterProvokeResist, (SaMenuCondition)KernelMonsterThreatenResist,
    (SaMenuCondition)KernelMonsterSleepResist, (SaMenuCondition)KernelMonsterSilenceResist,
    (SaMenuCondition)KernelMonsterDarknessResist, (SaMenuCondition)KernelMonsterShellResist,
    (SaMenuCondition)KernelMonsterProtectResist, (SaMenuCondition)KernelMonsterReflectResist,
    (SaMenuCondition)KernelMonsterNulTideResist, (SaMenuCondition)KernelMonsterNulBlazeResist,
    (SaMenuCondition)KernelMonsterNulShockResist, (SaMenuCondition)KernelMonsterNulFrostResist,
    (SaMenuCondition)KernelMonsterRegenResist, (SaMenuCondition)KernelMonsterHasteResist,
    (SaMenuCondition)KernelMonsterSlowResist,
    (SaMenuCondition)KernelMonsterExtraStatusResist, (SaMenuCondition)KernelMonsterGil,
    (SaMenuCondition)KernelMonsterAp, (SaMenuCondition)KernelMonsterOverkillAp,
    (SaMenuCondition)KernelMonsterDropRate0, (SaMenuCondition)KernelMonsterDropRate1,
    (SaMenuCondition)KernelMonsterStealRate, (SaMenuCondition)KernelMonsterEquipmentRate,
    [0x15F] = (SaMenuCondition)KernelMonsterNormalDropName0, (SaMenuCondition)KernelMonsterNormalDropName1,
    (SaMenuCondition)KernelMonsterNormalDropName2, (SaMenuCondition)KernelMonsterNormalDropName3,
    (SaMenuCondition)KernelMonsterOverkillDropName0, (SaMenuCondition)KernelMonsterOverkillDropName1,
    (SaMenuCondition)KernelMonsterOverkillDropName2, (SaMenuCondition)KernelMonsterOverkillDropName3,
    (SaMenuCondition)KernelMonsterStealCommonName, (SaMenuCondition)KernelMonsterStealRareName,
    (SaMenuCondition)KernelMonsterStealCommonQuantity, (SaMenuCondition)KernelMonsterStealRareQuantity,
    (SaMenuCondition)KernelMonsterBribeItemName,
    (SaMenuCondition)KernelMonsterSlotRollBase, (SaMenuCondition)KernelMonsterAbilityRollBase,
    [0x16E] = (SaMenuCondition)KernelMonsterTidusWeaponAbility0,
    (SaMenuCondition)KernelMonsterTidusWeaponAbility1, (SaMenuCondition)KernelMonsterTidusWeaponAbility2,
    (SaMenuCondition)KernelMonsterTidusWeaponAbility3, (SaMenuCondition)KernelMonsterTidusWeaponAbility4,
    (SaMenuCondition)KernelMonsterTidusWeaponAbility5, (SaMenuCondition)KernelMonsterTidusWeaponAbility6,
    (SaMenuCondition)KernelMonsterTidusWeaponAbility7, (SaMenuCondition)KernelMonsterTidusArmorAbility0,
    (SaMenuCondition)KernelMonsterTidusArmorAbility1, (SaMenuCondition)KernelMonsterTidusArmorAbility2,
    (SaMenuCondition)KernelMonsterTidusArmorAbility3, (SaMenuCondition)KernelMonsterTidusArmorAbility4,
    (SaMenuCondition)KernelMonsterTidusArmorAbility5, (SaMenuCondition)KernelMonsterTidusArmorAbility6,
    (SaMenuCondition)KernelMonsterTidusArmorAbility7, (SaMenuCondition)KernelMonsterYunaWeaponAbility0,
    (SaMenuCondition)KernelMonsterYunaWeaponAbility1, (SaMenuCondition)KernelMonsterYunaWeaponAbility2,
    (SaMenuCondition)KernelMonsterYunaWeaponAbility3, (SaMenuCondition)KernelMonsterYunaWeaponAbility4,
    (SaMenuCondition)KernelMonsterYunaWeaponAbility5, (SaMenuCondition)KernelMonsterYunaWeaponAbility6,
    (SaMenuCondition)KernelMonsterYunaWeaponAbility7, (SaMenuCondition)KernelMonsterYunaArmorAbility0,
    (SaMenuCondition)KernelMonsterYunaArmorAbility1, (SaMenuCondition)KernelMonsterYunaArmorAbility2,
    (SaMenuCondition)KernelMonsterYunaArmorAbility3, (SaMenuCondition)KernelMonsterYunaArmorAbility4,
    (SaMenuCondition)KernelMonsterYunaArmorAbility5, (SaMenuCondition)KernelMonsterYunaArmorAbility6,
    (SaMenuCondition)KernelMonsterYunaArmorAbility7, (SaMenuCondition)KernelMonsterAuronWeaponAbility0,
    (SaMenuCondition)KernelMonsterAuronWeaponAbility1, (SaMenuCondition)KernelMonsterAuronWeaponAbility2,
    (SaMenuCondition)KernelMonsterAuronWeaponAbility3, (SaMenuCondition)KernelMonsterAuronWeaponAbility4,
    (SaMenuCondition)KernelMonsterAuronWeaponAbility5, (SaMenuCondition)KernelMonsterAuronWeaponAbility6,
    [0x195] = (SaMenuCondition)KernelMonsterAuronWeaponAbility7, (SaMenuCondition)KernelMonsterAuronArmorAbility0,
    (SaMenuCondition)KernelMonsterAuronArmorAbility1, (SaMenuCondition)KernelMonsterAuronArmorAbility2,
    (SaMenuCondition)KernelMonsterAuronArmorAbility3, (SaMenuCondition)KernelMonsterAuronArmorAbility4,
    (SaMenuCondition)KernelMonsterAuronArmorAbility5, (SaMenuCondition)KernelMonsterAuronArmorAbility6,
    (SaMenuCondition)KernelMonsterAuronArmorAbility7, (SaMenuCondition)KernelMonsterKimahriWeaponAbility0,
    (SaMenuCondition)KernelMonsterKimahriWeaponAbility1, (SaMenuCondition)KernelMonsterKimahriWeaponAbility2,
    (SaMenuCondition)KernelMonsterKimahriWeaponAbility3, (SaMenuCondition)KernelMonsterKimahriWeaponAbility4,
    (SaMenuCondition)KernelMonsterKimahriWeaponAbility5, (SaMenuCondition)KernelMonsterKimahriWeaponAbility6,
    (SaMenuCondition)KernelMonsterKimahriWeaponAbility7, (SaMenuCondition)KernelMonsterKimahriArmorAbility0,
    (SaMenuCondition)KernelMonsterKimahriArmorAbility1, (SaMenuCondition)KernelMonsterKimahriArmorAbility2,
    (SaMenuCondition)KernelMonsterKimahriArmorAbility3, (SaMenuCondition)KernelMonsterKimahriArmorAbility4,
    (SaMenuCondition)KernelMonsterKimahriArmorAbility5, (SaMenuCondition)KernelMonsterKimahriArmorAbility6,
    (SaMenuCondition)KernelMonsterKimahriArmorAbility7, (SaMenuCondition)KernelMonsterWakkaWeaponAbility0,
    (SaMenuCondition)KernelMonsterWakkaWeaponAbility1, (SaMenuCondition)KernelMonsterWakkaWeaponAbility2,
    (SaMenuCondition)KernelMonsterWakkaWeaponAbility3, (SaMenuCondition)KernelMonsterWakkaWeaponAbility4,
    (SaMenuCondition)KernelMonsterWakkaWeaponAbility5, (SaMenuCondition)KernelMonsterWakkaWeaponAbility6,
    (SaMenuCondition)KernelMonsterWakkaWeaponAbility7, (SaMenuCondition)KernelMonsterWakkaArmorAbility0,
    (SaMenuCondition)KernelMonsterWakkaArmorAbility1, (SaMenuCondition)KernelMonsterWakkaArmorAbility2,
    (SaMenuCondition)KernelMonsterWakkaArmorAbility3, (SaMenuCondition)KernelMonsterWakkaArmorAbility4,
    (SaMenuCondition)KernelMonsterWakkaArmorAbility5, (SaMenuCondition)KernelMonsterWakkaArmorAbility6,
    (SaMenuCondition)KernelMonsterWakkaArmorAbility7, (SaMenuCondition)KernelMonsterLuluWeaponAbility0,
    (SaMenuCondition)KernelMonsterLuluWeaponAbility1, (SaMenuCondition)KernelMonsterLuluWeaponAbility2,
    (SaMenuCondition)KernelMonsterLuluWeaponAbility3, (SaMenuCondition)KernelMonsterLuluWeaponAbility4,
    (SaMenuCondition)KernelMonsterLuluWeaponAbility5, (SaMenuCondition)KernelMonsterLuluWeaponAbility6,
    (SaMenuCondition)KernelMonsterLuluWeaponAbility7, (SaMenuCondition)KernelMonsterLuluArmorAbility0,
    (SaMenuCondition)KernelMonsterLuluArmorAbility1, (SaMenuCondition)KernelMonsterLuluArmorAbility2,
    (SaMenuCondition)KernelMonsterLuluArmorAbility3, (SaMenuCondition)KernelMonsterLuluArmorAbility4,
    (SaMenuCondition)KernelMonsterLuluArmorAbility5, (SaMenuCondition)KernelMonsterLuluArmorAbility6,
    (SaMenuCondition)KernelMonsterLuluArmorAbility7, (SaMenuCondition)KernelMonsterRikkuWeaponAbility0,
    (SaMenuCondition)KernelMonsterRikkuWeaponAbility1, (SaMenuCondition)KernelMonsterRikkuWeaponAbility2,
    (SaMenuCondition)KernelMonsterRikkuWeaponAbility3, (SaMenuCondition)KernelMonsterRikkuWeaponAbility4,
    (SaMenuCondition)KernelMonsterRikkuWeaponAbility5, (SaMenuCondition)KernelMonsterRikkuWeaponAbility6,
    (SaMenuCondition)KernelMonsterRikkuWeaponAbility7, (SaMenuCondition)KernelMonsterRikkuArmorAbility0,
    (SaMenuCondition)KernelMonsterRikkuArmorAbility1, (SaMenuCondition)KernelMonsterRikkuArmorAbility2,
    (SaMenuCondition)KernelMonsterRikkuArmorAbility3, (SaMenuCondition)KernelMonsterRikkuArmorAbility4,
    (SaMenuCondition)KernelMonsterRikkuArmorAbility5, (SaMenuCondition)KernelMonsterRikkuArmorAbility6,
    (SaMenuCondition)KernelMonsterRikkuArmorAbility7,
};

void KernelSetEventByte(int index, int value);
void KernelSetEventBit(int bit, int on);
void Thunk_SetTableEntry(int index, int value);

SaMenuSetter g_SaMenuSetFuncTable[16] PAL_DATA("sa_set") = {
    (SaMenuSetter)SaMenuSetFuncNop, (SaMenuSetter)SaMenuSetFuncNop,
    (SaMenuSetter)SaMenuSetFuncNop, (SaMenuSetter)SaMenuSetFuncNop,
    (SaMenuSetter)SaMenuSetFuncNop, (SaMenuSetter)SaMenuSetFuncNop,
    (SaMenuSetter)SaMenuSetFuncNop, (SaMenuSetter)SaMenuSetFuncNop,
    [8] = KernelSetEventByte,
    [9] = KernelSetEventBit,
    (SaMenuSetter)SaMenuSetFuncNop, (SaMenuSetter)SaMenuSetFuncNop,
    (SaMenuSetter)SaMenuSetFuncNop,
    [13] = Thunk_SetTableEntry,
    (SaMenuSetter)SaMenuSetFuncNop, (SaMenuSetter)SaMenuSetFuncNop,
};

void hdd_install_init(int unused);
void hdd_install_end(void);
void Thunk_MsPayGIL(int cost);
void KernelPostRequest1(int arg);
void KernelPostRequest0(int arg);
void KernelPostRequest3(int arg);
void hdd_format_sub(void);
void hdd_inst_start_sub(void);
void KernelPlaySfx(int sound);
void hdd_SetMode(int mode);

SaMenuAction g_SaMenuActionFuncTable[10] PAL_DATA("sa_action") = {
    hdd_install_init,
    (SaMenuAction)hdd_install_end,
    Thunk_MsPayGIL,
    KernelPostRequest1,
    KernelPostRequest0,
    KernelPostRequest3,
    (SaMenuAction)hdd_format_sub,
    (SaMenuAction)hdd_inst_start_sub,
    KernelPlaySfx,
    hdd_SetMode,
};
#endif

#ifndef FFX_PARTIAL_EE
/* The help and HDD entry points are also addressed as individual pointer
 * globals. The linker exposes those names at the corresponding field offsets.
 * sa_menu_start fills the handler tables when it selects a page. */
SaMenuSetup _to_g_HddMenuEnterFunc PAL_DATA("sa_setup") = {
    .reset = movie_reset,
    .step = menu_list_step,
    .draw = menu_list_draw,
    .end = SaMenu_End,
    .start = sa_menu_start,
    .dataFile = 1,
    .textureFile = 2,
    .fileGroup = 0x30,
    .vramBase = 0x2f00,
    .textureHandle = 0x38fc
};
#endif
