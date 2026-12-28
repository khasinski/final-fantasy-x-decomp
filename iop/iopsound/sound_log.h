#ifndef FFX_IOPSOUND_LOG_H
#define FFX_IOPSOUND_LOG_H

/* Early drivers queue formatted messages for a worker thread. */
#if IOP_SOUND_VERSION <= 0x212
extern char soundLogBuffer[];
extern u8 *D_018FBC;
void soundLogAppend(char *message);

#define IOP_LOG(args...) (imp_sysclib_19(D_018FBC, args), soundLogAppend((char *)D_018FBC))
#else
#define IOP_LOG imp_sysmem_14
#endif

#if IOP_SOUND_VERSION <= 0x20d
#define IOP_STREAM_LOG IOP_LOG
#else
#define IOP_STREAM_LOG imp_sysmem_14
#endif

#endif
