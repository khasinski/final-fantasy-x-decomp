/* SIFMAN (IOPRP234.IMG) - Sony SDK "IOP_SIF_manager" 2.1: the EE <-> IOP DMA link (SIF0/SIF1/SIF2) */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    const char *name;
    unsigned short version;
} ModuleInfo;

typedef struct {
    void *src;
    void *dest;
    int size;
    int attr;
} SifDmaTransfer_t;

/* a SIF0 chain tag followed by the EE DMA tag the EE side receives */
typedef struct {
    u32 data;       /* source address, bit 30 = interrupt, bit 31 = last tag */
    u32 words;
    u32 count;
    u32 dest;
} SifTag;

typedef struct {
    void (*func)(void *);
    void *arg;
} SifCallback;

typedef struct {
    SifCallback cb[32];
    int count;
} SifCallbacks;

typedef struct {
    u16 id;                     /* number of chains sent */
    int count;                  /* tags queued in `tags` */
    SifTag *tags;               /* chain being filled */
    SifTag tags1[32];
    SifTag tags2[32];
    SifCallbacks *running;      /* completion callbacks of the chain being sent */
    SifCallbacks *queued;       /* completion callbacks of the chain being filled */
    SifCallbacks callbacks1;
    SifCallbacks callbacks2;
    void (*handler)(void *);    /* extra SIF0 interrupt handler */
    void *handler_arg;
} SifState;

extern int RegisterLibraryEntries(void *);                         /* loadcore 6 */
extern int RegisterIntrHandler(int, int, int (*)(void *), void *); /* intrman 4 */
extern int ReleaseIntrHandler(int);                                /* intrman 5 */
extern int EnableIntr(int);                                        /* intrman 6 */
extern int DisableIntr(int, int *);                                /* intrman 7 */
extern int CpuEnableIntr(void);                                    /* intrman 9 */
extern int CpuSuspendIntr(int *);                                  /* intrman 17 */
extern int CpuResumeIntr(int);                                     /* intrman 18 */

extern char _exp_sifman[];

ModuleInfo Module = { "IOP_SIF_manager", 0x0201 };

/* hardware registers; the unused ones are part of the original table too */
volatile u32 *const SBUS_CTRL = (volatile u32 *)0xBF801450;
volatile u32 *const SBUS_CTRL2 = (volatile u32 *)0xBF801454;
volatile u32 *const SIF_MAINADDR = (volatile u32 *)0xBD000000;
volatile u32 *const SIF_SUBADDR = (volatile u32 *)0xBD000010;
volatile u32 *const SIF_MSFLAG = (volatile u32 *)0xBD000020;
volatile u32 *const SIF_SMFLAG = (volatile u32 *)0xBD000030;
volatile u32 *const SIF_SUBCTRL = (volatile u32 *)0xBD000040;
volatile u32 *const SIF_SUBCTRL2 = (volatile u32 *)0xBD000040;
volatile u32 *const SIF_BD60 = (volatile u32 *)0xBD000060;
volatile u32 *const SIF_BD70 = (volatile u32 *)0xBD000070;
volatile u32 *const D2_MADR = (volatile u32 *)0xBF8010A0;
volatile u32 *const D2_BCR = (volatile u32 *)0xBF8010A4;
volatile u16 *const D2_BCR_SIZE = (volatile u16 *)0xBF8010A4;
volatile u16 *const D2_BCR_COUNT = (volatile u16 *)0xBF8010A6;
volatile u32 *const D2_CHCR = (volatile u32 *)0xBF8010A8;
volatile u32 *const D9_MADR = (volatile u32 *)0xBF801520;
volatile u32 *const D9_BCR = (volatile u32 *)0xBF801524;
volatile u16 *const D9_BCR_SIZE = (volatile u16 *)0xBF801524;
volatile u16 *const D9_BCR_COUNT = (volatile u16 *)0xBF801526;
volatile u32 *const D9_CHCR = (volatile u32 *)0xBF801528;
volatile u32 *const D9_TADR = (volatile u32 *)0xBF80152C;
volatile u32 *const D9_1560 = (volatile u32 *)0xBF801560;
volatile u32 *const D10_MADR = (volatile u32 *)0xBF801530;
volatile u32 *const D10_BCR = (volatile u32 *)0xBF801534;
volatile u16 *const D10_BCR_SIZE = (volatile u16 *)0xBF801534;
volatile u16 *const D10_BCR_COUNT = (volatile u16 *)0xBF801536;
volatile u32 *const D10_CHCR = (volatile u32 *)0xBF801538;
volatile u32 *const D10_1564 = (volatile u32 *)0xBF801564;
volatile u32 *const DMAC_DPCR = (volatile u32 *)0xBF8010F0;
volatile u32 *const DMAC_DICR = (volatile u32 *)0xBF8010F4;
volatile u32 *const DMAC_DPCR2 = (volatile u32 *)0xBF801570;
volatile u32 *const DMAC_DICR2 = (volatile u32 *)0xBF801574;
volatile u32 *const DMAC_1578 = (volatile u32 *)0xBF801578;
volatile u32 *const DMAC_157C = (volatile u32 *)0xBF80157C;
volatile u32 *const REG_2070 = (volatile u32 *)0xBF802070;

