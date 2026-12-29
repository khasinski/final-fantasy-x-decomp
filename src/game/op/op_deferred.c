/* Korean International draws part of the effect list through GIF DMA interrupts.
 * The queue follows submission order while interrupt tags follow model depth. */
#ifdef FFX_TARGET_INTL
#include "common.h"
#include "ffx/op_debug.h"
#include "ffx/gs_regs.h"
#include "ffx/gs_psm.h"
#include "ffx/menu_to_ext.h" /* SCE_GIF_SET_TAG, SCE_GS_SET_* */
#include "ffx/dma_channel.h"
#include "ffx/gs_env.h"
#include "ffx/model_draw.h"
#include "vu0.h"
#include "ffx/op_trail.h"
#include "ffx/op_packed_resource.h"
#include "ffx/particle_vector.h"
#include "ffx/particle_work_ext.h"
#include "ffx/op_sif_ext.h"
#include "ffx/globals.h"
#include "op_vu0.h"
#include "op_deferred.h"

extern s32 D_003F3824;
extern s32 D_003F3828;
extern s16 g_OpOtDrawTime[3];
extern OpChain10 g_OpOtBucketMain[];
extern OpChain10 g_OpWotBucket[];
extern OpChain10 g_OpModelOrderingTable[];
extern OpChain10 g_OpOtBucketAfterPpp[];
extern OpChain10 g_OpOtBucketLast[];
void op_wot_chain_init(void);
int op_deferred_handler(int channel);
int AddDmacHandler(int channel, int (*handler)(int), int next);
int EnableDmac(int channel);
int DisableDmac(int channel);
int RemoveDmacHandler(int channel, int id);

enum {
    GIF_CHANNEL = 2,
    DMA_MODE_MASK = 3 << 2,
    DMA_RUNNING = 1 << 8,
    DMA_START_INTERRUPT_CHAIN = DMA_RUNNING | (1 << 7) | (1 << 2) | 1,
    DMA_TAG_ID_MASK = 7 << 28,
    DMA_TAG_IRQ = 0x80000000U,
    MODEL_BUCKETS = 0x1000,
    DRAW_MODEL = 0,
    DRAW_SHAPE = 1
};

void op_ot_draw(void) {
    s32 startTime;

    D_003F3828 = 0; /* nothing in the C code reads these two */
    D_003F3824 = 0;
    op_func_before_ot_run();
    startTime = EE_T0_COUNT & 0xFFFF;
    op_et_tex_load();
    op_tex_pool_load();
    sceGsSyncPath(0, 0);
    FlushCache(0);
    {
        int handler;
        OpChain10 *head;
        /* DEBT(REG): without v1 the GIF base is materialized after polling. */
        register DmaChannel *gif __asm__("$3");
        u32 control;
        s32 address;

        head = g_OpOtBucketMain;
        handler = AddDmacHandler(GIF_CHANNEL, op_deferred_handler, 0);
        EnableDmac(GIF_CHANNEL);
        gif = DMA_GIF_CHANNEL;
#if VU0_ASM
        /* D2_TADR is sampled before polling D2_CHCR. A tag address of -1 suppresses the write. */
        __asm__("lw %0, 0x1000A030" : "=r"(address));
        do {
            __asm__ volatile("lw %0, 0x1000A000" : "=r"(control) : : "memory");
        } while (control & DMA_RUNNING);
        if (address != -1) {
            __asm__ volatile("sw %0, 0x1000A030" : : "r"(head) : "memory");
        }
#else
        address = gif->tadr;
        do {
            control = gif->chcr.word;
        } while (control & DMA_RUNNING);
        if (address != -1) {
            gif->tadr = (u32)(uptr)head;
        }
#endif
        {
            /* DEBT(ORDER): keep the QWC store between loading and applying the mask. */
            u32 command = ~DMA_MODE_MASK;
            __asm__ volatile("" : "+r"(command) : : "memory");
            gif->qwc = 0;
            __asm__ volatile("" : "+r"(command) : : "memory");
            command &= control;
            gif->chcr.word = command | DMA_START_INTERRUPT_CHAIN;
        }
        /* DEBT(ORDER): keep the chain address live through the transfer start. */
        __asm__ volatile("" : : "r"(head));
        sceGsSyncPath(0, 0);
        DisableDmac(GIF_CHANNEL);
        RemoveDmacHandler(GIF_CHANNEL, handler);
    }
    pppCallbackListRun(&g_pppOtList);
    op_func_after_ot3d_run();
    sceGsSyncPath(0, 0);
    FlushCache(0);
    sceDmaSend(g_OpDmaGif, g_OpOtBucketAfterPpp);
    if (g_OpSysFlags.b[OP_SYS_WOT] != 0) {
        op_wot_chain_init();
    }
    op_func_before_wot_run();
    if (g_OpSysFlags.b[OP_SYS_WOT] != 0) {
        sceGsSyncPath(0, 0);
        FlushCache(0);
        sceDmaSend(g_OpDmaGif, g_OpWotBucket);
    }
    sceGsSyncPath(0, 0);
    FlushCache(0);
    sceDmaSend(g_OpDmaGif, g_OpOtBucketLast);
    sceGsSyncPath(0, 0);
    op_func_final_run();
    g_OpOtDrawTime[0] = EE_T0_COUNT - startTime;
}

