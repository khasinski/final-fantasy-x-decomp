/* tu_207 0x1df1c0-0x1dfc50: low; ~Ms (config/tu_map.tsv) */
/* Loading of battle sounds into sound memory. The sound data of characters and of the battle itself is split into
 * sequence and wave parts, put in a 16-entry queue and transferred one after the other by the battle main loop; a
 * character's sounds count as ready when its last part is done. Also frees these sounds, starts character voice lines
 * through the event scripts, and reads the music for the end of the battle. */
#include "common.h"
#include "ffx/battle_ids.h"
#include "ffx/battle_excel.h"
#include "ffx/battle_tables.h"
#include "ffx/battle_party_stats.h"
#include "ffx/battle_number_event.h"

#ifdef FFX_TARGET_SEP28
extern char g_MsSepTransferSizeFmt[], g_MsWdTransferSizeFmt[], g_MsSoundStreamPlayFmt[];
#endif

void MsSEPtransInit(void) {
    int i;
    g_SepTransHead = 0;
    g_SepTransCount = 0;
    D_00662EE8 = 0;
    for (i = 127; i >= 0; i--) {
        btl.commonSepIds[i] = 0;
    }
    btl.commonSoundReady = 0;
    btl.pendingCommonSoundTransfers = 0;
}

int MsSEPtransCheck(void) {
    return g_SepTransCount != 0 ? -1 : 0;
}

int MsSEPtransCheckWave(void) {
    int r = 0;
    if (g_SepTransCount > 0) {
        BattleSoundTransfer *e = &g_SepTransQueue[g_SepTransHead];
        r = 2;
        if (e->status.fields.wave == 0) {
            r = 1;
        }
    }
    return r;
}

void MsSEPtransRegist(s32 owner, void *data, s32 size, s32 wave) {
    BattleSoundTransfer *entry;
    s32 tail;

    while (g_SepTransCount >= 0x10) {
        MsSEPtransProcess();
    }
    tail = g_SepTransHead + g_SepTransCount;
    g_SepTransCount += 1;
    entry = &g_SepTransQueue[tail % 16];
    entry->data = data;
    entry->size = size;
    entry->status.fields.owner = owner;
    entry->status.fields.wave = wave;
    entry->status.fields.state = 0;
}

#ifdef FFX_TARGET_SEP28
extern char g_MsSepTransferFmt[], g_MsWaveTransferFmt[], g_MsWaveStandbyFmt[], g_MsSoundTransferDoneFmt[];
#endif

int MsSEPtransProcess(void)
{
    if (g_SepTransCount > 0) {
        BattleSoundTransfer *e = &g_SepTransQueue[g_SepTransHead];
        if (e->status.fields.state == 0) {
            e->status.fields.state = 1;
            if (e->status.fields.wave == 0) {
#ifdef FFX_TARGET_SEP28
                printf(g_MsSepTransferFmt, e->status.fields.owner, e->data, e->size, *(s8 *)e->data);
#endif
                SndSepTransSepOnly(e->data, e->size);
            } else {
#ifdef FFX_TARGET_SEP28
                printf(g_MsWaveTransferFmt, e->status.fields.owner, e->data, e->size, *(s8 *)e->data);
#endif
                SndStandbyBattleWave(e->data, e->size);
            }
        } else if (SndSyncWaveTrans(0) == 0) {
            if ((e->status.flags & 0xFF00FF) == 0x10001) { /* wave == 1 and state == 1 */
                e->status.fields.state = 2;
                SndStandbySepWave();
#ifdef FFX_TARGET_SEP28
                printf(g_MsWaveStandbyFmt, e->status.fields.owner);
#endif
            } else {
                g_SepTransCount--;
#ifdef FFX_TARGET_SEP28
                printf(g_MsSoundTransferDoneFmt, e->status.fields.owner, e->status.fields.wave, 0, g_SepTransCount);
#endif
                if (e->status.fields.owner != 0xFF) {
                    BtlChr *c = MsGetChr(e->status.fields.owner);
                    if (--c->pendingSoundTransfers == 0) {
                        c->soundReady = 1;
                    }
                } else {
                    if (--btl.pendingCommonSoundTransfers == 0) {
                        btl.commonSoundReady = 1;
                        MsBtlReadSceneFree();
                    }
                }
                g_SepTransHead = (g_SepTransHead + 1) % 16;
            }
        }
        return -1;
    }
    return 0;
}

