/* Overlay 09559: rank 141 debug error display and pause loop (0x01B01768..0x01B019A8). */
#include "common.h"

#include "shared/battle/resident_api.h"
typedef struct DBuff {
    u8 pad0[0x100];
    unsigned long clear0;
    u8 pad108[0xE8];
    unsigned long clear1;
    u8 pad1F8[0x38];
} DBuff;

extern char *g_error_status_names[];
extern int g_debug_paused;
extern char g_msg_ka_error_trap[];
extern char g_msg_error_status[];
extern char g_msg_file[];
extern char g_msg_line[];
extern char g_msg_exit_shikaku_sankaku[];

void sceGsSetDefDBuff(DBuff *, short, short, short, short, short, short);
void func_002B42E0(int);
void op_num_xy_set(int, int);
void op_num(const char *, ...);
int sprintf(char *, const char *, ...);
void func_002B4340(void);
int TkSyncV(int);
int sceGsSwapDBuff(DBuff *, int);
void effect_controller_poll_history(void);
u16 scene_pad_get_held(int);
u16 scene_pad_get_trigger(int);
u16 TkGetControlerTrigHist(int, int, int);
u16 TkGetControlerReptHist(int, int, int);

void effect_debug_error_screen(int error, int file, int line) {
    DBuff db;
    char str[256];
    int frame = 0;

    sceGsSetDefDBuff(&db, 0, 0x200, 0x1A0, 3, 0x31, 1);
    db.clear1 = 0x3F80000080000000ULL;
    db.clear0 = 0x3F80000080000000ULL;

    while (1) {
        sceGsSyncPath(0, 0);
        TkSyncV(1);
        FlushCache(0);
        sceGsSwapDBuff(&db, frame);
        frame ^= 1;
        effect_controller_poll_history();
        if ((scene_pad_get_held(0) & 0x80) && (scene_pad_get_trigger(0) & 0x10)) {
            break;
        }
        func_002B42E0(1);
        op_num_xy_set(2, 2);
        op_num(g_msg_ka_error_trap);
        op_num_xy_set(2, 4);
        sprintf(str, g_msg_error_status, g_error_status_names[error]);
        op_num(str);
        op_num_xy_set(2, 6);
        sprintf(str, g_msg_file, file);
        op_num(str);
        op_num(g_msg_line, line);
        op_num(g_msg_exit_shikaku_sankaku);
        func_002B4340();
    }
}

void effect_debug_pause_step(void) {
    if (scene_pad_get_trigger(0) & 0x80) {
        g_debug_paused = !g_debug_paused;
    }
    while (g_debug_paused != 0 && !(TkGetControlerReptHist(0, 0, 0) & 0x10)) {
        TkSyncV(1);
        if (TkGetControlerTrigHist(0, 0, 0) & 0x80) {
            g_debug_paused = 0;
        }
    }
}
