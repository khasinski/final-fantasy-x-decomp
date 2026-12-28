/* tu_121 0x171530-0x171ce8: low; sa_task (config/tu_map.tsv) */
/* Cooperative tasks in up to eight groups; each group has its own memory, scheduler and task slots. The file creates
 * a group, adds tasks to it, runs it once and frees it; the switching itself is in sa_170BC4.c. The CD reader in
 * libmscd.c and the movie player run their tasks this way. It also holds the function that redirects printf and the
 * one that packs movie pixels from 32 to 24 bits. */
#include "common.h"
#include "ffx/atel_movie.h"
#include "ffx/tex_anim.h"
#include "ffx/yi_map.h"
#include "ffx/chr_menu_ext.h"
#include "ffx/assert_funcs.h"
#include "ffx/movie_work.h"

#if defined(_R5900) || defined(__R5900__)
INCLUDE_HASM("game/sa/sa_task", SaCallOnStack);

INCLUDE_HASM("game/sa/sa_task", printf_hook_set);


void printf_unhooked(char *message);
INCLUDE_HASM("game/sa/sa_task", printf_unhooked);


/* Compact four 32-bit movie pixels to twelve RGB bytes in place. */
INCLUDE_HASM("game/sa/sa_task", SaPackRgba32ToRgb24);
#else
#include "ffx/host_hooks.h"

/* Calls fn(arg) with the stack pointer at the end of the given memory. A port gives its tasks stacks that are large enough
 * and needs no other stack here. */
void SaCallOnStack(void *stack, int size, void (*fn)(), void *arg)
{
    fn(arg);
}

void (*g_SaPrintfHook)(void);

/* The original writes a jump to fn over the first two instructions of printf, and moves these to printf_unhooked */
void printf_hook_set(void (*fn)(void))
{
    g_SaPrintfHook = fn;
}

/* The printf from before the hook */
void printf_unhooked(char *message)
{
    saHostPrint(message);
}

/* Compact four 32-bit movie pixels to twelve RGB bytes in place. */
void SaPackRgba32ToRgb24(const u64 *src, u32 count)
{
    const u8 *in = (const u8 *)src;
    u8 *out = (u8 *)src;

    for (count &= ~3; count != 0; count--) {
        out[0] = in[0];
        out[1] = in[1];
        out[2] = in[2];
        in += 4;
        out += 3;
    }
}
#endif

void sa_task_start(s32 on)
{
    int i;

    for (i = 7; i >= 0; i--) {
        g_SaTaskGroups[i].group = 0;
    }
}

SaTask *task_create_in_group(int n, SaTaskEntry entry, int arg, int priority)
{
    SaTask *ret;
    sptr savedScheduler = g_SaTaskScheduler;
    SaTaskGroup *ctx = g_SaTaskGroups[n].group;
    s32 savedCapacity = g_SaTaskCapacity;

    g_SaTaskTasks = ctx->tasks.address;
    g_SaTaskScheduler = ctx->scheduler.address;
    g_SaTaskQueues = ctx->queues.address;
    g_SaTaskCapacity = ctx->capacity;
    ret = task_create_asm(entry, arg, priority);
    g_SaTaskScheduler = savedScheduler;
    g_SaTaskCapacity = savedCapacity;
    return ret;
}

SaTask *sa_task_create_g0(SaTaskEntry entry, int arg, int priority)
{
    return task_create_in_group(0, entry, arg, priority);
}

SaTask *sa_task_create_g1(SaTaskEntry entry, int arg, int priority)
{
    return task_create_in_group(1, entry, arg, priority);
}

SaTask *sa_task_create_g2(SaTaskEntry entry, int arg, int priority)
{
    return task_create_in_group(2, entry, arg, priority);
}

SaTask *sa_task_create_g3(SaTaskEntry entry, int arg, int priority)
{
    return task_create_in_group(3, entry, arg, priority);
}

