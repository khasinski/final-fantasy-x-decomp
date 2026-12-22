#include "common.h"
#include "ovl_resident.h"
#include "externs.h"

extern int g_state_0044;
extern int g_sym_0048;
extern int g_sym_004c;
extern u8 g_tick_0964;
extern int g_sym_0b80;
extern u8 g_sym_eb50[];
extern int g_sym_fbd0;
extern int g_sym_fbd4;
extern int g_sym_aca0;

extern int op_oef2_tex_clut_cue_check(int);
extern void func_001CDC58(int, int);
extern int func_001CDAF8(int);
extern void g_fn_dbe8(void *);
extern void g_fn_31f8(void *);

typedef struct {
    void *node;
    u8 flags;
    u8 tag;
    u8 pad06[10];
} MsgF678;

int func_01B0F678(void)
{
    MsgF678 m0;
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
        if (op_oef2_tex_clut_cue_check(2) == 0) {
            g_state_0044++;
            goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        return 0;
    case 2:
        if (op_oef2_sound_cue_check(2) != 0) {
            return 0;
        }
        func_001CDC58(g_sym_0b80, 1);
        g_state_0044++;
        goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 3:
        if (func_001CDAF8(g_sym_0b80) <= 0) {
            return 0;
        }
        g_state_0044++;
        break;
    }

    func_002B37A0();
    {
        int v4c = g_sym_004c;
        int vfbd0 = g_sym_fbd0;
        u32 t = g_tick_0964;
        g_PppCurrentHeapMgr = g_sym_eb50;
        g_sym_0048 = v4c;
        g_tick_0964 = t + 1;
        g_sym_aca0 = 0;
        g_sym_fbd4 = vfbd0;
    }
    m1[0] = g_sym_0f40;
    g_fn_dbe8(m1);
    m0.node = g_sym_0f90;
    m0.tag = g_tick_0964;
    g_fn_31f8(&m0);
    m0.node = g_sym_0fd0;
    m0.tag = g_tick_0964;
    g_fn_31f8(&m0);
    return 0;
}
