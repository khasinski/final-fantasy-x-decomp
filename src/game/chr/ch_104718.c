/* tu_004 0x104718-0x106380: low; ~Ch (config/tu_map.tsv) */
#include "common.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/chr_fx_slot.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_gs_packet.h"
#include "ffx/chr_motion_names.h"

ChrVmRec *Ch_SeqGetFastMotion(Chr *chr);

void Ch_SeqLink(void)
{
    ChrSequence *prev = 0;
    ChrSequence *rec;
    ChrSequence *cur;
    ChrSequence *q;
    s32 i, j;

    g_ChrSequenceHead = 0;
    for (i = 0; i < 100; i++) {
        g_ChrSequences[i].linked = 0;
        g_ChrSequences[i].next = 0;
    }
    for (i = 0; i < 100; i++) {
        rec = &g_ChrSequences[i];
        if (rec->res != 0 && rec->linked == 0) {
            if (g_ChrSequenceHead == 0) {
                g_ChrSequenceHead = rec;
            }
            rec->nextId = 0;
            if (prev != 0) {
                prev->nextId = rec;
            }
            prev = rec;
            cur = rec;
            for (j = 0; j < 100; j++) {
                q = &g_ChrSequences[j];
                if (q->res != 0 && q->linked == 0 && rec != q && rec->id == q->id) {
                    cur->next = q;
                    q->linked = 1;
                    cur = q;
                    q->next = 0;
                }
            }
        }
    }
}

void SG_AddSequence(ChrVmRes *src, sptr arg)
{
    ChrSequence *slot = 0;
    s32 i;

    for (i = 0; i < 100; i++) {
        if (g_ChrSequences[i].res == 0) {
            slot = &g_ChrSequences[i];
            slot->id = src->h4;
            slot->res = src;
            slot->group = arg;
            break;
        }
    }
    if (slot == 0) {
        yiAssert(0, g_ChrAssertAddMseqFunc, g_ChrAssertMseqErrMsg);
    }
    Ch_SeqLink();
}

void SG_RemoveSequence(ChrVmRes *src)
{
    ChrSequence *slot = 0;
    s32 i;

    for (i = 0; i < 100; i++) {
        if (g_ChrSequences[i].res == src) {
            slot = &g_ChrSequences[i];
            break;
        }
    }
    if (slot != 0) {
        slot->res = 0;
        Ch_SeqLink();
    }
}

sptr SG_FindMotionGroup(int a, int b, int c)
{
    s32 i;

    for (i = 0; i < 50; i++) {
        if (g_ChrMotionGroups[i].data != 0 && g_ChrMotionGroups[i].kind == a && g_ChrMotionGroups[i].id == b && g_ChrMotionGroups[i].sub == c) {
            return g_ChrMotionGroups[i].data;
        }
    }
    return 0;
}

void SG_RemoveMotionGroup(sptr w)
{
    s32 i;

    if (w != 0) {
        for (i = 0; i < 50; i++) {
            if (g_ChrMotionGroups[i].data == w) {
                g_ChrMotionGroups[i].data = 0;
                break;
            }
        }
    }
}

void SG_RelocateGroup(sptr top)
{
    RelTop *p = (RelTop *)top;
    s32 d;
    s32 i;

    if (p != 0) {
        d = DISC_ADDR(p) - p->self;
        if (d != 0) {
            p->objs += d;
            p->self = DISC_ADDR(p);
            for (i = 0; i < p->count; i++) {
                Ch_RelObjRelocate(DISC_PTR(ChrVmRes, p->objs) + i, d);
            }
        }
    }
}

