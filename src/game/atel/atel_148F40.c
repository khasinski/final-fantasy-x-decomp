/* tu_080 0x148f40-0x14b260: low; ~Atel (config/tu_map.tsv) */
/* Loose helpers of the Atel event system between scripts, sound and save data. Main groups: loading the sound
 * effects, footstep sounds and music of an event; the per-frame 3D sounds of the map; the actor list and draw flags
 * of the guide map; attaching field particles, weapons and armor to actors. The rest are small get and set functions,
 * for example party backup, shop price ratio, Al Bhed primers and help flags. */
#include "common.h"
#include "ffx/atel_rumble.h"
#include "ffx/atel_movie.h"
#include "ffx/chr_atel_ext.h"
#include "ffx/atel_actor_table.h"
#include "ffx/actor_resources.h"

void Atel_QueueSepLoads(ScrBlobQ *p);
void AtelPushSepQueue(int a, int b);
int Atel_BinTableCount(ScrBlobQ *p);
int Atel_BinTableEntryA(ScrBlobQ *p, int i);
int AtelGetBinHdrGuideActorId(ScrBlobQ *p, int i);
int AtelGetBinHdrGuideActorFlags(ScrBlobQ *p, int i);
int AtelEventGetNowCtrlTopId(void);
float AtelGetRotYawFromID(int id);
int AtelScaleSepFadeFrames(int v);

extern struct { int id; int flags; } g_AtelSepLoads[];

void Atel_QueueSepLoads(ScrBlobQ *p)
{
    int n = Atel_BinTableCount(p);
    int i;

    AtelClearSepQueue();
    for (i = 0; i < g_AtelSepLoadCount; i++) {
        int flags = g_AtelSepLoads[i].flags;
        int id = g_AtelSepLoads[i].id;

        if (flags & 0x8000) {
            int found = 0;
            int j;

            for (j = 0; j < n; j++) {
                if (Atel_BinTableEntryA(p, j) == id) {
                    found = 1;
                    break;
                }
            }
            if (!found) {
                int arg = (flags & 0x2000) ? 0x78 : 0xF0;

                AtelPushSepQueue(g_AtelSepLoads[i].id, (flags & 0x4000) ? 0x168 : arg);
                g_AtelSepLoads[i].flags &= ~0x8000;
            }
        }
    }
}

int Atel_TransSepGroup(ScrBlobQ *p, AtelSepHeader *hdr, int sep_only, int idx, int flag)
{
    int ret = 0;
    int saved_idx = idx;
    int *q;

    while (SndSyncTrans(0) != 0) {
        TkSyncV(0);
        TkSndUpdate2();
    }
    if (idx < 0) {
        Atel_QueueSepLoads(p);
    } else {
        flag = 1;
    }
    if (hdr == 0) {
        return 0;
    }
    q = hdr->sizes;
    {
        int w0 = *q++;

        if ((w0 & 0xC0000000) != 0 && w0 >= 0) {
            char *data = (char *)q + (sizeof(*hdr) - sizeof(*q));
            int size = w0 & 0x3FFFFFFF;

            while (idx > 0) {
                data += size;
                idx--;
                size = *q++;
            }
            if (size != 0) {
                ret = 1;
                if (flag != 0 && sep_only != 0) {
                    SndSepTransSepOnly(data, size);
                } else {
                    SndSepTransNonblock(data, size);
                }
            }
        }
    }
    if (saved_idx >= 0) {
        AtelSetSepGroup(saved_idx);
    }
    return ret;
}

int AtelSndTransSepSPKDataGroup(ScrBlobQ *a, AtelSepHeader *b, int c)
{
    int r = Atel_TransSepGroup(a, b, 1, c, 0);

    SndSyncTrans(1);
    return r;
}

void AtelClearSepLoadCount(void)
{
    g_AtelSepLoadCount = 0;
}

int Atel_AddSepLoad(int id, int flags)
{
    int res = 1;

    if (g_AtelSepLoadCount < 8) {
        int i;
        int f;

        for (i = 0; i < g_AtelSepLoadCount; i++) {
            if (g_AtelSepLoads[i].id == id) {
                return -1;
            }
        }
        f = flags;
        if ((flags & 0x7E0000) == 0) {
            f = flags | 0x10000;
        }
        if (f & (AtelGetSepGroupMask() << 16)) {
            int idx = g_AtelSepLoadCount;

            g_AtelSepLoads[idx].id = id;
            g_AtelSepLoads[idx].flags = flags | 0x8000;
            res = 0;
            g_AtelSepLoadCount = idx + 1;
        } else {
            res = 1;
        }
    }
    return res;
}

