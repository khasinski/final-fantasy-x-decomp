#ifndef FFX_MENU_WORK_ADDR_H
#define FFX_MENU_WORK_ADDR_H

/* File staging area, also used for the world map texture upload. */
#define TO_BUF_WORK_ADDR     0x800000
#define TO_BUF_WORK_SIZE     0x200000
#define TO_BUF_WORK          ((void *)TO_BUF_WORK_ADDR)

/* TkMenuStart clears the last 5 MiB. The first 13 blocks of 64 KiB hold the displaced
 * VRAM contents. The displayed picture follows in 13 strips of 48 KiB (PSMCT24). */
#define TK_VRAM_BACKUP_ADDR  0x1B00000
#define TK_FRAME_BACKUP_ADDR 0x1BD0000
#define TK_WORK_SIZE         0x500000

/* Fixed work memory of the menus, after the saved picture. The original has the
   addresses as numbers in the code; the names are guessed from the use. The include of the type is up to the user.
   TO_BUF_*: integer addresses, see to_menu_data.c. The packet areas belong to TOSetPktBuffAdrs. */
#define TO_BUF_MAIN_ADDR     0x1C80000 /* area of TOMenuGetMainWorkAdrs */
#define TO_BUF_MAIN_SIZE     0x100000
#define TO_BUF_SUB0_ADDR     0x1C80000 /* texture of the player faces */
#define TO_BUF_SUB0_SIZE     0x20000
#define TO_BUF_SUB1_ADDR     0x1CA0000 /* texture of the summon faces */
#define TO_BUF_SUB1_SIZE     0x20000
#define TO_BUF_SMALL_FACE_ADDR 0x1CC0000 /* texture of the small faces */

#define MENU_ATEL_WORK       ((u8 *)0x1D34B00)             /* event controller 6, see TOMenuAtelStart */
#define MENU_ATEL_SCRIPT     ((ScrBlobQ *)0x1D36B00)
#define MENU_ATEL_TEXT       ((AtelTextEntry *)0x1D3EB00)
#define MENU_SA_TASK_WORK    ((SaTaskGroup *)0x1D46B00)
#define MENU_SA_TASK_SIZE    0x8000
#define MENU_SA_TASK_END     0x1D4EB00                     /* returned by TkMenuGetSaTaskEnd, which has no known caller */
#define SYS_TBL_IMPORTANT    ((u16 *)0x1D56B00)            /* ids of the important items, 0x200 entries */
#define SYS_TBL2             ((u16 *)0x1D56F00)            /* numbers for the rows of SYS_TBL, 0x200 entries */
#define SYS_TBL              ((MenuListRow *)0x1D57300)    /* list of the open menu, 0x200 rows */

#define MENU_SAVE_FILE       ((SaveFile *)0x1D57B00)       /* image of a save file on the memory card */
#define MENU_SAVE_ICON_SYS   ((McIconSys *)0x1D5E000)      /* icon.sys */
#define MENU_SAVE_LIST       ((SaveSummary *)0x1D5E400)    /* heads of the files on the memory card */
#define MENU_SAVE_ICON       ((void *)0x1D60000)           /* icon file, g_TkMenuSaveIconSize bytes */

#define TO_BUF_PKT_TMP_ADDR  0x1D80000 /* packets of TOMenuOpenPktBuffTmp */
#define TO_BUF_PKT_TMP_SIZE  0x80000
#define TO_BUF_PKT_TMP_KICK  0x75300 /* byte offset that triggers a kick before the buffer fills */
#define TO_BUF_TK_MENU_ADDR  0x1E00000 /* work of the Sphere Grid, the shops and the tutorial, see TOMenuGetAbilitymapWorkAdrs */
#define TO_BUF_TK_MENU_SIZE  0x100000
#define TO_BUF_CMD_REC_ADDR  0x1F00000 /* packets, see TOMenuGetPacketBuffAdrs */
#define TO_BUF_CMD_REC_SIZE  0x100000
#define TO_BUF_CMD_REC_KICK  0xF0000

#endif
