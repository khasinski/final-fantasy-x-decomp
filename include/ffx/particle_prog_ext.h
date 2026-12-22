#ifndef FFX_W9_H

#define FFX_W9_H

#include "common.h"
#include "ffx/types.h"
#include "ffx/globals.h"
#include "ffx/funcs.h"

void KeMdl_Draw(ScriptWork *base, s32 modelIndex, ParticleColor16 *color, s32 paletteOffset, s32 uOffset,
                   s32 vOffset, u8 flags, ParticleModelMatrix *secondMatrix, u16 *scale, u32 specular);

/* Byte offsets of the work areas of one property. */
#define PROPERTY_SLOTS(ctx) DISC_PTR(s32, (ctx)->slot)

/* DEBT(CAST): work-area element types unknown, accessed at base + slot offset + literal */
#define SLOT_WORK(type, base, ctx, i) \
    ((type *)((char *)(base) + (PROPERTY_SLOTS(ctx)[i] + (int)sizeof(ScriptWork))))

#define SLOT_FIELD(type, base, ctx, i, ofs) \
    (*(type *)(PROPERTY_SLOTS(ctx)[i] + (base) + (ofs)))


typedef struct IdTable {
    u8 pad0[0x60];
    int id[16];
} IdTable;

typedef struct Wkb2 {
    u8 pad0[2];
    u8 b2;
} Wkb2;


/*W9STRUCTS*/
typedef struct Wkh0h2 {
    s16 h0;
    s16 h2;
} Wkh0h2;

typedef struct WkwCw1C {
    u8 pad0[0xC];
    int wC;
    u8 pad10[0xC];
    int w1C;
} WkwCw1C;

typedef struct Wkq0w8 {
    s64 q0;
    int w8;
} Wkq0w8;

typedef struct Wkb0b1h2h4b6 {
    s8 b0;
    s8 b1;
    s16 h2;
    s16 h4;
    s8 b6;
} Wkb0b1h2h4b6;


typedef struct Wkw0w4 {
    int w0;
    int w4;
} Wkw0w4;

/*W9STRUCTSEND*/

extern float g_pppWoodScreenMatrix[4][4];

#endif