int AtelGetHyoukaMenuEnable(void) {
    EvGameState *old = AtelChangeCurrentCtrl(0);
    int enable = (g_AtelCurCtrlWork->flags.u >> 12) & 1;

    if (TkGetTGS() != 0) {
        enable = 0;
    }
    if (MsBattleCheck_thunk() != 0) {
        enable = 0;
    } else if ((g_AtelCurCtrlWork->flags.u & 0x87200403) != 3) {
        enable = 0;
    }
    if (SndIsReadStatus() != 0 || MovieIsActive() != 0) {
        enable = 0;
    }
    if (AtelGetOverlayStatus() == 1) {
        enable = 0;
    }
    AtelSetCurrentCtrl(old);
    return enable;
}

void AtelDebugSetHyoukaMenuDisable(int v)
{
    EvGameState *old;
    int on;

    if (ffx_debugmode) {
        old = AtelChangeCurrentCtrl(0);
        on = v != 0;
        g_AtelCurCtrlWork->flags.u = (g_AtelCurCtrlWork->flags.u & ~0x200000) | (on << 21);
        AtelSetCurrentCtrl(old);
    }
}

void AtelSetMoveHokanMode(Actor *a, s32 v)
{
    if (a->bindingType == ATEL_BIND_CHARACTER && a->character != 0) {
        Ch_EnRotHokan(a->character, v);
    }
}

void AtelGetActorStartPos(int id, float *px, float *py, float *pz)
{
    Actor *a = AtelGetBasicWork(id);
    ActorState *st = AtelGetPosWorkAdrs(a);
    float x, y, z;

    if (a->hdr->type == 2 || a->hdr->type == 5) {
        x = st->x;
        y = st->y;
        z = st->z;
        *px = x;
        *py = y;
        *pz = z;
    } else {
        *px = st->x;
        *py = st->y;
        *pz = st->z;
    }
}

void AtelGetActorEndPos(int id, float *px, float *py, float *pz)
{
    Actor *a = AtelGetBasicWork(id);
    ActorState *st = AtelGetPosWorkAdrs(a);
    float x, y, z;

    if (a->hdr->type == 2 || a->hdr->type == 5) {
        x = st->pose.lineEnd.x;
        y = st->pose.lineEnd.y;
        z = st->pose.lineEnd.z;
        *px = x;
        *py = y;
        *pz = z;
    } else {
        *px = st->x;
        *py = st->y;
        *pz = st->z;
    }
}

void Script_GetWorkerPos(int id, float *px, float *py, float *pz)
{
    Actor *a = AtelGetBasicWork(id);
    ActorState *st = AtelGetPosWorkAdrs(a);
    float x, y, z;

    if (a->hdr->type == 2 || a->hdr->type == 5) {
        x = (st->x + st->pose.lineEnd.x) * 0.5f;
        y = (st->y + st->pose.lineEnd.y) * 0.5f;
        z = (st->z + st->pose.lineEnd.z) * 0.5f;
        *px = x;
        *py = y;
        *pz = z;
    } else {
        *px = st->x;
        *py = st->y;
        *pz = st->z;
    }
}

float AtelGetGuideMapAng(void) {
    EvGameState *old = AtelChangeCurrentCtrl(0);
    float v;

    if ((g_AtelCurCtrlWork->flags.u & 1) && g_AtelCurCtrlWork->script != 0) {
        v = AtelGetBinHdrExpandGuideAng(g_AtelCurCtrlWork->script);
    } else {
        v = 0.0f;
    }
    AtelSetCurrentCtrl(old);
    return v;
}

float AtelGetGuideMapAngEx(int i) {
    EvGameState *old = AtelChangeCurrentCtrl(0);
    float v;

    if ((g_AtelCurCtrlWork->flags.u & 1) && g_AtelCurCtrlWork->script != 0) {
        v = Atel_GetBinHdrFloat(g_AtelCurCtrlWork->script, i);
    } else {
        v = 0.0f;
    }
    AtelSetCurrentCtrl(old);
    return v;
}

