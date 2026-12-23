/* EE Battle-Effect Overlay: group 0x11, file 09361
 * .text: 0x01B02908..0x01B03378 (1 function, 2668B).
 */
#include "p6_overlay.h"

#include "ovl_resident.h"
typedef struct {
    u8 pad00[0x18];
    unsigned int state;     /* 0x18 */
    u8 pad1C[0x0C];
    int w28;                /* 0x28 */
    int frame;              /* 0x2C */
    int flags[8];           /* 0x30 */
} Ovl9361Ctx;

typedef struct {
    u8 pad00[0x20];
    u8 obj[0x54];           /* 0x20 */
    int p74;                /* 0x74 */
    u8 pad78[0x28];
} Ovl9361Item;

typedef struct {
    Ovl9361Item items[8];   /* 0x000 */
    u8 pad500[0x20];        /* 0x500 */
    int count;              /* 0x520 */
} Ovl9361B00;

typedef struct {
    u8 pad00[0x30];
    float f30;
    float f34;
    float f38;
    float f3C;
    u8 pad40[0x20];
    float f60;
    float f64;
    float f68;
    float f6C;
} Ovl9361Fade;


typedef struct {
    void *a0;
    void *a1;
} Msg2_09361_2908;

typedef struct {
    void *a0;
    int a1;
} Msg2I;

typedef struct {
    void *a0;
    void *a1;
    void *a2;
} Msg3_09361_2908;

typedef struct {
    void *a0;
    void *a1;
    float a2;
} Msg3F;

typedef struct {
    void *a0;
    void *a1;
    int a2;
    u8 a3;
} Msg4B_09361_2908;

typedef struct {
    void *a0;
    void *a1;
    float a2;
    float a3;
} Msg4F_09361_2908;

typedef struct {
    void *a0;
    void *a1;
    void *a2;
    void *a3;
    u8 a4;
} Msg5B;

typedef struct {
    void *a0;
    void *a1;
    void *a2;
    void *a3;
    void *a4;
    void *a5;
} Msg6_09361_2908;

typedef struct {
    void *a0;
    void *a1;
    void *a2;
    void *a3;
    void *a4;
    int a5;
} Msg6I_09361_2908;

extern void *D_01B004D8;
extern void *D_01B004DC;
extern int D_01B004E0;
extern u8 D_01B00600[];
extern u8 D_01B00630[];
extern u8 D_01B00690[];
extern u8 D_01B008B8[];
extern u8 D_01B008D8[];
extern Ovl9361B00 D_01B00900;
extern EgoIVec D_01B00E40;
extern EgoIVec D_01B00E70;
extern EgoIVec D_01B00EA0[2];
extern EgoIVec D_01B00F00[3];
extern u8 D_01B00F90[];
extern EgoVec D_01B01030[2];
extern EgoVec D_01B01090[2][2];
extern EgoVec D_01B01150[3];
extern EgoVec D_01B011E0[3];
extern EgoStdMat D_01B01270[4];
extern EgoStdMat D_01B017B0[3];
extern u8 D_01B01BA0[2][0x100];
extern u8 D_01B01DA0[3][0x100];
extern Ovl9361Fade D_01B020A0;
extern EgoSe D_01B02160;
extern EgoSe D_01B02198;
extern EgoSe D_01B021D0[2];
extern u8 D_01B0DEB0[];
extern void *D_01B0DEDC;

extern float sceVu0InnerProduct(float *, float *);

extern void EgoTgts_init(void *);
extern void func_01B04890(void *);
extern void func_01B04970(void *);
extern void func_01B04A18(void *);
extern void func_01B04AC0(void *);
extern void func_01B04C48(void *);
extern void func_01B04D60(void *);
extern void func_01B04D98(void *);
extern void func_01B04DD0(void *);
extern void func_01B04E70(void *);
extern void func_01B04F78(void *);
extern void func_01B07B70(void *);
extern void EgoBgVal_start_fade(void *);
extern void EgoBgVal_start_fade_with_threshold(void *);
extern void func_01B08828(void *);
extern void func_01B08CF8(void *);
extern void func_01B099B0(void *);
extern void func_01B0B268(void *);
extern void func_01B0B2A0(void *);
extern void func_01B0BB10(void *);
extern void EgoListItm_unlink(void *);

