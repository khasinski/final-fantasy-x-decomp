/* tu_203 0x1d8c28-0x1dbb50: low; ~Ms (config/tu_map.tsv) */
#define MsInsertInputCue _hdr_MsInsertInputCue
#define MsInsertCommandCue _hdr_MsInsertCommandCue
#include "common.h"
#include "ffx/battle_core_ext.h"
#include "ffx/battle_excel.h"
#include "ffx/battle_tables.h"
#include "ffx/battle_number_event.h"
#include "ffx/battle_party_stats.h"
#undef MsInsertCommandCue
#undef MsInsertInputCue

extern char g_MsSpecialMemLabel[];
extern s8 g_BtlSpecialKind;
int yiDisposeAnimDObj(int a, int b);
void yiSetRotTransDObj(int id, float *rot, float *tr);
void Yn_SeaSetUvSpd(float x, float z);
float MsNearRag(float a, float b);
void MsRotMatrixX(void *dst, void *src, float a);
void MsRotMatrixY(void *dst, void *src, float a);
void MsRotMatrixZ(void *dst, void *src, float a);
void MsApplyMatrix(void *dst, void *mat, void *src);
void MsAddPoint(float *dst, float *a, float *b);
struct Chr;
void Ch_OptposGet(struct Chr *chr, int index, void *dst);
int MsGetNextCTB(BtlChr *c, int a, int b, int d);
void MsUseChrMpLimit(int id);
void MsCheckLimitUp(int id, BtlChr *c);
int MsCheckStatusAfterInput(void);
int MsCheckStatusAfterAction(int id, BtlChr *c);
void MsDefenseEndProcess(void);
void MsSpecialChrMatrix(float *rot, float unused);


int MsCheckCommandCue(int id, int sub)
{
    int n = D_003172F0.commandQueue.count;
    BattleCommand *p = D_003172F0.commandQueue.entries;
    int i;

    for (i = 0; i < n; i++, p++) {
        if (p->id == id && p->sub == sub) {
            return 0;
        }
    }
    return 1;
}

int MsCheckCommandCue2(int id, int hi)
{
    int n = D_003172F0.commandQueue.count;
    BattleCommand *p = D_003172F0.commandQueue.entries;
    int i;

    hi &= 0xF0;
    for (i = 0; i < n; i++, p++) {
        if (p->id == id && (p->f7 & 0xF0) == hi) {
            return 0;
        }
    }
    return 1;
}

int MsCheckCommandCueExe(int id) {
    BtlChr *c = MsGetChr(id);
    int i;
    GameState *g = &D_003172F0;
    int n = g->commandQueue.count;
    BattleCommand *e = g->commandQueue.entries;
    for (i = 0; i < n; i++, e++) {
        if (e->id == id && c->fAA5 != i && (e->f7 & 0xF0) != 0x40) {
            return 1;
        }
    }
    return 0;
}


int MsRegistCommandCue(int id, BattleCommand *p, int a, int b, int c)
{
    int n = D_003172F0.commandQueue.count;
    if (n < 0x3E) {
        BtlChr *ch = MsGetChr(id);
        BattleCommand *e = &D_003172F0.commandQueue.entries[n];
        ch->fAA7++;
        *e = *p;
        e->f7 = b;
        e->sub = c;
        e->f4 = 0;
        e->actionIndex = 0;
        e->reflectStep = 0;
        e->f6 = a;
        e->id = id;
        MsUseItem(id, p, -1);
        D_003172F0.commandQueue.count = n + 1;
        return -1;
    }
    return 0;
}

int MsInsertCommandCue(int id, u8 *p, int a, int b, int c, int d, int e)
{
    int n = D_003172F0.commandQueue.count;
    if (n < 0x3E) {
        int found = 1;
        int pos = 0;
        int i;
        BtlChr *ch;
        BattleCommand *ent;

        if (MsBtlChrNumCheck(e) != 0) {
            pos = MsGetChr(e)->fAA5;
            if (pos != 0xFF) {
                ent = &D_003172F0.commandQueue.entries[pos];
                if (ent->id == e) {
                    pos++;
                    found = 0;
                }
            }
        }
        if (found != 0) {
            ent = g_BtlCommandCue.entries;
            pos = 0;
            for (i = 0; i < n; i++, ent++) {
                if (ent->f4 == 0) {
                    pos = i;
                    break;
                }
            }
        }
        if ((b & 0xF0) != 0) {
            ent = &g_BtlCommandCue.entries[pos];
            for (i = pos; i < n; i++, ent++) {
                if ((ent->f7 & 0xF0) == 0 || ent->f7 > b) {
                    pos = i;
                    break;
                }
            }
            if (i == n) {
                pos = i;
            }
        }
        ent = g_BtlCommandCue.entries;
        for (i = n; i > pos; i--) {
            BattleCommand *dst = &ent[i];
            BattleCommand *src = dst - 1;
            *dst = *src;
        }
        ch = MsGetChr(id);
        ch->fAA7++;
        ent = &g_BtlCommandCue.entries[pos];
        *ent = *(BattleCommand *)p;
        ent->f7 = b;
        ent->sub = c;
        ent->f4 = d;
        ent->actionIndex = 0;
        ent->reflectStep = 0;
        ent->f6 = a;
        ent->id = id;
        MsUseItem(id, (BattleCommand *)p, -1);
        D_003172F0.commandQueue.count = n + 1;
        return -1;
    }
    return 0;
}

