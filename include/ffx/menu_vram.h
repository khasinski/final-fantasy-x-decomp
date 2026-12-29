#ifndef FFX_MENU_VRAM_H
#define FFX_MENU_VRAM_H

#include "ffx/gs_prim.h"
#include "ffx/gs_values.h"

/* Packed GIF register lists, low nibble first. TO emits XYZF2 for vertices.
 * Prefix a list with A+D writes to set up GS state before the first vertex. */
#define TO_REGS_COLOR_VERTEX GIF_REGS2(GIF_REG_RGBAQ, GIF_REG_XYZF2)
#define TO_REGS_UV_VERTEX GIF_REGS2(GIF_REG_UV, GIF_REG_XYZF2)
#define TO_REGS_TEX_VERTEX GIF_REGS3(GIF_REG_RGBAQ, GIF_REG_UV, GIF_REG_XYZF2)
#define TO_REGS_SPRITE (TO_REGS_TEX_VERTEX | (TO_REGS_UV_VERTEX << 12))
#define TO_REGS_SHADED_SPRITE (TO_REGS_TEX_VERTEX | (TO_REGS_TEX_VERTEX << 12))
#define TO_REGS_COLORED_PAIR (TO_REGS_COLOR_VERTEX | (TO_REGS_COLOR_VERTEX << 8))
#define TO_REGS_COLORED_QUAD (TO_REGS_COLORED_PAIR | (TO_REGS_COLORED_PAIR << 16))
#define TO_REGS_UV_PAIR (TO_REGS_UV_VERTEX | (TO_REGS_UV_VERTEX << 8))
#define TO_REGS_UV_QUAD (TO_REGS_UV_PAIR | (TO_REGS_UV_PAIR << 16))
#define TO_REGS_TEX_QUAD (TO_REGS_SHADED_SPRITE | (TO_REGS_SHADED_SPRITE << 24))
#define TO_REGS_BOX GIF_REGS3(GIF_REG_RGBAQ, GIF_REG_XYZF2, GIF_REG_XYZF2)
#define TO_REGS_SETUP(count, regs) (((regs) << (4 * (count))) | (0xEEEEEEEEULL >> (4 * (8 - (count)))))

/* Primitives of the 2D interface */
enum {
    MENU_PRIM_SPRITE = GS_PRIM_SPRITE | GS_PRIM_TEXTURED | GS_PRIM_BLEND | GS_PRIM_UV,
    MENU_PRIM_SPRITE_GOURAUD = MENU_PRIM_SPRITE | GS_PRIM_GOURAUD, /* no effect on a sprite */
    MENU_PRIM_QUAD = GS_PRIM_TRIANGLE_STRIP | GS_PRIM_GOURAUD | GS_PRIM_TEXTURED | GS_PRIM_BLEND | GS_PRIM_UV,
    MENU_PRIM_BOX = GS_PRIM_SPRITE | GS_PRIM_BLEND,
    MENU_PRIM_BOX_UV = MENU_PRIM_BOX | GS_PRIM_UV /* no effect without a texture */
};

/* Textures of the 2D interface in the memory of the GS, see TOTransTexture and TOMenuTransFacePlyTex */
enum {
    TO_VRAM_SMALL_FACE = 0x3100,
    TO_VRAM_SUMMON_FACE = 0x3800, /* also the picture of TODrawUIPicture */
    TO_VRAM_FACE = 0x3A00,
    TO_VRAM_FONT = 0x3C00,
    TO_VRAM_FONT_EXTRA = 0x3D00, /* glyphs from width tables 1 to 3 */
    TO_VRAM_FONT_ALT = 0x3D40,   /* table 4 in TOGetFontInfoInterMode */
    TO_VRAM_ASCII_FONT = 0x3D80, /* g_TOTextureImage */
    TO_VRAM_ICON = 0x3DC0,       /* g_TOIconTexAdrs */
    TO_VRAM_MENU = 0x3E00,       /* g_TOMenuTexAdrs, shapes of sheet A */
    TO_VRAM_BTL_MENU = 0x3F00,   /* TOGetBtlMenuTexAdrs, shapes of sheet B */
    TO_VRAM_STR = 0x3F00         /* g_TOStrTexAdrs, in the menus in place of it */
};

/* Their palettes, all in the image g_TOClutPackAdrs */
enum {
    TO_CLUT_MENU = 0x2EA0,
    TO_CLUT_BTL_MENU = 0x2EA4,
    TO_CLUT_PICTURE = 0x2EAC,
    TO_CLUT_FONT = 0x2EB8,   /* text colours 0 to 7 */
    TO_CLUT_FONT_2 = 0x2EBC, /* text colours 8 to 15, and the shadows */
    TO_CLUT_MENU_ICON = 0x2EC0,
    TO_CLUT_ICON = 0x2ECC,
    TO_CLUT_FACE = 0x2ED0,
    TO_CLUT_SUMMON_FACE = 0x2ED4,
    TO_CLUT_SMALL_FACE = 0x2ED8
};

#endif
