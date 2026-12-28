#ifndef IOP_SOUND_VERSION
#define IOP_SOUND_VERSION 0x214
#endif

IMPORT_LIBRARY(libsd, 1, 4)
IMPORT_FUNCTION(libsd, 4)   /* sceSdInit */
IMPORT_FUNCTION(libsd, 5)   /* sceSdSetParam */
IMPORT_FUNCTION(libsd, 6)   /* sceSdGetParam */
IMPORT_FUNCTION(libsd, 7)   /* sceSdSetSwitch */
IMPORT_FUNCTION(libsd, 8)   /* sceSdGetSwitch */
IMPORT_FUNCTION(libsd, 9)   /* sceSdSetAddr */
IMPORT_FUNCTION(libsd, 10)  /* sceSdGetAddr */
IMPORT_FUNCTION(libsd, 11)  /* sceSdSetCoreAttr */
IMPORT_FUNCTION(libsd, 12)  /* sceSdGetCoreAttr */
IMPORT_FUNCTION(libsd, 17)  /* sceSdVoiceTrans */
IMPORT_FUNCTION(libsd, 18)  /* sceSdBlockTrans */
IMPORT_FUNCTION(libsd, 19)  /* sceSdVoiceTransStatus */
IMPORT_FUNCTION(libsd, 20)  /* sceSdBlockTransStatus */
IMPORT_FUNCTION(libsd, 23)  /* sceSdSetEffectAttr */
IMPORT_FUNCTION(libsd, 24)  /* sceSdGetEffectAttr */
IMPORT_FUNCTION(libsd, 25)  /* sceSdClearEffectWorkArea */
IMPORT_FUNCTION(libsd, 26)  /* sceSdSetTransIntrHandler */
IMPORT_FUNCTION(libsd, 27)  /* sceSdSetSpu2IntrHandler */
#if IOP_SOUND_VERSION >= 0x212
IMPORT_FUNCTION(libsd, 28)  /* sceSdGetTransIntrHandlerArgument */
#endif
END_IMPORT_LIBRARY()

IMPORT_LIBRARY(cdvdman, 1, 1)
IMPORT_FUNCTION(cdvdman, 5)
IMPORT_FUNCTION(cdvdman, 6)
IMPORT_FUNCTION(cdvdman, 8)
IMPORT_FUNCTION(cdvdman, 11)
IMPORT_FUNCTION(cdvdman, 12)
IMPORT_FUNCTION(cdvdman, 13)
IMPORT_FUNCTION(cdvdman, 28)
IMPORT_FUNCTION(cdvdman, 39)
END_IMPORT_LIBRARY()

#if IOP_SOUND_VERSION >= 0x212
IMPORT_LIBRARY(sysmem, 1, 1)
#if IOP_SOUND_VERSION >= 0x214
IMPORT_FUNCTION(sysmem, 7)  /* QueryMaxFreeMemSize */
IMPORT_FUNCTION(sysmem, 8)  /* QueryTotalFreeMemSize */
#endif
IMPORT_FUNCTION(sysmem, 14) /* Kprintf / printf */
END_IMPORT_LIBRARY()
#endif

IMPORT_LIBRARY(intrman, 1, 2)
IMPORT_FUNCTION(intrman, 6)
IMPORT_FUNCTION(intrman, 9)
IMPORT_FUNCTION(intrman, 17) /* CpuSuspendIntr */
IMPORT_FUNCTION(intrman, 18) /* CpuResumeIntr */
END_IMPORT_LIBRARY()

#if IOP_SOUND_VERSION == 0x136
IMPORT_LIBRARY(ioman, 1, 3)
#else
IMPORT_LIBRARY(ioman, 1, 4)
#endif
IMPORT_FUNCTION(ioman, 4)   /* open */
IMPORT_FUNCTION(ioman, 5)   /* close */
IMPORT_FUNCTION(ioman, 6)   /* read */
IMPORT_FUNCTION(ioman, 7)   /* write */
IMPORT_FUNCTION(ioman, 8)   /* lseek */
END_IMPORT_LIBRARY()

#if IOP_SOUND_VERSION == 0x136
IMPORT_LIBRARY(loadcore, 1, 1)
#else
IMPORT_LIBRARY(loadcore, 1, 3)
#endif
IMPORT_FUNCTION(loadcore, 5) /* FlushIcache */
END_IMPORT_LIBRARY()

IMPORT_LIBRARY(sifcmd, 1, 1)
IMPORT_FUNCTION(sifcmd, 14)
IMPORT_FUNCTION(sifcmd, 17)
IMPORT_FUNCTION(sifcmd, 19)
IMPORT_FUNCTION(sifcmd, 20)
IMPORT_FUNCTION(sifcmd, 21)
IMPORT_FUNCTION(sifcmd, 24)
IMPORT_FUNCTION(sifcmd, 25)
END_IMPORT_LIBRARY()

IMPORT_LIBRARY(sifman, 1, 1)
IMPORT_FUNCTION(sifman, 7)  /* sceSifSetDma */
IMPORT_FUNCTION(sifman, 8)  /* sceSifDmaStat */
END_IMPORT_LIBRARY()

#if IOP_SOUND_VERSION <= 0x212
#if IOP_SOUND_VERSION == 0x136
IMPORT_LIBRARY(stdio, 1, 2)
#else
IMPORT_LIBRARY(stdio, 1, 3)
#endif
IMPORT_FUNCTION(stdio, 4)   /* printf */
END_IMPORT_LIBRARY()
#endif

#if IOP_SOUND_VERSION == 0x136
IMPORT_LIBRARY(sysclib, 1, 1)
#else
IMPORT_LIBRARY(sysclib, 1, 3)
#endif
IMPORT_FUNCTION(sysclib, 19)
IMPORT_FUNCTION(sysclib, 23)
IMPORT_FUNCTION(sysclib, 27)
END_IMPORT_LIBRARY()

IMPORT_LIBRARY(thbase, 1, 1)
IMPORT_FUNCTION(thbase, 4)  /* CreateThread */
IMPORT_FUNCTION(thbase, 6)  /* StartThread */
IMPORT_FUNCTION(thbase, 20) /* GetThreadId */
#if IOP_SOUND_VERSION >= 0x214
IMPORT_FUNCTION(thbase, 22) /* ReferThreadStatus */
#endif
IMPORT_FUNCTION(thbase, 24) /* SleepThread */
IMPORT_FUNCTION(thbase, 33) /* DelayThread */
IMPORT_FUNCTION(thbase, 34) /* GetSystemTime */
END_IMPORT_LIBRARY()

IMPORT_LIBRARY(thsemap, 1, 1)
IMPORT_FUNCTION(thsemap, 4) /* CreateSema */
IMPORT_FUNCTION(thsemap, 6) /* SignalSema */
IMPORT_FUNCTION(thsemap, 7) /* iSignalSema */
IMPORT_FUNCTION(thsemap, 8) /* WaitSema */
END_IMPORT_LIBRARY()

IMPORT_LIBRARY(timrman, 1, 2)
IMPORT_FUNCTION(timrman, 4)
IMPORT_FUNCTION(timrman, 20)
IMPORT_FUNCTION(timrman, 22)
IMPORT_FUNCTION(timrman, 23)
END_IMPORT_LIBRARY()