int MsRegistSEdata(BtlChr *chr, u8 *data) {
    int count;
    int i;
    u32 off;

    if (data != 0) {
        /* Both tables start with a count. All offsets are relative to data. */
        count = *(int *)data;
        for (i = 0; i < count; i++) {
            off = ((u32 *)data)[1 + i];
            if (off != 0) {
                u32 *sub = (u32 *)(data + off);
                int first = 0;
                int found;
                int sub_cnt;
                int j;

                if (i == 0) {
                    sub_cnt = sub[0];
                    found = 0;
                    for (j = 0; j < sub_cnt; j++) {
                        off = sub[1 + j];
                        if (off != 0) {
                            SepHeader *p = (SepHeader *)(data + off);
                            if (first == 0) {
                                first = off;
                            }
                            found++;
                            if (chr != 0) {
                                if (j < 0x20) {
                                    chr->sepIds[j] = SndGetSepNumber(p);
                                }
                            } else {
                                if (j < 0x80) {
                                    btl.commonSepIds[j] = SndGetSepNumber(p);
                                }
                            }
                        }
                    }
                    if (found != 0) {
                        off = sub[1 + j];
                        if (chr != 0) {
                            chr->soundTransferCount++;
                            chr->pendingSoundTransfers++;
                            MsSEPtransRegist(chr->id, data + first, off - first, i);
                        } else {
                            btl.pendingCommonSoundTransfers++;
                            MsSEPtransRegist(0xFF, data + first, off - first, i);
                        }
#ifdef FFX_TARGET_SEP28
                        printf(g_MsSepTransferSizeFmt, found, sub_cnt, data + first, off - first, *(s8 *)(data + first));
#endif
                    }
                } else {
                    sub_cnt = sub[0];
                    found = 0;
                    for (j = 0; j < sub_cnt; j++) {
                        off = sub[1 + j];
                        if (off != 0) {
                            if (first == 0) {
                                first = off;
                            }
                            found++;
                        }
                    }
                    if (found != 0) {
                        off = sub[1 + j];
                        if (chr != 0) {
                            chr->soundTransferCount++;
                            chr->pendingSoundTransfers++;
                            MsSEPtransRegist(chr->id, data + first, off - first, i);
                        } else {
                            btl.pendingCommonSoundTransfers++;
                            MsSEPtransRegist(0xFF, data + first, off - first, i);
                        }
#ifdef FFX_TARGET_SEP28
                        printf(g_MsWdTransferSizeFmt, found, sub_cnt, data + first, off - first, *(s8 *)(data + first));
#endif
                    }
                }
            }
        }
        return 0;
    }
    return -1;
}

void MsSEPbattleClear(void)
{
    int i;

    for (i = 0; i < 128; i++) {
        if (btl.commonSepIds[i] != 0) {
            SndSepClear(btl.commonSepIds[i]);
            btl.commonSepIds[i] = 0;
        }
    }
    btl.commonSoundReady = 0;
}

/* Forget a sound of the character when another character uses it too. */
static inline void MsSEPkeepShared(BtlChr *c, int i, int id, s32 sep)
{
    int j;
    int k;

    for (j = 0; j < 31; j++) {
        BtlChr *d;

        if (j == id) {
            continue;
        }
        d = MsGetChr(j);
        for (k = 0; k < 32; k++) {
            if (sep == d->sepIds[k]) {
                c->sepIds[i] = 0;
                return;
            }
        }
    }
}