void SG_AddMotionGroup(sptr top, int kind, int id, int sub)
{
    RelTop *p = (RelTop *)top;
    s32 i;
    s32 j;

    if (p != 0) {
        for (i = 0; i < 50; i++) {
            if (g_ChrMotionGroups[i].data == 0) {
                g_ChrMotionGroups[i].sub = sub;
                g_ChrMotionGroups[i].kind = kind;
                g_ChrMotionGroups[i].id = id;
                g_ChrMotionGroups[i].data = (sptr)p;
                break;
            }
        }
        if (i == 50) {
            yiAssert(0, g_ChrAssertAddMgrpFunc, g_ChrAssertMgrpErrMsg);
        }
        SG_RelocateGroup((sptr)p);
        for (j = 0; j < p->count; j++) {
            SG_AddSequence(DISC_PTR(ChrVmRes, p->objs) + j, (sptr)p);
        }
    }
}

void SG_DisposeMotionGroup(int mode, int b, int c)
{
    RelTop *p = (RelTop *)SG_FindMotionGroup(mode, b, c);
    Chr *chr;
    s32 i;
    char buf[256]; /* DEBT(PADDING): unused 256-byte frame slot kept for the original stack layout */

    if (p != 0) {
        for (i = 0; i < p->count; i++) {
            SG_RemoveSequence(DISC_PTR(ChrVmRes, p->objs) + i);
        }
        SG_RemoveMotionGroup((sptr)p);
        switch (mode) {
        default:
            user_free(p, 6);
            Ch_MemMoveSetTrigger();
            break;
        case 0:
            Cache_Unuse(2, (b << 16) | c);
            break;
        case 2:
            Cache_Unuse(2, 0x903E7);
            break;
        }
        for (chr = g_ChrPool; chr != g_ChrPool + g_ChrPoolCount; chr++) {
            if (chr->active != 0 && chr->motionGroup == (sptr)p) {
                Ch_MotionSetNull(chr);
            }
        }
    }
}

char *ch_create_chrpath(int id)
{
    int kind = (id >> 12) & 0xF;

    sprintf(g_ChrPathBuf, g_ChrPathFmtDataTypeId, sg_getdbname(kind), sg_getdbtype(kind), id & 0xFFF);
    return g_ChrPathBuf;
}

void Ch_RegMotionToTop(void)
{
    Cache_ToTop(2, 0x903E7);
}

void Ch_RegMotionUse(void)
{
    Cache_Use(2, 0x903E7);
}

void Ch_RegMotionEntryCache(void *h)
{
    Sg_MemSetStr(h, g_ChrPcBattleIdlingLabel, -1);
    Sg_MemSetType(h, 3);
    Sg_MemSetHeapTag(h, 6);
    Cache_Entry(2, 0x903E7, h);
    Cache_Use(2, 0x903E7);
    Cache_Lock(2, 0x903E7);
    Cache_Entry_NotYet(2, 0x903E7, 1);
}

s32 Ch_RegMotionGetExistMem(void)
{
    return Cache_Exist3(2, 0x903E7) != 0;
}

s32 ChN_SystemMgrpLoaded(void)
{
    return SG_FindMotionGroup(2, 0, 0) != 0;
}

void Ch_RegMotionSetup(void *a)
{
    if (ChN_SystemMgrpLoaded() == 0) {
        SG_AddMotionGroup((sptr)a, 2, 0, 0);
        Cache_Entry_NotYet(2, 0x903E7, 0);
    }
}

void Ch_RegMotionDispose(void)
{
    SG_DisposeMotionGroup(2, 0, 0);
    Cache_Dispose(2, 0x903E7, 1);
}

void Ch_DisposeMGRP(int a)
{
    SG_DisposeMotionGroup(1, a, 0);
}

void ChN_DisposeSystemMGRP(int a, int b)
{
    SG_DisposeMotionGroup(0, b, a);
}

s32 ChN_ExistSystemMGRP(s32 a, s32 b)
{
    return SG_FindMotionGroup(0, b, a) != 0;
}

void ChN_AddEventMgrp(sptr a, int b)
{
    char buf[0x100]; /* DEBT(PADDING): unused 0x100-byte frame in the original */

    if (a) {
        SG_AddMotionGroup(a, 1, b, 0);
    }
}

