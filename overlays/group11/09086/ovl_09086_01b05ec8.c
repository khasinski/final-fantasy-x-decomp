#include "common.h"
#include "p6_overlay.h"
#include "ovl_resident.h"
#include "externs.h"

typedef struct {
    u8 pad0[0x18];
    float f18;          /* 0x18 */
    float f1C;          /* 0x1C */
    u32 f20;            /* 0x20 */
    float f24;          /* 0x24 */
    float f28;          /* 0x28 */
    u8 pad2C[4];
    EgoStdMat f30;      /* 0x30 */
    EgoStdMat f180;     /* 0x180 (n1 at 0x2C8) */
    EgoIVec f2D0;       /* 0x2D0 (v.y at 0x2F4) */
    EgoIVec f300;       /* 0x300 (v.y at 0x324) */
    u8 pad330[0x20];
    float f350;         /* 0x350 */
    float f354;         /* 0x354 */
    float f358;         /* 0x358 */
    float f35C;         /* 0x35C */
    u8 pad360[0x20];
    float f380;         /* 0x380 */
    float f384;         /* 0x384 */
    float f388;         /* 0x388 */
    float f38C;         /* 0x38C */
    u8 f390[0x1C];      /* 0x390 */
    u8 f3AC;            /* 0x3AC */
    u8 pad3AD[3];
    float f3B0;         /* 0x3B0 */
    s32 f3B4;           /* 0x3B4 */
} Obj5EC8;

typedef struct {
    EgoTask *f00;
    Obj5EC8 *f04;
} Arg5EC8;

typedef struct {
    u8 pad0[0x160];
    void *f160;
    void *f164;
    u8 pad168[8];
    float f170;
    s32 f174;
} CamObj5EC8;

typedef struct {
    u8 pad0[0x30];
    float f30;
    float f34;
    float f38;
    float f3C;
    u8 pad40[0x20];
    float f60;
    float f64;
    float f68;
    float f6C;
} FadeObj5EC8;

typedef struct {
    u8 pad0[0x20];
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
    u8 pad68[0x10];
    u8 f78;
} BlurCtrl5EC8;

extern void *g_sym_0734;
extern CamObj5EC8 g_sym_0b70;
extern EgoIVec g_sym_2170;
extern FadeObj5EC8 g_sym_2580;
extern BlurCtrl5EC8 g_sym_2640;
extern EgoSe g_sym_2768;

extern void fn_01b08980(void *);
extern void EgoThTgt_clear_active(void *);
extern void fn_01b09018(void *);
extern void ego_color_scalar_fade_start(void *);
extern void EgoBgVal_start_fade(void *);
extern void EgoBgVal_start_fade_with_threshold(void *);
extern void fn_01b118c8(void *);
extern void fn_01b14740(void *);
extern void fn_01b14778(void *);
extern void EgoListItm_unlink(void *);

extern void MsCameraSetRoll(s32, float);
extern void MsScreenOffset(float, float);

static __inline__ void call_EgoBgVal_start_fade(FadeObj5EC8 *obj, s32 mode, float speed) {
    struct {
        FadeObj5EC8 *obj;
        s32 mode;
        float speed;
    } m;
    m.obj = obj;
    m.mode = mode;
    m.speed = speed;
    EgoBgVal_start_fade(&m);
}

static __inline__ void call_EgoBgVal_start_fade_with_threshold(
    FadeObj5EC8 *obj, s32 mode, float speed, float thresh
) {
    struct {
        FadeObj5EC8 *obj;
        s32 mode;
        float speed;
        float thresh;
    } m;
    m.obj = obj;
    m.mode = mode;
    m.speed = speed;
    m.thresh = thresh;
    EgoBgVal_start_fade_with_threshold(&m);
}

static __inline__ void call_ego_color_scalar_fade_start(
    BlurCtrl5EC8 *obj, s32 mode, float s1, float s2
) {
    struct {
        BlurCtrl5EC8 *obj;
        s32 mode;
        float s1;
        float s2;
    } m;
    m.obj = obj;
    m.mode = mode;
    m.s1 = s1;
    m.s2 = s2;
    ego_color_scalar_fade_start(&m);
}

