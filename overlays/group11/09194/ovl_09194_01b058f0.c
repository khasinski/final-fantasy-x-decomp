#include "energy_ray.h"
#include "model_light_fade.h"

#include "ovl_resident.h"
#include "externs.h"
typedef struct {
    void *p0;
    void *p4;
    float f8;
    float fC;
} Msg58F0;

typedef struct Obj12E0_s Obj12E0;

typedef struct {
    Obj12E0 *p0;
    Msg58F0 *p4;
} Msg2_58F0;

typedef struct {
    void *p0;
    void *p4;
} Msg2V_58F0;

typedef struct {
    u8 pad00[0x20];
    float pos[4]; /* 0x20 */
    u8 pad30[0x12C];
    void *p15C; /* 0x15C */
    u8 pad160[0x40];
    float f1A0; /* 0x1A0 */
    float f1A4; /* 0x1A4 */
    u8 pad1A8[0x34];
    float f1DC; /* 0x1DC */
    u8 pad1E0[0x20];
    s32 w200; /* 0x200 */
    s32 w204; /* 0x204 */
    u8 pad208[0x30];
    float f238; /* 0x238 */
    u8 pad23C[0x04];
    void *p240; /* 0x240 */
    u8 pad244[0x1C];
    s32 id260;  /* 0x260 */
    u8 b264;    /* 0x264 */
} CamObj58F0;

typedef struct {
    u8 pad00[0x20];
    float pos[4]; /* 0x20 */
} PosObj58F0;

typedef struct {
    u8 pad00[0x1C];
    u8 b1C;
    u8 pad1D[3];
    float f20;
} FadeObj58F0;

extern float D_01B00670[];
extern s32 D_01B00680;
extern u8 D_01B00690;
extern u8 D_01B00A98[];
extern u8 D_01B00B00[];
extern float D_01B00B80[16];
extern u8 D_01B00C00[];
extern u8 D_01B00CD0[];
extern PosObj58F0 D_01B00CE0;
extern CamObj58F0 D_01B00D10;
extern u8 D_01B00FC0[];
extern u8 D_01B00FD0[];
extern u8 D_01B00FE0[];
extern void *D_01B00FF0;
extern float D_01B0121C;
extern ModelLight D_01B01220;
extern FadeObj58F0 D_01B01550;
extern s32 D_01B01574;
extern s32 D_01B01578;
extern s32 D_01B0157C;
extern float D_01B01580;
extern float D_01B01590;
extern float D_01B01594;
extern float D_01B01598;
extern float D_01B0159C;
extern float D_01B015A0;
extern float D_01B015B0[4];

struct Chr;
extern void Ch_SetOrgMatrix(struct Chr *, float *);
extern void MsCameraSetRoll(s32, float);
extern void MsScreenOffset(float, float);
extern float MsGetChrGround(s32);
extern int MsGetChrMotionLevel(int);

extern void EgoNode_detach(void *);
extern void EgoCamera_init(void *);
extern void func_01B08538(void *);
extern void func_01B0BF88(void *);
extern void func_01B0C420(void *);
extern void func_01B0C6C0(void *);
extern void EgoBgVal_start_fade(LightFadeSetup *);
extern void EgoBgVal_start_fade_with_threshold(LightFadeWithThreshold *);