SaTask *sa_task_create_g4(SaTaskEntry entry, int arg, int priority)
{
    return task_create_in_group(4, entry, arg, priority);
}

SaTask *sa_task_create_g5(SaTaskEntry entry, int arg, int priority)
{
    return task_create_in_group(5, entry, arg, priority);
}

SaTask *sa_task_create_g6(SaTaskEntry entry, int arg, int priority)
{
    return task_create_in_group(6, entry, arg, priority);
}

SaTask *task_create_group7(SaTaskEntry entry, int arg, int priority)
{
    return task_create_in_group(7, entry, arg, priority);
}

void sa_task_run_in_group(int n)
{
    sptr savedScheduler = g_SaTaskScheduler;
    SaTaskGroup *ctx = g_SaTaskGroups[n].group;
    s32 savedCapacity = g_SaTaskCapacity;

    g_SaTaskGroupAddr = g_SaTaskGroups[n].address;
    g_SaTaskTasks = ctx->tasks.address;
    g_SaTaskScheduler = ctx->scheduler.address;
    g_SaTaskQueues = ctx->queues.address;
    g_SaTaskCapacity = ctx->capacity;
    ctx->count++;
    task_run_asm();
    g_SaTaskScheduler = savedScheduler;
    g_SaTaskCapacity = savedCapacity;
}

void sa_task_run_g0(void)
{
    sa_task_run_in_group(0);
}

void sa_task_run_g1(void)
{
    sa_task_run_in_group(1);
}

void sa_task_run_g2(void)
{
    sa_task_run_in_group(2);
}

void sa_task_run_g3(void)
{
    sa_task_run_in_group(3);
}

void sa_task_run_g4(void)
{
    sa_task_run_in_group(4);
}

void sa_task_run_g5(void)
{
    sa_task_run_in_group(5);
}

void sa_task_run_g6(void)
{
    sa_task_run_in_group(6);
}

void sa_task_run_g7(void)
{
    sa_task_run_in_group(7);
}

void sa_task_delete_in_group(int n)
{
    SaGroupRef *slot = &g_SaTaskGroups[n];
    SaTaskGroup *task = slot->group;

    if (task->owned != 0) {
        user_free(task, 0xA);
    }
    slot->group = 0;
}

void sa_task_delete_g0(void)
{
    sa_task_delete_in_group(0);
}

void sa_task_delete_g1(void)
{
    sa_task_delete_in_group(1);
}

void sa_task_delete_g2(void)
{
    sa_task_delete_in_group(2);
}

void sa_task_delete_g3(void)
{
    sa_task_delete_in_group(3);
}

void sa_task_delete_g4(void)
{
    sa_task_delete_in_group(4);
}

void sa_task_delete_g5(void)
{
    sa_task_delete_in_group(5);
}

void sa_task_delete_g6(void)
{
    sa_task_delete_in_group(6);
}

void sa_task_delete_g7(void)
{
    sa_task_delete_in_group(7);
}

SaTask *task_create_global(SaTaskGroup *ctx, SaTaskEntry entry, int arg, int priority)
{
    SaTask *ret;
    sptr savedScheduler = g_SaTaskScheduler;
    s32 savedCapacity = g_SaTaskCapacity;

    g_SaTaskTasks = ctx->tasks.address;
    g_SaTaskScheduler = ctx->scheduler.address;
    g_SaTaskQueues = ctx->queues.address;
    g_SaTaskCapacity = ctx->capacity;
    ret = task_create_asm(entry, arg, priority);
    g_SaTaskScheduler = savedScheduler;
    g_SaTaskCapacity = savedCapacity;
    return ret;
}

SaTask *task_create_asm_thunk(SaTaskEntry entry, int arg, int priority)
{
    return task_create_asm(entry, arg, priority);
}

int sa_task_buff_size_get(int n)
{
    /* One 0x20-byte queue link per task, plus the fixed scheduler area and alignment slack. */
    return (n * sizeof(SaTask) + (n << 5) + 0x607) & 0xFFFFFFC0;
}