BattleCommand *MsGetCommandCue(void)
{
    if (D_003172F0.commandQueue.count > 0) {
        return D_003172F0.commandQueue.entries;
    }
    return 0;
}

int MsDeleteCommandCue(int id, int idx, int flag)
{
    BattleCommandQueue *tbl = &g_BtlCommandCue;
    int n = tbl->count;
    BtlChr *chr;
    int i;
    int dst;
    int deleted;

    if (n > 0 && idx != 0xFF) {
        chr = MsGetChr(id);
        for (i = 0, dst = 0, deleted = 0; i < n; i++) {
            if (i == idx && tbl->entries[i].id == id) {
                if (i == chr->fAA5) {
                    if (flag != 0) {
                        goto keep; /* DEBT(GOTO): fall into keep path when active slot is protected by flag */
                    }
                    chr->fAA5 = 0xFF;
                }
                chr->params.mimicPending = 0;
                deleted++;
                chr->params.mixResolved = 0;
                chr->fAA7--;
                chr->commandType = 0;
            } else {
            keep:
                if (i != dst) {
                    tbl->entries[dst] = tbl->entries[i];
                }
                dst++;
            }
        }
        if (deleted > 0) {
            n--;
            g_BtlCommandCueCount = n;
        }
        return deleted;
    }
    return 0;
}

int MsCleanCommandCue(int a, int b) {
    int sum = 0;
    int i;
    for (i = g_BtlCommandCueCount - 1; i >= 0; i--) {
        sum += MsDeleteCommandCue(a, i, b);
    }
    return sum;
}

BattleCommand *MsGetChrCommand(int id)
{
    BtlChr *c = MsGetChr(id);

    if (c->fAA5 != 0xFF) {
        return &g_BtlCommandCue.entries[c->fAA5];
    }
    return &c->f3EC;
}

BattleCommand *MsGetChrCommand2(int id)
{
    BtlChr *c = MsGetChr(id);

    if (c->fAA5 != 0xFF) {
        return &g_BtlCommandCue.entries[c->fAA5];
    }
    return 0;
}

int MsExeComandCue(int id, int v) {
    BattleCommandQueue *t = &g_BtlCommandCue;
    int r = 0;
    if (t->count > 0) {
        BtlChr *c = MsGetChr(id);
        if (c->fAA5 != 0xFF) {
            BattleCommand *e = &t->entries[c->fAA5];
            if (e->id == id) {
                e->f4 = v;
                r = 1;
            }
        }
    }
    return r;
}

int MsUseItem(int id, BattleCommand *e, int v) {
    int n = 0;
    int i;
    int tmp;
    BattleAction *s = e->actions;
    for (i = 0; i < e->actionCount; s++, i++) {
        MsGetCommand(id, 0, -1, s, &tmp);
        if (tmp == 0x311E) break;
        if ((tmp >> 12) == 2 && MsGetRamChrMonster(id) == 0) {
            n += MsSaveItemUse(tmp, v);
        }
    }
    return n;
}

int MsCheckNoInputCue(int id, int sub)
{
    int n = D_003172F0.commandQueue.inputCount;
    GsEnt8 *p = D_003172F0.ent8;
    int i;

    for (i = 0; i < n; i++, p++) {
        if (p->id == id && p->sub == sub) {
            return 0;
        }
    }
    return 1;
}

int MsCheckInputCueExe(int id)
{
    int n;
    GsEnt8 *p;
    int i;

    MsGetChr(id);
    n = D_003172F0.commandQueue.inputCount;
    p = D_003172F0.ent8;
    for (i = 0; i < n; i++, p++) {
        if (p->id == id && (p->f4 & 0xF0) != 0x40) {
            return 1;
        }
    }
    return 0;
}

int MsRegistInputCue(int id, int a, int b, int c) {
    int n = D_003172F0.commandQueue.inputCount;
    if (n < 0x3E) {
        BtlChr *ch = MsGetChr(id);
        GsEnt8 *e = &D_003172F0.ent8[n];
        ch->fAA6++;
        e->f4 = a;
        e->id = id;
        e->sub = c;
        e->f2 = b;
        e->f3 = 0;
        D_003172F0.commandQueue.inputCount = n + 1;
        return -1;
    }
    return 0;
}

