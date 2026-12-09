#include "common.h"

typedef struct {
    u8 pad00[0x18];
    u32 state;      /* 0x18 */
    u8 pad1C[0x0C];
    s32 w28;        /* 0x28 */
    s32 w2C;        /* 0x2C */
} ObjB938;

typedef struct {
    void *p0;
    ObjB938 *obj;
} ArgB938;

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
} Obj6E40;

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
} Obj6F40;

typedef struct {
    u8 pad00[0x30];
    float f30;
    float f34;
    float f38;
    u8 pad3C[0x24];
    float f60;
    float f64;
    float f68;
    float f6C;
} Fog6D40;

typedef struct {
    u8 pad00[0x20];
    float f20;
    float f24;
    float f28;
    float f2C;
} Node30;

typedef struct {
    u8 pad00[0x20];
    float f20[4];
    float f30[3];
} Obj7140;

typedef struct {
    u8 pad00[0x150];
    s32 w150;
    s32 w154;
} Obj6BE0;

typedef struct {
    u8 pad00[0x58];
    s32 w58;
} Obj70A0;

typedef struct {
    u8 pad00[0x20];
    float f20[4];
    u8 pad30[0x08];
    s32 w38;
} Obj5290;

typedef struct {
    u8 pad00[0x140];
    void *p140;
} Obj150;

typedef struct {
    u8 pad00[0x18];
    u32 state;
} ObjState;

extern void *D_01B00848;
extern s32 D_01B00850[2];
extern u8 D_01B00860[];
extern u8 D_01B008B0[];
extern s32 D_01B0090C;
extern u8 D_01B00A30[];
extern u8 D_01B00A60[];
extern u8 D_01B00AC0[];
extern u8 D_01B00D00[];
extern u8 D_01B00D20[];
extern u8 D_01B00D40[];
extern u8 D_01B00D80[];
extern u8 D_01B01FE0[];
extern u8 D_01B05130[];
extern u8 D_01B05190[];
extern u8 D_01B051F0[];
extern u8 D_01B05240[];
extern Obj5290 D_01B05290;
extern u8 D_01B052D0[];
extern Obj6BE0 D_01B06BE0;
extern Fog6D40 D_01B06D40;
extern u8 D_01B06E00[];
extern Obj6E40 D_01B06E40;
extern Obj6F40 D_01B06F40;
extern u8 D_01B07000[];
extern Obj70A0 D_01B070A0;
extern Obj7140 D_01B07140;
extern u8 D_01B07190[];
extern Node30 D_01B07280[];
extern u8 D_01B07760[];
extern u8 D_01B077C0[];
extern u8 D_01B07910[];
extern u8 D_01B07A60[];
extern Obj150 D_01B07BB0;
extern Obj150 D_01B07D00;
extern u8 D_01B07E50[];
extern u8 D_01B08CC0[];
extern u8 D_01B08EC0[];
extern u8 D_01B08FC0[];
extern u8 D_01B090C0[];
extern u8 D_01B091C0[];
extern u8 D_01B09B30[];
extern u8 D_01B09B68[];
extern u8 D_01B09BA0[];
extern ObjState D_01B09BD8;
extern s32 D_01B09BF0;
extern s32 D_01B09DE8;
extern u8 D_01B09E08[];
extern s32 D_01B09E20;
extern s32 D_01B09E68;
extern u8 D_01B1B6F0[];
extern void *D_01B1B71C;

extern void func_0014D3F0(s32, s32, s32);
extern s32 func_001CE940(s32);
extern void func_00282060(void *, s32, s32);
extern s32 func_002B49A0(void *, s32, s32);
extern void func_002DD0B0(void *, void *);