s32 AtelGetGuideMapActorNumber(void) {
    EvGameState *temp_17;
    s32 var_16;
    ScrBlobQ *temp_4;

    temp_17 = AtelChangeCurrentCtrl(0);
    if (g_AtelCurCtrlWork->flags.u & 1) {
        var_16 = 0;
        temp_4 = g_AtelCurCtrlWork->script;
        if (temp_4 != 0) {
            var_16 = AtelGetBinHdrGuideActorCount(temp_4);
        }
    } else {
        var_16 = 0;
    }
    AtelSetCurrentCtrl(temp_17);
    return var_16;
}

int AtelGetGideMapActorNumber(void)
{
    return AtelGetGuideMapActorNumber();
}

int AtelGetGuideMapActorInfo(int idx, GuideMapActorInfo *out)
{
    int res = 0;
    EvGameState *old = AtelChangeCurrentCtrl(0);

    if ((g_AtelCurCtrlWork->flags.u & 1) && g_AtelCurCtrlWork->script != 0 && out != 0) {
        if (idx < AtelGetBinHdrGuideActorCount(g_AtelCurCtrlWork->script)) {
            int id = AtelGetBinHdrGuideActorId(g_AtelCurCtrlWork->script, idx);
            int flags = AtelGetBinHdrGuideActorFlags(g_AtelCurCtrlWork->script, idx);
            Actor *a = AtelGetBasicWork(id);
            int overrideFlags;

            res = (a->flags34.u >> 27) & 1;
            out->id = id;
            overrideFlags = (s32)a->guideMapFlagsOverride;
            if (overrideFlags < 0) {
                flags = overrideFlags & 0x7FFFFFFF;
            }
            if (g_AtelCurCtrlWork->flags.u & 0x800000) {
                if (id == AtelEventGetNowCtrlTopId()) {
                    flags |= 0x800;
                }
            }
            out->flags = flags;
            Script_GetWorkerPos(a->id, &out->x, &out->y, &out->z);
            switch (a->hdr->type) {
            case 2:
            case 3:
            case 5:
            case 6:
                out->dir = 0.0f;
                break;
            default:
                out->dir = AtelGetRotYawFromID(a->id);
                break;
            }
        } else {
            out->id = 0;
            out->flags = 0;
            out->x = 0.0f;
            out->y = 0.0f;
            out->z = 0.0f;
            out->dir = 0.0f;
        }
    }
    AtelSetCurrentCtrl(old);
    return res;
}

int AtelGetGideMapActorInfo(int idx, GuideMapActorInfo *out)
{
    return AtelGetGuideMapActorInfo(idx, out);
}

int AtelSetGuideMapDrawBlizFlag(int v)
{
    int on = v != 0;
    EvGameState *old = AtelChangeCurrentCtrl(0);
    EvGameState *s = g_AtelCurCtrlWork;
    u32 w = s->flags.u;
    int prev;

    s->flags.u = (w & ~0x20000000) | (on << 29);
    prev = (w >> 29) & 1;
    AtelSetCurrentCtrl(old);
    return prev;
}

int AtelSetGuideMapDrawFlag(int v)
{
    int on = v != 0;
    EvGameState *old = AtelChangeCurrentCtrl(0);
    EvGameState *s = g_AtelCurCtrlWork;
    u32 w = s->flags.u;
    int prev;

    s->flags.u = (w & ~0x40000000) | (on << 30);
    prev = (w >> 30) & 1;
    AtelSetCurrentCtrl(old);
    return prev;
}

int AtelSetGuideMapForceDrawFlag(int v)
{
    int on = v != 0;
    EvGameState *old = AtelChangeCurrentCtrl(0);
    EvGameState *s = g_AtelCurCtrlWork;
    u32 w = s->flags.u;
    int prev;

    s->flags.u = (w & ~0x8000000) | (on << 27);
    prev = (w >> 27) & 1;
    AtelSetCurrentCtrl(old);
    return prev;
}

