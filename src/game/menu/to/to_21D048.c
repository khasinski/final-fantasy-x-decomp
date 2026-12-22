/* tu_244 0x21d048-0x21f9a8: low; ~TOBtlMakeStatusBuff (config/tu_map.tsv) */
#define TOBtlMakeTargetListBit _hdr_TOBtlMakeTargetListBit
#define MsMenuBitStatus _hdr_MsMenuBitStatus
#define MsMenuCountStatus _hdr_MsMenuCountStatus
#define MsMenuBitStatus2 _hdr_MsMenuBitStatus2
#define MsGetChrLimitGauge _hdr_MsGetChrLimitGauge
#define MsGetChrLimitGaugeMax _hdr_MsGetChrLimitGaugeMax
#define MsGetChrDist _hdr_MsGetChrDist
#define MsGetChrCursorFlag _hdr_MsGetChrCursorFlag
#include "common.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_to_ext.h"
#include "ffx/menu_caption.h"
#include "ffx/menu_layout.h"
#include "ffx/menu_aeon.h"
#include "ffx/menu_popup.h"
#include "ffx/menu_panel.h"
#include "ffx/battle_fx_ext.h"
#include "ffx/globals.h"
#undef TOBtlMakeTargetListBit
#undef MsMenuBitStatus
#undef MsMenuCountStatus
#undef MsMenuBitStatus2
#undef MsGetChrLimitGauge
#undef MsGetChrLimitGaugeMax
#undef MsGetChrDist
#undef MsGetChrCursorFlag


int MsMenuBitStatus(int id);
u8 *MsMenuCountStatus(int id);
int MsMenuBitStatus2(int id);
int MsGetStatusThreat(int id);
int MsGetChrLimitGauge(int id);
int MsGetChrLimitGaugeMax(int id);
void MsGetChrGroundPos(int id, int *x, int *y);
int MsGetChrDist(int id);
int MsGetChrCursorFlag(int id);
void TOMkpSetEnvSubFont(void);
void TOMakePktBtlDamageNumRGBA(int a, int b, int c, u8 d, u8 e, u8 f, u8 g);
void TOMakePktBtlIconA(int a, int b, int c, u8 d);

int TOBtlMakeStatusBuff(int id, s16 *out)
{
    int count = 0;
    int i;
    int bits = MsMenuBitStatus(id);
    u8 *cnts;

    for (i = 0; i < 12; i++) {
        if (i == 11) {
            if (MsGetStatusThreat(id) == 1) {
                out[count] = 0x1011;
                count++;
            }
        } else if ((bits >> i) & 1) {
            out[count] = i + 0x1006;
            count++;
        }
    }
    cnts = MsMenuCountStatus(id);
    for (i = 0; i < 13; i++) {
        if (cnts[i] != 0) {
            out[count] = i + 0x1012;
            count++;
        }
    }
    bits = MsMenuBitStatus2(id);
    for (i = 0; i < 15; i++) {
        if ((bits >> i) & 1) {
            out[count] = i + 0x1020;
            count++;
        }
    }
    return count;
}

void TOBtlDrawStatusLimitGauge(int val, int x, int y)
{
    V4Rect4 r1;
    V4Rect4 r2;

    r1.v[0] = x;
    r1.v[1] = y;
    r1.v[2] = D_00324348;
    r1.v[3] = D_0032434A;
    r2.v[0] = x + D_00324350 - 1;
    r2.v[1] = y + D_00324352;
    r2.v[2] = D_00324354;
    r2.v[3] = D_00324356;
    TOMakePktBoxXYWHRGBA(r1.v[0], r1.v[1], r1.v[2], r1.v[3], 0, 0, 0, 0x80);
    if (D_00324354 != 0 && val != 0) {
        if (val >= D_00324354) {
            TOMakePktBoxXYWHRGBA(r2.v[0], r2.v[1], r2.v[2], r2.v[3], 0xF7, 0x79, 0x2E, 0x80);
        } else {
            TODrawBoxXYWHC2FW(r2.v[0], r2.v[1], val, r2.v[3], 0x808AF8FF, 0x801777E3, r2.v[2]);
        }
    }
}

void TOBtlInitEnemyLimit(void)
{
    int i;

    func_002EF0D0(D_006928A8, 0, 0x80);
    for (i = 0; i < D_00692020; i++) {
        if (D_00692028[i] != 0xFF && MsGetChrLimitBarFlag(D_00692028[i]) == 1) {
            int cur = MsGetChrLimitGauge(D_00692028[i]);
            int max = MsGetChrLimitGaugeMax(D_00692028[i]);
            int val = (cur * D_00324354) / max;

            D_006928A8[i].w0 = val;
            D_006928A8[i].w4 = val;
        }
    }
}

