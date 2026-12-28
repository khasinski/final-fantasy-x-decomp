#ifndef IOP_TYPES_TRACK_H
#define IOP_TYPES_TRACK_H

/* Uses the fixed-width types from common.h. Fields gathered from every module that
 * touches a Track; offsets the driver never names stay padding. */
typedef struct Track {
    u8 *ptr; /* 0x000 */
    u8 pad004[0x20];
    s8 note; /* 0x024 */
    u8 pad025[0x1];
    u8 flags26; /* 0x026 */
    u8 pad027[0x1];
    s32 unk028; /* 0x028 */
    s32 unk02c; /* 0x02C */
    s32 unk030; /* 0x030 */
    s32 unk034; /* 0x034 */
    s32 unk038; /* 0x038 */
    s32 unk03c; /* 0x03C */
    s32 pan; /* 0x040 */
    s32 pan_step; /* 0x044 */
    s32 pan_cnt; /* 0x048 */
    s32 vol; /* 0x04C */
    s32 vol_step; /* 0x050 */
    s32 vol_cnt; /* 0x054 */
    s32 pitch; /* 0x058 */
    s32 pitch_step; /* 0x05C */
    s32 pitch_cnt; /* 0x060 */
    s32 lfo0_wave; /* 0x064 */
    s32 lfo0_rate; /* 0x068 */
    s32 lfo0_rate_step; /* 0x06C */
    s32 lfo0_depth; /* 0x070 */
    s32 lfo0_depth_step; /* 0x074 */
    u8 pad078[0x4];
    s16 lfo0_rate_cnt; /* 0x07C */
    s16 lfo0_depth_cnt; /* 0x07E */
    u16 lfo0_delay; /* 0x080 */
    s16 lfo0_fade; /* 0x082 */
    s32 lfo1_wave; /* 0x084 */
    s32 lfo1_rate; /* 0x088 */
    s32 lfo1_rate_step; /* 0x08C */
    s32 lfo1_depth; /* 0x090 */
    s32 lfo1_depth_step; /* 0x094 */
    u8 pad098[0x4];
    s16 lfo1_rate_cnt; /* 0x09C */
    s16 lfo1_depth_cnt; /* 0x09E */
    u16 lfo1_delay; /* 0x0A0 */
    s16 lfo1_fade; /* 0x0A2 */
    s32 lfo2_wave; /* 0x0A4 */
    s32 lfo2_rate; /* 0x0A8 */
    s32 lfo2_rate_step; /* 0x0AC */
    s32 lfo2_depth; /* 0x0B0 */
    s32 lfo2_depth_step; /* 0x0B4 */
    s32 lfo2_unkB8; /* 0x0B8 */
    s32 lfo2_unkBC; /* 0x0BC */
    s16 lfo2_rate_cnt; /* 0x0C0 */
    s16 lfo2_depth_cnt; /* 0x0C2 */
    u8 pad0C4[0x1];
    u8 unkC5; /* 0x0C5 */
    u8 unkC6; /* 0x0C6 */
    u8 pad0C7[0x5];
    s32 rand_pitch; /* 0x0CC */
    s32 rand_vol; /* 0x0D0 */
    s32 rand_pan; /* 0x0D4 */
    s32 unk0d8; /* 0x0D8 */
    s32 rand_ar; /* 0x0DC */
    s32 se_id; /* 0x0E0 */
    u8 pad0E4[0x4];
    u32 flags; /* 0x0E8 */
    u32 flagsEC; /* 0x0EC */
    u32 unk0F0; /* 0x0F0 */
    u8 pad0F4[0x8];
    s32 porta_cnt; /* 0x0FC */
    u8 pad100[0x20];
    s16 unk120; /* 0x120 */
    s16 unk122; /* 0x122 */
    u8 pad124[0x2];
    s16 unk126; /* 0x126 */
#if IOP_SOUND_VERSION != 0x136
    s16 unk128; /* 0x128 */
#endif
    s16 unk12A; /* 0x12A */
    u8 pad12C[0x4];
    s8 unk130; /* 0x130 */
    u8 pad131[0x2];
    s8 unk133; /* 0x133 */
    u8 pad134[0x3];
    u8 voice_idx; /* 0x137 */
    u8 pad138[0x4];
} Track;

#endif