void energy_ray_camera_task(EgoTaskCall *call)
{
    union {
        float v[4];
        void *m[2];
    } u00;
    union {
        float v[4];
        Msg58F0 m;
        LightFadeWithThreshold light;
    } u10;
    struct {
        Obj12E0 *p0;
        Msg58F0 *p4;
        float f8;
        float fC;
    } m20;
    void *m30[1];
    void *m34[1];
    void *m38[1];
    void *m3C[1];
    void *m40[1];
    void *m44[1];
    void *m48[1];

    D_01B01580 += 1.0f / 30.0f;

retry:
    switch (D_01B01574) {
    case 0:
        u00.m[0] = &D_01B00D10;
        u00.m[1] = D_01B00A98;
        EgoCamera_init(u00.m);
        MsCameraSetScrDpt(D_01B00D10.id260, 600.0f);
        Ch_SetOrgMatrix(D_01B00FF0, D_01B00B80);
        MsEffectSetMotion(D_01B00680, 0xB9);
        D_01B01574++;
        /* fallthrough */
    case 1: {
        float invScale = 1.0f / D_01B0121C;
        D_01B00D10.p240 = D_01B00B00;
        D_01B00D10.b264 |= 1;
        u00.v[0] = invScale * 40000.0f;
        u00.v[1] = 0.0f;
        u00.v[2] = invScale * -50000.0f;
        u00.v[3] = 1.0f;
        sceVu0ApplyMatrix(D_01B00D10.pos, D_01B00C00, u00.v);
        D_01B00D10.pos[1] = MsGetChrGround(D_01B00680) - 8.0f;
        if (MsGetBattleScene() == 0x00D40000) {
            D_01B00D10.pos[1] -= 20.0f;
        }
        {
            u8 *p12e0 = D_01B012E0;
            u10.v[0] = invScale * 20000.0f;
            u10.v[1] = 0.0f;
            u10.v[2] = invScale * -25000.0f;
            u10.v[3] = 1.0f;
            sceVu0ApplyMatrix(u10.v, D_01B00C00, u10.v);
            if (MsGetSummonerNum(D_01B00680) == 0xFF) {
                u10.v[1] = MsGetChrGround(1);
            } else {
                u10.v[1] = MsGetChrGround(MsGetSummonerNum(D_01B00680));
            }
            {
                Msg2V_58F0 *p = (Msg2V_58F0 *)&m20;
                m20.p0 = (Obj12E0 *)p12e0;
                p->p4 = u10.v;
                func_01B0C420(p);
            }
            m30[0] = p12e0;
            func_01B0BF88(m30);
        }
        D_01B01574++;
        break;
    }
    case 2:
        D_01B00D10.pos[0] += 0.1f;
        if (D_01B01580 >= 1.3f) {
            D_01B01574 = 3;
        }
        break;
    case 3: {
        float invScale;
        {
            LightFadeSetup *p = &u10.light.fade;
            float half = 0.5f;
            register ModelLight *fog __asm__("$2") = &D_01B01220; /* DEBT(REG): Keep the light base and the divisor live during the fade setup. */
            register float denom __asm__("$f1") = D_01B0121C; /* DEBT(REG): Load the divisor into f1 before the fade rate. */
            float angle = 0.02f;
            fog->color[0] = half;
            invScale = 1.0f / denom;
            u10.light.fade.object = fog;
            p->rate = angle;
            fog->factors[2] = half;
            fog->factors[1] = half;
            fog->factors[0] = half;
            fog->color[2] = half;
            fog->color[1] = half;
            fog->factors[3] = half;
            u10.light.fade.mode = 0;
            EgoBgVal_start_fade(p);
        }
        {
            CamObj58F0 *cam = &D_01B00D10;
            Msg2_58F0 *p = (Msg2_58F0 *)&m20;
            int w200 = 0x1c78;
            cam->b264 &= 0xfc;
            cam->f1DC = D_01B00670[0];
            cam->p15C = D_01B00B00 + 0x60;
            cam->f1A4 = -12.0f;
            cam->w204 = 0x400;
            cam->f238 = invScale * -90000.0f;
            cam->w200 = w200;
            D_01B01578 = 0;
            D_01B01574++;
            m20.p0 = (Obj12E0 *)D_01B012E0;
            p->p4 = &u10.m;
            func_01B0C6C0(p);
            m20.p0 = (Obj12E0 *)D_01B012E0;
            p->p4 = &u10.m;
            func_01B0C420(p);
        }
        /* fallthrough */
    }
    case 4:
        D_01B00D10.f1DC -= 0.0015f;
        D_01B00D10.f1A0 -= 0.09f;
        D_01B00D10.w200 -= 0x82;
        D_01B00D10.w204 -= 0x64;
        if (D_01B01580 >= 4.5f) {
            D_01B01574++;
            D_01B01550.b1C = 0x40;
            D_01B01550.f20 = 0.9f;
        }
        break;
    case 5: {
        s32 cnt = D_01B01578;
        D_01B01578 = cnt + 1;
        D_01B00D10.f1DC = D_01B00670[0] + D_01B00670[1] * (float)cnt;
        D_01B00D10.w200 -= 0x64;
        D_01B00D10.w204 -= 0x64;
        if (cnt < 12) {
            break;
        }
        if (D_01B011E0 == 1) {
            D_01B01574 = 100;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        sceVu0Normalize(u10.v, D_01B00FC0);
        {
            Msg2V_58F0 *p = (Msg2V_58F0 *)&m20;
            m20.p0 = (Obj12E0 *)&D_01B00CE0;
            p->p4 = D_01B00A98;
            func_01B10348(p);
        }
        sceVu0CopyVector(D_01B00CE0.pos, D_01B00FD0);
        D_01B00CE0.pos[1] = D_01B00688;
        MsCameraSetScrDpt(D_01B00D10.id260, 600.0f);
        D_01B00D10.b264 |= 1;
        D_01B00D10.p15C = D_01B00830;
        D_01B00D10.f1DC = 1.0f;
        D_01B00D10.p240 = &D_01B00CE0;
        sceVu0CopyVector(D_01B00D10.pos, D_01B00FD0);
        D_01B00D10.pos[0] -= u10.v[0] * 90.0f;
        D_01B00D10.pos[2] -= u10.v[2] * 90.0f;
        D_01B00D10.pos[1] = D_01B00688 - 15.0f;
        {
            s32 area = MsGetBattleScene();
            if (area != 0x02470000) {
                if (area == 0x024A0000) {
                    D_01B00D10.pos[0] -= u10.v[0] * 30.0f;
                    D_01B00D10.pos[2] -= u10.v[2] * 30.0f;
                    D_01B00D10.pos[1] -= 100.0f;
                }
            } else {
                D_01B00D10.pos[0] -= u10.v[0] * 60.0f;
                D_01B00D10.pos[2] -= u10.v[2] * 60.0f;
                D_01B00D10.pos[1] -= 200.0f;
            }
        }
        if (D_01B011E0 == 2) {
            D_01B00D10.pos[1] -= 20.0f;
        }
        sceVu0Normalize(D_01B015B0, D_01B00FE0);
        sceVu0ScaleVector(D_01B015B0, D_01B015B0, 20.0f);
        D_01B01590 = 0.31415927f;
        D_01B01594 = 1.0f;
        D_01B01598 = 30.0f;
        D_01B0159C = 0.5f;
        D_01B015A0 = 0.5f;
        D_01B01574++;
        break;
    }
    case 6:
        D_01B00CE0.pos[0] += D_01B015B0[0];
        D_01B00CE0.pos[2] += D_01B015B0[2];
        D_01B01550.b1C = 0;
        D_01B01550.f20 = 1.0f;
        sceVu0ScaleVector(D_01B015B0, D_01B015B0, 0.75f);
        MsCameraSetRoll(D_01B00D10.id260, 0.31415927f - D_01B01590);
        D_01B01590 *= 0.9f;
        if (D_01B01580 >= 6.3f) {
            if (D_01B0157C != 0) {
                LightFadeWithThreshold *p = &u10.light;
                u10.light.fade.object = &D_01B01220;
                p->fade.rate = 0.02f;
                p->endThreshold = 1.0f;
                D_01B01220.factors[2] = 1.0f;
                D_01B01220.factors[1] = 1.0f;
                D_01B01220.factors[0] = 1.0f;
                D_01B01220.color[2] = 1.0f;
                D_01B01220.color[1] = 1.0f;
                D_01B01220.color[0] = 1.0f;
                D_01B01220.factors[3] = 1.0f;
                u10.light.fade.mode = 0;
                EgoBgVal_start_fade_with_threshold(p);
                D_01B0157C = 0;
            }
            D_01B01550.b1C = (u8)(s32)((D_01B015A0 + D_01B0159C) * 120.0f);
            MsScreenOffset(0.0f, (frnd() - 1.49f) * D_01B01598);
            D_01B01598 *= 0.9f;
            D_01B0159C *= 0.9f;
        }
        if (D_01B01580 >= 6.7f) {
            D_01B00CE0.pos[1] -= D_01B01594;
            D_01B01594 *= 0.9f;
        }
        if (D_01B01580 >= 7.5f) {
            D_01B015A0 *= 0.78f;
        }
        if (D_01B01580 >= 8.0f) {
            m34[0] = &D_01B00D10;
            func_01B08538(m34);
            m38[0] = &D_01B01550;
            EgoNode_detach(m38);
            m3C[0] = call->task;
            EgoListItm_unlink(m3C);
        }
        break;
    case 100: {
        float dist;
        float pushDist;
        float sideDist;
        float height;
        float speed;
        sceVu0Normalize(u10.v, D_01B00FC0);
        {
            Msg2V_58F0 *p = (Msg2V_58F0 *)&m20;
            p->p4 = D_01B00A98;
            m20.p0 = (Obj12E0 *)&D_01B00CE0;
            func_01B10348(p);
        }
        sceVu0CopyVector(D_01B00CE0.pos, D_01B00CD0);
        MsCameraSetScrDpt(D_01B00D10.id260, 800.0f);
        D_01B00D10.b264 |= 1;
        D_01B00D10.p15C = D_01B00830;
        D_01B00D10.f1DC = 1.0f;
        D_01B00D10.p240 = &D_01B00CE0;
        switch (D_01B011E4) {
        case 0x1089:
            speed = -5.0f;
            dist = -150.0f;
            height = 40.0f;
            pushDist = -80.0f;
            sideDist = 100.0f;
            break;
        case 0x1088:
            speed = 5.0f;
            dist = -170.0f;
            height = 40.0f;
            pushDist = 80.0f;
            sideDist = -100.0f;
            break;
        case 0x108C:
            speed = 5.0f;
            dist = -300.0f;
            height = 40.0f;
            pushDist = 80.0f;
            sideDist = -100.0f;
            break;
        default:
            switch (MsGetChrMotionLevel(D_01B00690)) {
            case 0:
                speed = 4.0f;
                dist = -600.0f;
                height = 40.0f;
                pushDist = 100.0f;
                sideDist = 130.0f;
                break;
            case 2:
                speed = 4.0f;
                dist = -600.0f;
                height = -50.0f;
                pushDist = 100.0f;
                sideDist = 130.0f;
                break;
            default:
                pushDist = 80.0f;
                speed = 4.0f;
                dist = -600.0f;
                sideDist = -50.0f;
                height = 80.0f;
                break;
            }
            break;
        }

        sceVu0CopyVector(D_01B00D10.pos, D_01B00CD0);
        D_01B00D10.pos[0] += u10.v[0] * dist;
        D_01B00D10.pos[2] += u10.v[2] * dist;
        D_01B00D10.pos[1] -= height;
        sceVu0Normalize(u10.v, D_01B00FC0);
        {
            float vx = u10.v[0];
            float vz = u10.v[2];
            u10.v[0] = vz;
            u10.v[1] = 0.0f;
            u10.v[2] = -vx;
            u10.v[3] = 0.0f;
        }
        sceVu0ScaleVector(u10.v, u10.v, sideDist);
        sceVu0AddVector(D_01B00D10.pos, D_01B00D10.pos, u10.v);
        sceVu0Normalize(D_01B015B0, D_01B00FE0);
        D_01B00CE0.pos[0] += D_01B015B0[0] * pushDist;
        D_01B00CE0.pos[2] += D_01B015B0[2] * pushDist;
        sceVu0ScaleVector(D_01B015B0, D_01B015B0, speed);
        MsCameraSetRoll(D_01B00D10.id260, 0.23561947f);
        D_01B01594 = 1.0f;
        D_01B01598 = 60.0f;
        D_01B0159C = 0.5f;
        D_01B015A0 = 0.5f;
        D_01B01574++;
        /* fallthrough */
    }
    case 101:
        D_01B00CE0.pos[0] -= D_01B015B0[0];
        D_01B00CE0.pos[2] -= D_01B015B0[2];
        D_01B01550.b1C = 0;
        D_01B01550.f20 = 1.0f;
        sceVu0ScaleVector(D_01B015B0, D_01B015B0, 0.95f);
        if (D_01B01580 >= 6.3f) {
            if (D_01B0157C != 0) {
                LightFadeWithThreshold *p = (LightFadeWithThreshold *)&m20;
                D_01B01220.factors[3] = 1.0f;
                D_01B01220.factors[2] = 1.0f;
                D_01B01220.factors[1] = 1.0f;
                D_01B01220.factors[0] = 1.0f;
                D_01B01220.color[2] = 1.0f;
                D_01B01220.color[1] = 1.0f;
                D_01B01220.color[0] = 1.0f;
                p->fade.object = &D_01B01220;
                p->fade.rate = 0.02f;
                p->endThreshold = 1.0f;
                m20.p4 = 0;
                EgoBgVal_start_fade_with_threshold(p);
                D_01B0157C = 0;
            }
            D_01B01550.b1C = (u8)(s32)((D_01B015A0 + D_01B0159C) * 120.0f);
            MsScreenOffset(0.0f, (frnd() - 1.49f) * D_01B01598);
            D_01B01598 *= 0.9f;
            D_01B0159C *= 0.9f;
        }
        if (D_01B01580 >= 6.7f) {
            D_01B00CE0.pos[1] -= D_01B01594;
            D_01B01594 *= 0.9f;
        }
        if (D_01B01580 >= 7.0f) {
            D_01B015A0 *= 0.78f;
        }
        if (D_01B01580 >= 7.5f) {
            m40[0] = &D_01B00D10;
            func_01B08538(m40);
            m44[0] = &D_01B01550;
            EgoNode_detach(m44);
            m48[0] = call->task;
            EgoListItm_unlink(m48);
        }
        break;
    }
}