void SndSetFootSep(s32 a, s32 b, s32 c, s32 d);
/* The two alternating banks share channel 4, set only from the first row. */
static inline void registerFootBank(ScrBlobQ *p, int kind, int ch0, int ch1, int ch2, int ch3) {
    int slot, i;

    for (slot = 0; slot < 16; slot++) {
        AtelFootTable *table = AtelGetBinHdrExpandSoundFoot(p, kind, slot);
        if (table) {
            AtelFootRow *row = table->rows;
            int count = table->count;
            for (i = 0; i < count; i++, row++) {
                SndSetFootSep(ch0, slot, i, row->sound[0]);
                SndSetFootSep(ch1, slot, i, row->sound[1]);
                if (ch2 != 4 || i == 0) {
                    SndSetFootSep(ch2, slot, i, row->sound[2]);
                }
                SndSetFootSep(ch3, slot, i, row->sound[3]);
            }
        }
    }
}

void AtelEventRegistFootInfo(ScrBlobQ *p) {
    registerFootBank(p, 0, 0, 1, 4, 5);
    registerFootBank(p, 1, 2, 3, 6, 7);
    registerFootBank(p, 2, 8, 9, 4, 13);
    registerFootBank(p, 3, 10, 11, 14, 15);
}

void Atel_ShowWaterFps(int on)
{
    int *p = g_AtelMCFPInWater;
    int i;

    for (i = 3; i >= 0; i--, p++) {
        int id = *p;

        if (id >= 0) {
            if (on != 0) {
                pppFpIDon(id);
                pppFpIDdispOn(id);
            } else {
                pppFpIDdispOff(id);
            }
        }
    }
}

void Atel_KickBGSepsOnFlag(ScrBlobQ *p, int on)
{
    int i = 0;
    int n = Atel_BinTableCount(p);

    for (; i < n; i++) {
        int id = Atel_BinTableEntryA(p, i);
        int flags = Atel_BinTableEntryB(p, i);

        if (flags & 2) {
            int play = 0;

            if ((g_AtelCurCtrlWork->flags.u & 0x80000) && (u32)g_AtelCurCtrlWork->activeFrames >= 4) {
                if (flags & 0x100) {
                    play = on ? play : 1;
                }
                if (flags & 0x200) {
                    play = on ? 1 : play;
                }
            }
            if (flags & 0x80) {
                if (on != 0) {
                    play = 1;
                    if ((flags & 0x40) == 0) {
                        AtelScaleSepFadeFrames(0x7F);
                    }
                } else {
                    SndSepStop(id);
                }
            } else if (!play) {
                int vol = (on != 0) ? 0x3F : 0x7F;

                if ((flags & 0x40) == 0) {
                    SndSepVolumeTranslate(id, 0xC, vol);
                }
            }
            if (play) {
                SndSepPlay(id, 0x3F, 0x7F);
            }
        }
    }
}

void Atel_SetEventWaterFlag(int v)
{
    SaveData *r = TkGetSaveEventAddress();

    if (v != r->effectMode) {
        r->effectMode = v;
        if (g_AtelCurCtrlWork->script) {
            Atel_KickBGSepsOnFlag(g_AtelCurCtrlWork->script, v);
        }
        Atel_ShowWaterFps(v);
    }
}

void AtelExecEventSound(void)
{
    AtelSoundTable *table;
    AtelSoundRecord *record;
    s32 context;
    EvGameState *table1;
    s32 i;
    s32 mode;
    u32 flagsAfter;
    u32 flags;

    table1 = AtelChangeCurrentCtrl(0);
    AtelClearCameraMatrixFlag();
    flags = g_AtelCurCtrlWork->flags.u;
    if ((flags & 1) && (g_AtelCurCtrlWork->script != 0))
    {
        if (((flags & 0x03000008) == 8) && (MsBattleCheck_thunk() == 0))
        {
            table = AtelGetBinHdrSoundTable(g_AtelCurCtrlWork->script);
            context = g_AtelCurCtrlWork->activeFrames;
            if (table != 0)
            {
                for (i = 0; i < table->count; i++)
                {
                    record = &table->records[i];
                    record->work.param = &record->params;
                    Snd3dFootRequest(&record->work, 0, context);
                }
            }
            flagsAfter = g_AtelCurCtrlWork->flags.u;
            if (flagsAfter & 0x40000)
            {
                mode = (flagsAfter >> 0x11) & 1;
            }
            else
            {
                mode = AtelGetInWater();
            }
            Atel_SetEventWaterFlag(mode);
        }
    }
    AtelSetCurrentCtrl(table1);
}

