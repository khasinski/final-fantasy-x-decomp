#ifndef FFX_ABMAP_IDS_H
#define FFX_ABMAP_IDS_H

/* AbmNodeParam.icon indexes both shape tables. The Lv. 3 lock is the
 * first entry, with the other three locks after the ability icons. */
enum AbmIcon {
    ABM_ICON_LOCK_3, ABM_ICON_EMPTY,
    ABM_ICON_STRENGTH, ABM_ICON_MAGIC, ABM_ICON_DEFENSE, ABM_ICON_MAGIC_DEFENSE,
    ABM_ICON_ACCURACY, ABM_ICON_EVASION, ABM_ICON_LUCK, ABM_ICON_AGILITY,
    ABM_ICON_HP, ABM_ICON_MP,
    ABM_ICON_WHITE_MAGIC, ABM_ICON_BLACK_MAGIC, ABM_ICON_SKILL, ABM_ICON_SPECIAL,
    ABM_ICON_LOCK_4, ABM_ICON_LOCK_2, ABM_ICON_LOCK_1,
    ABM_STAT_ICON_COUNT = ABM_ICON_MP - ABM_ICON_STRENGTH + 1
};

/* AbmNodeParam.flags and AbmSphereParam.nodeMask share the same stat bits. */
enum AbmNodeFlag {
    ABM_NODE_STRENGTH = 1,
    ABM_NODE_DEFENSE = 2,
    ABM_NODE_MAGIC = 4,
    ABM_NODE_MAGIC_DEFENSE = 8,
    ABM_NODE_AGILITY = 0x10,
    ABM_NODE_LUCK = 0x20,
    ABM_NODE_EVASION = 0x40,
    ABM_NODE_ACCURACY = 0x80,
    ABM_NODE_HP = 0x100,
    ABM_NODE_MP = 0x200,
    ABM_NODE_ABILITY = 0x400,
    ABM_NODE_LOCKED = 0x8000
};

/* Node table rows written when changing the contents of a panel. */
enum AbmNodeParamId {
    ABM_PARAM_EMPTY = 1,
    ABM_PARAM_STRENGTH_4 = 5,
    ABM_PARAM_DEFENSE_4 = 9,
    ABM_PARAM_MAGIC_4 = 13,
    ABM_PARAM_MAGIC_DEFENSE_4 = 17,
    ABM_PARAM_AGILITY_4 = 21,
    ABM_PARAM_LUCK_4 = 25,
    ABM_PARAM_EVASION_4 = 29,
    ABM_PARAM_ACCURACY_4 = 33,
    ABM_PARAM_HP_300 = 35,
    ABM_PARAM_MP_40 = 36,
    ABM_NO_PARAM = 0xffff
};

/* AbmSphereParam.special, reached via the item's sphereIndex. Multiple
 * ordinary activation spheres use action zero with different node masks. */
enum AbmSphereAction {
    ABM_SPHERE_ACTIVATE,
    ABM_SPHERE_KEY_1, ABM_SPHERE_KEY_2, ABM_SPHERE_KEY_3, ABM_SPHERE_KEY_4,
    ABM_SPHERE_LUCK, ABM_SPHERE_HP, ABM_SPHERE_MP,
    ABM_SPHERE_SPECIAL, ABM_SPHERE_SKILL, ABM_SPHERE_WHITE_MAGIC, ABM_SPHERE_BLACK_MAGIC,
    ABM_SPHERE_RETURN, ABM_SPHERE_TELEPORT, ABM_SPHERE_FRIEND, ABM_SPHERE_WARP,
    ABM_SPHERE_STRENGTH, ABM_SPHERE_DEFENSE, ABM_SPHERE_MAGIC, ABM_SPHERE_MAGIC_DEFENSE,
    ABM_SPHERE_AGILITY, ABM_SPHERE_EVASION, ABM_SPHERE_ACCURACY,
    ABM_SPHERE_CLEAR, ABM_SPHERE_ATTRIBUTE
};