int MsInsertInputCue(int id, int a, int b, int c, int d, int e)
{
    int n = D_003172F0.commandQueue.inputCount;
    if (n < 0x3E) {
        int found = 1;
        int pos = 0;
        int i;
        BtlChr *ch;
        GsEnt8 *ent;

        if (MsBtlChrNumCheck(d) != 0) {
            pos = MsGetChr(d)->fAA4;
            if (pos != 0xFF) {
                ent = &D_003172F0.ent8[pos];
                if (ent->id == d) {
                    pos++;
                    found = 0;
                }
            }
        }
        if (found != 0) {
            ent = (GsEnt8 *)g_BtlInputCue.e;
            pos = 0;
            for (i = 0; i < n; i++, ent++) {
                if (ent->f3 == 0) {
                    pos = i;
                    break;
                }
            }
        }
        if ((a & 0xF0) != 0) {
            ent = (GsEnt8 *)&g_BtlInputCue.e[pos];
            for (i = pos; i < n; i++, ent++) {
                if ((ent->f4 & 0xF0) == 0 || ent->f4 > a) {
                    pos = i;
                    break;
                }
            }
            if (i == n) {
                pos = i;
            }
        }
        ent = (GsEnt8 *)g_BtlInputCue.e;
        for (i = n; i > pos; i--) {
            ent[i] = ent[i - 1];
        }
        ch = MsGetChr(id);
        ch->fAA6++;
        ent = (GsEnt8 *)&g_BtlInputCue.e[pos];
        ent->f4 = a;
        ent->id = id;
        ent->f2 = b;
        ent->f3 = e;
        ent->sub = c;
        if (c == 0) {
            ch->params.ctb = 0;
        }
        g_BtlInputCue.id = n + 1;
        return -1;
    }
    return 0;
}

GsEnt8 *MsGetInputCue(void)
{
    if (D_003172F0.commandQueue.inputCount > 0) {
        return D_003172F0.ent8;
    }
    return 0;
}

int MsDeleteInputCue(int id, int idx, int a2, int flag)
{
    Ent3174A0 *tbl = g_BtlInputCue.e;
    int n = g_BtlInputCue.id;
    if (n > 0 && idx != 0xFF) {
        int act = 0;
        BtlChr *chr = MsGetChr(id);
        int i;
        int dst;
        int deleted;

        for (i = 0, dst = 0, deleted = 0; i < n; i++) {
            if (i == idx && tbl[i].b0 == id) {
                if (i == chr->fAA4) {
                    if (flag != 0) {
                        goto keep; /* DEBT(GOTO): preserve ee-gcc CFG */
                    }
                    chr->fAA4 = 0xFF;
                }
                act = 1;
                D_003172F0.commandGil = 0;
                chr->fAA6--;
                MsDefenseEndProcess();
                MsCheckStatusAfterInput();
                MsCheckLimitUp(id, chr);
                if (tbl[i].b1 == 0) {
                    chr->params.ctb += MsGetNextCTB(chr, chr->fAA8, chr->params.statusTurns[BTL_HASTE], chr->params.statusTurns[BTL_SLOW]);
                    MsCheckStatusAfterAction(id, chr);
                    MsUseChrMpLimit(id);
                    if (a2 != 0 && ((chr->params.statusFlags >> BTL_ST_POISON) & 1) && chr->condition.bytes.death == 0 && chr->participation.bytes.active != 0 && *(u8 *)&chr->fAB8 == 0) {
                        D_003172F0.f2114 = id;
                    }
                }
                deleted++;
            } else {
            keep:
                if (i != dst) {
                    tbl[dst] = tbl[i];
                }
                dst++;
            }
        }
        if (deleted > 0) {
            n -= deleted;
            g_BtlInputCueCount = n;
        }
        if (act != 0) {
            MsActionRequest(id, 0xFF, 6, 0, 0, 0);
        }
        return deleted;
    }
    return 0;
}

int MsCleanInputCue(int a, int b) {
    int sum = 0;
    int i;
    for (i = g_BtlInputCueCount - 1; i >= 0; i--) {
        sum += MsDeleteInputCue(a, i, 0, b);
    }
    return sum;
}

int MsExeInputCue(int id, int v) {
    int r = 0;
    if (g_BtlInputCue.id > 0) {
        BtlChr *c = MsGetChr(id);
        if (c->fAA4 != 0xFF) {
            Ent3174A0 *e = &g_BtlInputCue.e[c->fAA4];
            if (e->b0 == id) {
                e->b3 = v;
                r = 1;
            }
        }
    }
    return r;
}

int MsCheckTurnInputCue(int id) {
    int r = 0;
    if (g_BtlInputCue.id > 0) {
        BtlChr *c = MsGetChr(id);
        if (c->fAA4 != 0xFF) {
            Ent3174A0 *e = &g_BtlInputCue.e[c->fAA4];
            if (e->b0 == id) {
                r = e->b2 != 0;
            }
        }
    }
    return r;
}

void MsCheckInputCuePos(int id) {
    GameState *g = &D_003172F0;
    GsEnt8 *e = g->ent8;
    if (g->commandQueue.inputCount > 0) {
        if (e->f3 != 0 && g->ent8[0].id == id) {
            BtlChr *c = MsGetChr(id);
            if (c->fAA4 == 0xFF) {
                c->fAA4 = 0;
            }
        }
    }
}

s8 MsBattleSpecialCameraKind(void) {
    if (D_003172F0.f1752 == 1 && (s8)D_003172F0.f17 == 0) {
        return D_003172F0.f16;
    }
    return 0;
}

