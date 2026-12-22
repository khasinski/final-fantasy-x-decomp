/* tu_201 0x1d48d0-0x1d8078: low; ~Ms (config/tu_map.tsv) */
#include "common.h"
#include "ffx/battle_excel.h"
#include "ffx/battle_tables.h"
#include "ffx/battle_number_event.h"
#include "ffx/battle_core_ext.h"

void msMoveReset(BtlChr *c)
{
    c->fC4 = 1;
    c->fC2 = 0x100;
}

void MsMotionSpeedSetNormal(BtlChr *c)
{
    c->fC4 = 0;
    c->fC2 = 0x100;
}

void MsTurnMoveVector(int id, BtlChr *c, float *pos, float angle) {
    float sp0[4];
    float sp10[4];
    float a1;
    float a2;
    u8 saved;
    float x, z;
    float s, cs;

    func_001B6790(id, sp0);
    MsVectorRect2Polar(pos, 0, &a1, 0, 0);
    saved = c->params.f394;
    c->params.f394 = 0xFF;
    MsGetChrBtlPos(id, sp10);
    c->params.f394 = saved;
    MsVectorRect2Polar(sp10, pos, &a2, 0, 0);
    a2 = MsNearRag(a1, a2);
    if (func_002EC198(func_002ED038(a2 - a1), 0) < 0) {
        angle = -angle;
    }
    x = pos[0];
    z = pos[2];
    s = func_002E89C0(angle);
    cs = func_002E8648(angle);
    pos[0] = cs * x - s * z;
    pos[2] = s * x + cs * z;
}

void MsActionInit(void) {
    ZanmatoSep = -1;
}

extern void MsAtelRequestAdd(int, int, int, int);
extern int MsAtelRequestExe(int, int, int, int, Actor *, int *);
extern int MsAtelParseSysTag(int, int, int);

int MsActionRequest(int id_in, int a1, int a2, int a3, int a4, BattleCommand *a5)
{
    u8 id = id_in;
    BtlChr *c = MsGetChr(id);
    int ret;

    if (a1 != 0xFF) {
        c->actionSourceId = a1;
    }
    ZanmatoSep = a4;
    MsActionRequestSet(id);

    if (MsGetRamChrMonster(id) != 0) {
        MsAtelRequestInit();
        MsAtelRequestAdd(3, id, 0x3D, a2);
        ret = MsAtelRequestExe(3, id, 0x3D, 1, 0, 0);
        if (ret >= 0) {
            MsAtelParseSysTag(3, id, 0x3D);
        }
    } else {
        int tag = -1;
        if (a3 != 0) {
            switch (id) {
                case 0xE:
                    tag = 0x25;
                    break;
                case 0xF:
                    tag = 0x26;
                    break;
                case 0x10:
                    tag = 0x27;
                    break;
                case 0x11:
                    tag = 0x28;
                    break;
            }
        }
        MsAtelRequestInit();
        if (tag < 0) {
            tag = id + 0x29;
            MsAtelRequestAdd(2, 1, tag, a2);
            ret = MsAtelRequestExe(2, 1, tag, 1, 0, 0);
            if (ret >= 0) {
                MsAtelParseSysTag(2, 1, tag);
            }
        } else {
            MsAtelRequestAdd(2, 1, tag, a2);
            MsAtelRequestAdd(2, 0, tag, a2);
            ret = MsAtelRequestExe(2, 0, tag, 1, 0, 0);
            if (ret >= 0) {
                MsAtelParseSysTag(2, 0, tag);
            }
        }
    }

    if (g_MsActionRequestCommand.actionCount != 0 && (u32)a4 < 2) {
        if (a5 != 0) {
            g_MsActionRequestCommand.f4 = a5->f4;
            *a5 = g_MsActionRequestCommand;
        } else if (a4 == 0) {
            MsSetBtlCommand(&g_MsActionRequestCommand, 0, 0);
        } else {
            BtlChr *chr = 0;
            if (a1 != 0xFF && g_MsActionRequestForceInsert == 0) {
                chr = MsGetChr(a1);
                if (chr != 0 && chr->activeCommandSub == 0) {
                    if (MsCheckCommandCue(id, 1) != 0) {
                        chr = 0;
                    }
                }
            }
            if (chr == 0) {
                MsInsertBtlCommand(&g_MsActionRequestCommand, g_MsActionRequestSlot, a4, a1);
            }
        }
    }

    if (a2 < 9) {
        MsSetVoiceCheck(id, a2, 1, 0, 0);
    }
    ZanmatoSep = -1;
    return ret;
}

int MsActionTarget(int mask, int v, int unused2, int unused3, int w, int mode) {
    int n = 0;
    int i;
    for (i = 0; i < 0x1F; i++) {
        if ((mask >> i) & 1) {
            MsGetChr(i)->actionSourceId = v;
            if (mode != 1 || MsCheckCommandCue(i, 1) != 0) {
                if (MsActionRequest(i, v, w, 0, mode, 0) == 0) n++;
            }
        }
    }
    return n;
}

int MsActionRequestSet(int a) {
    if (ZanmatoSep != -1) {
        MsStructClear(&g_MsActionRequestCommand, sizeof(g_MsActionRequestCommand));
        g_MsActionRequestCommand.id = a;
        g_MsActionRequestSlot = 0;
        g_MsActionRequestForceInsert = 0;
        return 0;
    }
    return -1;
}

int MsSetChrTarget(int id, int mask);
void *MsGetReelEntry(u32 i);

int MsActCommandAdd(int id, int cmd, int mask, int d, int e) {
    int res = -1;
    if (ZanmatoSep != -1) {
        if (id == g_MsActionRequestCommand.id && g_MsActionRequestCommand.actionCount < 4) {
            BattleAction *sub = &g_MsActionRequestCommand.actions[g_MsActionRequestCommand.actionCount];
            BattleActionData *cmd_obj;
            int valid_mask;
            int i;
            int allow_dead;

            sub->commandIds[0] = cmd;
            sub->commandIds[1] = 0;
            cmd_obj = MsGetCommand(id, 0, -1, sub, 0);
            if (cmd_obj != 0) {
                if (e >= 0) {
                    g_MsActionRequestSlot = e;
                }
                valid_mask = 0;
                allow_dead = (cmd_obj->targeting >> 6) & 1;
                for (i = 0; i < 0x1F; i++) {
                    BtlChr *c = MsGetChr(i);
                    if ((mask >> i) & 1) {
                        if ((c->condition.bytes.death == 0) ? (c->participation.bytes.active != 0) : (allow_dead != 0)) {
                            valid_mask |= 1 << i;
                        }
                    }
                }
                sub->targets = valid_mask;
                if (valid_mask != 0) {
                    MsSetChrTarget(id, valid_mask);
                    res = 0;
                    g_MsActionRequestForceInsert = d;
                    g_MsActionRequestCommand.actionCount++;
                }
            }
        }
    }
    return res;
}

typedef struct {
    u16 h0;
    u16 h2;
} Ev3074;

int MsActReCommand(int id) {
    int sp0 = 0;
    if (ZanmatoSep != -1) {
        BattleCommand *e = MsGetChrCommand(MsGetChr(MsGetChr(id)->actionSourceId)->f0C);
        int idx;
        MsGetCommand(id, 0, -1, &e->actions[e->actionIndex], &sp0);
        idx = -1;
        switch (sp0) {
        case 0x3074:
            idx = 0;
            break;
        case 0x3075:
            idx = 1;
            break;
        case 0x3076:
            idx = 2;
            break;
        case 0x3077:
            idx = 3;
            break;
        }
        if (idx >= 0) {
            Ev3074 *ev = MsGetReelEntry(idx);
            if (ev != 0 && ev->h2 != 0) {
                sp0 = ev->h2;
            }
        }
    }
    return sp0;
}

int MsActChangeCommand(int id, int h, int targets) {
    if (ZanmatoSep != -1) {
        BtlChr *c = MsGetChr(MsGetChr(id)->actionSourceId);
        if (c->fAB0 != 3) {
            BattleCommand *e = MsGetChrCommand2(c->f0C);
            if (e != 0) {
                e->actions[e->actionIndex].commandIds[0] = h;
                e->actions[e->actionIndex].commandIds[1] = 0xFF;
                e->actions[e->actionIndex].targets = targets;
            }
        }
    }
    return 0;
}

int MsChrAddExtraCommand(int id, int a, int b, int c) {
    int count = 0;
    int i, j;
    int mask = MsGetChrBit(id, b, 0, 1);

    if (c < 0) {
        c = 0;
    }
    if (c >= 8) {
        c = 7;
    }
    for (i = 0; i < 0x1F; i++) {
        if ((mask >> i) & 1) {
            BtlChr *chr = MsGetChr(i);
            int idx = chr->params.extraCommandCount;
            if (idx < 4) {
                chr->params.extraCommands[idx] = a;
                chr->params.extraCommandPositions[idx] = c;
                chr->params.extraCommandCount++;
                for (j = 7; c < j; j--) {
                    btl_ply_win[i].left[j] = btl_ply_win[i].left[j - 1];
                }
                btl_ply_win[i].left[c] = a;
                count++;
            }
        }
    }
    return count;
}