void Ch_ReadEventMgrpAsync(int a)
{
    Ch_RomReadEventMGRP(AtelEventGetMotionIndex(AtelGetNowEventJumpId(), a), a);
}

int Ch_ReadEventMgrp(int a)
{
    return Ch_RomReadEventMGRPsync(AtelEventGetMotionIndex(AtelGetNowEventJumpId(), a));
}

void Chr_LoadMotionGroup(int v)
{
    char buf[0x100]; /* DEBT(PADDING): unused 0x100-byte frame in the original */

    if (SG_FindMotionGroup(1, v, 0) == 0) {
        if (Ch_ReadEventMgrp(v) == 0) {
            Ch_ReadEventMgrpAsync(v);
        }
        Ch_ReadSync(0);
    }
}

void ChN_ReadSystemMGRPstart(int a, int b)
{
    Ch_MgrpRead(a, b);
}

s32 ChN_ReadSystemMGRPsync(s32 a, s32 b)
{
    s32 r = Cache_CheckYet(2, (b << 16) | a);

    return r == 2 ? 0 : r;
}

void ChN_ReadSystemMGRP(int a, int b)
{
    char buf[0x100];

    if (SG_FindMotionGroup(0, b, a) == 0) {
        s32 id = (b << 16) | a;
        s32 r = Cache_CheckYet(2, id);
        sptr mem;

        if (r == 2) {
            if (Ch_MgrpRead(a, b) != 0) {
                return;
            }
            r = 1;
        }
        if (r == 1) {
            Ch_ReadSync(0);
        }
        mem = Cache_Exist(2, id);
        Cache_Use(2, id);
        SG_AddMotionGroup(mem, 0, b, a);
    }
}

