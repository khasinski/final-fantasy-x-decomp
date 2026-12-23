#include "common.h"

#include "ovl_resident.h"

extern void total_annihilation_bolt_start(void *, float, void *, void *, int, int, void *, int, void *);
extern void func_01B261F0(void *);
extern void func_01B26240(void *);
extern void func_01B26338(void *);
extern void func_01B28D10(void *);
extern void func_01B28DB8(void *);
extern void func_01B2CCC8(void *);
extern void EgoListItm_unlink(void *);

#include "../../types/Targets.h"
#include "externs.h"

typedef struct {
    u8 pad[0x18];
    u32 state;
    int wait;
    int remaining;
    int sequence;
    int flag28;
    void *source;
    Targets *targets;
    u8 pad34[0x0C];
    struct {
        u8 prefix[0x18];
        u32 state;
        u8 tail[0xC64];
    } slots[8];             /* 0x0040 .. 0x6440 */
    u8 rot[2][0x30];        /* 0x6440 */
    u8 base[0x30];          /* 0x64A0 */
    u8 scale[2][0x30];      /* 0x64D0 */
    u8 pos[2][0x30];        /* 0x6530 */
    u8 target_pos[3][0x30]; /* 0x6590 */
    u8 matrix[2][0x150];    /* 0x6620 */
    u8 basis[0x150];        /* 0x68C0 */
    struct {
        u8 prefix[0xE8];
        u32 state;
        u8 tail[0x14];
    } model[2];             /* 0x6A10 */
    u8 target_mat[3][0x50]; /* 0x6C10 */
} EmitterA910;

typedef struct {
    void *node;
    EmitterA910 *obj;
} EventA910;

