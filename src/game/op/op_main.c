/* tu_314 0x2931b0-0x294cd8: medium; ~op (config/tu_map.tsv) */
/* Start, frame hooks and sound of the op effect system. The main loop (sg_main.c) and the Sphere Grid call the
 * frame hooks, which set up the GS state, pads, random seed and packet buffers. The sound part queues the sound and
 * stream cues of an OEF2 effect resource, moves them to sound memory step by step and plays them with volume and pan
 * from the 3D position. Also here: the heap of the effect scripts and the fog values. */
#include "common.h"
#include "ffx/op_debug.h"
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
#include "op_vu0.h"

extern int g_OpUserNameYonishi[];
extern int g_OpFrameCounter;
extern int g_OpFrameCounter2;
extern sptr g_OpGlobalPacketBufPtr;

int TkGetControlerHist(s32 a, s32 b, s32 c);
void op_pad_set(int a, int b, u16 c);
void opu_debug_check(void);
void func_2058390(void);

void op_view_screen_set(void);
void op_oef2_tex_clut_init(void);
void op_oef2_sound_init(void);
void op_fog_param_init(void);
int op_oef2_sep_wave_load(Oef2SoundCue *cue, int flags);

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
void op_et_battle_init(struct Oef2Hdr *);
void op_et_ffx_init(struct Oef2Hdr *);
void func_002B4340(void);
void op_num(const char *fmt, ...);
void op_num_xy_set(s32, s32);
void func_002B4520(s32);
void func_002B42E0(s32);
void func_002B45E0(void);
void opd_heap_display_init(void);
void op_et_tex_load_triger(s32);

enum {
    OP_VRAM_CLEAR_FIRST = 0x3400,
    OP_VRAM_BLOCK_COUNT = 0x4000,
    OP_NUM_PRIMARY_BLOCK = 0x2C00,
    OP_PACKET_CAPACITY = 0xC0000,
    OP_METER_SCRIPT = 0x800,
    OP_METER_PARTICLE = 0x801,
    OP_METER_PACKET = 0x802
};

/* Stream checks return the transfer stage in the high bits and the
 * channel in bit zero. SEP-only checks return a queue count instead. */
enum {
    STREAM_WAIT_SYNC = 0x1000,
    STREAM_WAIT_LOAD = 0x2000,
    STREAM_CHANNEL_MASK = 1
};

void op_init_ffx(void)
{
    OpDebugControls *controls = &g_OpDebugControls;

    if (g_OpInitFfxDone != 0) {
        return;
    }
    g_OpInitFfxDone = 1;
    ops_init_work();
    if (FFXIsDebug() != 0) {
        s32 viewerProgram = Sg_GetViewerProgram();
        if (viewerProgram == SG_VIEWER_EFFECT || viewerProgram == SG_VIEWER_EFFECT_TEST) {
            func_206B608();
            g_OpRuntimeState.effectViewer = 1;
        } else {
            func_206A6B0();
            g_OpRuntimeState.effectViewer = 0;
        }
    } else {
        g_OpRuntimeState.mirror = 0;
    }
    op_init_draw();
    if (g_OpRuntimeState.primary != 0) {
        g_OpRuntimeState.mirror = 0;
    }
    op_vram_clear(OP_VRAM_CLEAR_FIRST, OP_VRAM_BLOCK_COUNT - OP_VRAM_CLEAR_FIRST);
    /* Independent startup seeds for libc and the VU0 random register. */
    srand(0x3F4CF27B);
    {
        u32 seed = 0xBFBFBFBFU;
        VU0_RAND_SEED(seed);
    }
    if (g_OpRuntimeState.mirror != 0) {
        if (controls->padEnabled != 0) {
            g_OpRuntimeState.debugControls = 1;
            TkSetDebugMenuStatus(0);
        }
        if (controls->textEnabled != 0) {
            func_002B4220(controls->textBlock << 8);
        }
        func_2069D88();
    }
    if (g_OpRuntimeState.primary == 0) {
        int (*start)(s32);
        s32 mirror;
        opu_et_init();
        start = g_OpusCallbacks.effect.start;
        start(0);
        g_OpusHandlePool.encounter = (struct Oef2Hdr *)g_OpEncounterOef2Buf;
        mirror = g_OpRuntimeState.mirror;
        if (mirror != 0) {
            EE_PROTO(s32 (*)(int), opu_test_data_read)(0);
            if (g_OpRuntimeState.userNameMatch != 0) {
                if (controls->resourceMask & OP_TEST_BATTLE) {
                    struct Oef2Hdr *battle = controls->battle.header;
                    g_OpusHandlePool.cur = battle;
                    op_et_battle_init(battle);
                }
                if (controls->resourceMask & OP_TEST_ENCOUNTER) {
                    g_OpusHandlePool.encounter = controls->encounter.header;
                }
            }
        }
        op_et_ffx_init(g_OpusHandlePool.encounter);
    }
    if (g_OpRuntimeState.showTestText != 0) {
        func_002B4220(0x3000);
        func_002B4340();
        op_num(g_OpInitTestStr);
        op_num_xy_set(0x10, 0x10);
        func_002B4520(OP_SPR_BASE);
        func_002B42E0(0);
        func_002B4580(0);
        func_002B45E0();
    }
    if (g_OpRuntimeState.mirror != 0) {
        opd_heap_display_init();
    }
    if (g_OpRuntimeState.primary != 0) {
        controls->textBlock = OP_NUM_PRIMARY_BLOCK;
        func_002B4220(OP_NUM_PRIMARY_BLOCK << 8);
        op_et_tex_load_triger(0);
        op_tex_vdisp_load_triger(0);
    }
}