void Ch_DisposeAllMGRP(void)
{
    int i;
    MotionGroupEntry *p;

again: /* DEBT(GOTO): restart the scan after each call */
    for (i = 0; i < 50; i++) {
        p = &g_ChrMotionGroups[i];
        if (p->data != 0 && p->kind != 2) {
            SG_DisposeMotionGroup(p->kind, p->id, p->sub);
            goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
    }
}

s32 ReadU16Unaligned(s8 *p)
{
    return (s16)((p[1] << 8) | p[0]);
}

typedef struct SysMotOldPair {
    u16 id;
    u16 seq;
} SysMotOldPair;

/* The .self and address words of both tables are relocated in place after loading. */
typedef struct MotionTblEntryOld {
    u32 count;
    u32 ptr; /* SysMotOldPair[count] */
} MotionTblEntryOld;

struct MotionTblOld1 {
    u32 self;
    s32 w4;
    MotionTblEntryOld entries[4];
};

struct MotionTblOld2 {
    u32 self;
    s32 count;
    s32 w8;
    s32 wC;
    u32 ptrs[0]; /* addresses of ChrBoneRemap */
};

extern s8 g_ChrSysMotionTblIndex[];

void Ch_SetSysMotion(Chr *chr, int grp, int idx)
{
    ChrParam *m;

    __asm__("");
    m = chr->param;

    if (m->identity.flagsWord & 1) {
        s32 seq;
        register ChrParam *m2 __asm__("$3") = m;
    retry:
        {
            ParamTblEntry *entry = &m2->tbl6C->entries[g_ChrSysMotionTblIndex[grp]];
            s32 *seqs = DISC_PTR(s32, entry->address);
            if (seqs == 0) {
                return;
            }
            if (((int)((u64)chr->flags.raw >> 41) & 1) && grp == 1 && idx == 0x10) {
                Ch_TextureSetAnim(chr, 4, 1);
            }
            seq = seqs[idx];
            if (seq != 0) {
                Ch_SetSequence(chr, seq);
                return;
            }
            if (grp != 0) {
                grp = 0;
                idx = 0;
                m2 = chr->param;
                goto retry; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
        }
    } else {
        MotionTblOld1 *old = m->p108;
        if (old != 0) {
        retry_old:
            {
                SysMotOldPair *p = DISC_PTR(SysMotOldPair, old->entries[grp].ptr);
                u32 count = old->entries[grp].count;
                u32 i;
                for (i = 0; i < count; i++) {
                    if (idx == p[i].id) {
                        Ch_SetSequence(chr, p[i].seq | ((u32)m->id << 16));
                        return;
                    }
                }
                if (grp != 0) {
                    grp = 0;
                    goto retry_old; /* DEBT(GOTO): preserve ee-gcc CFG */
                }
            }
        }
    }
}

void Ch_MotionCancel(Chr *c)
{
    Ch_SetSysMotion(c, c->fieldMode, 0);
}

void Ch_MotionTablesClear(void)
{
    int i;
    MotionNameCacheEntry *p;

    for (i = 49; i >= 0; i--) {
        g_ChrMotionGroups[i].data = 0;
    }
    for (i = 99; i >= 0; i--) {
        g_ChrSequences[i].res = 0;
    }
    p = g_ChrMotionNameCache;
    for (i = 49; i >= 0; i--) {
        p->file = 0;
        p->occupied = 0;
        p++;
    }
}

void Ch_RelElemMapping(ParamTblEntry *l, u32 base)
{
    u32 *p = DISC_PTR(u32, l->address);
    u32 i;

    for (i = 0; i < l->count; i++) {
        *p++ += base;
    }
}

extern char g_ChrFmtSysmotTbl[], g_ChrFmtRelationTbl[];

void Chb_AttachMotionTBL_OLD(ChrParam *blk)
{
    char buf[0x100];
    u8 *name = blk->motionName;
    MotionTblOld1 *p1;
    MotionTblOld2 *p2;
    s32 diff;
    s32 i;

    sprintf(buf, g_ChrFmtSysmotTbl, name);
    p1 = Sg_PcRead(buf);
    blk->p108 = p1;
    if (p1 != 0) {
        diff = DISC_ADDR(p1) - p1->self;
        p1->self = DISC_ADDR(p1);
        if (diff != 0) {
            for (i = 0; i < 4; i++) {
                p1->entries[i].ptr += diff;
            }
        }
    }
    sprintf(buf, g_ChrFmtRelationTbl, name);
    p2 = Sg_PcRead(buf);
    blk->p10C = p2;
    if (p2 != 0) {
        diff = DISC_ADDR(p2) - p2->self;
        p2->self = DISC_ADDR(p2);
        if (diff != 0) {
            s32 count = p2->count;

            for (i = 0; i < count; i++) {
                p2->ptrs[i] += diff;
            }
        }
    }
}

extern s8 g_ChrMotionEndCode;

s32 Ch_MotionSetLow2(Chr *chr, s32 seq, s32 unused, s32 id, s32 x, s32 y)
{
    ChrVmRec *rec;

    Ch_ResetMotion(chr);
    if (Ch_SetSequence(chr, seq) != 0) {
        return -1;
    }
    rec = Ch_SeqGetFastMotion(chr);
    if (rec == 0) {
        return -1;
    }
    Ch_SetMotionSeq(chr, DISC_PTR(void, rec->arg), id, x << 8, y << 8);
    chr->vm.waitMotion = 1;
    chr->vm.pc = &g_ChrMotionEndCode;
    chr->vm.fixedPc = 1;
    return 0;
}

s32 Chr_PlayMotionInclEnd(Chr *chr, s32 seq, s32 unused, s32 id, s32 x, s32 y)
{
    ChrVmRec *rec;

    Ch_ResetMotion(chr);
    if (Ch_SetSequence(chr, seq) != 0) {
        return -1;
    }
    rec = Ch_SeqGetFastMotion(chr);
    if (rec == 0) {
        return -1;
    }
    if (id != 1) {
        if (y > 0) {
            y++;
        }
    }
    Ch_SetMotionSeq(chr, DISC_PTR(void, rec->arg), id, x << 8, y << 8);
    chr->vm.waitMotion = 1;
    chr->vm.pc = &g_ChrMotionEndCode;
    chr->vm.fixedPc = 1;
    return 0;
}

s32 Chr_PlayMotionMarks(Chr *chr, s32 seq, s32 unused, s32 id, s32 idx1, s32 idx2)
{
    ChrVmRec *rec;
    s32 x, y;

    Ch_ResetMotion(chr);
    if (Ch_SetSequence(chr, seq) != 0) {
        return -1;
    }
    rec = Ch_SeqGetFastMotion(chr);
    if (rec == 0) {
        return -1;
    }
    x = DISC_PTR(s16, rec->tab)[idx1];
    y = DISC_PTR(s16, rec->tab)[idx2];
    if (id != 1) {
        if (y > 0) {
            y++;
        }
    }
    Ch_SetMotionSeq(chr, DISC_PTR(void, rec->arg), id, x << 8, y << 8);
    chr->vm.waitMotion = 1;
    chr->vm.pc = &g_ChrMotionEndCode;
    chr->vm.fixedPc = 1;
    return 0;
}

s32 Ch_MotionSetSeqLevel(Chr *chr, int v)
{
    chr->vm.seqLevel = v;
    return 0;
}

s32 SG_SeqStep(Chr *chr)
{
    ChrVm *vm = &chr->vm;
    s8 *pc = vm->pc;
    s32 r = 0;

    switch (*pc) {
    case 0:
        r = 2;
        break;
    case 5:
        r = 3;
        break;
    case 1: {
        ChrVmRec *rec;
        s32 x;
        s32 y;
        s32 id;

        pc++;
        rec = &DISC_PTR(ChrVmRec, vm->res->recs)[ReadU16Unaligned(pc)];
        x = DISC_PTR(s16, rec->tab)[ReadU16Unaligned(pc + 4)];
        y = DISC_PTR(s16, rec->tab)[ReadU16Unaligned(pc + 6)];
        id = ReadU16Unaligned(pc + 2);
        if (ReadU16Unaligned(pc + 6) != 1 && id != 1) {
            y++;
        }
        Ch_SetMotionSeq(chr, DISC_PTR(void, rec->arg), id, x << 8, y << 8);
        pc += 8;
        vm->noMotion = 0;
        break;
    }
    case 2:
        if (vm->playing != 0) {
            r = 1;
        } else {
            pc++;
        }
        break;
    case 6:
        if (ReadU16Unaligned(pc + 1) > vm->seqLevel) {
            r = 1;
        } else {
            pc += 3;
        }
        break;
    case 3:
        if (vm->waitFrames == 0) {
            vm->waitFrames = ReadU16Unaligned(pc + 1);
        }
        if (--vm->waitFrames == 0) {
            pc += 3;
        } else {
            r = 1;
        }
        break;
    case 4:
        pc = DISC_PTR(s8, vm->hdr->base) + DISC_PTR(s16, vm->hdr->ofs)[ReadU16Unaligned(pc + 1)];
        break;
    default:
        r = -1;
        break;
    }
    vm->pc = pc;
    return r;
}

int Ch_GetSeqFrame(Chr *chr)
{
    ChrVm *vm = &chr->vm;
    s8 *pc = vm->pc;
    int sum = 0;

    if (pc != 0) {
        for (;;) {
            switch (*pc) {
            case 0:
            case 5:
                return sum;
            case 1: {
                ChrVmRec *rec;
                s32 n;
                s32 a;
                s32 b;

                pc++;
                rec = &DISC_PTR(ChrVmRec, vm->res->recs)[ReadU16Unaligned(pc)];
                if (rec == 0) {
                    return -1;
                }
                n = ReadU16Unaligned(pc + 2);
                a = DISC_PTR(s16, rec->tab)[ReadU16Unaligned(pc + 4)];
                b = DISC_PTR(s16, rec->tab)[ReadU16Unaligned(pc + 6)];
                if (n == 0) {
                    return -1;
                }
                sum += (b - a) * n;
                pc += 8;
                break;
            }
            case 2:
                pc++;
                break;
            case 3:
                sum += ReadU16Unaligned(pc + 1);
                pc += 3;
                break;
            case 6:
                pc += 3;
                break;
            case 4:
                pc = DISC_PTR(s8, vm->hdr->base) + DISC_PTR(s16, vm->hdr->ofs)[ReadU16Unaligned(pc + 1)];
                break;
            default:
                return -1;
            }
        }
    }
    return -1;
}

ChrVmRec *Ch_SeqGetFastMotion(Chr *chr)
{
    ChrVm *vm = &chr->vm;
    s8 *pc = vm->pc;

    if (pc != 0) {
        for (;;) {
            switch (*pc) {
            case 0:
            case 5:
                return 0;
            case 1:
                return &DISC_PTR(ChrVmRec, vm->res->recs)[ReadU16Unaligned(pc + 1)];
            case 2:
                pc++;
                break;
            case 3:
                ReadU16Unaligned(pc + 1);
            case 6:
                pc += 3;
                break;
            case 4:
                pc = DISC_PTR(s8, vm->hdr->base) + DISC_PTR(s16, vm->hdr->ofs)[ReadU16Unaligned(pc + 1)];
                break;
            default:
                return 0;
            }
        }
    }
    return 0;
}

extern char g_ChrAssertSeqFrameFunc[];
extern char g_ChrAssertSeqErrMsg[];

void Ch_SeqFrame(Chr *chr)
{
    s32 r;

    for (;;) {
        r = SG_SeqStep(chr);
        if (r == 0) {
            continue;
        }
        if (r == 1) {
            break;
        }
        if (r == 2) {
            break;
        }
        if (r == 3) {
            break;
        }
        if (r == -1) {
            break;
        }
    }
    if (r == -1) {
        yiAssert(0, g_ChrAssertSeqFrameFunc, g_ChrAssertSeqErrMsg);
    }
    if (r == 1) {
        Ch_IncrementFrame(chr);
    }
    if (r == 2) {
        Ch_IncrementFrame(chr);
        if (chr->vm.playing == 0) {
            chr->vm.waitMotion = 0;
        }
    }
    if (r == 3) {
        chr->vm.waitMotion = 0;
        chr->vm.ended = 1;
    }
}

extern char g_ChrFmtNameHex[];
extern char g_ChrFmtMotionTbl[];
extern char g_ChrFmtNameUnderscore[];
extern char g_ChrMotionNameBuf[];
extern char g_ChrMotionIdNameBuf[];
char *ch_create_chrpath(int id);

char *Ch_MotionGetName(int id)
{
    char buf[0x40];
    int hi = id >> 16;
    u16 cid = (u16)hi;
    MotionNameCacheEntry *found;
    MotionNameCacheEntry *empty;
    int i;

    sprintf(g_ChrMotionIdNameBuf, g_ChrFmtNameHex, ch_create_name(cid), id);
    if (ffx_debugmode == 0) {
        return g_ChrMotionIdNameBuf;
    }
    id &= 0xFFFF;
    if ((hi & 0xF000) == 0xF000) {
        return g_ChrMotionIdNameBuf;
    }
    found = 0;
    empty = 0;
    for (i = 0; i < 50; i++) {
        if (g_ChrMotionNameCache[i].occupied == 0) {
            if (empty == 0) {
                empty = &g_ChrMotionNameCache[i];
            }
        } else if (g_ChrMotionNameCache[i].characterId == cid) {
            found = &g_ChrMotionNameCache[i];
        }
    }
    if (empty == 0) {
        return g_ChrMotionIdNameBuf;
    }
    if (found == 0) {
        sprintf(buf, g_ChrFmtMotionTbl, ch_create_chrpath(cid));
        empty->file = Sg_PcReadD(buf);
        empty->characterId = cid;
        if (empty->file != 0) {
            empty->count = (Sg_PcReadGetLen() - sizeof(MotionNameFile)) / sizeof(MotionNameRecord);
        }
        found = empty;
        found->occupied = 1;
    }
    if (found->file == 0) {
        return g_ChrMotionIdNameBuf;
    }
    {
        MotionNameRecord *rec = found->file->records;
        for (i = 0; i < found->count; i++, rec++) {
            if (rec->id == id) {
                sprintf(g_ChrMotionNameBuf, g_ChrFmtNameUnderscore, ch_create_name(cid), rec->name);
                return g_ChrMotionNameBuf;
            }
        }
    }
    return g_ChrMotionIdNameBuf;
}

void Ch_MotionSetNull(Chr *chr)
{
    chr->vm.pc = 0;
    chr->vm.sequence = 0;
    chr->motionGroup = 0;
}

int Ch_MotionIsEnd(Chr *chr)
{
    return ((chr->vm.noMotion != 0) ? ~Ch_GetSeqFrame(chr) : chr->vm.loopsLeft) == 0;
}

s32 Ch_MotionGetSequence(Chr *chr)
{
    return chr->vm.sequence;
}


int Ch_SetSequence(Chr *chr, u32 seq)
{
    register sptr v __asm__("$2");
    char buf[0x80]; /* DEBT(PADDING): unused 0x80-byte frame slot in the original */
    ChrVm *vm = &chr->vm;
    u32 grp = seq >> 16;
    ChrSequence *hdl;
    ChrParam *m;

    chr->boneRemap = 0;
    m = chr->param;
    if (chr->id != grp) {
        if (m->identity.flagsWord & 1) {
            u32 *arr = m->boneRemaps;
            if (arr != 0) {
                s32 i = 0;
                v = m->boneRemapCount;
                if (v > 0) {
                    s32 n = v;
                    do {
                        if ((s16)DISC_PTR(ChrBoneRemap, *arr)->group == (s32)grp) {
                            chr->boneRemap = DISC_PTR(ChrBoneRemap, *arr);
                            break;
                        }
                        i++;
                        arr++;
                    } while (i < n);
                }
            }
        } else {
            register MotionTblOld2 *old __asm__("$4") = m->p10C;
            register MotionTblOld2 *old2 __asm__("$6") = old;
            if (old != 0) {
                s32 i = 0;
                if (old->count > 0) {
                    ChrBoneRemap *p0 = DISC_PTR(ChrBoneRemap, old->ptrs[0]);
                    if ((s16)p0->group == (s32)grp) {
                        chr->boneRemap = p0;
                    } else {
                        s32 hv;
                        do {
                            v = old2->count;
                            i++;
                            if (i >= v) {
                                goto done_old; /* DEBT(GOTO): structured if/loop likely original */
                            }
                            v = (sptr)old + (i << 2);
                            __asm__("" : "+r"(v));
                            v = ((MotionTblOld2 *)v)->ptrs[0];
                            hv = (s16)DISC_PTR(ChrBoneRemap, v)->group;
                        } while (hv != (s32)grp);
                        chr->boneRemap = DISC_PTR(ChrBoneRemap, v);
                    done_old:;
                    }
                }
            }
        }
        if (chr->boneRemap == 0) {
            vm->waitMotion = 0;
            vm->playing = 1;
            return 1;
        }
    }
    if (vm->sequence == seq && vm->restart == 0) {
        return 1;
    }
    chr->u828.flags2 |= 0x200000000ULL;
    vm->restart = 0;
    if ((chr->id & 0xF000) == 0 && (vm->sequence & 0xFFFF0000) != (seq & 0xFFFF0000)) {
        vm->nextHokan = 1;
    }
    vm->sequence = seq;
    EE_PROTO(int (*)(Chr *), Ch_ClothSetAtariJimenCheck)(chr);
    seq &= 0xFFFF;
    {
        hdl = g_ChrSequenceHead;
        for (; hdl != 0; hdl = hdl->nextId) {
            if (hdl->id == (s32)grp) {
                break;
            }
        }
    }
    if (hdl != 0) {
        s32 c_neg1 = -1;
        s32 c_1 = 1;
        s32 c_m1a = -1;
        s32 c_m1b = -1;
        for (; hdl != 0; hdl = hdl->next) {
            ChrVmRes *obj = hdl->res;
            s32 i;
            for (i = 0; i < obj->sequenceCount; i++) {
                ChrVmHdr *ent = DISC_PTR(ChrVmHdr, (i << 4) + obj->entries);
                if (ent->id == seq) {
                    u64 d1a0;
                    sptr w10;
                    vm->pc = DISC_PTR(s8, ent->base);
                    vm->res = obj;
                    vm->seqLevel = c_m1a;
                    vm->nextLoop = c_m1b;
                    vm->hdr = ent;
                    vm->fixedPc = 0;
                    vm->waitFrames = 0;
                    vm->playing = 0;
                    vm->waitMotion = c_1;
                    if (vm->nextHokan != 0) {
                        vm->hokanFrames = vm->nextHokan;
                        vm->nextHokan = 0;
                        chr->u828.flags2 |= 0x400000000ULL;
                    } else {
                        vm->hokanFrames = 4;
                    }
                    d1a0 = chr->flags.raw | 0x1000000;
                    w10 = hdl->group;
                    chr->w7F0 = c_neg1;
                    chr->motionGroup = w10;
                    chr->flags.raw = d1a0;
                    chr->b7F9 = 0;
                    chr->b7FA = 0;
                    vm->noMotion = c_1;
                    return 0;
                }
            }
        }
    }
    chr->b7F9 = 1;
    vm->playing = 1;
    vm->waitMotion = 0;
    return 1;
}

void Ch_MoveMgrp(Chr *chr, sptr d)
{
    ChrFcurve *p;

    chr->motionGroup += d;
    chr->vm.hdr = (ChrVmHdr *)((uptr)chr->vm.hdr + d);
    chr->vm.res = (ChrVmRes *)((uptr)chr->vm.res + d);
    if (chr->vm.pc != 0 && chr->vm.fixedPc == 0) {
        chr->vm.pc += d;
    }
    if (chr->events != 0) {
        chr->events = (ChrMotionEvent *)((u8 *)chr->events + d);
    }
    for (p = chr->activeChannels; p != 0; p = p->next) {
        p->data = (s8 *)((uptr)p->data + d);
        p->cursor = (s8 *)((uptr)p->cursor + d);
    }
}

void Ch_MgrpMove(sptr a, sptr b)
{
    sptr diff = a - b;
    s32 i;
    Chr *chr;

    SG_RelocateGroup(a);
    for (i = 0; i < 50; i++) {
        if (g_ChrMotionGroups[i].data == b) {
            g_ChrMotionGroups[i].data = a;
            break;
        }
    }
    for (i = 0; i < 100; i++) {
        if (g_ChrSequences[i].res != 0 && g_ChrSequences[i].group == b) {
            g_ChrSequences[i].group += diff;
            g_ChrSequences[i].res = (ChrVmRes *)((sptr)g_ChrSequences[i].res + diff);
        }
    }
    if (g_ChrPool != 0) {
        for (chr = g_ChrPool; chr != g_ChrPool + g_ChrPoolCount; chr++) {
            if (chr->active != 0 && chr->motionGroup == b) {
                Ch_MoveMgrp(chr, diff);
            }
        }
    }
}

s32 Ch_MemMoveEventMgrp(void)
{
    s32 i;
    sptr p;

    for (i = 0; i < 50; i++) {
        if (g_ChrMotionGroups[i].data != 0 && g_ChrMotionGroups[i].kind == 1) {
            p = g_ChrMotionGroups[i].data;
            if (Sg_MemMoveWork(&p, 0) != 0) {
                Ch_MgrpMove(p, g_ChrMotionGroups[i].data);
                return 1;
            }
        }
    }
    return 0;
}
