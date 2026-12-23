#include "common.h"

#include "ovl_resident.h"
typedef struct {
    u8 pad00[0x1CC];
    void *p1CC;      /* 0x1CC */
    u8 pad1D0[0x48];
    int w218;        /* 0x218 */
    u8 pad21C[0x24];
    float f240;      /* 0x240 */
    float f244;      /* 0x244 */
    u8 pad248[4];
    float f24C;      /* 0x24C */
    u8 pad250[0x30];
    float f280;      /* 0x280 */
    s16 h284;        /* 0x284 */
    u16 h286;        /* 0x286 */
    int w288;        /* 0x288 */
    float f28C;      /* 0x28C */
} Item0250;          /* 0x290 */

typedef struct {
    u8 pad00[0xC0];
    Item0250 items[1]; /* 0xC0 */
    u8 pad350[0x13D0];
    int count;       /* 0x1720 */
    float f1724;     /* 0x1724 */
    u8 pad1728[0x0C];
    u8 flags1734;    /* 0x1734 */
} Obj0250;

typedef struct {
    Obj0250 *obj;    /* 0x00 */
    float f04;       /* 0x04 */
    float f08;       /* 0x08 */
} Arg0250;

extern u8 g_root_mat[];
extern void EgoChr_get_btl_pos_thunk(void *);

void EgoTgts_start_fall(Arg0250 *a0)
{
    Obj0250 *s2 = a0->obj;
    Item0250 *it;
    int i;

    s2->flags1734 = (s2->flags1734 & ~2) | 4;
    it = s2->items;
    for (i = 0; i < s2->count; i++, it++) {
        void *m[4];
        int r = MsRnd();
        float f;

        m[0] = it;
        m[1] = &it->f240;
        EgoChr_get_btl_pos_thunk(m);
        it->f24C = 1.0f;
        f = frnd();
        it->f244 -= (f - 0.99f) * 300.0f + 100.0f;
        it->w218 += 0x8000;
        it->p1CC = g_root_mat;
        it->w288 = (1 - (r & 2)) * (r & 0xFFF);
        it->h284 = 0;
        it->f280 = a0->f04;
    }
    s2->f1724 = a0->f08;
}