void ops_init_work(void)
{
    s8 primary;
    u8 *flag;
    int i;
    char *name;

    if (FFXIsPC() != 0) {
        primary = g_OpRuntimeState.primary;
    } else {
        primary = 0;
    }
    memset(&g_OpRuntimeState, 0, sizeof(g_OpRuntimeState));
    g_OpRuntimeState.primary = primary;
    g_OpRuntimeState.fileReadEnabled = 1;
    ops_init_spr();
    memset(&g_OpusHandlePool, 0, sizeof(g_OpusHandlePool));
    flag = &g_OpusHandlePool.flags[3];
    for (i = 3; i >= 0; i--, flag--) {
        *flag = 0xFF;
    }
    op_et_eff_init_all();
    opus_chr_handles_clear();
    op_et_chr_reset_all();
    memset(&g_OpSysFlags, 0, sizeof(g_OpSysFlags));
    g_OpSysFlags.b[OP_SYS_ET_TEXTURE_LOAD] = 1;
    g_OpSysFlags.b[OP_SYS_VDISP_TEXTURE_LOAD] = 1;
    g_OpSysFlags.b[OP_SYS_FULL_FRAME_TEXTURE] = 1;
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
    OpDebugControls *controls = &g_OpDebugControls;

#if defined(FFX_TARGET_JP) || defined(FFX_TARGET_OPM) || defined(FFX_TARGET_EUDEMO) || defined(FFX_TARGET_EUBETA)
    if (g_OpDebugMode != 0 && controls->textEnabled != 0) {
        func_002B4340();
    }
#else
    if (g_OpRuntimeState.mirror != 0 && controls->textEnabled != 0) {
        func_002B4340();
    }
    if (g_OpRuntimeState.primary != 0) {
        func_002B4340();
    }
#endif
}

#ifdef FFX_TARGET_INTL
int op_deferred_reset(void);
#endif

