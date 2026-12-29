#ifndef FFX_OP_BIND_H
#define FFX_OP_BIND_H

/* OpCharacterStatus.flags. Scripts test these together with the field
 * defaults in g_OpEtBindDefaultFlags. Bits 12 and 13 are selected by
 * separate script branches, but the water switch changes both. */
enum {
    OP_BIND_ACTIVE = 1,
    OP_BIND_STATE_MASK = 3,
    OP_BIND2_ACTIVE = 0x10,
    OP_BIND2_TEST_MASK = 0x4020,
    OP_BIND2_WALK_OFF = 0x100,
    OP_BIND2_BREATH_OFF = 0x200,
    OP_BIND2_RIPPLE_OFF = 0x400,
    OP_BIND2_FIELD_MODE = 0x800,
    OP_BIND2_WATER_BIT12 = 0x1000,
    OP_BIND2_WATER_BIT13 = 0x2000,
    OP_BIND2_WATER_OFF = OP_BIND2_RIPPLE_OFF | OP_BIND2_WATER_BIT12 | OP_BIND2_WATER_BIT13,
    OP_BIND2_DEFAULT_MASK = OP_BIND2_WATER_OFF | OP_BIND2_FIELD_MODE
};

/* Additional conditions of opu_et_etc, stored in g_OpuEtCondFlags. */
enum {
    OP_SWORD_ATTRIBUTE_ORIGIN_OFF = 1,
    OP_NOTICE3_ORIGIN_OFF = 2
};

/* Bit 7 distinguishes the saved mask from an unmodified draw state. */
enum {
    OP_HIDE_CHARACTER = 1,
    OP_HIDE_BIND = 4,
    OP_HIDE_BIND2 = 8,
    OP_HIDE_MASK = 0x7F,
    OP_HIDE_SAVED = 0x80
};

#endif
