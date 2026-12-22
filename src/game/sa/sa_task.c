/* tu_121 0x171530-0x171ce8: low; sa_task (config/tu_map.tsv) */
#include "common.h"
#include "ffx/atel_movie.h"
#include "ffx/tex_anim.h"
#include "ffx/yi_map.h"
#include "ffx/chr_menu_ext.h"
#include "ffx/assert_funcs.h"
#include "ffx/movie_work.h"

INCLUDE_HASM("game/sa/sa_task", func_00171530);

INCLUDE_HASM("game/sa/sa_task", func_00171568);


void func_001715C0(char *message);
INCLUDE_HASM("game/sa/sa_task", func_001715C0);


/* Compact four 32-bit movie pixels to twelve RGB bytes in place. */
void func_001715D8(const u64 *src, u32 count);
INCLUDE_HASM("game/sa/sa_task", func_001715D8);

void sa_task_start(s32 on)
{
    int i;

    for (i = 7; i >= 0; i--) {
        D_00597E38[i].group = 0;
    }
}

SaTask *task_create_in_group(int n, SaTaskEntry entry, int arg, int priority)
{
    SaTask *ret;
    s32 savedScheduler = D_0057CB98;
    SaTaskGroup *ctx = D_00597E38[n].group;
    s32 savedCapacity = D_0057CBA0;

    D_0057CBA4 = ctx->tasks.address;
    D_0057CB98 = ctx->scheduler.address;
    D_0057CBA8 = ctx->queues.address;
    D_0057CBA0 = ctx->capacity;
    ret = task_create_asm(entry, arg, priority);
    D_0057CB98 = savedScheduler;
    D_0057CBA0 = savedCapacity;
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
    s32 savedScheduler = D_0057CB98;
    SaTaskGroup *ctx = D_00597E38[n].group;
    s32 savedCapacity = D_0057CBA0;

    D_0057CB9C = D_00597E38[n].address;
    D_0057CBA4 = ctx->tasks.address;
    D_0057CB98 = ctx->scheduler.address;
    D_0057CBA8 = ctx->queues.address;
    D_0057CBA0 = ctx->capacity;
    ctx->count++;
    func_001710D4();
    D_0057CB98 = savedScheduler;
    D_0057CBA0 = savedCapacity;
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

/* DEBT(CAST): the allocator's interface accepts an integer address. */
void sa_task_delete_in_group(int n)
{
    SaGroupRef *slot = &D_00597E38[n];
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
    s32 savedScheduler = D_0057CB98;
    s32 savedCapacity = D_0057CBA0;

    D_0057CBA4 = ctx->tasks.address;
    D_0057CB98 = ctx->scheduler.address;
    D_0057CBA8 = ctx->queues.address;
    D_0057CBA0 = ctx->capacity;
    ret = task_create_asm(entry, arg, priority);
    D_0057CB98 = savedScheduler;
    D_0057CBA0 = savedCapacity;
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

extern char D_0056C178[]; /* "i!=TASK_GRUPE_MAX" */
extern SaStartSlot D_0030E8C8[8]; /* group call functions */
extern SaHookSlot D_0030E8E8[8]; /* group enter functions */
extern SaHookSlot D_0030E908[8]; /* group leave functions */
void task_init_asm(void);

SaTaskGroup *sa_task_init2(int n, SaTaskGroup *grp, int owned)
{
    int taskBytes = n * sizeof(SaTask);
    s32 savedScheduler = D_0057CB98;
    s32 savedCapacity = D_0057CBA0;
    s32 taskBase;
    u32 align;
    int i;

    taskBase = (s32)grp + sizeof(*grp);
    align = taskBase & 0xF;
    if (align != 0) {
        align -= 0x10;
        taskBase -= align;
    }
    grp->tasks.ptr = (SaTask *)taskBase;
    for (i = 0; i < 8; i++) {
        if (D_00597E38[i].group == 0) {
            break;
        }
    }
    if (i == 8) {
        movie_err(D_0056C178, D_0056C190, 0xFE);
    }
    D_00597E38[i].group = grp;
    grp->group = i;
    grp->tasks.ptr = (SaTask *)taskBase; /* DEBT(ORDER): repeat the base store after publishing the group. */
    D_0057CBA4 = taskBase;
    grp->scheduler.ptr = (SaScheduler *)(taskBase + taskBytes);
    D_0057CB98 = grp->scheduler.address;
    grp->queues.ptr = (SaTaskLink *)(grp->scheduler.ptr + 1);
    D_0057CBA8 = grp->queues.address;
    grp->capacity = n;
    D_0057CBA0 = n;
    grp->call.start = D_0030E8C8[i].start;
    grp->enter.fn = D_0030E8E8[i].fn;
    grp->leave.fn = D_0030E908[i].fn;
    grp->owned = owned;
    grp->count = 0;
    task_init_asm();
    D_0057CB98 = savedScheduler;
    D_0057CBA0 = savedCapacity;
    return grp;
}

SaTaskGroup *sa_task_init(int n)
{
    return sa_task_init2(n, user_malloc(sa_task_buff_size_get(n), 10, D_0056C190, 0x11A), 1);
}
