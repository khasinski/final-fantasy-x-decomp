#ifndef FFX_OMD_TYPE_H
#define FFX_OMD_TYPE_H

/* Type of an OMD primitive group (OmdPrimH.ptype). The game has the same names as strings, see OmdPrimName. */
enum {
    OMD_G3 = 0, OMD_G3L, OMD_GT3, OMD_GT3L,
    OMD_G4, OMD_G4L, OMD_GT4, OMD_GT4L
};

/* OmdH.flag */
enum {
    OMD_TEXTURE_REPEAT = 0x4,
    OMD_NORMAL_INDEX = 0x8, /* vertex-to-normal list from op_md_vn_index */
    OMD_REGION_CLAMP = 0x10
};

enum {
    OMD_PRIM_END = -1,
    OMD_PRIM_TEXTURED = 0x2, /* standard group types that carry TEX0 */
    OMD_PRIM_TYPE_MASK = 0x7,
    OMD_EXTENDED_G3 = 0x20,
    OMD_EXTENDED_GT3 = 0x22
};

#endif /* FFX_OMD_TYPE_H */