enum AbmNoticeKind { ABM_NOTICE_STAT, ABM_NOTICE_ABILITY, ABM_NOTICE_CHANGE };

/* Window order differs from the order used when paging through commands. */
enum AbmWindowSlot {
    ABM_WIN_HELP, ABM_WIN_STATS, ABM_WIN_SPECIAL, ABM_WIN_SKILLS,
    ABM_WIN_WHITE_MAGIC, ABM_WIN_BLACK_MAGIC, ABM_WIN_CURSOR,
    ABM_WIN_COMMAND, ABM_WIN_ITEMS, ABM_WIN_CONFIRM_MOVE,
    ABM_WIN_CONFIRM_QUIT, ABM_WIN_YES_NO
};

enum AbmPortraitSlide { ABM_PORTRAIT_IDLE, ABM_PORTRAIT_PREVIOUS, ABM_PORTRAIT_NEXT };
enum AbmWindowSide { ABM_WINDOWS_LEFT, ABM_WINDOWS_RIGHT };

/* Node selection is independent of which players have already activated it. */
enum {
    ABM_SELECTABLE = 1,
    ABM_HIGHLIGHT = 2,
    ABM_TARGET = ABM_SELECTABLE | ABM_HIGHLIGHT
};

enum { ABM_GRID_TYPE_0, ABM_GRID_TYPE_1, ABM_GRID_TYPE_2 };

/* Files relative to the start of the Sphere Grid assets in group 0x25.
 * The layout and the initial contents of its nodes are separate files. */
enum {
    ABM_ASSET_GROUP = 0x25,
    ABM_ASSET_BASE = 8,
    ABM_FILE_OEF = 0,
    ABM_FILE_LAYOUT_0 = 1,
    ABM_FILE_LAYOUT_1 = 2,
    ABM_FILE_LAYOUT_2 = 3,
    ABM_FILE_INITIAL_0 = 9,
    ABM_FILE_INITIAL_1 = 10,
    ABM_FILE_INITIAL_2 = 11,
    ABM_FILE_OEF_TYPE_2 = 12,
    ABM_FILE_OEF_ENGLISH = 13,
    ABM_FILE_OEF_TYPE_2_ENGLISH = 14,
    ABM_MAP_MAGIC = 0x31
};

enum {
    ABM_TAG_UPPER_RIGHT, ABM_TAG_UPPER_LEFT, ABM_TAG_LOWER_LEFT, ABM_TAG_LOWER_RIGHT,
    ABM_TAG_SIDE_MASK = 3, ABM_TAG_SHIFTED = 4,
    ABM_TAG_LAST = ABM_TAG_SHIFTED | ABM_TAG_SIDE_MASK
};

enum {
    ABM_RANGE_GRID = 0x20,
    ABM_NODE_CAPACITY = 1024, /* runtime grid, smaller than the array in a save */
    ABM_LINK_CAPACITY = 1024,
    ABM_NO_NODE = 0xffff,
    ABM_UNREACHABLE = 0xffff,
    ABM_NO_PLAYER_MARKS = 0x1000,
    ABM_CURSOR = 7, /* follows the playable characters in AbmWork.points */
    ABM_POINT_COUNT = ABM_CURSOR + 1,
    ABM_ROW_HEIGHT = 20,
    ABM_COLUMN_WIDTH = 16,
    ABM_DMA_START = 0x100, /* GIF channel CHCR.STR */
    ABM_VIEW_FRAMES = 30,
    ABM_CELL_SIZE = 256,
    ABM_GRID_LEFT = -2560,
    ABM_GRID_TOP = -2336,
    ABM_SCREEN_X = 1792,
    ABM_SCREEN_Y = 1840,
    ABM_X16 = ABM_SCREEN_X << 4,
    ABM_Y16 = ABM_SCREEN_Y << 4
};

#endif