void MsSEPchrClear(BtlChr *c, int clr) {
    int me;
    int i;
    s32 h;

    if (clr) {
        me = c->id;
        for (i = 0; i < 32; i++) {
            h = c->sepIds[i];
            if (h == 0) {
                continue;
            }
            MsSEPkeepShared(c, i, me, h);
        }
    }
    for (i = 0; i < 32; i++) {
        h = c->sepIds[i];
        if (h != 0) {
            SndSepClear(h);
            c->sepIds[i] = 0;
        }
    }
    c->soundReady = 0;
}

void MsSEPclearAll(void)
{
    int i;

    MsSEPbattleClear();
    for (i = 0; i < 31; i++) {
        MsSEPchrClear(MsGetChr(i), 0);
    }
}

void MsSEPclearPlayers(void)
{
    int i;

    MsSEPbattleClear();
    for (i = 0; i < 18; i++) {
        MsSEPchrClear(MsGetChr(i), 0);
    }
}

/* A negative character selects a stream directly, bypassing the shout table. */
int MsSoundStreamPlay(int character, int slot) {
    if (SndIsReadShoutVoiceStatus() != 0) return -1;
    if ((u32)character < 8 && (u32)slot < 8) {
        u8 stream = *(g_BtlShoutStreams[character] + slot);
#ifdef FFX_TARGET_SEP28
        if (g_BtlDebugTrace != 0) {
            printf(g_MsSoundStreamPlayFmt, character, slot, stream);
        }
#endif
        if (stream != 0xFF) {
            SndStartShoutStream(stream, 0x3F, 0x7F);
            return 0;
        }
    } else {
        if (character >= 0) return -1;
        SndStartShoutStream(slot, 0x3F, 0x7F);
    }
    return 0;
}

/* In each script try the actor-specific tag before the party/monster default. */
int MsSetVoice(int id, int index, int flags, Actor *caller, int *out_same) {
    int fallbackTag = 0x4D;
    int r = 0;

    if (MsGetRamChrMonster(id)) {
        fallbackTag = 0x4E;
    }
    MsGetChr(id);
    if (index >= 0) {
        MsAtelRequestInit();
        id += 0x4F;
        MsAtelRequestAdd(2, 1, id, index);
        MsAtelRequestAdd(2, 1, fallbackTag, index);
        MsAtelRequestAdd(2, 0, id, index);
        MsAtelRequestAdd(2, 0, fallbackTag, index);
        if (MsAtelRequestExe(2, 0, id, flags, caller, out_same) >= 0) {
            r = 1;
        }
    }
    return r;
}

int MsSetVoiceCheck(int id, int index, int flags, Actor *caller, int *out_same) {
    int r = 0;
    MsGetChr(id);
    if (index >= 0) {
        MsAtelRequestInit();
        id += 0x6D;
        MsAtelRequestAdd(2, 1, id, index);
        if (MsGetVoiceEventFlag() != 0) {
            MsAtelRequestAdd(2, 0, id, index);
        }
        if (MsAtelRequestExe(2, 0, id, flags, caller, out_same) >= 0) r = 1;
    }
    return r;
}

s32 MsSEPtransAmount(void) {
    return g_SepTransCount;
}

void MsMusicReadStart(int musicId)
{
    int h;

    MsSEPbattleClear();
    MsEffectSepClearAll();
    h = SndGetNowPlayMusic();
    SndMusicStop(h);
    SndMusicClear(h);
    SndMusicRead(musicId);
}

#ifndef FFX_PARTIAL_EE
/* MsSoundStreamPlay indexes the shout by character and voice slot.
 * A missing stream has ID 0xff. */
u8 g_BtlShoutStreams[8][8] PAL_DATA("btl_shout_streams") = {
    {  1,  2,    3,    4,    5,    6,    7, 0xff },
    {  8,  9, 0xff, 0xff, 0xff,   10,   11, 0xff },
    { 12, 13,   14,   15,   16,   17,   18, 0xff },
    { 19, 20, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff },
    { 21, 22,   23,   24,   25,   26,   27, 0xff },
    { 28, 29,   30,   31,   32,   33,   34, 0xff },
    { 35, 36,   37,   38,   39,   40,   41,   42 },
    { 43, 44, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff },
};
#endif
