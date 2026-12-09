#include "common.h"

typedef struct {
    u8 pad00[0x18];
    u32 state;      /* 0x18 */
    float f1C;      /* 0x1C */
    u8 pad20[0x14];
    s32 w34;        /* 0x34 */
    s32 w38;        /* 0x38 */
    s32 w3C;        /* 0x3C */
} ObjB778;

typedef struct {
    void *node;
    ObjB778 *obj;
} ArgB778;

typedef struct {
    u8 pad00[0x1C];
    s8 b1C;         /* 0x1C */
    u8 pad1D[3];
    float f20;      /* 0x20 */
    s32 w24;        /* 0x24 */
} Obj4280;

typedef struct {
    u8 pad00[0x20];
    float f20;      /* 0x20 */
    float f24;      /* 0x24 */
    float f28;      /* 0x28 */
    float f2C;      /* 0x2C */
    float f30;      /* 0x30 */
    float f34;      /* 0x34 */
    float f38;      /* 0x38 */
    float f3C;      /* 0x3C */
    u8 pad40[0x20];
    float f60;      /* 0x60 */
    float f64;      /* 0x64 */
    u8 pad68[0x08];
    void *p70;      /* 0x70 */
} Obj4330;

typedef struct {
    u8 pad00[0x130];
    s32 w130;       /* 0x130 */
} Obj43B0;

typedef struct {
    u8 pad00[0x20];
    float f20;      /* 0x20 */
    float f24;      /* 0x24 */
    float f28;      /* 0x28 */
    float f2C;      /* 0x2C */
    float f30;      /* 0x30 */
    float f34;      /* 0x34 */
    float f38;      /* 0x38 */
    s32 w3C;        /* 0x3C */
} Obj4A90;

typedef struct {
    u8 pad00[0x58];
    s32 w58;        /* 0x58 */
} Obj4AF0;

typedef struct {
    u8 pad00[0x30];
    float f30;      /* 0x30 */
    float f34;      /* 0x34 */
    float f38;      /* 0x38 */
    float f3C;      /* 0x3C */
} Obj4D70;

typedef struct {
    u8 pad00[0x20];
    float f20;      /* 0x20 */
    float f24;      /* 0x24 */
    float f28;      /* 0x28 */
    float f2C;      /* 0x2C */
} Obj5060;

typedef struct {
    u8 pad00[0x20];
    s32 w20;        /* 0x20 */
    s32 w24;        /* 0x24 */
    s32 w28;        /* 0x28 */
} Obj51E0;

typedef struct {
    u8 pad00[0x14C];
    s8 b14C;        /* 0x14C */
} Obj5B40;

typedef union {
    struct {
        void *p0;
        void *p4;
        void *p8;
        void *pC;
        void *p10;
        void *p14;
    } p;
    struct {
        void *p0;
        void *p4;
        s32 w8;
        u8 bC;
    } c1;
    struct {
        void *p0;
        u8 b4;
        u8 b5;
    } b;
    struct {
        u8 pad00[0x10];
        void *p0;
        void *p4;
        void *p8;
        void *pC;
        void *p10;
        void *p14;
    } m80;
    struct {
        u8 pad00[0x10];
        void *p0;
        u8 b4;
        u8 b5;
    } m80b;
    struct {
        u8 pad00[0x10];
        void *p0;
        float f4;
        float f8;
        float fC;
    } m80f;
    struct {
        u8 pad00[0x10];
        void *p0;
        void *p4;
        float f8;
        float fC;
    } m80pf;
    struct {
        u8 pad00[0x10];
        void *p0;
        float f4;
        s32 w8;
    } m80fw;
    struct {
        u8 pad00[0x10];
        void *p0;
        s32 w4;
        s32 w8;
        s32 wC;
    } m80w;
    float f[4];
} Msg70;

extern u8 D_01B00964;
extern s32 D_01B00B84;
extern u8 D_01B00B90;
extern u8 D_01B00CA0[];
extern u8 D_01B00CD0[];
extern u8 D_01B00D30[];
extern u8 D_01B00F90[];
extern u8 D_01B00FB0[];
extern Obj5060 D_01B00FF0;
extern u8 D_01B01020[];
extern Obj51E0 D_01B01050;
extern u8 D_01B01080[];
extern Obj4280 D_01B04280;
extern Obj4330 D_01B04330;
extern Obj43B0 D_01B043B0;
extern Obj4A90 D_01B04A90;
extern Obj4AF0 D_01B04AF0;
extern u8 D_01B04C80[];
extern Obj4D70 D_01B04D20;
extern Obj4D70 D_01B04D70;
extern Obj5060 D_01B05060;
extern Obj51E0 D_01B051E0;
extern u8 D_01B05600[];
extern Obj5B40 D_01B05B40;

