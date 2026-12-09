#ifndef FFX_OPP_ANIM_H
#define FFX_OPP_ANIM_H

typedef struct {
    u16 op;
    s16 arg;
} OppCmd16;

typedef struct {
    u8 pad0[0x18];
    u8 chr_id;
    u8 pad19[5];
    u8 blk_idx;
    u8 pad1F[0x94];
    u8 bB3;
    u8 padB4[0x4C];
} OppSubRec;

#endif
