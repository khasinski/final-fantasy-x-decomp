/* tu_314 0x2931b0-0x294cd8: medium; ~op (config/tu_map.tsv) */
/* Module guess: event-script VM / field-event runtime (no __FILE__ string found for this range). */
#define TkGetControlerHist _hdr_TkGetControlerHist
#define op_loop_end_ffx _hdr_op_loop_end_ffx
#define op_deg_get _hdr_op_deg_get
#define TkRestartSyncH _hdr_TkRestartSyncH
#include "common.h"
#include "ffx/disc_ptr.h"
#include "ffx/oef2_sound.h"
#include "ffx/oef2_range.h"
#include "vu0.h"
#include "ffx/particle_prog_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/particle_tables.h"
#include "ffx/particle_work_ext.h"
#include "ffx/particle_vector.h"
#include "ffx/particle_light.h"
#include "ffx/op_sif_ext.h"
#include "ffx/op_trail.h"
#include "ffx/globals.h"
#undef TkGetControlerHist
#undef op_loop_end_ffx
#undef op_deg_get
#undef TkRestartSyncH

extern int g_OpUserNameYonishi[];
extern int g_OpFrameCounter;
extern int g_OpFrameCounter2;
extern int g_OpGlobalPacketBufPtr;

int TkGetControlerHist(s32 a, s32 b, s32 c);
void op_pad_set(int a, int b, u16 c);
void op_random_seed(void);
void opu_debug_check(void);
void func_2058390(void);

void op_view_screen_set(void);
void op_oef2_tex_clut_init(void);
void op_oef2_sound_init(void);
void op_fog_param_init(void);
void SndStandbySepWave(void);
int op_oef2_sep_wave_load(Oef2SoundCue *o, int flags);

extern s32 g_OpInitFfxDone;
extern u8 g_OpEncounterOef2Buf[];
extern char g_OpInitTestStr[];
void ops_init_work(void);
void func_206B608(void);
void func_206A6B0(void);
void op_init_draw(void);
void op_vram_clear(s32, s32);
void TkSetDebugMenuStatus(s32);
void func_002B4220(s32);
void func_2069D88(void);
void opu_et_init(void);
s32 opu_test_data_read(s32);
void op_et_battle_init(struct Oef2Hdr *);
void op_et_ffx_init(struct Oef2Hdr *);
void func_002B4340(void);
void op_num(const char *fmt, ...);
void op_num_xy_set(s32, s32);
void func_002B4520(s32);
void func_002B42E0(s32);
void func_002B45E0(void);
void func_206C380(void);
void op_et_tex_load_triger(s32);

void op_init_ffx(void)
{
    HwRegs2008250 *d2 = &D_2008250;

    if (g_OpInitFfxDone != 0) {
        return;
    }
    g_OpInitFfxDone = 1;
    ops_init_work();
    if (FFXIsDebug() != 0) {
        s32 v = func_0011A428();
        if (v == 1 || v == 2) {
            func_206B608();
            g_OpRuntimeState.debugMode44 = 1;
        } else {
            func_206A6B0();
            g_OpRuntimeState.debugMode44 = 0;
        }
    } else {
        g_OpRuntimeState.mirror = 0;
    }
    op_init_draw();
    if (g_OpRuntimeState.primary != 0) {
        g_OpRuntimeState.mirror = 0;
    }
    op_vram_clear(0x3400, 0xC00);
    func_002EFD68(0x3F4CF27B);
    {
        u32 seed = 0xBFBFBFBFU;
        __asm__ volatile("qmtc2.ni %0, $vf31\n"
                         "vrinit   R, $vf31x"
                         :
                         : "r"(seed));
    }
    {
        if (g_OpRuntimeState.mirror != 0) {
            if (d2->b8 != 0) {
                g_OpRuntimeState.b3F = 1;
                TkSetDebugMenuStatus(0);
            }
            if (d2->b2 != 0) {
                func_002B4220(d2->h42 << 8);
            }
            func_2069D88();
        }
    }
    if (g_OpRuntimeState.primary == 0) {
        int (*fn)(s32);
        s32 b10_2;
        opu_et_init();
        fn = g_OpusCallbacks.effect.start;
        fn(0);
        g_OpusHandlePool.encounter = (struct Oef2Hdr *)g_OpEncounterOef2Buf;
        b10_2 = g_OpRuntimeState.mirror;
        if (b10_2 != 0) {
            opu_test_data_read(0);
            if (g_OpRuntimeState.userNameMatch != 0) {
                if (d2->h40 & OP_TEST_BATTLE) {
                    struct Oef2Hdr *v = d2->battle.header;
                    g_OpusHandlePool.cur = v;
                    op_et_battle_init(v);
                }
                if (d2->h40 & OP_TEST_ENCOUNTER) {
                    g_OpusHandlePool.encounter = d2->encounter.header;
                }
            }
        }
        op_et_ffx_init(g_OpusHandlePool.encounter);
    }
    if (g_OpRuntimeState.w1C != 0) {
        func_002B4220(0x3000);
        func_002B4340();
        op_num(g_OpInitTestStr);
        op_num_xy_set(0x10, 0x10);
        func_002B4520(0x70000000);
        func_002B42E0(0);
        func_002B4580(0);
        func_002B45E0();
    }
    if (g_OpRuntimeState.mirror != 0) {
        func_206C380();
    }
    if (g_OpRuntimeState.primary != 0) {
        d2->h42 = 0x2C00;
        func_002B4220(0x2C0000);
        op_et_tex_load_triger(0);
        op_tex_vdisp_load_triger(0);
    }
}