extern char g_SaTaskGroupMaxAssertStr[]; /* "i!=TASK_GRUPE_MAX" */
extern SaStartSlot g_SaGroupStartSlots[8]; /* group call functions */
extern SaHookSlot g_SaGroupEnterHooks[8]; /* group enter functions */
extern SaHookSlot g_SaGroupLeaveHooks[8]; /* group leave functions */
void task_init_asm(void);

SaTaskGroup *sa_task_init2(int n, SaTaskGroup *grp, int owned)
{
    int taskBytes = n * sizeof(SaTask);
    sptr savedScheduler = g_SaTaskScheduler;
    s32 savedCapacity = g_SaTaskCapacity;
    sptr taskBase;
    u32 align;
    int i;

    taskBase = (sptr)grp + sizeof(*grp);
    align = taskBase & 0xF;
    if (align != 0) {
        align -= 0x10;
        taskBase -= align;
    }
    grp->tasks.ptr = (SaTask *)taskBase;
    for (i = 0; i < 8; i++) {
        if (g_SaTaskGroups[i].group == 0) {
            break;
        }
    }
    if (i == 8) {
        movie_err(g_SaTaskGroupMaxAssertStr, g_SaTaskSrcFileName, 0xFE);
    }
    g_SaTaskGroups[i].group = grp;
    grp->group = i;
    g_SaTaskTasks = grp->tasks.address = taskBase;
    grp->scheduler.ptr = (SaScheduler *)(taskBase + taskBytes);
    g_SaTaskScheduler = grp->scheduler.address;
    grp->queues.ptr = (SaTaskLink *)(grp->scheduler.ptr + 1);
    g_SaTaskQueues = grp->queues.address;
    grp->capacity = n;
    g_SaTaskCapacity = n;
    grp->call.start = g_SaGroupStartSlots[i].start;
    grp->enter.fn = g_SaGroupEnterHooks[i].fn;
    grp->leave.fn = g_SaGroupLeaveHooks[i].fn;
    grp->owned = owned;
    grp->count = 0;
    task_init_asm();
    g_SaTaskScheduler = savedScheduler;
    g_SaTaskCapacity = savedCapacity;
    return grp;
}

SaTaskGroup *sa_task_init(int n)
{
    return sa_task_init2(n, user_malloc(sa_task_buff_size_get(n), 10, g_SaTaskSrcFileName, 0x11A), 1);
}

#ifndef FFX_PARTIAL_EE
/* sa_task_init2 copies the three slots at the allocated group index. */
SaStartSlot g_SaGroupStartSlots[8] __attribute__((section(".data.sa_start"))) = {
    { .start = sa_task_create_g0 },
    { .start = sa_task_create_g1 },
    { .start = sa_task_create_g2 },
    { .start = sa_task_create_g3 },
    { .start = sa_task_create_g4 },
    { .start = sa_task_create_g5 },
    { .start = sa_task_create_g6 },
    { .start = task_create_group7 },
};

SaHookSlot g_SaGroupEnterHooks[8] __attribute__((section(".data.sa_enter"))) = {
    { .fn = sa_task_run_g0 },
    { .fn = sa_task_run_g1 },
    { .fn = sa_task_run_g2 },
    { .fn = sa_task_run_g3 },
    { .fn = sa_task_run_g4 },
    { .fn = sa_task_run_g5 },
    { .fn = sa_task_run_g6 },
    { .fn = sa_task_run_g7 },
};

SaHookSlot g_SaGroupLeaveHooks[8] __attribute__((section(".data.sa_leave"))) = {
    { .fn = sa_task_delete_g0 },
    { .fn = sa_task_delete_g1 },
    { .fn = sa_task_delete_g2 },
    { .fn = sa_task_delete_g3 },
    { .fn = sa_task_delete_g4 },
    { .fn = sa_task_delete_g5 },
    { .fn = sa_task_delete_g6 },
    { .fn = sa_task_delete_g7 },
};
#endif