void MsBattleSpecialCameraPause(int v)
{
    if (D_003172F0.f18 == 0) {
        D_003172F0.f18 = 1;
        D_003172F0.f19 = D_003172F0.f17;
    }
    D_003172F0.f17 = v;
}

void MsBattleSpecialCameraFree(void)
{
    if (D_003172F0.f18 != 0) {
        D_003172F0.f18 = 0;
        D_003172F0.f17 = D_003172F0.f19;
    }
}

void MsBattleSpecialInit(int mode)
{
    Blk662D28 *p;
    int i;

    g_BtlSpecialMem = 0;
    switch (mode) {
    case 1:
        func_0019D0B0();
        func_0019D0B8();
        p = user_malloc(0x870, 5, g_MsSpecialMemLabel, -1);
        g_BtlSpecialMem = p;
        p->f838 = 0.002f;
        p->up = 0;
        p->f854 = 0;
        p->f850 = 0;
        p->f83C = 0;
        p->f840 = 0;
        p->f864 = 0;
        p->f834 = 0;
        p->f844 = 0;
        p->f848 = 0;
        p->f84C = 0;
        p->f858 = 0;
        p->f85C = 0;
        {
            s32 *q = &p->rotation.words[4];
            for (i = 0; i < 4; i++, q++) {
                q[-4] = 0;
                q[0] = 0;
            }
        }
        for (i = 0; i < 3; i++) {
            yiDisposeAnimDObj(i + 0x1C, -1);
        }
        break;
    case 2:
        p = user_malloc(0x870, 5, g_MsSpecialMemLabel, -1);
        g_BtlSpecialMem = p;
        p->up = 0;
        p->f844 = 0;
        break;
    case 3:
        p = user_malloc(0x870, 5, g_MsSpecialMemLabel, -1);
        g_BtlSpecialMem = p;
        p->up = 0;
        p->f844 = 0;
        break;
    default:
        mode = 0;
        break;
    }
    D_003172F0.f16 = mode;
}

void MsBattleSpecialFree(void) {
    switch (D_003172F0.f16) {
    case 1:
        MsScreenResetShake(0);
        MsSetNormalUpVector(g_BtlSpecialMem->up);
        user_free(g_BtlSpecialMem, 5);
        g_BtlSpecialMem = 0;
        break;
    case 2:
        Yn_SeaResetMatrix();
        MsSetNormalUpVector(g_BtlSpecialMem->up);
        user_free(g_BtlSpecialMem, 5);
        g_BtlSpecialMem = 0;
        break;
    case 3:
        Yn_SeaResetMatrix();
        MsSetNormalUpVector(g_BtlSpecialMem->up);
        user_free(g_BtlSpecialMem, 5);
        g_BtlSpecialMem = 0;
        break;
    }
    D_003172F0.f16 = 0;
}

#define SP g_BtlSpecialMem

