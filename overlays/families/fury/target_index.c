#include "fury_packet_globals.h"
/* Shared target index lookup for 09391 and 09535. Matches the 112 bytes at 0x01B015C0 in 09053. */

extern int g_target_count;

int effect_targets_find_chr_index(int chr)
{
    int n = g_target_count;
    int found = 0;
    int i;

    for (i = 0; i < n; i++) {
        if (chr == effect_target_get_chr_id(i)) {
            found = i;
            break;
        }
    }
    return found;
}