void TOBtlCtrlEnemyLimit(void)
{
    int i;

    for (i = 0; i < D_00692020; i++) {
        if (D_00692028[i] != 0xFF && MsGetChrLimitBarFlag(D_00692028[i]) == 1) {
            if (MsGetChrLimitGaugeMax(D_00692028[i]) > 0) {
                int cur = MsGetChrLimitGauge(D_00692028[i]);
                int max = MsGetChrLimitGaugeMax(D_00692028[i]);

                D_006928A8[i].w0 = (cur * D_00324354) / max;
            } else {
                D_006928A8[i].w0 = 0;
            }
            if (D_006928A8[i].w4 < D_006928A8[i].w0) {
                D_006928A8[i].w4 += 6;
            }
            if (D_006928A8[i].w4 > D_006928A8[i].w0) {
                D_006928A8[i].w4 = D_006928A8[i].w0;
            }
        }
    }
}

void TOBtlDrawEnemyLimit(void)
{
    int x;
    int y;
    int i;

    TOMakePktScissor(0, 0, 0x1FF, 0x19F);
    for (i = 0; i < D_00692020; i++) {
        if (D_00692028[i] != 0xFF && MsGetChrLimitBarFlag(D_00692028[i]) == 1) {
            MsGetChrGroundPos(D_00692028[i], &x, &y);
            TOBtlDrawStatusLimitGauge(D_006928A8[i].w4, x - D_00324354 / 2, y);
        }
    }
}

void TOBtlInitChrNum(void)
{
    u16 *ids;
    int i;

    ids = TOGetSaveWindow(0, 9, &D_00692008);
    for (i = 0; i < D_00692008; i++) {
        D_00692010[i] = ids[i];
    }
    ids = TOGetSaveWindow(0, 0xB, &D_00692020);
    for (i = 0; i < D_00692020; i++) {
        D_00692028[i] = ids[i];
    }
}

void TOBtlLoadTargetLists(void)
{
    u16 *ids;
    int i;

    ids = TOGetSaveWindow(0, 9, &D_00692008);
    for (i = 0; i < D_00692008; i++) {
        D_00692010[i] = ids[i];
    }
    ids = TOGetSaveWindow(0, 0xB, &D_00692020);
    for (i = 0; i < D_00692020; i++) {
        D_00692028[i] = ids[i];
    }
}

void TOBtlInitTargetWork(int a, int b)
{
    BattleMenuWindow *r;

    func_002EF0D0(&toTarget, 0, sizeof(toTarget));
    toTarget.owner = a;
    toTarget.commandId = b;
    r = &D_003249C0[D_00325020];
    r->cursor = 0;
    r->targetMask = 0;
}

int TOBtlMakeTargetListBit(void)
{
    int i;

    for (i = 0; i < D_00692008; i++) {
        toTarget.allyMask |= 1 << D_00692010[i];
    }
    for (i = 0; i < D_00692020; i++) {
        toTarget.enemyMask |= 1 << D_00692028[i];
    }
    toTarget.participantMask = toTarget.allyMask | toTarget.enemyMask;
    return D_00692008 + D_00692020;
}

void TOBtlMakeTargetGroupBit(void)
{
    u8 *buf;
    BattleActionData *com = MsGetComData(toTarget.commandId, &buf);
    s32 *grp_arr = toTarget.groups;
    int grp;
    int i;

    func_002EF0D0(grp_arr, 0, sizeof(toTarget.groups));
    grp = (com->targeting >> 2) & 3;
    toTarget.groupMode = grp;
    switch (grp) {
    case 0:
        for (i = 0; i < 0x1C; i++) {
            if ((toTarget.participantMask >> i) & 1) {
                grp_arr[i] = 1 << i;
            }
        }
        break;
    case 2:
        toTarget.groups[0] = toTarget.allyMask;
        toTarget.groups[20] = toTarget.enemyMask;
        break;
    case 1:
        for (i = 0; i < 0x14; i++) {
            if ((toTarget.allyMask >> i) & 1) {
                grp_arr[MsGetChrGroup(i)] |= 1 << i;
            }
        }
        for (i = 0x14; i < 0x1C; i++) {
            if ((toTarget.enemyMask >> i) & 1) {
                int g = MsGetChrGroup(i) + 0x14;

                toTarget.groups[g] |= 1 << i;
            }
        }
        break;
    case 3:
        grp_arr[(u16)toTarget.owner] = 1 << (u16)toTarget.owner;
        break;
    }
}