void MsBattleSpecial(void)
{
    float pos0[4];
    float v1[4];
    float rot[4];
    float tr[4];
    float mat[16];
    float ang;
    sptr handle;
    Chr *ch;
    int n;
    int i;
    float f22, f23, f21, f25;

    switch (g_BtlSpecialKind) {
    case 1:
        ch = MsGetChrHandle(0x17);
        handle = Yn_PSimGetHandle(0);
        ang = 1.569738f;
        if (ch != 0) {
            pos0[0] = 63.0f;
            pos0[1] = -60.0f;
            pos0[2] = 267.0f;
            Ch_OptposGet(ch, 0xE, v1);
            Yn_PSimSetPos((void *)handle, 1, v1);
            Ch_GetPos(ch, &v1[0], &v1[1], &v1[2]);
            MsVectorRect2Polar(v1, 0, &ang, 0, 0);
            ang = MsNearRag(0.0f, ang);
        }
        f25 = ang;
        n = (int)((f25 - 1.569738) * 100.0);
        f22 = (float)n;
        f23 = f22 * 0.001953125f;
        f21 = (float)(5 - SP->f854) / 5.0f;
        if (f23 < SP->rotation.pair.current.roll) {
            SP->f838 = (float)(SP->f838 - 0.00013);
            ang = SP->rotation.pair.current.roll - f23;
        } else if (f23 > SP->rotation.pair.current.roll) {
            SP->f838 = (float)(SP->f838 + 0.00013);
            ang = f23 - SP->rotation.pair.current.roll;
        }
        SP->f838 = (float)(SP->f838 * 0.96);
        if (SP->f850 == n) {
            if ((SP->f83C < 0.0f && SP->f838 > 0.0f) || (SP->f83C > 0.0f && SP->f838 < 0.0f)) {
                if (SP->f854 <= 0) {
                    SP->f854++;
                }
            }
        } else {
            SP->f854 = 0;
        }
        SP->f838 *= f21;
        SP->rotation.pair.target.roll += SP->f838;
        SP->rotation.pair.current.roll += (MsNearRag(SP->rotation.pair.current.roll, SP->rotation.pair.target.roll) - SP->rotation.pair.current.roll) * 0.0625f;
        SP->rotation.pair.current.roll = MsNearRag(0.0f, SP->rotation.pair.current.roll);
        SP->f83C = SP->f838;
        SP->f850 = n;
        if (--SP->f858 < 0) {
            SP->f858 = (brnd(3) & 0x1F) + 0x78;
            SP->f85C = SP->f860 = (brnd(3) & 7) + 0x14;
            SP->f84C = 0.0f;
        }
        SP->f84C += 3.14;
        SP->f834 = MsNearRag(0.0f, (float)(SP->f834 + 0.0004));
        SP->f848 += 0.04;
        {
            Blk662D28 *q = SP;
            q->f844 = (func_002E89C0(q->f848) + 1.0) * 3.0;
        }
        {
            Blk662D28 *q = SP;
            if (q->f85C > 0) {
                double tmp;
                q->f85C--;
                tmp = q->f844;
                q->f844 = tmp + (func_002E8648(SP->f84C) + 1.0) * SP->f85C / SP->f860 * 0.0625;
            }
        }
        f21 = f22 / 100.0f;
        for (i = 0; i < 3; i++) {
            SP->rotation.pair.target.yaw[i] += f21 / (float)(0x100 - i * 0x20);
            SP->rotation.pair.current.yaw[i] += (MsNearRag(SP->rotation.pair.current.yaw[i], SP->rotation.pair.target.yaw[i]) - SP->rotation.pair.current.yaw[i]) * 0.25f;
            SP->rotation.pair.current.yaw[i] = MsNearRag(0.0f, SP->rotation.pair.current.yaw[i]);
            rot[0] = 0.0f;
            rot[1] = MsNearRag(0.0f, SP->rotation.pair.current.yaw[i] + SP->f834);
            rot[2] = SP->rotation.pair.current.roll;
            rot[3] = 1.0f;
            tr[0] = 0.0f;
            tr[1] = 0.0f;
            tr[2] = 0.0f;
            tr[3] = 1.0f;
            yiSetRotTransDObj(i + 0x1C, rot, tr);
        }
        f23 = SP->f840 - ang;
        SP->f840 = ang;
        if (f23 < 0.0f) {
            f23 = -f23;
        }
        f23 = 6.0f - f23 * 200.0f;
        if (f23 < 0.0f) {
            f23 = 0.0f;
        }
        SP->f800 = 0.0f;
        SP->f804 = SP->rotation.pair.current.yaw[1];
        SP->f808 = SP->rotation.pair.current.roll;
        SP->f80C = 1.0f;
        tr[0] = 0.0f;
        tr[1] = 0.0f;
        tr[2] = 0.0f;
        tr[3] = 1.0f;
        Yn_SeaSetPos(tr);
        Yn_SeaSetAng(&SP->f800);
        Yn_SeaSetUvSpd(-func_002E89C0(SP->f804) * f23, -func_002E8648(SP->f804) * f23);
        SP->f864 = (float)(SP->f864 - f23 * 0.03);
        rot[0] = MsNearRag(0.0f, SP->f864);
        rot[1] = 0.0f;
        rot[2] = 0.0f;
        rot[3] = 1.0f;
        tr[0] = 0.0f;
        tr[1] = -20.0f;
        tr[2] = -140.0f;
        tr[3] = 1.0f;
        yiSetRotTransDObj(2, rot, tr);
        rot[0] = 0.0f;
        rot[1] = 3.1415927f;
        rot[2] = 0.0f;
        rot[3] = 1.0f;
        tr[0] = pos0[0];
        tr[1] = pos0[1];
        tr[2] = pos0[2];
        tr[3] = 1.0f;
        yiSetRotTransDObj(0x15, rot, tr);
        rot[1] = -1.5707964f - f25;
        rot[1] = MsNearRag(0.0f, rot[1]);
        yiSetRotTransDObj(0x14, rot, tr);
        tr[0] = 0.0f;
        tr[1] = -13.3f;
        tr[2] = -12.0f;
        tr[3] = 1.0f;
        sceVu0UnitMatrix(mat);
        MsRotMatrixY(mat, mat, -rot[1]);
        MsRotMatrixZ(mat, mat, -rot[2]);
        MsRotMatrixX(mat, mat, -rot[0]);
        MsApplyMatrix(tr, mat, tr);
        MsAddPoint(tr, tr, pos0);
        Yn_PSimSetPos((void *)handle, 0, tr);
        rot[0] = 0.0f;
        rot[1] = 3.1415927f;
        rot[2] = 0.0f;
        rot[3] = 1.0f;
        tr[0] = -61.0f;
        tr[1] = -60.0f;
        tr[2] = 267.0f;
        tr[3] = 1.0f;
        yiSetRotTransDObj(0x18, rot, tr);
        yiSetRotTransDObj(0x19, rot, tr);
        yiSetRotTransDObj(0x1A, rot, tr);
        MsSpecialChrMatrix(&SP->f800, 0.0f);
        break;
    case 2:
        MsGetChr(0x14);
        ch = MsGetChrHandle(0x14);
        if (ch != 0) {
            MsSpecialSeaMatrix(ch, 0xE, g_BtlSpecialMem);
        }
        Yn_SeaSetUvSpd(0.0f, 6.0f);
        break;
    case 3:
        MsGetChr(0x14);
        ch = MsGetChrHandle(0x14);
        if (ch != 0) {
            MsSpecialSeaMatrix(ch, 5, g_BtlSpecialMem);
        }
        Yn_SeaSetUvSpd(0.0f, 6.0f);
        break;
    }
}
#undef SP

