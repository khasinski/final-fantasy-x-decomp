/* tu_182 0x1b3388-0x1b4100: medium; ~Ms (config/tu_map.tsv) */
#include "common.h"
#include "vu0.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/battle_excel.h"
#include "ffx/field_particle.h"
#include "ffx/battle_party_stats.h"
#include "ffx/yi_snd_req.h"

void MsCopyPointsOffset(u8 *src_base, u8 *dst_base, int idx);
void MsGetSummonerPos(BtlChr *chr, int id, int mode, float *out);
void MsAddPoint(float *dst, float *a, float *b);
void MsDivVector(float *v, float s);
float func_002E8648(float x);
float func_002E89C0(float x);

void MsBtlListInit(void) {
    GsTbl *t = D_003172F0.pF4;

    D_003172F0.h100 = (u32)(t->off8 - t->off4) / sizeof(BattleFieldEntry);
    D_003172F0.pF8 = (BattleFieldEntry *)((u8 *)t + t->off4);
    D_003172F0.encounterData = (u8 *)t + t->off8;
}

BattleFieldEntry *MsBtlListField(int i) {
    if (i < 0 || i >= D_003172F0.h100) {
        i = 0;
    }
    return D_003172F0.pF8 + i;
}

BattleEncounterTable *MsBtlListEncount(int id) {
    return (BattleEncounterTable *)(g_MsBtlEncounterFile + MsBtlListField(id)->encounterOffset);
}

BattleEncounterGroup *MsBtlListGroup(int a, int n) {
    BattleEncounterTable *table = MsBtlListEncount(a);
    BattleEncounterGroup *p;
    int i;
    int len;

    if (n < 0 || n >= table->groupCount) {
        n = 0;
    }
    p = table->groups;
    for (i = 0; i < n; i++) {
        BattleEncounterMember *members;
        len = p->memberCount;
        members = p->members;
        p = (BattleEncounterGroup *)(members + len);
    }
    return p;
}

int MsBtlListCDpos(int id, int *group, int *member) {
    register int base __asm__("$17"); /* DEBT(REG): the running group offset stays in s1 */
    BattleFieldEntry *field = MsBtlListField(id);
    BattleEncounterTable *enc = MsBtlListEncount(id);
    BattleEncounterGroup *grp;
    int g = *group;
    int m;
    int i;

    if (g < 0 || g >= enc->groupCount) {
        *group = 0;
        g = 0;
    }
    i = 0;
    base = 0;
    if (g > 0) {
        do {
            base += MsBtlListGroup(id, i)->memberCount;
            i++;
        } while (i < *group);
    }
    grp = MsBtlListGroup(id, *group);
    m = *member;
    if (m < 0 || m >= grp->memberCount) {
        *member = 0;
        m = 0;
    }
    return field->memberBase + base + m;
}

int MsBtlListFieldNum(int id) {
    int r = -1;
    int i;
    for (i = 0; i < D_003172F0.h100; i++) {
        if (D_003172F0.pF8[i].id == id && id > 0) {
            r = i;
            break;
        }
    }
    return r;
}