#include "op_bucket.h"

typedef struct OpDeferredPacket {
    OpChain10 chain;
    u16 isShape, kind;
    struct OpDeferredPacket *next;
    u32 reserved;
    void *object;
} OpDeferredPacket;

typedef struct OpDeferredQueue {
    int count;
    OpDeferredPacket *first;
    OpDeferredPacket *last;
    u32 reserved;
    u32 control, madr, tadr;
} OpDeferredQueue;
extern OpDeferredQueue g_OpDeferredQueue;

/* A DMA interrupt tag marks the depth at which the callback should process this entry. */
void op_packet_add_ot_deferred(void *pkt, s32 depth, int unused, int isShape, int kind)
{
    /* DEBT(REG): the tag and entry alias, but the link stores use a2 and
     * the queue stores use t2. Unpinning the bucket changes v1 to a0. */
    register OpDeferredPacket *entry __asm__("$10") = pkt;
    register OpChain10 *chain __asm__("$6");
    register int bucket __asm__("$3");
    register int priority __asm__("$5") = depth;
    register OpDeferredQueue *queue __asm__("$3");

    /* DEBT(ORDER): narrow both fields before clamping the bucket. */
    isShape = (u16)isShape;
    kind = (u16)kind;
    __asm__ volatile("" : "+r"(entry), "+r"(priority) : "r"(isShape), "r"(kind));
    bucket = priority;
    chain = &entry->chain;
    __asm__ volatile("" : "+r"(chain));
    MMI_SQ_ZERO(0, chain);
    chain->tag = DMA_TAG_NEXT(0) | DMA_TAG_IRQ;
    __asm__ volatile("" : "+r"(priority) : "r"(bucket));
    if (bucket <= 0) {
        priority = 0;
    }
    bucket = priority;
    link_ordered_packet(chain, bucket, g_OpModelOrderingTable, MODEL_BUCKETS);
    /* DEBT(ORDER): otherwise isShape is stored before loading the queue base. */
    __asm__ volatile("" : "+r"(entry));
    entry->isShape = isShape;
    entry->kind = kind;
    queue = &g_OpDeferredQueue;
    if (queue->last == 0) {
        queue->first = entry;
    } else {
        queue->last->next = entry;
    }
    queue->last = entry;
    queue->count++;
}

extern int g_OpDeferredProcessed;

int op_deferred_reset(void)
{
    g_OpDeferredQueue.count = 0;
    g_OpDeferredQueue.first = 0;
    g_OpDeferredQueue.last = 0;
    g_OpDeferredProcessed = 0;
    HOST_ONLY(return 0;)
}

/* A NEXT tag with its interrupt bit set suspends GIF DMA. Draw the queued
 * request, then resume the interrupted chain at the saved tag address. */
int op_deferred_handler(int channel)
{
    /* DEBT(REG): otherwise the queue and channel swap s1 and s2. */
    register DmaChannel *gif __asm__("$18") = DMA_GIF_CHANNEL;
    OpDeferredQueue *queue = &g_OpDeferredQueue;
    OpDeferredPacket *entry;
    u32 control = gif->chcr.word;

    queue->control = control;
    if ((control & DMA_TAG_ID_MASK) == DMA_TAG_NEXT(0)) {
        u32 madr, tadr;
#if VU0_ASM
        /* The two MMIO reads use absolute addresses, independently of s2. */
        __asm__ volatile("lw %0, 0x1000A010" : "=r"(madr));
        __asm__ volatile("lw %0, 0x1000A030" : "=r"(tadr));
#else
        madr = gif->madr;
        tadr = gif->tadr;
#endif
        queue->madr = madr;
        queue->tadr = tadr;
        if (queue->count > 0) {
            entry = queue->first;
            g_OpDeferredProcessed++;
            switch (entry->isShape) {
            case DRAW_MODEL:
                op1_md_draw(entry->object, (OpMdDrawReq *)(entry + 1));
                break;
            case DRAW_SHAPE:
                op_shape_draw(entry->object, (ShapeDrawParams *)(entry + 1));
                break;
            }
            {
                /* DEBT(REG): the compiler otherwise reuses v0 for the pending count. */
                register int pending __asm__("$5") = queue->count;
                queue->first = entry->next;
                queue->count = pending - 1;
            }
            /* DEBT(ORDER): finish unlinking before reloading the saved channel. */
            __asm__ volatile("" : "+r"(gif) : : "memory");
            {
                /* DEBT(REG): volatile preserves descending loads. Without a0,
                 * the compiler exchanges the TADR and MADR registers. */
                volatile OpDeferredQueue *saved = queue;
                register u32 tadr __asm__("$4") = saved->tadr;
                u32 madr = saved->madr;
                u32 chcr = saved->control;
                gif->tadr = tadr;
                gif->madr = madr;
                gif->chcr.word = chcr | DMA_START_INTERRUPT_CHAIN;
            }
            __asm__ volatile("nop");
        }
    }
    SYNC();
    EI();
    HOST_ONLY(return 0;)
}
#endif
