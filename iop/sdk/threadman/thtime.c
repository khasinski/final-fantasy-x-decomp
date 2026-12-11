/* THREADMAN: system clock, alarms and clock/microsecond conversion */
#include "thcommon.h"

static int timer_handler(struct thread_context *ctx);
typedef union {
    u64 v;
    struct {
        u32 lo, hi;
    } w;
} u64w;

void clock_mul(iop_sys_clock_t *dst, iop_sys_clock_t *src, u32 mul);
void clock_div(iop_sys_clock_t *dst, iop_sys_clock_t *src, u32 div, u32 *rem);
int SetAlarm(iop_sys_clock_t *clock, unsigned int (*cb)(void *), void *arg);

void init_timer(void)
{
    iop_sys_clock_t compare;
    int state;
    int timer_id;
    struct alarm *alarm;
    int *bootmode;
    int i;

    thctx.clock_mult = 4608;
    thctx.clock_div = 125;
    bootmode = QueryBootMode(7);
    if (bootmode && *(u16 *)bootmode == 200) {
        thctx.clock_mult = 25;
        thctx.clock_div = 1;
    }
    USec2SysClock(100, &compare);
    thctx.min_wait = compare.lo;
    thctx.unk4c0 = compare.lo << 1;
    timer_id = AllocHardTimer(1, 32, 1);
    thctx.timer_id = timer_id;
    RegisterIntrHandler(GetHardTimerIntrCode(timer_id), 1, (int (*)(void *))timer_handler, &thctx);
    list_init(&thctx.alarm);
    list_init(&thctx.alarm_pool);
    thctx.alarm_id = 0;
    CpuSuspendIntr(&state);
    alarm = alarm_alloc();
    list_insert(&thctx.alarm, &alarm->queue);
    USec2SysClock(2000, &compare);
    alarm->target = 0x100000000LL - compare.lo;
    thctx.alarm_count = 1;
    for (i = 2; i < 32; i++) {
        alarm = heap_alloc(0, sizeof(struct alarm));
        alarm->id = ++thctx.alarm_id;
        alarm_free(alarm);
    }
    SetTimerMode(timer_id, 0);
    SetTimerCompare(timer_id, compare.lo);
    SetTimerCounter(timer_id, 0);
    SetTimerMode(timer_id, 0x70);
    EnableIntr(GetHardTimerIntrCode(timer_id));
    CpuResumeIntr(state);
}

static int timer_handler(struct thread_context *ctx)
{
    struct alarm *alarm, *next;
    struct list_head *head;
    u32 status, counter, ret;
    u64 time;

    status = GetTimerStatus(ctx->timer_id);
    counter = GetTimerCounter(ctx->timer_id);
    if (status & 0x1000) {
        ctx->time_hi++;
        ctx->time_lo = counter;
    }
    if (status & 0x800) {
        head = &ctx->alarm;
        for (alarm = (struct alarm *)head->next;; alarm = next) {
            counter = GetTimerCounter(ctx->timer_id);
            if (counter < ctx->time_lo && (GetTimerStatus(ctx->timer_id) & 0x1000)) {
                ctx->time_hi++;
                ctx->time_lo = counter;
            }
            time = as_u64(ctx->time_hi, counter);
            if (&alarm->queue == head)
                break;
            next = (struct alarm *)alarm->queue.next;
            if ((s64)time < (s64)alarm->target)
                break;
            list_remove(&alarm->queue);
            if (alarm->id == 1) {
                alarm->target += 0x100000000LL;
                alarm_insert(head, alarm);
            } else {
                ret = alarm->cb(alarm->userptr);
                if (ret == 0) {
                    alarm_free(alarm);
                    ctx->alarm_count--;
                    continue;
                }
                alarm->target += ret < ctx->min_wait ? ctx->min_wait : ret;
                alarm_insert(head, alarm);
            }
        }
        update_timer_compare(ctx->timer_id, time, &thctx.alarm);
    }
    return 1;
}

void update_timer_compare(int timid, u64 time, struct list_head *list)
{
    struct alarm *first, *prev, *i;

    first = (struct alarm *)list->next;
    prev = first;
    for (i = prev; &i->queue != list; i = (struct alarm *)i->queue.next) {
        if ((s64)i->target >= (s64)(first->target + thctx.unk4c0))
            break;
        prev = i;
    }
    if ((s64)(prev->target - time) < (s64)thctx.unk4c0)
        SetTimerCompare(timid, GetTimerCounter(timid) + thctx.unk4c0);
    else
        SetTimerCompare(timid, prev->target);
}