void TOBtlMakeTargetChrStatusBit(void)
{
    int i;

    toTarget.cursorMask = 0;
    toTarget.event1Mask = 0;
    toTarget.event0Mask = 0;
    toTarget.rangeMask = 0;
    toTarget.aliveMask = 0;
    for (i = 0; i < 0x1C; i++) {
        if ((toTarget.participantMask >> i) & 1) {
            if (MsGetChrCursorFlag(i) == 1) {
                toTarget.cursorMask |= 1 << i;
            }
            switch (MsGetChrEventFlag(i, toTarget.commandId)) {
            case 0:
                toTarget.event0Mask |= 1 << i;
                break;
            case 1:
                toTarget.event1Mask |= 1 << i;
                break;
            case 2:
                break;
            }
            if (MsGetChrDist(i) == 0) {
                toTarget.rangeMask |= 1 << i;
            }
            if (MsGetChrStatDeath(i) == 0) {
                toTarget.aliveMask |= 1 << i;
            }
        }
    }
}

void TOBtlMakeTargetCommandBit(void)
{
    u8 *buf;
    BattleActionData *com = MsGetComData(toTarget.commandId, &buf);
    u64 f = com->targeting;
    int one; /* DEBT(FAKE): preserve the 64-bit shift and branch without a sign extension */

    if (((u16)f >> 6) & 1) {
        toTarget.aliveMask = 0xFFFFFFFF;
    }
    toTarget.rangeMask = 0xFFFFFFFF;
    if (((u16)f >> 11) & 1) {
        toTarget.eventMask |= toTarget.event1Mask;
    }
    if (((u16)f >> 10) & 1) {
        toTarget.eventMask |= toTarget.event0Mask;
    }
    one = 1;
    if (((u16)f >> 1) & 1) {
        toTarget.preferredSideMask = 0xFFF00000;
    } else {
        toTarget.preferredSideMask = 0xFFFFF;
    }
    if ((f >> 5) & one) {
        toTarget.switchSideMask = 0xFFFFFFFF;
    } else {
        toTarget.switchSideMask = 0;
    }
}

typedef struct {
    u16 v[4][4];
} PadDirTbl;

extern PadDirTbl D_00571148;

int TOBtlSearchRevNearTarget(void);
void MsSetBtlTarget(int, s32);
void MsResetBtlTarget(int);
int TOBtlSetPrevAction(void);
int TOBtlSetNextAction(int, int);

void TOBtlMakeTargetTargetBit(void)
{
    u8 *buf;
    BattleActionData *com;
    int i;
    int bit;
    BattleMenuWindow *r;

    func_002EF0D0(toTarget.allyGroups, 0, sizeof(toTarget.allyGroups));
    func_002EF0D0(toTarget.enemyGroups, 0, sizeof(toTarget.enemyGroups));
    com = MsGetComData(toTarget.commandId, &buf);
    toTarget.eligibleMask = toTarget.cursorMask & toTarget.eventMask & toTarget.aliveMask & toTarget.rangeMask;
    toTarget.allyCount = 0;
    toTarget.enemyCount = 0;
    switch (toTarget.groupMode) {
    case 0:
        for (i = 0; i < D_00692008; i++) {
            bit = toTarget.eligibleMask & toTarget.groups[D_00692010[i]];
            if (bit != 0) {
                toTarget.allyGroups[toTarget.allyCount++] = bit;
            }
        }
        for (i = 0; i < D_00692020; i++) {
            bit = toTarget.eligibleMask & toTarget.groups[D_00692028[i]];
            if (bit != 0) {
                toTarget.enemyGroups[toTarget.enemyCount++] = bit;
            }
        }
        break;
    case 2:
        if (toTarget.eligibleMask & toTarget.groups[0]) {
            toTarget.allyGroups[0] = toTarget.eligibleMask & toTarget.groups[0];
            toTarget.allyCount = 1;
        }
        if (toTarget.eligibleMask & toTarget.groups[0x14]) {
            toTarget.enemyGroups[0] = toTarget.eligibleMask & toTarget.groups[0x14];
            toTarget.enemyCount = 1;
        }
        break;
    case 1:
        for (i = 0; i < 8; i++) {
            if (toTarget.eligibleMask & toTarget.groups[i]) {
                toTarget.allyGroups[toTarget.allyCount++] = toTarget.eligibleMask & toTarget.groups[i];
            }
        }
        for (i = 0; i < 8; i++) {
            if (toTarget.eligibleMask & toTarget.groups[i + 0x14]) {
                toTarget.enemyGroups[toTarget.enemyCount++] = toTarget.eligibleMask & toTarget.groups[i + 0x14];
            }
        }
        break;
    case 3:
        if ((u16)toTarget.owner < 0x14) {
            toTarget.allyGroups[0] = 1 << (u16)toTarget.owner;
            toTarget.allyCount = 1;
        }
        if ((u16)toTarget.owner >= 0x14 && (u16)toTarget.owner < 0x1C) {
            toTarget.enemyGroups[0] = 1 << (u16)toTarget.owner;
            toTarget.enemyCount = 1;
        }
        break;
    }

    toTarget.cursor = 0;
    if ((com->targeting >> 1) & 1) {
        toTarget.side = 1;
        toTarget.activeGroups = toTarget.enemyGroups;
        toTarget.groupCount = toTarget.enemyCount;
    } else {
        toTarget.side = 0;
        toTarget.groupCount = toTarget.allyCount;
        toTarget.activeGroups = toTarget.allyGroups;
        if (toTarget.groupMode == 0) {
            for (i = 0; i < toTarget.groupCount; i++) {
                if (toTarget.activeGroups[i] == (1 << (u16)toTarget.owner)) {
                    toTarget.cursor = i;
                    break;
                }
            }
        }
    }

    if ((com->targeting >> 5) & 1) {
        toTarget.canSwitchSide = 1;
    } else {
        toTarget.canSwitchSide = 0;
    }

    toTarget.selectedMask = toTarget.activeGroups[toTarget.cursor];
    if (toTarget.groupMode == 0 || toTarget.groupMode == 3) {
        for (i = 0; i < 0x1C; i++) {
            if ((toTarget.selectedMask >> i) & 1) {
                toTarget.selectedId = i;
            }
        }
    } else {
        toTarget.selectedId = 0xFF;
    }

    r = D_003249C0;
    r[D_00325020].targetMask = toTarget.selectedMask;
    r[D_00325020].targetSide = toTarget.side;
    r[D_00325020].targetMode = toTarget.groupMode;
    r[D_00325020].cursor = toTarget.cursor;
}

