#include "common.h"

typedef struct {
    u8 pad00[0x18];
    u32 state;      /* 0x18 */
    u8 pad1C[4];
    float f20;      /* 0x20 */
    float f24;      /* 0x24 */
    u8 pad28[4];
    s32 w2C;        /* 0x2C */
    s32 w30;        /* 0x30 */
} ObjD258;

typedef struct {
    void *node;
    ObjD258 *obj;
} ArgD258;

typedef struct {
    u8 pad00[0x20];
    float f20;
    float f24;
    float f28;
    float f2C;
} ObjVec20;

typedef struct {
    u8 pad00[0x20];
    s32 w20;
    s32 w24;
    s32 w28;
} ObjRot20;

typedef struct {
    u8 pad00[0x30];
    float f30;
    float f34;
    float f38;
} ObjPos30;

typedef struct {
    u8 pad00[0x20];
    float f20;
    float f24;
    float f28;
    float f2C;
    float f30;
    float f34;
    float f38;
    float f3C;
    u8 pad40[0x20];
    float f60;
    float f64;
    float f68;
    float f6C;
} ObjColor;

typedef struct {
    u8 pad00[0x58];
    s32 w58;
    u8 pad5C[0x10];
    s32 w6C;
} ObjChr;

typedef struct {
    u8 pad00[0x140];
    void *p140;
    ObjVec20 *p144;
    void *p148;
    s8 b14C;
} ObjNode;

typedef struct {
    u8 pad00[0x150];
    s32 w150;
    s32 w154;
} Obj4810;

typedef union {
    struct {
        void *p0;
        void *p4;
        void *p8;
        void *pC;
        void *p10;
        void *p14;
        void *p18;
    } p;
    struct {
        void *p0;
        void *p4;
        void *p8;
        void *pC;
        s32 w10;
        s32 w14;
    } pw;
    struct {
        void *p0;
        void *p4;
        void *p8;
        s32 wC;
        void *p10;
        s32 w14;
    } pwp;
    struct {
        void *p0;
        void *p4;
        void *p8;
        u16 hC;
        u16 hE;
        void *p10;
        void *p14;
    } h;
    struct {
        void *p0;
        s32 w4;
        s32 w8;
    } w;
    struct {
        void *p0;
        s32 w4;
        void *p8;
    } wp;
    struct {
        void *p0;
        float f4;
        s32 w8;
    } fw;
    struct {
        void *p0;
        void *p4;
        float f8;
        float fC;
    } pf;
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
    } m70;
    struct {
        u8 pad00[0x10];
        void *p0;
        void *p4;
        void *p8;
        void *pC;
        s32 w10;
        void *p14;
    } m70w;
    struct {
        u8 pad00[0x10];
        void *p0;
        void *p4;
        s32 w8;
        u8 bC;
    } m70c;
    struct {
        u8 pad00[0x10];
        void *p0;
        s32 w4;
    } m70w1;
    struct {
        u8 pad00[0x10];
        void *p0;
        u8 b4;
    } m70b;
} Msg60;

extern s32 D_01B00044;
extern s32 D_01B00960;
extern u8 D_01B00964;
extern u8 D_01B00970[];
extern u8 D_01B009C0[];
extern s32 D_01B00B78[];
extern s32 D_01B00B84;
extern u8 D_01B00B90;
extern u8 D_01B00CA0[];
extern u8 D_01B00CC0[];
extern u8 D_01B00CD0[];
extern u8 D_01B00D00[];
extern u8 D_01B00D30[];
extern u8 D_01B00F70[];
extern u8 D_01B00FB0[];
extern ObjVec20 D_01B00FF0;
extern u8 D_01B011D0[];
extern ObjColor D_01B042B0;
extern u8 D_01B044F0[];
extern u8 D_01B04510[];
extern u8 D_01B04570[];
extern u8 D_01B04610[];
extern u8 D_01B04630[];
extern u8 D_01B04650[];
extern float D_01B04694;
extern Obj4810 D_01B046B0;
extern Obj4810 D_01B04810;
extern ObjColor D_01B04970;
extern ObjColor D_01B04A30;
extern ObjChr D_01B04AF0;
extern ObjChr D_01B04B90;
extern ObjPos30 D_01B04C30;
extern ObjPos30 D_01B04C80;
extern ObjPos30 D_01B04CD0;
extern u8 D_01B04DC0[];
extern ObjVec20 D_01B04DF0;
extern ObjVec20 D_01B04E20;
extern ObjVec20 D_01B04EE0;
extern ObjVec20 D_01B04F10;
extern ObjVec20 D_01B04F40;
extern ObjVec20 D_01B04F70;
extern ObjRot20 D_01B05120;
extern ObjRot20 D_01B05150;
extern ObjRot20 D_01B05180;
extern ObjRot20 D_01B051B0;
extern ObjNode D_01B05210;
extern ObjNode D_01B05360;
extern ObjNode D_01B054B0;
extern u8 D_01B05600[];
extern u8 D_01B05750[];
extern ObjNode D_01B058A0;
extern ObjNode D_01B059F0;
extern u8 D_01B05C90[];
extern ObjNode D_01B06080;
extern u8 D_01B061D0[];
extern u8 D_01B062D0[];
extern u8 D_01B063D0[];
extern u8 D_01B064D0[];
extern u8 D_01B065D0[];
extern u8 D_01B066D0[];
extern u8 D_01B068D0[];
extern u8 D_01B069D0[];
extern u8 D_01B06AD0[];
extern u8 D_01B0AB50[];
extern u8 D_01B0AB88[];
extern u8 D_01B0ABC0[];
extern u8 D_01B0ABF8[];
extern u8 D_01B0AC30[];
extern u8 D_01B0AC68[];
extern s32 D_01B0ACC0;
extern u8 D_01B1EB50[];
extern s32 D_01B1EB7C;