int MsChrDelExtraCommand(int id, int a, int b) {
    int count = 0;
    int i, j, k, m;
    int mask = MsGetChrBit(id, b, 0, 1);

    for (i = 0; i < 0x1F; i++) {
        if ((mask >> i) & 1) {
            BtlChr *chr = MsGetChr(i);
            for (j = 0; j < 4; j++) {
                if (chr->params.extraCommands[j] == a) {
                    for (k = j; k < 3; k++) {
                        chr->params.extraCommands[k] = chr->params.extraCommands[k + 1];
                    }
                    chr->params.extraCommands[k] = 0xFF;
                    chr->params.extraCommandCount--;
                    for (m = 0; m < 8; m++) {
                        if (btl_ply_win[i].left[m] == a) {
                            for (k = m; k < 7; k++) {
                                btl_ply_win[i].left[k] = btl_ply_win[i].left[k + 1];
                            }
                            btl_ply_win[i].left[k] = 0xFF;
                            break;
                        }
                    }
                    break;
                }
            }
            count++;
        }
    }
    return count;
}

int MsActTargetSearch(int a, int b, int c, int d, int e, int f, int g, int *out) {
    int sp0;
    int mask;
    int inv;
    int res_mask;
    int count;
    int best_chr;
    int best_val;
    int i;

    if (g != 0) {
        mask = b;
    } else {
        mask = MsGetChrBit(a, b, 0, 1);
    }
    inv = f & 0x80;
    res_mask = 0;
    count = 0;
    best_chr = 0xFF;
    best_val = 0;
    f &= 0x7F;
    for (i = 0; i < 0x1F; i++) {
        if ((mask >> i) & 1) {
            if (MsGetChrStatInfo(a, c, i, &sp0) != 0) {
                if (inv == 0) {
                    goto found; /* DEBT(GOTO): preserve ee-gcc CFG */
                }
                continue;
            } else if (inv == 0) {
                continue;
            }
        found:
            if (best_chr == 0xFF || f == 0) {
                    best_chr = i;
                    best_val = sp0;
                    res_mask |= 1 << best_chr;
                    count++;
                } else if (best_val == sp0) {
                    res_mask |= 1 << i;
                    count++;
                } else if ((f == 2 && sp0 < best_val) || (f == 1 && best_val < sp0)) {
                    best_chr = i;
                    best_val = sp0;
                    res_mask = 1 << best_chr;
                    count = 1;
                }
        }
    }
    if (count >= 2) {
        if (out != 0) {
            sp0 = brnd(e) % count;
            count = 0;
            for (i = 0; i < 0x1F; i++) {
                if ((res_mask >> i) & 1) {
                    if (sp0 == count) {
                        best_chr = i;
                        break;
                    }
                    count++;
                }
            }
        }
    }
    if (out != 0) {
        *out = best_chr;
    }
    return res_mask;
}

u32 Battle_ChrMoveFlags(BtlChr *c)
{
    u32 flags = c->flags;

    if (c->fBB != 0) {
        flags |= 8;
    }
    return flags;
}

float func_001D57A8(BtlChr *c) {
    float f = c->f17C;
    if (c->fBB != 0) {
        f += f;
    }
    return f;
}

extern s8 g_BtlStatInvert1B;
extern s8 g_BtlDebugNoCost;
extern int msCheckSameTarget(int, BtlChr *, int);
extern int MsGetChrVigor(int);