void _TOBtlGetTargetPad(BattleMenuWindow *arg)
{
    PadDirTbl tbl = D_00571148;
    int type;
    s16 prev_idx;
    s16 prev_side;
    int i;
    BattleMenuWindow *r;

    type = MsBattleCursorType() & 0xFF;
    prev_idx = toTarget.cursor;
    prev_side = toTarget.side;
    if (D_003238D0.h16 & tbl.v[type][0]) {
        toTarget.cursor--;
    }
    if (D_003238D0.h16 & tbl.v[type][1]) {
        toTarget.cursor++;
    }
    if (toTarget.cursor < 0) {
        toTarget.cursor = toTarget.groupCount - 1;
    }
    if (toTarget.cursor >= toTarget.groupCount) {
        toTarget.cursor = 0;
    }
    if ((D_003238D0.h14 & tbl.v[type][2]) || (D_003238D0.h14 & tbl.v[type][3])) {
        if (toTarget.canSwitchSide == 1) {
            if (toTarget.side == 0) {
                if (toTarget.enemyCount > 0) {
                    s16 old = toTarget.cursor;
                    toTarget.groupCount = toTarget.enemyCount;
                    toTarget.activeGroups = toTarget.enemyGroups;
                    toTarget.cursor = TOBtlSearchRevNearTarget();
                    toTarget.previousCursor = old;
                    toTarget.side = 1;
                }
            } else {
                if (toTarget.allyCount > 0) {
                    s16 old = toTarget.cursor;
                    toTarget.groupCount = toTarget.allyCount;
                    toTarget.activeGroups = toTarget.allyGroups;
                    toTarget.cursor = TOBtlSearchRevNearTarget();
                    toTarget.previousCursor = old;
                    toTarget.side = 0;
                }
            }
        }
    }
    if (toTarget.cursor != prev_idx || toTarget.side != prev_side) {
        SndPlayClick(1);
    }
    toTarget.selectedMask = toTarget.activeGroups[toTarget.cursor];
    if (toTarget.groupMode == 0 || toTarget.groupMode == 3) {
        for (i = 0; i < 0x1C; i++) {
            if ((toTarget.selectedMask >> i) & 1) {
                toTarget.selectedId = i;
            }
        }
    } else {
        toTarget.selectedId = 0xFF;
    }
    r = D_003249C0;
    r[D_00325020].cursor = toTarget.cursor;
    r[D_00325020].targetMask = toTarget.selectedMask;
    r[D_00325020].targetSide = toTarget.side;
    MsSetBtlTarget((u16)toTarget.owner, toTarget.selectedMask);
    if (D_003238D0.h14 & 0x40) {
        MsResetBtlTarget(arg->owner);
        TOBtlSetPrevAction();
        SndPlayClick(4);
    } else if (D_003238D0.h14 & 0x20) {
        if (TOBtlSetNextAction(arg->owner, 0x3115) >= 0) {
            SndPlayClick(1);
        } else {
            SndPlayClick(3);
        }
    }
}