int sif_dma2_inited = 0;
int sif_inited = 0;

static SifState sif;
static SifTag one_tag;

static void sif_intr_init(void);
void sceSifSetDChain(void);
u32 sceSifSetSubAddr(u32 addr);

int _start(void)
{
    int prid;

    /* coprocessor 0 PRId: the only instruction gcc cannot emit from C */
    __asm__("mfc0 %0,$15" : "=r"(prid));
    if (prid < 16)
        return 1;
    if (*SBUS_CTRL & 8)
        return 1;
    if (*SIF_BD60 != 0x1D000060 && (*SIF_BD60 & 0xFFFFF000) != 0)
        return 1;
    return RegisterLibraryEntries(_exp_sifman) != 0;
}

/* reads a flag register until two reads agree */
static u32 get_msflag(void)
{
    u32 a, b;

    a = *SIF_MSFLAG;
    for (;;) {
        b = *SIF_MSFLAG;
        if (a == b)
            return a;
        a = b;
    }
}

static u32 get_smflag(void)
{
    u32 a, b;

    a = *SIF_SMFLAG;
    for (;;) {
        b = *SIF_SMFLAG;
        if (a == b)
            return a;
        a = b;
    }
}

void sceSifDma2Init(void)
{
    volatile u32 dummy;

    if (!sif_dma2_inited) {
        *D2_CHCR = 0;
        *DMAC_DPCR |= 0x800;
        dummy = *DMAC_DPCR;
        sif_dma2_inited = 1;
    }
}

void sceSifInit(void)
{
    volatile u32 dummy;
    int state;
    int state2;
    u32 msflag;

    if (!sif_inited) {
        *DMAC_DPCR2 |= 0x8800;
        *D9_CHCR = 0;
        *D10_CHCR = 0;
        sceSifDma2Init();
        if (*SBUS_CTRL & 0x10)
            *SBUS_CTRL |= 0x10;
        *SBUS_CTRL |= 1;
        sif_intr_init();
        CpuSuspendIntr(&state);
        CpuEnableIntr();
        do {
            CpuSuspendIntr(&state2);
            msflag = get_msflag();
            CpuResumeIntr(state2);
        } while (!(msflag & 0x10000));
        CpuResumeIntr(state);
        sceSifSetDChain();
        sceSifSetSubAddr(0);
        *SIF_SMFLAG = 0x10000;
        dummy = *SIF_SMFLAG;
        sif_inited = 1;
    }
}

void sceSifDeinit(void)
{
    int old;

    DisableIntr(42, &old);
    ReleaseIntrHandler(42);
    *D9_CHCR = 0;
    *D10_CHCR = 0;
    if (*SBUS_CTRL & 0x10)
        *SBUS_CTRL |= 0x10;
}

int sceSifCheckInit(void)
{
    return sif_inited;
}

void sceSifSetDChain(void)
{
    if (!(*SIF_SUBCTRL & 0x40))
        *SIF_SUBCTRL = 0x40;
    *D10_CHCR = 0;
    *D10_BCR_SIZE = 32;
    *D10_CHCR = 0x41000300;
}

void sceSifSetDmaIntrHandler(void (*handler)(void *), void *arg)
{
    sif.handler = handler;
    sif.handler_arg = arg;
}

void sceSifResetDmaIntrHandler(void)
{
    sif.handler = 0;
    sif.handler_arg = 0;
}

static int sif_intr(SifState *s)
{
    volatile u32 dummy;
    int i;

    if (s->handler)
        s->handler(s->handler_arg);
    for (i = 0; i < s->running->count; i++)
        s->running->cb[i].func(s->running->cb[i].arg);
    s->running->count = 0;
    if (!(*D9_CHCR & 0x01000000) && s->count > 0) {
        *D9_CHCR = 0;
        *D9_TADR = (u32)s->tags;
        *D9_BCR_SIZE = 32;
        if (!(*SIF_SUBCTRL & 0x20))
            *SIF_SUBCTRL = 0x20;
        s->id++;
        s->count = 0;
        if (s->tags == s->tags1) {
            s->tags = s->tags2;
            s->queued = &s->callbacks2;
            s->running = &s->callbacks1;
        } else {
            s->queued = &s->callbacks1;
            s->tags = s->tags1;
            s->running = &s->callbacks2;
        }
        *D9_CHCR = 0x01000701;
        dummy = *D9_CHCR;
    }
    return 1;
}

