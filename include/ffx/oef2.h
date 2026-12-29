#ifndef FFX_OEF2_H
#define FFX_OEF2_H

#include "common.h"

/* Resource offsets are relative to the header. Slot 15 points to the
 * relocation header, whose cnt[0] marks whether fixups have run. */
typedef struct Oef2Hdr {
    u32 off[16];
    u16 cnt[16];
} __attribute__((aligned(8))) Oef2Hdr;

/* The tables of a file (index into off and cnt). DEBT(NAME): the names are taken from the users of each table; the C
 * code has none for 0, 7 and 10 to 14. */
enum {
    OEF2_TABLE_SCRIPTS = 1,    /* directories of scripts, see oef2ObjectAt */
    OEF2_TABLE_TEXTURES = 2,   /* Oef2Texture */
    OEF2_TABLE_CLUTS = 3,      /* Oef2Clut */
    OEF2_TABLE_MODELS = 4,     /* OmdH or ShapeAnimation */
    OEF2_TABLE_VIBRATIONS = 5, /* AtelRumbleBank, for TkSetVibrateStream */
    OEF2_TABLE_SOUNDS = 6,     /* Oef2SoundCue */
    OEF2_TABLE_PARTICLES = 8,  /* HeapCfg */
    OEF2_TABLE_DATA = 9,       /* pictures, palettes, shapes and others */
    OEF2_RELOCATION = 15       /* the relocation header */
};

/* Address of a table of a file or relocation header */
#define OEF2_TABLE_AT(file, table) ((file)->off[table] + (uptr)(file))

/* Tables 2 and 3 hold inline descriptors. Relocation fills their data addresses. */
typedef struct Oef2Texture {
    union {
        unsigned long long tex0;
        u32 word;
        u16 halfwords[2];
    } header;
    u8 x;
    u8 y;
    u8 bufferWidth;
    u8 bufferHeight;
    u16 width;
    u16 height;
    s32 size;
    u32 data; /* offset in the file, an address after relocation */
    u8 format;
    u8 pad19[6];
    s8 relocated;
} Oef2Texture;

/* Table 2 entries are copied as two quadwords. Negative IDs synthesize
 * a framebuffer descriptor using packed origin and dimension stores. */
typedef struct Oef2TextureHeader {
    unsigned long tex0;
    u32 origin, dimensions;
} Oef2TextureHeader;

typedef union Oef2TextureCopy {
    Oef2Texture texture;
    u_long128 quadwords[2];
    Oef2TextureHeader packed;
} Oef2TextureCopy;

void op_oef2_tex0_get(Oef2Hdr *resource, s16 id, Oef2TextureCopy *out);
void op_oef2_tex0_get_thunk(Oef2Hdr *resource, s16 id, Oef2TextureCopy *out);

typedef struct Oef2Clut {
    u16 address;
    u16 size16;
    u32 data; /* offset in the file, an address after relocation */
    u8 format;
    u8 paletteCount;
    u8 pad0A[5];
    s8 relocated;
} Oef2Clut;

void op_oef2_texture_load(Oef2Texture *tex, int flushTextures);
void op_oef2_clut_load(Oef2Clut *clut, int flushTextures);
u16 op_oef2_tex_pos_set(Oef2Texture *tex, int base);
u16 op_oef2_clut_change_monster(Oef2Clut *clut, int address);
void *op_oef2_a_get(Oef2Hdr *base, int kind, int index);

/* Each entry in a table-1 object directory is relative to its own word. */
static inline void *oef2ObjectAt(s32 *offsets, int index)
{
    return (u8 *)offsets + offsets[index] + index * sizeof(*offsets);
}
s32 op_oef2_a_set(Oef2Hdr *base, s32 kind, s32 index, void *value);

#endif