s32 AtelPushMember(void)
{
    int member[3];
    int i;
    SaveData *r = TkGetSaveEventAddress();
    u8 prev = r->partyBackup.valid;
    u8 *dst;
    int *src;

    MsGetSavePartyMember(&member[0], &member[1], &member[2]);
    dst = r->partyBackup.members;
    src = member;
    for (i = 2; i >= 0; i--) {
        if (*src == 0xFF) {
            *dst = 0xFF;
        } else {
            *dst = *(u8 *)src;
        }
        dst++;
        src++;
    }
    r->partyBackup.joinedMask = 0;
    for (i = 0; i < 7; i++) {
        int j = MsGetSavePlyJoin(i);

        if (j == 1) {
            r->partyBackup.joinedMask |= j << i;
        }
    }
    r->partyBackup.valid = 1;
    return prev;
}

s32 AtelPopMember(void)
{
    int member[3];
    int i;
    int sentinel;
    SaveData *r = TkGetSaveEventAddress();
    int prev = r->partyBackup.valid;
    u8 *src;
    int *dst;
    u8 *walk;

    if (prev) {
        i = 0;
        src = r->partyBackup.members;
        for (; i < 7; i++) {
            if ((r->partyBackup.joinedMask >> i) & 1) {
                MsSetSavePlyJoin(i, 1);
            } else {
                MsSetSavePlyJoin(i, 0);
            }
        }
        sentinel = 0xFF;
        dst = member;
        walk = src;
        for (i = 2; i >= 0; i--) {
            int value = *walk;

            if (value == sentinel) {
                *dst = sentinel;
            } else {
                *dst = value;
            }
            dst++;
            walk++;
        }
        MsSetSavePartyMember(member[0], member[1], member[2]);
    }
    r->partyBackup.valid = 0;
    return prev;
}

u8 AtelIsPartyBackupValid(void)
{
    return TkGetSaveEventAddress()->partyBackup.valid;
}

s32 AtelEventGetMotionIndex(s32 a, s32 b)
{
    return a * 18 + b + 3;
}

void AtelSetBindObject(Actor *a)
{
    Vec4 output;
    Vec4 input;
    ActorState *state;
    u8 mode;
    state = AtelGetPosWorkAdrs(a);
    mode = a->bindingType;
    input.x = state->pose.rotation.pitch;
    input.y = state->pose.rotation.yaw;
    input.z = state->pose.rotation.roll;
    input.w = 0;
    output.x = state->x;
    output.y = state->y;
    output.z = state->z;
    output.w = 1.0f;
    if (mode == ATEL_BIND_GROUP) yiSetRotTransGroup(a->bindingId, &input, &output);
    else if (mode == ATEL_BIND_DOBJ) yiSetRotTransDObj(a->bindingId, &input, &output);
}

s32 AtelCheckEventEffectStart(s32 id)
{
    s32 r = 0;

    switch (MsEventEffectGetStat()) {
    case 0:
    case 1:
    case 6:
        r = 0;
        break;
    case 3:
        MsEventEffectStart(id);
        r = 0;
        break;
    case 5:
        AtelSetEffectState(0);
        r = ATEL_POLL_DONE | ATEL_POLL_CONTINUE;
        break;
    }
    return r;
}

int Atel_EffectEndPoll(int id)
{
    int r = 0;

    switch (MsEventEffectGetStat()) {
    case 0:
    case 6:
        r = ATEL_POLL_DONE | ATEL_POLL_CONTINUE;
        AtelSetOverlayStatus(4);
        break;
    case 1:
    case 3:
    case 5:
        r = 0;
        break;
    }
    return r;
}

int Atel_EffectIdlePoll(int id)
{
    int r = 0;

    switch (MsEventEffectGetStat()) {
    case 0:
        r = 5;
        break;
    case 1:
    case 3:
    case 5:
    case 6:
        r = 0;
        break;
    }
    return r;
}