int MsGetChrStatInfo(int a0, int stat, int a2, int *out) {
    int sum = 0;
    int cnt = 0;
    int mask = MsGetChrBit(a0, a2, 0, 1);
    int i;
    for (i = 0; i < 0x1F; i++) {
        if ((mask >> i) & 1) {
            BtlChr *c = MsGetChr(i);
            BtlItemSlot *sub = c->items;
            switch (stat) {
            case 0:
                sum += MsGetRamChrHP(i); cnt++;
                break;
            case 1:
                sum += MsGetRamChrMP(i); cnt++;
                break;
            case 2:
                sum += MsGetRamChrHPmax(i); cnt++;
                break;
            case 3:
                sum += MsGetRamChrMPmax(i); cnt++;
                break;
            case 4:
                if (MsGetChrStatDeath(i) == 0) sum++;
                break;
            case 5:
                if (MsGetChrStatPoison(i) == 1) sum++;
                break;
            case 6:
                if (MsGetChrStatStone(i) == 1) sum++;
                break;
            case 7:
                if (MsGetChrStatZombie(i) == 1) sum++;
                break;
            case 8:
                sum += func_001B6620(i); cnt++;
                break;
            case 21:
                if (c->participation.bytes.active != 0) sum++;
                break;
            case 22:
                if (c->params.flags250 & 1) sum++;
                break;
            case 23:
                if ((c->params.flags250 >> 1) & 1) sum++;
                break;
            case 24:
                if ((c->params.flags250 >> 2) & 1) sum++;
                break;
            case 25:
                if (MsGetRamChrMonster(i) != 0) sum++;
                break;
            case 26:
                if (c->f1C5 != 0) sum++;
                break;
            case 27:
                if (g_BtlStatInvert1B == 0) { if ((s8)c->fAAC != 0) sum++; } else { if ((s8)c->fAAC == 0) sum++; }
                break;
            case 9:
                sum += c->params.strength; cnt++;
                break;
            case 10:
                sum += c->params.defense; cnt++;
                break;
            case 11:
                sum += c->params.magic; cnt++;
                break;
            case 12:
                sum += c->params.magicDefense; cnt++;
                break;
            case 13:
                sum += c->params.agility; cnt++;
                break;
            case 14:
                sum += c->params.luck; cnt++;
                break;
            case 15:
                sum += c->params.evasion; cnt++;
                break;
            case 16:
                sum += c->params.accuracy; cnt++;
                break;
            case 17:
                sum += c->params.f27A; cnt++;
                break;
            case 18:
                sum += c->params.f27B; cnt++;
                break;
            case 19:
                sum += c->params.overdrive; cnt++;
                break;
            case 20:
                sum += c->params.maxOverdrive; cnt++;
                break;
            case 28:
                sum += c->battlePosition.formation; cnt++;
                break;
            case 29:
                sum += c->battlePosition.index; cnt++;
                break;
            case 30:
                sum += c->f1BF;
                break;
            case 31:
                sum += (s8)c->f1C4; cnt++;
                break;
            case 32:
                sum += c->params.flags278 & 1;
                break;
            case 33:
                sum += (c->params.flags278 >> 1) & 1;
                break;
            case 34:
                sum += (c->params.flags278 >> 2) & 1;
                break;
            case 35:
                sum += (c->params.flags278 >> 3) & 1;
                break;
            case 36:
                sum += (c->params.flags278 >> 4) & 1;
                break;
            case 37:
                sum += (c->params.statusFlags >> 4) & 1;
                break;
            case 38:
                sum += (c->params.statusFlags >> 5) & 1;
                break;
            case 39:
                sum += (c->params.statusFlags >> 6) & 1;
                break;
            case 40:
                sum += (c->params.statusFlags >> 7) & 1;
                break;
            case 41:
                sum += (c->params.statusFlags >> 8) & 1;
                break;
            case 42:
                sum += (c->params.statusFlags >> 9) & 1;
                break;
            case 43:
                sum += (c->params.statusFlags >> 10) & 1;
                break;
            case 44:
                sum += (c->params.statusFlags >> 11) & 1;
                break;
            case 45:
                if (c->params.statusTurns[BTL_SLEEP] != 0) sum++;
                break;
            case 46:
                if (c->params.statusTurns[BTL_SILENCE] != 0) sum++;
                break;
            case 47:
                if (c->params.statusTurns[BTL_DARKNESS] != 0) sum++;
                break;
            case 48:
                if (c->params.statusTurns[BTL_SHELL] != 0) sum++;
                break;
            case 49:
                if (c->params.statusTurns[BTL_PROTECT] != 0) sum++;
                break;
            case 50:
                if (c->params.statusTurns[BTL_REFLECT] != 0) sum++;
                break;
            case 51:
                if (c->params.statusTurns[BTL_NUL_ELEMENT_08] != 0) sum++;
                break;
            case 52:
                if (c->params.statusTurns[BTL_NUL_ELEMENT_01] != 0) sum++;
                break;
            case 53:
                if (c->params.statusTurns[BTL_NUL_ELEMENT_04] != 0) sum++;
                break;
            case 54:
                if (c->params.statusTurns[BTL_NUL_ELEMENT_02] != 0) sum++;
                break;
            case 55:
                if (c->params.statusTurns[BTL_REGEN] != 0) sum++;
                break;
            case 56:
                if (c->params.statusTurns[BTL_HASTE] != 0) sum++;
                break;
            case 57:
                if (c->params.statusTurns[BTL_SLOW] != 0) sum++;
                break;
            case 58:
                sum += c->params.abilityFlags[0] & 1;
                break;
            case 59:
                sum += (c->params.abilityFlags[0] >> 1) & 1;
                break;
            case 60:
                sum += (c->params.abilityFlags[0] >> 2) & 1;
                break;
            case 61:
                sum += (c->params.abilityFlags[0] >> 3) & 1;
                break;
            case 62:
                sum += (c->params.abilityFlags[0] >> 4) & 1;
                break;
            case 63:
                sum += (c->params.abilityFlags[0] >> 7) & 1;
                break;
            case 66:
                sum += (c->params.abilityFlags[0] >> 6) & 1;
                break;
            case 67:
                sum += (c->params.abilityFlags[0] >> 5) & 1;
                break;
            case 68:
                sum += (c->params.abilityFlags[0] >> 9) & 1;
                break;
            case 69:
                sum += (c->params.abilityFlags[0] >> 10) & 1;
                break;
            case 70:
                sum += (c->params.abilityFlags[0] >> 11) & 1;
                break;
            case 71:
                sum += (c->params.abilityFlags[0] >> 12) & 1;
                break;
            case 74:
                sum += (c->params.abilityFlags[0] >> 13) & 1;
                break;
            case 76:
                sum += c->params.abilityFlags[1] >> 15;
                break;
            case 77:
                sum += c->params.abilityFlags[2] & 1;
                break;
            case 78:
                sum += (c->params.abilityFlags[2] >> 1) & 1;
                break;
            case 79:
                sum += c->fB5; cnt++;
                break;
            case 80:
                sum += c->fA9D;
                break;
            case 81:
                sum += c->fA96;
                break;
            case 82:
                sum += c->fA99;
                break;
            case 83:
                sum += c->fA97;
                break;
            case 84:
                sum += c->f16[0];
                break;
            case 85:
                sum += c->savedPosition.formation;
                break;
            case 86:
                sum += c->savedPosition.index;
                break;
            case 87:
                if (c->chr != 0) sum += Ch_EffectGetEffectLevel(c->chr);
                break;
            case 88:
                sum += c->f24;
                break;
            case 89:
                sum += c->fE2;
                break;
            case 90:
                sum += c->moveTargetId;
                break;
            case 91:
                sum += c->fE0;
                break;
            case 93:
                sum += c->fD2;
                break;
            case 94:
                sum += c->fFE;
                break;
            case 95:
                sum += c->f1C8;
                break;
            case 96:
                sum += c->f1CD;
                break;
            case 97:
                sum += (s8)c->f1CE;
                break;
            case 98:
                sum += c->params.f29A & 0x1;
                break;
            case 99:
                sum += (c->params.f29A >> 1) & 1;
                break;
            case 100:
                sum += (c->params.f29A >> 2) & 1;
                break;
            case 101:
                sum += (c->params.f29A >> 3) & 1;
                break;
            case 102:
                sum += (c->params.f29A >> 4) & 1;
                break;
            case 103:
                sum += c->params.f29B & 0x1;
                break;
            case 104:
                sum += (c->params.f29B >> 1) & 1;
                break;
            case 105:
                sum += (c->params.f29B >> 2) & 1;
                break;
            case 106:
                sum += (c->params.f29B >> 3) & 1;
                break;
            case 107:
                sum += (c->params.f29B >> 4) & 1;
                break;
            case 108:
                sum += c->params.f29C & 0x1;
                break;
            case 109:
                sum += (c->params.f29C >> 1) & 1;
                break;
            case 110:
                sum += (c->params.f29C >> 2) & 1;
                break;
            case 111:
                sum += (c->params.f29C >> 3) & 1;
                break;
            case 112:
                sum += (c->params.f29C >> 4) & 1;
                break;
            case 113:
                sum += c->params.f29D & 0x1;
                break;
            case 114:
                sum += (c->params.f29D >> 1) & 1;
                break;
            case 115:
                sum += (c->params.f29D >> 2) & 1;
                break;
            case 116:
                sum += (c->params.f29D >> 3) & 1;
                break;
            case 117:
                sum += (c->params.f29D >> 4) & 1;
                break;
            case 118:
                sum += c->fE6;
                break;
            case 119:
                sum += c->hitReactionFlags & 0x1;
                break;
            case 120:
                sum += c->hitReactionFlags & 0x2;
                break;
            case 121:
                sum += c->fAAB;
                break;
            case 122:
                sum += c->f108;
                break;
            case 123:
                sum += c->fCA;
                break;
            case 124:
                sum += c->moveCount; cnt++;
                break;
            case 125:
                sum += c->fDE;
                break;
            case 126:
                sum += c->fDF;
                break;
            case 127:
                sum += c->f2D;
                break;
            case 128:
                sum += c->fACC;
                break;
            case 129:
                if (sub != 0) sum += sub->stealItems[0];
                break;
            case 130:
                if (sub != 0) sum += sub->stealQuantities[0];
                break;
            case 131:
                if (sub != 0) sum += sub->stealItems[1];
                break;
            case 132:
                if (sub != 0) sum += sub->stealQuantities[1];
                break;
            case 133:
                sum += (s8)c->f111;
                break;
            case 134:
                sum += c->fFD;
                break;
            case 135:
                sum += c->fAB9;
                break;
            case 136:
                sum += c->params.f3D9;
                break;
            case 137:
                sum += c->params.f3D8;
                break;
            case 138:
                if (sub != 0) sum += sub->dropRates[0];
                break;
            case 139:
                if (sub != 0) sum += sub->dropRates[1];
                break;
            case 140:
                if (sub != 0) sum += sub->equipmentRate;
                break;
            case 141:
                if (sub != 0) sum += sub->stealRate;
                break;
            case 142:
                sum += c->fA92;
                break;
            case 143:
                sum += c->params.statusFlags2 & 1;
                break;
            case 144:
                sum += (c->params.statusFlags2 >> 1) & 1;
                break;
            case 145:
                sum += (c->params.statusFlags2 >> 2) & 1;
                break;
            case 146:
                sum += (c->params.statusFlags2 >> 3) & 1;
                break;
            case 147:
                sum += (c->params.statusFlags2 >> 4) & 1;
                break;
            case 148:
                sum += (c->params.statusFlags2 >> 5) & 1;
                break;
            case 149:
                sum += (c->params.statusFlags2 >> 6) & 1;
                break;
            case 150:
                sum += (c->params.statusFlags2 >> 7) & 1;
                break;
            case 151:
                sum += (c->params.statusFlags2 >> 8) & 1;
                break;
            case 152:
                sum += (c->params.statusFlags2 >> 9) & 1;
                break;
            case 153:
                sum += (c->params.statusFlags2 >> 10) & 1;
                break;
            case 154:
                sum += (c->params.statusFlags2 >> 11) & 1;
                break;
            case 155:
                sum += (c->params.statusFlags2 >> 12) & 1;
                break;
            case 156:
                sum += (c->params.statusFlags2 >> 13) & 1;
                break;
            case 157:
                sum += (c->params.statusFlags2 >> 14) & 1;
                break;
            case 158:
                sum += Battle_ChrMoveFlags(c);
                break;
            case 159:
                sum += c->params.doomDuration;
                break;
            case 160:
                sum += c->params.doomCount;
                break;
            case 161:
                sum += c->f10E;
                break;
            case 162:
                sum += c->fDC;
                break;
            case 163:
                sum += c->fDD;
                break;
            case 164:
                sum += c->fDB;
                break;
            case 165:
                sum += c->fF3;
                break;
            case 166:
                sum += c->f9F4;
                break;
            case 167:
                sum += c->f9F8;
                break;
            case 168:
                sum += c->f9FC;
                break;
            case 169:
                sum += c->fE3;
                break;
            case 170:
                sum += c->fACE;
                break;
            case 171:
                sum += c->fE5;
                break;
            case 172:
                sum += c->fA93;
                break;
            case 173:
                sum += c->condition.bytes.escaped;
                break;
            case 174:
                sum += (s8)((u8)c->f16[1] ^ 1);
                break;
            case 175:
                sum += c->params.statusResist[0];
                break;
            case 178:
                sum += c->params.statusResist[3];
                break;
            case 177:
                sum += c->params.statusResist[2];
                break;
            case 176:
                sum += c->params.statusResist[1];
                break;
            case 179:
                sum += c->params.statusResist[4];
                break;
            case 180:
                sum += c->params.statusResist[5];
                break;
            case 181:
                sum += c->params.statusResist[6];
                break;
            case 182:
                sum += c->params.statusResist[7];
                break;
            case 183:
                sum += c->params.statusResist[8];
                break;
            case 184:
                sum += c->params.statusResist[9];
                break;
            case 185:
                sum += c->params.statusResist[10];
                break;
            case 186:
                sum += c->params.statusResist[11];
                break;
            case 187:
                sum += c->params.statusResist[12];
                break;
            case 188:
                sum += c->params.statusResist[13];
                break;
            case 189:
                sum += c->params.statusResist[14];
                break;
            case 190:
                sum += c->params.statusResist[15];
                break;
            case 191:
                sum += c->params.statusResist[16];
                break;
            case 192:
                sum += c->params.statusResist[17];
                break;
            case 193:
                sum += c->params.statusResist[18];
                break;
            case 194:
                sum += c->params.statusResist[19];
                break;
            case 195:
                sum += c->params.statusResist[20];
                break;
            case 196:
                sum += c->params.statusResist[21];
                break;
            case 197:
                sum += c->params.statusResist[22];
                break;
            case 198:
                sum += c->params.statusResist[23];
                break;
            case 199:
                sum += c->params.statusResist[24];
                break;
            case 200:
                sum += c->params.f31A & 1;
                break;
            case 201:
                sum += (c->params.f31A >> 1) & 1;
                break;
            case 202:
                sum += (c->params.f31A >> 2) & 1;
                break;
            case 203:
                sum += (c->params.f31A >> 3) & 1;
                break;
            case 204:
                sum += (c->params.f31A >> 4) & 1;
                break;
            case 205:
                sum += (c->params.f31A >> 5) & 1;
                break;
            case 206:
                sum += (c->params.f31A >> 6) & 1;
                break;
            case 207:
                sum += (c->params.f31A >> 7) & 1;
                break;
            case 208:
                sum += (c->params.f31A >> 9) & 1;
                break;
            case 209:
                sum += (c->params.f31A >> 8) & 1;
                break;
            case 210:
                sum += (c->params.f31A >> 10) & 1;
                break;
            case 211:
                sum += (c->params.f31A >> 11) & 1;
                break;
            case 212:
                sum += (c->params.f31A >> 12) & 1;
                break;
            case 213:
                sum += (c->params.f31A >> 13) & 1;
                break;
            case 214:
                sum += (c->params.f31A >> 14) & 1;
                break;
            case 215:
                sum += c->fA98;
                break;
            case 216:
                sum += c->f16[3];
                break;
            case 217:
                sum += (s8)c->f1B;
                break;
            case 218:
                { int v = c->f170; if (c->fC0 != 0) v = (v << 8) / c->fC0; sum += v; }
                break;
            case 219:
                { int v = c->f172; if (c->fC0 != 0) v = (v << 8) / c->fC0; sum += v; }
                break;
            case 220:
                sum += c->fFB;
                break;
            case 221:
                sum += MsGetChrVigor(i);
                break;
            case 222:
                sum += c->f23;
                break;
            case 223:
                if (MsGetChrStatDeath(i) == 0 && MsGetChrStatStone(i) == 0) sum++;
                break;
            case 224:
                sum += c->f106;
                break;
            case 225:
                sum += c->fA9A;
                break;
            case 226:
                sum += c->fAD0;
                break;
            case 227:
                sum += c->fAD1;
                break;
            case 228:
                sum += c->f178;
                break;
            case 229:
                sum += c->fC8;
                break;
            case 230:
                sum += c->f179;
                break;
            case 231:
                sum += c->f17A;
                break;
            case 232:
                sum += c->params.f31C;
                break;
            case 233:
                sum += c->fE4;
                break;
            case 234:
                sum += c->f17B;
                break;
            case 235:
                sum += c->infoIndex;
                break;
            case 236:
                sum += c->detailIndex;
                break;
            case 237:
                sum += c->f16[2];
                break;
            case 238:
                sum += c->f21;
                break;
            case 239:
                sum += c->f22;
                break;
            case 240:
                sum += (c->params.flags278 >> 8) & 1;
                break;
            case 241:
                sum += c->f26[0];
                break;
            case 242:
                if (MsGetChrStatDeath(i) == 1) sum++;
                break;
            case 243:
                if (MsGetChrStatDeath(i) == 1 || MsGetChrStatStone(i) == 1) sum++;
                break;
            case 244:
                if (MsCheckBtlPos(i, c, c->f34) != 0) sum++;
                break;
            case 245:
                sum += (s8)c->fFC;
                break;
            case 246:
                sum += c->params.f39B;
                break;
            case 247:
                sum += c->f10A;
                break;
            case 248:
                if (c->participation.bytes.active != 0 && MsGetChrStatDeath(i) == 0 && MsGetChrStatStone(i) == 0 && *(u16 *)&c->params.statusTurns[BTL_SLEEP] == 0) sum++;
                break;
            case 249:
                if (c->participation.bytes.active != 0 && MsGetChrStatDeath(i) == 0 && MsGetChrStatStone(i) == 0 && *(u16 *)&c->params.statusTurns[BTL_SLEEP] == 0 && ((c->params.statusFlags >> 8) & 1) == 0 && ((c->params.statusFlags >> 9) & 1) == 0) sum++;
                break;
            case 250:
                sum += c->f10B;
                break;
            case 251:
                sum += c->fC0;
                break;
            case 252:
                sum += c->fC5;
                break;
            case 253:
                sum += c->f174;
                break;
            case 254:
                if (c->participation.bytes.active != 0 && MsGetChrStatDeath(i) == 0 && MsGetChrStatStone(i) == 0 && *(u16 *)&c->params.statusTurns[BTL_SLEEP] == 0 && ((c->params.statusFlags >> 8) & 1) == 0 && ((c->params.statusFlags >> 9) & 1) == 0 && MsGetChrVigor(i) != 0) sum++;
                break;
            case 255:
                sum += MsAutoCommandStatusCheck(c, 0, 0, 1);
                break;
            case 256:
                sum += c->params.f28B;
                break;
            case 257:
                sum += c->params.f284;
                break;
            case 258:
                sum += c->params.f38E;
                break;
            case 259:
                sum += c->params.f283;
                break;
            case 260:
                sum += c->fADA;
                break;
            case 261:
                sum += (int)(c->f1A8 * 100.0f);
                break;
            case 262:
                sum += c->params.f391;
                break;
            case 263:
                sum += (c->params.flags278 >> 7) & 1;
                break;
            case 264:
                sum += (c->params.flags278 >> 6) & 1;
                break;
            case 265:
                sum += (c->params.flags278 >> 5) & 1;
                break;
            case 266:
                if (sub != 0) sum += sub->learnCommand;
                break;
            case 267:
                sum += (c->params.flags278 >> 9) & 1;
                break;
            case 268:
                sum += c->params.overkillThreshold;
                break;
            case 269:
                sum += c->fC9;
                break;
            case 270:
                sum += (int)MsGetChrCamWidth(i) * 100;
                break;
            case 271:
                sum += (int)MsGetChrCamHeight(i) * 100;
                break;
            case 272:
                sum += (int)MsGetChrHeight(i) * 100;
                break;
            case 273:
                sum += MsGetYoujinbouCom();
                break;
            case 274:
                sum += g_BtlGilAmount;
                break;
            case 275:
                if (sub != 0 && sum < sub->b112) sum = sub->b112;
                break;
            case 276:
                sum += c->params.actionsTaken;
                break;
            case 277:
                sum += c->params.f3A0;
                break;
            case 278:
                sum += c->savedMoveCount;
                break;
            case 279:
                sum += c->params.f3A1;
                break;
            case 280:
                sum += c->params.overdrive; cnt++;
                break;
            case 281:
                if ((u32)c->params.currentHp < ((u32)c->params.maxHp >> 1)) sum++;
                break;
            case 282:
                if ((u32)(i - 0xF) < 3 && (c->params.overdrive >= c->params.maxOverdrive || g_BtlDebugNoCost != 0) && c->condition.bytes.death == 0 && ((c->params.statusFlags2 >> 10) & 1) == 0 && MsAutoCommandStatusCheck(c, 1, 1, 1) != 0) sum++;
                break;
            case 283:
                if ((u32)c->params.currentHp >= (u32)c->params.maxHp) sum++;
                break;
            case 284:
                if ((u32)c->params.currentMp >= (u32)c->params.maxMp) sum++;
                break;
            case 285:
                if (c->params.statusTurns[BTL_NUL_ELEMENT_08] != 0 && c->params.statusTurns[BTL_NUL_ELEMENT_01] != 0 && c->params.statusTurns[BTL_NUL_ELEMENT_04] != 0 && c->params.statusTurns[BTL_NUL_ELEMENT_02] != 0) sum++;
                break;
            case 286:
                if (c->params.statusTurns[BTL_SHELL] != 0 || c->params.statusTurns[BTL_REFLECT] != 0) sum++;
                break;
            case 287:
                if (*(u16 *)&c->params.statusTurns[BTL_PROTECT] != 0) sum++;
                break;
            case 288:
                if (c->params.statusTurns[BTL_HASTE] != 0 || c->params.statusTurns[BTL_REFLECT] != 0) sum++;
                break;
            case 92:
                sum++;
                break;
            case 289:
                sum += c->f10F;
                break;
            case 290:
                sum += (c->params.flags278 >> 10) & 1;
                break;
            case 291:
                sum += c->moveCount2;
                break;
            case 292:
                sum += Battle_ChrMoveFlags(c);
                break;
            case 293:
                sum += Battle_ChrMoveFlags(c);
                break;
            case 294:
                sum += c->params.f3C0;
                break;
            case 295:
                sum += (s8)c->participation.bytes.scriptFlag295;
                break;
            case 296:
                sum += (int)(c->f1AC) * 100;
                break;
            case 297:
                sum += c->fB8;
                break;
            case 298:
                if (msCheckSameTarget(i, c, c->fA80) == 0) sum++;
                break;
            case 299:
                if (sub != 0) sum = sub->ap[0];
                break;
            case 300:
                if (sub != 0) sum = sub->ap[1];
                break;
            case 301:
                if (sub != 0) sum = sub->gil;
                break;
            case 302:
                sum += c->params.statBonuses[0];
                break;
            case 303:
                sum += c->params.statBonuses[1];
                break;
            case 304:
                sum += c->params.statBonuses[2];
                break;
            case 305:
                sum += c->params.statBonuses[3];
                break;
            case 306:
                sum += c->params.statBonuses[4];
                break;
            case 307:
                sum += c->params.statBonuses[5];
                break;
            case 308:
                sum += c->params.statBonuses[6];
                break;
            case 309:
                sum += c->params.statBonuses[7];
                break;
            case 310:
                sum += c->params.f38C;
                break;
            case 311:
                sum += c->params.f38D;
                break;
            case 312:
                sum += c->params.f38F;
                break;
            case 313:
                sum += c->params.doublecast;
                break;
            case 314:
                if (sub != 0) sum += sub->drops[0].itemIds[0];
                break;
            case 315:
                if (sub != 0) sum += sub->drops[0].itemIds[1];
                break;
            case 316:
                if (sub != 0) sum += sub->drops[0].itemIds[2];
                break;
            case 317:
                if (sub != 0) sum += sub->drops[0].itemIds[3];
                break;
            case 318:
                if (sub != 0) sum += sub->drops[1].itemIds[0];
                break;
            case 319:
                if (sub != 0) sum += sub->drops[1].itemIds[1];
                break;
            case 320:
                if (sub != 0) sum += sub->drops[1].itemIds[2];
                break;
            case 321:
                if (sub != 0) sum += sub->drops[1].itemIds[3];
                break;
            case 322:
                if (sub != 0) sum += sub->drops[0].quantities[0];
                break;
            case 323:
                if (sub != 0) sum += sub->drops[0].quantities[1];
                break;
            case 324:
                if (sub != 0) sum += sub->drops[0].quantities[2];
                break;
            case 325:
                if (sub != 0) sum += sub->drops[0].quantities[3];
                break;
            case 326:
                if (sub != 0) sum += sub->drops[1].quantities[0];
                break;
            case 327:
                if (sub != 0) sum += sub->drops[1].quantities[1];
                break;
            case 328:
                if (sub != 0) sum += sub->drops[1].quantities[2];
                break;
            case 329:
                if (sub != 0) sum += sub->drops[1].quantities[3];
                break;
            case 330:
                sum += c->fB9;
                break;
            case 332:
                sum += c->f2D;
                break;
            case 333:
                sum += MsGetSavePlyJoin(i);
                break;
            case 334:
                sum += c->f3B;
                break;
            case 335:
                sum += c->fF7;
                break;
            case 336:
                sum += c->f1C;
                break;
            case 337:
                sum += c->fA9B;
                break;
            case 338:
                sum += c->f102;
                break;
            case 339:
                sum += c->f39;
                break;
            case 340:
                sum += c->fBB;
                break;
            case 341:
                if (c->participation.bytes.active != 0 && MsGetChrStatStone(i) == 0 && ((c->params.statusFlags2 >> 8) & 1) == 0) sum++;
                break;
            case 342:
                sum += c->captureResult;
                break;
            case 343:
                sum += c->f1C6;
                break;
            case 344:
                sum += c->fA95;
                break;
            case 345:
                sum += c->fA9E;
                break;
            }
        }
    }
    if (cnt > 0) {
        sum /= cnt;
    } else {
        cnt = sum;
    }
    if (out != 0) {
        *out = sum;
    }
    return cnt;
}