extern void func_00110A88(s32, s32);
extern void func_001AF2E8(void *);
extern s32 func_001AF358(void);
extern void func_001B5810(s32, s32);
extern s32 func_001CE050(s32, s32);
extern u8 *func_001E4F58(s32, s32 *);
extern void func_002DCE08(void *, void *, void *);
extern void func_002DD020(void *, void *, void *);
extern void func_002DD0B0(void *, void *);

extern void func_01B10838(void *);
extern void func_01B10C80(void *);
extern void func_01B10CE8(void *);
extern void func_01B10D08(void *);
extern void func_01B10D28(void *);
extern void func_01B10D48(void *);
extern void func_01B10D68(void *);
extern void func_01B10D88(void *);
extern void func_01B10DA0(void *);
extern void func_01B10DB8(void *);
extern void func_01B10F48(void *);
extern void func_01B10F88(void *);
extern void func_01B10FB8(void *);
extern void func_01B11078(void *);
extern void func_01B110D8(void *);
extern void func_01B11120(void *);
extern void func_01B11168(void *);
extern void func_01B11278(void *);
extern void func_01B11280(void *);
extern void func_01B11878(void *);
extern void func_01B121D0(void *);
extern void func_01B12828(void *);
extern void func_01B12890(void *);
extern void func_01B12918(void *);
extern void func_01B12B70(void *);
extern void func_01B13648(void *);
extern void func_01B136B8(void *);
extern void func_01B138B0(void *);
extern void func_01B13AE0(void *);
extern void func_01B13E28(void *);
extern void func_01B13F08(void *);
extern void func_01B13F40(void *);
extern void func_01B13FB0(void *);
extern void func_01B14088(void *);
extern void func_01B17A08(void *);
extern void func_01B18468(void *);
extern void func_01B18B00(void *);
extern void func_01B197B8(void *);
extern void func_01B19840(void *);
extern void func_01B1D7E8(void *);