void ops_init_work(void)
{
    s8 primary;
    u8 *p;
    int i;
    char *name;

    if (FFXIsPC() != 0) {
        primary = g_OpRuntimeState.primary;
    } else {
        primary = 0;
    }
    func_002EF0D0(&g_OpRuntimeState, 0, sizeof(g_OpRuntimeState));
    g_OpRuntimeState.primary = primary;
    g_OpRuntimeState.mode15 = 1;
    ops_init_spr();
    func_002EF0D0(&g_OpusHandlePool, 0, sizeof(g_OpusHandlePool));
    p = &g_OpusHandlePool.flags[3];
    for (i = 3; i >= 0; i--, p--) {
        *p = 0xFF;
    }
    op_et_eff_init_all();
    opus_chr_handles_clear();
    op_et_chr_reset_all();
    func_002EF0D0(&D_00703FF0, 0, 0x40);
    D_00703FF0.b[3] = 1;
    D_00703FF0.b[6] = 1;
    D_00703FF0.b[4] = 1;
    op_et_bind_default_water();
    op_view_screen_set();
    op_oef2_tex_clut_init();
    op_oef2_sound_init();
    op_fog_param_init();
    name = (char *)Sg_GetUserName();
    g_OpRuntimeState.userNameMatch = 0;
    if (name != 0) {
        for (i = 0; i < 7; i++) {
            if (g_OpUserNameYonishi[i] != *name) {
                return;
            }
            name++;
        }
        g_OpRuntimeState.userNameMatch = 1;
    }
}

void op_loop_ffx_before(void)
{
    HwRegs2008250 *hw = &D_2008250;

    if (g_OpRuntimeState.mirror != 0 && hw->b2 != 0) {
        func_002B4340();
    }
    if (g_OpRuntimeState.primary != 0) {
        func_002B4340();
    }
}

void op_loop_ffx_after(void)
{
    SgDBuff local;
    s32 dc;
    SgDBuffDc *blk;

    g_OpFrameCounter++;
    g_OpFrameCounter2++;
    blk = Sg_GetDBuffDC(&dc);
    local.page[0].draw = blk->page[0].draw[0];
    local.page[1].draw = blk->page[1].draw[0];
    op_gs1_init_thunk(&local, dc & 1);
    op_pad_set(0, 0, TkGetControlerHist(0, 0, 0) & 0xFFFF);
    op_pad_set(1, 0, TkGetControlerHist(1, 0, 0) & 0xFFFF);
    op_random_seed();
    g_OpEffectPacketCursor = g_OpEffectPacketBufPtr;
    g_OpGlobalPacketCursor = g_OpGlobalPacketBufPtr;
    if (g_OpRuntimeState.mirror != 0) {
        opu_debug_check();
        if (g_OpRuntimeState.mirror != 0) {
            func_2058390();
        }
    }
}

