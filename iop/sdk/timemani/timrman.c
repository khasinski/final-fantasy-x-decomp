/* TIMEMANI (IOPRP234.IMG) - Sony SDK "Timer_Manager" 2.1: the six IOP hardware timers (timrman) */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    const char *name;
    unsigned short version;
} ModuleInfo;

/* hardware counter registers; counters 0-2 are 16 bits wide, 3-5 are 32 bits wide */
#define T_COUNT16(a) (*(volatile u16 *)(a))
#define T_COUNT32(a) (*(volatile u32 *)(a))
#define T_MODE(a) (*(volatile u16 *)((a) + 4))
#define T_COMP16(a) (*(volatile u16 *)((a) + 8))
#define T_COMP32(a) (*(volatile u32 *)((a) + 8))

typedef struct {
    u32 hw;                         /* register block address */
    char sources;                   /* clock sources the counter supports */
    char bits;                      /* counter width */
    short max_prescale;
    char irq;
    char used;                      /* reference count */
    char has_handler;
    int mode;                       /* mode register while running, 0 when stopped */
    int setup;                      /* mode prepared by SetupHardTimer */
    u16 cmp_irq;                    /* mode bits enabling the compare interrupt */
    u16 ovf_irq;                    /* mode bits enabling the overflow interrupt */
    u32 compare;
    u32 (*cmp_handler)(void *);
    void *cmp_arg;
    u32 (*ovf_handler)(void *);
    void *ovf_arg;
} Timer;

extern int RegisterLibraryEntries(void *);                         /* loadcore 6 */
extern int RegisterIntrHandler(int, int, int (*)(void *), void *); /* intrman 4 */
extern int ReleaseIntrHandler(int);                                /* intrman 5 */
extern int EnableIntr(int);                                        /* intrman 6 */
extern int DisableIntr(int, int *);                                /* intrman 7 */
extern int CpuSuspendIntr(int *);                                  /* intrman 17 */
extern int CpuResumeIntr(int);                                     /* intrman 18 */
extern int QueryIntrContext(void);                                 /* intrman 23 */

extern char _exp_timrman[];

void SetTimerMode(u32 id, int mode);

ModuleInfo Module = { "Timer_Manager", 0x0201 };

Timer timers[6] = {
    { 0xBF801100, 0x0B, 16, 1, 4 },
    { 0xBF801110, 0x0D, 16, 1, 5 },
    { 0xBF801120, 0x01, 16, 8, 6 },
    { 0xBF801480, 0x05, 32, 1, 14 },
    { 0xBF801490, 0x01, 32, 256, 15 },
    { 0xBF8014A0, 0x01, 32, 256, 16 },
};

/* allocation order */
int timer_order[6] = { 2, 5, 4, 3, 0, 1 };

#define TIMER_ID(t) (((t)->hw >> 4) | (((t) - timers + 1) << 28))
#define TIMER_INDEX(id) ((int)((id) >> 28) - 1)

int _start(void)
{
    int prid;
    int i;

    /* coprocessor 0 PRId: the only instruction gcc cannot emit from C */
    __asm__("mfc0 %0,$15" : "=r"(prid));
    if (prid < 16)
        return 1;
    if (*(volatile u32 *)0xBF801450 & 8)
        return 1;
    for (i = 5; i >= 0; i--)
        timers[i].used = 0;
    return RegisterLibraryEntries(_exp_timrman) != 0;
}

Timer *GetTimersTable(void)
{
    return timers;
}

int AllocHardTimer(int source, int size, int prescale)
{
    int state;
    int i;
    Timer *t;

    if (QueryIntrContext())
        return -100;
    CpuSuspendIntr(&state);
    for (i = 0; i < 6; i++) {
        t = &timers[timer_order[i]];
        if (t->used == 0 && (source & t->sources) && t->bits == size && t->max_prescale >= prescale) {
            u32 id = TIMER_ID(t);

            SetTimerMode(id, 0);
            DisableIntr(t->irq, 0);
            t->used++;
            t->setup = 0;
            t->cmp_irq = 0;
            t->ovf_irq = 0;
            t->cmp_handler = 0;
            t->ovf_handler = 0;
            CpuResumeIntr(state);
            return TIMER_ID(t);
        }
    }
    CpuResumeIntr(state);
    return -150;
}