extern int MsAliveProcess(int, BtlChr *, int);
extern int MsBlowProcess(int, BtlChr *);
extern void Ch_SetThicknessBtlCam(Chr *, float);
extern void Ch_SetCamHeight(Chr *, float);
extern void Ch_SetFixHeight(Chr *, float);
extern int MsSetChrImageDamageAttack(BtlChr *);
extern int MsDamageCheckDeath(int, int, int, int);

typedef struct { u16 b0:1, b1:1, b2:1, b3:1, rest:12; } Bf2C6;
typedef struct { u8 b0:1, b1:1, b2:1, rest:5; } Bf250;
typedef struct { u16 low:8, b8:1, rest:7; } Bf278;

int MsSetChrStatInfo(int a0, int stat, int a2, int val) {
    int mask;
    int count = 0;
    int bit = val & 1;
    int r1_255 = MsCheckRange(val, 1, 255);
    int r0_255 = MsCheckRange(val, 0, 255);
    int r1_100 = MsCheckRange(val, 1, 100);
    int i;
    mask = MsGetChrBit(a0, a2, 0, 1);
    for (i = 0; i < 0x1F; i++) {
        int recalc = 0;
        int weak = 0;
        int eff = 0;
        if ((mask >> i) & 1) {
            BtlChr *c = MsGetChr(i);
            Chr *chr = c->chr;
            BtlItemSlot *sub = c->items;
            switch (stat) {
            case 0:
                c->params.currentHp = val; weak = 1; if ((c->params.statusFlags & 1) && val > 0) c->params.statusFlags &= ~1;
                break;
            case 1:
                c->params.currentMp = val;
                break;
            case 2:
                c->params.maxHp = val;
                break;
            case 3:
                c->params.maxMp = val;
                break;
            case 4:
                ((Bf2C6 *)&c->params.statusFlags)->b0 = val; weak = 1; eff = 1; MsAliveProcess(i, c, i);
                break;
            case 5:
                ((Bf2C6 *)&c->params.statusFlags)->b3 = val; eff = 1;
                break;
            case 6:
                ((Bf2C6 *)&c->params.statusFlags)->b2 = val; eff = 1;
                break;
            case 7:
                ((Bf2C6 *)&c->params.statusFlags)->b1 = val; eff = 1;
                break;
            case 8:
                c->params.f2FD = val;
                break;
            case 9:
                c->params.strength = r1_255; MsSetChrImageDamageAttack(c);
                break;
            case 10:
                c->params.defense = r1_255;
                break;
            case 11:
                c->params.magic = r1_255;
                break;
            case 12:
                c->params.magicDefense = r1_255;
                break;
            case 13:
                c->params.agility = r1_255;
                break;
            case 14:
                c->params.luck = r1_255;
                break;
            case 15:
                c->params.evasion = r0_255;
                break;
            case 16:
                c->params.accuracy = r1_255;
                break;
            case 17:
                c->params.f27A = r0_255;
                break;
            case 18:
                c->params.f27B = r1_100;
                break;
            case 19:
                c->params.overdrive = r1_100;
                break;
            case 20:
                c->params.maxOverdrive = r1_100;
                break;
            case 21:
                c->participation.bytes.active = bit;
                break;
            case 22:
                ((Bf250 *)&c->params.flags250)->b0 = val;
                break;
            case 23:
                ((Bf250 *)&c->params.flags250)->b1 = val;
                break;
            case 24:
                ((Bf250 *)&c->params.flags250)->b2 = val;
                break;
            case 26:
                c->f1C5 = bit;
                break;
            case 27:
                c->fAAC = bit;
                break;
            case 28:
                c->battlePosition.formation = val; c->savedPosition.formation = val; c->returnPosition.formation = val;
                break;
            case 29:
                c->battlePosition.index = val; c->savedPosition.index = val; c->returnPosition.index = val;
                break;
            case 30:
                c->f1BF = val;
                break;
            case 31:
                c->f1C4 = val & 7;
                break;
            case 32:
                c->params.flags278 = (c->params.flags278 & ~1) | bit;
                break;
            case 33:
                c->params.flags278 = (c->params.flags278 & ~(1 << 1)) | (bit << 1);
                break;
            case 34:
                c->params.flags278 = (c->params.flags278 & ~(1 << 2)) | (bit << 2);
                break;
            case 35:
                c->params.flags278 = (c->params.flags278 & ~(1 << 3)) | (bit << 3);
                break;
            case 36:
                c->params.flags278 = (c->params.flags278 & ~(1 << 4)) | (bit << 4);
                break;
            case 37:
                c->params.statusFlags = (c->params.statusFlags & ~(1 << 4)) | (bit << 4);
                break;
            case 38:
                c->params.statusFlags = (c->params.statusFlags & ~(1 << 5)) | (bit << 5);
                break;
            case 39:
                c->params.statusFlags = (c->params.statusFlags & ~(1 << 6)) | (bit << 6);
                break;
            case 40:
                c->params.statusFlags = (c->params.statusFlags & ~(1 << 7)) | (bit << 7);
                break;
            case 41:
                eff = 1; c->params.statusFlags = (c->params.statusFlags & ~(1 << 8)) | (bit << 8);
                break;
            case 42:
                eff = 1; c->params.statusFlags = (c->params.statusFlags & ~(1 << 9)) | (bit << 9);
                break;
            case 43:
                eff = 1; c->params.statusFlags = (c->params.statusFlags & ~(1 << 10)) | (bit << 10);
                break;
            case 44:
                eff = 1; c->params.statusFlags = (c->params.statusFlags & ~(1 << 11)) | (bit << 11);
                break;
            case 45:
                eff = 1; c->params.statusTurns[BTL_SLEEP] = val;
                break;
            case 46:
                eff = 1; c->params.statusTurns[BTL_SILENCE] = val;
                break;
            case 47:
                eff = 1; c->params.statusTurns[BTL_DARKNESS] = val;
                break;
            case 48:
                eff = 1; c->params.statusTurns[BTL_SHELL] = val;
                break;
            case 49:
                eff = 1; c->params.statusTurns[BTL_PROTECT] = val;
                break;
            case 50:
                eff = 1; c->params.statusTurns[BTL_REFLECT] = val;
                break;
            case 51:
                eff = 1; c->params.statusTurns[BTL_NUL_ELEMENT_08] = val;
                break;
            case 52:
                eff = 1; c->params.statusTurns[BTL_NUL_ELEMENT_01] = val;
                break;
            case 53:
                eff = 1; c->params.statusTurns[BTL_NUL_ELEMENT_04] = val;
                break;
            case 54:
                eff = 1; c->params.statusTurns[BTL_NUL_ELEMENT_02] = val;
                break;
            case 55:
                { u8 prev = c->params.statusTurns[BTL_REGEN]; c->params.statusTurns[BTL_REGEN] = val; eff = 1; if (val != 0 && prev == 0) c->params.f392 = 0; }
                break;
            case 56:
                eff = 1; c->params.statusTurns[BTL_HASTE] = val;
                break;
            case 57:
                eff = 1; c->params.statusTurns[BTL_SLOW] = val;
                break;
            case 58:
                c->params.abilityFlags[0] = (c->params.abilityFlags[0] & ~1) | bit;
                break;
            case 59:
                c->params.abilityFlags[0] = (c->params.abilityFlags[0] & ~(1 << 1)) | (bit << 1);
                break;
            case 60:
                c->params.abilityFlags[0] = (c->params.abilityFlags[0] & ~(1 << 2)) | (bit << 2);
                break;
            case 61:
                c->params.abilityFlags[0] = (c->params.abilityFlags[0] & ~(1 << 3)) | (bit << 3);
                break;
            case 62:
                c->params.abilityFlags[0] = (c->params.abilityFlags[0] & ~(1 << 4)) | (bit << 4);
                break;
            case 63:
                c->params.abilityFlags[0] = (c->params.abilityFlags[0] & ~(1 << 7)) | (bit << 7);
                break;
            case 66:
                c->params.abilityFlags[0] = (c->params.abilityFlags[0] & ~(1 << 6)) | (bit << 6);
                break;
            case 67:
                c->params.abilityFlags[0] = (c->params.abilityFlags[0] & ~(1 << 5)) | (bit << 5);
                break;
            case 68:
                c->params.abilityFlags[0] = (c->params.abilityFlags[0] & ~(1 << 9)) | (bit << 9);
                break;
            case 69:
                c->params.abilityFlags[0] = (c->params.abilityFlags[0] & ~(1 << 10)) | (bit << 10);
                break;
            case 70:
                c->params.abilityFlags[0] = (c->params.abilityFlags[0] & ~(1 << 11)) | (bit << 11);
                break;
            case 71:
                c->params.abilityFlags[0] = (c->params.abilityFlags[0] & ~(1 << 12)) | (bit << 12);
                break;
            case 74:
                c->params.abilityFlags[0] = (c->params.abilityFlags[0] & ~(1 << 13)) | (bit << 13);
                break;
            case 76:
                c->params.abilityFlags[1] = (c->params.abilityFlags[1] & ~(1 << 15)) | (bit << 15);
                break;
            case 77:
                c->params.abilityFlags[2] = (c->params.abilityFlags[2] & ~1) | bit;
                break;
            case 78:
                c->params.abilityFlags[2] = (c->params.abilityFlags[2] & ~(1 << 1)) | (bit << 1);
                break;
            case 79:
                c->fB5 = val; c->fB6 = val;
                break;
            case 80:
                c->fA9D = bit;
                break;
            case 81:
                c->fA96 = bit;
                break;
            case 82:
                c->fA99 = bit;
                break;
            case 83:
                c->fA97 = bit;
                break;
            case 84:
                MsSetChrVisibleMain(i, bit);
                break;
            case 85:
                c->savedPosition.formation = val; c->returnPosition.formation = val;
                break;
            case 86:
                c->savedPosition.index = val; c->returnPosition.index = val;
                break;
            case 87:
                c->fAEC = val; if (chr != 0) Ch_EffectSetEffectLevel(chr, val);
                break;
            case 88:
                c->f24 = bit;
                break;
            case 89:
                c->fE2 = Battle_FirstSelectedActor(i, val, 0, 1);
                break;
            case 90:
                c->moveTargetId = Battle_FirstSelectedActor(i, val, 0, 1);
                break;
            case 91:
                c->fE0 = val;
                break;
            case 93:
                c->fD2 = bit;
                break;
            case 94:
                c->fFE = bit;
                break;
            case 95:
                c->f1C8 = bit;
                break;
            case 96:
                c->f1CD = bit;
                break;
            case 97:
                c->f1CE = bit; c->f1CF = 0;
                break;
            case 98:
                c->params.f29A = (c->params.f29A & ~1) | bit;
                break;
            case 99:
                c->params.f29A = (c->params.f29A & ~(1 << 1)) | (bit << 1);
                break;
            case 100:
                c->params.f29A = (c->params.f29A & ~(1 << 2)) | (bit << 2);
                break;
            case 101:
                c->params.f29A = (c->params.f29A & ~(1 << 3)) | (bit << 3);
                break;
            case 102:
                c->params.f29A = (c->params.f29A & ~(1 << 4)) | (bit << 4);
                break;
            case 103:
                c->params.f29B = (c->params.f29B & ~1) | bit;
                break;
            case 104:
                c->params.f29B = (c->params.f29B & ~(1 << 1)) | (bit << 1);
                break;
            case 105:
                c->params.f29B = (c->params.f29B & ~(1 << 2)) | (bit << 2);
                break;
            case 106:
                c->params.f29B = (c->params.f29B & ~(1 << 3)) | (bit << 3);
                break;
            case 107:
                c->params.f29B = (c->params.f29B & ~(1 << 4)) | (bit << 4);
                break;
            case 108:
                c->params.f29C = (c->params.f29C & ~1) | bit;
                break;
            case 109:
                c->params.f29C = (c->params.f29C & ~(1 << 1)) | (bit << 1);
                break;
            case 110:
                c->params.f29C = (c->params.f29C & ~(1 << 2)) | (bit << 2);
                break;
            case 111:
                c->params.f29C = (c->params.f29C & ~(1 << 3)) | (bit << 3);
                break;
            case 112:
                c->params.f29C = (c->params.f29C & ~(1 << 4)) | (bit << 4);
                break;
            case 113:
                c->params.f29D = (c->params.f29D & ~1) | bit;
                break;
            case 114:
                c->params.f29D = (c->params.f29D & ~(1 << 1)) | (bit << 1);
                break;
            case 115:
                c->params.f29D = (c->params.f29D & ~(1 << 2)) | (bit << 2);
                break;
            case 116:
                c->params.f29D = (c->params.f29D & ~(1 << 3)) | (bit << 3);
                break;
            case 117:
                c->params.f29D = (c->params.f29D & ~(1 << 4)) | (bit << 4);
                break;
            case 118:
                c->fE6 = bit;
                break;
            case 119:
                if (bit != 0) c->hitReactionFlags |= 1; else c->hitReactionFlags &= ~1;
                break;
            case 120:
                if (bit != 0) c->hitReactionFlags |= 2; else c->hitReactionFlags &= ~2;
                break;
            case 121:
                c->fAAB = val;
                break;
            case 122:
                c->f108 = bit;
                break;
            case 123:
                c->fCA = bit;
                break;
            case 124:
                c->moveCount = val;
                break;
            case 125:
                c->fDE = bit;
                break;
            case 126:
                c->fDF = bit;
                break;
            case 127:
                msSetChrBodyHit(c, 0, bit);
                break;
            case 128:
                c->fACC = val;
                break;
            case 129:
                if (sub != 0) sub->stealItems[0] = val;
                break;
            case 130:
                if (sub != 0) sub->stealQuantities[0] = val;
                break;
            case 131:
                if (sub != 0) sub->stealItems[1] = val;
                break;
            case 132:
                if (sub != 0) sub->stealQuantities[1] = val;
                break;
            case 133:
                c->f111 = val;
                break;
            case 134:
                c->fFD = val;
                break;
            case 135:
                c->fAB9 = val;
                break;
            case 136:
                c->params.f3D9 = bit;
                break;
            case 137:
                c->params.f3D8 = bit;
                break;
            case 138:
                if (sub != 0) sub->dropRates[0] = val;
                break;
            case 139:
                if (sub != 0) sub->dropRates[1] = val;
                break;
            case 140:
                if (sub != 0) sub->equipmentRate = val;
                break;
            case 141:
                if (sub != 0) sub->stealRate = val;
                break;
            case 142:
                c->fA92 = bit;
                break;
            case 143:
                c->params.statusFlags2 = (c->params.statusFlags2 & ~1) | bit;
                break;
            case 144:
                c->params.statusFlags2 = (c->params.statusFlags2 & ~(1 << 1)) | (bit << 1);
                break;
            case 145:
                c->params.statusFlags2 = (c->params.statusFlags2 & ~(1 << 2)) | (bit << 2);
                break;
            case 146:
                c->params.statusFlags2 = (c->params.statusFlags2 & ~(1 << 3)) | (bit << 3);
                break;
            case 147:
                c->params.statusFlags2 = (c->params.statusFlags2 & ~(1 << 4)) | (bit << 4);
                break;
            case 148:
                c->params.statusFlags2 = (c->params.statusFlags2 & ~(1 << 5)) | (bit << 5);
                break;
            case 149:
                c->params.statusFlags2 = (c->params.statusFlags2 & ~(1 << 6)) | (bit << 6);
                break;
            case 150:
                c->params.statusFlags2 = (c->params.statusFlags2 & ~(1 << 7)) | (bit << 7);
                break;
            case 151:
                c->params.statusFlags2 = (c->params.statusFlags2 & ~(1 << 8)) | (bit << 8); MsBlowProcess(i, c);
                break;
            case 152:
                c->params.statusFlags2 = (c->params.statusFlags2 & ~(1 << 9)) | (bit << 9);
                break;
            case 153:
                c->params.statusFlags2 = (c->params.statusFlags2 & ~(1 << 10)) | (bit << 10);
                break;
            case 154:
                c->params.statusFlags2 = (c->params.statusFlags2 & ~(1 << 11)) | (bit << 11);
                break;
            case 155:
                c->params.statusFlags2 = (c->params.statusFlags2 & ~(1 << 12)) | (bit << 12);
                break;
            case 156:
                c->params.statusFlags2 = (c->params.statusFlags2 & ~(1 << 13)) | (bit << 13);
                break;
            case 157:
                c->params.statusFlags2 = (c->params.statusFlags2 & ~(1 << 14)) | (bit << 14);
                break;
            case 158:
                c->flags = val;
                break;
            case 159:
                c->params.doomDuration = val;
                break;
            case 160:
                c->params.doomCount = val;
                break;
            case 161:
                c->f10E = val;
                break;
            case 162:
                c->fDC = val;
                break;
            case 163:
                c->fDD = val;
                break;
            case 164:
                c->fDB = val;
                break;
            case 165:
                c->fF3 = val;
                break;
            case 166:
                c->f9F4 = val;
                break;
            case 167:
                c->f9F8 = val;
                break;
            case 168:
                c->f9FC = val;
                break;
            case 169:
                c->fE3 = val;
                break;
            case 170:
                c->fACE = val;
                break;
            case 171:
                c->fE5 = val;
                break;
            case 172:
                c->fA93 = bit;
                break;
            case 173:
                c->condition.bytes.escaped = bit;
                break;
            case 174:
                MsSetChrVisibleAppear(i, bit ^ 1);
                break;
            case 175:
                c->params.statusResist[0] = val;
                break;
            case 178:
                c->params.statusResist[3] = val;
                break;
            case 177:
                c->params.statusResist[2] = val;
                break;
            case 176:
                c->params.statusResist[1] = val;
                break;
            case 179:
                c->params.statusResist[4] = val;
                break;
            case 180:
                c->params.statusResist[5] = val;
                break;
            case 181:
                c->params.statusResist[6] = val;
                break;
            case 182:
                c->params.statusResist[7] = val;
                break;
            case 183:
                c->params.statusResist[8] = val;
                break;
            case 184:
                c->params.statusResist[9] = val;
                break;
            case 185:
                c->params.statusResist[10] = val;
                break;
            case 186:
                c->params.statusResist[11] = val;
                break;
            case 187:
                c->params.statusResist[12] = val;
                break;
            case 188:
                c->params.statusResist[13] = val;
                break;
            case 189:
                c->params.statusResist[14] = val;
                break;
            case 190:
                c->params.statusResist[15] = val;
                break;
            case 191:
                c->params.statusResist[16] = val;
                break;
            case 192:
                c->params.statusResist[17] = val;
                break;
            case 193:
                c->params.statusResist[18] = val;
                break;
            case 194:
                c->params.statusResist[19] = val;
                break;
            case 195:
                c->params.statusResist[20] = val;
                break;
            case 196:
                c->params.statusResist[21] = val;
                break;
            case 197:
                c->params.statusResist[22] = val;
                break;
            case 198:
                c->params.statusResist[23] = val;
                break;
            case 199:
                c->params.statusResist[24] = val;
                break;
            case 200:
                c->params.f31A = (c->params.f31A & ~1) | bit;
                break;
            case 201:
                c->params.f31A = (c->params.f31A & ~(1 << 1)) | (bit << 1);
                break;
            case 202:
                c->params.f31A = (c->params.f31A & ~(1 << 2)) | (bit << 2);
                break;
            case 203:
                c->params.f31A = (c->params.f31A & ~(1 << 3)) | (bit << 3);
                break;
            case 204:
                c->params.f31A = (c->params.f31A & ~(1 << 4)) | (bit << 4);
                break;
            case 205:
                c->params.f31A = (c->params.f31A & ~(1 << 5)) | (bit << 5);
                break;
            case 206:
                c->params.f31A = (c->params.f31A & ~(1 << 6)) | (bit << 6);
                break;
            case 207:
                c->params.f31A = (c->params.f31A & ~(1 << 7)) | (bit << 7);
                break;
            case 208:
                c->params.f31A = (c->params.f31A & ~(1 << 9)) | (bit << 9);
                break;
            case 209:
                c->params.f31A = (c->params.f31A & ~(1 << 8)) | (bit << 8);
                break;
            case 210:
                c->params.f31A = (c->params.f31A & ~(1 << 10)) | (bit << 10);
                break;
            case 211:
                c->params.f31A = (c->params.f31A & ~(1 << 11)) | (bit << 11);
                break;
            case 212:
                c->params.f31A = (c->params.f31A & ~(1 << 12)) | (bit << 12);
                break;
            case 213:
                c->params.f31A = (c->params.f31A & ~(1 << 13)) | (bit << 13);
                break;
            case 214:
                c->params.f31A = (c->params.f31A & ~(1 << 14)) | (bit << 14);
                break;
            case 215:
                c->fA98 = bit;
                break;
            case 216:
                MsSetChrVisibleCamera(i, bit);
                break;
            case 217:
                c->f1B = bit;
                break;
            case 218:
                c->f170 = val;
                break;
            case 219:
                c->f172 = val;
                break;
            case 220:
                c->fFB = val;
                break;
            case 222:
                c->f23 = bit;
                break;
            case 224:
                c->f106 = val;
                break;
            case 225:
                c->fA9A = bit;
                break;
            case 226:
                c->fAD0 = val;
                break;
            case 227:
                c->fAD1 = val;
                break;
            case 228:
                c->f178 = val;
                break;
            case 229:
                c->fC8 = val;
                break;
            case 230:
                c->f179 = val;
                break;
            case 231:
                c->f17A = val;
                break;
            case 232:
                c->params.f31C = val;
                break;
            case 233:
                c->fE4 = val;
                break;
            case 234:
                c->f17B = val;
                break;
            case 235:
                c->infoIndex = val;
                break;
            case 236:
                c->detailIndex = val;
                break;
            case 237:
                MsSetChrVisible(i, bit);
                break;
            case 238:
                c->f21 = bit;
                break;
            case 239:
                c->f22 = bit;
                break;
            case 240:
                ((Bf278 *)&c->params.flags278)->b8 = val;
                break;
            case 241:
                MsSetChrShadowMode(i, 0, val);
                break;
            case 242:
                if (bit != 0) { weak = 2; c->params.currentHp = 0; }
                break;
            case 245:
                c->fFC = val;
                break;
            case 246:
                c->params.f39B = val;
                break;
            case 247:
                c->f10A = val;
                break;
            case 250:
                c->f10B = val;
                break;
            case 251:
                if (bit != 0) msMoveReset(c); else MsMotionSpeedSetNormal(c);
                break;
            case 252:
                c->fC5 = bit;
                break;
            case 253:
                c->f174 = bit;
                break;
            case 256:
                c->params.f28B = bit;
                break;
            case 257:
                c->params.f284 = val;
                break;
            case 258:
                c->params.f38E = bit;
                break;
            case 259:
                c->params.f283 = val;
                break;
            case 260:
                c->fADA = val;
                break;
            case 261:
                c->f1A8 = (float)val / 100.0f; c->f10D = 1;
                break;
            case 262:
                c->params.f391 = val;
                break;
            case 263:
                c->params.flags278 = (c->params.flags278 & ~(1 << 7)) | (bit << 7);
                break;
            case 264:
                c->params.flags278 = (c->params.flags278 & ~(1 << 6)) | (bit << 6);
                break;
            case 265:
                c->params.flags278 = (c->params.flags278 & ~(1 << 5)) | (bit << 5);
                break;
            case 266:
                if (sub != 0) sub->learnCommand = val;
                break;
            case 267:
                c->params.flags278 = (c->params.flags278 & ~(1 << 9)) | (bit << 9);
                break;
            case 268:
                c->params.overkillThreshold = val;
                break;
            case 269:
                c->fC9 = val;
                break;
            case 270:
                if (chr != 0) Ch_SetThicknessBtlCam(chr, ((float)val / 100.0f) / c->f68);
                break;
            case 271:
                if (chr != 0) Ch_SetCamHeight(chr, ((float)val / 100.0f) / c->f64);
                break;
            case 272:
                if (chr != 0) Ch_SetFixHeight(chr, ((float)val / 100.0f) / c->f64);
                break;
            case 273:
                MsAddYoujinbouCom(val);
                break;
            case 274:
                g_BtlGilAmount = val;
                break;
            case 275:
                if (sub != 0) sub->b112 = val;
                break;
            case 276:
                c->params.actionsTaken = val;
                break;
            case 277:
                c->params.f3A0 = val;
                break;
            case 278:
                c->savedMoveCount = val;
                break;
            case 279:
                c->params.f3A1 = MsCheckRange(c->params.f3A1 + val, 0, 100);
                break;
            case 280:
                c->params.overdrive = MsCheckRange(c->params.overdrive + val, 0, c->params.maxOverdrive);
                break;
            case 289:
                c->f10F = val;
                break;
            case 290:
                c->params.flags278 = (c->params.flags278 & ~(1 << 10)) | (bit << 10);
                break;
            case 291:
                c->moveCount2 = val;
                break;
            case 292:
                c->flags &= ~val;
                break;
            case 293:
                c->flags |= val;
                break;
            case 294:
                c->params.f3C0 = val;
                break;
            case 295:
                c->participation.bytes.scriptFlag295 = bit;
                break;
            case 296:
                c->f1AC = (float)val / 100.0f;
                break;
            case 297:
                c->fB8 = bit;
                break;
            case 299:
                if (sub != 0) sub->ap[0] = val;
                break;
            case 300:
                if (sub != 0) sub->ap[1] = val;
                break;
            case 301:
                if (sub != 0) sub->gil = val;
                break;
            case 302:
                recalc = 1; c->params.statBonuses[0] = val;
                break;
            case 303:
                recalc = 1; c->params.statBonuses[1] = val;
                break;
            case 304:
                recalc = 1; c->params.statBonuses[2] = val;
                break;
            case 305:
                recalc = 1; c->params.statBonuses[3] = val;
                break;
            case 306:
                recalc = 1; c->params.statBonuses[4] = val;
                break;
            case 307:
                recalc = 1; c->params.statBonuses[5] = val;
                break;
            case 308:
                recalc = 1; c->params.statBonuses[6] = val;
                break;
            case 309:
                recalc = 1; c->params.statBonuses[7] = val;
                break;
            case 310:
                c->params.f38C = val;
                break;
            case 311:
                c->params.f38D = val;
                break;
            case 312:
                c->params.f38F = bit;
                break;
            case 313:
                c->params.doublecast = bit;
                break;
            case 314:
                if (sub != 0) sub->drops[0].itemIds[0] = val;
                break;
            case 315:
                if (sub != 0) sub->drops[0].itemIds[1] = val;
                break;
            case 316:
                if (sub != 0) sub->drops[0].itemIds[2] = val;
                break;
            case 317:
                if (sub != 0) sub->drops[0].itemIds[3] = val;
                break;
            case 318:
                if (sub != 0) sub->drops[1].itemIds[0] = val;
                break;
            case 319:
                if (sub != 0) sub->drops[1].itemIds[1] = val;
                break;
            case 320:
                if (sub != 0) sub->drops[1].itemIds[2] = val;
                break;
            case 321:
                if (sub != 0) sub->drops[1].itemIds[3] = val;
                break;
            case 322:
                if (sub != 0) sub->drops[0].quantities[0] = val;
                break;
            case 323:
                if (sub != 0) sub->drops[0].quantities[1] = val;
                break;
            case 324:
                if (sub != 0) sub->drops[0].quantities[2] = val;
                break;
            case 325:
                if (sub != 0) sub->drops[0].quantities[3] = val;
                break;
            case 326:
                if (sub != 0) sub->drops[1].quantities[0] = val;
                break;
            case 327:
                if (sub != 0) sub->drops[1].quantities[1] = val;
                break;
            case 328:
                if (sub != 0) sub->drops[1].quantities[2] = val;
                break;
            case 329:
                if (sub != 0) sub->drops[1].quantities[3] = val;
                break;
            case 330:
                c->fB9 = bit;
                break;
            case 331:
                if (bit != 0) { u8 v = c->fD5; val = v & 0x7F; if (val != 7 && val != 0x10 && !(v & 0x80)) MsMotionSpeedReset(c); }
                break;
            case 332:
                if (bit == 0) bit = (c->condition.bytes.death == 0); msSetChrBodyHit(c, 3, bit);
                break;
            case 333:
                MsSetSavePlyJoin(i, bit);
                break;
            case 334:
                c->f3B = bit; MsSetEternalRelife(c);
                break;
            case 335:
                c->fF7 = bit;
                break;
            case 336:
                c->f1C = bit;
                break;
            case 337:
                c->fA9B = bit;
                break;
            case 338:
                c->f102 = val;
                break;
            case 339:
                c->f39 = val;
                break;
            case 340:
                c->fBB = val;
                break;
            case 343:
                c->f1C6 = bit;
                break;
            case 344:
                c->fA95 = bit;
                break;
            case 345:
                c->fA9E = val;
                break;
            }
            count++;
            if (eff != 0) {
                MsStatusEffectCheck(i);
            }
            if (weak != 0) {
                MsSetChrWeak(i, -1);
                MsCheckAutoStatus(i, c);
                if (weak == 2) {
                    MsDamageCheckDeath(i, i, 0, 1);
                }
            }
            if (recalc != 0) {
                MsResetAutoStatus(c);
                MsSetRamChrParam(i);
                MsSetAutoStatus(c);
            }
        }
    }
    return count;
}

