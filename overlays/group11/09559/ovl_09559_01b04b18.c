/* Overlay 09559: rank 134 actor batch helpers (0x01B04B18..0x01B04E08). */
#include "scene_objects.h"

extern int D_01B0D260;
extern SceneActor D_01B0D2A0[3];
extern SceneActor D_01B0D510[];

int op_et_bindeff_draw_off(struct Chr *key);
int op_et_bindeff_draw_on(struct Chr *key);
int MsSetChrVisible(int, int);
int MsSetChrShadow(int, int);
float func_002E94A0(float y, float x);

void func_01B04B18(SceneActor *a0, int a1) {
    while (a1-- != 0) {
        if (a0->id != 0xFF) {
            op_et_bindeff_draw_off(a0->handle);
        }
    }
}

void func_01B04B80(SceneActor *a0, int a1) {
    while (a1-- != 0) {
        if (a0->id != 0xFF) {
            op_et_bindeff_draw_on(a0->handle);
        }
    }
}

void func_01B04BE8(int a0) {
    int i;
    for (i = 0; i < D_01B0D260; i++) {
        if (D_01B0D510[i].id != 0xFF) {
            MsSetChrVisible(D_01B0D510[i].id, a0);
        }
    }
}

void func_01B04C78(void) {
    int i;
    for (i = 0; i < D_01B0D260; i++) {
        MsSetChrShadow(D_01B0D510[i].id, 0);
    }
    for (i = 0; i < 3; i++) {
        MsSetChrShadow(D_01B0D2A0[i].id, 0);
    }
}

void func_01B04D18(void) {
    int i;
    for (i = 0; i < D_01B0D260; i++) {
        MsSetChrShadow(D_01B0D510[i].id, -1);
    }
    for (i = 0; i < 3; i++) {
        MsSetChrShadow(D_01B0D2A0[i].id, -1);
    }
}

u16 func_01B04DB8(float y, float x) {
    return (u16)(func_002E94A0(y, x) * 32768.0f / 3.1415927f);
}
