/* tu_204 0x1dbb50-0x1dc7a0: low; ~Ms (config/tu_map.tsv) */
/* Data access for the battle and main menus. It loads the 17 name and help text tables from disc and returns an entry
 * in the normal or the hiragana form; three tables have an English copy. The other functions give the menu windows
 * the state of a character: elements, statuses, whether an enemy's data may be shown, and whether an Overdrive is
 * ready. It also opens and closes the window with the name of the action. */
#include "common.h"
#include "ffx/battle_core_ext.h"
#include "ffx/battle_excel.h"
#include "ffx/battle_tables.h"
#include "ffx/battle_party_stats.h"
#include "ffx/battle_number_event.h"
#include "ffx/menu_aeon.h"

#ifdef FFX_BTL_EARLY
enum { MENU_TEXT_COUNT = 14 };
#elif defined(FFX_TARGET_OCT26)
enum { MENU_TEXT_COUNT = 16 };
#else
enum { MENU_TEXT_COUNT = 17 };
#endif

int MsPaymentProcess(BtlChr *c)
{
    return c->motionPlaying == 0;
}

void MsMenuReadTextDone(CdReadRequest *req) {
    u32 i = req->user.battle.id;
    if (i < MENU_TEXT_COUNT) {
        g_BtlMenuText[i].loading = 0;
    }
}

void MsMenuInitText(void) {
    int i;
    for (i = 0; i < MENU_TEXT_COUNT; i++) {
        MsStructClear(&g_BtlMenuText[i], 0xC);
    }
}