extern s16 g_OpLoopEndSyncH;
extern char g_OpLoopEndOverlayMsg[];
extern char g_OpLoopEndSoundWaitMsg[];
extern char g_OpLoopEndSepCountFmt[];
extern char g_OpLoopEndSepTransFmt[];
extern char g_OpLoopEndStreamCue1Msg[];
extern char g_OpLoopEndStreamCue0Msg[];
extern char g_OpLoopEndStreamTrans1Msg[];
extern char g_OpLoopEndStreamTrans0Msg[];
extern char g_OpLoopEndTextureWaitMsg[];
extern char g_OpLoopEndPrayEffectWaitMsg[];
void TkFlushSyncH(int);
int TkGetSyncH(int);
int TkRestartSyncH(int);
int opd_heap_seg_size_sum(u8 *p);
void func_2068188(void);
void func_2068988(void);
void func_2069078(void);
void func_206C488(void);
void func_20694D0(void);
int TODebugGetPadPrintFlag(void);
int op_oef2_sound_cue_check(int);
int op_oef2_tex_clut_cue_check(int);
void TODapsSetPos(int, int);
void TODapsString(char *);
void func_2058398(void);

void op_loop_end_ffx(void)
{
    char buf[0x400];
    HwRegs2008250 *hw = &D_2008250;
    int cue;

    if (g_OpRuntimeState.mirror != 0) {
        HHead *heap;
        s16 sync;

        TkFlushSyncH(3);
        sync = TkGetSyncH(3);
        g_OpLoopEndSyncH = sync;
        TkRestartSyncH(3);
        func_206C3F8(opd_heap_seg_size_sum((u8 *)g_OpusResidentStorage.header.pool.heap), 0x60000, 0x800);
        heap = &g_OpPartHeapMgr.main;
        cue = (sptr)heap->last - (sptr)heap->first;
        func_206C3F8(heap->used, cue / 2, 0x801);
        func_206C3F8(g_OpEffectPacketCursor - g_OpEffectPacketBufPtr, 0xC0000, 0x802);
        if (hw->b1 != 0) {
            if (g_OpRuntimeState.b0C == 0) {
                if (hw->b3 != 0) {
                    func_2068188();
                    func_2068988();
                }
                func_2069078();
                func_206C488();
            } else {
                if (hw->b9 & 1) {
                    func_2069078();
                }
                if (hw->b9 & 2) {
                    func_206C488();
                }
            }
        } else {
            if (hw->b9 & 1) {
                func_2069078();
            }
            if (hw->b9 & 2) {
                func_206C488();
            }
        }
        if (g_OpRuntimeState.debugMode44 == 1) {
            func_20694D0();
        }
    }
    if (D_00703FF0.b[0xA] != 0 && TODebugGetPadPrintFlag() != 0) {
        char *p;

        p = buf + func_002F0008(buf, g_OpLoopEndOverlayMsg);
        cue = op_oef2_sound_cue_check(0xFFFF);
        if (cue != 0) {
            p += func_002F0008(p, g_OpLoopEndSoundWaitMsg);
            p += func_002F0008(p, g_OpLoopEndSepCountFmt, D_006EA790.count);
            p += func_002F0008(p, g_OpLoopEndSepTransFmt, D_006EA790.phase);
            if (cue & 0x1000) {
                if (cue & 1) {
                    p += func_002F0008(p, g_OpLoopEndStreamCue1Msg);
                } else {
                    p += func_002F0008(p, g_OpLoopEndStreamCue0Msg);
                }
            } else if (cue & 0x2000) {
                if (cue & 1) {
                    p += func_002F0008(p, g_OpLoopEndStreamTrans1Msg);
                } else {
                    p += func_002F0008(p, g_OpLoopEndStreamTrans0Msg);
                }
            }
        }
        if (op_oef2_tex_clut_cue_check(0xFFFF) != 0) {
            p += func_002F0008(p, g_OpLoopEndTextureWaitMsg);
        }
        if (D_00703FF0.b[1] != 0) {
            func_002F0008(p, g_OpLoopEndPrayEffectWaitMsg);
        }
        TODapsSetPos(0x10, 0x28);
        TODapsString(buf);
    }
    if (g_OpRuntimeState.mirror != 0) {
        func_2058398();
    }
}

typedef struct OpHeapSeg {
    u8 *start;
    u8 *end;
    union {
        struct {
            s16 prev;
            s16 next;
        } s;
        s32 link;
    } u;
    s16 max_idx;
    u16 count;
} OpHeapSeg;

u8 *op_heap_init(u8 *buf, int size)
{
    int off;
    u8 *end;

    if (size == 0) {
        return 0;
    }
    for (off = size - 0x10; off >= 0; off -= 0x10) {
        *(u_long128 *)(buf + off) = 0;
    }
    end = buf + size;
    __asm__ volatile("sq $0, -0x10(%0)" : : "r"(end) : "memory");
    __asm__ volatile("sq $0, -0x20(%0)" : : "r"(end) : "memory");
    *(u8 **)(end - 0xC) = buf;
    *(u8 **)(end - 0x10) = buf;
    return end;
}

