#ifndef FFX_EE_SYSCALLS_H
#define FFX_EE_SYSCALLS_H

/* EE kernel service IDs. Interrupt-safe entry points have negative IDs.
 * Several wrappers share a service, so names stay distinct even where the
 * generated instructions are the same. */
#define EE_NR_RFU000_FullReset 0
#define EE_NR_ResetEE 1
#define EE_NR_SetGsCrt 2
#define EE_NR_RFU003 3
#define EE_NR_func_002F8000 4
#define EE_NR_RFU005 5
#define EE_NR_LoadExecPS2 6
#define EE_NR_ExecPS2 7
#define EE_NR_RFU008 8
#define EE_NR_RFU009 9
#define EE_NR_AddSbusIntcHandler 10
#define EE_NR_RemoveSbusIntcHandler 11
#define EE_NR_Interrupt2Iop 12
#define EE_NR_SetVTLBRefillHandler 13
#define EE_NR_SetVCommonHandler 14
#define EE_NR_SetVInterruptHandler 15
#define EE_NR_AddIntcHandler 16
#define EE_NR_AddIntcHandler2 16
#define EE_NR_RemoveIntcHandler 17
#define EE_NR_AddDmacHandler 18
#define EE_NR_AddDmacHandler2 18
#define EE_NR_RemoveDmacHandler 19
#define EE_NR__EnableIntc 20
#define EE_NR__DisableIntc 21
#define EE_NR__EnableDmac 22
#define EE_NR__DisableDmac 23
#ifdef FFX_TARGET_JP
#define EE_NR__SetAlarm 24
#define EE_NR__ReleaseAlarm 25
#define EE_NR__iSetAlarm -30
#define EE_NR__iReleaseAlarm -31
#else
#define EE_NR_SetAlarm 252
#define EE_NR_ReleaseAlarm 253
#define EE_NR_iSetAlarm -254
#define EE_NR_iReleaseAlarm -255
#endif
#define EE_NR__iEnableIntc -26
#define EE_NR__iDisableIntc -27
#define EE_NR__iEnableDmac -28
#define EE_NR__iDisableDmac -29
#define EE_NR_CreateThread 32
#define EE_NR_DeleteThread 33
#define EE_NR_StartThread 34
#define EE_NR_ExitThread 35
#define EE_NR_ExitDeleteThread 36
#define EE_NR_TerminateThread 37
#define EE_NR_iTerminateThread -38
#define EE_NR_DisableDispatchThread 39
#define EE_NR_EnableDispatchThread 40
#define EE_NR_ChangeThreadPriority 41
#define EE_NR_iChangeThreadPriority -42
#define EE_NR_RotateThreadReadyQueue 43
#define EE_NR__iRotateThreadReadyQueue -44
#define EE_NR_ReleaseWaitThread 45
#define EE_NR_iReleaseWaitThread -46
#define EE_NR_GetThreadId 47
#define EE_NR_ReferThreadStatus 48
#define EE_NR_iReferThreadStatus -49
#define EE_NR_SleepThread 50
#define EE_NR_WakeupThread 51
#define EE_NR__iWakeupThread -52
#define EE_NR_CancelWakeupThread 53
#define EE_NR_iCancelWakeupThread -54
#define EE_NR_SuspendThread 55
#define EE_NR__iSuspendThread -56
#define EE_NR_ResumeThread 57
#define EE_NR_iResumeThread -58
#define EE_NR_JoinThread 59
#define EE_NR_RFU060 60
#define EE_NR_RFU061 61
#define EE_NR_EndOfHeap 62
#define EE_NR_RFU063 63
#define EE_NR_CreateSema 64
#define EE_NR_DeleteSema 65
#define EE_NR_SignalSema 66
#define EE_NR_iSignalSema -67
#define EE_NR_WaitSema 68
#define EE_NR_PollSema 69
#define EE_NR_iPollSema -70
#define EE_NR_ReferSemaStatus 71
#define EE_NR_iReferSemaStatus -72
#define EE_NR_RFU073 73
#define EE_NR_SetOsdConfigParam 74
#define EE_NR_GetOsdConfigParam 75
#define EE_NR_GetGsHParam 76
#define EE_NR_GetGsVParam 77
#define EE_NR_SetGsHParam 78
#define EE_NR_SetGsVParam 79
#define EE_NR_RFU080_CreateEventFlag 80
#define EE_NR_RFU081_DeleteEventFlag 81
#define EE_NR_RFU082_SetEventFlag 82
#define EE_NR_RFU083_iSetEventFlag -83
#define EE_NR_RFU084_ClearEventFlag 84
#define EE_NR_RFU085_iClearEventFlag -85
#define EE_NR_RFU086_WaitEvnetFlag 86
#define EE_NR_RFU087_PollEvnetFlag 87
#define EE_NR_RFU088_iPollEvnetFlag -88
#define EE_NR_RFU089_ReferEventFlagStatus 89
#define EE_NR_RFU090_iReferEventFlagStatus -90
#define EE_NR_RFU091 91
#define EE_NR_EnableIntcHandler 92
#define EE_NR_iEnableIntcHandler -92
#define EE_NR_DisableIntcHandler 93
#define EE_NR_iDisableIntcHandler -93
#define EE_NR_EnableDmacHandler 94
#define EE_NR_iEnableDmacHandler -94
#define EE_NR_DisableDmacHandler 95
#define EE_NR_iDisableDmacHandler -95
#define EE_NR_KSeg0 96
#define EE_NR_EnableCache 97
#define EE_NR_DisableCache 98
#define EE_NR_GetCop0 99
#define EE_NR_FlushCache 100
#define EE_NR_CpuConfig 102
#define EE_NR_iGetCop0 -103
#define EE_NR_iFlushCache -104
#define EE_NR_iCpuConfig -106
#define EE_NR_sceSifStopDma 107
#define EE_NR_SetCPUTimerHandler 108
#define EE_NR_SetCPUTimer 109
#define EE_NR_SetOsdConfigParam2 110
#define EE_NR_GetOsdConfigParam2 111
#define EE_NR_GsGetIMR 112
#define EE_NR_iGsGetIMR -112
#define EE_NR_GsPutIMR 113
#define EE_NR_iGsPutIMR -113
#define EE_NR_SetPgifHandler 114
#define EE_NR_SetVSyncFlag 115
#define EE_NR_RFU116 116
#define EE_NR__print 117
#define EE_NR_sceSifDmaStat 118
#define EE_NR_isceSifDmaStat -118
#define EE_NR_sceSifSetDma 119
#define EE_NR_isceSifSetDma -119
#define EE_NR_sceSifSetDChain 120
#define EE_NR_isceSifSetDChain -120
#define EE_NR_sceSifSetReg 121
#define EE_NR_sceSifGetReg 122
#define EE_NR_ExecOSD 123
#define EE_NR_Deci2Call 124
#define EE_NR_PSMode 125
#define EE_NR_MachineType 126
#define EE_NR_GetMemorySize 127
#define EE_NR_func_002F9028 116
#define EE_NR_func_002F9038 90
#define EE_NR_GetEntryAddress 91

#define EE_SERVICE_IMPL(name, number) \
    __asm__(".text\n.align 3\n.set noreorder\nglabel " #name "\n" \
            "addiu $3, $0, " #number "\n" \
            "syscall 0\njr $31\nnop\n" \
            "endlabel " #name "\n.set reorder\n")
#define EE_SERVICE(name, number) EE_SERVICE_IMPL(name, number)

#endif
