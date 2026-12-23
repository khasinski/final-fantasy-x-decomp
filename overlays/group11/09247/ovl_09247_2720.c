#include "p6_overlay.h"

#include "ovl_resident.h"
extern void *D_01B00848;
extern u8 D_01B009B0[];
extern u8 D_01B00A10[];
extern u8 D_01B00C34;

extern void func_01B0B2D8(void *);
extern int yiRectToOMD_maketex(void *mesh, float *min, float *max, int height, unsigned long frame, unsigned long scissor, float scale);

#include "externs.h"

typedef struct {
    u8 pad00[0x18];
    s32 state;
    u8 pad1C[0x34];
    EgoVec pos;
    u8 pad80[0x60];
    EgoStdMat mat;
} GroundOmd_09247;

static __inline__ void init_vec(EgoVec *obj, EgoNode *parent) {
    struct { EgoVec *obj; EgoNode *parent; } m;
    m.obj = obj;
    m.parent = parent;
    func_01B0A0C8(&m);
}

static __inline__ void init_mat(EgoStdMat *obj, EgoNode *ringParent, EgoStdMat *parent, EgoVec *pos, EgoIVec *rot, EgoVec *scl) {
    struct { EgoStdMat *obj; EgoNode *ringParent; EgoStdMat *parent; EgoVec *n0; EgoIVec *n1; EgoVec *n2; } m;
    m.obj = obj;
    m.ringParent = ringParent;
    m.parent = parent;
    m.n0 = pos;
    m.n1 = rot;
    m.n2 = scl;
    func_01B0B250(&m);
}

static __inline__ void set_mat_order(EgoStdMat *obj, u8 order) {
    struct { EgoStdMat *obj; u8 pad; u8 order; } m;
    m.obj = obj;
    m.order = order;
    func_01B0B2D8(&m);
}

void meteor_decal_init(GroundOmd_09247 *a0, EgoVec *a1, EgoIVec *a2) {
    float mat[16];
    float v0[4];
    float v1[4];
    u32 *tex;

    tex = op_oef2_a_get(D_01B00848, 2, 5);

    init_vec(&a0->pos, (EgoNode *)D_01B00C38);
    sceVu0ScaleVector(&a0->pos.v, &a1->v, 0.1f);
    a0->pos.v.w = 1.0f;

    init_mat(&a0->mat, (EgoNode *)D_01B00C38, (EgoStdMat *)D_01B00A10, &a0->pos, a2, (EgoVec *)D_01B009B0);
    set_mat_order(&a0->mat, D_01B00C34);

    v0[0] = -8.0f;
    v0[1] = 0.0f;
    v0[2] = -8.0f;
    v0[3] = 1.0f;

    v1[0] = 8.0f;
    v1[1] = 0.0f;
    v1[2] = 8.0f;
    v1[3] = 1.0f;

    sceVu0CopyMatrix(mat, a0->mat.mA0);
    sceVu0InversMatrix(mat, mat);

    yiRectToOMD(D_01B0F780, 0x40000, 0, 0, mat, v0, v1, 1);
    yiRectToOMD_maketex(
        D_01B0F780,
        v0,
        v1,
        0x80,
        ((*tex & 0x3FFF) >> 5) | 0x01020000,
        0x007F0000007F0000ULL,
        1.0f
    );

    a0->state = 0;
}