extern double func_002E9290(double);
extern double func_002E8B38(double);

int TOBtlSearchRevNearTarget(void)
{
    s32 bits[20];
    float cur_pos[3];
    float tmp_pos[3];
    float ally_center[3];
    float enemy_center[3];
    float dir[3];
    s32 start_id;
    s32 best_idx;
    s32 end_id;
    s32 cnt;
    s32 near_cnt;
    s32 i, j;
    float min_dist;
    float best_score;

    func_002EF0D0(ally_center, 0, sizeof(ally_center));
    for (i = 0; i < toTarget.allyCount; i++) {
        for (j = 0; j < 0x14; j++) {
            if ((toTarget.allyGroups[i] >> j) & 1) {
                MsGetChrBtlPos(j, cur_pos);
                ally_center[0] += cur_pos[0];
                ally_center[1] = 0.0f;
                ally_center[2] += cur_pos[2];
            }
        }
    }
    ally_center[0] /= (float)toTarget.allyCount;
    ally_center[1] /= (float)toTarget.allyCount;
    ally_center[2] /= (float)toTarget.allyCount;

    near_cnt = 0;
    for (i = 0; i < toTarget.enemyCount; i++) {
        for (j = 0x14; j < 0x1C; j++) {
            if ((toTarget.enemyGroups[i] >> j) & 1) {
                if (MsGetChrDist(j) == 0) {
                    near_cnt++;
                }
            }
        }
    }

    func_002EF0D0(enemy_center, 0, sizeof(enemy_center));
    for (i = 0; i < toTarget.enemyCount; i++) {
        for (j = 0x14; j < 0x1C; j++) {
            if ((toTarget.enemyGroups[i] >> j) & 1) {
                if (near_cnt > 0 && MsGetChrDist(j) != 0) {
                    continue;
                }
                MsGetChrBtlPos(j, cur_pos);
                enemy_center[0] += cur_pos[0];
                enemy_center[1] = 0.0f;
                enemy_center[2] += cur_pos[2];
            }
        }
    }
    if (near_cnt == 0) {
        near_cnt = toTarget.enemyCount;
    }
    enemy_center[0] /= (float)near_cnt;
    enemy_center[1] /= (float)near_cnt;
    enemy_center[2] /= (float)near_cnt;

    MsGetChrBtlPos((u16)toTarget.selectedId, cur_pos);
    if ((u16)toTarget.selectedId < 0x14) {
        dir[0] = enemy_center[0] - ally_center[0];
        dir[1] = enemy_center[1] - ally_center[1];
        dir[2] = enemy_center[2] - ally_center[2];
        start_id = 0x14;
        end_id = 0x1C;
        cnt = toTarget.enemyCount;
        __builtin_memcpy(bits, toTarget.enemyGroups, 32);
        for (i = 0; i < toTarget.enemyCount; i++) {
            for (j = 0x14; j < 0x1C; j++) {
                if ((toTarget.enemyGroups[i] >> j) & 1) {
                    float d;
                    MsGetChrBtlPos(j, tmp_pos);
                    tmp_pos[0] -= cur_pos[0];
                    tmp_pos[1] -= cur_pos[1];
                    tmp_pos[2] -= cur_pos[2];
                    d = (float)func_002E9290((double)(tmp_pos[0] * tmp_pos[0] + tmp_pos[1] * tmp_pos[1] + tmp_pos[2] * tmp_pos[2]));
                    if (i == 0) {
                        min_dist = d;
                    } else if (d < min_dist) {
                        min_dist = d;
                    }
                }
            }
        }
    } else {
        dir[0] = ally_center[0] - enemy_center[0];
        dir[1] = ally_center[1] - enemy_center[1];
        dir[2] = ally_center[2] - enemy_center[2];
        start_id = 0;
        end_id = 0x14;
        cnt = toTarget.allyCount;
        {
            typedef struct { u64 d[10]; } Copy80;
            *(Copy80 *)bits = *(Copy80 *)toTarget.allyGroups;
        }
        for (i = 0; i < toTarget.allyCount; i++) {
            for (j = 0; j < 0x14; j++) {
                if ((toTarget.allyGroups[i] >> j) & 1) {
                    float d;
                    MsGetChrBtlPos(j, tmp_pos);
                    tmp_pos[0] -= cur_pos[0];
                    tmp_pos[1] -= cur_pos[1];
                    tmp_pos[2] -= cur_pos[2];
                    d = (float)func_002E9290((double)(tmp_pos[0] * tmp_pos[0] + tmp_pos[1] * tmp_pos[1] + tmp_pos[2] * tmp_pos[2]));
                    if (i == 0) {
                        min_dist = d;
                    } else if (d < min_dist) {
                        min_dist = d;
                    }
                }
            }
        }
    }

    if ((double)min_dist < 1.0) {
        min_dist = 1.0f;
    }

    for (i = 0; i < cnt; i++) {
        for (j = start_id; j < end_id; j++) {
            if ((bits[i] >> j) & 1) {
                float dot, len_dir, len_v, cos_v, score;
                MsGetChrBtlPos(j, tmp_pos);
                tmp_pos[0] -= cur_pos[0];
                tmp_pos[1] -= cur_pos[1];
                tmp_pos[2] -= cur_pos[2];
                dot = dir[0] * tmp_pos[0] + dir[1] * tmp_pos[1] + dir[2] * tmp_pos[2];
                len_dir = (float)func_002E9290((double)(dir[0] * dir[0] + dir[1] * dir[1] + dir[2] * dir[2]));
                len_v = (float)func_002E9290((double)(tmp_pos[0] * tmp_pos[0] + tmp_pos[1] * tmp_pos[1] + tmp_pos[2] * tmp_pos[2]));
                if (len_dir == 0.0 || len_v == 0.0 || dot == 0.0) {
                    cos_v = 1.0f;
                } else {
                    cos_v = dot / (len_dir * len_v);
                }
                len_v /= min_dist;
                score = (float)(func_002E8B38((double)cos_v) * 180.0 / (double)3.1415927f) * len_v;
                if (i == 0) {
                    best_score = score;
                    best_idx = 0;
                } else if (score < best_score) {
                    best_score = score;
                    best_idx = (s16)i;
                }
            }
        }
    }
    return best_idx;
}