int MsBtlGetPos(int mode, BtlChr *chr, int formation, int type, int idx, float *out) {
    BattleFormation *p = g_MsBtlFormationTable;
    register u8 *base __asm__("$12") = (u8 *)p; /* DEBT(REG): retain the table base in t4 across formation selection */
    int ret = 0;
    float *vptr = 0;
    float *fptr = 0;

    if (formation < 0 || formation >= p->formationCount) {
        return -1;
    }
    if (p->compact != 0) {
        p += formation;
        if (type != BTL_POS_PARTY) {
            return -1;
        }
    } else {
        p = &((BattleFormationFull *)p)[formation].header;
    }
    if (chr != 0 && out != 0 && chr->params.guardedId != 0xFF) {
        MMI_COPY_VEC_T0(out, chr->positionOverride);
        return 0;
    }
    switch (type) {
    case BTL_POS_PARTY:
        if (idx >= 0 && idx < p->partyCount) {
            vptr = (float *)(base + p->partyOffset);
            vptr += idx * 4;
        }
        break;
    case BTL_POS_PARTY + BTL_POS_ESCAPE_DELTA:
        if (idx >= 0 && idx < p->partyCount) {
            vptr = (float *)(base + p->partyEscapeOffset);
            vptr += idx * 4;
        }
        break;
    case BTL_POS_MONSTER:
        if (idx >= 0 && idx < p->monsterCount) {
            vptr = (float *)(base + ((BattleFormationFull *)p)->monsterOffset);
            vptr += idx * 4;
        }
        break;
    case BTL_POS_MONSTER + BTL_POS_ESCAPE_DELTA:
        if (idx >= 0 && idx < p->monsterCount) {
            vptr = (float *)(base + ((BattleFormationFull *)p)->monsterEscapeOffset);
            vptr += idx * 4;
        }
        break;
    case BTL_POS_SUMMON:
        if (idx >= 0 && idx < p->summonCount) {
            vptr = (float *)(base + p->summonOffset);
            vptr += idx * 4;
        }
        break;
    case BTL_POS_SUMMON + BTL_POS_ESCAPE_DELTA:
        if (idx >= 0 && idx < p->summonCount) {
            vptr = (float *)(base + p->summonEscapeOffset);
            vptr += idx * 4;
        }
        break;
    case 9:
        vptr = ((BattleFormationFull *)p)->vector9;
        ret = p->result9;
        break;
    case 10:
        vptr = ((BattleFormationFull *)p)->vector10;
        ret = p->result10;
        break;
    case 2:
        vptr = ((BattleFormationFull *)p)->origin;
        break;
    case 11:
        if (idx >= 0 && idx < p->scalarCount) {
            fptr = (float *)(base + ((BattleFormationFull *)p)->scalarOffset);
            fptr += idx;
        }
        break;
    case 12:
        if (out == 0) {
            return 0;
        }
        MsGetSummonerPos(chr, idx, 0, out);
        __asm__(""); /* DEBT(ORDER): keep a separate return after the summoner lookup */
        return 0;
    case 13:
        if (out == 0) {
            return 0;
        }
        MsGetSummonerPos(chr, idx, 1, out);
        __asm__(""); /* DEBT(ORDER): keep a separate return after the summoner lookup */
        return 0;
    case 14:
        if (out == 0) {
            return 0;
        }
        MsGetSummonerPos(chr, idx, 2, out);
        return 0;
    }
    if (vptr != 0) {
        if (out != 0) {
            if (mode != 0) {
                vptr[0] = out[0];
                vptr[1] = out[1];
                vptr[2] = out[2];
                vptr[3] = out[3];
            } else {
                out[0] = vptr[0];
                out[1] = vptr[1];
                out[2] = vptr[2];
                out[3] = vptr[3];
            }
        }
    } else if (fptr != 0) {
        if (out != 0) {
            if (mode != 0) {
                *fptr = out[0];
            } else {
                out[0] = *fptr;
            }
        }
    } else {
        ret = -1;
    }
    return ret;
}

void MsSelectRandomFormation(int arg0)
{
    BattleFormation *p = (BattleFormation *)D_003172F0.sceneBanks[0].data;
    int n = p->formationCount;
    int first = -1;
    int last = -1;
    int idx;

    for (idx = 0; idx < n; idx++, p++) {
        if (p->partyCount == arg0) {
            if (first < 0) {
                first = idx;
            }
        } else {
            if (first >= 0) {
                last = idx;
            }
        }
    }
    if (first < 0) {
        first = 0;
    }
    if (last < 0) {
        last = idx;
    }
    idx = first + func_001ACEA0() % (last - first);
    D_003172F0.selectedFormation = idx + 1;
    MsCopyPointsOffset(D_003172F0.sceneBanks[0].data, D_003172F0.sceneBanks[1].data, idx);
}

void MsCopyPointsOffset(u8 *src_base, u8 *dst_base, int idx)
{
    BattleFormation *s = (BattleFormation *)src_base;
    BattleFormationFull *d;
    float *in;
    float *out;
    int i;
    int j;
    int n;
    int cnt;

    if (idx >= 0 && idx < s->formationCount) {
        d = (BattleFormationFull *)dst_base;
        s += idx;
        cnt = d->header.formationCount;
        for (i = 0; i < cnt; i++) {
            in = (float *)(src_base + s->partyOffset);
            n = s->partyCount;
            if (d->header.partyCount < n) {
                n = d->header.partyCount;
            }
            out = (float *)(dst_base + d->header.partyOffset);
            for (j = 0; j < n; j++) {
                out[0] = in[0] + d->origin[0];
                out[1] = in[1] + d->origin[1];
                out[2] = in[2] + d->origin[2];
                in += 4;
                out += 4;
            }
            d++;
        }
    }
}

void MsSelectRandomFormation3(void) {
    BattleFormation *p;
    int r;
    MsSelectRandomFormation(3);
    p = g_MsBtlFormationTable;
    if (p->scalarCount > 0) {
        r = func_001ACEA0() % p->scalarCount;
    }
}

s8 func_001B3AD0(void) {
    return g_MsBtlFormationTable->formationCount;
}

void MsPushBtlPosAll(void) {
    int i;
    for (i = 0; i < 31; i++) {
        MsPushBtlPos(MsGetChr(i));
    }
}

void MsPushBtlPos(BtlChr *chr) {
    chr->movePosition.formation = chr->battlePosition.formation;
    chr->movePosition.kind = chr->battlePosition.kind;
    chr->movePosition.index = chr->battlePosition.index;
}

void MsPopBtlPosAll(void) {
    int i;
    for (i = 0; i < 31; i++) {
        MsPopBtlPos(MsGetChr(i));
    }
}

