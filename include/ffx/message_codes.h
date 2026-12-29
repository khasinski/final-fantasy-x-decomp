#ifndef FFX_MESSAGE_CODES_H
#define FFX_MESSAGE_CODES_H

/* Codes in the texts of messages and menus. From 0x30 up a byte is a character, 0x24 to 0x2F are the first of two
 * bytes of one. The codes from 7 to 0x23 have a second byte too, except 0xC, 0xF and 0x11 (TOSkipCode). The names follow
 * what TOSetDrawInfo, the measuring functions of mes.c and TOGetChangeMacroAddress do with them. */
enum {
    MESSAGE_END = 0,
    MESSAGE_PAGE = 1, MESSAGE_PAGE_2 = 2,       /* end of a page; no difference between the two is known */
    MESSAGE_NEWLINE = 3,
    MESSAGE_POSITION = 7,                       /* second byte: MESSAGE_POSITION_... */
    MESSAGE_WAIT = 9,                           /* second byte from 0xC0 on: frames to wait; from 0x31 on: characters in a second, 0x30: no limit */
    MESSAGE_COLOR = 0xA,                        /* second byte: lower half - 1 and upper half - 4 are the two halves of TextItem.clut */
    MESSAGE_BUTTON = 0xB,                       /* icon of a pad button */
    MESSAGE_FONT = 0xE,                         /* second byte 0x30 to 0x33: TextItem.fontMode, 0x40: mode 3, 0x41: mode 1 and 5 pixels more */
    MESSAGE_INPUT = 0x10,                       /* second byte 0x30 and up: a choice begins, 0x50 and up: number to enter, 0x50 has one digit, 0xFF: end of a choice */
    MESSAGE_MACRO_COMMAND = 0x12,               /* 0x12 to 0x23: a text from elsewhere, TOGetChangeMacroAddress */
    MESSAGE_MACRO_CHARACTER = 0x13,
    MESSAGE_MACRO_ITEM = 0x16, MESSAGE_MACRO_ITEM_2 = 0x17,
    MESSAGE_MACRO_KEY_ITEM = 0x23
};

/* MESSAGE_INPUT encodes one to eight digits starting here. Width measurement
 * also accepts 0x58 through 0x5F, which the drawing code skips. */
enum {
    MESSAGE_INPUT_FIRST_CHOICE = 0x30, MESSAGE_INPUT_ONE_DIGIT = 0x50,
    MESSAGE_INPUT_DIGITS = 8, MESSAGE_INPUT_END = 0xFF
};
enum { MESSAGE_SCAN_TEXT = 0, MESSAGE_SCAN_PAGE = 1, MESSAGE_SCAN_LINE = 3 };
enum { MESSAGE_FONT_ITALIC = 0x40, MESSAGE_FONT_EDGE = 0x41 };

/* Second byte of MESSAGE_POSITION. From 0x40 on: four times the rest is the new x; 0xE1 to 0xEF: 1 to 15 further. */
enum {
    MESSAGE_POSITION_CENTER = 0x31, MESSAGE_POSITION_RIGHT = 0x32, MESSAGE_POSITION_CENTER_FIRST = 0x38
};

/* What TOGetGroup makes of a code */
enum {
    MESSAGE_GROUP_BREAK = 1, MESSAGE_GROUP_CONTROL = 2, MESSAGE_GROUP_MACRO = 3, MESSAGE_GROUP_CHARACTER = 4
};

#endif /* FFX_MESSAGE_CODES_H */