void AtelBindFp(Actor *a, int id, int target)
{
    if (a->hdr->type == 1) {
        int i = 0;

        for (; i < ATEL_PARTICLE_SLOTS; i++) {
            u16 idAndFlags = a->particles[i].idAndFlags;

            if ((idAndFlags & ~ATEL_PARTICLE_HAS_POSITION) == 0) {
                a->particles[i].target = target;
                a->particles[i].idAndFlags = idAndFlags | id;
                switch (a->bindingType) {
                case ATEL_BIND_CHARACTER:
                    if (a->character != 0) {
                        pppFpSetStickChr(id, a->character, target);
                    }
                    return;
                case ATEL_BIND_DOBJ:
                    pppFpSetStickMapDObj(id, target);
                    return;
                case ATEL_BIND_GROUP:
                    pppFpSetStickMap(id, target);
                    return;
                }
                return;
            }
        }
    }
}

void AtelBindFpPos(Actor *a, int id, float x, float y, float z)
{
    float vec[4];

    if (a->hdr->type == 1) {
        int mask = ~ATEL_PARTICLE_HAS_POSITION;
        int i = ATEL_PARTICLE_SLOTS - 1;

        do {
            int slot = ATEL_PARTICLE_SLOTS - 1 - i;
            u16 idAndFlags = a->particles[slot].idAndFlags;

            if ((idAndFlags & mask) == id) {
                a->particles[slot].position.x = x;
                a->particles[slot].position.y = y;
                a->particles[slot].position.z = z;
                a->particles[slot].idAndFlags = idAndFlags | ATEL_PARTICLE_HAS_POSITION;
                vec[0] = x;
                vec[1] = y;
                vec[2] = z;
                vec[3] = 1.0f;
                pppFpSetStickPos(id, vec);
            }
            i--;
        } while (i >= 0);
    }
}

void AtelBindFpOff(Actor *a, s32 id) {
    s32 i;

    if (a->hdr->type == 1) {
        if (id == 0) {
            for (i = 0; i < ATEL_PARTICLE_SLOTS; i++) {
                if (a->particles[i].idAndFlags & ~ATEL_PARTICLE_HAS_POSITION) {
                    a->particles[i].idAndFlags = 0U;
                    pppFpResetStick(id);
                }
            }
            return;
        }
        for (i = 0; i < ATEL_PARTICLE_SLOTS; i++) {
            if ((a->particles[i].idAndFlags & ~ATEL_PARTICLE_HAS_POSITION) == id) {
                a->particles[i].idAndFlags = 0U;
                pppFpResetStick(id);
            }
        }
    }
}

void TkChPatchM160(Chr *chr, int v)
{
    if (chr != 0) {
        if (v != 0) {
            Ch_ModelSetHide(chr, 1, 1);
            Ch_ModelSetHide(chr, 2, 0);
        } else {
            Ch_ModelSetHide(chr, 1, 0);
            Ch_ModelSetHide(chr, 2, 1);
        }
    }
}

void TkChSetBattleChrNum(Actor *a)
{
    s32 v;

    if (a->character != 0) {
        v = a->boundPcId;
        if (v == -1) {
            v = 0xFF;
        }
        Ch_SetBattleChrNum(a->character, v);
    }
}

Chr *TkCh_Allocate(int id)
{
    Chr *c = Ch_Allocate(id);

    ChN_ReadSystemMGRP(id, 0);
    if (c && id == 3) {
        TkChPatchM160(c, 1);
    }
    return c;
}

Chr *TkCh_Allocate2(int id, int v) {
    Chr *c = Ch_Allocate2(id, v);

    ChN_ReadSystemMGRP(id, 0);
    if (c && id == 3) {
        TkChPatchM160(c, 1);
    }
    return c;
}

void TkCh_BindToElem(s32 a, Chr *b, Chr *c, s32 d, s32 e)
{
    if (a == 7)
    {
        if (c != 0)
        {
            if (e == 0)
            {
                Ch_ModelSetHide(c, 1, 1);
            }
        }
    }
    Ch_BindToElem(b, c, d);
}

void func_0014A9D8(int id)
{
    Actor *a = AtelGetBasicWork(id);

    AtelGetSlotBind(a, a->slotIdx);
}

void AtelAllClearEffectFlag(void)
{
    g_AtelEffectFlags = 0;
}