void ovl_09114_b778(ArgB778 *update)
{
    float mat00[16];
    float vec40[4];
    float vec50[4];
    s32 vec60[4];
    Msg70 m70;
    void *mA0;
    s32 cntA4;
    void *mA8;
    void *mAC;
    void *mB0;
    void *mB4;
    void *mB8;
/*PERM{*/
    Obj4D70 *p4d70 = &D_01B04D70;
    void *p4cd0 = (u8 *)p4d70 - 0xA0;
    u8 *p5600 = D_01B05600;
    /* DEBT(REG): Keep p4a90 in $16 for the value &D_01B04A90. */
    register Obj4A90 *p4a90 __asm__("$16") = &D_01B04A90;
    Obj5B40 *p5b40 = &D_01B05B40;
    Obj51E0 *p51e0 = &D_01B051E0;
    Obj4280 *p4280 = &D_01B04280;
    Obj5060 *p5060 = &D_01B05060;
    Obj4AF0 *p4af0 = &D_01B04AF0;
    Obj43B0 *p43b0 = &D_01B043B0;
    /* DEBT(REG): Keep p4330 in $18 for the value &D_01B04330. */
    register Obj4330 *p4330 __asm__("$18") = &D_01B04330;
    u8 *p4c80 = D_01B04C80;
    register ObjB778 *s6 __asm__("$22") = update->obj;
/*}PERM*/
    /* DEBT(ORDER): Keep p4a90 live across this point. */
    __asm__("" : "+r"(p4a90));
    /* DEBT(ORDER): Keep p4330 live across this point. */
    __asm__("" : "+r"(p4330));

    switch (s6->state) {
    case 0:
        s6->state++;
        break;
    case 1:
        break;

    case 150: {
        u8 *t18 = (u8 *)p5060 - 0x1B0;
        u8 *t17 = (u8 *)p51e0 - 0xC0;
        u8 *list;
        s32 i;
        m70.c1.p4 = D_01B00F90;
        m70.c1.w8 = D_01B00B90;
        m70.c1.p0 = p4af0;
        m70.c1.bC = 0;
        func_01B13FB0(&m70);
        func_001AF2E8(vec40);
        switch (func_001AF358()) {
        case 0x02350000:
        case 0x02360000:
            vec40[0] -= 40.0f;
            vec40[2] += 60.0f;
            break;
        case 0x02370000:
            vec40[2] -= 135.0f;
            break;
        case 0x02380000:
        case 0x018B0046:
            vec40[0] -= 40.0f;
            break;
        }
        m70.p.p4 = vec40;
        m70.p.p0 = p4af0;
        func_01B13AE0(&m70);
        m70.p.p4 = 0;
        m70.p.p0 = p4af0;
        func_01B13F08(&m70);
        m70.b.p0 = p4af0;
        m70.b.b5 = D_01B00964;
        func_01B14088(&m70);
        m70.p.p0 = t18;
        m70.p.p4 = D_01B00F90;
        func_01B17A08(&m70);
        m70.p.p4 = t18 + 0x20;
        m70.p.p0 = p4af0;
        func_01B13E28(&m70);
        ((Obj5060 *)t18)->f2C = 1.0f;
        m70.p.p0 = t17;
        m70.p.p4 = D_01B00F90;
        func_01B18B00(&m70);
        m70.p.p4 = t17 + 0x20;
        m70.p.p0 = p4af0;
        func_01B13F40(&m70);
        if (func_001AF358() == 0x02370000) {
            ((Obj51E0 *)t17)->w24 -= 0x4000;
        }
        m70.m80.pC = t18;
        m70.m80.p0 = p5600;
        m70.m80.p4 = D_01B00F90;
        m70.m80.p8 = D_01B00D30;
        m70.m80.p10 = t17;
        m70.m80.p14 = D_01B00CD0;
        func_01B197B8(&m70.m80.p0);
        m70.b.p0 = p5600;
        m70.b.b5 = D_01B00964;
        func_01B19840(&m70);
        m70.p.p4 = D_01B00F90;
        m70.p.p0 = &D_01B00FF0;
        func_01B17A08(&m70);
        D_01B00FF0.f20 = 0.0f;
        D_01B00FF0.f24 = 0.0f;
        D_01B00FF0.f28 = 0.0f;
        D_01B00FF0.f2C = 1.0f;
        m70.p.p0 = D_01B01020;
        m70.p.p4 = D_01B00F90;
        func_01B17A08(&m70);
        m70.p.p0 = p4af0;
        m70.p.p4 = D_01B01020 + 0x20;
        func_01B136B8(&m70);
        m70.p.p4 = D_01B00F90;
        m70.p.p0 = &D_01B01050;
        func_01B18B00(&m70);
        m70.p.pC = &D_01B00FF0;
        m70.p.p10 = &D_01B01050;
        D_01B01050.w20 = 0;
        D_01B01050.w24 = 0;
        D_01B01050.w28 = 0;
        m70.p.p14 = D_01B01020;
        m70.p.p0 = D_01B01080;
        m70.p.p4 = D_01B00F90;
        m70.p.p8 = p5600;
        func_01B197B8(&m70);
        m70.b.p0 = D_01B01080;
        m70.b.b5 = D_01B00964;
        func_01B19840(&m70);
        m70.p.p4 = D_01B01080;
        m70.p.p0 = p4af0;
        func_01B138B0(&m70);
        mA0 = p4af0;
        func_01B13648(&mA0);
        func_001CE050(D_01B00B90, 0xD8);
        func_00110A88(p4af0->w58, 0);
        m70.m80.p4 = D_01B00F90;
        m70.m80.p8 = p5600;
        m70.m80.p0 = &D_01B04D20;
        func_01B18468(&m70.m80.p0);
        D_01B04D20.f34 = -14.0f;
        m70.m80pf.p4 = D_01B00F90;
        m70.m80pf.f8 = 700.0f;
        m70.m80pf.p0 = &D_01B043B0;
        func_01B11168(&m70.m80.p0);
        m70.m80.p0 = &D_01B043B0;
        m70.m80.p4 = 0;
        func_01B10DA0(&m70.m80.p0);
        m70.m80.p4 = &D_01B04D20;
        m70.m80.p0 = &D_01B043B0;
        func_01B10CE8(&m70.m80.p0);
        m70.f[1] = -16.0f;
        m70.f[2] = -4.0f;
        m70.f[3] = 1.0f;
        m70.f[0] = 0.0f;
        func_002DCE08(&m70, D_01B05600 + 0xA0, &m70);
        m70.m80.p4 = &m70;
        m70.m80.p0 = &D_01B043B0;
        func_01B10D28(&m70.m80.p0);
        m70.m80.p4 = &m70;
        m70.f[0] = 10.0f;
        m70.m80.p0 = &D_01B043B0;
        m70.f[1] = 0.0f;
        m70.f[2] = 0.0f;
        func_01B10F88(&m70.m80.p0);
        if (func_001AF358() != 0x02370000) {
            list = func_001E4F58(0x10, &cntA4);
            for (i = 0; i < cntA4; i++, list++) {
                if (*list != D_01B00B90 && *list != D_01B00B84 && *list != 0xFF) {
                    func_001B5810(*list, 0);
                }
            }
        }
        s6->w38 = 0;
        s6->state++;
    }
    case 151:
        vec40[1] = -1.0f;
        vec40[2] = -50.0f;
        vec40[0] = 0.0f;
        vec40[3] = 1.0f;
        func_002DCE08(vec40, p5600 + 0xA0, vec40);
        m70.m80.p4 = vec40;
        m70.m80.p0 = p43b0;
        func_01B10D48(&m70.m80.p0);
        m70.m80f.p0 = p43b0;
        m70.m80f.f4 = 0.985f;
        func_01B10DA0(&m70.m80.p0);
        m70.m80.p0 = p4280;
        m70.m80.p4 = D_01B00FB0;
        func_01B10838(&m70.m80.p0);
        D_01B04280.f20 = 1.0f;
        D_01B04280.b1C = 0;
        D_01B04280.w24 = 0;
        m70.m80b.p0 = p43b0;
        m70.m80b.b5 = D_01B00964;
        func_01B11280(&m70.m80.p0);
        s6->w38 = 0;
        s6->state++;
        break;

    case 152: {
        s32 v = (s32)(((float)(70 - s6->w38) / 70.0f) * 110.0f);
        D_01B04280.b1C = (s8)v;
        if ((u8)v == 0) {
            s6->state++;
        }
        break;
    }
    case 153:
        break;

    case 160:
        s6->state = 161;
        s6->w38 = 0;
        break;

    case 161:
        if (s6->w38 >= 25) {
            m70.m80.p0 = p4a90;
            m70.m80.p4 = D_01B00FB0;
            func_01B12918(&m70.m80.p0);
            p4a90->f30 = 255.0f;
            p4a90->f2C = 128.0f;
            m70.m80fw.p0 = p4a90;
            m70.m80fw.f4 = 1.0f / 30.0f;
            p4a90->f28 = 255.0f;
            p4a90->f24 = 255.0f;
            p4a90->f20 = 255.0f;
            p4a90->f38 = 255.0f;
            p4a90->f34 = 255.0f;
            p4a90->w3C = 0;
            m70.m80fw.w8 = 1;
            func_01B12B70(&m70.m80.p0);
            vec40[0] = -45.0f;
            vec40[1] = -30.0f;
            vec40[2] = -43.0f;
            vec40[3] = 1.0f;
            func_002DCE08(vec40, (u8 *)p5b40 - 0x4A0, vec40);
            m70.m80.p4 = vec40;
            m70.m80.p0 = p43b0;
            func_01B10D48(&m70.m80.p0);
            m70.m80.p4 = 0;
            m70.m80.p0 = p43b0;
            func_01B10DA0(&m70.m80.p0);
            s6->state = 200;
        }
        break;

    case 162:
        break;

    case 200:
        m70.m80.p0 = p51e0;
        m70.m80.p4 = D_01B00F90;
        func_01B18B00(&m70.m80.p0);
        p51e0->w20 = 0;
        p51e0->w24 = 0x6000;
        p51e0->w28 = 0;
        m70.m80.p0 = p5060;
        m70.m80.p4 = D_01B00F90;
        func_01B17A08(&m70.m80.p0);
        m70.m80.pC = p5060;
        m70.m80.p8 = p5600;
        m70.m80.p10 = p51e0;
        m70.m80.p14 = D_01B00CD0;
        p5060->f20 = 0.0f;
        p5060->f24 = 0.0f;
        p5060->f28 = 0.0f;
        p5060->f2C = 1.0f;
        m70.m80.p0 = p5b40;
        m70.m80.p4 = D_01B00F90;
        func_01B197B8(&m70.m80.p0);
        m70.m80.p4 = D_01B00F90;
        p5b40->b14C = 2;
        m70.m80.p8 = p5b40;
        m70.m80.p0 = p4d70;
        func_01B18468(&m70.m80.p0);
        p4d70->f34 = -10.0f;
        p4d70->f38 = 120.0f;
        p4d70->f3C = 1.0f;
        m70.m80.p4 = p4d70;
        p4d70->f30 = 0.0f;
        m70.m80.p0 = p43b0;
        func_01B10D08(&m70.m80.p0);
        m70.m80.p4 = vec60;
        vec60[2] = 0xE000;
        vec60[0] = 0;
        vec40[0] = 0.0f;
        vec60[1] = 0;
        vec40[1] = 0.0f;
        vec40[2] = 0.98f;
        m70.m80.p0 = p43b0;
        m70.m80.p8 = vec40;
        m70.m80.pC = 0;
        func_01B10DB8(&m70.m80.p0);
        vec50[0] = 0.98f;
        vec40[0] = 160.0f;
        m70.m80.p0 = p43b0;
        m70.m80.p4 = vec40;
        m70.m80.p8 = vec50;
        vec40[1] = 0.0f;
        vec50[1] = 0.0f;
        m70.m80.pC = 0;
        func_01B10FB8(&m70.m80.p0);
        s6->f1C = 3.0f;
        s6->state++;
        break;

    case 201:
        p4d70->f38 -= s6->f1C;
        s6->f1C *= 0.975f;
        if (p4d70->f38 <= 23.0f) {
            p4d70->f38 = 23.0f;
            s6->state = 202;
        }
        break;

    case 202:
        break;

    case 180:
        s6->state = 181;
        break;

    case 181:
        break;

    case 410:
        m70.m80.p0 = p4330;
        m70.m80.p4 = D_01B00FB0;
        m70.m80.p8 = D_01B00CA0;
        m70.m80.pC = D_01B00D30;
        func_01B121D0(&m70.m80.p0);
        p4330->f30 = 128.0f;
        p4330->f3C = 90.0f;
        m70.m80pf.p0 = p4330;
        m70.m80pf.f8 = 0.1f;
        m70.m80pf.fC = 1.0f;
        p4330->f28 = 128.0f;
        p4330->f24 = 128.0f;
        p4330->f20 = 128.0f;
        p4330->f2C = 0.0f;
        p4330->f38 = 128.0f;
        p4330->f34 = 128.0f;
        p4330->f60 = 1.0f;
        p4330->f64 = 1.0f;
        m70.m80pf.p4 = 0;
        func_01B12890(&m70.m80.p0);
        s6->w38 = 0;
        s6->state++;
        break;

    case 411:
        if (s6->w38 >= 10) {
            vec40[0] = -200.0f;
            vec40[1] = -20.0f;
            vec50[1] = 0.98f;
            m70.m80.p8 = vec50;
            vec50[0] = 0.98f;
            m70.m80.p0 = p43b0;
            m70.m80.p4 = vec40;
            m70.m80.pC = 0;
            func_01B10FB8(&m70.m80.p0);
            vec60[2] = 0x2000;
            vec40[2] = 0.025f;
            m70.m80.p4 = vec60;
            m70.m80.p8 = vec40;
            m70.m80w.wC = 1;
            vec60[0] = 0;
            vec40[0] = 0.0f;
            vec60[1] = 0;
            vec40[1] = 0.0f;
            m70.m80.p0 = p43b0;
            func_01B10DB8(&m70.m80.p0);
            m70.m80.p4 = 0;
            m70.m80.p0 = p43b0;
            func_01B10DA0(&m70.m80.p0);
            s6->state++;
        }
        break;

    case 412:
        if (s6->w38 >= 25) {
            s6->w3C = 0x10;
            s6->state++;
            s6->f1C = 0.0f;
        }
    case 413:
        s6->f1C += 0.05f;
        if (p4d70->f38 < 30.0f) {
            p4d70->f38 += s6->f1C;
        }
        s6->w3C += 8;
        p51e0->w24 += s6->w3C;
        break;

    case 400:
        s6->state = 401;
        s6->w38 = 0;
    case 401:
        if (s6->w38 >= 4) {
            Msg70 *m = &m70;
            m70.m80pf.p0 = p4330;
            m->m80pf.f8 = 0.05f;
            m->m80pf.fC = 1.0f;
            p4330->f3C = 0.0f;
            m70.m80pf.p4 = 0;
            func_01B12890(&m->m80.p0);
            s6->state++;
        }
    case 402:
        s6->f1C += 0.05f;
        if (p4d70->f38 < 30.0f) {
            p4d70->f38 += s6->f1C;
        }
        s6->w3C += 8;
        if (p51e0->w20 >= -0x7FF) {
            p51e0->w20 -= s6->w3C;
        }
        if (p51e0->w24 < 0x5800) {
            p51e0->w24 += s6->w3C;
        }
        break;

    case 700: {
        u8 *mat56a0 = (u8 *)p5b40 - 0x4A0;
        D_01B04280.f20 = 1.0f;
        m70.m80w.w4 = 0;
        D_01B04280.b1C = 0;
        m70.m80w.p0 = p43b0;
        m70.m80w.w8 = 1;
        func_01B11120(&m70.m80.p0);
        m70.m80w.w4 = 1;
        m70.m80w.p0 = p43b0;
        m70.m80w.w8 = 0;
        func_01B11120(&m70.m80.p0);
        p43b0->w130 &= ~8;
        vec40[0] = 30.0f;
        vec40[1] = -9.0f;
        vec40[2] = -25.0f;
        vec40[3] = 0.0f;
        func_002DCE08(vec40, mat56a0, vec40);
        func_002DD020(vec40, (u8 *)p4d70 - 0xD0, vec40);
        m70.m80.p0 = p43b0;
        m70.m80.p4 = vec40;
        func_01B10D48(&m70.m80.p0);
        m70.m80.p4 = 0;
        m70.m80.p0 = p43b0;
        func_01B10DA0(&m70.m80.p0);
        m70.m80.p4 = 0;
        m70.m80.p0 = p43b0;
        func_01B10D08(&m70.m80.p0);
        m70.m80.p4 = 0;
        m70.m80.p0 = p43b0;
        func_01B10CE8(&m70.m80.p0);
        vec40[0] = 0.0f;
        vec40[1] = 2.5f;
        vec40[2] = 0.0f;
        vec40[3] = 0.0f;
        func_002DCE08(vec40, mat56a0, vec40);
        func_002DD020(vec40, (u8 *)p4d70 - 0x80, vec40);
        m70.m80.p0 = p43b0;
        m70.m80.p4 = vec40;
        func_01B10D68(&m70.m80.p0);
        vec40[0] = 60.0f;
        vec40[1] = -10.0f;
        m70.m80.p0 = p43b0;
        m70.m80.p4 = vec40;
        vec40[2] = 0.0f;
        func_01B10F88(&m70.m80.p0);
        s6->state++;
        break;
    }

    case 701:
        break;

    case 702:
        vec40[0] = 10.0f;
        vec40[2] = -70.0f;
        vec40[1] = 0.0f;
        vec40[3] = 0.0f;
        func_002DCE08(vec40, (u8 *)p5b40 - 0x4A0, vec40);
        func_002DD020(vec40, (u8 *)p4d70 - 0xD0, vec40);
        m70.m80.p0 = p43b0;
        m70.m80.p4 = vec40;
        func_01B10D48(&m70.m80.p0);
        m70.m80f.p0 = p43b0;
        m70.m80f.f4 = 0.95f;
        func_01B10DA0(&m70.m80.p0);
        m70.m80f.p0 = p43b0;
        m70.m80f.f4 = 400.0f;
        m70.m80f.f8 = 0.95f;
        m70.m80.pC = 0;
        func_01B110D8(&m70.m80.p0);
        s6->state++;
        break;

    case 703:
        break;

    case 704:
        s6->state = 705;
        break;

    case 705:
        break;

    case 170:
        vec40[0] = 0.0f;
        vec40[1] = -14.0f;
        vec40[2] = 0.0f;
        vec40[3] = 1.0f;
        func_002DCE08(vec40, (u8 *)p5b40 - 0x4A0, vec40);
        m70.m80pf.p4 = vec40;
        m70.m80pf.f8 = 0.01f;
        m70.m80pf.p0 = p43b0;
        func_01B11078(&m70.m80.p0);
        p5b40->b14C = 3;
        p5060->f24 = -14.0f;
        p5060->f28 = 0.0f;
        p4d70->f38 = 50.0f;
        p4d70->f3C = 1.0f;
        p5060->f20 = 0.0f;
        p51e0->w20 = 0x1400;
        p51e0->w24 = 0x1000;
        p51e0->w28 = 0;
        p4d70->f30 = 0.0f;
        p4d70->f34 = 0.0f;
        m70.m80.p0 = p43b0;
        m70.m80.p4 = 0;
        func_01B10DA0(&m70.m80.p0);
        m70.m80.p4 = p4d70;
        m70.m80.p0 = p43b0;
        func_01B10D08(&m70.m80.p0);
        m70.m80.p4 = vec40;
        vec40[0] = -2000.0f;
        vec40[1] = 0.0f;
        vec40[2] = 0.0f;
        m70.m80.p0 = p43b0;
        func_01B10F88(&m70.m80.p0);
        s6->f1C = -100.0f;
        s6->state++;
    case 171:
        s6->state++;
    case 172:
        m70.m80.p4 = vec40;
        p51e0->w24 += 0x60;
        vec40[0] = s6->f1C;
        m70.m80.p0 = p43b0;
        vec40[1] = 0.0f;
        vec40[2] = 0.0f;
        func_01B10F88(&m70.m80.p0);
        s6->f1C = (s6->f1C + 3.0f) - 1.0f;
        p4d70->f38 -= 0.45f;
        break;

    case 1000: {
        u8 *t18 = (u8 *)p4d70 - 0xC0;
        m70.m80w.w4 = 0;
        m70.m80w.p0 = p43b0;
        m70.m80w.w8 = 1;
        func_01B11120(&m70.m80.p0);
        m70.m80w.w4 = 1;
        m70.m80w.p0 = p43b0;
        m70.m80w.w8 = 0;
        func_01B11120(&m70.m80.p0);
        p43b0->w130 &= ~8;
        m70.m80.p0 = p43b0;
        m70.m80.p4 = 0;
        func_01B10CE8(&m70.m80.p0);
        func_002DCE08(vec40, (u8 *)p5b40 - 0x4A0, t18);
        m70.m80.p4 = 0;
        m70.m80.p0 = p43b0;
        func_01B10D88(&m70.m80.p0);
        m70.m80.p0 = p43b0;
        m70.m80.p4 = vec40;
        func_01B10D68(&m70.m80.p0);
        func_002DD0B0(&p5060->f20, t18);
        p51e0->w28 = 0;
        p4d70->f30 = 15.0f;
        p4d70->f34 = -7.5f;
        p4d70->f38 = -22.5f;
        p4d70->f3C = 1.0f;
        p51e0->w20 = 0;
        p51e0->w24 = 0;
        m70.m80.p0 = p43b0;
        m70.m80.p4 = 0;
        func_01B10DA0(&m70.m80.p0);
        m70.m80.p4 = p4d70;
        m70.m80.p0 = p43b0;
        func_01B10D08(&m70.m80.p0);
        m70.m80.p0 = p43b0;
        vec40[0] = 160.0f;
        m70.m80.p4 = vec40;
        vec40[1] = 0.0f;
        vec40[2] = 0.0f;
        func_01B10F88(&m70.m80.p0);
        s6->f1C = 0.05f;
        s6->w38 = 0;
        s6->state++;
        break;
    }

    case 1001:
        s6->state = 1002;
    case 1002:
        if (s6->w38 >= 10) {
            p4330->f2C = 0.0f;
            p4330->f3C = 80.0f;
            m70.m80pf.p0 = p4330;
            m70.m80pf.f8 = 0.05f;
            m70.m80pf.fC = 1.0f;
            m70.m80pf.p4 = 0;
            func_01B12890(&m70.m80.p0);
            s6->state++;
        }
    case 1003:
        s6->f1C += 1.0f;
        p4d70->f30 += 2.0f;
        p4d70->f34 += 1.5f;
        p4d70->f38 -= 2.5f;
        if (s6->w38 >= 30) {
            s6->state++;
        }
    case 1004:
        func_002DD0B0(vec40, p4c80 + 0x30);
        vec40[2] += 2.0f;
        vec40[1] -= s6->f1C;
        func_002DCE08(vec40, p5600 + 0xA0, vec40);
        m70.m80.p4 = vec40;
        m70.m80.p0 = p43b0;
        func_01B10D68(&m70.m80.p0);
        break;

    case 800:
        s6->state = 801;
        break;

    case 801:
        break;

    case 900:
        m70.m80pf.p0 = p4330;
        p4330->f3C = 0.0f;
        m70.m80pf.p4 = 0;
        m70.m80pf.f8 = 1.0f;
        m70.m80pf.fC = 1.0f;
        func_01B12890(&m70.m80.p0);
        vec40[0] = -2.0f;
        vec40[1] = -20.0f;
        vec40[2] = -70.0f;
        vec40[3] = 1.0f;
        func_002DCE08(vec40, (u8 *)p5b40 - 0x4A0, vec40);
        m70.m80pf.p0 = p43b0;
        m70.m80pf.f8 = 0.01f;
        m70.m80pf.p4 = vec40;
        func_01B11078(&m70.m80.p0);
        p5060->f28 = -70.0f;
        p5060->f20 = -7.0f;
        p5060->f24 = -10.0f;
        p51e0->w28 = 0;
        p4d70->f38 = 130.0f;
        p4d70->f3C = 1.0f;
        p51e0->w20 = 0;
        p51e0->w24 = 0;
        p4d70->f30 = 0.0f;
        p4d70->f34 = 0.0f;
        m70.m80.p0 = p43b0;
        m70.m80.p4 = 0;
        func_01B10DA0(&m70.m80.p0);
        m70.m80.p4 = p4d70;
        m70.m80.p0 = p43b0;
        func_01B10D08(&m70.m80.p0);
        m70.m80.p4 = vec40;
        m70.m80.p8 = vec50;
        vec40[0] = 0.0f;
        vec40[1] = 0.0f;
        vec50[0] = 0.0f;
        vec50[1] = 0.0f;
        m70.m80.p0 = p43b0;
        m70.m80.pC = 0;
        func_01B10FB8(&m70.m80.p0);
        m70.m80f.p0 = p43b0;
        m70.m80f.f4 = 400.0f;
        m70.m80.p8 = 0;
        m70.m80.pC = 0;
        func_01B110D8(&m70.m80.p0);
        s6->w38 = 0;
        s6->state++;
        break;

    case 901:
        p4d70->f38 -= 1.2f;
        if (s6->w38 >= 70) {
            vec40[0] = -12.0f;
            vec40[1] = -25.0f;
            vec40[2] = -70.0f;
            vec40[3] = 1.0f;
            func_002DCE08(vec40, (u8 *)p5b40 - 0x4A0, vec40);
            m70.m80pf.p4 = vec40;
            m70.m80pf.f8 = 0.01f;
            m70.m80pf.p0 = p43b0;
            func_01B11078(&m70.m80.p0);
            m70.m80f.f4 = 800.0f;
            p5060->f28 = -70.0f;
            p5060->f24 = -5.0f;
            p51e0->w24 = 0x4400;
            p4d70->f38 = 35.0f;
            p4d70->f3C = 1.0f;
            p5060->f20 = 0.0f;
            p51e0->w28 = 0;
            p51e0->w20 = 0;
            p4d70->f30 = 0.0f;
            p4d70->f34 = 0.0f;
            m70.m80.p0 = p43b0;
            m70.m80.p8 = 0;
            m70.m80.pC = 0;
            func_01B110D8(&m70.m80.p0);
            m70.m80w.p0 = p43b0;
            m70.m80w.w4 = -0x800;
            func_01B10F48(&m70.m80.p0);
            p4330->f3C = 80.0f;
            p4330->f64 = 0.95f;
            p4330->p70 = p4cd0;
            m70.m80pf.p0 = p4330;
            m70.m80pf.f8 = 1.0f / 45.0f;
            m70.m80pf.fC = 1.0f;
            p4330->f2C = 0.0f;
            p4330->f60 = 1.0f;
            m70.m80pf.p4 = 0;
            func_01B12890(&m70.m80.p0);
            s6->f1C = 0.0f;
            s6->w38 = 0;
            s6->state++;
        }
        break;

    case 902:
        p4d70->f38 += s6->f1C;
        s6->f1C += 0.1f;
        if (s6->w38 >= 20) {
            Msg70 *m = &m70;
            vec40[0] = -7.0f;
            vec40[1] = -40.0f;
            vec40[2] = -70.0f;
            vec40[3] = 1.0f;
            func_002DCE08(vec40, (u8 *)p5b40 - 0x4A0, vec40);
            m70.m80pf.p0 = p43b0;
            m->m80pf.p4 = vec40;
            m->m80pf.f8 = 1.0f;
            func_01B11078(&m->m80.p0);
            s6->state++;
        }
        break;

    case 903:
        if (s6->w38 >= 65) {
            vec40[0] = -7.0f;
            vec40[1] = -20.0f;
            vec40[2] = -70.0f;
            vec40[3] = 1.0f;
            func_002DCE08(vec40, (u8 *)p5b40 - 0x4A0, vec40);
            m70.m80pf.p0 = p43b0;
            m70.m80pf.p4 = vec40;
            m70.m80pf.f8 = 0.4f;
            func_01B11078(&m70.m80.p0);
            m70.m80pf.p0 = p4330;
            m70.m80pf.f8 = 0.05f;
            m70.m80pf.fC = 1.0f;
            p4330->f3C = 0.0f;
            m70.m80pf.p4 = 0;
            func_01B12890(&m70.m80.p0);
            s6->state++;
        }
        break;

    case 904:
        break;

    case 10000:
        mA8 = p4330;
        func_01B12828(&mA8);
        mAC = &D_01B04280;
        func_01B10C80(&mAC);
        mB0 = p43b0;
        func_01B11878(&mB0);
        mB4 = p43b0;
        func_01B11278(&mB4);
        mB8 = update->node;
        func_01B1D7E8(&mB8);
        break;
    }

    s6->w38++;
    s6->w34++;
}