void total_annihilation_bolt_volley_task(EventA910 *ctx)
{
    register int prod __asm__("$2"); /* DEBT(REG): pin to match ee-gcc register allocation */
    float point[4];
    void *msg[4];
    void *c0, *c1, *c2, *c3, *c4, *c5, *c6, *c7, *c8;
    void *c9, *c10, *c11, *c12, *c13, *c14, *c15, *c16, *c17;
    EventA910 *event = ctx;
    register EmitterA910 *obj __asm__("$20") = event->obj; /* DEBT(REG): pin to match ee-gcc register allocation */
    int i;
    register int side __asm__("$16"); /* DEBT(REG): pin to match ee-gcc register allocation */
    int rnd;
    int target;
    float strength;

again:
    switch (obj->state) {
    case 0:
        if (obj->wait > 0)
            break;
        obj->state = 10;
        goto again; /* DEBT(GOTO): state-machine redispatch; structured loop or fallthrough likely original */
    case 10: {
        void **m;
        int stride48;
        int stride80;
        u8 *tpl;
        for (i = 0; i < obj->targets->count; i++) {
            u8 *p48;
            u8 *p80;
            m = msg;
            stride48 = 0x30;
            tpl = D_01B00B08;
            m[1] = tpl;
            stride80 = 0x50;
            __asm__("" : "+r"(stride80)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            msg[0] = (i * stride48 + (u8 *)obj) + 0x6590;
            func_01B261F0(m);

            __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            /* DEBT(ORDER): (i * 0xA0 + (u8 *)obj->targets) delays lw past barrier and flips addu operands */
            msg[0] = (u8 *)(sptr)(i * 0xA0) + (sptr)obj->targets + 0x20;
            __asm__("" : "+r"(stride48)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            msg[1] = (i * stride48 + (u8 *)obj) + 0x65B0;
            func_01B224C0(m);

            __asm__("" : "+r"(stride48)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            m[1] = tpl;
            msg[3] = 0;
            p48 = i * stride48 + (u8 *)obj;
            *(float *)(p48 + 0x65BC) = 1.0f;
            {
                u8 *tpos = p48 + 0x6590;
                msg[0] = (i * stride80 + (u8 *)obj) + 0x6C10;
                msg[2] = tpos;
            }
            EgoThTgt_init(m);

            __asm__("" : "+r"(stride80)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            p80 = i * stride80 + (u8 *)obj;
            *(float *)(p80 + 0x6C40) = 50.0f;
            *(float *)(p80 + 0x6C48) = 10.0f;
            *(float *)(p80 + 0x6C44) = 0.0f;
        }
        obj->flag28 = 1;
        obj->remaining = 56;
        obj->state++;
        obj->wait = 0;
    }
    /* fall through */
    case 11:
        if (obj->wait > 0)
            break;
        i = obj->sequence % 8;
        if (obj->slots[i].state != 0x2000)
            break;
        side = i & 1;
        rnd = MsRnd();
        if (obj->flag28 != 0 && obj->remaining < 21) {
            strength = 1.5f;
            target = obj->targets->count / 2;
        } else {
            target = rnd % obj->targets->count;
            strength = (frnd() + 0.2f) - 0.99f;
        }
        point[0] = 0.0f;
        point[1] = frnd() * 300.0f + -250.0f;
        point[2] = 0.0f;
        point[3] = 1.0f;
        {
            register int m336 __asm__("$5") = 0x150; /* DEBT(REG): pin to match ee-gcc register allocation */
            prod = side * m336;
            sceVu0ApplyMatrix(point, (prod + (u8 *)obj) + 0x66C0, point);
        }
        total_annihilation_bolt_start(&obj->slots[i], strength, point, obj->target_mat[target],
                      rnd & 0x3FFF, side * 2 - 1, obj->targets->entry[target].node,
                      (obj->flag28 != 0 && obj->remaining < 21), obj->targets);
        __asm__("" : : "r"(side)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        if (obj->flag28 != 0 && obj->remaining < 21) {
            obj->flag28 = 0;
        }
        obj->sequence++;
        if (obj->remaining <= 0) {
            obj->state = 10000;
            goto again; /* DEBT(GOTO): state-machine redispatch; structured loop or fallthrough likely original */
        }
        obj->wait = MsRnd() % 6 + 2;
        break;
    case 10000: {
        register u8 *cursor __asm__("$4"); /* DEBT(REG): pin to match ee-gcc register allocation */
        int word;
        side = 4;
        cursor = (u8 *)&obj->model[0].state;
        for (i = 1; i >= 0; i--) {
            word = *(u32 *)cursor;
            prod = side & 4;
            side = prod & word;
            cursor += sizeof(obj->model[0]);
        }
        if (side) {
            side = 0x2000;
            cursor = (u8 *)&obj->slots[0].state;
            for (i = 7; i >= 0; i--) {
                word = *(u32 *)cursor;
                prod = side & 0x2000;
                side = prod & word;
                cursor += sizeof(obj->slots[0]);
            }
            if (side) {
                i = 0;
                if (0 < obj->targets->count) {
                    do {
                        int s48 = 0x30;
                        int s80;
                        c0 = (i * s48 + (u8 *)obj) + 0x6590;
                        s80 = 0x50;
                        __asm__("" : "+r"(s80)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                        func_01B26338(&c0);
                        __asm__("" : "+r"(s48)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                        c1 = (i * s48 + (u8 *)obj) + 0x6590;
                        func_01B26240(&c1);
                        __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                        c2 = (i * s80 + (u8 *)obj) + 0x6C10;
                        func_01B20D88(&c2);
                        __asm__("" : "+r"(s80)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                        c3 = (i * s80 + (u8 *)obj) + 0x6C10;
                        func_01B20C38(&c3);
                        i++;
                    } while (i < obj->targets->count);
                    i = 0;
                }
                {
                    void **p4 = &c4;
                    void **p5 = &c5;
                    void **p6 = &c6;
                    void **p7 = &c7;
                    void **p8 = &c8;
                    void **p9 = &c9;
                    void **p10 = &c10;
                    void **p11 = &c11;
                    u8 *base_p = obj->base;
                    void **p12 = &c12;
                    void **p13 = &c13;
                    u8 *basis_p = obj->basis;
                    u8 *mat;
                    u8 *rot;
                    u8 *scl;
                    u8 *pos;
                    __asm__("" : "+r"(obj)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    mat = (u8 *)obj + 0x6620;
                    rot = (u8 *)obj + 0x6440;
                    scl = (u8 *)obj + 0x64D0;
                    pos = (u8 *)obj + 0x6530;
                    do {
                        __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                        c4 = pos;
                        func_01B26338(p4);
                        c5 = pos;
                        func_01B26240(p5);
                        pos += 0x30;
                        c6 = scl;
                        func_01B26338(p6);
                        c7 = scl;
                        func_01B26240(p7);
                        scl += 0x30;
                        c8 = rot;
                        func_01B27968(p8);
                        c9 = rot;
                        func_01B278C0(p9);
                        rot += 0x30;
                        c10 = mat;
                        func_01B28DB8(p10);
                        c11 = mat;
                        func_01B28D10(p11);
                        mat += 0x150;
                        i++;
                    } while (i < 2);
                    c12 = base_p;
                    func_01B27968(p12);
                    c13 = base_p;
                    func_01B278C0(p13);
                    c14 = basis_p;
                    func_01B28DB8(&c14);
                    c15 = basis_p;
                    func_01B28D10(&c15);
                }
                c16 = event->node;
                EgoListItm_unlink(&c16);
                c17 = event->node;
                func_01B2CCC8(&c17);
                obj->state = 20000;
            }
        }
        break;
    }
    }

    obj->wait--;
    obj->remaining--;
}