static __inline__ void call_3820(void *a0, void *a1, void *a2, void *a3, u8 a4) {
    Msg5B m;
    m.a1 = a1;
    m.a0 = a0;
    m.a2 = a2;
    m.a4 = a4;
    m.a3 = a3;
    EgoTgts_init(&m);
}

static __inline__ void call_4dd0(void *a0, void *a1, int a2, u8 a3) {
    Msg4B_09361_2908 m;
    m.a1 = a1;
    m.a2 = a2;
    m.a0 = a0;
    m.a3 = a3;
    func_01B04DD0(&m);
}

static __inline__ void call_7b70(void *a0, void *a1) {
    Msg2_09361_2908 m;
    m.a1 = a1;
    m.a0 = a0;
    func_01B07B70(&m);
}

static __inline__ void call_8828(void *a0, void *a1) {
    Msg2_09361_2908 m;
    m.a1 = a1;
    m.a0 = a0;
    func_01B08828(&m);
}

static __inline__ void call_8828_01(void *a0, void *a1) {
    Msg2_09361_2908 m;
    m.a0 = a0;
    m.a1 = a1;
    func_01B08828(&m);
}

static __inline__ void call_4c48_0(void *a0, void *a1) {
    Msg2_09361_2908 m;
    void *t1 = a1;
    do {} while (0);
    m.a0 = a0;
    m.a1 = t1;
    func_01B04C48(&m);
}

static __inline__ void call_4c48(void *a0, void *a1) {
    Msg2_09361_2908 m;
    m.a0 = a0;
    m.a1 = a1;
    func_01B04C48(&m);
}

static __inline__ void call_8cf8(void *a0, void *a1) {
    Msg2_09361_2908 m;
    m.a0 = a0;
    m.a1 = a1;
    func_01B08CF8(&m);
}

static __inline__ void call_4d60(void *a0, void *a1) {
    Msg2_09361_2908 m;
    void *t1 = a1;
    do {} while (0);
    m.a0 = a0;
    m.a1 = t1;
    func_01B04D60(&m);
}

