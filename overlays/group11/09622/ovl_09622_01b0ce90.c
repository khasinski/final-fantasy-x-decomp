#include "ffx/model_work.h"
#include "common.h"

#include "ovl_resident.h"
typedef struct {
    u8 pad00[0x58];
    void *p58;
} ChrCE90;

typedef struct {
    u32 w0;
    u32 w4;
} Sub70_CE90;

typedef struct {
    u8 pad00[0x68];
    ChrCE90 *p68;     /* 0x68 */
    u8 pad6C[0x04];   /* 0x6C */
    Sub70_CE90 *p70;  /* 0x70 */
    void *p74;        /* 0x74 */
    u8 pad78[0x04];   /* 0x78 */
    float f7C;        /* 0x7C */
    float f80;        /* 0x80 */
    float f84;        /* 0x84 */
    float f88;        /* 0x88 */
    u8 pad8C[0x18];   /* 0x8C */
    u16 fA4;          /* 0xA4 */
} NodeCE90;

typedef struct {
    NodeCE90 *node;
    float f04;
    float f08;
    float f0C;
    float f10;
} MsgCEA8;

typedef struct {
    NodeCE90 *node; /* 0x00 */
    void *p04;      /* 0x04 */
    int f08;        /* 0x08 */
    u8 pad0C[0x08]; /* 0x0C */
    int f14;        /* 0x14 */
    void *work;        /* 0x18 */
    int f1C;        /* 0x1C */
} MsgCEE0;

struct Chr;
struct Chr;

void EgoChrOvr_mark_done(NodeCE90 **a0)
{
    (*a0)->fA4 |= 0x10;
}

void EgoChrOvr_set_fade_range(MsgCEA8 *a0)
{
    NodeCE90 *n = a0->node;

    n->f80 = a0->f04;
    n->fA4 |= 4;
    n->f7C = a0->f08;
    n->f84 = a0->f0C;
    n->f88 = a0->f10;
}

int EgoChrOvr_build_mdc(MsgCEE0 *a0)
{
    NodeCE90 *s2 = a0->node;
    void *s1 = s2->p68->p58;
    int v1 = op_mdc_size_get(s1, a0->f14, 0);

    if (a0->f08 < v1) {
        return;
    }

    a0->f08 = v1;
    s2->p74 = a0->p04;
    Ch_TextureSetImageBase(s1, -1, s2->p70->w0 & 0x3FFF);
    Ch_TextureSetClutBase(s1, -1, (s2->p70->w4 >> 5) & 0x3FFF);
    if (a0->f1C != 0) {
        op_mdc_all_make_delhide(a0->p04, s1, a0->f14, a0->work);
    } else {
        op_mdc_all_make(a0->p04, s1, a0->f14, a0->work);
    }
    Ch_TextureSetImageBase(s1, -1, -1);
    return Ch_TextureSetClutBase(s1, -1, -1);
}
