#include "common.h"
#include "ovl_resident.h"

extern int g_state_0044;
extern int g_sym_0048;
extern int g_sym_004c;
extern u8 g_tick_0cfc;
extern int g_sym_0908;
extern u8 g_sym_0cd0[];
extern u8 g_sym_0d20[];
extern u8 g_sym_0d60[];
extern u8 g_sym_b6f0[];
extern void *g_PppCurrentHeapMgr;

extern int op_oef2_tex_clut_cue_check(int);
extern void func_001CDC58(int, int);
extern void g_fn_a790(void *);
extern void g_fn_0330(void *);

typedef struct {
    void *node;
    u8 flags;
    u8 tag;
    u8 pad06[10];
} MsgCF58;

int func_01B0CF58(void)
{
    MsgCF58 m0;
    void *m1[4];

loop:
    switch (g_state_0044) {
    case 0:
        if (op_et_cue_busy_check(2) == 0) {
            g_state_0044++;
            goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        return 0;
    case 1:
        if (op_oef2_tex_clut_cue_check(2) != 0) {
            return 0;
        }
        g_state_0044++;
        goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 2:
        if (op_oef2_sound_cue_check(2) != 0) {
            return 0;
        }
        func_001CDC58(g_sym_0908, 0);
        g_state_0044 = 4;
        break;
    }

    if (g_state_0044 < 4) {
        return 0;
    }

    func_002B37A0();
    g_PppCurrentHeapMgr = g_sym_b6f0;
    g_sym_0048 = g_sym_004c;
    g_tick_0cfc++;
    m1[0] = g_sym_0cd0;
    g_fn_a790(m1);
    m0.node = g_sym_0d20;
    m0.tag = g_tick_0cfc;
    g_fn_0330(&m0);
    m0.node = g_sym_0d60;
    m0.tag = g_tick_0cfc;
    g_fn_0330(&m0);
    return 0;
}