extern void func_00110A88(s32, s32);
extern void func_0014D3F0(s32, s32, void *);
extern void *func_001B4EA8(s32, s32);
extern s32 func_001CE050(s32, s32);
extern s32 func_001CE1A8(s32);
extern void func_00282060(void *, s32, s32);
extern void func_00298F38(s32);
extern void *func_002B49A0(s32, s32, s32);
extern void func_002D02E8(s32, s32, s32, s32);
extern s32 func_002D0570(s32);
extern void func_002DCE08(void *, void *, void *);
extern void func_002DD0B0(void *, void *);
extern void func_002DD0C0(void *, void *);

extern void func_01B0F810(void *);
extern void func_01B0F878(void *);
extern void func_01B0F960(void *);
extern void func_01B0FEF8(void *);
extern void func_01B119D8(void *);
extern void func_01B11A98(void *);
extern void func_01B11C78(void *);
extern void func_01B11CE0(void *);
extern void func_01B11F30(void *);
extern void func_01B121B0(void *);
extern void func_01B121D0(void *);
extern void func_01B12258(void *);
extern void func_01B12828(void *);
extern void func_01B12890(void *);
extern void func_01B12918(void *);
extern void func_01B12B20(void *);
extern void func_01B12B70(void *);
extern void func_01B13648(void *);
extern void func_01B136B8(void *);
extern void func_01B13728(void *);
extern void func_01B137D0(void *);
extern void func_01B13808(void *);
extern void func_01B138B0(void *);
extern void func_01B13AA8(void *);
extern void func_01B13AE0(void *);
extern void func_01B13B50(void *);
extern void func_01B13BF8(void *);
extern void func_01B13CA0(void *);
extern void func_01B13D80(void *);
extern void func_01B13E28(void *);
extern void func_01B13FB0(void *);
extern void func_01B14050(void *);
extern void func_01B14158(void *);
extern void func_01B16D50(void *);
extern void func_01B16E80(void *);
extern void func_01B16F60(void *);
extern void func_01B17A08(void *);
extern void func_01B17ED8(void *);
extern void func_01B18468(void *);
extern void func_01B18B00(void *);
extern void func_01B197B8(void *);
extern void func_01B19840(void *);
extern void func_01B1B070(void *);
extern void func_01B1BEE8(void *);
extern void func_01B1BF20(void *);
extern void func_01B1C6B0(void *);
extern void func_01B1C6E8(void *);
extern void func_01B1C790(void *);
extern void func_01B1C7E0(void *);
extern void func_01B1C8E8(void *);
extern void func_01B1D7E8(void *);

