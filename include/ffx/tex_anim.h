#ifndef FFX_G1_H
#define FFX_G1_H

#include "common.h"
#include "ffx/types.h"
#include "ffx/globals.h"
#include "ffx/funcs.h"

/* Declarations for Gemini batch slice 1 (#26..#43). */

/* ---- c_15E858 (func_0015F198, func_0015F1F8, func_0015F258, func_0015F2C8) ---- */
#define G1_HW32_P(addr) ((u32 *volatile)(addr)) /* DEBT(FAKE): volatile pointer so gcc materializes the address and fills the jr delay slot */

/* ---- c_160BA8 (func_00160C38, func_00161A20) ---- */
typedef struct TexAnimKey {
    s16 duration;
    u8 imageIndex;
    u8 randomDuration;
} TexAnimKey;

typedef struct TexAnimTexture {
    s16 h00, h02, w, h;
    s32 offset;
} TexAnimTexture;

typedef struct TexAnimSequence {
    s32 offset;
    s16 count;
    s16 pad;
} TexAnimSequence;

/* Shared 0x34-byte channel record for both texture animation formats. */
typedef struct TexAnimChannel {
    u8 *image;
    s32 keyIndex;
    s16 x, y, width, height, h10, h12;
    s16 elapsed, extraDuration, timer, phase, mode, hidden;
    s16 textureIndex, h22;
    float stepX, stepY, offsetX, offsetY;
} TexAnimChannel;

typedef union { s32 w; char c; } TaWord0;
typedef union { u16 h; char c; } TaOldHalf;
typedef struct { s8 b[16]; } TaBytes16;
typedef struct { s8 b[32]; } TaBytes32;

typedef struct TexAnimWorkOld {
    s32 pad[0x400 / 4];
    TaWord0 count;
    Chr *owner;
    TexAnimChannel ent[8];
    TaBytes16 map;
    TaWord0 images[4];
    TaOldHalf widths[4], heights[4];
} TexAnimWorkOld;

/* The rebinding path copies packed image addresses as words. */
typedef struct TexAnimBindings {
    u8 prefix[0xD28];
    TaWord0 images[4];
} TexAnimBindings;

typedef struct TexAnimWorkNew {
    s32 count;
    Chr *owner;
    TexAnimChannel ent[64];
    TaBytes32 map;
    s32 images[4];
    u16 widths[4], heights[4];
    s32 status;
} TexAnimWorkNew;

/* ---- c_161DA0 (func_00162CE8, func_00162D78) ---- */
extern int D_0030DE30;
extern volatile u8 D_0030DE34; /* volatile: CD/decode busy-wait completion flag */
void hd_file_read_th_main(void);

/* ---- c_162DE0 (func_00162E00, func_001630B0, func_00163110, func_00163710) ---- */
extern s32 D_0078E4B0;
extern u8 D_0078F330[][0x80];
extern u8 D_0030DE20[];
int func_0015B850(void);
int func_002E1700(int a);
s32 func_002E1FB8(void);
int func_001631F0(s32 a, s32 b, s32 c, void *d);

/* ---- c_16BB88 (func_0016BC30) ---- */
extern s32 D_00597A24;
extern char D_0056C020[];
extern char D_0056C140[];
void yiAssert(int cont, char *file, char *fmt, ...);

/* ---- c_171718 (func_00171898) ---- */
extern s32 D_0057CB98;
extern s32 D_0057CB9C; /* DEBT(TYPE): active SaTaskGroup address stored as a word alongside the scheduler state. */
extern s32 D_0057CBA0;
extern s32 D_0057CBA4;
extern s32 D_0057CBA8;
void func_001710D4(void);

#endif