extern char g_OpMallocHeapOverMsg[];
extern char g_OpFreeNoAddressMsg[];

void *op_malloc(void *a, int size)
{
    u8 *heap = (u8 *)a;
    OpHeapSeg *seg;
    OpHeapSeg *next_seg;
    int next;
    int prev_idx;
    u8 *start;
    OpHeapSeg *cur;
    u8 *end;
    int i;

    size = (size + 0xF) & 0x0FFFFFF0;
    seg = (OpHeapSeg *)(heap - 0x10);
    do {
        cur = seg;
        next = cur->u.s.next;
        if (next != 0) {
            u8 *cur_end = cur->end;
            next_seg = (OpHeapSeg *)(heap - (next << 4));
            if (next_seg->start - cur_end >= size) {
                prev_idx = (heap - (u8 *)seg) / 16;
                start = cur_end;
                end = start + size;
                goto alloc; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            seg = next_seg;
        } else {
            prev_idx = (heap - (u8 *)seg) / 16;
            start = seg->end;
            if (start + size >= heap) {
                DebugPrintf(g_OpMallocHeapOverMsg);
                *(int *)0 = 0;
            }
            break;
        }
    } while (1);
alloc:
    for (i = 2; ; i++) {
        seg = (OpHeapSeg *)(heap - (i << 4));
        if (seg->u.s.prev == 0) {
            seg->u.s.next = next;
            seg->end = start + size;
            seg->u.s.prev = prev_idx;
            seg->start = start;
            seg = (OpHeapSeg *)(heap - (prev_idx << 4));
            seg->u.s.next = i;
            if (next != 0) {
                seg = (OpHeapSeg *)(heap - (next << 4));
                seg->u.s.prev = i;
            }
            if (((OpHeapSeg *)heap)[-1].max_idx < i) {
                ((OpHeapSeg *)heap)[-1].max_idx = i;
            }
            ((OpHeapSeg *)heap)[-1].count++;
            return start;
        }
    }
}

typedef struct OpHeapHdr {
    u8 *start;
    u8 *end;
    s16 prev;
    s16 next;
    s16 max_idx;
    u16 count;
} OpHeapHdr;

void op_free(void *a, void *ptr)
{
    u8 *heap = (u8 *)a;
    int max_idx;
    int i;
    u8 *p;
    OpHeapSeg *seg;
    u8 *base;
    int prev;

    if (ptr == 0) {
        return;
    }
    base = heap;
    max_idx = ((OpHeapHdr *)base)[-1].max_idx;
    for (i = 2; i <= max_idx; i++) {
        seg = (OpHeapSeg *)(base - (i << 4));
        p = (u8 *)ptr;
        if (seg->u.link != 0 && seg->start == p) {
            if (i >= max_idx) {
                ((OpHeapHdr *)base)[-1].max_idx = max_idx - 1;
            }
            prev = seg->u.s.prev;
            i = seg->u.s.next;
            ((OpHeapSeg *)(base - (prev << 4)))->u.s.next = i;
            if (i != 0) {
                ((OpHeapSeg *)(base - (i << 4)))->u.s.prev = prev;
            }
            {
                u16 cnt = ((OpHeapHdr *)base)[-1].count;
                seg->u.link = 0;
                ((OpHeapHdr *)base)[-1].count = cnt - 1;
            }
            return;
        }
    }
    DebugPrintf(g_OpFreeNoAddressMsg);
    *(void **)0 = ptr;
}

int opd_heap_seg_size_sum(u8 *p)
{
    int n = ((u16 *)p)[-1];
    V6Seg *e;
    int total = 0;
    int i;
    int k;

    if (n == 0) {
        return 0;
    }
    e = (V6Seg *)(p - 0x20);
    for (i = 0; i < n; i++) {
        total += e->end - e->start;
        k = e->next;
        if (k == 0) {
            break;
        }
        e = (V6Seg *)(p - k * 16);
    }
    return total;
}

void op_heap_display_set_heap(sptr a, int b) {
    if (g_OpDebugMode != 0) {
        func_206C3B8(b);
        func_206C440(a, b);
    }
}

void op_heap_display_set_par(s32 used, s32 capacity, s32 label) {
    if (g_OpDebugMode != 0) {
        func_206C3F8(used, capacity, label);
    }
}

void op_heap_display_set(int a) {
    if (g_OpDebugMode != 0) {
        func_206C3B8(a);
    }
}

void func_00293DE8(void) {
    if (g_OpDebugMode != 0) {
        func_206C380();
    }
}

void op_fog_param_init(void)
{
    V6Env *e = &g_OpFogParam;
    int unused[4]; /* DEBT(PADDING): the original reserves a 16-byte frame */

    e->v20[1] = 0.0f; /* DEBT(ORDER): first store moved to reproduce the schedule */
    e->v20[0] = 8.0f;
    e->v20[2] = -32.0f;
    e->v20[3] = 128.0f;
    e->v30[0] = 0.0f;
    e->v30[1] = 255.0f;
    e->v30[2] = 0.0f;
    e->v30[3] = 255.0f;
    e->v40[0] = 0.0f;
    e->v40[1] = 0.0f;
    e->v40[2] = 128.0f;
    e->v40[3] = 128.0f;
}

void op_fog_param_set(void)
{
    V6Env *e = &g_OpFogParam;
    int rgb[8]; /* DEBT(PADDING): 3 used, the original buffer is 0x20 bytes */

    yiGetFogColor(rgb);
    e->col[0] = rgb[0];
    e->col[1] = rgb[1];
    e->col[2] = rgb[2];
    yiGetFogParam(&e->f4, &e->f8, &e->fC);
    e->f1C = 255.0f;
    e->f18 = -e->f4;
    e->f14 = 255.0f - e->fC;
    e->f10 = -(255.0f / (e->f8 - e->f4));
}

void op_et_tex_load_triger(int on)
{
    OpCharacterStatus *e;
    int i;
    u8 unused[0x340]; /* DEBT(PADDING): the original frame has an unused 0x340-byte local */

    g_OpEtTexLoadTrigger = on;
    e = owu_chr_status;
    if (on) {
        for (i = 0; i < 208; i++, e++) {
            if (e->chr != 0 && e->characterIndex < 0xF0) {
                owu_chr_drawoff_back[e->characterIndex] &= ~2;
            }
        }
    } else {
        for (i = 0; i < 208; i++, e++) {
            if (e->chr != 0 && e->characterIndex < 0xF0) {
                owu_chr_drawoff_back[e->characterIndex] |= 2;
            }
        }
    }
}

void opd_exit_from_ovl(void) {
    op_oef2_tex_clut_ovl_clear(0xFFFFFFFF);
}

void op_dvd_debug_print(int a)
{
    char buf[1024];

    func_002F0008(buf, g_OpDvdDebugPrintFmt, a);
    AtelPs2DebugString(buf);
}

void op_dvd_debug_print2(int a)
{
    char buf[1024];

    func_002F0008(buf, g_OpDvdDebugPrintFmt, a);
    AtelPs2DebugString2(buf);
}

typedef struct {
    float f00;
    float f04;
    float maxVolume;
    float minVolume;
    float f10;
    float f14;
    float maxPan;
    float minPan;
    float volumeIntercept;
    float volumeSlope;
    float f28;
    float panScale;
} Op3dSoundParam;

extern Op3dSoundParam g_Op3dSoundParam;

enum {
    CUE_IDLE = 0,
    CUE_START_TRANSFER = 1,
    CUE_WAIT_SEP = 2,
    CUE_WAIT_WAVE = 3
};

#define CUE_STREAM_PENDING ((Oef2SoundCue *)-1)

extern Oef2SoundRef g_OpOef2SoundRefTableAlt[OEF2_CUE_CAPACITY];

void op_oef2_sound_init(void)
{
    Oef2SoundQueue *q = &D_006EA790;
    Op3dSoundParam *s;
    Oef2SoundRef *e0 = g_OpOef2SepRefTable;
    Oef2SoundRef *e1 = g_OpOef2SoundRefTableAlt;
    int i;

    for (i = 0; i < OEF2_CUE_CAPACITY; i++) {
        e0->flags = 0;
        e0->id = 0;
        e1->flags = 0;
        e1->id = 0;
        e0++;
        e1++;
        q->pending[i] = 0;
        q->flags[i] = 0;
    }
    s = &g_Op3dSoundParam;
    q->head = 0;
    q->count = 0;
    q->streams[1] = 0;
    q->streams[0] = 0;
    q->phase = CUE_IDLE;
    /* DEBT(ORDER): minVolume/f10 stores placed early to match the original store schedule */
    s->f00 = 32.0f;
    s->minVolume = 96.0f;
    s->f10 = 64.0f;
    s->f04 = 512.0f;
    s->maxVolume = 127.0f;
    s->f14 = 768.0f;
    s->maxPan = 96.0f;
    s->minPan = 32.0f;
    s->f28 = 64.0f;
    s->volumeSlope = -0.06458333134651184f;
    s->volumeIntercept = 129.06666564941406f;
    s->panScale = 1.0f / 24.0f;
}

int op_oef2_sep_is_loaded(Oef2SoundCue *o) {
    int i;
    int key;

    if (o->data.address <= 0x100000) {
        return 0;
    }
    key = DISC_PTR(SepHeader, o->data.address)->id;
    for (i = 0; i < OEF2_CUE_CAPACITY; i++) {
        if (g_OpOef2SepRefTable[i].id == key) {
            return 1;
        }
    }
    return 0;
}

int func_00294180(void) {
    return 0;
}

int op_oef2_sep_wave_load(Oef2SoundCue *o, int flags)
{
    Oef2SoundRef *e;
    SepHeader *p;
    int i;
    s32 bankRef;
    SqsBankHdr *bank;

    if (op_oef2_sep_is_loaded(o) == 0) {
        p = DISC_PTR(SepHeader, o->data.address);
        e = g_OpOef2SepRefTable;
        for (i = 0; i < OEF2_CUE_CAPACITY; i++, e++) {
            if (e->id == 0) {
                e->id = p->id;
                e->flags |= flags;
                SndSepTransSepOnly(p, p->size);
                goto done; /* DEBT(GOTO): break gives a different loop layout */
            }
        }
    done:
    }
    bankRef = o->bankRef.encoded;
    if (bankRef <= 0) {
        return 0;
    }
    bank = DISC_PTR(SqsBankHdr, bankRef);
    SndStandbyBattleWave(bank, SndGetWaveSize(bank));
    return 1;
}

void op_oef2_sep_wave_load_all(Oef2Hdr *res, int flags)
{
    int n = res->cnt[6];
    int i;
    Oef2SoundCue *o;

    for (i = 0; i < n; i++) {
        o = op_oef2_a_get(res, 6, i);
        if (o != 0) {
            op_oef2_sep_wave_load(o, flags);
        }
    }
}

void op_oef2_stream_load(Oef2SoundCue *ent, int ch, int unused)
{
    void *p;

    if (ent != 0) {
        p = DISC_PTR(void, ent->data.address);
        if (ent->type == OEF2_CUE_STREAM) {
            g_OpBattleStreamOn = 1;
            if (ch == 0) {
                V6_D76F0((sptr)p, 0);
                g_OpOef2StreamCueRefs[0] = ent;
            } else {
                V6_D76F0(0, (sptr)p);
                g_OpOef2StreamCueRefs[1] = ent;
            }
        }
    }
}

void op_oef2_sep_free_all(int flags)
{
    Oef2SoundRef *e = g_OpOef2SepRefTable;
    int i;
    int rest;
    int key;

    for (i = 0; i < OEF2_CUE_CAPACITY; i++, e++) {
        if (e->flags & flags) {
            e->flags &= ~flags;
            rest = e->flags;
            if (rest == 0) {
                key = e->id;
                SndSepStop(key);
                SndSepClear(key);
                e->id = 0;
            }
        }
    }
}

/* Only relocated SEP pointers carry a readable sound ID. */
int op_oef2_sep_number_get(Oef2SoundCue *h) {
    if (h->data.address <= 0x100000) {
        return -1;
    }
    return DISC_PTR(SepHeader, h->data.address)->id;
}

int func_002943E0(PtrHolderC *h) {
    if ((uptr)h->pC <= 0x100000) {
        return -1;
    }
    return h->pC->v2;
}

int op_oef2_sound_cue_push(Oef2SoundCue *ent, int arg)
{
    Oef2SoundQueue *q = &D_006EA790;
    u16 count = q->count;
    int idx;

    if (count >= OEF2_CUE_CAPACITY || ent->type != OEF2_CUE_SEP) {
fail:
        return -1;
    }
    if (ent->data.address == 0) {
        goto fail; /* DEBT(GOTO): shares early return block across second check */
    }
    q->count = count + 1;
    idx = (q->head + count) & (OEF2_CUE_CAPACITY - 1);
    q->pending[idx] = ent;
    q->flags[idx] = arg;
}

int op_oef2_stream_cue(Oef2SoundCue *o, int i, int unusedMask) {
    if (o->type != OEF2_CUE_STREAM) {
        return -1;
    }
    if (D_006EA790.streams[i & 1] != 0) {
        return -1;
    }
    D_006EA790.streams[i & 1] = o;
    return 0;
}

int op_oef2_sound_cue_multi(Oef2Hdr *res, u16 from, u16 to, int arg)
{
    u16 end;
    int i;
    Oef2SoundCue *p;

    if (res->cnt[6] == 0) {
        return 0;
    }
    end = to + 1;
    if (end >= res->cnt[6]) {
        end = res->cnt[6];
    }
    for (i = from; i < end; i++) {
        p = op_oef2_a_get(res, 6, i);
        if (p != 0 && p->type == OEF2_CUE_SEP) {
            op_oef2_sound_cue_push(p, arg);
        }
    }
}

int op_oef2_sound_cue_check(int unused)
{
    Oef2SoundQueue *q = &D_006EA790;
    u16 n = 0;

    if (q->streams[0] != 0) {
        if (q->streams[0] != CUE_STREAM_PENDING) {
            return 0x2000;
        }
        if (T6_D85A8(0)) {
            return 0x1000;
        }
        q->streams[0] = 0;
    }
    if (q->streams[1] != 0) {
        if (q->streams[1] != CUE_STREAM_PENDING) {
            return 0x2001;
        }
        if (T6_D85A8(0)) {
            return 0x1001;
        }
        q->streams[1] = 0;
    }
    if (q->count != 0) {
        n = q->count;
    }
    return n;
}

int func_00294618(void) {
    return 0;
}

void op_oef2_sound_cue_trans(int a) {
    while (op_oef2_sound_cue_check(a)) {
        op_oef2_sound_cue_loop();
    }
}

void op_oef2_sound_cue_loop(void)
{
    Oef2SoundQueue *q = &D_006EA790;
    s8 state;
    int idx;
    Oef2SoundCue *obj;

    if (q->count != 0) {
        state = q->phase;
        if (state == CUE_WAIT_SEP) {
            if (SndSyncTrans(0) != 0) {
                return;
            }
            q->phase = CUE_WAIT_WAVE;
            SndStandbySepWave();
            return;
        }
        if (state == CUE_WAIT_WAVE) {
            if (SndSyncWaveTrans(0) != 0) {
                return;
            }
            q->phase = CUE_IDLE;
            q->head++;
            if (--q->count != 0) {
                goto do_next; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            goto check_slots; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        if (state != CUE_START_TRANSFER) {
        do_next:
            q->phase = CUE_WAIT_SEP;
            idx = q->head & (OEF2_CUE_CAPACITY - 1);
            obj = q->pending[idx];
            if (obj == 0) {
                return;
            }
            if (op_oef2_sep_wave_load(obj, q->flags[idx]) == 0) {
                q->phase = CUE_WAIT_WAVE;
            }
            return;
        }
        q->phase = CUE_WAIT_SEP;
        return;
    }
check_slots:
    if (q->streams[0] != 0) {
        if (q->streams[0] != CUE_STREAM_PENDING) {
            op_oef2_stream_load(q->streams[0], 0, 0);
            q->streams[0] = CUE_STREAM_PENDING;
        }
        return;
    }
    if (q->streams[1] != 0) {
        if (q->streams[1] != CUE_STREAM_PENDING) {
            op_oef2_stream_load(q->streams[1], 1, 0);
            q->streams[1] = CUE_STREAM_PENDING;
        }
    }
}

extern float g_OpCameraMatrix[];
struct Vec4;
void op_apply_m_w1(struct Vec4 *dst, const struct Vec4 *matrix, const struct Vec4 *src);
float op_length_get(float *, float *);
float op_deg_get(int, float, float, float, float);

int op_3d_vol_pan_get(const float *pos, int vol, int *out_vol)
{
    float v0[4];
    float v1[4];
    float pad[8];
    Op3dSoundParam *s = &g_Op3dSoundParam;
    float *vp = v0;
    float d;
    float f;
    int v;
    float deg;

    op_apply_m_w1((struct Vec4 *)v0, (const struct Vec4 *)g_OpCameraMatrix, (const struct Vec4 *)pos);
    MMI_SQ_ZERO(0x10, vp);
    f = op_length_get(v0, v1) * s->volumeSlope + s->volumeIntercept;
    if (f > s->maxVolume) {
        f = s->maxVolume;
    }
    if (f < s->minVolume) {
        f = s->minVolume;
    }
    v = (int)f;
    v = (v * vol) / 256;
    if (v >= 0x80) {
        v = 0x7F;
    }
    *out_vol = v;
    deg = op_deg_get(0, 0.0f, 0.0f, v0[0], v0[2]);
    if (deg > 1024.0f && deg < 3072.0f) {
        if (deg < 2048.0f) {
            f = (2048.0f - deg) * s->panScale;
        } else {
            f = -((deg - 2048.0f) * s->panScale);
        }
    } else {
        if (deg < 1024.0f) {
            f = deg * s->panScale;
        } else {
            f = -((4096.0f - deg) * s->panScale);
        }
    }
    f += 64.0f;
    if (f < s->minPan) {
        f = s->minPan;
    }
    if (f > s->maxPan) {
        f = s->maxPan;
    }
    return (int)f;
}

int op_oef2_se_3d_on(Oef2SoundCue *ent, const float *position, int volumeScale)
{
    int pan;
    int vol;
    int h;
    int n;

    if (position != 0) {
        pan = op_3d_vol_pan_get(position, volumeScale, &vol);
    } else {
        vol = volumeScale * 127 / 256;
        pan = 64;
    }
    if (ent->type == OEF2_CUE_SEP) {
        h = op_oef2_sep_number_get(ent);
        if (h >= 0) {
            SndSepPlay(h, pan, vol);
        }
        return 1;
    }
    if (ent->type == OEF2_CUE_STREAM) {
        n = 0;
        g_OpBattleStreamOn = 1;
        SndStopBattleStream();
        if (g_OpOef2StreamCueRefs[0] == ent) {
            SndStartBattleStream(0, pan, vol);
            n++;
        }
        if (g_OpOef2StreamCueRefs[1] == ent) {
            SndStartBattleStream(1, pan, vol);
            n++;
        }
        if (n == 0) {
            DebugPrintf(g_OpStreamFalseFmt, ent);
        }
        return 1;
    }
    return 0;
}

int op_oef2_se_3d_move(Oef2SoundCue *ent, const float *position, int volumeScale)
{
    int pan;
    int vol;
    int h;

    if (position != 0) {
        pan = op_3d_vol_pan_get(position, volumeScale, &vol);
    } else {
        vol = volumeScale * 127 / 256;
        pan = 64;
    }
    if (ent->type == OEF2_CUE_SEP) {
        h = op_oef2_sep_number_get(ent);
        if (h >= 0) {
            if (SndIsSepPlay(h) == 0) {
                return 0;
            }
            SndSepPanDirect(h, pan);
            SndSepVolumeDirect(h, vol);
            return 1;
        }
    }
    if (ent->type == OEF2_CUE_STREAM) {
        SndVagStreamVolumeDirect(vol);
        SndVagStreamPanDirect(pan);
        return 1;
    }
    return 0;
}

int op_oef2_se_on(Oef2SoundCue *ent, int pan, int volumeScale)
{
    int vol = volumeScale * 127 / 256;
    int h;
    int n;

    if (ent->type == OEF2_CUE_SEP) {
        h = op_oef2_sep_number_get(ent);
        if (h >= 0) {
            SndSepPlay(h, pan, vol);
        }
        return 1;
    }
    if (ent->type == OEF2_CUE_STREAM) {
        n = 0;
        g_OpBattleStreamOn = 1;
        SndStopBattleStream();
        if (g_OpOef2StreamCueRefs[0] == ent) {
            SndStartBattleStream(0, pan, vol);
            n++;
        }
        if (g_OpOef2StreamCueRefs[1] == ent) {
            SndStartBattleStream(1, pan, vol);
            n++;
        }
        if (n == 0) {
            DebugPrintf(g_OpStreamFalseFmt, ent);
        }
        return 1;
    }
    return 0;
}

void op_oef2_se_fade_out(Oef2SoundCue *h, int a)
{
    if (h->type == OEF2_CUE_SEP) {
        SndSepVolumeTranslate(op_oef2_sep_number_get(h), a, 0);
    }
}

u8 op_battle_stream_on_get(void) {
    return g_OpBattleStreamOn;
}
