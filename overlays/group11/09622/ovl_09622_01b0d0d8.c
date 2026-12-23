#include "ego.h"
#include "ovl_resident.h"

typedef struct EgoChrOvr {
    EgoClass *klass;           /* 0x00 */
    struct EgoChrOvr *prev;  /* 0x04 */
    struct EgoChrOvr *next;  /* 0x08 */
    struct EgoChrOvr *tail;  /* 0x0C */
    struct EgoChrOvr *head;  /* 0x10 */
    struct EgoChrOvr *parent;/* 0x14 */
    u16 count;              /* 0x18 */
    u8 flag1A;              /* 0x1A */
    u8 flag1B;              /* 0x1B */
    u8 pad1C[4];
    u8 mat20[0x48];         /* 0x20 */
    void *f68;              /* 0x68 */
    void *f6C;              /* 0x6C */
    void *f70;              /* 0x70 */
    int f74;                /* 0x74 */
    u32 f78;                /* 0x78 */
    float f7C;              /* 0x7C */
    int f80;                /* 0x80 */
    u8 pad84[0x14];
    int f98;                /* 0x98 */
    int f9C;                /* 0x9C */
    u8 padA0[4];
    u16 fA4;                /* 0xA4 */
    u16 fA6;                /* 0xA6 */
    u16 fA8;                /* 0xA8 */
    u16 fAA;                /* 0xAA */
} EgoChrOvr;

typedef struct ArgD0D8 {
    EgoChrOvr *node;
    EgoChrOvr *parent;
    void *f8;
    void *fC;
    void *f10;
} ArgD0D8;

extern EgoClass D_01B0A770; /* EgoChrOvr */

void EgoChrOvr_init(ArgD0D8 *a0)
{
    EgoChrOvr *s0 = a0->node;
    EgoChrOvr *parent = a0->parent;

    s0->klass = &D_01B0A770;
    s0->flag1A = 0xFF;
    s0->head = s0;
    s0->tail = s0;
    s0->parent = parent;
    s0->flag1B = 0;
    if (parent != 0) {
        s0->prev = parent;
        s0->next = parent->head;
        if (parent->head == parent) {
            parent->tail = s0;
        } else {
            parent->head->prev = s0;
        }
        parent->head = s0;
        parent->count += 1;
    }

    sceVu0UnitMatrix(s0->mat20);
    {
        void *p10 = a0->f10;
        void *p8 = a0->f8;
        void *pC = a0->fC;
        s0->f70 = p10;
        s0->fA4 = 2;
        s0->f68 = p8;
        s0->f6C = pC;
        s0->fAA = 1;
        s0->f78 = 0x80808080;
        s0->f7C = 20000.0f;
        s0->f74 = 0;
        s0->f80 = 0;
        s0->f98 = 0;
        s0->f9C = 0;
        s0->fA6 = 0;
    }
}