int ReferHardTimer(int source, int size, int mode, int modemask)
{
    int state;
    int i;
    Timer *t;

    if (QueryIntrContext())
        return -100;
    CpuSuspendIntr(&state);
    for (i = 0, t = timers; i < 6; i++, t++) {
        if (t->used != 0 && t->mode != 0 && (source & t->sources) && t->bits == size
            && (t->mode & modemask) == mode) {
            t->used++;
            CpuResumeIntr(state);
            return TIMER_ID(t);
        }
    }
    CpuResumeIntr(state);
    return -150;
}

int GetHardTimerIntrCode(u32 id)
{
    int n = TIMER_INDEX(id);

    if (n < 0 || n >= 6)
        return -151;
    return timers[n].irq;
}

int FreeHardTimer(u32 id)
{
    int state;
    int n;
    Timer *t;

    if (QueryIntrContext())
        return -100;
    n = TIMER_INDEX(id);
    if (n < 0 || n >= 6)
        return -151;
    t = &timers[n];
    CpuSuspendIntr(&state);
    if (t->used == 0) {
        CpuResumeIntr(state);
        return -151;
    }
    if (--t->used == 0) {
        SetTimerMode(id, 0);
        DisableIntr(t->irq, 0);
        t->setup = 0;
        t->cmp_irq = 0;
        t->ovf_irq = 0;
        t->cmp_handler = 0;
        t->ovf_handler = 0;
        if (t->has_handler)
            ReleaseIntrHandler(t->irq);
        t->has_handler = 0;
    }
    CpuResumeIntr(state);
    return 0;
}

void SetTimerMode(u32 id, int mode)
{
    int n = TIMER_INDEX(id);

    if (n >= 0 && n < 6) {
        timers[n].mode = mode;
        T_MODE(id << 4) = mode;
    }
}

int GetTimerMode(u32 id)
{
    int n = TIMER_INDEX(id);

    if (n < 0 || n >= 6)
        return -151;
    return timers[n].mode;
}

u32 GetTimerStatus(u32 id)
{
    return T_MODE(id << 4);
}

void SetTimerCounter(u32 id, u32 count)
{
    u32 hw = id << 4;

    if (hw & 0x400)
        T_COUNT32(hw) = count;
    else
        T_COUNT16(hw) = count;
}

u32 GetTimerCounter(u32 id)
{
    u32 hw = id << 4;

    if (hw & 0x400)
        return T_COUNT32(hw);
    return T_COUNT16(hw);
}

void SetTimerCompare(u32 id, u32 compare)
{
    u32 hw = id << 4;

    if (hw & 0x400)
        T_COMP32(hw) = compare;
    else
        T_COMP16(hw) = compare;
}

u32 GetTimerCompare(u32 id)
{
    u32 hw = id << 4;

    if (hw & 0x400)
        return T_COMP32(hw);
    return T_COMP16(hw);
}

void SetHoldMode(int n, int mode)
{
    volatile u32 *reg = (volatile u32 *)0xBF8014C0;

    *reg = (*reg & ~(15 << (n * 4))) | ((mode & 15) << (n * 4));
}

u32 GetHoldMode(int n)
{
    return (*(volatile u32 *)0xBF8014C0 >> (n * 4)) & 15;
}

u32 GetHoldReg(int n)
{
    return ((volatile u32 *)0xBF8014B0)[n];
}

int SetTimerHandler(u32 id, u32 compare, u32 (*handler)(void *), void *arg)
{
    int state;
    int n = TIMER_INDEX(id);
    Timer *t;
    int ret;

    if (n < 0 || n >= 6)
        return -151;
    t = &timers[n];
    CpuSuspendIntr(&state);
    if (t->mode != 0) {
        ret = -154;
    } else {
        t->compare = compare;
        t->cmp_handler = handler;
        t->cmp_arg = arg;
        if (handler != 0)
            t->cmp_irq = 0x58;
        else
            t->cmp_irq = 0;
        ret = 0;
    }
    CpuResumeIntr(state);
    return ret;
}

