#include "common.h"
#include "ovl_resident.h"
#include "externs.h"

typedef struct {
    u8 pad00[0x18];
    u32 state;
    float f1C;
    u8 pad20[0x14];
    s32 w34;
    s32 w38;
} WorkB828;

typedef struct {
    void *p0;
    WorkB828 *work;
} ArgB828;

typedef struct {
    u8 pad00[0x20];
    float x;
    float y;
    float z;
    float w;
} VecObj_09641_b828;

typedef struct {
    u8 pad00[0x20];
    s32 x;
    s32 y;
    s32 z;
} RotObj_09641_b828;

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
} LightObj_09641_b828;

typedef struct {
    u8 pad00[0x58];
    void *p58;
} CharObj_09641_b828;

typedef struct {
    u8 pad00[0x3C];
    s32 w3C;
} FadeObj_09641_b828;

typedef struct {
    u8 pad00[0xA0];
    u8 mtx[0xAC];
    u8 b14C;
    u8 pad14D[0x3F3];
} NodeObj;

typedef struct {
    u8 pad00[0x30];
    s32 x;
    s32 y;
    float z;
    float w;
} CamTargetObj_09641_b828;

extern u8 D_01B00B90;
extern u8 D_01B00CD0[];
extern VecObj_09641_b828 D_01B00FF0;
extern VecObj_09641_b828 D_01B01020;
extern RotObj_09641_b828 D_01B01050;
extern u8 D_01B01080[];
extern FadeObj_09641_b828 D_01B04330;
extern u8 D_01B043B0[];
extern LightObj_09641_b828 D_01B04970;
extern CharObj_09641_b828 D_01B04AF0;
extern CamTargetObj_09641_b828 D_01B04D70;
extern VecObj_09641_b828 D_01B05060;
extern RotObj_09641_b828 D_01B05120;
extern RotObj_09641_b828 D_01B051E0;
extern NodeObj D_01B05600;
extern NodeObj D_01B05B40;

extern void MsGetMapCenter(float *);

extern void EgoCam_set_target_src(void *);
extern void EgoCam_set_target_damp(void *);
extern void EgoCam_set_roll(void *);
extern void EgoCam_start_screen_offset(void *);
extern void EgoCam_start_eye_ramp(void *);
extern void EgoCam_start_depth_ramp(void *);
extern void EgoCam_init(void *);
extern void func_01B0D848(void *);
extern void EgoNode_detach(void *);
extern void func_01B0F0C8(void *);
extern void func_01B0F8A8(void *);
extern void func_01B0F988(void *);
extern void func_01B0F9C0(void *);
extern void func_01B0FB08(void *);
extern void func_01B127D0(void *);
extern void EgoBgVal_start_fade(void *);
extern void func_01B14D30(void *);

#define DEF_P1(fn) static inline void call_##fn(void *a0) { void *m = a0; fn(&m); }
#define DEF_PP(fn) static inline void call_##fn(void *a0, void *a1) { struct { void *a0; void *a1; } m; m.a0 = a0; m.a1 = a1; fn(&m); }
#define DEF_PP_R(fn) static inline void call_##fn(void *a0, void *a1) { struct { void *a0; void *a1; } m; m.a1 = a1; m.a0 = a0; fn(&m); }
#define DEF_PI(fn) static inline void call_##fn(void *a0, s32 a1) { struct { void *a0; s32 a1; } m; m.a0 = a0; m.a1 = a1; fn(&m); }
#define DEF_PB1(fn) static inline void call_##fn(void *a0, u8 b1) { struct { void *a0; u8 b0; u8 b1; } m; m.a0 = a0; m.b1 = b1; fn(&m); }
#define DEF_PPI_B(fn) static inline void call_##fn(void *a0, void *a1, s32 a2, u8 a3) { struct { void *a0; void *a1; s32 a2; u8 a3; } m; m.a1 = a1; m.a2 = a2; m.a0 = a0; m.a3 = a3; fn(&m); }
#define DEF_PPF(fn) static inline void call_##fn(void *a0, void *a1, float a2) { struct { void *a0; void *a1; float a2; } m; m.a0 = a0; m.a1 = a1; m.a2 = a2; fn(&m); }
#define DEF_PPF_021(fn) static inline void call_##fn(void *a0, void *a1, float a2) { struct { void *a0; void *a1; float a2; } m; m.a0 = a0; m.a2 = a2; m.a1 = a1; fn(&m); }
#define DEF_PIF(fn) static inline void call_##fn(void *a0, s32 a1, float a2) { struct { void *a0; s32 a1; float a2; } m; m.a0 = a0; m.a2 = a2; m.a1 = a1; fn(&m); }
#define DEF_PPP(fn) static inline void call_##fn(void *a0, void *a1, void *a2) { struct { void *a0; void *a1; void *a2; } m; m.a1 = a1; m.a2 = a2; m.a0 = a0; fn(&m); }
#define DEF_PPPI(fn) static inline void call_##fn(void *a0, void *a1, void *a2, s32 a3) { struct { void *a0; void *a1; void *a2; s32 a3; } m; m.a1 = a1; m.a2 = a2; m.a0 = a0; m.a3 = a3; fn(&m); }
#define DEF_PFII(fn) static inline void call_##fn(void *a0, float a1, s32 a2, s32 a3) { struct { void *a0; float a1; s32 a2; s32 a3; } m; m.a1 = a1; m.a0 = a0; m.a2 = a2; m.a3 = a3; fn(&m); }
#define DEF_PIFF(fn) static inline void call_##fn(void *a0, s32 a1, float a2, float a3) { struct { void *a0; s32 a1; float a2; float a3; } m; m.a0 = a0; m.a2 = a2; m.a3 = a3; m.a1 = a1; fn(&m); }
#define DEF_PPPPPP(fn) static inline void call_##fn(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5) { struct { void *a0; void *a1; void *a2; void *a3; void *a4; void *a5; } m; m.a3 = a3; m.a4 = a4; m.a5 = a5; m.a0 = a0; m.a1 = a1; m.a2 = a2; fn(&m); }