void TOBtlMemoryCursorPos(void)
{
    u16 cmd = D_003249C0[1].commandId;
    int i, j;

    if (cmd == 0xFFFE || cmd == 0xFFFF || cmd == 0x3002) {
        return;
    }
    for (i = 0; i <= D_00325020; i++) {
        D_006906B8[D_003252A4][i].isTarget = D_003249C0[i].isTarget;
        D_006906B8[D_003252A4][i].selectionCount = D_003249C0[i].selectionCount;
        for (j = 0; j < D_003249C0[i].selectionCount; j++) {
            D_006906B8[D_003252A4][i].selectedRows[j] = D_003249C0[i].selectedRows[j];
            D_006906B8[D_003252A4][i].selectedItems[j] = D_003249C0[i].selectedItems[j];
        }
        {
            BattleMenuWindow *src = &D_003249C0[i];
            D_006906B8[D_003252A4][i].commandId = src->commandId;
            D_006906B8[D_003252A4][i].targetMask = src->targetMask;
            D_006906B8[D_003252A4][i].targetSide = src->targetSide;
            D_006906B8[D_003252A4][i].targetMode = src->targetMode;
            D_006906B8[D_003252A4][i].cursor = src->cursor;
            D_006906B8[D_003252A4][i].top = src->top;
        }
    }
    D_006906A0[D_003252A4] = 1;
}