static void sif_intr_init(void)
{
    int state;

    sif.count = 0;
    sif.tags = sif.tags1;
    sif.queued = &sif.callbacks1;
    sif.callbacks1.count = 0;
    sif.callbacks2.count = 0;
    sif.running = &sif.callbacks2;
    sif.handler = 0;
    sif.handler_arg = 0;
    CpuSuspendIntr(&state);
    RegisterIntrHandler(42, 1, (int (*)(void *))sif_intr, &sif);
    EnableIntr(42);
    CpuResumeIntr(state);
}

static void sif_add_tag(SifDmaTransfer_t *dmat)
{
    SifTag *tag = &sif.tags[sif.count];
    u32 words;
    u32 addr;

    addr = (u32)dmat->src & 0xFFFFFF;
    words = (u32)(dmat->size + 3) >> 2;
    tag->data = addr;
    if (dmat->attr & 2)
        tag->data |= 0x40000000;
    tag->words = words & 0xFFFFFF;
    if (words & 3)
        tag->count = ((words >> 2) + 1) | 0x10000000;
    else
        tag->count = (words >> 2) | 0x10000000;
    if (dmat->attr & 4)
        tag->count |= 0x80000000;
    tag->dest = (u32)dmat->dest & 0x1FFFFFFF;
    sif.count++;
}

static u32 sif_set_dma(SifDmaTransfer_t *dmat, int count, void (*func)(void *), void *arg)
{
    volatile u32 dummy;
    int start;
    u16 id;
    int i;

    if (32 - sif.count < count)
        return 0;
    start = sif.count;
    id = sif.id;
    if (start != 0)
        sif.tags[sif.count - 1].data &= ~0x80000000;
    for (i = 0; i < count; i++, dmat++)
        sif_add_tag(dmat);
    sif.tags[sif.count - 1].data |= 0x80000000;
    if (func) {
        sif.queued->cb[sif.queued->count].func = func;
        sif.queued->cb[sif.queued->count].arg = arg;
        sif.queued->count++;
    }
    if (!(*D9_CHCR & 0x01000000)) {
        *D9_CHCR = 0;
        *D9_TADR = (u32)sif.tags;
        if (!(*SIF_SUBCTRL & 0x20))
            *SIF_SUBCTRL = 0x20;
        *D9_BCR_SIZE = 32;
        sif.id++;
        sif.count = 0;
        if (sif.tags == sif.tags1) {
            sif.tags = sif.tags2;
            sif.queued = &sif.callbacks2;
            sif.running = &sif.callbacks1;
        } else {
            sif.tags = sif.tags1;
            sif.queued = &sif.callbacks1;
            sif.running = &sif.callbacks2;
        }
        *D9_CHCR = 0x01000701;
        dummy = *D9_CHCR;
    }
    return (id << 16) | ((start & 0xFF) << 8) | (count & 0xFF);
}

u32 sceSifSetDma(SifDmaTransfer_t *dmat, int count)
{
    return sif_set_dma(dmat, count, 0, 0);
}

u32 sceSifSetDmaIntr(SifDmaTransfer_t *dmat, int count, void (*func)(void *), void *arg)
{
    return sif_set_dma(dmat, count, func, arg);
}

int sceSifDmaStat(u32 id)
{
    u32 busy = *D9_CHCR & 0x01000000;
    u32 hi = id >> 16;
    /* DEBT(FAKE): the original reads sif.id from memory for each comparison. A plain second read is merged
       with the first by cse; a volatile field would add a zero extension (andi) to the second read. A
       volatile first read followed by a plain second read gives the original code.
       DEBT(REG): the original keeps the address of sif.id in a1 even though a0 is free by then; no
       natural form was found, so the register is named. */
    register volatile u16 *cur __asm__("$5");

    if (!busy)
        return -1;
    cur = &sif.id;
    if (*cur == hi)
        return 1;
    if (*(u16 *)cur == hi + 1)
        return 0;
    return -1;
}