#ifdef FFX_BTL_EARLY
int MsMenuReadText(int i) {
#else
int MsMenuReadText(int i, int flag) {
#endif
    if ((u32)i < MENU_TEXT_COUNT) {
        CdReadArgs arg;
        BattleExcelFile *r = &g_BtlMenuText[i];
#ifdef FFX_BTL_EARLY
        if (r->data != 0) {
            return -1;
        }
        arg.key = i;
        GetCD()->selectGroup(0x27);
        r->loading = 1;
        r->size = GetCD()->fileSize(i);
        {
#else
        arg.key = i;
        r->loading = 1;
        r->size = MsGetFileSize(0x27, flag ? 9 : 0x27, i);
        if (r->data == 0) {
#endif
            Sg_MemSetAlign(0x40);
            r->data = user_malloc(r->size, MEM_OWNER_MASA, g_MsMenuTextMemLabel, i);
            MsMemCheckRegist(r->data, r->size);
        }
        GetCD()->readFile(i, r->data, MsMenuReadTextDone, &arg);
        return 0;
    }
    return -1;
}

int MsMenuFreeText(u32 i) {
    BattleExcelFile *r;
    if (i < MENU_TEXT_COUNT) {
        r = &g_BtlMenuText[i];
        if (r->data != 0) {
            if (r->loading != 0) {
                return -1;
            }
            user_free(r->data, MEM_OWNER_MASA);
            MsStructClear(&r, 0xC); /* clears the local pointer, not the record (as compiled) */
            return 0;
        }
    }
    return -1;
}

int MsMenuGetTextStatus(u32 i) {
    if (i < MENU_TEXT_COUNT) {
        BattleExcelFile *r = &g_BtlMenuText[i];
        if (r->data != 0) {
            return r->loading;
        }
    }
    return 0;
}

u8 *MsMenuGetText(int kind, int id, int hira)
{
    u8 *pos;
    BattleExcelFile *r = &g_BtlMenuText[kind];
    u8 *res;

    id &= 0xFFF;
    res = 0;
    if (r->data != 0 && r->loading == 0) {
        switch (kind) {
#ifndef FFX_BTL_EARLY
        case 3:
#ifdef FFX_TARGET_OCT26
            {
#else
        case 16:
            if (MsGetSaveConfigEnglish() == 1) {
                r = &g_BtlMenuText[16];
            }
            if (r->data != 0 && r->loading == 0) {
#endif
                BattleText *p = MsGetExcelData(id, r->data, &pos);
                res = pos + p->name.parts[hira & 1].offset;
            }
            break;
#endif
        case 7:
#ifdef FFX_BTL_EARLY
            {
#else
        case 14:
            if (MsGetSaveConfigEnglish() == 1) {
                r = &g_BtlMenuText[14];
            }
            if (r->data != 0 && r->loading == 0) {
#endif
                BattleText *p = MsGetExcelData(id, r->data, &pos);
                res = pos + p->name.parts[hira & 1].offset;
            }
            break;
        case 9:
#ifdef FFX_BTL_EARLY
            {
#else
        case 15:
            if (MsGetSaveConfigEnglish() == 1) {
                r = &g_BtlMenuText[15];
            }
            if (r->data != 0 && r->loading == 0) {
#endif
                BattleText *p = MsGetExcelData(id, r->data, &pos);
                res = pos + p->name.parts[hira & 1].offset;
            }
            break;
        case 0:
            {
                BattleText *p = MsGetExcelData(id, r->data, &pos);
                res = pos + p->name.parts[hira & 1].offset;
            }
            break;
        case 1:
            {
                BattleText *p = MsGetExcelData(id, r->data, &pos);
                res = pos + p->name.parts[hira & 1].offset;
            }
            break;
        case 2:
#ifdef FFX_BTL_EARLY
        case 3:
#endif
        case 4:
        case 5:
        case 6:
        case 8:
        case 10:
        case 11:
        case 12:
        case 13:
            {
                BattleText *p = MsGetExcelData(id, r->data, &pos);
                res = pos + p->name.parts[hira & 1].offset;
            }
            break;
        default:
            res = 0;
            break;
        }
    }
    return res;
}

u8 *MsMenuGetHelp(int kind, int id, int hira)
{
    u8 *pos;
    BattleExcelFile *r = &g_BtlMenuText[kind];
    u8 *res;

    id &= 0xFFF;
    res = 0;
    if (r->data != 0 && r->loading == 0) {
        switch (kind) {
        case 0:
            {
                BattleText *p = MsGetExcelData(id, r->data, &pos);
                res = pos + p->name.parts[hira & 1].offset;
            }
            break;
#ifndef FFX_BTL_EARLY
        case 3:
#ifdef FFX_TARGET_OCT26
            {
#else
        case 16:
            if (MsGetSaveConfigEnglish() == 1) {
                r = &g_BtlMenuText[16];
            }
            if (r->data != 0 && r->loading == 0) {
#endif
                BattleText *p = MsGetExcelData(id, r->data, &pos);
                res = pos + p->help.parts[hira & 1].offset;
            }
            break;
#endif
        case 7:
#ifdef FFX_BTL_EARLY
            {
#else
        case 14:
            if (MsGetSaveConfigEnglish() == 1) {
                r = &g_BtlMenuText[14];
            }
            if (r->data != 0 && r->loading == 0) {
#endif
                BattleText *p = MsGetExcelData(id, r->data, &pos);
                res = pos + p->help.parts[hira & 1].offset;
            }
            break;
        case 9:
#ifdef FFX_BTL_EARLY
            {
#else
        case 15:
            if (MsGetSaveConfigEnglish() == 1) {
                r = &g_BtlMenuText[15];
            }
            if (r->data != 0 && r->loading == 0) {
#endif
                BattleText *p = MsGetExcelData(id, r->data, &pos);
                res = pos + p->help.parts[hira & 1].offset;
            }
            break;
        case 1:
            {
                BattleText *p = MsGetExcelData(id, r->data, &pos);
                res = pos + p->help.parts[hira & 1].offset;
            }
            break;
        case 2:
#ifdef FFX_BTL_EARLY
        case 3:
#endif
        case 4:
        case 5:
        case 6:
        case 8:
        case 10:
        case 11:
        case 12:
        case 13:
            {
                BattleText *p = MsGetExcelData(id, r->data, &pos);
                res = pos + p->help.parts[hira & 1].offset;
            }
            break;
        default:
            res = 0;
            break;
        }
    }
    return res;
}

u8 *MsMenuGetBtlEndText(int a, int b)
{
    return MsMenuGetText(4, a, b);
}

u8 *MsGetRomBtlText(int a, int b)
{
    return MsMenuGetText(0, a, b);
}

MenuCommandEntry *MsMenuStatusNum(int a, u8 **b)
{
    return MsGetExcelData(a, g_StatusRom, b);
}

#ifndef FFX_BTL_EARLY
int MsMenuStatusNumSize(void)
{
    return MsGetExcelDataNum(g_StatusRom, 0);
}
#endif

int MsMenuCheckLook(void) {
    int i;
    if (g_BtlDebugLookAll != 0) {
        return -1;
    }
    for (i = 0; i < 18; i++) {
        BtlChr *c = MsGetChr(i);
        if ((c->params.abilityFlags[0] & 1) && c->condition.bytes.death == 0 && MsAutoCommandStatusCheck(c, 1, 1, 0) != 0) {
            return -1;
        }
    }
    return 0;
}

int MsMenuCheckChrLook(int id)
{
    BtlChr *c;

    if (g_BtlDebugLookAll == 0) {
        id &= 0xFF;
        c = MsGetChr(id);
        if (MsGetRamChrMonster(id) == 0 || ((c->params.specialFlags >> BTL_SPECIAL_NO_SENSOR) & 1)) {
            return 0;
        }
    }
    return 1;
}

int MsMenuCheckChrLive(int arg)
{
    u8 id = arg;
    return MsGetChr(id)->params.statusFlags2 & 1;
}

u8 MsMenuAbsElement(int arg)
{
    u8 id = arg;
    return MsGetChr(id)->params.elementAbsorb;
}

u8 MsMenuInvElement(int arg)
{
    u8 id = arg;
    return MsGetChr(id)->params.elementNull;
}

u8 MsMenuHalfElement(int arg)
{
    u8 id = arg;
    return MsGetChr(id)->params.elementResist;
}

u8 MsMenuWeakElement(int arg)
{
    u8 id = arg;
    return MsGetChr(id)->params.elementWeak;
}

int MsMenuBitStatus(int arg)
{
    u8 id = arg;
    return MsGetChr(id)->params.statusFlags;
}

u8 *MsMenuCountStatus(int arg)
{
    u8 id = arg;
    return MsGetChr(id)->params.statusTurns;
}

int MsMenuBitStatus2(int arg)
{
    u8 id = arg;
    return MsGetChr(id)->params.statusFlags2;
}

u8 *MsMenuDefBitStatus(int id)
{
    return &MsGetChr((u8)id)->params.statusResist[0];
}

u8 *MsMenuDefCountStatus(int id)
{
    return &MsGetChr((u8)id)->params.statusResist[12];
}

u16 MsMenuDefBitStatus2(int id)
{
    return MsGetChr((u8)id)->params.extraStatusResist;
}

int MsCheckLeftWindow(int id)
{
    int ret = 0;
    BtlChr *c = MsGetChr(id);
    int i;

    for (i = 0; i < 8; i++) {
        u16 cmd = btl_ply_win[id].left[i];
        if (cmd != 0xFF) {
            BattleActionData *com = MsGetComData(cmd, 0);
            if (MsGetCommandUse(id, cmd) == 0) {
                if (com->overdriveCost != 0) {
                    if (c->params.overdrive >= c->params.maxOverdrive || btl.debugNoCost != 0) {
                        ret |= 2;
                    }
                } else {
                    ret |= 1;
                }
            }
        }
    }
    return ret;
}

void *MsGetMenuChrInfo(int id, int kind)
{
    u8 *result = 0;
    int hira = MsGetSaveConfigHiragana();

    if ((id >> 12) != 0) {
        BattleText *com = MsGetComData(id, &result);
        return result = result + com->help.packed[hira];
    } else {
        BtlChr *chr = 0;
        if (MsGetChrTop() != 0) {
            u8 *tbl;
            int idx;

            chr = MsGetChr(id);
            tbl = g_BtlFileText;
            idx = 0xFF;
            switch (kind) {
            case 1:
                idx = chr->infoIndex;
                break;
            case 2:
                idx = chr->detailIndex;
                break;
            }
            if (idx != 0xFF && tbl != 0) {
                result = tbl + *(u16 *)(((idx * 2 + hira) << 2) + (uptr)tbl);
            }
        }
        if (result != 0) {
            return result;
        }
        if (MsGetRamChrMonster(id) == 0) {
            u8 *base;
            BattleText *p = MsGetExcelData(id, g_MsPlayerDataTable, &base);

            switch (kind) {
            case 0:
                return result = base + p->name.parts[hira].offset;
            case 1:
                return result = base + p->help.parts[hira].offset;
            case 2:
                return result = base + p->help.parts[hira].offset;
            }
        } else if (chr != 0) {
#ifdef FFX_BTL_EARLY
            MonsterData *tbl = chr->monsterData[0];
#else
            MonsterData *tbl = chr->monsterData[MsGetSaveConfigEnglish()];
#endif

            switch (kind) {
            case 0:
                break;
            case 1:
                return result = tbl->text + tbl->info.parts[hira].offset;
            case 2:
                return result = tbl->text + tbl->detail.parts[hira].offset;
            }
        }
    }
    return result;
}

int MsMenuGetChrSkipCommand(int id)
{
    int r = 0;

    if (btl.menuSkipAll != 0) {
        r = 0xFF;
    } else if (btl.menuSkipOn != 0) {
        r = MsGetChr(id)->params.skipCommand;
    }
    return r;
}

void MsMenuOpenTitleWindow(int a, int v)
{
    if (TOBtlOpenSignWindow(a)) {
        btl.titleWindowFrames = v;
        btl.titleWindowDuration = v;
    }
}

void MsMenuCloseTitleWindow(int keep) {
    if (keep != 0 && btl.titleWindowFrames > btl.titleWindowDuration - 45) {
        btl.titleWindowFrames = 45 - (btl.titleWindowDuration - btl.titleWindowFrames);
        return;
    }
    btl.titleWindowFrames = 0;
    btl.titleWindowDuration = 0;
    TOBtlCloseSignWindow();
}

void MsSetBtlSetCommandFlag(u8 v)
{
    g_BtlSetCommandFlag = v;
}

u8 *MsMenuGetMenu1Text(int a, int b)
{
    return MsMenuGetText(1, a, b);
}