extern void func_01B0AEF0(void *, void *, void *, void *, void *, void *);
extern void func_01B0D1B0(void *);
extern void func_01B0D230(void *);
extern void func_01B0D358(void *);
extern void func_01B0EDC0(void *);
extern void func_01B0EE80(void *);
extern void func_01B0F068(void *);
extern void func_01B0F0D0(void *);
extern void func_01B0F140(void *);
extern void func_01B0F290(void *);
extern void func_01B0F318(void *);
extern void func_01B0F3A0(void *);
extern void func_01B0F970(void *);
extern void func_01B0F9D8(void *);
extern void func_01B0FA60(void *);
extern void func_01B0FCA8(void *);
extern void func_01B10BE0(void *);
extern void func_01B110E8(void *);
extern void func_01B11188(void *);
extern void func_01B11290(void *);
extern void func_01B14098(void *);
extern void func_01B14B40(void *);
extern void func_01B15010(void *);
extern void func_01B16360(void *);
extern void func_01B163B0(void *);
extern void func_01B163E8(void *);
extern void func_01B16458(void *);
typedef struct {
    Obj6BE0 *object;
    void *p4;
    void *p8;
    void *pC;
    void *p10;
} EffectInitMessage;

extern void func_01B17C18(EffectInitMessage *);
extern void func_01B18A90(void *);
extern void func_01B18AC8(void *);
extern void func_01B19338(void *);
extern void func_01B19388(void *);
extern void func_01B19490(void *);
extern void func_01B1A390(void *);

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
        s32 w8;
        u8 bC;
    } c1;
    struct {
        void *p0;
        s32 w4;
        void *p8;
    } be0;
    struct {
        void *p0;
        u8 pad4;
        u8 b5;
    } e8;
    struct {
        void *p0;
        float f4;
        s32 w8;
    } ca8;
    struct {
        void *p0;
        s32 w4;
        float f8;
        float fC;
    } d8;
    struct {
        void *p0;
        void *p4;
        void *p8;
        void *pC;
        void *p10;
        s32 w14;
    } i6;
    struct {
        u8 pad00[0x10];
        EffectInitMessage message;
    } m60;
} Msg50;

