#include "ego_init.h"

typedef struct {
    EgoTask *p00;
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

extern struct Oef2Hdr *D_01B00370;
extern int D_01B00378;
extern EgoIVec D_01B00500;
extern EgoStdMat D_01B00530;
extern EgoNode D_01B00758;
extern EgoNode D_01B00778;
extern EgoChr D_01B007A0;
extern EgoVec D_01B00840;
extern EgoSe D_01B02C60;
extern struct HeapMgr D_01B0DB50;
extern EgoPartRes *D_01B0DB7C;

extern void func_01B04A08(void *);
extern void EgoBonePos_init(void *);

static __inline__ void init_bonepos(EgoVec *obj, EgoNode *parent, Chr *chr, int bone) {
    struct { EgoVec *obj; EgoNode *parent; Chr *chr; int bone; } m;
    m.obj = obj; m.parent = parent; m.chr = chr; m.bone = bone;
    EgoBonePos_init(&m);
}
static __inline__ void set_chr_color(EgoChr *obj, float r, float g, float b, int frames) {
    struct { EgoChr *obj; float r; float g; float b; int frames; } m;
    m.obj = obj; m.r = r; m.g = g; m.b = b; m.frames = frames;
    func_01B04A08(&m);
}

void elemental_shift_scene_task(Task09386 *a0) {
    St09386 *st = (St09386 *)a0->p04;

again:
    switch (st->state) {
    case 0: {
        EgoVec *p840 = &D_01B00840;
        ego_chr_init(&D_01B007A0, &D_01B00758, D_01B00378, 0);
        init_bonepos(p840, &D_01B00758, D_01B007A0.chr, 1);
        st->state = 10;
    }
        /* fallthrough */
    case 10:
        ego_vec_init(&st->s80, &D_01B00758);
        st->s80.v.x = 1.0f;
        st->s80.v.y = 1.0f;
        st->s80.v.z = 1.0f;
        st->s80.v.w = 0.2f;
        ego_std_mat_init(&st->sB0, &D_01B00758, &D_01B00530, &D_01B00840, &D_01B00500, &st->s80);
        ego_part_init(&st->s200, &D_01B00778, &st->sB0, D_01B0DB7C, &D_01B0DB50, 0);
        ego_se_init(&D_01B02C60, &D_01B00758, &D_01B00530, &D_01B00840, D_01B00370, 0);
        ego_se_start(&D_01B02C60, 0);
        st->state = 30;
        goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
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
        ego_chr_detach(&D_01B007A0);
        ego_chr_restore(&D_01B007A0);
        ego_task_unlink(a0->p00);
        break;
    }

    st->timer++;
}
