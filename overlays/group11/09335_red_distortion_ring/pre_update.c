#include "shared/script/opus/runtime.h"

extern char g_msg_opus_packet_overflow[];

extern int printf(char *, ...);

#define SHARED_DEBUG_PRINTF printf
#include "shared/script/opus/before_run.inc.c"
#undef SHARED_DEBUG_PRINTF
