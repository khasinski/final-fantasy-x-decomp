#include "debug_packet.h"

#define SHARED_FN effect_debug_emit_line_xyz
#define SHARED_S1 g_debug_line_pkt_index
#define SHARED_S2 g_debug_line_pkts
#define SHARED_S3 effect_gif_dma_send_scratchpad
#include "shared/func_01B01A18_09541.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
