/* Export tables of the six public libraries of the thread manager (thbase, thevent, thsemap, thmsgbx,
   thfpool, thvpool), generated with verify_sdk.py --gen-tables. The do-nothing entry follows the last
   table without the 16-byte object alignment, so it is part of this object. */
    .text
    .set noreorder

    /* export thbase 1.1 */
    .globl _exp_thbase
_exp_thbase:
    .word 0x41c00000, 0x0, 0x101
    .ascii "thbase"
    .space 2
    .word _start
    .word _retonly
    .word _retonly
    .word GetThreadCtx
    .word CreateThread
    .word DeleteThread
    .word StartThread
    .word StartThreadArgs
    .word ExitThread
    .word ExitDeleteThread
    .word TerminateThread
    .word iTerminateThread
    .word DisableDispatchThread
    .word EnableDispatchThread
    .word ChangeThreadPriority
    .word iChangeThreadPriority
    .word RotateThreadReadyQueue
    .word iRotateThreadReadyQueue
    .word ReleaseWaitThread
    .word iReleaseWaitThread
    .word GetThreadId
    .word CheckThreadStack
    .word ReferThreadStatus
    .word iReferThreadStatus
    .word SleepThread
    .word WakeupThread
    .word iWakeupThread
    .word CancelWakeupThread
    .word iCancelWakeupThread
    .word SuspendThread
    .word iSuspendThread
    .word ResumeThread
    .word iResumeThread
    .word DelayThread
    .word GetSystemTime
    .word SetAlarm
    .word iSetAlarm
    .word CancelAlarm
    .word iCancelAlarm
    .word USec2SysClock
    .word SysClock2USec
    .word GetSystemStatusFlag
    .word 0
    .word 0
    /* export thevent 1.1 */
    .globl _exp_thevent
_exp_thevent:
    .word 0x41c00000, 0x0, 0x101
    .ascii "thevent"
    .space 1
    .word _retonly
    .word _retonly
    .word _retonly
    .word _retonly
    .word CreateEventFlag
    .word DeleteEventFlag
    .word SetEventFlag
    .word iSetEventFlag
    .word ClearEventFlag
    .word iClearEventFlag
    .word WaitEventFlag
    .word PollEventFlag
    .word _retonly
    .word ReferEventFlagStatus
    .word iReferEventFlagStatus
    .word 0
    .word 0
    /* export thsemap 1.1 */
    .globl _exp_thsemap
_exp_thsemap:
    .word 0x41c00000, 0x0, 0x101
    .ascii "thsemap"
    .space 1
    .word _retonly
    .word _retonly
    .word _retonly
    .word _retonly
    .word CreateSema
    .word DeleteSema
    .word SignalSema
    .word iSignalSema
    .word WaitSema
    .word PollSema
    .word _retonly
    .word ReferSemaStatus
    .word iReferSemaStatus
    .word 0
    .word 0
    /* export thmsgbx 1.1 */
    .globl _exp_thmsgbx
_exp_thmsgbx:
    .word 0x41c00000, 0x0, 0x101
    .ascii "thmsgbx"
    .space 1
    .word _retonly
    .word _retonly
    .word _retonly
    .word _retonly
    .word CreateMbx
    .word DeleteMbx
    .word SendMbx
    .word iSendMbx
    .word ReceiveMbx
    .word PollMbx
    .word _retonly
    .word ReferMbxStatus
    .word iReferMbxStatus
    .word 0
    .word 0
    /* export thfpool 1.1 */
    .globl _exp_thfpool
_exp_thfpool:
    .word 0x41c00000, 0x0, 0x101
    .ascii "thfpool"
    .space 1
    .word _retonly
    .word _retonly
    .word _retonly
    .word _retonly
    .word CreateFpl
    .word DeleteFpl
    .word AllocateFpl
    .word pAllocateFpl
    .word ipAllocateFpl
    .word FreeFpl
    .word _retonly
    .word ReferFplStatus
    .word iReferFplStatus
    .word 0
    .word 0
    /* export thvpool 1.1 */
    .globl _exp_thvpool
_exp_thvpool:
    .word 0x41c00000, 0x0, 0x101
    .ascii "thvpool"
    .space 1
    .word _retonly
    .word _retonly
    .word _retonly
    .word _retonly
    .word CreateVpl
    .word DeleteVpl
    .word AllocateVpl
    .word pAllocateVpl
    .word ipAllocateVpl
    .word FreeVpl
    .word _retonly
    .word ReferVplStatus
    .word iReferVplStatus
    .word 0
    .word 0
    .globl _retonly
_retonly:
    jr $31
    nop