void USec2SysClock(u32 usec, iop_sys_clock_t *clock)
{
    u32 hi, lo;

    __asm__ __volatile__("mfhi %0" : "=r"(hi));
    __asm__ __volatile__("mflo %0" : "=r"(lo));
    clock->hi = 0;
    clock->lo = usec;
    clock_mul(clock, clock, thctx.clock_mult);
    clock_div(clock, clock, thctx.clock_div, 0);
    __asm__ __volatile__("mthi %0" : : "r"(hi));
    __asm__ __volatile__("mtlo %0" : : "r"(lo));
}

void SysClock2USec(iop_sys_clock_t *clock, u32 *sec, u32 *usec)
{
    iop_sys_clock_t tmp;
    u32 hi, lo;

    __asm__ __volatile__("mfhi %0" : "=r"(hi));
    __asm__ __volatile__("mflo %0" : "=r"(lo));
    clock_mul(&tmp, clock, thctx.clock_div);
    clock_div(&tmp, &tmp, thctx.clock_mult, 0);
    clock_div(&tmp, &tmp, 1000000, usec);
    *sec = tmp.lo;
    __asm__ __volatile__("mthi %0" : : "r"(hi));
    __asm__ __volatile__("mtlo %0" : : "r"(lo));
}

int read_sys_time(iop_sys_clock_t *clock)
{
    u32 hi, counter;

    hi = thctx.time_hi;
    counter = GetTimerCounter(thctx.timer_id);
    if (counter < thctx.time_lo)
        hi++;
    else
        thctx.time_lo = counter;
    if (clock) {
        clock->hi = hi;
        clock->lo = counter;
    }
    return 0;
}

int GetSystemTime(iop_sys_clock_t *clock)
{
    return CpuInvokeInKmode(read_sys_time, clock);
}

int SetAlarm(iop_sys_clock_t *clock, unsigned int (*cb)(void *), void *arg)
{
    iop_sys_clock_t now;
    int state;
    struct alarm *alarm, *i;

    if (QueryIntrContext())
        return KE_ILLEGAL_CONTEXT;
    CpuSuspendIntr(&state);
    for (i = (struct alarm *)thctx.alarm.next; &i->queue != &thctx.alarm; i = (struct alarm *)i->queue.next) {
        if (i->cb == cb && i->userptr == arg) {
            CpuResumeIntr(state);
            return KE_FOUND_HANDLER;
        }
    }
    alarm = alarm_alloc();
    if (alarm == 0) {
        CpuResumeIntr(state);
        return KE_NO_MEMORY;
    }
    if (clock->hi == 0 && clock->lo < thctx.min_wait)
        clock->lo = thctx.min_wait;
    GetSystemTime(&now);
    as_u64(now.hi, now.lo);
    alarm->target = add64(clock->hi, clock->lo, now.hi, now.lo);
    alarm->cb = cb;
    alarm->userptr = arg;
    thctx.alarm_count++;
    alarm_insert(&thctx.alarm, alarm);
    GetSystemTime(&now);
    update_timer_compare(thctx.timer_id, as_u64(now.hi, now.lo), &thctx.alarm);
    CpuResumeIntr(state);
    return KE_OK;
}

int iSetAlarm(iop_sys_clock_t *clock, unsigned int (*cb)(void *), void *arg)
{
    iop_sys_clock_t now;
    struct alarm *alarm, *i;

    if (!QueryIntrContext())
        return KE_ILLEGAL_CONTEXT;
    for (i = (struct alarm *)thctx.alarm.next; &i->queue != &thctx.alarm; i = (struct alarm *)i->queue.next) {
        if (i->cb == cb && i->userptr == arg)
            return KE_FOUND_HANDLER;
    }
    alarm = alarm_alloc();
    if (alarm == 0)
        return KE_NO_MEMORY;
    if (clock->hi == 0 && clock->lo < thctx.min_wait)
        clock->lo = thctx.min_wait;
    read_sys_time(&now);
    as_u64(now.hi, now.lo);
    alarm->target = add64(clock->hi, clock->lo, now.hi, now.lo);
    alarm->cb = cb;
    alarm->userptr = arg;
    thctx.alarm_count++;
    alarm_insert(&thctx.alarm, alarm);
    read_sys_time(&now);
    update_timer_compare(thctx.timer_id, as_u64(now.hi, now.lo), &thctx.alarm);
    return KE_OK;
}

