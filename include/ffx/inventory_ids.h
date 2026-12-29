#ifndef FFX_INVENTORY_IDS_H
#define FFX_INVENTORY_IDS_H

/* Item, command and equipment IDs use the high nibble for the table
 * and the low twelve bits for the row within that table. */
enum {
    TABLE_ITEM = 2,
    TABLE_COMMAND = 3,
    TABLE_DROP_EQUIPMENT = 7,
    TABLE_MESSAGE_EQUIPMENT = 11,
    TABLE_ROW_MASK = 0xfff,
    EQUIPMENT_BASE = 0x5000
};

enum {
    ITEM_PRIMER_FIRST = 0xa004, /* TkMsImportantSet maps the 26 books to Al Bhed letters. */
    ITEM_PRIMER_COUNT = 26,
    ITEM_SLOTS = 112,
    EQUIPMENT_SLOTS = 200,
    ITEM_STACK_MAX = 99,
    SLOT_EMPTY = 0xff
};

enum ItemId {
    ITEM_POTION = 0x2000,
    ITEM_HI_POTION = 0x2001,
    ITEM_X_POTION = 0x2002,
    ITEM_PHOENIX_DOWN = 0x2006,
    ITEM_ANTIDOTE = 0x200a,
    ITEM_EYE_DROPS = 0x200c,
    ITEM_ECHO_SCREEN = 0x200d,
    ITEM_HOLY_WATER = 0x200e,
    ITEM_REMEDY = 0x200f
};

#endif
