/* Overlay 09559: rank 141 debug error display and pause loop (0x01B01768..0x01B019A8). */
#include "common.h"

#include "ovl_resident.h"
typedef struct DBuff {
    u8 pad0[0x100];
    unsigned long clear0;
    u8 pad108[0xE8];
    unsigned long clear1;
    u8 pad1F8[0x38];
} DBuff;

extern char *D_01B00048[];
extern int D_01B000DC;
extern char D_01B0B450[];
extern char D_01B0B460[];
extern char D_01B0B478[];
extern char D_01B0B488[];
extern char D_01B0B498[];

void sceGsSetDefDBuff(DBuff *, short, short, short, short, short, short);
void func_002B42E0(int);
void op_num_xy_set(int, int);
void op_num(const char *, ...);
int func_002F0008(char *, const char *, ...);
void func_002B4340(void);
int TkSyncV(int);
int sceGsSwapDBuff(DBuff *, int);
void effect_controller_poll_history(void);
int func_01B023D8(int);
int func_01B02408(int);
u16 TkGetControlerTrigHist(int, int, int);
u16 TkGetControlerReptHist(int, int, int);

void effect_debug_error_screen(int a0, int a1, int a2) {
    DBuff db;
    char str[256];
    int frame = 0;

    sceGsSetDefDBuff(&db, 0, 0x200, 0x1A0, 3, 0x31, 1);
    db.clear1 = 0x3F80000080000000ULL;
    db.clear0 = 0x3F80000080000000ULL;

    while (1) {
        func_002DA610(0, 0);
        TkSyncV(1);
        FlushCache(0);
        sceGsSwapDBuff(&db, frame);
        frame ^= 1;
        effect_controller_poll_history();
        if ((func_01B023D8(0) & 0x80) && (func_01B02408(0) & 0x10)) {
            break;
        }
        func_002B42E0(1);
        op_num_xy_set(2, 2);
        op_num(D_01B0B450);
        op_num_xy_set(2, 4);
        func_002F0008(str, D_01B0B460, D_01B00048[a0]);
        op_num(str);
        op_num_xy_set(2, 6);
        func_002F0008(str, D_01B0B478, a1);
        op_num(str);
        op_num(D_01B0B488, a2);
        op_num(D_01B0B498);
        func_002B4340();
    }
}

void effect_debug_pause_step(void) {
    if (func_01B02408(0) & 0x80) {
        D_01B000DC = !D_01B000DC;
    }
    while (D_01B000DC != 0 && !(TkGetControlerReptHist(0, 0, 0) & 0x10)) {
        TkSyncV(1);
        if (TkGetControlerTrigHist(0, 0, 0) & 0x80) {
            D_01B000DC = 0;
        }
    }
}