void func_01B0B938(ArgB938 *arg)
{
    u8 pad00[0x50];
    Msg50 m50;
    void *m80;
    void *m84;
    void *m88;
    void *m8C;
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
    Obj6E40 *p6e40 = &D_01B06E40;
    Node30 *p7280 = &D_01B07280[0];
    Node30 *p73d0 = &D_01B07280[7];
    Obj6F40 *p6f40 = &D_01B06F40;
    Obj6BE0 *p6be0 = &D_01B06BE0;
    Fog6D40 *p6d40 = &D_01B06D40;
    Obj70A0 *p70a0 = &D_01B070A0;
    Obj7140 *p7140 = &D_01B07140;
    Obj5290 *p5290 = &D_01B05290;
    Node30 *p72b0 = &D_01B07280[1];
    Node30 *p72e0 = &D_01B07280[2];
    Node30 *p7310 = &D_01B07280[3];
    Node30 *p7370 = &D_01B07280[5];
    Node30 *p73a0 = &D_01B07280[6];
    Node30 *p7400 = &D_01B07280[8];
    Obj150 *p7bb0 = &D_01B07BB0;
    Obj150 *p7d00 = &D_01B07D00;
    u8 *p5130 = D_01B05130;
    u8 *p5190 = D_01B05190;
    u8 *p51f0 = D_01B051F0;
    u8 *p5240 = D_01B05240;
    u8 *p52d0 = D_01B052D0;
    u8 *p7000 = D_01B07000;
    u8 *p7a60 = D_01B07A60;
    u8 *p7e50 = D_01B07E50;
    u8 *p8ec0 = D_01B08EC0;
    u8 *p8fc0 = D_01B08FC0;
    u8 *p90c0 = D_01B090C0;
    u8 *p91c0 = D_01B091C0;
    ObjB938 *s4 = arg->obj;

retry:
    switch (s4->state) {
        case 0:
            if (func_001CE940(D_01B0090C) == 0xFF) {
                Msg50 *m = &m50;
                m50.c1.p0 = p7000;
                m->c1.p4 = D_01B00D00;
                m->c1.w8 = 1;
                m50.c1.bC = 0;
                func_01B110E8(m);
            } else {
                s32 v = func_001CE940(D_01B0090C);
                Msg50 *m = &m50;
                m50.c1.p0 = p7000;
                m->c1.p4 = D_01B00D00;
                m50.c1.w8 = v;
                m50.c1.bC = 0;
                func_01B110E8(m);
            }
            s4->state = 10;
            /* fallthrough */
        case 10: {
            Msg50 *m = &m50;
            {
                EffectInitMessage *message = &m50.m60.message;
                message->object = p6be0;
                message->p4 = D_01B00D20;
                message->p8 = D_01B00A30;
                message->pC = D_01B07760;
                message->p10 = D_01B00A60;
                func_01B17C18(message);
            }
            {
                s32 w58 = p70a0->w58;
                m->p.p4 = D_01B00D20;
                p6be0->w150 = w58;
                p6be0->w154 = 114;
            }
            m50.p.p0 = p7140;
            m50.p.p8 = p6be0;
            func_01B15010(m);
            p7140->f30[0] = -0.25f;
            p7140->f30[1] = 4.0f;
            p7140->f30[2] = -0.1f;
            m50.p.p0 = p51f0;
            m->p.p4 = D_01B00D00;
            m50.p.p8 = D_01B06E00;
            m50.p.pC = 0;
            func_01B0F0D0(m);
            m50.p.p0 = p5240;
            m->p.p4 = D_01B00D00;
            m50.p.p8 = D_01B07190;
            m50.p.pC = p51f0;
            func_01B0F0D0(m);
            func_00282060(D_01B00D80, 1, 96);
            func_00282060(D_01B01FE0, 4, 64);
            m50.p.p0 = p5130;
            m->p.p4 = D_01B00D40;
            m50.p.p8 = p5240;
            m50.p.pC = p7140;
            m50.p.p10 = D_01B00D80;
            m50.p.p14 = D_01B00860;
            m50.p.p18 = p6be0;
            func_01B0EDC0(m);
            m50.p.p0 = p5190;
            m->p.p4 = D_01B00D40;
            m50.p.p8 = p5240;
            m50.p.pC = p7140;
            m50.p.p10 = D_01B01FE0;
            m50.p.p14 = D_01B008B0;
            m50.p.p18 = p6be0;
            func_01B0EDC0(m);
            m50.p.p0 = p5290;
            m->p.p4 = D_01B00D40;
            m50.p.p8 = p5130;
            func_01B0D1B0(m);
            m50.p.p0 = p52d0;
            m->p.p4 = D_01B00D40;
            m50.p.p8 = p5130;
            func_01B0D1B0(m);
            func_01B0AEF0(D_01B09E08, p5130, p5190, p51f0, p5240, p5290);
            s4->w2C = 0;
            s4->state++;
            /* fallthrough */
        }
        case 11: {
            Msg50 *m = &m50;
            m50.p.p0 = p7280;
            m->p.p4 = D_01B00D00;
            func_01B14B40(m);
            p7280->f20 = 1.0f;
            p7280->f24 = 1.0f;
            p7280->f28 = 1.0f;
            p7280->f2C = 0.08000000566244125f;
            m50.p.p0 = D_01B077C0;
            m->p.p4 = D_01B00D00;
            m->p.p8 = D_01B00AC0;
            m50.p.pC = p7140;
            m50.p.p10 = D_01B07760;
            m50.p.p14 = p7280;
            func_01B16360(m);
            s4->state++;
            /* fallthrough */
        }
        case 12: {
            Msg50 *m = &m50;
            m50.p.p0 = p73d0;
            m->p.p4 = D_01B00D00;
            func_01B14B40(m);
            p73d0->f20 = 1.0f;
            p73d0->f24 = 1.0f;
            p73d0->f28 = 1.0f;
            p73d0->f2C = 0.05f;
            m50.p.p0 = p73a0;
            m->p.p4 = D_01B00D00;
            func_01B14B40(m);
            m50.be0.p0 = p70a0;
            m50.be0.w4 = D_01B00850[1];
            m50.be0.p8 = &p73a0->f20;
            func_01B10BE0(m);
            m50.p.p0 = p7d00;
            m->p.p4 = D_01B00D00;
            m->p.p8 = D_01B00AC0;
            p73a0->f2C = 1.0f;
            m50.p.pC = p73a0;
            m50.p.p10 = D_01B07760;
            m50.p.p14 = p73d0;
            func_01B16360(m);
            s4->state++;
            /* fallthrough */
        }
        case 13: {
            Msg50 *m = &m50;
            m50.p.p0 = p7370;
            m->p.p4 = D_01B00D00;
            func_01B14B40(m);
            m50.be0.p0 = p70a0;
            m50.be0.w4 = D_01B00850[0];
            m50.be0.p8 = &p7370->f20;
            func_01B10BE0(m);
            m50.p.p0 = p7bb0;
            m->p.p4 = D_01B00D00;
            m->p.p8 = D_01B00AC0;
            p7370->f2C = 1.0f;
            m50.p.pC = p7370;
            m50.p.p10 = D_01B07760;
            m50.p.p14 = p73d0;
            func_01B16360(m);
            s4->state = 20;
            goto retry;
        }
        case 20:
            s4->w2C = 0;
            s4->state = 21;
            /* fallthrough */
        case 21:
            s4->state++;
            /* fallthrough */
        case 22: {
            Msg50 *m = &m50;
            m50.p.p0 = p72b0;
            m->p.p4 = D_01B00D00;
            func_01B14B40(m);
            m50.p.p0 = D_01B07910;
            m->p.p4 = D_01B00D00;
            m->p.p8 = D_01B00AC0;
            p72b0->f2C = 0.03f;
            p72b0->f20 = 1.0f;
            p72b0->f24 = 1.0f;
            p72b0->f28 = 1.0f;
            m50.p.pC = p7140;
            m50.p.p10 = D_01B07760;
            m50.p.p14 = p72b0;
            func_01B16360(m);
            s4->w2C = 0;
            s4->state++;
            /* fallthrough */
        }
        case 23:
            s4->state++;
            /* fallthrough */
        case 24:
            s4->state = 30;
            goto retry;
        case 30:
            s4->state = 31;
            s4->w2C = 0;
            /* fallthrough */
        case 31:
            s4->w2C = 0;
            s4->state++;
            /* fallthrough */
        case 32: {
            Msg50 *m = &m50;
            m50.p.p0 = p6f40;
            m->p.p4 = D_01B00D40;
            func_01B0FA60(m);
            p6f40->f20 = 255.0f;
            p6f40->f24 = 255.0f;
            p6f40->f28 = 255.0f;
            p6f40->f2C = 128.0f;
            p6f40->f30 = 255.0f;
            p6f40->f34 = 255.0f;
            p6f40->f38 = 255.0f;
            p6f40->f3C = 0.0f;
            m50.p.p0 = p72e0;
            m->p.p4 = D_01B00D00;
            func_01B14B40(m);
            func_002DD0B0(&p72e0->f20, &p7140->f20);
            m50.p.p0 = p7310;
            m->p.p4 = D_01B00D00;
            func_01B14B40(m);
            m50.p.p0 = p7a60;
            m->p.p4 = D_01B00D00;
            m->p.p8 = D_01B00AC0;
            p7310->f2C = 0.048f;
            p7310->f20 = 1.0f;
            p7310->f24 = 1.0f;
            p7310->f28 = 1.0f;
            m50.p.pC = p7140;
            m50.p.p10 = D_01B07760;
            m50.p.p14 = p7310;
            func_01B16360(m);
            m50.i6.p0 = p8ec0;
            m->i6.p4 = D_01B00D40;
            m50.i6.p8 = p7a60;
            m50.i6.pC = D_01B1B71C;
            m->i6.p10 = D_01B1B6F0;
            m->i6.w14 = 10;
            func_01B19338(m);
            D_01B09E20 = 10;
            p73d0->f20 = 1.0f;
            p73d0->f24 = 1.0f;
            p73d0->f28 = 1.0f;
            p73d0->f2C = 0.4f;
            p7bb0->p140 = p7140;
            s4->state++;
            s4->w2C = 0;
            /* fallthrough */
        }
        case 33:
            s4->state = 40;
            goto retry;
        case 40: {
            Msg50 *m = &m50;
            m50.p.p0 = p7400;
            m->p.p4 = D_01B00D00;
            func_01B14B40(m);
            p7400->f20 = 1.0f;
            p7400->f24 = 1.0f;
            p7400->f28 = 1.0f;
            p7400->f2C = 0.12f;
            m50.p.p0 = p7e50;
            m->p.p4 = D_01B00D00;
            m->p.p8 = D_01B00AC0;
            m50.p.pC = D_01B06E00;
            m50.p.p10 = D_01B07760;
            m50.p.p14 = p7400;
            func_01B16360(m);
            m50.e8.p0 = p7e50;
            m50.e8.b5 = 0xFF;
            func_01B163E8(m);
            m50.i6.p0 = p91c0;
            m->i6.p4 = D_01B00D40;
            m50.i6.p8 = p7e50;
            m50.i6.pC = D_01B1B71C;
            m->i6.p10 = D_01B1B6F0;
            m->i6.w14 = 3;
            func_01B19338(m);
            D_01B09BD8.state = 30;
            D_01B09DE8 = 50;
            s4->w2C = 0;
            s4->state++;
            /* fallthrough */
        }
        case 41:
            s4->state++;
            /* fallthrough */
        case 42:
            s4->state++;
            /* fallthrough */
        case 43:
            D_01B09BD8.state = 10;
            s4->w2C = 0;
            s4->state++;
            /* fallthrough */
        case 44:
            s4->state = 50;
            goto retry;
        case 50:
            s4->state = 51;
            /* fallthrough */
        case 51: {
            Msg50 *m = &m50;
            func_0014D3F0(7, 1, func_002B49A0(D_01B00848, 5, 0));
            p7280->f20 = 1.0f;
            p7280->f24 = 1.0f;
            p7280->f28 = 1.0f;
            p7280->f2C = 0.0385f;
            m50.i6.p0 = D_01B08CC0;
            m->i6.p4 = D_01B00D40;
            m50.i6.p8 = D_01B077C0;
            m50.i6.pC = D_01B1B71C;
            m->i6.p10 = D_01B1B6F0;
            m->i6.w14 = 4;
            func_01B19338(m);
            m50.i6.p0 = D_01B09B30;
            m->i6.p4 = D_01B00D00;
            m->i6.p8 = D_01B00AC0;
            m50.i6.pC = p7140;
            m50.i6.p10 = D_01B00848;
            m->i6.w14 = 2;
            func_01B18AC8(m);
            m50.p.p0 = D_01B09B30;
            m50.p.p4 = 0;
            func_01B18A90(m);
            s4->w2C = 0;
            s4->state++;
            break;
        }
        case 52:
            if (p7310->f2C > 0.03f) {
                p7310->f2C -= 0.001f;
            }
            if (s4->w2C >= 67) {
                Msg50 *m = &m50;
                D_01B09DE8 = 60;
                D_01B09E20 = 30;
                p73d0->f20 = 1.0f;
                p73d0->f24 = 1.0f;
                p73d0->f28 = 1.0f;
                p73d0->f2C = 0.044999998062849045f;
                p7d00->p140 = p5290;
                D_01B09E68 = 400;
                m80 = p90c0;
                func_01B19388(&m80);
                m50.i6.p0 = p90c0;
                m->i6.p4 = D_01B00D40;
                m50.i6.p8 = p7d00;
                m50.i6.pC = D_01B1B71C;
                m->i6.p10 = D_01B1B6F0;
                m->i6.w14 = 6;
                func_01B19338(m);
                m50.i6.p0 = D_01B09BA0;
                m->i6.p4 = D_01B00D00;
                m->i6.p8 = D_01B00AC0;
                m50.i6.pC = p5290;
                m50.i6.p10 = D_01B00848;
                m->i6.w14 = 5;
                func_01B18AC8(m);
                m50.p.p0 = D_01B09BA0;
                m50.p.p4 = 0;
                func_01B18A90(m);
                s4->state++;
            }
            break;
        case 53:
            if (p5290->w38 & 1) {
                m84 = p90c0;
                func_01B19490(&m84);
                m88 = p90c0;
                func_01B19388(&m88);
                m8C = p7d00;
                func_01B16458(&m8C);
                m90 = p7d00;
                func_01B163B0(&m90);
                s4->state = 60;
                goto retry;
            }
            break;
        case 60:
            s4->state = 61;
            /* fallthrough */
        case 61: {
            Msg50 *m = &m50;
            p73d0->f20 = 1.0f;
            p73d0->f24 = 1.0f;
            p73d0->f28 = 1.0f;
            p73d0->f2C = 0.28f;
            func_002DD0B0(&p7370->f20, p5290->f20);
            p7bb0->p140 = p7370;
            m94 = p8fc0;
            func_01B19388(&m94);
            m50.i6.p0 = p8fc0;
            m->i6.p4 = D_01B00D40;
            m50.i6.p8 = p7bb0;
            m50.i6.pC = D_01B1B71C;
            m->i6.p10 = D_01B1B6F0;
            m50.i6.w14 = 0;
            func_01B19338(m);
            m50.i6.p0 = D_01B09B68;
            m->i6.p4 = D_01B00D00;
            m50.i6.p8 = p7bb0;
            m->i6.pC = D_01B00A30;
            m50.i6.p10 = D_01B00848;
            m->i6.w14 = 3;
            func_01B18AC8(m);
            m50.p.p0 = D_01B09B68;
            m50.p.p4 = 0;
            func_01B18A90(m);
            s4->w2C = 0;
            s4->state++;
            break;
        }
        case 62:
            if (s4->w2C >= 8) {
                Msg50 *m = &m50;
                m50.p.p0 = p6e40;
                m->p.p4 = D_01B00D40;
                m50.p.p8 = p7370;
                m->p.pC = D_01B00AC0;
                func_01B0F318(m);
                p6e40->f20 = 64.0f;
                p6e40->f24 = 64.0f;
                p6e40->f28 = 64.0f;
                p6e40->f2C = 0.0f;
                p6e40->f30 = 128.0f;
                p6e40->f34 = 128.0f;
                p6e40->f38 = 128.0f;
                p6e40->f3C = 64.0f;
                p6e40->f60 = 1.0f;
                p6e40->f64 = 0.9f;
                m50.d8.p0 = p6e40;
                m50.d8.w4 = 0;
                m->d8.f8 = 1.0f / 29.0f;
                m->d8.fC = 1.0f / 29.0f;
                func_01B0F9D8(m);
                s4->w2C = 0;
                s4->state++;
            }
            /* fallthrough */
        case 63:
            if (s4->w2C >= 30) {
                Msg50 *m = &m50;
                p6f40->f20 = 255.0f;
                p6f40->f24 = 255.0f;
                p6f40->f28 = 255.0f;
                p6f40->f2C = 0.0f;
                p6f40->f30 = 255.0f;
                p6f40->f34 = 255.0f;
                p6f40->f38 = 255.0f;
                p6f40->f3C = 128.0f;
                m50.ca8.p0 = p6f40;
                m->ca8.f4 = 1.0f / 30.0f;
                m->ca8.w8 = 1;
                func_01B0FCA8(m);
                s4->state++;
            }
            break;
        case 64:
            if (s4->w2C >= 58) {
                m98 = p8ec0;
                func_01B19490(&m98);
                m9C = p8ec0;
                func_01B19388(&m9C);
                s4->state = 70;
                goto retry;
            }
            break;
        case 70:
            D_01B09BF0 = 20;
            D_01B09E68 = 700;
            s4->w2C = 0;
            s4->state++;
            break;
        case 71:
            if (s4->w2C > 0) {
                mA0 = p6e40;
                func_01B0F970(&mA0);
                mA4 = p6e40;
                func_01B0F3A0(&mA4);
                mA8 = p91c0;
                func_01B19490(&mA8);
                mAC = p91c0;
                func_01B19388(&mAC);
                mB0 = p8fc0;
                func_01B19490(&mB0);
                mB4 = p8fc0;
                func_01B19388(&mB4);
                mB8 = p5290;
                func_01B0D358(&mB8);
                mBC = p5290;
                func_01B0D230(&mBC);
                mC0 = p52d0;
                func_01B0D358(&mC0);
                mC4 = p52d0;
                func_01B0D230(&mC4);
                mC8 = p5130;
                func_01B0F068(&mC8);
                mCC = p5130;
                func_01B0EE80(&mCC);
                mD0 = p5190;
                func_01B0F068(&mD0);
                mD4 = p5190;
                func_01B0EE80(&mD4);
                mD8 = p51f0;
                func_01B0F290(&mD8);
                mDC = p51f0;
                func_01B0F140(&mDC);
                mE0 = p5240;
                func_01B0F290(&mE0);
                mE4 = p5240;
                func_01B0F140(&mE4);
                s4->state++;
            }
            break;
        case 72:
            if (s4->w2C >= 2) {
                Msg50 *m = &m50;
                p6f40->f20 = 255.0f;
                p6f40->f24 = 255.0f;
                p6f40->f28 = 255.0f;
                p6f40->f2C = 128.0f;
                p6f40->f30 = 255.0f;
                p6f40->f34 = 255.0f;
                p6f40->f38 = 255.0f;
                p6f40->f3C = 0.0f;
                m50.ca8.p0 = p6f40;
                m->ca8.f4 = 0.1f;
                m->ca8.w8 = 1;
                func_01B0FCA8(m);
                s4->state++;
            }
            break;
        case 73:
            if (s4->w2C >= 75) {
                Msg50 *m = &m50;
                p6d40->f6C = 1.0f;
                p6d40->f68 = 1.0f;
                p6d40->f64 = 1.0f;
                p6d40->f60 = 1.0f;
                p6d40->f38 = 1.0f;
                p6d40->f34 = 1.0f;
                p6d40->f30 = 1.0f;
                m50.d8.p0 = p6d40;
                m50.d8.w4 = 0;
                m->d8.f8 = 0.1f;
                m->d8.fC = 1.0f;
                func_01B14098(m);
                s4->state++;
            }
            break;
        case 74:
            if (s4->w2C >= 90) {
                s4->state = 10000;
                goto retry;
            }
            break;
        case 10000:
            D_01B09E68 = 10000;
            D_01B09DE8 = 10000;
            D_01B09BF0 = 10000;
            D_01B09E20 = 10000;
            mE8 = p7000;
            func_01B11290(&mE8);
            mEC = p7000;
            func_01B11188(&mEC);
            mF0 = arg->p0;
            func_01B1A390(&mF0);
            break;
    }

    s4->w2C++;
    s4->w28++;
}