float MsGetChrMotionInfo(int id, int a) {
    int scaled = 0;
    float v = 0.0f;
    BtlChr *c = MsGetChr(id);

    switch (a) {
    case 0:
        v = c->f17C;
        scaled = 1;
        break;
    case 1:
        v = c->f180;
        scaled = 1;
        break;
    case 2:
        v = c->f188;
        break;
    case 3:
        v = c->f194;
        break;
    case 4:
        v = c->f198;
        break;
    case 5:
        v = c->f18C;
        break;
    case 6:
        v = c->f190;
        break;
    case 7:
        v = c->f19C;
        break;
    case 8:
        v = c->f184;
        break;
    case 9:
        v = c->f1A4;
        break;
    }
    if (scaled) {
        if (MsGetDamageResult(id, Battle_FirstSelectedActor(id, -16, 0, 1), 0, 0, 0) == 1) {
            v += 10.0;
        }
    }
    return v;
}

void MsSetChrMotionInfo(int id, int a, float f) {
    BtlChr *c = MsGetChr(id);
    Chr *chr = c->chr;

    switch (a) {
    case 0:
        c->f17C = f;
        break;
    case 1:
        c->f180 = f;
        break;
    case 2:
        c->f188 = f;
        break;
    case 3:
        c->f194 = f;
        break;
    case 4:
        c->f198 = f;
        break;
    case 5:
        c->f18C = f;
        break;
    case 6:
        c->f190 = f;
        break;
    case 7:
        c->f19C = f;
        break;
    case 8:
        c->f184 = f;
        break;
    case 9:
        c->f1A4 = f;
        c->f10C = 1;
        if (chr != 0) {
            Ch_SetThickness(chr, f);
        }
        break;
    }
}
