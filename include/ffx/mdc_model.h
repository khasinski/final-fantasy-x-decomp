#ifndef FFX_MDC_MODEL_H
#define FFX_MDC_MODEL_H

#include "common.h"

/* One entry per model exported by func_002A7140 or opus_mdc_make_mimic. */
typedef struct MdcModelEntry {
    u8 *pkt;
    void *mat;
    u16 flags;
    u16 model_idx;
    u32 padC;
} MdcModelEntry;

typedef struct MdcHdr {
    struct Chr *chr;
    u16 count;
    u8 mode;
    u8 pad7[9];
    MdcModelEntry entries[0];
} MdcHdr;

#endif
