#include "shared/script/opus/runtime.h"

extern char g_msg_opus_packet_overflow[];

extern int printf(char *, ...);

#define SHARED_FN opus_ovl_run_before
#define SHARED_S1 printf
#define SHARED_S2 g_msg_opus_packet_overflow
#include "shared/script/opus/before_run.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
