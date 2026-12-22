#ifndef FFX_HOST_HOOKS_H
#define FFX_HOST_HOOKS_H

/* Functions that a port must supply, because the original does this work in assembly that no portable C can replace.
 * The PS2 build never sees this file. See "Host hooks" in docs/PORTABILITY.md. */
#include "ffx/types.h"

/* ---- tasks (sa_170BC4.c, sa_task.c) ----
 * The game runs its loader and movie code in cooperative tasks. Each one has its own stack: the last 0x1000 bytes of
 * SaTask on the EE, which are too few for most hosts. Only one task runs at a time, on the thread that called
 * task_run_asm. Fibers, ucontext or threads that hand over to each other will do.
 *
 * saHostTaskStart   creates a suspended coroutine with the body saTaskBody(task). If the slot still has a coroutine (the
 *                   game frees slots of suspended tasks with task_slot_free), it is thrown away.
 * saHostTaskResume  runs the task until it calls saHostTaskYield or saTaskBody returns.
 * saHostTaskYield   called by the task itself: suspends it and returns from saHostTaskResume. It returns at the next
 *                   resume. All registers and the stack must survive. */
void saHostTaskStart(SaTask *task);
void saHostTaskResume(SaTask *task);
void saHostTaskYield(SaTask *task);
void saTaskBody(SaTask *task); /* supplied by the game */

/* ---- printf (sa_task.c) ----
 * printf_hook_set patches the code of the SDK's printf, func_002EF240, so that it jumps to the hook. The C version stores the
 * function here. The port writes func_002EF240, which has to call the hook with its arguments if there is one.
 *
 * saHostPrint       prints a finished string, as the printf without the hook would. */
extern void (*g_SaPrintfHook)(void);
void saHostPrint(const char *text);

#endif
