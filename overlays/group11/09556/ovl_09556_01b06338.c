#include "ego.h"

#include "ovl_resident.h"
typedef struct EgoMovMat {
    EgoClass *klass;           /* 0x00 (0) */
    struct EgoMovMat *p04;   /* 0x04 (4) */
    struct EgoMovMat *p08;   /* 0x08 (8) */
    struct EgoMovMat *p0C;   /* 0x0C (12) */
    struct EgoMovMat *p10;   /* 0x10 (16) */
    struct EgoMovMat *p14;   /* 0x14 (20) */
    u16 h18;                /* 0x18 (24) */
    u8 b1A;                 /* 0x1A (26) */
    u8 b1B;                 /* 0x1B (27) */
    u32 pad1C;
    u8 m20[0x40];           /* 0x20 (32) */
    u8 m60[0x50];           /* 0x60 (96) */
    float fB0;              /* 0xB0 (176) */
    float fB4;              /* 0xB4 (180) */
    float fB8;              /* 0xB8 (184) */
    float fBC;              /* 0xBC (188) */
    u8 padC0[0x20];
    u8 mE0[0x40];           /* 0xE0 (224) */
    float f120;             /* 0x120 (288) */
    float f124;             /* 0x124 (292) */
    float f128;             /* 0x128 (296) */
    void *p12C;             /* 0x12C (300) */
    u8 v130[0x10];          /* 0x130 (304) */
    s32 w140;               /* 0x140 (320) */
    s32 w144;               /* 0x144 (324) */
    void *p148;             /* 0x148 (328) */
    u8 b14C;                /* 0x14C (332) */
    u8 pad14D[3];
    float f150;             /* 0x150 (336) */
    s32 w154;               /* 0x154 (340) */
    s32 w158;               /* 0x158 (344) */
} EgoMovMat;

typedef struct {
    EgoMovMat *p0;   /* 0x00 */
    EgoMovMat *p4;   /* 0x04 */
    s32 w8;         /* 0x08 */
    s32 wC;         /* 0x0C */
    s32 w10;        /* 0x10 */
    s32 w14;        /* 0x14 */
} Msg6338;

extern u8 g_ego_unit_scale_vec[];
extern u8 g_root_rot[];
extern u8 g_root_mat[];
extern EgoClass g_ego_mov_mat_class; /* EgoMovMat */

void EgoMovMat_init(Msg6338 *msg)
{
    EgoMovMat *n = msg->p0;
    EgoMovMat *parent = msg->p4;
    void *m60;

    n->b1A = 0xFF;
    n->p10 = n;
    n->p0C = n;
    n->p14 = parent;
    n->b1B = 0;

    if (parent != 0) {
        n->p04 = parent;
        n->p08 = parent->p10;
        if (parent->p10 == parent) {
            parent->p0C = n;
        } else {
            parent->p10->p04 = n;
        }
        parent->p10 = n;
        parent->h18++;
    }

    {
        s32 w8;
        s32 wC;
        s32 w14;

        w8 = msg->w8;
        n->w158 = msg->w10;
        wC = msg->wC;
        n->b14C = 0;
        n->fB0 = 0.0f;
        w14 = msg->w14;
        n->fB8 = 0.0f;
        n->fBC = 0.0f;
        n->f128 = 0.0f;
        n->f124 = 0.0f;
        n->f120 = 0.0f;
        n->w140 = w8;
        n->p148 = g_root_rot;
        n->w144 = wC;
        n->p12C = g_root_mat;
        n->w154 = w14;
        n->f150 = 1.0f;
        n->fB4 = 1.0f;
    }

    m60 = n->m60;
    sceVu0UnitMatrix(m60);
    sceVu0CopyMatrix(n->mE0, m60);
    sceVu0CopyMatrix(n->m20, m60);
    sceVu0CopyVector(n->v130, g_ego_unit_scale_vec);

    msg->p0->klass = &g_ego_mov_mat_class;
}
