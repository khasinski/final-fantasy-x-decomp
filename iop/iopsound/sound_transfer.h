#ifndef FFX_IOPSOUND_TRANSFER_H
#define FFX_IOPSOUND_TRANSFER_H

/* The early stream code calls libsd directly and installs a no-op handler. */
#if IOP_SOUND_SEPTEMBER
extern s32 func_00FBC8(s32);
#define IOP_EMPTY_HANDLER func_00FBC8
#define IOP_TRANSFER_HANDLER imp_libsd_26
#define IOP_BLOCK_TRANSFER imp_libsd_18
#else
#define IOP_EMPTY_HANDLER 0
#define IOP_TRANSFER_HANDLER func_00FDF4
#define IOP_BLOCK_TRANSFER func_00FD60
#endif

#endif