void op_loop_ffx_after(void)
{
    SgDBuff drawBuffers;
    s32 drawPage;
    SgDBuffDc *buffers;

    g_OpFrameCounter++;
    g_OpFrameCounter2++;
    buffers = Sg_GetDBuffDC(&drawPage);
    drawBuffers.page[0].draw = buffers->page[0].draw[0];
    drawBuffers.page[1].draw = buffers->page[1].draw[0];
    op_gs1_init_thunk(&drawBuffers, drawPage & 1);
    op_pad_set(0, 0, TkGetControlerHist(0, 0, 0) & 0xFFFF);
    op_pad_set(1, 0, TkGetControlerHist(1, 0, 0) & 0xFFFF);
    op_random_seed();
    g_OpEffectPacketCursor = g_OpEffectPacketBufPtr;
    g_OpGlobalPacketCursor = g_OpGlobalPacketBufPtr;
#ifdef FFX_TARGET_INTL
    op_deferred_reset();
#endif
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
int opd_heap_seg_size_sum(u8 *p);
void func_2068188(void);
void func_2068988(void);
void func_2069078(void);
void func_206C488(void);
void func_20694D0(void);
int TODebugGetPadPrintFlag(void);
int op_oef2_sound_cue_check(int);
int op_oef2_tex_clut_cue_check(int);
void TODapsString(char *);
void func_2058398(void);

void op_loop_end_ffx(void)
{
    char buf[0x400];
    OpDebugControls *controls = &g_OpDebugControls;
    int cue;

    if (g_OpRuntimeState.mirror != 0) {
        HHead *heap;
        s16 sync;

        TkFlushSyncH(3);
        sync = TkGetSyncH(3);
        g_OpLoopEndSyncH = sync;
        TkRestartSyncH(3);
        opd_heap_display_set_par(opd_heap_seg_size_sum(g_OpusResidentStorage.header.pool.heap), OPUS_HEAP_SIZE, OP_METER_SCRIPT);
        heap = &g_OpPartHeapMgr.main;
        /* DEBT(REG): s2 holds this span before the sound queue status. */
        cue = (sptr)heap->last - (sptr)heap->first;
        opd_heap_display_set_par(heap->used, cue / 2, OP_METER_PARTICLE);
        opd_heap_display_set_par(g_OpEffectPacketCursor - g_OpEffectPacketBufPtr, OP_PACKET_CAPACITY, OP_METER_PACKET);
        if (controls->b1 != 0) {
            if (g_OpRuntimeState.b0C == 0) {
                if (controls->b3 != 0) {
                    func_2068188();
                    func_2068988();
                }
                func_2069078();
                func_206C488();
            } else {
                if (controls->b9 & 1) {
                    func_2069078();
                }
                if (controls->b9 & 2) {
                    func_206C488();
                }
            }
        } else {
            if (controls->b9 & 1) {
                func_2069078();
            }
            if (controls->b9 & 2) {
                func_206C488();
            }
        }
        if (g_OpRuntimeState.effectViewer == 1) {
            func_20694D0();
        }
    }
    if (g_OpSysFlags.overlayActive != 0 && TODebugGetPadPrintFlag() != 0) {
        char *p;

        p = buf + sprintf(buf, g_OpLoopEndOverlayMsg);
        cue = op_oef2_sound_cue_check(OEF2_OVERLAY_MASK);
        if (cue != 0) {
            p += sprintf(p, g_OpLoopEndSoundWaitMsg);
            p += sprintf(p, g_OpLoopEndSepCountFmt, g_OpOef2SoundQueue.count);
            p += sprintf(p, g_OpLoopEndSepTransFmt, g_OpOef2SoundQueue.phase);
            if (cue & STREAM_WAIT_SYNC) {
                if (cue & STREAM_CHANNEL_MASK) {
                    p += sprintf(p, g_OpLoopEndStreamCue1Msg);
                } else {
                    p += sprintf(p, g_OpLoopEndStreamCue0Msg);
                }
            } else if (cue & STREAM_WAIT_LOAD) {
                if (cue & STREAM_CHANNEL_MASK) {
                    p += sprintf(p, g_OpLoopEndStreamTrans1Msg);
                } else {
                    p += sprintf(p, g_OpLoopEndStreamTrans0Msg);
                }
            }
        }
        if (op_oef2_tex_clut_cue_check(OEF2_OVERLAY_MASK) != 0) {
            p += sprintf(p, g_OpLoopEndTextureWaitMsg);
        }
        if (g_OpSysFlags.b[OP_SYS_PRAY_WAIT] != 0) {
            sprintf(p, g_OpLoopEndPrayEffectWaitMsg);
        }
        TODapsSetPos(0x10, 0x28);
        TODapsString(buf);
    }
    if (g_OpRuntimeState.mirror != 0) {
        func_2058398();
    }
}

/* The heap grows from its start, the segments grow down from its end. Segment 1 is the head of the list, and its max_idx
 * and count belong to the whole heap. */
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

/* Segment index of the heap that ends at heapEnd */
#define OP_HEAP_SEG(heapEnd, index) ((OpHeapSeg *)(heapEnd) - (index))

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
    MMI_SQ_ZERO(-0x10, end);
    MMI_SQ_ZERO(-0x20, end);
    OP_HEAP_SEG(end, 1)->end = buf;
    OP_HEAP_SEG(end, 1)->start = buf;
    return end;
}

extern char g_OpMallocHeapOverMsg[];
extern char g_OpFreeNoAddressMsg[];

/* First-fit search in address order. Reuse an unused descriptor after
 * finding a gap or reaching the last live segment. */