void ovl_09114_d258(ArgD258 *update)
{
    float mat00[16];
    float vec40[4];
    float vec50[4];
    Msg60 m60;
    void *m90;
    void *m94;
    void *m98;
    void *m9C;
    void *mA0;
    void *mA4;
    void *mA8;
    void *mAC;
    void *mB0;
    void *mB4;
    void *mB8;
    void *mBC;
    void *mC0;
    void *mC4;
    void *mC8;
    void *mCC;
    void *mD0;
    void *mD4;
    void *mD8;
    void *mDC;
    void *mE0;
    void *mE4;
    void *mE8;
    void *mEC;
    void *mF0;
    /* DEBT(REG): Keep p4f70 in $16 for the assignment from &D_01B04F70. */
    register ObjVec20 *p4f70 __asm__("$16");
    ObjVec20 *p5090;
    /* DEBT(REG): Keep p50c0 in $18 for the assignment from (ObjVec20 *)((u8 *)p4f70 + 0x150). */
    register ObjVec20 *p50c0 __asm__("$18");
    /* DEBT(REG): Keep p50f0 in $19 for the assignment from (ObjVec20 *)((u8 *)p4f70 + 0x180). */
    register ObjVec20 *p50f0 __asm__("$19");
    /* DEBT(REG): Keep p4a30 in $20 for the assignment from &D_01B04A30. */
    register ObjColor *p4a30 __asm__("$20");
    u8 *p62d0;
    /* DEBT(REG): Keep p5f30 in $22 for the assignment from (ObjNode *)(p5600 + 0x930). */
    register ObjNode *p5f30 __asm__("$22");
    ObjD258 *s8;
    u8 *p5600;
    u8 *p44f0;
    ObjChr *p4af0;
    ObjChr *p4b90;
    ObjPos30 *p4c80;
    ObjPos30 *p4cd0;
    ObjRot20 *p5120;
    ObjRot20 *p51b0;
    ObjNode *p5210;
    ObjNode *p5360;

    if (D_01B00044 < 4) {
        return;
    }

    p4f70 = &D_01B04F70;
    s8 = update->obj;
    p5090 = (ObjVec20 *)((u8 *)p4f70 + 0x120);
    p62d0 = D_01B062D0;
    p50c0 = (ObjVec20 *)((u8 *)p4f70 + 0x150);
    p50f0 = (ObjVec20 *)((u8 *)p4f70 + 0x180);
    p5600 = D_01B05600;
    p5f30 = (ObjNode *)(p5600 + 0x930);
    p4a30 = &D_01B04A30;
    p44f0 = D_01B044F0;
    p4af0 = &D_01B04AF0;
    p4b90 = &D_01B04B90;
    p4c80 = &D_01B04C80;
    p4cd0 = &D_01B04CD0;
    p5120 = &D_01B05120;
    p51b0 = &D_01B051B0;
    p5210 = &D_01B05210;
    p5360 = &D_01B05360;
    __asm__("" : "+r"(p62d0), "+r"(p50f0));
    /* DEBT(ORDER): Keep p4a30 live across this point. */
    __asm__("" : "+r"(p4a30));
    /* DEBT(ORDER): Require p50f0 at this point to constrain instruction scheduling. */
    __asm__("" : : "r"(p50f0));
    /* DEBT(ORDER): Require p50c0 at this point to constrain instruction scheduling. */
    __asm__("" : : "r"(p50c0));
    /* DEBT(ORDER): Require p4f70, p5f30 at this point to constrain instruction scheduling. */
    __asm__("" : : "r"(p4f70), "r"(p5f30));

retry:
    switch (s8->state) {
    case 0:
        func_0014D3F0(7, 0, func_002B49A0(D_01B00960, 5, 0));
        m60.p.p4 = D_01B00F70;
        m60.p.p8 = p5600;
        m60.p.p0 = &D_01B04C80;
        func_01B18468(&m60);
        D_01B04C80.f38 = 70.0f;
        D_01B04C80.f34 = -50.0f;
        m60.m70w.p4 = D_01B00F70;
        m60.m70w.p8 = D_01B00D30;
        m60.m70w.pC = D_01B00CA0;
        m60.m70w.w10 = D_01B00960;
        D_01B04C80.f30 = 0.0f;
        m60.m70w.p0 = D_01B0AB50;
        m60.m70w.p14 = 0;
        func_01B1BF20(&m60.m70.p0);
        m60.p.p0 = D_01B0AB50;
        m60.p.p4 = 0;
        *(s32 *)(D_01B0AB50 + 0x2C) |= 6;
        func_01B1BEE8(&m60);
        m60.p.p0 = &D_01B04970;
        m60.p.p4 = D_01B00FB0;
        func_01B16D50(&m60);
        s8->state = 10;
    case 10:
        D_01B04970.f30 = 0.5f;
        D_01B04970.f6C = 0.5f;
        D_01B04970.f68 = 0.5f;
        D_01B04970.f64 = 0.5f;
        D_01B04970.f60 = 0.5f;
        D_01B04970.f38 = 0.5f;
        D_01B04970.f34 = 0.5f;
        m60.pf.p0 = &D_01B04970;
        m60.pf.f8 = 0.02f;
        m60.pf.p4 = 0;
        func_01B16E80(&m60);
        s8->state++;
        break;

    case 11:
        s8->state = 12;
        break;

    case 12:
        if (func_001CE1A8(D_01B00B90) != 0) {
            u8 *t23 = (u8 *)p4f70 + 0x30;
            ObjVec20 *t20 = (ObjVec20 *)((u8 *)p4f70 - 0x1B0);
            ObjVec20 *t17 = (ObjVec20 *)((u8 *)p4f70 - 0x180);
            func_001CE050(D_01B00B90, 0xD9);
            m60.m70.p0 = p4f70;
            m60.m70.p4 = D_01B00F70;
            func_01B17A08(&m60.m70.p0);
            p4f70->f2C = 1.0f;
            p4f70->f20 = D_01B04C80.f30;
            p4f70->f24 = p4c80->f34 + 5.0f;
            p4f70->f28 = D_01B04C80.f38 + 45.0f;
            m60.m70.p0 = p51b0;
            m60.m70.p4 = D_01B00F70;
            func_01B18B00(&m60.m70.p0);
            p51b0->w24 = 0;
            p51b0->w20 = -0x1800;
            p51b0->w28 = 0;
            m60.m70.p0 = t23;
            m60.m70.p4 = D_01B00F70;
            func_01B17A08(&m60.m70.p0);
            m60.m70.p10 = p51b0;
            m60.m70.p14 = t23;
            m60.m70.p0 = D_01B05750;
            m60.m70.p4 = D_01B00F70;
            m60.m70.pC = p4f70;
            m60.m70.p8 = p5600;
            func_01B197B8(&m60.m70.p0);
            m60.m70c.p4 = D_01B00F70;
            m60.m70c.p0 = p4b90;
            m60.m70c.w8 = D_01B00B84;
            m60.m70c.bC = 0;
            func_01B13FB0(&m60.m70.p0);
            m60.m70.p4 = D_01B05750;
            m60.m70.p0 = p4b90;
            func_01B138B0(&m60.m70.p0);
            m60.m70b.p0 = p4b90;
            m60.m70b.b4 = 0xFF;
            func_01B137D0(&m60.m70.p0);
            m60.m70.p4 = 0;
            m60.m70.p0 = &D_01B04B90;
            func_01B13728(&m60.m70.p0);
            m60.m70w1.p0 = p4b90;
            m60.m70w1.w4 = 0xB0;
            func_01B13B50(&m60.m70.p0);
            m60.m70.p0 = p4b90;
            m60.m70.p4 = (u8 *)p4f70 + 0x50;
            func_01B136B8(&m60.m70.p0);
            m60.p.p0 = t20;
            m60.p.p4 = D_01B00F70;
            func_01B17A08(&m60);
            m60.p.p4 = (u8 *)p4f70 - 0x190;
            m60.p.p0 = p4af0;
            func_01B13CA0(&m60);
            t20->f2C = 1.0f;
            vec40[0] = -0.5f;
            vec40[1] = 0.0f;
            t20->f24 -= 5.0f;
            vec40[2] = 0.0f;
            vec40[3] = 1.0f;
            func_002DD0C0(mat00, p5600 + 0xA0);
            func_002DD0B0(&mat00[12], D_01B00CC0);
            func_002DCE08(vec40, mat00, vec40);
            m60.p.p0 = t17;
            m60.p.p4 = D_01B00F70;
            t20->f20 += vec40[0];
            t20->f28 += vec40[2];
            func_01B17A08(&m60);
            m60.p.p0 = p5210;
            t17->f28 = 1.0f;
            t17->f2C = 0.175f;
            m60.p.p4 = D_01B00F70;
            m60.p.p8 = D_01B00D30;
            m60.p.pC = t20;
            m60.p.p10 = p5120;
            m60.p.p14 = t17;
            t17->f20 = 1.0f;
            t17->f24 = 1.0f;
            func_01B197B8(&m60);
            m60.pwp.p0 = D_01B061D0;
            p5210->b14C = 1;
            m60.pwp.p4 = D_01B00FB0;
            m60.pwp.p8 = p5210;
            m60.pwp.wC = D_01B1EB7C;
            m60.pwp.p10 = D_01B1EB50;
            m60.pwp.w14 = 0;
            func_01B1C790(&m60);
            s8->w30 = 0;
            s8->state = 30;
        }
        break;

    case 30:
        if (s8->w30 >= 80) {
            ObjVec20 *t18 = (ObjVec20 *)((u8 *)&D_01B04E20 + 0x30);
            m60.p.p0 = &D_01B04E20;
            D_01B0ACC0 = 160;
            m60.p.p4 = D_01B00F70;
            func_01B17A08(&m60);
            m60.p.p4 = &D_01B04E20.f20;
            m60.p.p0 = p4af0;
            func_01B13BF8(&m60);
            D_01B04E20.f2C = 1.0f;
            m60.p.p0 = t18;
            m60.p.p4 = D_01B00F70;
            D_01B04E20.f24 -= 3.0f;
            func_01B17A08(&m60);
            m60.p.p0 = p5360;
            t18->f20 = 1.0f;
            t18->f2C = 0.35f;
            m60.p.p8 = D_01B00D30;
            m60.p.pC = &D_01B04E20;
            m60.p.p10 = p5120;
            m60.p.p14 = t18;
            t18->f28 = 1.0f;
            t18->f24 = 1.0f;
            m60.p.p4 = D_01B00F70;
            func_01B197B8(&m60);
            m60.pwp.p0 = p62d0;
            p5360->b14C = 1;
            m60.pwp.p4 = D_01B00FB0;
            m60.pwp.wC = D_01B1EB7C;
            m60.pwp.p10 = D_01B1EB50;
            m60.pwp.p8 = p5360;
            m60.pwp.w14 = 1;
            func_01B1C790(&m60);
            m60.pw.p4 = D_01B00F70;
            m60.pw.p8 = p5360;
            m60.pw.pC = D_01B00CA0;
            m60.pw.w10 = D_01B00960;
            m60.pw.w14 = 1;
            m60.pw.p0 = D_01B0AB88;
            func_01B1BF20(&m60);
            m60.p.p0 = D_01B0AB88;
            m60.p.p4 = 0;
            func_01B1BEE8(&m60);
            s8->w30 = 0;
            s8->state++;
        }
        break;

    case 31:
        if (s8->w30 >= 80) {
            func_001CE050(D_01B00B90, 0xDA);
            s8->state++;
        }
        break;

    case 32:
        if (s8->w30 >= 90) {
            m60.p.p8 = D_01B04DC0;
            m60.p.p4 = D_01B00FB0;
            m60.p.pC = D_01B00D30;
            m60.p.p0 = &D_01B042B0;
            func_01B121D0(&m60);
            D_01B042B0.f30 = 128.0f;
            D_01B042B0.f3C = 64.0f;
            D_01B042B0.f60 = 1.0f;
            D_01B042B0.f64 = 0.9f;
            m60.pf.p0 = &D_01B042B0;
            m60.pf.fC = 0.05f;
            D_01B042B0.f28 = 64.0f;
            D_01B042B0.f24 = 64.0f;
            D_01B042B0.f20 = 64.0f;
            D_01B042B0.f2C = 0.0f;
            D_01B042B0.f38 = 128.0f;
            D_01B042B0.f34 = 128.0f;
            m60.pf.p4 = 0;
            m60.pf.f8 = 0.05f;
            func_01B12890(&m60);
            s8->state = 60;
        }
        break;

    case 60:
        if (s8->w30 >= 117) {
            m60.p.p0 = p4a30;
            m60.p.p4 = D_01B00FB0;
            func_01B12918(&m60);
            p4a30->f20 = 0.0f;
            p4a30->f30 = 255.0f;
            p4a30->f3C = 128.0f;
            m60.fw.p0 = p4a30;
            m60.fw.f4 = 0.125f;
            m60.fw.w8 = 1;
            p4a30->f28 = 0.0f;
            p4a30->f24 = 0.0f;
            p4a30->f2C = 128.0f;
            p4a30->f38 = 255.0f;
            p4a30->f34 = 255.0f;
            func_01B12B20(&m60);
            s8->w30 = 0;
            s8->state++;
        }
    case 61:
        if (func_001CE1A8(D_01B00B90) != 0) {
            func_001CE050(D_01B00B90, 0xDB);
            s8->state++;
        }
        break;

    case 62:
        if (s8->w30 >= 8) {
            p4a30->f20 = 255.0f;
            p4a30->f3C = 128.0f;
            m60.fw.p0 = p4a30;
            m60.fw.f4 = 1.0f / 18.0f;
            D_01B0ACC0 = 180;
            p4a30->f28 = 255.0f;
            p4a30->f24 = 255.0f;
            p4a30->f2C = 128.0f;
            p4a30->f38 = 0.0f;
            p4a30->f34 = 0.0f;
            p4a30->f30 = 0.0f;
            m60.fw.w8 = 1;
            func_01B12B20(&m60);
            m90 = &D_01B042B0;
            func_01B121B0(&m90);
            m60.p.p0 = p50c0;
            m60.p.p4 = D_01B00F70;
            func_01B17A08(&m60);
            p50c0->f24 = 0.0f;
            p50c0->f28 = -5.0f;
            p50c0->f20 = 0.0f;
            p50c0->f2C = 1.0f;
            m60.p.p0 = p50f0;
            m60.p.p4 = D_01B00F70;
            func_01B17A08(&m60);
            p50f0->f28 = 1.0f;
            p50f0->f2C = 0.05f;
            m60.p.pC = p50c0;
            m60.p.p8 = p5600;
            m60.p.p10 = D_01B00D00;
            m60.p.p14 = p50f0;
            p50f0->f20 = 1.0f;
            p50f0->f24 = 1.0f;
            m60.p.p0 = &D_01B06080;
            m60.p.p4 = D_01B00F70;
            func_01B197B8(&m60);
            D_01B06080.b14C = 1;
            m60.pwp.p0 = D_01B069D0;
            m60.pwp.p8 = &D_01B06080;
            m60.pwp.wC = D_01B1EB7C;
            m60.pwp.w14 = 10;
            m60.pwp.p4 = D_01B00FB0;
            m60.pwp.p10 = D_01B1EB50;
            func_01B1C790(&m60);
            m60.pwp.p8 = func_001B4EA8(D_01B00B90, 0);
            m60.pwp.p4 = D_01B00F70;
            m60.pwp.wC = 14;
            m60.pwp.p0 = D_01B04610;
            func_01B17ED8(&m60);
            m94 = D_01B061D0;
            func_01B1C8E8(&m94);
            m98 = D_01B061D0;
            func_01B1C7E0(&m98);
            p5210->p140 = D_01B04610;
            D_01B04DF0.f2C = 0.025f;
            m60.pwp.p0 = D_01B061D0;
            m60.pwp.p4 = D_01B00FB0;
            m60.pwp.p8 = p5210;
            m60.pwp.wC = D_01B1EB7C;
            m60.pwp.p10 = D_01B1EB50;
            m60.pwp.w14 = 2;
            func_01B1C790(&m60);
            s8->w30 = 0;
            s8->state = 50;
        }
        break;

    case 50:
        if (s8->w30 >= 20) {
            D_01B0ACC0 = 410;
            s8->state++;
        }
        break;

    case 51:
        if (s8->w30 >= 30) {
            func_002D02E8(D_01B00960, 10, 11, 2);
            func_001CE050(D_01B00B90, 0xDC);
            s8->w30 = 0;
            s8->state++;
        }
        break;

    case 52:
        if (s8->w30 >= 33) {
            ObjVec20 *t19 = (ObjVec20 *)(D_01B04DC0 + 0xC0);
            ObjVec20 *t23 = (ObjVec20 *)(D_01B04DC0 + 0x210);
            u8 *t19_4 = D_01B063D0 + 0x100;
            func_002DD0B0(D_01B04DC0 + 0x20, D_01B04630);
            m60.p.p0 = t19;
            m60.p.p4 = D_01B00F70;
            func_01B17A08(&m60);
            t19->f20 = 1.0f;
            t19->f24 = 1.0f;
            t19->f28 = 1.0f;
            t19->f2C = 0.06f;
            m60.p.p0 = &D_01B05180;
            m60.p.p4 = D_01B00F70;
            func_01B18B00(&m60);
            m60.p.p0 = &D_01B054B0;
            D_01B05180.w20 = p5120->w20;
            D_01B05180.w24 = p5120->w24 + 0x8000;
            D_01B05180.w28 = p5120->w28;
            m60.p.p14 = t19;
            m60.p.p8 = D_01B00D30;
            m60.p.p4 = D_01B00F70;
            m60.p.pC = D_01B04DC0;
            m60.p.p10 = &D_01B05180;
            func_01B197B8(&m60);
            m60.pwp.wC = D_01B1EB7C;
            m60.pwp.w14 = 6;
            D_01B054B0.b14C = 1;
            m60.pwp.p0 = D_01B063D0;
            m60.pwp.p4 = D_01B00FB0;
            m60.pwp.p8 = &D_01B054B0;
            m60.pwp.p10 = D_01B1EB50;
            func_01B1C790(&m60);
            m60.p.p0 = t23;
            m60.p.p4 = D_01B00F70;
            func_01B17A08(&m60);
            m60.p.p0 = &D_01B059F0;
            t23->f2C = 0.06f;
            m60.p.p8 = D_01B00D30;
            m60.p.p14 = t23;
            t23->f20 = 1.0f;
            t23->f24 = 1.0f;
            t23->f28 = 1.0f;
            m60.p.p4 = D_01B00F70;
            m60.p.pC = D_01B04610;
            m60.p.p10 = D_01B00D00;
            func_01B197B8(&m60);
            m60.pwp.p0 = D_01B065D0;
            m60.pwp.wC = D_01B1EB7C;
            m60.pwp.p8 = &D_01B059F0;
            m60.pwp.w14 = 3;
            D_01B059F0.b14C = 1;
            m60.pwp.p10 = D_01B1EB50;
            m60.pwp.p4 = D_01B00FB0;
            func_01B1C790(&m60);
            m60.p.p8 = &D_01B04C80;
            m60.p.p0 = D_01B04650;
            m60.p.p4 = D_01B00F70;
            func_01B11F30(&m60);
            func_002DD0B0(D_01B04650 + 0x30, (u8 *)&D_01B054B0 - 0x1D0);
            p5210->p140 = D_01B04650;
            *(float *)(D_01B04650 + 0x48) = 0.35f;
            m60.w.p0 = p44f0;
            m60.w.w8 = 0xFF;
            m60.p.p4 = D_01B00FB0;
            func_01B0F810(&m60);
            m60.p.p0 = &D_01B04EE0;
            m60.p.p4 = D_01B00F70;
            func_01B17A08(&m60);
            D_01B04EE0.f20 = 0.0f;
            D_01B04EE0.f28 = 5.0f;
            D_01B04EE0.f24 = 0.0f;
            D_01B04EE0.f2C = 1.0f;
            m60.p.p0 = &D_01B05150;
            m60.p.p4 = D_01B00F70;
            func_01B18B00(&m60);
            D_01B05150.w20 = 0x4000;
            D_01B05150.w24 = 0;
            D_01B05150.w28 = 0;
            m60.p.p0 = &D_01B04F10;
            m60.p.p4 = D_01B00F70;
            func_01B17A08(&m60);
            m60.p.p8 = p5360;
            D_01B04F10.f2C = 1.08f;
            m60.p.pC = &D_01B04EE0;
            m60.p.p10 = &D_01B05150;
            m60.p.p14 = &D_01B04F10;
            D_01B04F10.f20 = 1.0f;
            D_01B04F10.f24 = 1.0f;
            D_01B04F10.f28 = 1.0f;
            m60.p.p0 = &D_01B058A0;
            m60.p.p4 = D_01B00F70;
            func_01B197B8(&m60);
            D_01B058A0.b14C = 1;
            m60.pwp.wC = D_01B1EB7C;
            m60.pwp.p8 = &D_01B058A0;
            m60.pwp.p10 = D_01B1EB50;
            m60.pwp.w14 = 7;
            m60.pwp.p0 = t19_4;
            m60.pwp.p4 = D_01B00FB0;
            func_01B1C790(&m60);
            m60.w.p0 = t19_4;
            *(void **)(t19_4 + 0xE0) = D_01B009C0;
            m60.w.w4 = 0x21;
            func_01B1C6B0(&m60);
            m60.p.p8 = D_01B00CA0;
            m60.p.pC = D_01B00D00;
            m60.p.p10 = D_01B00CD0;
            m60.p.p0 = &D_01B046B0;
            m60.p.p4 = D_01B00F70;
            func_01B1B070(&m60);
            D_01B046B0.w150 = (s32)func_001B4EA8(D_01B00B90, 0);
            m60.p.p4 = D_01B00F70;
            m60.p.p8 = D_01B04650;
            D_01B046B0.w154 = 0;
            m60.p.p0 = D_01B04570;
            m60.p.pC = 0;
            func_01B11CE0(&m60);
            ((ObjPos30 *)D_01B04570)->f30 = 30.0f;
            ((ObjPos30 *)D_01B04570)->f34 = 1.0f;
            ((ObjPos30 *)D_01B04570)->f38 = 2.0f;
            func_00282060(D_01B011D0, 2, 0x80);
            m60.p.p4 = D_01B00FB0;
            m60.p.p8 = D_01B04570;
            m60.p.pC = D_01B04610;
            m60.p.p10 = D_01B011D0;
            m60.p.p14 = D_01B00970;
            m60.p.p18 = &D_01B046B0;
            m60.p.p0 = D_01B04510;
            func_01B119D8(&m60);
            D_01B0ACC0 = 400;
            D_01B04510[0x34] |= 0x18;
            D_01B04510[0x54] |= 1;
            s8->state = 40;
        }
        break;

    case 40:
        if (func_002D0570(2) == 0 && D_01B04694 >= 1.0f) {
            ObjPos30 *t19 = (ObjPos30 *)(D_01B04570 + 0x50);
            m9C = D_01B061D0;
            func_01B1C8E8(&m9C);
            mA0 = D_01B061D0;
            func_01B1C7E0(&mA0);
            m60.p.p0 = &D_01B04810;
            m60.p.p8 = D_01B00CA0;
            m60.p.pC = D_01B00D00;
            m60.p.p10 = D_01B00CD0;
            m60.p.p4 = D_01B00F70;
            func_01B1B070(&m60);
            D_01B04810.w154 = 0x72;
            D_01B04810.w150 = p4b90->w58;
            m60.p.p0 = p4cd0;
            m60.p.p4 = D_01B00F70;
            m60.p.p8 = &D_01B04810;
            func_01B18468(&m60);
            p4cd0->f34 = 5.0f;
            m60.p.p8 = (u8 *)&D_01B04810 - 0x160;
            p4cd0->f30 = 0.5f;
            p4cd0->f38 = 0.0f;
            m60.p.p0 = &D_01B04C30;
            m60.p.p4 = D_01B00F70;
            func_01B18468(&m60);
            D_01B04C30.f34 = 0.0f;
            D_01B04C30.f30 = 50.0f;
            D_01B04C30.f38 = 0.0f;
            m60.p.p4 = D_01B00F70;
            m60.p.p8 = &D_01B04C30;
            m60.p.p0 = t19;
            m60.p.pC = D_01B04570;
            func_01B11CE0(&m60);
            t19->f30 = 120.0f;
            t19->f34 = 0.5f;
            t19->f38 = 60.0f;
            p5360->p144->f2C = 0.126f;
            *(void **)(D_01B04510 + 0x4C) = t19;
            p5360->p140 = (u8 *)&D_01B04C30 + 0x50;
            p5360->p148 = p5120;
            *(void **)(D_01B04570 + 0x40) = p4cd0;
            m60.b.b5 = D_01B00964;
            m60.b.p0 = p5360;
            func_01B19840(&m60);
            m60.pwp.p0 = D_01B061D0 + 0x100;
            m60.pwp.p4 = D_01B00FB0;
            m60.pwp.p8 = p5360;
            m60.pwp.wC = D_01B1EB7C;
            m60.pwp.p10 = D_01B1EB50;
            m60.pwp.w14 = 4;
            func_01B1C790(&m60);
            s8->state++;
        }
        break;

    case 41:
        if (func_001CE1A8(D_01B00B90) != 0) {
            func_001CE050(D_01B00B90, 0xDD);
            s8->w30 = 0;
            s8->state = 70;
        }
        break;

    case 70:
        if (s8->w30 >= 40) {
            D_01B0ACC0 = 700;
            func_00298F38(p4b90->w58);
            func_0014D3F0(7, 1, func_002B49A0(D_01B00960, 5, 0));
            m60.pw.p4 = D_01B00F70;
            m60.pw.p8 = D_01B00D30;
            m60.pw.pC = &D_01B04C80;
            m60.pw.w10 = D_01B00960;
            m60.pw.w14 = 2;
            m60.pw.p0 = D_01B0ABC0;
            func_01B1BF20(&m60);
            m60.p.p0 = D_01B0ABC0;
            m60.p.p4 = 0;
            func_01B1BEE8(&m60);
            s8->state++;
        }
        break;

    case 71:
        if (s8->w30 >= 54) {
            m60.p.p4 = 0;
            m60.p.p0 = p4b90;
            func_01B13808(&m60);
            m60.w.p0 = p4b90;
            m60.w.w4 = 1;
            func_01B13728(&m60);
            m60.p.p0 = p5090;
            m60.p.p4 = D_01B00F70;
            func_01B17A08(&m60);
            m60.p.p4 = D_01B00F70;
            p5090->f2C = 0.060000002f;
            m60.p.p8 = D_01B00D30;
            m60.p.pC = p4cd0;
            m60.p.p10 = p5120;
            m60.p.p14 = p5090;
            p5090->f20 = 1.0f;
            p5090->f24 = 1.0f;
            p5090->f28 = 1.0f;
            m60.p.p0 = p5f30;
            func_01B197B8(&m60);
            p5f30->b14C = 1;
            m60.pwp.p0 = D_01B068D0;
            m60.pwp.p4 = D_01B00FB0;
            m60.pwp.p8 = p5f30;
            m60.pwp.wC = D_01B1EB7C;
            m60.pwp.p10 = D_01B1EB50;
            m60.pwp.w14 = 9;
            func_01B1C790(&m60);
            s8->f20 = 1.0f;
            s8->f24 = 0.01f;
            s8->state++;
        }
        break;

    case 72:
        if (s8->w30 >= 112) {
            s8->state++;
        }
    case 73:
        s8->f20 *= 0.95f;
        p4f70->f28 -= s8->f20;
        if (s8->w30 >= 116) {
            s8->w30 = 0;
            s8->state = 20;
        }
        break;

    case 20:
        m60.w.p0 = p4af0;
        m60.w.w4 = 0xDE;
        func_01B13B50(&m60);
        D_01B0ACC0 = 170;
        s8->w30 = 0;
        s8->state++;
        break;

    case 21:
        if (s8->w30 >= 2) {
            m60.p.p0 = p62d0;
            m60.p.p4 = 0;
            func_01B1C6E8(&m60);
            m60.p.p4 = 0;
            m60.p.p0 = D_01B064D0;
            func_01B1C6E8(&m60);
            s8->state++;
        }
        break;

    case 22:
        if (s8->w30 >= 89) {
            D_01B0ACC0 = 1000;
            s8->state = 100;
        }
        break;

    case 100:
        s8->w30 = 0;
        s8->state = 101;
        break;

    case 101:
        if (s8->w30 > 0) {
            D_01B00FF0.f28 = -50.0f;
            D_01B00FF0.f20 = 0.0f;
            D_01B00FF0.f24 = -50.0f;
            func_001CE050(D_01B00B90, 0xDF);
            m60.w.p0 = p62d0;
            m60.w.w4 = 1;
            func_01B1C6E8(&m60);
            m60.w.p0 = D_01B064D0;
            m60.w.w4 = 1;
            func_01B1C6E8(&m60);
            func_001CE050((u8)D_01B00B84, 0xB1);
            s8->state++;
        }
        break;

    case 102:
        if (s8->w30 >= 12) {
            m60.h.p4 = D_01B00FB0;
            m60.h.p0 = D_01B06AD0;
            m60.h.p10 = (u8 *)&D_01B04C80 + 0x20;
            m60.h.p14 = p5600 + 0xC0;
            m60.h.p8 = 0;
            m60.h.hC = 0;
            m60.h.hE = 0;
            func_01B0FEF8(&m60);
            *(void **)(D_01B06AD0 + 0x60) = func_002B49A0(D_01B00960, 9, 0);
            *(void **)(D_01B06AD0 + 0x64) = func_002B49A0(D_01B00960, 9, 0);
            p4a30->f20 = 180.0f;
            p4a30->f30 = 0.0f;
            p4a30->f3C = 128.0f;
            m60.fw.p0 = p4a30;
            m60.fw.f4 = 1.0f / 30.0f;
            m60.fw.w8 = 1;
            p4a30->f28 = 180.0f;
            p4a30->f24 = 180.0f;
            p4a30->f2C = 128.0f;
            p4a30->f38 = 0.0f;
            p4a30->f34 = 0.0f;
            func_01B12B70(&m60);
            m60.pw.p4 = D_01B00F70;
            m60.pw.p8 = D_01B00D30;
            m60.pw.pC = &D_01B04C80;
            m60.pw.w10 = D_01B00960;
            m60.pw.w14 = 3;
            m60.pw.p0 = D_01B0ABF8;
            func_01B1BF20(&m60);
            m60.p.p0 = D_01B0ABF8;
            m60.p.p4 = 0;
            func_01B1BEE8(&m60);
            s8->state++;
        }
        break;

    case 103:
        if (s8->w30 >= 12) {
            s8->f20 = 2.0f;
            s8->f24 = -0.5f;
            s8->state = 104;
            s8->w30 = 0;
        }
        break;

    case 104:
        p4f70->f24 += s8->f24;
        p4f70->f28 -= s8->f20;
        if (s8->w30 >= 30) {
            s8->state = 90;
            goto retry;
        }
        break;

    case 80:
        m60.p.p4 = &p4f70->f20;
        m60.p.p0 = p4af0;
        func_01B13E28(&m60);
        D_01B0ACC0 = 800;
        p51b0->w20 = 0;
        s8->w30 = 0;
        p4f70->f24 -= 60.0f;
        p4f70->f28 += 160.0f;
        s8->state++;
        break;

    case 81:
        p4f70->f28 -= 6.0f;
        if (func_001CE1A8(D_01B00B90) != 0) {
            s8->state = 90;
        }
        break;

    case 90:
        D_01B0ACC0 = 900;
        func_0014D3F0(7, 2, func_002B49A0(D_01B00960, 5, 0));
        s8->state++;
        break;

    case 91:
        mA4 = p62d0;
        func_01B1C8E8(&mA4);
        mA8 = p62d0;
        func_01B1C7E0(&mA8);
        mAC = D_01B068D0;
        func_01B1C8E8(&mAC);
        mB0 = D_01B068D0;
        func_01B1C7E0(&mB0);
        mB4 = D_01B065D0;
        func_01B1C8E8(&mB4);
        mB8 = D_01B065D0;
        func_01B1C7E0(&mB8);
        mBC = D_01B04510;
        func_01B11C78(&mBC);
        mC0 = D_01B04510;
        func_01B11A98(&mC0);
        D_01B00FF0.f28 = 30.0f;
        D_01B00FF0.f20 = 0.0f;
        D_01B00FF0.f24 = 0.0f;
        func_001CE050(D_01B00B90, 0xDF);
        func_00110A88(p4af0->w58, 0);
        mC4 = p4af0;
        func_01B13648(&mC4);
        p4f70->f2C = 1.0f;
        p4f70->f20 = -10.0f;
        p4f70->f28 = -60.0f;
        p51b0->w20 = 0;
        p4f70->f24 = 0.0f;
        func_001CE050(D_01B00B84, 0xB3);
        func_00110A88(p4b90->w58, 0);
        s8->w30 = 0;
        s8->state++;
        break;

    case 92:
        if (s8->w30 >= 32) {
            s32 i;
            s32 *b78 = D_01B00B78;
            u8 *p66d0 = D_01B066D0;
            u8 *p5c90 = D_01B05C90;
            ObjVec20 *p4f40 = &D_01B04F40;
            u8 *v18 = (u8 *)p4f40 + 0xC0;
            u8 *v19 = (u8 *)p4f40 + 0xE0;
            m60.p.p0 = p4f40;
            m60.p.p4 = D_01B00F70;
            func_01B17A08(&m60);
            p4f40->f28 = 1.0f;
            p4f40->f2C = 0.05f;
            p4f40->f24 = 1.0f;
            p4f40->f20 = 1.0f;
            for (i = 0; i < 2; i++, b78++, v19 += 0x30, v18 += 0x30, p66d0 += 0x100, p5c90 += 0x150) {
                m60.p.p0 = v18;
                m60.p.p4 = D_01B00F70;
                func_01B17A08(&m60);
                m60.wp.p8 = v19;
                m60.wp.w4 = *b78;
                m60.wp.p0 = p4b90;
                func_01B13AA8(&m60);
                *(float *)(v19 + 0xC) = 1.0f;
                m60.p.p0 = p5c90;
                m60.p.pC = v18;
                m60.p.p4 = D_01B00F70;
                m60.p.p8 = D_01B00D30;
                m60.p.p10 = D_01B00D00;
                m60.p.p14 = p4f40;
                func_01B197B8(&m60);
                ((ObjNode *)p5c90)->b14C = 1;
                m60.pwp.p0 = p66d0;
                m60.pwp.p8 = p5c90;
                m60.pwp.wC = D_01B1EB7C;
                m60.pwp.p4 = D_01B00FB0;
                m60.pwp.p10 = D_01B1EB50;
                m60.pwp.w14 = 5;
                func_01B1C790(&m60);
            }
            s8->w30 = 0;
            s8->state++;
        }
        break;

    case 93:
        if (s8->w30 >= 53) {
            m60.pw.p4 = D_01B00F70;
            m60.pw.p8 = p5210;
            m60.pw.pC = D_01B00CA0;
            m60.pw.w10 = D_01B00960;
            m60.pw.w14 = 5;
            m60.pw.p0 = D_01B0AC68;
            func_01B1BF20(&m60);
            m60.p.p0 = D_01B0AC68;
            m60.p.p4 = 0;
            func_01B1BEE8(&m60);
            s8->state++;
        }
        break;

    case 94:
        if (s8->w30 >= 60) {
            D_01B04CD0.f34 = 2.5f;
            D_01B04DF0.f2C = 0.122499995f;
            D_01B04DF0.f28 = 1.0f;
            m60.pwp.p0 = D_01B061D0;
            m60.pwp.p4 = D_01B00FB0;
            m60.pwp.wC = D_01B1EB7C;
            m60.pwp.p10 = D_01B1EB50;
            m60.pwp.w14 = 8;
            p5210->p140 = p4cd0;
            D_01B04DF0.f20 = 1.0f;
            D_01B04DF0.f24 = 1.0f;
            m60.pwp.p8 = p5210;
            func_01B1C790(&m60);
            m60.pw.p4 = D_01B00F70;
            m60.pw.p8 = p5210;
            m60.pw.pC = D_01B00CA0;
            m60.pw.w10 = D_01B00960;
            m60.pw.w14 = 4;
            m60.pw.p0 = D_01B0AC30;
            func_01B1BF20(&m60);
            m60.p.p0 = D_01B0AC30;
            m60.p.p4 = 0;
            func_01B1BEE8(&m60);
            s8->state++;
        }
        break;

    case 95:
        if (s8->w30 >= 100) {
            m60.pf.p0 = &D_01B04970;
            m60.pf.f8 = 0.05f;
            m60.pf.fC = 1.0f;
            D_01B04970.f6C = 1.0f;
            D_01B04970.f68 = 1.0f;
            D_01B04970.f64 = 1.0f;
            D_01B04970.f60 = 1.0f;
            D_01B04970.f38 = 1.0f;
            D_01B04970.f34 = 1.0f;
            D_01B04970.f30 = 1.0f;
            m60.pf.p4 = 0;
            func_01B16F60(&m60);
            s8->state++;
        }
        break;

    case 96:
        if (s8->w30 >= 125) {
            s8->state = 10000;
            goto retry;
        }
        break;

    case 10000:
        s8->w30 = 0;
        s8->state = 10001;
    case 10001:
        D_01B0ACC0 = 10000;
        s8->state++;
        break;

    case 10002:
        mC8 = D_01B061D0;
        func_01B1C8E8(&mC8);
        mCC = D_01B061D0;
        func_01B1C7E0(&mCC);
        mD0 = p44f0;
        func_01B0F960(&mD0);
        mD4 = p44f0;
        func_01B0F878(&mD4);
        mD8 = &D_01B042B0;
        func_01B12828(&mD8);
        mDC = &D_01B042B0;
        func_01B12258(&mDC);
        m60.p.p0 = p4af0;
        m60.p.p4 = vec40;
        func_01B13D80(&m60);
        m60.p.p0 = p4af0;
        m60.p.p4 = vec40;
        func_01B13AE0(&m60);
        mE0 = p4af0;
        func_01B14158(&mE0);
        mE4 = p4af0;
        func_01B14050(&mE4);
        m60.p.p0 = p4b90;
        m60.p.p4 = vec40;
        func_01B13D80(&m60);
        m60.p.p4 = vec40;
        m60.p.p0 = p4b90;
        func_01B13AE0(&m60);
        p4b90->w6C = 0;
        mE8 = p4b90;
        func_01B14158(&mE8);
        mEC = p4b90;
        func_01B14050(&mEC);
        mF0 = update->node;
        func_01B1D7E8(&mF0);
        s8->state = 20000;
        break;
    }

    s8->w30++;
    s8->w2C++;
}