int SetOverflowHandler(u32 id, u32 (*handler)(void *), void *arg)
{
    int state;
    int n = TIMER_INDEX(id);
    Timer *t;
    int ret;

    if (n < 0 || n >= 6)
        return -151;
    t = &timers[n];
    CpuSuspendIntr(&state);
    if (t->mode != 0) {
        ret = -154;
    } else {
        t->ovf_handler = handler;
        t->ovf_arg = arg;
        if (handler != 0)
            t->ovf_irq = 0x60;
        else
            t->ovf_irq = 0;
        ret = 0;
    }
    CpuResumeIntr(state);
    return ret;
}

static int timer_intr(Timer *t)
{
    u32 status = (u16)T_MODE(t->hw);
    int stop = 0;
    u32 compare;

    if ((status & 0x1000) && t->ovf_irq != 0) {
        if (t->ovf_handler(t->ovf_arg) == 0)
            stop = 0x20;
    }
    if ((status & 0x800) && t->cmp_irq != 0) {
        compare = t->cmp_handler(t->cmp_arg);
        if (compare == 0)
            stop |= 0x10;
        else if (t->bits == 16)
            T_COMP16(t->hw) = compare;
        else
            T_COMP32(t->hw) = compare;
    }
    if (stop != 0 || t->mode == 0) {
        t->mode = 0;
        T_MODE(t->hw) = 0;
        return 0;
    }
    return 1;
}

int SetupHardTimer(u32 id, int source, int mode, int prescale)
{
    int state;
    int n;
    Timer *t;
    int ret;
    u32 m;

    if (QueryIntrContext())
        return -100;
    n = TIMER_INDEX(id);
    if (n < 0 || n >= 6)
        return -151;
    t = &timers[n];
    CpuSuspendIntr(&state);
    ret = -154;
    if (t->mode != 0)
        goto out;
    t->setup = 0;
    if (!t->has_handler) {
        DisableIntr(t->irq, 0);
        ret = RegisterIntrHandler(t->irq, 1, (int (*)(void *))timer_intr, t);
        if (ret < 0)
            goto out;
        t->has_handler = 1;
    }
    m = 0x80000000;
    switch (mode) {
    case 0:
    case 1:
    case 3:
    case 5:
    case 7:
        m |= mode;
        break;
    default:
        ret = -405;
        goto out;
    }
    ret = -152;
    switch (source) {
    case 1:
        if (!(t->sources & source))
            goto out;
        ret = -153;
        if (t->max_prescale < prescale)
            goto out;
        switch (prescale) {
        case 1:
            break;
        case 8:
            if (n < 3)
                m |= 0x200;
            else
                m |= 0x2000;
            break;
        case 16:
            m |= 0x4000;
            break;
        case 256:
            m |= 0x6000;
            break;
        default:
            goto out;
        }
        break;
    case 2:
    case 4:
        if (!(t->sources & source))
            goto out;
        m |= 0x100;
        break;
    default:
        goto out;
    }
    ret = 0;
    t->setup = m;
out:
    CpuResumeIntr(state);
    return ret;
}

int StartHardTimer(u32 id)
{
    int state;
    int n = TIMER_INDEX(id);
    Timer *t;
    int ret;
    u32 m;

    if (n < 0 || n >= 6)
        return -151;
    t = &timers[n];
    CpuSuspendIntr(&state);
    if (t->mode != 0) {
        ret = -154;
        goto err;
    }
    if (t->setup == 0) {
        ret = -155;
        goto err;
    }
    T_MODE(t->hw) = 0;
    T_MODE(t->hw);
    if (t->cmp_irq != 0) {
        if (n < 3)
            T_COMP16(t->hw) = t->compare;
        else
            T_COMP32(t->hw) = t->compare;
    }
    m = t->setup | t->cmp_irq | t->ovf_irq;
    t->mode = m;
    CpuResumeIntr(state);
    T_MODE(t->hw) = m;
    if (m & 0x30)
        EnableIntr(t->irq);
    return 0;
err:
    CpuResumeIntr(state);
    return ret;
}

int StopHardTimer(u32 id)
{
    int state;
    int n = TIMER_INDEX(id);
    Timer *t;
    int ret;

    if (n < 0 || n >= 6)
        return -151;
    t = &timers[n];
    CpuSuspendIntr(&state);
    if (t->mode == 0) {
        ret = -156;
    } else {
        if (t->mode & 0x30)
            DisableIntr(t->irq, 0);
        ret = 0;
        t->mode = 0;
        T_MODE(t->hw) = 0;
    }
    CpuResumeIntr(state);
    return ret;
}