void *op_malloc(void *heapEnd, int size)
{
    u8 *heap = heapEnd;
    OpHeapSeg *seg;
    OpHeapSeg *next_seg;
    int next;
    int prev_idx;
    u8 *start;
    OpHeapSeg *cur;
    int i;

    size = (size + 0xF) & 0x0FFFFFF0;
    seg = OP_HEAP_SEG(heap, 1);
    do {
        cur = seg;
        next = cur->u.s.next;
        if (next != 0) {
            u8 *cur_end = cur->end;
            next_seg = OP_HEAP_SEG(heap, next);
            if (next_seg->start - cur_end >= size) {
                prev_idx = (heap - (u8 *)seg) / (int)sizeof(OpHeapSeg);
                start = cur_end;
                goto alloc; /* DEBT(GOTO): break rotates the first-fit search */
            }
            seg = next_seg;
        } else {
            prev_idx = (heap - (u8 *)seg) / (int)sizeof(OpHeapSeg);
            start = seg->end;
            if (start + size >= heap) {
                OpDebugPrintf(g_OpMallocHeapOverMsg);
                *(int *)0 = 0;
            }
            break;
        }
    } while (1);
alloc:
    for (i = 2; ; i++) {
        seg = OP_HEAP_SEG(heap, i);
        if (seg->u.s.prev == 0) {
            seg->u.s.next = next;
            seg->end = start + size;
            seg->u.s.prev = prev_idx;
            seg->start = start;
            seg = OP_HEAP_SEG(heap, prev_idx);
            seg->u.s.next = i;
            if (next != 0) {
                seg = OP_HEAP_SEG(heap, next);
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

void op_free(void *heapEnd, void *ptr)
{
    u8 *heap = heapEnd;
    int max_idx;
    int i;
    u8 *start;
    OpHeapSeg *seg;
    u8 *base;
    int prev;

    if (ptr == 0) {
        return;
    }
    /* DEBT(CAST): OP_HEAP_SEG(heap, 1) folds the base address differently.
     * The original keeps a second copy of the segment table base. */
    base = heap;
    max_idx = ((OpHeapSeg *)base)[-1].max_idx;
    for (i = 2; i <= max_idx; i++) {
        seg = OP_HEAP_SEG(base, i);
        start = ptr;
        if (seg->u.link != 0 && seg->start == start) {
            if (i >= max_idx) {
                ((OpHeapSeg *)base)[-1].max_idx = max_idx - 1;
            }
            prev = seg->u.s.prev;
            i = seg->u.s.next;
            OP_HEAP_SEG(base, prev)->u.s.next = i;
            if (i != 0) {
                OP_HEAP_SEG(base, i)->u.s.prev = prev;
            }
            {
                u16 count = ((OpHeapSeg *)base)[-1].count;
                seg->u.link = 0;
                ((OpHeapSeg *)base)[-1].count = count - 1;
            }
            return;
        }
    }
    OpDebugPrintf(g_OpFreeNoAddressMsg);
    *(void **)0 = ptr;
}

int opd_heap_seg_size_sum(u8 *heap)
{
    int count = OP_HEAP_SEG(heap, 1)->count;
    OpHeapSeg *seg;
    int total = 0;
    int i;
    u16 next;

    if (count == 0) {
        return 0;
    }
    seg = OP_HEAP_SEG(heap, 2);
    for (i = 0; i < count; i++) {
        total += seg->end - seg->start;
        next = seg->u.s.next;
        if (next == 0) {
            break;
        }
        seg = OP_HEAP_SEG(heap, next);
    }
    return total;
}

void op_heap_display_set_heap(sptr heap, int label) {
    if (g_OpDebugMode != 0) {
        opd_heap_display_set(label);
        func_206C440(heap, label);
    }
}

void op_heap_display_set_par(s32 used, s32 capacity, s32 label) {
    if (g_OpDebugMode != 0) {
        opd_heap_display_set_par(used, capacity, label);
    }
}

void op_heap_display_set(int label) {
    if (g_OpDebugMode != 0) {
        opd_heap_display_set(label);
    }
}

void op_heap_display_init(void) {
    if (g_OpDebugMode != 0) {
        opd_heap_display_init();
    }
}

void op_fog_param_init(void)
{
    OpFogParam *param = &g_OpFogParam;
    int unused[4]; /* DEBT(PADDING): the original reserves a 16-byte frame */

    param->colorScale.slope = 8.0f;
    param->colorScale.min = 0.0f;
    param->colorScale.offset = -32.0f;
    param->colorScale.max = 128.0f;
    param->constantFog.slope = 0.0f;
    param->constantFog.min = 255.0f;
    param->constantFog.offset = 0.0f;
    param->constantFog.max = 255.0f;
    param->constantScale.slope = 0.0f;
    param->constantScale.min = 0.0f;
    param->constantScale.offset = 128.0f;
    param->constantScale.max = 128.0f;
}

void op_fog_param_set(void)
{
    OpFogParam *param = &g_OpFogParam;
    int rgb[4]; /* yiGetFogColor writes four */
    int unused[4]; /* DEBT(PADDING): 16 more bytes in the original frame, as in op_fog_param_init */

    yiGetFogColor(rgb);
    param->color[0] = rgb[0];
    param->color[1] = rgb[1];
    param->color[2] = rgb[2];
    yiGetFogParam(&param->nearDepth, &param->farDepth, &param->amount);
    param->fog.max = 255.0f;
    param->fog.offset = -param->nearDepth;
    param->fog.min = 255.0f - param->amount;
    param->fog.slope = -(255.0f / (param->farDepth - param->nearDepth));
}

void op_et_tex_load_triger(int on)
{
    enum { HIDE_TEXTURE_OFF = 2 };
    OpCharacterStatus *character;
    int i;
    int unused[OP_EXTRA_HANDLES]; /* DEBT(PADDING): one unused word per status slot */

    g_OpEtTexLoadTrigger = on;
    character = owu_chr_status;
    if (on) {
        for (i = 0; i < OP_EXTRA_HANDLES; i++, character++) {
            if (character->chr != 0 && character->characterIndex < OP_CHARACTER_COUNT) {
                owu_chr_drawoff_back[character->characterIndex] &= ~HIDE_TEXTURE_OFF;
            }
        }
    } else {
        for (i = 0; i < OP_EXTRA_HANDLES; i++, character++) {
            if (character->chr != 0 && character->characterIndex < OP_CHARACTER_COUNT) {
                owu_chr_drawoff_back[character->characterIndex] |= HIDE_TEXTURE_OFF;
            }
        }
    }
}

void opd_exit_from_ovl(void) {
    op_oef2_tex_clut_ovl_clear(0xFFFFFFFF);
}

void op_dvd_debug_print(int value)
{
    char buf[1024];

    sprintf(buf, g_OpDvdDebugPrintFmt, value);
    AtelPs2DebugString(buf);
}

void op_dvd_debug_print2(int value)
{
    char buf[1024];

    sprintf(buf, g_OpDvdDebugPrintFmt, value);
    AtelPs2DebugString2(buf);
}

typedef struct {
    float nearDistance; /* the volume falls from maxVolume here to minVolume at farDistance */
    float farDistance;
    float maxVolume;
    float minVolume;
    float f10; /* never read */
    float panAngle; /* the pan reaches maxPan at this angle, in 1/4096 turn */
    float maxPan;
    float minPan;
    float volumeIntercept;
    float volumeSlope;
    float centerPan;
    float panScale;
} Op3dSoundParam;

extern Op3dSoundParam g_Op3dSoundParam;

enum {
    CUE_IDLE = 0,
    CUE_START_TRANSFER = 1,
    CUE_WAIT_SEP = 2,
    CUE_WAIT_WAVE = 3
};

enum { CUE_ADDRESS_FLOOR = 0x100000 };

#define CUE_STREAM_PENDING ((Oef2SoundCue *)-1)

extern Oef2SoundRef g_OpOef2SoundRefTableAlt[OEF2_CUE_CAPACITY];

void op_oef2_sound_init(void)
{
    Oef2SoundQueue *queue = &g_OpOef2SoundQueue;
    Op3dSoundParam *param;
    Oef2SoundRef *sepRef = g_OpOef2SepRefTable;
    Oef2SoundRef *altRef = g_OpOef2SoundRefTableAlt;
    int i;

    for (i = 0; i < OEF2_CUE_CAPACITY; i++) {
        sepRef->id = sepRef->flags = 0;
        altRef->id = altRef->flags = 0;
        sepRef++;
        altRef++;
        queue->pending[i] = 0;
        queue->flags[i] = 0;
    }
    param = &g_Op3dSoundParam;
    queue->head = 0;
    queue->count = 0;
    queue->streams[0] = queue->streams[1] = 0;
    queue->phase = CUE_IDLE;
    param->nearDistance = 32.0f;
    param->farDistance = 512.0f;
    param->maxVolume = 127.0f;
    param->minVolume = 96.0f;
    param->f10 = 64.0f;
    param->panAngle = 768.0f;
    param->maxPan = 96.0f;
    param->minPan = 32.0f;
    param->centerPan = (param->minPan + param->maxPan) * 0.5f;
    param->volumeSlope = (param->minVolume - param->maxVolume) / (param->farDistance - param->nearDistance);
    param->volumeIntercept = param->maxVolume - param->volumeSlope * param->nearDistance;
    param->panScale = (param->maxPan - param->centerPan) / param->panAngle;
}

int op_oef2_sep_is_loaded(Oef2SoundCue *cue) {
    int i;
    int id;

    if (cue->data.address <= CUE_ADDRESS_FLOOR) {
        return 0;
    }
    id = DISC_PTR(SepHeader, cue->data.address)->id;
    for (i = 0; i < OEF2_CUE_CAPACITY; i++) {
        if (g_OpOef2SepRefTable[i].id == id) {
            return 1;
        }
    }
    return 0;
}

int func_00294180(void) {
    return 0;
}

int op_oef2_sep_wave_load(Oef2SoundCue *cue, int flags)
{
    Oef2SoundRef *ref;
    SepHeader *sep;
    int i;
    s32 bankRef;
    SqsBankHdr *bank;

    if (op_oef2_sep_is_loaded(cue) == 0) {
        sep = DISC_PTR(SepHeader, cue->data.address);
        ref = g_OpOef2SepRefTable;
        i = 0;
        do {
            if (ref->id == 0) {
                ref->id = sep->id;
                ref->flags |= flags;
                SndSepTransSepOnly(sep, sep->size);
                break;
            }
            i++;
            ref++;
        } while (i < OEF2_CUE_CAPACITY);
    }
    bankRef = cue->bankRef.encoded;
    if (bankRef <= 0) {
        return 0;
    }
    bank = DISC_PTR(SqsBankHdr, bankRef);
    SndStandbyBattleWave(bank, SndGetWaveSize(bank));
    return 1;
}

void op_oef2_sep_wave_load_all(Oef2Hdr *res, int flags)
{
    int count = res->cnt[OEF2_TABLE_SOUNDS];
    int i;
    Oef2SoundCue *cue;

    for (i = 0; i < count; i++) {
        cue = op_oef2_a_get(res, OEF2_TABLE_SOUNDS, i);
        if (cue != 0) {
            op_oef2_sep_wave_load(cue, flags);
        }
    }
}

void op_oef2_stream_load(Oef2SoundCue *cue, int channel, int unused)
{
    void *stream;

    if (cue != 0) {
        stream = DISC_PTR(void, cue->data.address);
        if (cue->type == OEF2_CUE_STREAM) {
#ifndef FFX_TARGET_JP
            g_OpBattleStreamOn = 1;
#endif
            if (channel == 0) {
                V6_D76F0((sptr)stream, 0);
                g_OpOef2StreamCueRefs[0] = cue;
            } else {
                V6_D76F0(0, (sptr)stream);
                g_OpOef2StreamCueRefs[1] = cue;
            }
        }
    }
}

void op_oef2_sep_free_all(int flags)
{
    Oef2SoundRef *ref = g_OpOef2SepRefTable;
    int i;
    int rest;
    int id;

    for (i = 0; i < OEF2_CUE_CAPACITY; i++, ref++) {
        if (ref->flags & flags) {
            ref->flags &= ~flags;
            rest = ref->flags;
            if (rest == 0) {
                id = ref->id;
                SndSepStop(id);
                SndSepClear(id);
                ref->id = 0;
            }
        }
    }
}

/* Only relocated SEP pointers carry a readable sound ID. */
int op_oef2_sep_number_get(Oef2SoundCue *cue) {
    if (cue->data.address <= CUE_ADDRESS_FLOOR) {
        return -1;
    }
    return DISC_PTR(SepHeader, cue->data.address)->id;
}

int op_oef2_wave_number_get(Oef2SoundCue *cue) {
    if (cue->bankRef.address <= CUE_ADDRESS_FLOOR) {
        return -1;
    }
    return DISC_PTR(SqsBankHdr, cue->bankRef.address)->id;
}

int op_oef2_sound_cue_push(Oef2SoundCue *cue, int flags)
{
    Oef2SoundQueue *queue = &g_OpOef2SoundQueue;
    u16 count = queue->count;
    int slot;

    if (count >= OEF2_CUE_CAPACITY || cue->type != OEF2_CUE_SEP) {
    fail:
        return -1;
    }
    if (cue->data.address == 0) {
        goto fail; /* DEBT(GOTO): combining the guards moves the return after this load */
    }
    queue->count = count + 1;
    slot = (queue->head + count) & (OEF2_CUE_CAPACITY - 1);
    queue->pending[slot] = cue;
    queue->flags[slot] = flags;
    NO_RESULT;
}

int op_oef2_stream_cue(Oef2SoundCue *cue, int channel, int unusedMask) {
    if (cue->type != OEF2_CUE_STREAM) {
        return -1;
    }
    if (g_OpOef2SoundQueue.streams[channel & 1] != 0) {
        return -1;
    }
    g_OpOef2SoundQueue.streams[channel & 1] = cue;
    return 0;
}

int op_oef2_sound_cue_multi(Oef2Hdr *res, u16 from, u16 to, int flags)
{
    u16 end;
    int i;
    Oef2SoundCue *cue;

    if (res->cnt[OEF2_TABLE_SOUNDS] == 0) {
        return 0;
    }
    end = to + 1;
    if (end >= res->cnt[OEF2_TABLE_SOUNDS]) {
        end = res->cnt[OEF2_TABLE_SOUNDS];
    }
    for (i = from; i < end; i++) {
        cue = op_oef2_a_get(res, OEF2_TABLE_SOUNDS, i);
        if (cue != 0 && cue->type == OEF2_CUE_SEP) {
            op_oef2_sound_cue_push(cue, flags);
        }
    }
    NO_RESULT;
}

int op_oef2_sound_cue_check(int unused)
{
    Oef2SoundQueue *queue = &g_OpOef2SoundQueue;
    u16 count = 0;

    if (queue->streams[0] != 0) {
        if (queue->streams[0] != CUE_STREAM_PENDING) {
            return STREAM_WAIT_LOAD;
        }
        if (SndDataSendSync(0)) {
            return STREAM_WAIT_SYNC;
        }
        queue->streams[0] = 0;
    }
    if (queue->streams[1] != 0) {
        if (queue->streams[1] != CUE_STREAM_PENDING) {
            return STREAM_WAIT_LOAD | 1;
        }
        if (SndDataSendSync(0)) {
            return STREAM_WAIT_SYNC | 1;
        }
        queue->streams[1] = 0;
    }
    if (queue->count != 0) {
        count = queue->count;
    }
    return count;
}

int func_00294618(void) {
    return 0;
}

void op_oef2_sound_cue_trans(int mask) {
    while (op_oef2_sound_cue_check(mask)) {
        op_oef2_sound_cue_loop();
    }
}

/* Tick one SEP or wave transfer first. The stream channels share the
 * transfer path and are serviced in order once the SEP queue drains. */
void op_oef2_sound_cue_loop(void)
{
    Oef2SoundQueue *queue = &g_OpOef2SoundQueue;
    s8 state;
    int slot;
    Oef2SoundCue *cue;

    if (queue->count != 0) {
        state = queue->phase;
        if (state == CUE_WAIT_SEP) {
            if (SndSyncTrans(0) != 0) {
                return;
            }
            queue->phase = CUE_WAIT_WAVE;
            SndStandbySepWave();
            return;
        }
        if (state == CUE_WAIT_WAVE) {
            if (SndSyncWaveTrans(0) != 0) {
                return;
            }
            queue->phase = CUE_IDLE;
            queue->head++;
            if (--queue->count != 0) {
                goto dispatchSep; /* DEBT(GOTO): avoid a second queue count test on the idle path */
            }
        } else if (state != CUE_START_TRANSFER) {
        dispatchSep:
            queue->phase = CUE_WAIT_SEP;
            slot = queue->head & (OEF2_CUE_CAPACITY - 1);
            cue = queue->pending[slot];
            if (cue == 0) {
                return;
            }
            if (op_oef2_sep_wave_load(cue, queue->flags[slot]) == 0) {
                queue->phase = CUE_WAIT_WAVE;
            }
            return;
        } else {
            queue->phase = CUE_WAIT_SEP;
            return;
        }
    }
    if (queue->streams[0] != 0) {
        if (queue->streams[0] != CUE_STREAM_PENDING) {
            op_oef2_stream_load(queue->streams[0], 0, 0);
            queue->streams[0] = CUE_STREAM_PENDING;
        }
        return;
    }
    if (queue->streams[1] != 0) {
        if (queue->streams[1] != CUE_STREAM_PENDING) {
            op_oef2_stream_load(queue->streams[1], 1, 0);
            queue->streams[1] = CUE_STREAM_PENDING;
        }
    }
}

extern float g_OpCameraMatrix[];
void op_apply_m_w1(Vec4 *dst, const Vec4 *matrix, const Vec4 *src);

int op_3d_vol_pan_get(const float *pos, int volumeScale, int *volume)
{
    /* The position in view space, then the origin: the original stores the second through the pointer to the first.
     * DEBT(PADDING): rows 2 and 3 are unused, only the size of the frame shows them. */
    Vec4 work[4];
    Op3dSoundParam *param = &g_Op3dSoundParam;
    Vec4 *rows = work;
    float value;
    int scaled;
    float angle;

    op_apply_m_w1(&work[0], (const Vec4 *)g_OpCameraMatrix, (const Vec4 *)pos);
    MMI_SQ_ZERO(0x10, rows); /* rows[1] */
    value = op_length_get(&work[0].x, &work[1].x) * param->volumeSlope + param->volumeIntercept;
    if (value > param->maxVolume) {
        value = param->maxVolume;
    }
    if (value < param->minVolume) {
        value = param->minVolume;
    }
    scaled = (int)value;
    scaled = (scaled * volumeScale) / CUE_VOLUME_UNITY;
    if (scaled > CUE_VOLUME_MAX) {
        scaled = CUE_VOLUME_MAX;
    }
    *volume = scaled;
    angle = op_deg_get(0, 0.0f, 0.0f, work[0].x, work[0].z);
    /* Fold the rear half of a 4096-unit turn onto the front half. */
    if (angle > 1024.0f && angle < 3072.0f) {
        if (angle < 2048.0f) {
            value = (2048.0f - angle) * param->panScale;
        } else {
            value = -((angle - 2048.0f) * param->panScale);
        }
    } else {
        if (angle < 1024.0f) {
            value = angle * param->panScale;
        } else {
            value = -((4096.0f - angle) * param->panScale);
        }
    }
    value += CUE_PAN_CENTER;
    if (value < param->minPan) {
        value = param->minPan;
    }
    if (value > param->maxPan) {
        value = param->maxPan;
    }
    return (int)value;
}

int op_oef2_se_3d_on(Oef2SoundCue *cue, const float *position, int volumeScale)
{
    int pan;
    int volume;
    int id;
    int started;

    if (position != 0) {
        pan = op_3d_vol_pan_get(position, volumeScale, &volume);
    } else {
        volume = volumeScale * CUE_VOLUME_MAX / CUE_VOLUME_UNITY;
        pan = CUE_PAN_CENTER;
    }
    if (cue->type == OEF2_CUE_SEP) {
        id = op_oef2_sep_number_get(cue);
        if (id >= 0) {
            SndSepPlay(id, pan, volume);
        }
        return 1;
    }
    if (cue->type == OEF2_CUE_STREAM) {
        started = 0;
#ifndef FFX_TARGET_JP
        g_OpBattleStreamOn = 1;
#endif
        SndStopBattleStream();
        if (g_OpOef2StreamCueRefs[0] == cue) {
            SndStartBattleStream(0, pan, volume);
            started++;
        }
        if (g_OpOef2StreamCueRefs[1] == cue) {
            SndStartBattleStream(1, pan, volume);
            started++;
        }
        if (started == 0) {
            OpDebugPrintf(g_OpStreamFalseFmt, cue);
        }
        return 1;
    }
    return 0;
}

int op_oef2_se_3d_move(Oef2SoundCue *cue, const float *position, int volumeScale)
{
    int pan;
    int volume;
    int id;

    if (position != 0) {
        pan = op_3d_vol_pan_get(position, volumeScale, &volume);
    } else {
        volume = volumeScale * CUE_VOLUME_MAX / CUE_VOLUME_UNITY;
        pan = CUE_PAN_CENTER;
    }
    if (cue->type == OEF2_CUE_SEP) {
        id = op_oef2_sep_number_get(cue);
        if (id >= 0) {
            if (SndIsSepPlay(id) == 0) {
                return 0;
            }
            SndSepPanDirect(id, pan);
            SndSepVolumeDirect(id, volume);
            return 1;
        }
    }
    if (cue->type == OEF2_CUE_STREAM) {
        SndVagStreamVolumeDirect(volume);
        SndVagStreamPanDirect(pan);
        return 1;
    }
    return 0;
}

int op_oef2_se_on(Oef2SoundCue *cue, int pan, int volumeScale)
{
    int volume = volumeScale * CUE_VOLUME_MAX / CUE_VOLUME_UNITY;
    int id;
    int started;

    if (cue->type == OEF2_CUE_SEP) {
        id = op_oef2_sep_number_get(cue);
        if (id >= 0) {
            SndSepPlay(id, pan, volume);
        }
        return 1;
    }
    if (cue->type == OEF2_CUE_STREAM) {
        started = 0;
#ifndef FFX_TARGET_JP
        g_OpBattleStreamOn = 1;
#endif
        SndStopBattleStream();
        if (g_OpOef2StreamCueRefs[0] == cue) {
            SndStartBattleStream(0, pan, volume);
            started++;
        }
        if (g_OpOef2StreamCueRefs[1] == cue) {
            SndStartBattleStream(1, pan, volume);
            started++;
        }
        if (started == 0) {
            OpDebugPrintf(g_OpStreamFalseFmt, cue);
        }
        return 1;
    }
    return 0;
}

void op_oef2_se_fade_out(Oef2SoundCue *cue, int duration)
{
    if (cue->type == OEF2_CUE_SEP) {
        SndSepVolumeTranslate(op_oef2_sep_number_get(cue), duration, 0);
    }
}

#ifndef FFX_TARGET_JP
u8 op_battle_stream_on_get(void) {
    return g_OpBattleStreamOn;
}
#endif

#ifndef FFX_PARTIAL_EE
/* ops_init_work compares exactly seven characters, one int per letter. */
int g_OpUserNameYonishi[7] PAL_DATA("op_user_name") = { 'y', 'o', 'n', 'i', 's', 'h', 'i' };
#endif