void TOBtlSetDefaultCursorPos(void)
{
    BattleMenuWindow *windows = D_003249C0;
    int found = 0;
    int i, j;

    if (windows[D_00325020].commandId != D_006906B8[D_003252A4][D_00325020].commandId) {
        return;
    }
    if (windows[D_00325020].isTarget == 0) {
        for (i = 0; i < windows[D_00325020].count; i++) {
            if (D_006906B8[D_003252A4][D_00325020].selectedItems[windows[D_00325020].selectionIndex] ==
                windows[D_00325020].items[i]) {
                found = 1;
                break;
            }
        }
        if (found == 1) {
            D_003249C0[D_00325020].isTarget = D_006906B8[D_003252A4][D_00325020].isTarget;
            D_003249C0[D_00325020].selectedRows[D_003249C0[D_00325020].selectionIndex] = i;
            D_003249C0[D_00325020].selectedItems[D_003249C0[D_00325020].selectionIndex] = D_006906B8[D_003252A4][D_00325020].selectedItems[D_003249C0[i].selectionIndex];
            D_003249C0[D_00325020].commandId = D_006906B8[D_003252A4][D_00325020].commandId;
            {
                BattleMenuWindow *cur = &D_003249C0[D_00325020];
                cur->top = (i / cur->cols) * cur->cols - cur->cols;
                if (cur->count < cur->cols * cur->rows) {
                    cur->top = 0;
                } else {
                    if (i < cur->cols) {
                        cur->top = 0;
                    }
                    if (i > ((cur->count + cur->cols - 1) / cur->cols) * cur->cols - cur->cols - 1) {
                        cur->top = ((cur->count + cur->cols - 1) / cur->cols) * cur->cols - cur->cols * cur->rows;
                    }
                }
            }
            {
                BattleMenuWindow *cur2 = &D_003249C0[D_00325020];
                cur2->cursor = i;
                cur2->targetMask = D_006906B8[D_003252A4][D_00325020].targetMask;
            }
        } else {
            D_003249C0[D_00325020].cursor = 0;
            D_003249C0[D_00325020].top = 0;
        }
    }
    if (D_003249C0[D_00325020].isTarget == 1) {
        if (D_006906B8[D_003252A4][D_00325020].targetMask != 0) {
            switch (D_006906B8[D_003252A4][D_00325020].targetMode) {
            case 0:
                if (D_006906B8[D_003252A4][D_00325020].targetSide == 0) {
                    for (i = 0; i < 0x14; i++) {
                        if (toTarget.allyGroups[i] == D_006906B8[D_003252A4][D_00325020].targetMask) {
                            toTarget.selectedMask = toTarget.allyGroups[i];
                            toTarget.cursor = i;
                            toTarget.side = 0;
                            for (j = 0; j < 0x14; j++) {
                                if ((toTarget.selectedMask >> j) & 1) {
                                    toTarget.selectedId = j;
                                }
                            }
                            toTarget.groupCount = toTarget.allyCount;
                            toTarget.activeGroups = toTarget.allyGroups;
                            break;
                        }
                    }
                } else {
                    for (i = 0; i < 8; i++) {
                        if (toTarget.enemyGroups[i] == D_006906B8[D_003252A4][D_00325020].targetMask) {
                            toTarget.selectedMask = toTarget.enemyGroups[i];
                            toTarget.side = 1;
                            toTarget.cursor = i;
                            for (j = 0x14; j < 0x1C; j++) {
                                if ((toTarget.selectedMask >> j) & 1) {
                                    toTarget.selectedId = j;
                                }
                            }
                            toTarget.groupCount = toTarget.enemyCount;
                            toTarget.activeGroups = toTarget.enemyGroups;
                            break;
                        }
                    }
                }
                break;
            case 2:
                if (D_006906B8[D_003252A4][D_00325020].targetSide == 0) {
                    toTarget.selectedMask = toTarget.allyGroups[0];
                    toTarget.groupCount = toTarget.allyCount;
                    toTarget.selectedId = 0xFF;
                    toTarget.activeGroups = toTarget.allyGroups;
                    toTarget.cursor = 0;
                    toTarget.side = 0;
                } else {
                    s32 b = toTarget.enemyGroups[0];
                    toTarget.side = 1;
                    toTarget.groupCount = toTarget.enemyCount;
                    toTarget.selectedMask = b;
                    toTarget.selectedId = 0xFF;
                    toTarget.activeGroups = toTarget.enemyGroups;
                    toTarget.cursor = 0;
                }
                break;
            case 1:
                if (D_006906B8[D_003252A4][D_00325020].targetSide == 0) {
                    for (i = 0; i < toTarget.allyCount; i++) {
                        if (D_006906B8[D_003252A4][D_00325020].targetMask & toTarget.allyGroups[i]) {
                            toTarget.cursor = i;
                            toTarget.groupCount = toTarget.allyCount;
                            toTarget.selectedMask = toTarget.allyGroups[i];
                            toTarget.selectedId = 0xFF;
                            toTarget.activeGroups = toTarget.allyGroups;
                            toTarget.side = 0;
                            break;
                        }
                    }
                } else {
                    for (i = 0; i < toTarget.enemyCount; i++) {
                        if (D_006906B8[D_003252A4][D_00325020].targetMask & toTarget.enemyGroups[i]) {
                            toTarget.side = 1;
                            toTarget.cursor = i;
                            toTarget.selectedMask = toTarget.enemyGroups[i];
                            toTarget.selectedId = 0xFF;
                            toTarget.activeGroups = toTarget.enemyGroups;
                            toTarget.groupCount = toTarget.enemyCount;
                            break;
                        }
                    }
                }
                break;
            }
        }
    }
}

void TOBtlResetCursorQueue(void)
{
    D_003249B8 = 0;
    func_002EF0D0(D_00692928, 0, 0x20);
}

void TOBtlDrawCursorQueue(void)
{
    int i;

    for (i = 0; i < D_003249B8; i++) {
        func_001FE7F8(D_00692928[i].h0, D_00692928[i].h4, D_00692928[i].h6);
    }
    D_003249B8 = 0;
}

