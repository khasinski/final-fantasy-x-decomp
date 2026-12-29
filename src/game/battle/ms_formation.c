/* tu_182 0x1b3388-0x1b4100: medium; ~Ms (config/tu_map.tsv) */
/* Two tables of the battle data. The first part looks up the encounter list: area, group and member, for the code in
 * ms_battle.c that picks and starts battles. The second part reads battle positions from the formation table of the
 * scene: places of party, aeons and monsters, their escape places, and the place of the summoner beside each aeon. It
 * also puts the characters in place after an aeon was summoned. */
#include "common.h"
#include "vu0.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/battle_excel.h"
#include "ffx/field_particle.h"
#include "ffx/battle_party_stats.h"
#include "ffx/yi_snd_req.h"

void MsCopyPointsOffset(u8 *src_base, u8 *dst_base, int idx);
void MsAddPoint(float *dst, float *a, float *b);
void MsDivVector(float *v, float s);
float cosf(float x);
float sinf(float x);

void MsBtlListInit(void) {
    GsTbl *t = btl.btlSceneTable;

    btl.fieldCount = (u32)(t->off8 - t->off4) / sizeof(BattleFieldEntry);
    btl.fields = (BattleFieldEntry *)((u8 *)t + t->off4);
    btl.encounterData = (u8 *)t + t->off8;
}

BattleFieldEntry *MsBtlListField(int i) {
    if (i < 0 || i >= btl.fieldCount) {
        i = 0;
    }
    return btl.fields + i;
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
    BattleFieldEntry *field = MsBtlListField(id);
    BattleEncounterTable *enc = MsBtlListEncount(id);
    BattleEncounterGroup *grp;
    int base;
    int i;

    if (*group < 0 || *group >= enc->groupCount) {
        *group = 0;
    }
    base = 0;
    for (i = 0; i < *group; i++) {
        base += MsBtlListGroup(id, i)->memberCount;
    }
    grp = MsBtlListGroup(id, *group);
    if (*member < 0 || *member >= grp->memberCount) {
        *member = 0;
    }
    return field->memberBase + base + *member;
}

int MsBtlListFieldNum(int id) {
    int r = -1;
    int i;
    for (i = 0; i < btl.fieldCount; i++) {
        if (btl.fields[i].id == id && id > 0) {
            r = i;
            break;
        }
    }
    return r;
}

int MsBtlGetPos(int mode, BtlChr *chr, int formation, int type, int idx, float *out) {
    BattleFormation *p = g_MsBtlFormationTable;
    u8 *base = (u8 *)p;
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
            fptr = (float *)base;
            fptr = (float *)((u8 *)fptr + ((BattleFormationFull *)p)->scalarOffset);
            fptr += idx;
        }
        break;
    case 12:
        if (out != 0) {
            MsGetSummonerPos(chr, idx, 0, out);
        }
        return 0;
    case 13:
        if (out != 0) {
            MsGetSummonerPos(chr, idx, 1, out);
        }
        return 0;
    case 14:
        if (out != 0) {
            MsGetSummonerPos(chr, idx, 2, out);
        }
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

void MsSelectRandomFormation(int partyCount)
{
    BattleFormation *p = (BattleFormation *)btl.sceneBanks[0].data;
    int n = p->formationCount;
    int first = -1;
    int last = -1;
    int idx;

    for (idx = 0; idx < n; idx++, p++) {
        if (p->partyCount == partyCount) {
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
    idx = first + MsRnd() % (last - first);
    btl.selectedFormation = idx + 1;
    MsCopyPointsOffset(btl.sceneBanks[0].data, btl.sceneBanks[1].data, idx);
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
        r = MsRnd() % p->scalarCount;
    }
}

s8 MsBtlGetFormationCount(void) {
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
    dir = c->battleDirections[c->battleDirectionIndex] - 0.7853981852531433f;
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
                d = c->battleDirections[c->battleDirectionIndex];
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
            chr->battleDirections[1] = dir;
            dir -= 3.9269909858703613f;
            if (mode != 0) {
                dist = 10.0f;
            }
        }
        break;
    }
    if (dist != 0.0f) {
        out[0] += (cosf(dir) - sinf(dir)) * dist;
        out[2] += (sinf(dir) + cosf(dir)) * dist;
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
        chr->moveMode = 0;
        MsGetChrBtlPos(id, pos);
        MsSetChrPosReset(id, pos);
        MsSetChrDirF(id, chr->battleDirections[chr->battleDirectionIndex]);
        MsSetChrVisibleAppear(id, 1);
        MsStatusEffectCheck(id);
    }
    chr = MsGetChr(summoner);
    msSetChrBodyHit(chr, 3, 0);
    msSetEndDir(chr);
    chr->battlePosition.kind = 0xD;
    MsPushBtlPos(chr);
    MsRegSEfade(summoner, chr->magicSound, 0x14);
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