void MsPopBtlPos(BtlChr *chr) {
    chr->battlePosition.formation = chr->movePosition.formation;
    chr->battlePosition.kind = chr->movePosition.kind;
    chr->battlePosition.index = chr->movePosition.index;
}

void MsGetSummonerPos(BtlChr *chr, int id, int mode, float *out)
{
    float dist;
    BtlChr *c;
    float dir;

    MMI_SQ_ZERO(0, out);
    dist = 0.0f;
    c = MsGetChr(id);
    MsBtlGetPos(0, c, c->battlePosition.formation, c->battlePosition.kind, c->battlePosition.index, out);
    dir = c->f1D4[c->f1D1] - 0.7853981852531433f;
    switch (c->modelId) {
    case 0x3001:
        if (mode != 0) {
            dir += 2.4434611797332764f;
            dist = 10.0f;
        }
        break;
    case 0x3002:
        if (mode != 0) {
            dir -= 2.268928050994873f;
            dist = 16.0f;
        }
        break;
    case 0x3003:
        if (mode != 0) {
            dir += 2.1293017864227295f;
            dist = 13.0f;
        }
        break;
    case 0x3004:
        if (mode != 0) {
            dir += 2.3038346767425537f;
            dist = 14.0f;
        }
        break;
    case 0x3006:
        if (mode != 0) {
            dir -= 2.286381244659424f;
            dist = 17.0f;
        }
        break;
    case 0x3007:
        if (mode != 0) {
            dir += 2.356194496154785f;
            dist = 24.0f;
        }
        break;
    case 0x3008:
        switch (mode) {
        case 1:
            dir -= 2.094395160675049f;
            dist = 18.6f;
            break;
        case 2:
            dir += 1.3962634801864624f;
            dist = 14.2f;
            break;
        case 3:
            dir += 2.4434611797332764f;
            dist = 9.8f;
            break;
        }
        break;
    case 0x3009:
    case 0x300A:
    case 0x300B:
        {
            int first;
            int i;
            float base_dir;
            float pos[4];
            MMI_SQ_ZERO(0, out);
            dir = 0.0f;
            first = 1;
            base_dir = dir;
            for (i = 0; i < 3; i++) {
                float d;
                c = MsGetChr(i + 15);
                MsBtlGetPos(0, c, c->battlePosition.formation, c->battlePosition.kind, c->battlePosition.index, pos);
                MsAddPoint(out, out, pos);
                d = c->f1D4[c->f1D1];
                if (first != 0) {
                    first = 0;
                    dir = MsNearRag(0.0f, d);
                    base_dir = dir;
                } else {
                    dir += MsNearRag(base_dir, d);
                }
            }
            dir /= 3.0f;
            MsDivVector(out, 3.0f);
            chr->f1D4[1] = dir;
            dir -= 3.9269909858703613f;
            if (mode != 0) {
                dist = 10.0f;
            }
        }
        break;
    }
    if (dist != 0.0f) {
        out[0] += (func_002E8648(dir) - func_002E89C0(dir)) * dist;
        out[2] += (func_002E89C0(dir) + func_002E8648(dir)) * dist;
    }
}

int MsSetChrDirF(int id, float dir);

void MsSetChrPosAfterSummon(int summoner, int unusedId, int unusedFlag)
{
    float pos[4];
    int flag = 1;
    int i;
    BtlChr *chr;

    for (i = 0; i < 7; i++) {
        u8 id = g_BtlParty[i];

        if (id == 0xFF) {
            continue;
        }
        chr = MsGetChr(id);
        msSetEndDir(chr);
        switch (chr->modelId) {
        case 0x3001:
        case 0x3002:
        case 0x3003:
        case 0x3004:
        case 0x3006:
        case 0x3007:
        case 0x3008:
        case 0x3009:
        case 0x300A:
        case 0x300B:
            flag = 0;
            break;
        }
        chr->adjustPos = 0;
        chr->params.actionsTaken = 0;
        chr->directionFramesLeft = 0;
        chr->fD5 = 0;
        MsGetChrBtlPos(id, pos);
        MsSetChrPosReset(id, pos);
        MsSetChrDirF(id, chr->f1D4[chr->f1D1]);
        MsSetChrVisibleAppear(id, 1);
        MsStatusEffectCheck(id);
    }
    chr = MsGetChr(summoner);
    msSetChrBodyHit(chr, 3, 0);
    msSetEndDir(chr);
    chr->battlePosition.kind = 0xD;
    MsPushBtlPos(chr);
    MsRegSEfade(summoner, chr->fC36, 0x14);
    MsSetBtlChrWeight(summoner, 1);
    if (flag != 0) {
        MsSetMotion(summoner, 1, 1, 0, 1, 0, 0);
    } else {
        chr->directionChangeFlag = 1;
        MsGetChrBtlPos(summoner, pos);
        MsSetChrPosReset(summoner, pos);
        MsSetMotion(summoner, 0, 1, 0, 1, 0, 0);
    }
}