void alarm_insert(struct list_head *list, struct alarm *alarm)
{
    struct alarm *i;

    for (i = (struct alarm *)list->next; &i->queue != list; i = (struct alarm *)i->queue.next) {
        if ((s64)alarm->target < (s64)i->target)
            break;
    }
    list_insert(&i->queue, &alarm->queue);
}

int CancelAlarm(unsigned int (*cb)(void *), void *arg)
{
    int state;
    struct alarm *i;

    if (QueryIntrContext())
        return KE_ILLEGAL_CONTEXT;
    CpuSuspendIntr(&state);
    for (i = (struct alarm *)thctx.alarm.next; &i->queue != &thctx.alarm; i = (struct alarm *)i->queue.next) {
        if (i->cb == cb && i->userptr == arg) {
            list_remove(&i->queue);
            alarm_free(i);
            thctx.alarm_count--;
            CpuResumeIntr(state);
            return KE_OK;
        }
    }
    CpuResumeIntr(state);
    return KE_NOTFOUND_HANDLER;
}

int iCancelAlarm(unsigned int (*cb)(void *), void *arg)
{
    struct alarm *i;

    if (!QueryIntrContext())
        return KE_ILLEGAL_CONTEXT;
    for (i = (struct alarm *)thctx.alarm.next; &i->queue != &thctx.alarm; i = (struct alarm *)i->queue.next) {
        if (i->cb == cb && i->userptr == arg) {
            list_remove(&i->queue);
            alarm_free(i);
            thctx.alarm_count--;
            return KE_OK;
        }
    }
    return KE_NOTFOUND_HANDLER;
}

/* *dst = *src * mul (64 x 32 bits) */
void clock_mul(iop_sys_clock_t *dst, iop_sys_clock_t *src, u32 mul)
{
    u32 hi, lo;

    __asm__ __volatile__("multu %2,%3\n\tmfhi %0\n\tmflo %1" : "=r"(hi), "=r"(lo) : "r"(src->lo), "r"(mul));
    __asm__ __volatile__("multu %1,%2\n\tmflo %0" : "=r"(mul) : "r"(src->hi), "r"(mul));
    hi += mul;
    if (dst) {
        dst->hi = hi;
        dst->lo = lo;
    }
}

/* *dst = *src / div, *rem = *src % div (64 / 32 bits, one byte per step) */
void clock_div(iop_sys_clock_t *dst, iop_sys_clock_t *src, u32 div, u32 *rem)
{
    u32 lo, hi, qhi, r, q;
    int i;

    qhi = 0;
    lo = src->lo;
    hi = src->hi;
    __asm__ __volatile__("divu %0,%1" : : "r"(hi), "r"(div));
    __asm__ __volatile__("mfhi %0" : "=r"(r));
    __asm__ __volatile__("mflo %0" : "=r"(hi));
    for (i = 0; i < 4; i++) {
        r = (r << 8) | (lo >> 24);
        lo <<= 8;
        __asm__ __volatile__("divu %0,%1" : : "r"(r), "r"(div));
        qhi = (qhi << 8) | (hi >> 24);
        hi <<= 8;
        __asm__ __volatile__("mfhi %0" : "=r"(r));
        __asm__ __volatile__("mflo %0" : "=r"(q));
        hi += q;
    }
    if (dst) {
        dst->hi = qhi;
        dst->lo = hi;
    }
    if (rem)
        *rem = r;
}

struct alarm *alarm_alloc(void)
{
    struct alarm *alarm;

    if (list_empty(&thctx.alarm_pool)) {
        alarm = heap_alloc(0, sizeof(struct alarm));
        alarm->id = ++thctx.alarm_id;
    } else {
        alarm = (struct alarm *)thctx.alarm_pool.next;
        list_remove(&alarm->queue);
    }
    return alarm;
}

void alarm_free(struct alarm *alarm)
{
    if (alarm->id < 33)
        list_insert(&thctx.alarm_pool, &alarm->queue);
    else
        heap_free(alarm);
}

u64 add64(u32 hi1, u32 lo1, u32 hi2, u32 lo2)
{
    u64w a, b;

    a.w.lo = lo1;
    a.w.hi = hi1;
    b.w.lo = lo2;
    b.w.hi = hi2;
    return a.v + b.v;
}

u64 as_u64(u32 hi, u32 lo)
{
    u64w a;

    a.w.lo = lo;
    a.w.hi = hi;
    return a.v;
}
