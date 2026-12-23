#ifndef FFX_SCAN_DRAW_ENV_H
#define FFX_SCAN_DRAW_ENV_H

#include "common.h"

/* First drawing context on the selected page of SgDBuffDc. */
static inline u8 *scan_draw_env(u8 *db, const s32 *index)
{
    return (*index & 1) ? db + 0x1D0 : db + 0x60;
}

#endif
