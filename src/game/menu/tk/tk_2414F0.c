/* tu_267 0x2414f0-0x2416c0: low; ~Tk (config/tu_map.tsv) */
#include "common.h"
#include "ffx/menu_tk_ui_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/menu_tk_ext.h"
#include "ffx/particle_tables.h"
#include "ffx/tk_sprite.h"

void TkMenuSetDummyControlerFlag(int v) {
    D_0069A7EC = v;
}

int TkMenuGetDummyControlerFlag(void) {
    return D_0069A7EC;
}

int TkMenuGetDummyControler(void) {
    return D_0069A7D8[0];
}

int TkMenuGetDummyControlerR(void) {
    return D_0069A7D8[0];
}

int TkMenuGetDummyControlerT(void) {
    return D_0069A7D8[0];
}

int TOMenuGetDummyAnalogControler(int i) {
    switch (i) {
    case 2:
        return D_0069A7E0[0];
    case 3:
        return D_0069A7E0[2];
    case 0:
        return D_0069A7E8[0];
    case 1:
        return D_0069A7E8[2];
    }
    return 0x80;
}

void TkMenuSetDummyControlerPending(int v) {
    D_0069A7DC = v;
}

void TOMenuSetDummyAnalogControler(int i, u8 v) {
    switch (i) {
    case 2:
        D_0069A7E0[1] = v;
        break;
    case 3:
        D_0069A7E0[3] = v;
        break;
    case 0:
        D_0069A7E8[1] = v;
        break;
    case 1:
        D_0069A7E8[3] = v;
        break;
    }
}

void TkMenuSndUpdate(void) { TkSndUpdate(); }

void TkMenuFlushDummyControler(void) {
    D_0069A7D8[0] = D_0069A7D8[1];
    D_0069A7D8[1] = 0;
    D_0069A7E0[0] = D_0069A7E0[1];
    D_0069A7E0[1] = 0x80;
    D_0069A7E0[2] = D_0069A7E0[3];
    D_0069A7E0[3] = 0x80;
    D_0069A7E8[0] = D_0069A7E8[1];
    D_0069A7E8[1] = 0x80;
    D_0069A7E8[2] = D_0069A7E8[3];
    D_0069A7E8[3] = 0x80;
}

void TkMenuDraw(void) {
}

void TkMenuInitDummyControler(void) {
    D_0069A7D8[0] = 0;
    D_0069A7D8[1] = 0;
    D_0069A7EC = 0;
}