void MsSpecialSeaMatrix(Chr *a, int b, Blk662D28 *work)
{
    Ch_OptposGetMatrix(a, b, 0, work->mat7C0);
    MsVectorNormal(work->mat7C0, work->mat7C0);
    MsVectorNormal(work->mat7C0 + 4, work->mat7C0 + 4);
    MsVectorNormal(work->mat7C0 + 8, work->mat7C0 + 8);
    Yn_SeaSetMatrix(work->mat7C0);
}

void MsSpecialChrMatrix(float *rot, float unused)
{
    float pos[4];
    float tmp[16];
    float ang;
    int i;

    if (g_BtlSpecialMem != 0) {
        for (i = 0; i < 31; i++) {
            BtlChr *c = MsGetChr(i);
            Chr *ch = c->chr;
            float *m;

            if (ch == 0 || c->f32 != 0 || c->f12 != 0) {
                continue;
            }
            Ch_GetPos(ch, &pos[0], &pos[1], &pos[2]);
            m = g_BtlSpecialMem->chrMatrix[i];
            sceVu0UnitMatrix(tmp);
            MsRotMatrixZ(tmp, tmp, rot[2]);
            MsRotMatrixX(tmp, tmp, rot[0]);
            MsApplyMatrix(pos, tmp, pos);
            sceVu0UnitMatrix(m);
            m[0] = (float)(c->f60 * 0.01);
            m[5] = (float)(c->f64 * 0.01);
            m[10] = (float)(c->f68 * 0.01);
            MsGetChrDir(i, &ang);
            ang += 1.5707964f;
            MsRotMatrixY(m, m, ang);
            MsRotMatrixZ(m, m, rot[2]);
            MsRotMatrixX(m, m, rot[0]);
            m[12] = pos[0];
            m[13] = pos[1];
            m[14] = pos[2];
            Ch_SetOrgMatrix(ch, m);
        }
    }
}

void MsTransSpPos(int a, float *pos) {
    float mat[16];

    switch (g_BtlSpecialKind) {
    case 1:
        sceVu0UnitMatrix(mat);
        pos[1] -= g_BtlSpecialMem->f844;
        if (a != 0) {
            MsRotMatrixX(mat, mat, -g_BtlSpecialMem->f800);
            MsRotMatrixZ(mat, mat, -g_BtlSpecialMem->f808);
        } else {
            MsRotMatrixZ(mat, mat, g_BtlSpecialMem->f808);
            MsRotMatrixX(mat, mat, g_BtlSpecialMem->f800);
        }
        MsApplyMatrix(pos, mat, pos);
        break;
    case 2:
    case 3:
        g_BtlSpecialMem->mat7C0[12] = 0.0f;
        g_BtlSpecialMem->mat7C0[13] = 0.0f;
        g_BtlSpecialMem->mat7C0[14] = 0.0f;
        MsApplyMatrix(pos, g_BtlSpecialMem->mat7C0, pos);
        break;
    }
}

void MsSpCameraProcess(float *at, float *eye, V2Vec4 *up) {
    if (g_BtlSpCameraOn != 0) {
        MsTransSpPos(0, at);
        MsTransSpPos(0, eye);
        g_BtlSpecialMem->up = &up->vec;
        MsSetNormalUpVector(&up->vec);
        MsTransSpPos(0, up->f);
    }
}

void MsSetSleepRecoverFlag(BtlChr *c)
{
    if (c->params.statusTurns[BTL_SLEEP] != 0) {
        c->sleepRecoverFlag = 1;
        c->f1CF = 1;
    }
}

int MsCheckChrHitMotionAll(void)
{
    int i;
    BtlChr *c;

    for (i = 0; i < 31; i++) {
        c = MsGetChr(i);
        if (c->participation.bytes.active != 0 && c->hitTerminateFlag != 0 && c->params.statusTurns[BTL_REGEN] != 0) {
            return -1;
        }
    }
    return 0;
}

int MsCheckSetMotion(BtlChr *c, int mode) {
    int r = 0;
    if (c->adjustPos == 0 && c->params.statusTurns[BTL_SLEEP] == 0) {
        s8 f;
        u8 k;
        switch (mode) {
        case 1:
            f = c->fF2; k = c->fB0;
            if (f == 0 || k == 0x28 || k == 0x29) r = 1;
            break;
        case 2:
            f = c->fF2; k = c->fB0;
            if (f == 0 && k != 0x28 && k != 0x29) r = 1;
            break;
        default:
            if (c->fF2 == 0) r = 1;
            break;
        }
    }
    return r;
}

void MsStatusEndMotion(int a, BtlChr *c)
{
    if (MsCheckSetMotion(c, 1)) {
        c->hitTerminateFlag = 1;
        MsSetMotion(a, 0x36, 1, 0, 1, 0, 0);
    }
}

