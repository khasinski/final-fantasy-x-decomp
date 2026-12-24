#include "common.h"

#include "vector_ops.h"
#include "ovl_resident.h"
typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec4;

typedef struct {
    u8 pad00[0x60];
    float f60;
    float f64;
    float f68;
    float f6C;
    s16 h70;
    s16 h72;
    s16 h74;
    s16 h76;
    u8 pad78[0x08];
    float m80[16];
    float fC0;
    float fC4;
    u8 padC8[0x08];
    Vec4 vD0;
    u8 padE0[0x24];
    void *p104;
    u8 pad108[0x10];
    int w118;
    u8 pad11C[0x04];
    int w120;
    u8 pad124[0x02];
    u8 b126;
    u8 pad127[0x09];
} SubObj_09437_2918;

typedef struct {
    u8 pad00[0x5F0];
    SubObj_09437_2918 s5F0;    /* 0x5F0 */
    u8 pad720[0x130];
    SubObj_09437_2918 s850;    /* 0x850 */
    u8 pad980[0x11D0];
    u8 f1B50[0x40]; /* 0x1B50 */
    Vec4 v1B90;     /* 0x1B90 */
    Vec4 v1BA0;     /* 0x1BA0 */
    u8 f1BB0[0x30]; /* 0x1BB0 */
    Vec4 v1BE0;     /* 0x1BE0 */
    Vec4 v1BF0;     /* 0x1BF0 */
    Vec4 v1C00;     /* 0x1C00 */
    Vec4 v1C10;     /* 0x1C10 */
    Vec4 v1C20;     /* 0x1C20 */
    Vec4 v1C30;     /* 0x1C30 */
    Vec4 v1C40;     /* 0x1C40 */
    u8 pad1C50[0x2C0];
    float f1F10;    /* 0x1F10 */
    int w1F14;      /* 0x1F14 */
    int w1F18;      /* 0x1F18 */
    int w1F1C;      /* 0x1F1C */
    int w1F20;      /* 0x1F20 */
} Ovl09494Work_09437_2918;

extern Ovl09494Work_09437_2918 *g_scene_work;

extern void Ch_SetDirF(int, float);

extern int effect_target_get_handle(int);
extern void effect_target_set_pos(int, void *);
extern void effect_target_set_org_mtx(int, void *);

void func_01B028B8(SubObj_09437_2918 *o);
void func_01B02A88(SubObj_09437_2918 *o);

void blitz_ace_ball_clear_mtx(void)
{
    effect_target_set_org_mtx(1, 0);
}

void blitz_ace_place_partner(void)
{
    Ovl09494Work_09437_2918 *w = g_scene_work;
    float a;
    float b;
    int h;

    effect_target_set_pos(2, &w->v1C10);
    a = w->f1F10 + 2.3561945f;
    if (a > 3.1415927f) {
        a -= 6.2831855f;
    } else if (a < -3.1415927f) {
        a += 6.2831855f;
    }
    h = effect_target_get_handle(2);
    b = 4.712389f - a;
    if (b > 3.1415927f) {
        b -= 6.2831855f;
    } else if (b < -3.1415927f) {
        b += 6.2831855f;
    }
    Ch_SetDirF(h, b);
}