static __inline__ void call_fn_01b118c8(EgoIVec *a, EgoIVec *b) {
    struct {
        EgoIVec *a;
        EgoIVec *b;
    } m;
    m.a = a;
    m.b = b;
    fn_01b118c8(&m);
}

static __inline__ void call_EgoSe_init(
    EgoSe *obj, EgoNode *ring, EgoStdMat *frame, EgoVec *pos, void *se, s32 idx
) {
    struct {
        EgoSe *obj;
        EgoNode *ring;
        EgoStdMat *frame;
        EgoVec *pos;
        void *se;
        s32 idx;
    } m;
    m.obj = obj;
    m.ring = ring;
    m.frame = frame;
    m.pos = pos;
    m.se = se;
    m.idx = idx;
    fn_01b14778(&m);
}

static __inline__ void call_EgoSe_play(EgoSe *obj, s32 val) {
    struct {
        EgoSe *obj;
        s32 val;
    } m;
    m.obj = obj;
    m.val = val;
    fn_01b14740(&m);
}

static __inline__ void call_fn_01b08980(void *obj) {
    void *m = obj;
    fn_01b08980(&m);
}

static __inline__ void call_EgoStdMat_init(
    EgoStdMat *obj, EgoNode *ring, EgoStdMat *parent,
    EgoVec *pos, EgoIVec *rot, EgoVec *scl
) {
    struct {
        EgoStdMat *obj;
        EgoNode *ring;
        EgoStdMat *parent;
        EgoVec *pos;
        EgoIVec *rot;
        EgoVec *scl;
    } m;
    m.obj = obj;
    m.ring = ring;
    m.parent = parent;
    m.pos = pos;
    m.rot = rot;
    m.scl = scl;
    fn_01b12760(&m);
}

static __inline__ void call_EgoThTgt_clear_active(BlurCtrl5EC8 *obj) {
    BlurCtrl5EC8 *m = obj;
    EgoThTgt_clear_active(&m);
}

static __inline__ void call_fn_01b09018(BlurCtrl5EC8 *obj) {
    BlurCtrl5EC8 *m = obj;
    fn_01b09018(&m);
}

static __inline__ void call_EgoListItm_unlink(EgoTask *obj) {
    EgoTask *m = obj;
    EgoListItm_unlink(&m);
}

