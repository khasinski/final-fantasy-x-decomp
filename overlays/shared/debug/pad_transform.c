/* Shared debug pad transform controller (Sub-family A: 9541, 9685, 9710, 9713).
 * .text in 9541: 0x01B01448..0x01B01958 (1 function, .rodata at 0x01B02408).
 */
#include "common.h"

#include "shared/battle/resident_api.h"
#include "shared/battle/resident_globals.h"

extern char g_msg_world_move[];
extern char g_msg_view_move[];
extern char g_msg_lock_move[];
extern char g_msg_pos[];
extern char g_msg_ang[];
extern char g_msg_scl[];

#define DEBUG_PAD_PRINT printf
#include "debug_pad_transform.inc.c"