int MsCheckStatusBeforeAction(int id, BtlChr *c)
{
    int i;

    if (c->participation.bytes.active != 0 && c->params.commandInputActive == 0) {
        u8 *st;
        BattleStatusEffect *e;

        for (i = 0; i < 31; i++) {
            BtlChr *d = MsGetChr(i);
            if (d->params.statusTurns[BTL_REGEN] != 0 && d->participation.bytes.active != 0 && d->params.currentHp > 0 && (d->condition.packed & BATTLE_DEATH_OR_STONE_MASK) == 0) {
                int val = ((u32)(d->params.maxHp * d->params.regenCounter) >> 8) + 100;
                if (val > 0) {
                    d->captureOnDeath = 0;
                    if ((d->params.statusFlags >> BTL_ST_ZOMBIE) & 1) {
                        d->actionSourceId = i;
                        MsSubHP(i, d, val, val, 0, 1, d->regenDamageFlag != 0 ? 0x81 : 1);
                        MsSetChrWeak(i, -1);
                        MsCheckAutoStatus(i, d);
                        if (MsDamageCheckDeath(i, i, 0, 1) == 0) {
                            MsDamageSetMotion(i, 8, 1);
                        }
                    } else {
                        val = -val;
                        MsSubHP(i, d, val, val, 0, 1, 3);
                        MsSetChrWeak(i, -1);
                        MsCheckAutoStatus(i, d);
                        if (MsCheckSetMotion(d, 2) != 0) {
                            MsDamageSetMotion(i, 2, 1);
                        }
                    }
                }
                d->params.regenCounter = 0;
            }
        }
        st = c->params.statusTurns;
        e = D_0031FA50.timed;
        for (i = 0; i < 13; i++, e++) {
            u8 v = st[i];
            if ((u32)(v - 1) < 0xFD && (e->flags & BTL_TICK_ROUND)) {
                st[i] = v - 1;
                if (e->flags & BTL_UPDATE_ROUND_EFFECT) {
                    MsStatusEffect(id, c, e, v - 1, c->statusEffects);
                }
            }
        }
    }

    if (((c->params.statusFlags2 >> BTL_ST2_DEFEND) & 1) && !((c->params.autoStatus.flags2 >> 11) & 1)) {
        c->params.statusFlags2 &= ~0x800;
        MsStatusEndMotion(id, c);
    }
    if (((c->params.statusFlags2 >> BTL_ST2_GUARD) & 1) && !((c->params.autoStatus.flags2 >> 12) & 1)) {
        c->params.statusFlags2 &= ~0x1000;
    }
    if (((c->params.statusFlags2 >> BTL_ST2_SENTINEL) & 1) && !((c->params.autoStatus.flags2 >> 13) & 1)) {
        c->params.statusFlags2 &= ~0x2000;
        MsStatusEndMotion(id, c);
    }
    if (((c->params.statusFlags2 >> BTL_ST2_SHIELD) & 1) && !((c->params.autoStatus.flags2 >> 6) & 1)) {
        c->params.statusFlags2 &= ~0x40;
        MsStatusEndMotion(id, c);
    }
    if (((c->params.statusFlags2 >> BTL_ST2_BOOST) & 1) && !((c->params.autoStatus.flags2 >> 7) & 1)) {
        c->params.statusFlags2 &= ~0x80;
    }

    MsThreatOff(id, c);
    return 0;
}

int MsCheckRegenBeforeAction(BtlChr *c) {
    int a = 0;
    int b = 0;
    int i;
    if (c->participation.bytes.active != 0 && c->params.commandInputActive == 0) {
        for (i = 0; i < 31; i++) {
            BtlChr *d = MsGetChr(i);
            if (d->participation.bytes.active != 0 && d->params.statusTurns[BTL_REGEN] != 0 && (int)((u32)(d->params.maxHp * d->params.regenCounter) >> 8) + 100 > 0) {
                if ((d->params.statusFlags >> BTL_ST_ZOMBIE) & 1) {
                    b++;
                } else {
                    a++;
                }
            }
        }
    }
    if (b != 0) {
        return 2;
    }
    return a != 0;
}

int MsCheckStatusAfterAction(int id, BtlChr *c)
{
    if (c->participation.bytes.active != 0) {
        u8 b0 = c->params.statusTurns[BTL_SLEEP];
        u8 b1 = c->params.statusTurns[BTL_SILENCE];
        u8 b2 = c->params.statusTurns[BTL_DARKNESS];
        u8 *p = c->params.statusTurns;
        BattleStatusEffect *e = D_0031FA50.timed;
        int i;

        for (i = 0; i < 13; i++, e++) {
            int v = p[i];
            if (v > 0 && v < 0xFE) {
                if ((e->flags & BTL_TICK_TURN) != 0) {
                    p[i] = v - 1;
                    if ((e->flags & BTL_UPDATE_TURN_EFFECT) != 0 && c->participation.bytes.fA8B == 0) {
                        MsStatusEffect(id, c, e, v - 1, c->statusEffects);
                    }
                }
            }
        }
        if (b0 != 0 && c->params.statusTurns[BTL_SLEEP] == 0) {
            c->f1CF = 0;
            c->sleepRecoverFlag = 1;
            c->hitTerminateFlag = 1;
            MsSetMotion(id, 0x1B, 1, 0, 1, 0, 0);
        } else if ((b1 != 0 && c->params.statusTurns[BTL_SILENCE] == 0) || (b2 != 0 && c->params.statusTurns[BTL_DARKNESS] == 0)) {
            if (MsCheckSetMotion(c, 0) != 0) {
                MsDamageSetMotion(id, 2, 1);
            }
        }
    }
    return 0;
}