void anima_summon_event_camera_task(Arg5EC8 *arg0) {
    Obj5EC8 *s5 = arg0->f04;
    float t18;
    float t1C;
    u32 cnt;

    t18 = s5->f18 + (1.0f / 30.0f);
    t1C = s5->f1C + (1.0f / 30.0f);
    cnt = s5->f20 + 1;
    s5->f18 = t18;
    s5->f1C = t1C;
    s5->f20 = cnt;

    switch (g_sym_0b18) {
        case 0:
            {
                float z = 0.0f;
                g_sym_0b70.f170 = 1.0f;
                g_sym_0b70.f160 = g_sym_08f0;
                g_sym_2580.f6C = z;
                g_sym_2580.f68 = z;
                g_sym_2580.f64 = z;
                g_sym_2580.f60 = z;
                g_sym_2580.f38 = z;
                g_sym_2580.f34 = z;
                g_sym_2580.f30 = z;
                g_sym_0b70.f164 = g_sym_08f0;
                call_EgoBgVal_start_fade(&g_sym_2580, 0, 0.02f);
            }
            g_sym_0b18++;
            s5->f20 = 0;
            break;

        case 1:
            if (cnt >= 0x28) {
                g_sym_0b18 = 2;
            }
            break;

        case 2:
            s5->f384 -= 4.0f;
            break;

        case 90:
            s5->f380 = 0.0f;
            s5->f384 = 90000.0f;
            s5->f388 = 0.0f;
            s5->f350 = 0.0f;
            s5->f354 = -500.0f;
            s5->f358 = -35.0f;
            g_sym_0b70.f160 = g_sym_1fc0;
            g_sym_0b70.f164 = g_sym_0de0;
            g_sym_2580.f60 = 0.6f;
            g_sym_2580.f68 = 0.5f;
            g_sym_2580.f6C = 0.45f;
            g_sym_2580.f64 = 0.45f;
            g_sym_2580.f30 = 0.6f;
            g_sym_2580.f38 = 0.5f;
            g_sym_2580.f34 = 0.45f;
            call_EgoBgVal_start_fade(&g_sym_2580, 1, 0.01f);
            g_sym_0b70.f170 = 1.0f;
            g_sym_0b18++;
            break;

        case 91:
            g_sym_0b70.f170 = 0.2f;
            s5->f1C = 0.0f;
            MsCameraSetRoll(g_sym_0b70.f174, 0.47123894f);
            s5->f3B0 = 0.95f;
            g_sym_0b18++;
            break;

        case 92:
            s5->f354 += 2.2f;
            if (t1C < 2.0f) {
                break;
            }
            s5->f3AC = (u8)(s32)((t1C - 2.0f) * 37.0f);
            if (t1C >= 3.0f) {
                g_sym_0b18++;
            }
            break;

        case 93:
            break;

        case 10:
            yiSetDrawMask(yiGetDrawMask() | 4U);
            s5->f384 = -5.0f;
            s5->f380 = 0.0f;
            s5->f388 = 0.0f;
            s5->f350 = 0.0f;
            g_sym_0b70.f160 = g_sym_0de0;
            g_sym_0b70.f164 = g_sym_0de0;
            g_sym_0b70.f170 = 1.0f;
            MsCameraSetRoll(g_sym_0b70.f174, 0.0f);
            s5->f3AC = 1;
            s5->f2D0.v.y = 0x1800;
            s5->f24 = 30.0f;
            s5->f28 = 1.0f;
            s5->f1C = 0.0f;
            s5->f3B0 = 1.0f;
            g_sym_0b18++;

        case 11:
            call_fn_01b118c8(&s5->f300, &s5->f2D0);
            {
                float d = 1.0f - s5->f28;
                float f354;
                float f358;
                g_sym_0b70.f164 = &s5->f180;
                s5->f3AC = 0x55;
                g_sym_0b18++;
                f354 = -40.0f - d * 20.0f;
                f358 = d * 90.0f + 80.0f;
                s5->f358 = f358;
                s5->f28 *= 0.85f;
                s5->f354 = f354;
            }
            break;

        case 12:
            break;

        case 100:
            {
                float d = 1.0f - s5->f28;
                s5->f300.v.y++;
                s5->f354 = -40.0f - d * 20.0f;
                s5->f358 = d * 90.0f + 80.0f;
                s5->f28 *= 0.85f;
                if (s5->f3AC >= 3) {
                    float r = (frnd() - 1.49f) * s5->f24;
                    MsScreenOffset(r, r);
                    s5->f24 *= 0.9f;
                    s5->f3AC = (u8)(s32)((float)s5->f3AC * 0.98f);
                    break;
                }
                MsScreenOffset(0.0f, 0.0f);
                s5->f3AC = 1;
                g_sym_0b18++;
            }

        case 101:
            s5->f300.v.y++;
            if (s5->f300.v.y >= 0x80) {
                g_sym_0b18++;
            }
            break;

        case 102:
            break;

        case 20:
            MsCameraSetRoll(g_sym_0b70.f174, 0.15707964f);
            MsCameraSetScrDpt(g_sym_0b70.f174, 400.0f);
            s5->f380 = -18.0f;
            s5->f384 = -55.0f;
            s5->f388 = 0.0f;
            s5->f350 = 18.0f;
            s5->f354 = -50.0f;
            s5->f358 = 68.0f;
            g_sym_0b70.f160 = g_sym_0de0;
            g_sym_0b70.f164 = g_sym_0de0;
            g_sym_0b70.f170 = 1.0f;
            s5->f3AC = 0x70;
            s5->f3B4 = 1;
            g_sym_0b18++;
            break;

        case 21:
            s5->f380 -= 0.05f;
            s5->f350 += 0.05f;
            break;

        case 60:
            call_EgoSe_init(
                &g_sym_2768, (EgoNode *)g_sym_0b20, (EgoStdMat *)g_sym_08f0,
                (EgoVec *)g_sym_0860, g_sym_0734, 3
            );
            g_sym_2768.flags |= 6;
            call_EgoSe_play(&g_sym_2768, 0);

            TkSetVibrateStream(7, 2, op_oef2_a_get(g_sym_0734, 5, 0));

            call_fn_01b08980(s5->f390);

            MsCameraSetRoll(g_sym_0b70.f174, 0.0f);
            MsCameraSetScrDpt(g_sym_0b70.f174, 1024.0f);

            call_EgoStdMat_init(
                &s5->f30, (EgoNode *)g_sym_0b20, (EgoStdMat *)g_sym_08f0,
                (EgoVec *)g_sym_22f0, &g_sym_2170, (EgoVec *)g_sym_0890
            );

            g_sym_0b70.f160 = &s5->f30;
            s5->f180.n1 = &g_sym_2170;
            g_sym_0b70.f164 = &s5->f180;
            s5->f380 = 0.0f;
            s5->f384 = 0.0f;
            s5->f388 = 0.0f;
            s5->f350 = 60.0f;
            s5->f354 = -90.0f;
            s5->f358 = -50.0f;
            g_sym_0b70.f170 = 1.0f;
            g_sym_0b18++;
            break;

        case 61:
            g_sym_0b18 = 62;
        case 62:
            g_sym_2640.f78 = 0;
            g_sym_2640.f28 = 128.0f;
            g_sym_2640.f24 = 128.0f;
            g_sym_2640.f20 = 128.0f;
            g_sym_2640.f2C = 0.0f;
            g_sym_2640.f38 = 128.0f;
            g_sym_2640.f34 = 128.0f;
            g_sym_2640.f30 = 128.0f;
            g_sym_2640.f3C = 78.0f;
            g_sym_2640.f60 = 1.0f;
            g_sym_2640.f64 = 0.975f;
            call_ego_color_scalar_fade_start(&g_sym_2640, 1, 0.05f, 0.05f);
            g_sym_0b18++;
            break;

        case 63:
            break;

        case 70:
            {
                float c30 = 30.0f;
                float cm20 = -20.0f;
                float cm80 = -80.0f;
                g_sym_0b18 = 71;
                s5->f358 = cm80;
                s5->f350 = c30;
                s5->f354 = cm20;
                s5->f384 = 0.0f;
            }
            break;

        case 71:
            break;

        case 80:
            g_sym_2580.f6C = 1.0f;
            g_sym_2580.f68 = 1.0f;
            g_sym_2580.f64 = 1.0f;
            g_sym_2580.f60 = 1.0f;
            g_sym_2580.f3C = 1.0f;
            g_sym_2580.f38 = 1.0f;
            g_sym_2580.f34 = 1.0f;
            g_sym_2580.f30 = 1.0f;
            call_EgoBgVal_start_fade_with_threshold(&g_sym_2580, 0, 0.08f, 1.0f);

            call_EgoThTgt_clear_active(&g_sym_2640);
            call_fn_01b09018(&g_sym_2640);

            {
                s32 st = g_sym_0b18;
                g_sym_0b70.f160 = g_sym_0de0;
                g_sym_0b70.f164 = g_sym_0de0;
                s5->f380 = 0.0f;
                s5->f384 = -90.0f;
                s5->f388 = 0.0f;
                s5->f350 = 80.0f;
                s5->f354 = 50.0f;
                s5->f358 = -100.0f;
                g_sym_0b18 = st + 1;
            }
            break;

        case 81:
            g_sym_0b18 = 82;
            break;

        case 82:
            break;

        case 110:
            MsCameraSetScrDpt(g_sym_0b70.f174, 1024.0f);
            MsScreenOffset(0.0f, 0.0f);
            s5->f380 = 0.0f;
            s5->f384 = -70.0f;
            s5->f388 = 0.0f;
            s5->f350 = 40.0f;
            s5->f354 = -120.0f;
            s5->f358 = -50.0f;
            g_sym_0b70.f170 = 0.1f;
            s5->f20 = 0;
            g_sym_0b18++;
            g_sym_0b70.f160 = g_sym_0de0;
            g_sym_0b70.f164 = g_sym_0de0;
            s5->f28 = 1.0f;
            break;

        case 111:
            if (cnt >= 0xF) {
                s5->f358 = s5->f28 * 75.0f + -125.0f;
                s5->f28 *= 0.9f;
            }
            break;

        case 10000:
            call_EgoListItm_unlink(arg0->f00);
            break;
    }
}