static __inline__ void call_99b0_0(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5) {
    Msg6_09361_2908 m;
    Msg6_09361_2908 *a0r;
    m.a0 = a0;
    a0r = &m;
    __asm__("" : "+r"(a0r)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
    m.a1 = a1;
    m.a2 = a2;
    m.a3 = a3;
    m.a4 = a4;
    m.a5 = a5;
    func_01B099B0(a0r);
}

static __inline__ void call_99b0(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5) {
    Msg6_09361_2908 m;
    m.a0 = a0;
    m.a1 = a1;
    m.a2 = a2;
    m.a3 = a3;
    m.a4 = a4;
    m.a5 = a5;
    func_01B099B0(&m);
}

static __inline__ void call_7ca0(void *a0, void *a1, float a2) {
    Msg3F m;
    m.a0 = a0;
    m.a2 = a2;
    m.a1 = a1;
    EgoBgVal_start_fade(&m);
}

static __inline__ void call_4970(void *a0, int a1) {
    Msg2I m;
    m.a1 = a1;
    m.a0 = a0;
    func_01B04970(&m);
}

static __inline__ void call_4a18(void *a0, void *a1) {
    Msg2_09361_2908 m;
    void *t1 = a1;
    do {} while (0);
    m.a0 = a0;
    m.a1 = t1;
    func_01B04A18(&m);
}

static __inline__ void call_b2a0_10(void *a0, void *a1, void *a2, void *a3, void *a4, int a5) {
    Msg6I_09361_2908 m;
    register Msg6I_09361_2908 *mp __asm__("$16") = &m; /* DEBT(REG): pin to match ee-gcc register allocation */
    Msg6I_09361_2908 *a0r;
    mp->a1 = a1;
    a0r = mp;
    __asm__("" : "+r"(a0r) : "m"(m)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
    mp->a2 = a2;
    mp->a3 = a3;
    m.a0 = a0;
    m.a5 = a5;
    m.a4 = a4;
    func_01B0B2A0(a0r);
}

static __inline__ void call_b2a0(void *a0, void *a1, void *a2, void *a3, void *a4, int a5) {
    Msg6I_09361_2908 m;
    m.a1 = a1;
    m.a2 = a2;
    m.a3 = a3;
    m.a4 = a4;
    m.a0 = a0;
    m.a5 = a5;
    func_01B0B2A0(&m);
}

static __inline__ void call_b2a0_11(void *a0, void *a1, void *a2, void *a3, void *a4, int a5) {
    Msg6I_09361_2908 m;
    void *r4 = a4;
    void *r1 = a1;
    void *r3 = a3;
    void *r2;
    register Msg6I_09361_2908 *mp __asm__("$16"); /* DEBT(REG): pin to match ee-gcc register allocation */
    register int r5 __asm__("$6"); /* DEBT(REG): pin to match ee-gcc register allocation */
    __asm__("" : "+r"(r4) : : "$4", "$6"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
    r2 = a2;
    mp = &m;
    __asm__("" : "+r"(r3)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
    mp->a1 = r1;
    mp->a2 = r2;
    r5 = a5;
    __asm__("" : "+r"(r5) : "m"(mp->a1), "m"(mp->a2)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
    mp->a3 = r3;
    __asm__("" : "+r"(r4)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
    m.a4 = r4;
    mp->a5 = r5;
    m.a0 = a0;
    func_01B0B2A0(mp);
}

static __inline__ void call_b268(void *a0, int a1) {
    Msg2I m;
    m.a0 = a0;
    m.a1 = a1;
    func_01B0B268(&m);
}

static __inline__ void call_bb10(void *a0, void *a1, void *a2, void *a3, void *a4, int a5) {
    Msg6I_09361_2908 m;
    m.a0 = a0;
    m.a1 = a1;
    m.a2 = a2;
    m.a3 = a3;
    m.a4 = a4;
    m.a5 = a5;
    func_01B0BB10(&m);
}

static __inline__ void call_4d98(void *a0, void *a1, void *a2) {
    Msg3_09361_2908 m;
    m.a2 = a2;
    m.a0 = a0;
    m.a1 = a1;
    func_01B04D98(&m);
}

static __inline__ void call_4ac0(void *a0, void *a1) {
    Msg2_09361_2908 m;
    m.a1 = a1;
    m.a0 = a0;
    func_01B04AC0(&m);
}

static __inline__ void call_7d80(void *a0, void *a1, float a2, float a3) {
    Msg4F_09361_2908 m;
    m.a0 = a0;
    m.a2 = a2;
    m.a3 = a3;
    m.a1 = a1;
    EgoBgVal_start_fade_with_threshold(&m);
}

static __inline__ int call_4890(void *a0) {
    Msg2I m;
    m.a0 = a0;
    func_01B04890(&m);
    return m.a1;
}

static __inline__ void call_4f78(void *a0) {
    void *m = a0;
    func_01B04F78(&m);
}

static __inline__ void call_4e70(void *a0) {
    void *m = a0;
    func_01B04E70(&m);
}

static __inline__ void call_cb68(void *a0) {
    void *m = a0;
    EgoListItm_unlink(&m);
}

void cross_cleave_scene_task(void **arg)
{
    Ovl9361Ctx *ctx = (Ovl9361Ctx *)arg[1];
    Ovl9361B00 *b00 = &D_01B00900;
    EgoIVec *f00 = D_01B00F00;
    EgoVec *p1150 = D_01B01150;
    EgoVec *p11e0 = D_01B011E0;
    EgoStdMat *o17b0 = D_01B017B0;
    u8 (*p1da0)[0x100] = D_01B01DA0;
    float *mA0 = (float *)&D_01B01270[0].mA0[0];
    float v0[4];
    float v1[4];
    int i;

top:
    switch (ctx->state) {
    case 0: {
        float one = 1.0f;
        call_3820(&D_01B00900, D_01B008B8, D_01B004DC, 0, 1);
        call_4dd0(D_01B00F90, D_01B008B8, D_01B004E0, 0);
        call_7b70(&D_01B020A0, D_01B008D8);
        call_8828(&D_01B01030[1], D_01B008B8);
        call_4c48_0(D_01B00F90, &D_01B01030[1].v);
        D_01B01030[1].v.y -= 0.2f;
        D_01B01030[1].v.w = one;
        call_8cf8(&D_01B00E70, D_01B008B8);
        call_4d60(D_01B00F90, &D_01B00E70.v);
        call_99b0_0(&D_01B01270[1], D_01B008B8, D_01B00690, &D_01B01030[1], &D_01B00E70, D_01B00630);
        D_01B020A0.f60 = D_01B020A0.f34 = D_01B020A0.f38 = D_01B020A0.f64 = D_01B020A0.f68 = 0.5f;
        D_01B020A0.f30 = 0.5f;
        D_01B020A0.f3C = D_01B020A0.f6C = one;
        call_7ca0(&D_01B020A0, 0, 0.03f);
        ctx->state = 10;
        break;
    }

    case 10: {
        EgoSe *se10;
        call_4970(D_01B00F90, 0xB2);
        se10 = &D_01B02160;
        call_8828_01(&D_01B01030[0], D_01B008B8);
        call_4a18(D_01B00F90, &D_01B01030[0].v);
        {
            void *p4d8 = D_01B004D8;
            u8 *p690 = D_01B00690;
            D_01B01030[0].v.w = 1.0f;
            __asm__("" : "+r"(p690) : "r"(&D_01B01030[0])); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            do {} while (0);
            call_b2a0_10(se10, D_01B008B8, p690, &D_01B01030[0], p4d8, 0);
        }
        call_b268(se10, 0);
        ctx->frame = 0;
        ctx->state++;
        break;
    }

    case 11:
        if (ctx->frame < 190) {
            break;
        }
        call_b2a0_11(&D_01B02198, D_01B008B8, D_01B00690, D_01B00600, D_01B004D8, 1);
        call_b268(&D_01B02198, 0);
        ctx->state++;
        break;

    case 12:
        if (ctx->frame < 200) {
            break;
        }
        {
            u8 (*p1ba0)[0x100] = D_01B01BA0;
            EgoStdMat *o1510 = &D_01B01270[2];
            EgoVec (*p1090)[2] = D_01B01090;
            EgoIVec *r = D_01B00EA0;
            for (i = 0; i < 2; i++) {
                EgoSe *se;
                call_8828(&p1090[0][i], D_01B008B8);
                p1090[0][i].v.x = 50.0f - (float)i * 100.0f;
                p1090[0][i].v.y = -5.0f;
                p1090[0][i].v.z = -50.0f;
                p1090[0][i].v.w = 1.0f;
                call_8828(&p1090[1][i], D_01B008B8);
                p1090[1][i].v.x = 1.0f;
                p1090[1][i].v.y = 1.0f;
                p1090[1][i].v.z = -1.0f;
                p1090[1][i].v.w = 0.15f;
                call_8cf8(&r[i], D_01B008B8);
                r[i].v.x = 0;
                r[i].v.y = 0x4000;
                r[i].v.z = 0;
                call_99b0(&o1510[i], D_01B008B8, &D_01B01270[1], &p1090[0][i], &r[i], &p1090[1][i]);
                o1510[i].order = 1;
                call_bb10(p1ba0[i], D_01B008D8, &o1510[i], D_01B0DEDC, D_01B0DEB0, 1);
                se = &D_01B021D0[i];
                call_b2a0(se, D_01B008B8, &o1510[i], D_01B00600, D_01B004D8, 2);
                call_b268(se, 0);
            }
            r[0].v.y += 0x2000;
            r[1].v.y -= 0x2000;
            for (i = 0; i < b00->count; i++) {
                ctx->flags[i] = 1;
            }
        }
        call_8cf8(&D_01B00E40, D_01B008B8);
        D_01B00E40.v.x = 0;
        D_01B00E40.v.y = 0;
        D_01B00E40.v.z = 0;
        call_99b0(&D_01B01270[0], D_01B008B8, &D_01B01270[1], D_01B00600, &D_01B00E40, D_01B00630);
        D_01B01270[0].order = 1;
        ctx->frame = 0;
        ctx->state++;
        break;

    case 13:
        if (ctx->frame < 10) {
            break;
        }
        ctx->w28 = 0;
        ctx->state++;
        ctx->frame = 0;
        break;

    case 14: {
        int any_alive = 0;
        {
            Ovl9361B00 *b14 = b00;
            register int cnt14 __asm__("$3") = b14->count; /* DEBT(REG): pin to match ee-gcc register allocation */
            i = 0;
            if (cnt14 > 0) {
                do {
                    call_4c48(b00->items[i].obj, v0);
                    sceVu0SubVector(v0, v0, (float *)&D_01B01030[1].v);
                    sceVu0Normalize(v0, v0);
                    sceVu0Normalize(v1, mA0);
                    if (ctx->flags[i] != 0) {
                        if (sceVu0InnerProduct(v0, v1) <= -0.9f) {
                            call_8cf8(&f00[i], D_01B008B8);
                            call_4d98(b00->items[i].obj, &f00[i].v, &D_01B01030[1].v);
                            f00[i].v.y -= 0x2000;
                            call_8828(&p1150[i], D_01B008B8);
                            call_4ac0(b00->items[i].obj, &p1150[i].v);
                            p1150[i].v.w = 1.0f;
                            call_8828_01(&p11e0[i], D_01B008B8);
                            p11e0[i].v.x = 1.0f;
                            p11e0[i].v.y = 1.0f;
                            p11e0[i].v.z = 1.0f;
                            p11e0[i].v.w = 0.1f;
                            call_99b0(&o17b0[i], D_01B008B8, D_01B00690, &p1150[i], &f00[i], &p11e0[i]);
                            o17b0[i].order = 1;
                            call_bb10(p1da0[i], D_01B008D8, &o17b0[i], D_01B0DEDC, D_01B0DEB0, 0);
                            MsSetDamage(D_01B004E0, b00->items[i].p74, 0);
                            ctx->flags[i] = 0;
                        }
                    }
                    any_alive |= ctx->flags[i];
                    i++;
                } while (i < b00->count);
            }
        }
        if (any_alive == 0 || ctx->frame >= 30) {
            D_01B020A0.f68 = 1.0f;
            D_01B020A0.f64 = 1.0f;
            D_01B020A0.f60 = 1.0f;
            D_01B020A0.f38 = 1.0f;
            D_01B020A0.f34 = 1.0f;
            D_01B020A0.f30 = 1.0f;
            call_7d80(&D_01B020A0, 0, 0.02f, 1.0f);
            ctx->state++;
        }
        {
            u8 *h = (u8 *)0x01B00000;
            EgoIVec *p;
            __asm__("" : "+r"(h)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            p = (EgoIVec *)(h + 0x0E40);
            p->v.y -= 0x1000;
        }
        break;
    }

    case 15:
        if (call_4890(D_01B00F90) != 0) {
            ctx->state = 10000;
            goto top; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        break;

    case 10000:
        call_4f78(D_01B00F90);
        call_4e70(D_01B00F90);
        call_cb68(arg[0]);
        break;
    }

    ctx->frame++;
}