/* The SifDmaTransfer_t fields arrive as four scalar arguments. */
void sceSifSetOneDma(u32 src, u32 dest, u32 size, int attr)
{
    volatile u32 dummy;
    SifTag *tag = &one_tag;
    u32 odd;
    u32 words;

    src = (src & 0xFFFFFF) | 0x80000000;
    odd = (size & 3) != 0;
    words = (size >> 2) + odd;
    tag->data = src;
    tag->words = words & 0xFFFFFF;
    if (attr & 2)
        tag->data |= 0x40000000;
    if (words & 3)
        tag->count = ((words >> 2) + 1) | 0x10000000;
    else
        tag->count = (words >> 2) | 0x10000000;
    if (attr & 4)
        tag->count |= 0x80000000;
    tag->dest = dest & 0x0FFFFFFF;
    if (!(*SIF_SUBCTRL & 0x20))
        *SIF_SUBCTRL = 0x20;
    *D9_CHCR = 0;
    *D9_TADR = (u32)tag;
    *D9_BCR_SIZE = 32;
    *D9_CHCR = 0x01000701;
    dummy = *D9_CHCR;
}

void sceSifSendSync(void)
{
    while (*D9_CHCR & 0x01000000)
        ;
}

u32 sceSifIsSending(void)
{
    return *D9_CHCR & 0x01000000;
}

void sceSifDma0Transfer(void *addr, u32 size, int mode)
{
    volatile u32 dummy;
    u32 odd = (size & 3) != 0;
    u32 words = (size >> 2) + odd;


    if (!(*SIF_SUBCTRL & 0x20))
        *SIF_SUBCTRL = 0x20;
    *D9_CHCR = 0;
    *D9_MADR = (u32)addr & 0xFFFFFF;
    *D9_BCR_SIZE = 32;
    if (words & 0x1F)
        *D9_BCR_COUNT = (words >> 5) + 1;
    else
        *D9_BCR_COUNT = words >> 5;
    *D9_CHCR = 0x01000201;
    dummy = *D9_CHCR;
}

void sceSifDma0Sync(void)
{
    while (*D9_CHCR & 0x01000000)
        ;
}

u32 sceSifDma0Sending(void)
{
    return *D9_CHCR & 0x01000000;
}

void sceSifDma1Transfer(void *addr, u32 size, int mode)
{
    volatile u32 dummy;
    u32 odd = (size & 3) != 0;
    u32 words = (size >> 2) + odd;


    if (!(*SIF_SUBCTRL & 0x40))
        *SIF_SUBCTRL = 0x40;
    *D10_CHCR = 0;
    *D10_MADR = (u32)addr & 0xFFFFFF;
    *D10_BCR_SIZE = 32;
    if (words & 0x1F)
        *D10_BCR_COUNT = (words >> 5) + 1;
    else
        *D10_BCR_COUNT = words >> 5;
    if (mode & 0x10)
        *D10_CHCR = 0x41000200;
    else
        *D10_CHCR = 0x01000200;
    dummy = *D10_CHCR;
}

void sceSifDma1Sync(void)
{
    while (*D10_CHCR & 0x01000000)
        ;
}

u32 sceSifDma1Sending(void)
{
    return *D10_CHCR & 0x01000000;
}

void sceSifDma2Transfer(void *addr, u32 size, int mode)
{
    volatile u32 dummy;
    u32 odd = (size & 3) != 0;
    u32 words = (size >> 2) + odd;


    if (!(*SIF_SUBCTRL & 0x80))
        *SIF_SUBCTRL = 0x80;
    *D2_CHCR = 0;
    *D2_MADR = (u32)addr & 0xFFFFFF;
    *D2_BCR_SIZE = (words <= 32) ? words : 32;
    if (words & 0x1F)
        *D2_BCR_COUNT = (words >> 5) + 1;
    else
        *D2_BCR_COUNT = words >> 5;
    if (mode & 1)
        *D2_CHCR = 0x01000201;
    else if (mode & 0x10)
        *D2_CHCR = 0x41000200;
    else
        *D2_CHCR = 0x01000200;
    dummy = *D2_CHCR;
}

void sceSifDma2Sync(void)
{
    while (*D2_CHCR & 0x01000000)
        ;
}

u32 sceSifDma2Sending(void)
{
    return *D2_CHCR & 0x01000000;
}

u32 sceSifGetMSFlag(void)
{
    return get_msflag();
}

u32 sceSifSetMSFlag(u32 val)
{
    *SIF_MSFLAG = val;
    return get_msflag();
}

u32 sceSifGetSMFlag(void)
{
    return get_smflag();
}

u32 sceSifSetSMFlag(u32 val)
{
    *SIF_SMFLAG = val;
    return get_smflag();
}

u32 sceSifGetMainAddr(void)
{
    return *SIF_MAINADDR;
}

u32 sceSifGetSubAddr(void)
{
    return *SIF_SUBADDR;
}

u32 sceSifSetSubAddr(u32 addr)
{
    *SIF_SUBADDR = addr;
    return *SIF_SUBADDR;
}

void sceSifIntrMain(void)
{
    volatile u32 dummy;

    *SBUS_CTRL |= 2;
    *SBUS_CTRL &= ~2;
    dummy = *SBUS_CTRL;
}