DEF_PP(EgoCam_set_target_src)
DEF_PI(EgoCam_set_target_damp)
DEF_PI(EgoCam_set_roll)
DEF_PPPI(EgoCam_start_screen_offset)
DEF_PPF(EgoCam_start_eye_ramp)
DEF_PFII(EgoCam_start_depth_ramp)
DEF_PPF_021(EgoCam_init)
DEF_P1(func_01B0D848)
DEF_P1(EgoNode_detach)
DEF_PIFF(ego_color_scalar_fade_start)
DEF_P1(func_01B0F0C8)
typedef struct { void *a0; void *a1; } MsgPP;
static inline void call_f138_p(void *a0, void *a1) {
    MsgPP m;
    MsgPP *p = &m;
    m.a0 = a0;
    __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
    *(void * volatile *)&p->a1 = a1;
    func_01B0F138(p);
}
DEF_PP_R(func_01B0F330)
DEF_PP_R(func_01B0F560)
DEF_PP(func_01B0F8A8)
DEF_PI(func_01B0F988)
DEF_PP(func_01B0F9C0)
DEF_PPI_B(func_01B0FA30)
DEF_PB1(func_01B0FB08)
DEF_PP_R(func_01B127D0)
DEF_PIF(EgoBgVal_start_fade)
DEF_PP(func_01B13FF0)
DEF_PP_R(func_01B13488)
DEF_PPP(func_01B13958)
static inline void call_func_01B13488_01(void *a0, void *a1) { struct { void *a0; void *a1; } m; m.a0 = a0; m.a1 = a1; func_01B13488(&m); }
static inline void call_func_01B13FF0_v(void *a0, void *a1) { struct { void *a0; void *a1; } m; *(void * volatile *)&m.a0 = a0; m.a1 = a1; func_01B13FF0(&m); } /* DEBT(FAKE): volatile cast steers store order */
static inline void call_func_01B13FF0_10(void *a0, void *a1) { struct { void *a0; void *a1; } m; m.a1 = a1; m.a0 = a0; func_01B13FF0(&m); }
DEF_PPPPPP(func_01B14CA8)
DEF_PB1(func_01B14D30)
DEF_P1(EgoListItm_unlink)

#define call_p1(fn, a0) call_##fn(a0)
#define call_pp(fn, a0, a1) call_##fn(a0, a1)
#define call_pi(fn, a0, a1) call_##fn(a0, a1)
#define call_pb1(fn, a0, a1) call_##fn(a0, a1)
#define call_ppi_b(fn, a0, a1, a2, a3) call_##fn(a0, a1, a2, a3)
#define call_ppf(fn, a0, a1, a2) call_##fn(a0, a1, a2)
#define call_pif(fn, a0, a1, a2) call_##fn(a0, a1, a2)
#define call_ppp(fn, a0, a1, a2) call_##fn(a0, a1, a2)
#define call_pppi(fn, a0, a1, a2, a3) call_##fn(a0, a1, a2, a3)
#define call_pfii(fn, a0, a1, a2, a3) call_##fn(a0, a1, a2, a3)
#define call_piff(fn, a0, a1, a2, a3) call_##fn(a0, a1, a2, a3)