void AtelSetEffectFlag(int bit)
{
    g_AtelEffectFlags |= 1 << bit;
}

void AtelClearEffectFlag(int bit)
{
    g_AtelEffectFlags &= ~(1 << bit);
}

int AtelGetEffectFlag(int bit)
{
    return (g_AtelEffectFlags >> bit) & 1;
}

void AtelEventLoadMusic(ScrBlobQ *script)
{
    int n = AtelGetBinHdrExpandMusic(script);

    if (n < 0) {
        n &= 0xFFFF;
        AtelPs2DebugString(g_AtelStrLoadMusicStart);
        SndMusicRead(n);
        AtelPs2DebugString(g_AtelStrLoadMusicSyncWait);
        SndSyncMusicStandby(1);
    }
}

void AtelEventPlayMusic(ScrBlobQ *script)
{
    int v = AtelGetBinHdrExpandMusic(script);

    if (v < 0) {
        int fade = ((u32)v >> 16) & 0x7FFF;

        v &= 0xFFFF;
        if ((u32)v < 0x100) {
            if (SndGetNowPlayMusic() >= 0) {
                if (SndGetNowPlayMusic() == v) {
                    return;
                }
                if (SndGetNowPlayMusic() >= 0) {
                    SndMusicCrossStart(v, fade);
                } else {
                    SndMusicStart(v);
                }
            } else {
                SndMusicStart(v);
            }
            AtelRegistMusicNumber(v);
        } else {
            if (SndGetNowPlayMusic() >= 0) {
                SndMusicVolumeFadeOut(SndGetNowPlayMusic(), fade);
            }
            AtelRegistMusicNumber(-1);
        }
    }
}

u8 AtelGetAlbhedRikku(void)
{
    return TkGetSaveEventAddress()->alternatePortrait;
}

void AtelSetAlternatePortrait(int v)
{
    SaveData *r;

    r = TkGetSaveEventAddress();
    if (v != 0) {
        v = 1;
    }
    r->alternatePortrait = v;
}

u16 AtelGetScenarioFlag(void)
{
    return TkGetSaveEventAddress()->eventVars.fields.storyProgress;
}

int TkCheckPlayVoice(void)
{
    SaveMenu *p = MsGetSaveMenu();

    return (p->options.flags >> 8) & 1;
}

void TkSetControlerActuatorMode(void)
{
    SaveMenu *p = MsGetSaveMenu();

    TkSetControlerPadActuatorMode(0, 0, (p->options.flags >> 4) & 1);
}

void TkRefreshSoundMode(void)
{
    s32 w = MsGetSaveMenu()->options.flags;
    int k;

    if ((w >> 7) & 1) {
        k = 0;
    } else {
        k = (w & 1) ? 1 : 2;
    }
    SndSetSoundMode(k);
    TkSetControlerActuatorMode();
}

int Atel_CtrlRunning(int strict) {
    s32 flags = AtelGetCurCtrlWork()->flags.w;
    int r = (flags & 0x22) != 0;

    if (strict != 0 && (flags & 0x84000400)) {
        r = 0;
    }
    return r != 0;
}

void AtelSetOverlayStatus(u8 v)
{
    g_AtelOverlayStatus = v;
}

u8 AtelGetOverlayStatus(void)
{
    return g_AtelOverlayStatus;
}

int AtelEventEffectRead(int a)
{
    AtelSetOverlayStatus(1);
    return MsEventEffectRead(a);
}

void AtelSetWaterBattleEffect(int v)
{
    SaveData *r;

    r = TkGetSaveEventAddress();
    if (v != 0) {
        v = 1;
    }
    r->waterBattleEffect = v;
}

int AtelGetWaterBattleEffect(void)
{
    return TkGetSaveEventAddress()->waterBattleEffect;
}

void AtelClearNotAuronPatchFlag(void)
{
    g_AtelNotAuronPatchFlag = 0;
}

void AtelSetNotAuronPatchFlag(void)
{
    g_AtelNotAuronPatchFlag = 1;
}

void AtelClearEffectParam(void)
{
    int i;

    for (i = 3; i >= 0; i--) {
        g_AtelEffectParams[i] = 0;
    }
}

void AtelSetEffectParam(int idx, s32 v)
{
    g_AtelEffectParams[idx] = v;
}