int MsCheckStatusAfterInput(void) {
    int i;
    int n = 0;
    for (i = 0; i < 0x1F; i++) {
        BtlChr *c = MsGetChr(i);
        c->params.creditedModeMask = 0;
        c->params.blockedHit = 0;
        MsPopBtlPos(c);
        n += MsCheckAutoStatus(i, c);
    }
    return n;
}

int MsCheckAutoStatus(int a, BtlChr *c)
{
    int r = 0;

    if (c->params.hasConditionalAuto != 0 && c->params.weakLevel != c->params.appliedWeakLevel) {
        MsResetAutoStatus(c);
        r = 1;
        MsSetAutoStatus(c);
        MsStatusEffectCheck(a);
    }
    return r;
}

void MsPoisonProcess(int id, BtlChr *c) {
    int v;

    c->fAB8 = 0;
    if (id == D_003172F0.f2114) {
        c->captureOnDeath = 0;
        MsResetDirMove(c);
        c->directionChangeFlag = 1;
        v = (u32)(c->params.maxHp * c->params.poisonPercent) / 100;
        MsSubHP(id, c, v, v, 0, 1, 0x82);
        MsActionRequest(id, id, 8, 0, 1, 0);
        MsSetChrWeak(id, -1);
        MsCheckAutoStatus(id, c);
        c->actionSourceId = id;
        if (!MsDamageCheckDeath(id, id, 0, 1)) {
            MsDamageSetMotion(id, 8, 1);
        }
    }
    D_003172F0.f2114 = -1;
}

void MsVectorNormal2(float *dst, float *a, float *b, float t);

void MsDefenseStartProcess(void)
{
    float pos0[4];
    float pos2[4];
    float posMid[4];
    int i;

    for (i = 0; i < 0x1F; i++) {
        BtlChr *c = MsGetChr(i);
        if (c->participation.bytes.active != 0) {
            int s0 = c->params.guardedId;
            int s2 = c->params.guardAttackerId;
            if (s0 != 0xFF) {
                c->fD1 = 1;
                MsGetChr(s0);
                MsGetChrBtlPos(s2, pos2);
                MsGetChrBtlPos(s0, pos0);
                MsVectorNormal2(posMid, pos2, pos0, (MsGetChrWidth(i) + MsGetChrWidth(s0)) + 5.0);
                MsAddPoint(c->positionOverride, pos0, posMid);
                MsVectorRect2Polar(pos2, c->positionOverride, &c->f1D4[3], 0, 0);
                MsSetDirThetaMode(c);
                MsSetMotion(i, ((c->params.statusFlags2 >> BTL_ST2_SENTINEL) & 1) ? 0x3D : 0x3C, 0, 0, 1, 0, 0);
                if (MsCheckSetMotion(MsGetChr(s2), 0)) {
                    MsSetMotion(s2, 0x34, 0, 0, 1, 0, 0);
                }
            }
        }
    }
}

int MsDefenseProcess(void) {
    int r = 1;
    int i;
    for (i = 0; i < 0x1F; i++) {
        BtlChr *c = MsGetChr(i);
        int t = c->params.guardedId;
        if (t != 0xFF && c->participation.bytes.active != 0) {
            D_003172F0.f2004 |= (1 << i) | (1 << t);
            if (c->adjustPos != 0) {
                r = 0;
                break;
            }
            if (MsGetChr(t)->adjustPos != 0) {
                r = 0;
                break;
            }
        }
    }
    return r;
}

void MsDefenseEndProcess(void) {
    int i;
    if (D_003172F0.f212B != 0) {
        for (i = 0; i < 0x1F; i++) {
            BtlChr *c = MsGetChr(i);
            if (c->params.guardedId != 0xFF) {
                MsDefensePosOff(c);
            }
        }
        D_003172F0.f212B = 0;
    }
}

void MsDefensePosOff(BtlChr *c)
{
    c->params.guardAttackerId = 0xFF;
    c->params.guardedId = 0xFF;
    MsSetDirThetaMode(c);
}

int MsCheckDefenseMotion(BtlChr *c)
{
    if ((c->params.statusFlags2 >> BTL_ST2_DEFEND & 1) || (c->params.statusFlags2 >> BTL_ST2_SENTINEL & 1) || (c->params.statusFlags2 >> BTL_ST2_SHIELD & 1)) {
        return 1;
    }
    return 0;
}

void MsPaymentProcessStart(BtlChr *c)
{
    MsSetMotion(c->params.summonerId, 0x4E, 1, 0, 1, 0, 0);
}