typedef struct { void *a0; void *a1; void *a2; void *a3; void *a4; void *a5; } Msg6;

static inline void call_14ca8_1(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5) {
    Msg6 m;
    u8 *r4;
    register u8 *r3 __asm__("$3"); /* DEBT(REG): pin to match ee-gcc allocation */
    register Msg6 *p __asm__("$2"); /* DEBT(REG): pin to match ee-gcc allocation */
    (void)a0; (void)a2;
    r4 = (u8 *)0x01B00000;
    r3 = (u8 *)0x01B00000;
    __asm__ volatile("" : "+r"(r4), "+r"(r3)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
    r4 += 0x5600;
    m.a3 = a3;
    p = &m;
    __asm__("" :  : "r"(p)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
    m.a0 = r4;
    r3 += 0x0D30;
    r4 = (u8 *)p;
    __asm__ volatile("" : "+r"(r4)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
    p->a2 = r3;
    r3 = (u8 *)0x01B00000;
    __asm__ volatile("" : "+r"(r3)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
    m.a4 = a4;
    r3 += 0x0CD0;
    p->a1 = a1;
    p->a5 = r3;
    func_01B14CA8(r4);
}

static inline void call_14ca8_2(RotObj_09641_b828 *s0, void *a0, void *a1, void *a2, void *a3, void *a4, void *a5) {
    Msg6 m;
    Msg6 *p = &m;
    *(void * volatile *)&p->a4 = a4;
    *(void * volatile *)&p->a5 = a5;
    __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
    *(volatile s32 *)&s0->x = 0;
    *(volatile s32 *)&s0->y = 0;
    *(volatile s32 *)&s0->z = 0;
    m.a0 = a0;
    *(void * volatile *)&p->a1 = a1;
    m.a2 = a2;
    p->a3 = a3;
    func_01B14CA8(p);
}

static inline void call_d738_p(void *a0, void *a1, float a2) {
    struct { void *a0; void *a1; float a2; } m;
    m.a0 = D_01B043B0;
    m.a2 = a2;
    m.a1 = a1;
    EgoCam_init(&m);
}

static inline void call_d648_p(void *a0, void *a1, float a2) {
    struct { void *a0; void *a1; float a2; } m;
    m.a0 = a0;
    m.a2 = a2;
    m.a1 = a1;
    EgoCam_start_eye_ramp(&m);
}

static inline void call_13488_p(void *a0, void *a1, float one) {
    MsgPP m;
    MsgPP *p = &m;
    MsgPP *a0r;
    a0r = p;
    __asm__ volatile("" : "+r"(a0r)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
    *(volatile float *)&D_01B00FF0.w = one;
    *(void * volatile *)&m.a0 = a0;
    p->a1 = a1;
    func_01B13488(a0r);
}

static inline void call_13488_v2(void *a0, void *a1) {
    MsgPP m;
    MsgPP *p = &m;
    MsgPP *a0r;
    m.a0 = a0;
    a0r = p;
    p->a1 = a1;
    func_01B13488(a0r);
}

static inline void call_13ff0_p(void *a0, void *a1) {
    MsgPP m;
    MsgPP *a0r = &m;
    __asm__ volatile("" : "+r"(a0r)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
    m.a0 = a0;
    m.a1 = a1;
    func_01B13FF0(a0r);
}

typedef struct { void *a0; void *a1; float a2; } MsgPPF;
static inline void call_func_01B0D648_r(void *a0, void *a1, float a2) {
    MsgPPF m;
    MsgPPF *p = &m;
    *(void * volatile *)&p->a1 = a1;
    p->a2 = a2;
    m.a0 = a0;
    EgoCam_start_eye_ramp(p);
}

typedef struct { void *a0; float a1; s32 a2; s32 a3; } Msg902;

static inline void set_902_cam(VecObj_09641_b828 *p5060, RotObj_09641_b828 *p51E0, CamTargetObj_09641_b828 *p4D70, void *p43B0, float one, float m70) {
    Msg902 m;
    Msg902 *p = &m;
    float f0 = 800.0f;
    float f1;
    float f2;
    s32 c;
    register VecObj_09641_b828 *r5060 __asm__("$3"); /* DEBT(REG): pin to match ee-gcc allocation */
    CamTargetObj_09641_b828 *r4D70;
    RotObj_09641_b828 *r51E0;
    CamTargetObj_09641_b828 *r4D70b;
    RotObj_09641_b828 *r51E0b;
    void *r43B0;
    r5060 = p5060;
    f1 = -5.0f;
    __asm__ volatile("" : "+r"(r5060) : "f"(f1), "f"(f0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
    p->a1 = f0;
    c = 0x4400;
    r5060->z = m70;
    {
        Msg902 *a0r = p;
        __asm__ volatile("" : "+r"(a0r), "+r"(c)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        r4D70 = p4D70;
        f2 = 35.0f;
        r4D70->w = one;
        __asm__("" :  : "f"(f0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        r5060 = p5060;
        r5060->y = f1;
        r51E0 = p51E0;
        __asm__ volatile("" : "+r"(r51E0), "+r"(a0r)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        r51E0->y = c;
        r4D70b = p4D70;
        r51E0->z = 0;
        r5060 = p5060;
        r4D70b->z = f2;
        r51E0b = p51E0;
        r5060->w = one;
        r5060->x = 0.0f;
        r51E0b->x = 0;
        r4D70 = p4D70;
        r43B0 = p43B0;
        r4D70->y = 0;
        r4D70->x = 0;
        m.a0 = r43B0;
        m.a2 = 0;
        m.a3 = 0;
        EgoCam_start_depth_ramp(a0r);
    }
}

void aerospark_uw_camera_task(ArgB828 *arg)
{
    u8 pad10[0x40];
    float vec1[4];
    float vec2[4];
    u8 pad60[0x10];
    NodeObj *p5600_loc = &D_01B05600;
    s32 count;
    WorkB828 *w = arg->work;
    CharObj_09641_b828 *p4AF0 = &D_01B04AF0;
    RotObj_09641_b828 *p5120 = &D_01B05120;
    FadeObj_09641_b828 *p4330 = &D_01B04330;
    u8 *p43B0 = D_01B043B0;
    CamTargetObj_09641_b828 *p4D70 = &D_01B04D70;
    VecObj_09641_b828 *p5060 = &D_01B05060;
    RotObj_09641_b828 *p51E0 = &D_01B051E0;
    NodeObj *p5600 = &D_01B05600;
    NodeObj *p5B40 = &D_01B05B40;

    (void)pad10;
    (void)pad60;

    switch (w->state) {
    case 0:
        w->state++;
        break;
    case 1:
        break;
    case 900:
    {
        VecObj_09641_b828 *obj0 = (VecObj_09641_b828 *)((u8 *)p5060 - 0x1B0);
        RotObj_09641_b828 *obj1 = p5120;

        call_ppi_b(func_01B0FA30, p4AF0, D_01B00F90, D_01B00B90, 0);

        MsGetMapCenter(vec1);
        __asm__("" :  : "r"(vec1), "r"(vec1), "r"(vec1), "r"(vec1), "r"(vec1), "r"(vec1), "r"(vec1), "r"(vec1), "r"(vec1)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        __asm__("" :  : "r"(vec1), "r"(vec1), "r"(vec1), "r"(vec1), "r"(vec1), "r"(vec1), "r"(vec1), "r"(vec1), "r"(vec1)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        __asm__("" :  : "r"(vec1), "r"(vec1), "r"(vec1), "r"(vec1), "r"(vec1), "r"(vec1), "r"(vec1), "r"(vec1), "r"(vec1)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        __asm__("" :  : "r"(vec1), "r"(vec1), "r"(vec1), "r"(vec1), "r"(vec1), "r"(vec1), "r"(vec1), "r"(vec1), "r"(vec1)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        {
            s32 area = MsGetBattleScene();
            switch (area) {
            case 0x02350000:
            case 0x02360000:
                vec1[0] -= 40.0f;
                vec1[2] += 60.0f;
                break;
            case 0x02370000:
                vec1[2] -= 135.0f;
                break;
            case 0x018B0046:
            case 0x02380000:
                vec1[0] -= 40.0f;
                break;
            }
        }

        call_pp(func_01B0F560, p4AF0, vec1);
        call_pi(func_01B0F988, p4AF0, 0);
        call_pb1(func_01B0FB08, p4AF0, D_01B00F6C);

        call_func_01B13488_01(obj0, D_01B00F90);
        call_pp(func_01B0F8A8, p4AF0, &obj0->x);
        {
            float one900 = 1.0f;
            *(volatile float *)&obj0->w = one900;

            call_func_01B13FF0_v(obj1, D_01B00F90);
            call_pp(func_01B0F9C0, p4AF0, &obj1->x);

            if (MsGetBattleScene() == 0x02370000) {
                obj1->y -= 0x4000;
            }

            call_14ca8_1(p5600_loc, D_01B00F90, D_01B00D30, obj0, obj1, D_01B00CD0);
            {
                float m70_900 = -70.0f;
                call_pb1(func_01B14D30, p5600_loc, D_01B00F6C);

                call_pp(func_01B13488, &D_01B00FF0, D_01B00F90);
                {
                    VecObj_09641_b828 *p1020 = &D_01B01020;
                    D_01B00FF0.x = 0.0f;
                    D_01B00FF0.y = 0.0f;
                    D_01B00FF0.z = 0.0f;

                    call_13488_p(p1020, D_01B00F90, one900);
                    call_f138_p(p4AF0, &p1020->x);
                    call_func_01B13FF0_10(&D_01B01050, D_01B00F90);
                    call_14ca8_2(&D_01B01050, D_01B01080, D_01B00F90, p5600_loc, &D_01B00FF0, &D_01B01050, p1020);
                }
                call_pp(func_01B0F330, p4AF0, D_01B01080);
                call_p1(func_01B0F0C8, p4AF0);

                D_01B00FF0.x = 0.0f;
                D_01B00FF0.y = 0.0f;
                D_01B00FF0.z = 30.0f;
                MsEffectSetMotion(D_01B00B90, 0xDF);
                Ch_MotionSetHokan(p4AF0->p58, 0);

                call_d738_p(p43B0, D_01B00F90, 700.0f);

                vec1[0] = -2.0f;
                vec1[1] = -20.0f;
                vec1[2] = m70_900;
                vec1[3] = one900;
                sceVu0ApplyMatrix(vec1, p5600_loc->mtx, vec1);

                call_d648_p(p43B0, vec1, 0.01f);

                {
                    float f1;
                    float f0;
                    u8 *v1_hi;
                    register u8 *r3_ __asm__("$3"); /* DEBT(REG): pin to match ee-gcc allocation */
                    call_13488_v2(p5060, D_01B00F90);
                    f1 = -7.0f;
                    f0 = -10.0f;
                    __asm__("" : "+f"(f1), "+f"(f0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    v1_hi = (u8 *)0x01B00000;
                    p5060->x = f1;
                    p5060->y = f0;
                    __asm__ volatile("" : "+r"(v1_hi)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    r3_ = v1_hi + 0x51E0;
                    p5060->z = m70_900;
                    call_13ff0_p(r3_, D_01B00F90);
                    {
                        Msg6 m;
                        Msg6 *p = &m;
                        register u8 *r4 __asm__("$4"); /* DEBT(REG): pin to match ee-gcc allocation */
                        u8 *r2;
                        Msg6 *a0r;
                        r4 = (u8 *)0x01B00000;
                        r2 = (u8 *)0x01B00000;
                        __asm__ volatile("" : "+r"(r4), "+r"(r2)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                        r4 += 0x5060;
                        r2 += 0x0CD0;
                        m.a3 = r4;
                        r3_ = (u8 *)0x01B00000;
                        __asm__("" : "+r"(r3_)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                        *(void * volatile *)&p->a5 = r2;
                        r3_ += 0x51E0;
                        r2 = (u8 *)0x01B00000;
                        __asm__("" : "+r"(r3_), "+r"(r2)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                        *(volatile s32 *)&((RotObj_09641_b828 *)r3_)->x = 0;
                        *(volatile s32 *)&((RotObj_09641_b828 *)r3_)->y = 0;
                        __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                        r2 += 0x5B40;
                        *(volatile s32 *)&((RotObj_09641_b828 *)r3_)->z = 0;
                        a0r = p;
                        __asm__ volatile("" : "+r"(a0r)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                        m.a0 = r2;
                        r3_ = (u8 *)0x01B00000;
                        r2 = (u8 *)0x01B00000;
                        __asm__("" : "+r"(r3_), "+r"(r2)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                        p->a1 = D_01B00F90;
                        r3_ += 0x5600;
                        r2 += 0x51E0;
                        m.a2 = r3_;
                        m.a4 = r2;
                        func_01B14CA8(a0r);
                    }
                }
            }
            p5B40->b14C = 2;

            call_ppp(func_01B13958, p4D70, D_01B00F90, p5B40);
            p4D70->x = 0;
            p4D70->y = 0;
            p4D70->z = 130.0f;
            p4D70->w = one900;

            call_pi(EgoCam_set_target_damp, p43B0, 0);
            call_pp(EgoCam_set_target_src, p43B0, p4D70);

            vec1[0] = 0.0f;
            vec1[1] = 0.0f;
            vec2[0] = 0.0f;
            vec2[1] = 0.0f;
            call_pppi(EgoCam_start_screen_offset, p43B0, vec1, vec2, 0);
            call_pfii(EgoCam_start_depth_ramp, p43B0, 400.0f, 0, 0);

            if (MsGetBattleScene() != 0x02370000) {
                u8 *p = MsGetBattleList(16, &count);
                s32 i;
                for (i = 0; i < count; i++, p++) {
                    if (*p != D_01B00B90 && *p != D_01B00B84 && *p != 0xFF) {
                        MsSetChrVisible(*p, 0);
                    }
                }
            }

            call_pp(func_01B127D0, &D_01B04970, D_01B00FD0);
            D_01B04970.f6C = 0.5f;
            D_01B04970.f68 = 0.5f;
            D_01B04970.f64 = 0.5f;
            D_01B04970.f60 = 0.5f;
            D_01B04970.f38 = 0.5f;
            D_01B04970.f34 = 0.5f;
            D_01B04970.f30 = 0.5f;

            call_pif(EgoBgVal_start_fade, &D_01B04970, 0, 1.0f);
        }

        w->w38 = 0;
        w->state++;
    }
    /* fallthrough */
    case 901:
        w->w38 = 0;
        w->state++;
    /* fallthrough */
    case 902:
        p4D70->z -= 1.2f;
        if (w->w38 >= 70) {
            float one = 1.0f;
            float m70 = -70.0f;
            float f1 = -12.0f;
            float f0 = -25.0f;
            __asm__("" : "+f"(f1) : "f"(one), "f"(one), "f"(m70)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            __asm__("" : "+f"(f0) : "f"(f1), "r"(vec1)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            {
                void *a1 = p5600_loc->mtx;
                float *a0 = vec1;
                float *a2 = vec1;
                __asm__("" : "+r"(a1), "+r"(a0) : "f"(f0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */

                vec1[0] = f1;
                vec1[1] = f0;
                vec1[2] = m70;
                vec1[3] = one;
                sceVu0ApplyMatrix(a0, a1, a2);
            }

            call_func_01B0D648_r(p43B0, vec1, 0.01f);
            set_902_cam(p5060, p51E0, p4D70, p43B0, one, m70);
            call_pi(EgoCam_set_roll, p43B0, -2048);

            w->f1C = 0.0f;
            w->w38 = 0;
            w->state++;
        }
        break;
    case 903:
        p4D70->z += w->f1C;
        w->f1C += 0.1f;
        if (w->w38 >= 20) {
            vec1[0] = -7.0f;
            vec1[1] = -40.0f;
            vec1[2] = -70.0f;
            vec1[3] = 1.0f;
            sceVu0ApplyMatrix(vec1, (u8 *)p5B40 - 0x4A0, vec1);

            call_ppf(EgoCam_start_eye_ramp, p43B0, vec1, 1.0f);

            w->state++;
        }
        break;
    case 904:
        if (w->w38 >= 65) {
            vec1[0] = -7.0f;
            vec1[1] = -20.0f;
            vec1[2] = -70.0f;
            vec1[3] = 1.0f;
            sceVu0ApplyMatrix(vec1, (u8 *)p5B40 - 0x4A0, vec1);

            call_ppf(EgoCam_start_eye_ramp, p43B0, vec1, 0.4f);

            p4330->w3C = 0;
            call_piff(ego_color_scalar_fade_start, p4330, 0, 0.05f, 1.0f);

            w->state++;
        }
        break;
    case 905:
        break;
    case 10000:
        call_p1(EgoNode_detach, p43B0);
        call_p1(func_01B0D848, p43B0);
        call_p1(EgoListItm_unlink, arg->p0);
        break;
    }

    w->w38++;
    w->w34++;
}
