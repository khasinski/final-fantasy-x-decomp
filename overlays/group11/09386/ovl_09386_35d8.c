#include "p6_overlay.h"

typedef struct {
    EgoListItm *p00;
    void *p04;
} Task09386;

typedef struct {
    u8 pad00[0x18];
    unsigned int state;
    u8 pad1C[0x10];
    int timer;
    u8 pad30[0x50];
    EgoVec s80;         /* 0x80 */
    EgoStdMat sB0;      /* 0xB0 */
    EgoNdPart s200;     /* 0x200 */
} St09386;

typedef struct {
    u8 pad00[0x58];
    void *p58;
} Obj07A0;

extern void *D_01B00370;
extern void *D_01B00378;
extern EgoIVec D_01B00500;
extern EgoStdMat D_01B00530;
extern EgoNode D_01B00758;
extern EgoNode D_01B00778;
extern Obj07A0 D_01B007A0;
extern EgoVec D_01B00840;
extern EgoSe D_01B02C60;
extern struct HeapMgr D_01B0DB50;
extern EgoPartRes *D_01B0DB7C;

extern void func_01B04A08(void *);
extern void func_01B05178(void *);
extern void func_01B05218(void *);
extern void func_01B05320(void *);
extern void func_01B07F18(void *);
extern void EgoBonePos_init(void *);
extern void func_01B09650(void *);
extern void func_01B0AF08(void *);
extern void func_01B0AF40(void *);
extern void func_01B0B7B0(void *);
extern void EgoListItm_unlink(void *);

static __inline__ void init_chr(Obj07A0 *obj, EgoNode *parent, void *id, u8 flags) {
    struct { Obj07A0 *obj; EgoNode *parent; void *id; u8 flags; } m;
    m.obj = obj; m.parent = parent; m.id = id; m.flags = flags;
    func_01B05178(&m);
}
static __inline__ void init_bonepos(EgoVec *obj, EgoNode *parent, void *chr, int bone) {
    struct { EgoVec *obj; EgoNode *parent; void *chr; int bone; } m;
    m.obj = obj; m.parent = parent; m.chr = chr; m.bone = bone;
    EgoBonePos_init(&m);
}
static __inline__ void init_vec(EgoVec *obj, EgoNode *parent) {
    struct { EgoVec *obj; EgoNode *parent; } m;
    m.obj = obj; m.parent = parent;
    func_01B07F18(&m);
}
static __inline__ void init_mat(EgoStdMat *obj, EgoNode *ringParent, EgoStdMat *parent, EgoVec *pos, EgoIVec *rot, EgoVec *scl) {
    struct { EgoStdMat *obj; EgoNode *ringParent; EgoStdMat *parent; EgoVec *pos; EgoIVec *rot; EgoVec *scl; } m;
    m.obj = obj; m.ringParent = ringParent; m.parent = parent; m.pos = pos; m.rot = rot; m.scl = scl;
    func_01B09650(&m);
}
static __inline__ void init_part(EgoNdPart *obj, EgoNode *parent, EgoStdMat *transform, EgoPartRes *res, struct HeapMgr *heap, int idx) {
    EgoPartArg m;
    m.obj = obj; m.parent = parent; m.transform = transform; m.res = res; m.heap = heap; m.idx = idx;
    func_01B0B7B0(&m);
}
static __inline__ void init_se(EgoSe *obj, EgoNode *parent, EgoStdMat *frame, EgoVec *pos, void *res, int idx) {
    struct { EgoSe *obj; EgoNode *parent; EgoStdMat *frame; EgoVec *pos; void *res; int idx; } m;
    m.obj = obj; m.parent = parent; m.frame = frame; m.pos = pos; m.res = res; m.idx = idx;
    func_01B0AF40(&m);
}
static __inline__ void play_se(EgoSe *obj, int delay) {
    struct { EgoSe *obj; int delay; } m;
    m.obj = obj; m.delay = delay;
    func_01B0AF08(&m);
}
static __inline__ void set_chr_color(Obj07A0 *obj, float r, float g, float b, int frames) {
    struct { Obj07A0 *obj; float r; float g; float b; int frames; } m;
    m.obj = obj; m.r = r; m.g = g; m.b = b; m.frames = frames;
    func_01B04A08(&m);
}

void elemental_shift_scene_task(Task09386 *a0) {
    Obj07A0 *arg30;
    Obj07A0 *arg34;
    EgoListItm *arg38;
    St09386 *st = (St09386 *)a0->p04;

again:
    switch (st->state) {
    case 0: {
        EgoVec *p840 = &D_01B00840;
        init_chr(&D_01B007A0, &D_01B00758, D_01B00378, 0);
        init_bonepos(p840, &D_01B00758, D_01B007A0.p58, 1);
        st->state = 10;
    }
        /* fallthrough */
    case 10:
        init_vec(&st->s80, &D_01B00758);
        st->s80.v.x = 1.0f;
        st->s80.v.y = 1.0f;
        st->s80.v.z = 1.0f;
        st->s80.v.w = 0.2f;
        init_mat(&st->sB0, &D_01B00758, &D_01B00530, &D_01B00840, &D_01B00500, &st->s80);
        init_part(&st->s200, &D_01B00778, &st->sB0, D_01B0DB7C, &D_01B0DB50, 0);
        init_se(&D_01B02C60, &D_01B00758, &D_01B00530, &D_01B00840, D_01B00370, 0);
        play_se(&D_01B02C60, 0);
        st->state = 30;
        goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 30:
        set_chr_color(&D_01B007A0, 1.0f, 0.4f, 0.4f, 15);
        st->timer = 0;
        st->state++;
        break;
    case 31:
        if (st->timer >= 15) {
            set_chr_color(&D_01B007A0, 1.0f, 1.0f, 0.4f, 15);
            st->timer = 0;
            st->state++;
        }
        break;
    case 32:
        if (st->timer >= 15) {
            set_chr_color(&D_01B007A0, 0.4f, 1.0f, 0.4f, 15);
            st->timer = 0;
            st->state++;
        }
        break;
    case 33:
        if (st->timer >= 15) {
            set_chr_color(&D_01B007A0, 0.4f, 1.0f, 1.0f, 15);
            st->timer = 0;
            st->state++;
        }
        break;
    case 34:
        if (st->timer >= 15) {
            set_chr_color(&D_01B007A0, 0.4f, 0.4f, 1.0f, 15);
            st->timer = 0;
            st->state++;
        }
        break;
    case 35:
        if (st->timer >= 15) {
            set_chr_color(&D_01B007A0, 1.0f, 0.4f, 1.0f, 15);
            st->timer = 0;
            st->state++;
        }
        break;
    case 36:
        if (st->timer >= 15) {
            set_chr_color(&D_01B007A0, 1.0f, 1.0f, 1.0f, 15);
            st->state = 10000;
        }
        break;
    case 60:
        if (st->timer >= 0) {
            st->state = 61;
            st->timer = 0;
        }
        break;
    case 61:
        if (st->timer >= 200) {
            st->state = 10000;
        }
        break;
    case 10000:
        arg30 = &D_01B007A0;
        func_01B05320(&arg30);
        arg34 = &D_01B007A0;
        func_01B05218(&arg34);
        arg38 = a0->p00;
        EgoListItm_unlink(&arg38);
        break;
    }

    st->timer++;
}