s32 AtelGetEffectParam(int idx)
{
    return g_AtelEffectParams[idx];
}

void AtelForceMusicAllStop(void)
{
    int v1;
    s32 v2;

    v1 = AtelGetMusicNumber();
    v2 = SndGetNowPlayMusic();
    SndMusicStop(v1);
    SndMusicClear(v1);
    SndMusicStop(v2);
    SndMusicClear(v2);
    SndSepClearAll();
    func_002D7C28(-1);
}

void AtelForceStopEffectOvl(void)
{
    opd_exit_from_ovl();
}

void AtelInitMotionRequest(void)
{
    g_AtelMotionRequestResult = 0;
    g_AtelMotionRequestKeyA = -1;
    g_AtelMotionRequestKeyB = -1;
}

void TkCh_Dispose(Chr *v)
{
    if (!Ch_CheckHandle(v)) {
        Ch_Dispose(v);
    }
}

void AtelSetSphereMonitor(u16 v)
{
    TkGetSaveEventAddress()->sphereMonitor = v;
}

u16 AtelGetSphereMonitor(void)
{
    return TkGetSaveEventAddress()->sphereMonitor;
}

s32 Atel_GetBattleMapId(s32 def)
{
    if (g_AtelForceBattleMapId >= 1) {
        def = g_AtelForceBattleMapId;
    }
    return def;
}

s32 Get_g_AtelForceBattleMapId(void)
{
    return g_AtelForceBattleMapId;
}

void AtelSetForceBattleMapId(s32 v)
{
    g_AtelForceBattleMapId = v;
}

s32 AtelGetHelpEventFlag(s32 a) {
    s8 *p = (s8 *)MsGetSaveEventFlag();
    u8 mask;

    a = (a < 0) ? 0 : a;
    mask = 1 << (a % 8);
    a >>= 3;
    a = (a >= 0x80) ? 0x7F : a;
    if (p[a] & mask) {
        return 1;
    }
    return 0;
}

void AtelSetHelpEventFlag(s32 a, s32 b) {
    u8 *p = (u8 *)MsGetSaveEventFlag();
    u8 mask;

    a = (a < 0) ? 0 : a;
    mask = 1 << (a % 8);
    a >>= 3;
    a = (a >= 0x80) ? 0x7F : a;
    if (b != 0) {
        p[a] |= mask;
    } else {
        p[a] &= ~mask;
    }
}

void AtelSetShopRatio(s32 v)
{
    g_AtelShopRatio = v;
}

s32 Get_g_AtelShopRatio(void)
{
    return g_AtelShopRatio;
}

void AtelBindElemOff(Actor *actor, s32 index)
{
    if (actor->attachments.bindings.parts.characters[index] != 0) {
        TkCh_Dispose(actor->attachments.bindings.parts.characters[index]);
        actor->attachments.bindings.parts.characters[index] = 0;
    }
    if (index == 0 && actor->bindingId == 7 && actor->character != 0) {
        Ch_ModelSetHide(actor->character, 1, 0);
    }
    actor->attachmentMask &= ~(1 << index);
}

void AtelSetMCFPInWater(s32 a, s32 b, s32 c, s32 d)
{
    g_AtelMCFPInWater[0] = a;
    g_AtelMCFPInWater[1] = b;
    g_AtelMCFPInWater[2] = c;
    g_AtelMCFPInWater[3] = d;
}

void AtelRegistAlbhedDic(s32 a, s32 b)
{
    g_AtelAlbhedDicFound = a;
    g_AtelAlbhedDicBits = b;
}

void AtelFlushAlbhedDic(void)
{
    int mask, pending, i;

    if (g_AtelAlbhedDicFound != 0)
    {
        mask = g_TOAlbhedFlg;
        pending = g_AtelAlbhedDicBits;
        for (i = 0; i < 26; i++)
        {
            if (!((mask >> i) & 1) && ((pending >> i) & 1))
                TkMsImportantSet(i + 0xA004);
        }
    }
    g_AtelAlbhedDicFound = 0;
    g_AtelAlbhedDicBits = 0;
}

s32 AtelGetAlbhedDicBits(void)
{
    if (g_AtelAlbhedDicFound == 0) {
        return 0;
    }
    return g_AtelAlbhedDicBits;
}