void TOBtlAddCursorQueue(int a, s16 b, s16 c)
{
    if (D_003249B8 < 4) {
        D_00692928[D_003249B8].h0 = a;
        D_00692928[D_003249B8].h4 = b;
        D_00692928[D_003249B8].h6 = c;
        D_003249B8++;
    }
}

void TOBtlDrawDamageValue2(void)
{
    int sp;
    int i;

    func_002EF0D0(&sp, 0, 4);
    TOMkpSetEnvSubFont();
    for (i = 0; i < D_00692450; i++) {
        BattleDamageGlyph *base = D_00692050;
        BattleDamageGlyph *e = &base[i];

        if ((u32)e->code < 10) {
            TOMakePktBtlDamageNumRGBA(e->code, e->x, e->y, e->color.c[0], e->color.c[1], e->color.c[2], e->color.c[3]);
        } else if (e->code == 0x3D) {
            TOMakePktBtlIconA(0, e->x, e->y, e->color.c[3]);
        } else if (e->code == 0x3C) {
            TOMakePktBtlIconA(1, e->x, e->y, e->color.c[3]);
        } else if (e->code == 0x3B) {
            TOMakePktBtlIconA(2, e->x, e->y, e->color.c[3]);
        } else if (e->code == 0x3A) {
            TOMakePktBtlIconA(3, e->x, e->y, e->color.c[3]);
        }
    }
    D_00692450 = 0;
}

void TOBtlDrawChangeSeqAnm0(int p, int x, int y)
{
    TOMakePktSampleBlueWindowXY2(x, y, x + 0xA2, y + 0x2C);
    TOMkpShapeXY(p + 0x1B8, x + 2, y + 2);
    TOMkpEasyMesFontLCenter(TOBtlGetChrName(p), x + 0x61, y + 2);
    TOBtlDrawParamPlate(p, x + 2, y + 0x17);
}


void TOBtlDrawParamPlate(int id, int x, int y)
{
    s16 r0[4];
    u8 col[4];
    s16 p20[2];
    s16 p30[2];
    s16 p40[2];
    s16 p50[2];
    s16 p60[4];
    s16 p70[4];

    r0[0] = x;
    r0[1] = y;
    r0[2] = D_0032432C;
    r0[3] = D_0032432E;
    col[0] = D_00324330;
    col[1] = D_00324331;
    col[2] = D_00324332;
    col[3] = D_00324333;
    p20[0] = D_00324334 + x;
    p20[1] = D_00324336 + y;
    p30[0] = D_00324338 + x;
    p30[1] = D_0032433A + y;
    p40[0] = D_0032433C + x;
    p40[1] = D_0032433E + y;
    p50[0] = D_00324340 + x;
    p50[1] = D_00324342 + y;
    p60[0] = D_00324344 + x;
    p60[1] = D_00324346 + y;
    p60[2] = D_00324348;
    p60[3] = D_0032434A;
    p70[0] = D_00324350 + p60[0];
    p70[1] = D_00324352 + p60[1];
    p70[2] = D_00324354;
    p70[3] = D_00324356;

    TOMakePktBoxXYWHRGBA(r0[0], r0[1], r0[2], r0[3], col[0], col[1], col[2], col[3]);
    TOMkpShapeXY(0xE9, p20[0], p20[1]);
    TOMkpValueFontMClutRight(TOBtlGetChrHP(id), p30[0], p30[1], TOBtlGetChrParamFontColor(TOBtlGetChrHP(id), TOBtlGetChrHPmax(id)));
    TOMkpShapeXY(0xEA, p40[0], p40[1]);
    TOMkpValueFontMClutRight(TOBtlGetChrMP(id), p50[0], p50[1], 0);
    TOBtlDrawLimitGauge(id, p60[0], p60[1]);
}

s32 TOBtlGetChrHP(int id)
{
    return MsGetRamChrHP(id);
}

s32 TOBtlGetChrMP(int id)
{
    return MsGetRamChrMP(id);
}

s32 TOBtlGetChrHPmax(int id)
{
    return MsGetRamChrHPmax(id);
}

s32 TOBtlGetChrMPmax(int id)
{
    return MsGetRamChrMPmax(id);
}

u8 *TOBtlGetChrName(int a)
{
    return TOGetSaveChrName(a);
}

s32 TOBtlGetChrParamFontColor(int hp, int maxHp) {
    switch (MsCalcWeakLevel(hp, maxHp)) {
    case 0:
        return 0;
    case 1:
    case 2:
        return 2;
    case 3:
        return 0x53;
    default:
        return 0;
    }
}
