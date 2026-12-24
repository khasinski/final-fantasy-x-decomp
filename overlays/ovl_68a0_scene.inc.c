#include "common.h"

typedef union {
    u8 b[4];
    float f;
    void *p;
    s32 i;
} Alias32_68A0;

typedef struct {
    u8 pad0[0x18];
    float f18;          /* 0x18 */
    float f1C;          /* 0x1C */
    u32 f20;            /* 0x20 */
    float f24;          /* 0x24 */
    float f28;          /* 0x28 */
    u8 pad2C[4];
    u8 f30[0x12C];      /* 0x30 */
    void *f15C;         /* 0x15C */
    u8 pad160[0x10];
    void *f170;         /* 0x170 */
    u8 pad174[0x0C];
    u8 f180[0x148];     /* 0x180 */
    u8 *f2C8;           /* 0x2C8 */
    u8 f2CC;            /* 0x2CC */
    u8 pad2CD[3];
    u8 f2D0[0x20];      /* 0x2D0 */
    s32 f2F0;           /* 0x2F0 */
    s32 f2F4;           /* 0x2F4 */
    s32 f2F8;           /* 0x2F8 */
    u8 pad2FC[4];
    u8 f300[0x20];      /* 0x300 */
    s32 f320;           /* 0x320 */
    s32 f324;           /* 0x324 */
    s32 f328;           /* 0x328 */
    u8 pad32C[4];
    u8 f330[0x20];      /* 0x330 */
    float f350;         /* 0x350 */
    float f354;         /* 0x354 */
    float f358;         /* 0x358 */
    float f35C;         /* 0x35C */
    u8 f360[0x20];      /* 0x360 */
    float f380;         /* 0x380 */
    float f384;         /* 0x384 */
    float f388;         /* 0x388 */
    float f38C;         /* 0x38C */
    u8 f390[0x1C];      /* 0x390 */
    u8 f3AC;            /* 0x3AC */
    u8 pad3AD[3];
    float f3B0;         /* 0x3B0 */
    s32 f3B4;           /* 0x3B4 */
    u8 pad3B8[8];
    u8 f3C0[0x10];      /* 0x3C0 */
} Obj68A0;

typedef struct {
    void *f00;          /* 0x00 */
    Obj68A0 *f04;       /* 0x04 */
} Arg68A0;

typedef struct {
    u8 pad0[0x160];
    void *f160;         /* 0x160 */
    void *f164;         /* 0x164 */
    u8 pad168[8];
    float f170;         /* 0x170 */
    s32 f174;           /* 0x174 */
} CamObj68A0;

typedef struct {
    u8 pad0[0x30];
    float f30;          /* 0x30 */
    float f34;          /* 0x34 */
    float f38;          /* 0x38 */
    u8 pad3C[0x24];
    float f60;          /* 0x60 */
    float f64;          /* 0x64 */
    float f68;          /* 0x68 */
    float f6C;          /* 0x6C */
} FadeObj68A0;

typedef struct {
    u8 pad0[0x20];
    float f20;          /* 0x20 */
    float f24;          /* 0x24 */
    float f28;          /* 0x28 */
    float f2C;          /* 0x2C */
    float f30;          /* 0x30 */
    float f34;          /* 0x34 */
    float f38;          /* 0x38 */
    float f3C;          /* 0x3C */
    u8 pad40[0x20];
    float f60;          /* 0x60 */
    float f64;          /* 0x64 */
    u8 pad68[0x10];
    u8 f78;             /* 0x78 */
} BlurCtrl68A0;

typedef struct {
    void *f00;
    s32 f04;
    float f08;
    float f0C;
} MsgFade68A0;

typedef struct {
    void *f00;
    void *f04;
    s32 f08;
    u8 f0C;
} MsgD818;

extern void *g_model_se_oef2;
extern s32 g_caster_id;
extern u8 g_target_ids;
extern u8 g_root_pos[];
extern u8 g_ego_unit_scale[];
extern u8 g_root_mat[];
extern s32 g_camera_state;
extern u8 g_scene_root[];
extern u8 g_precam_scene_root[];
extern u8 g_effect_root[];
extern u8 g_precam_effect_root[];
extern CamObj68A0 g_camera_mat;
extern float g_above_caster_pos_y;
extern u8 g_scene_origin_pos_mat[];
extern u8 g_prop_pair_origin_mat_0[];
extern u8 g_prop_pair_origin_mat_1[];
extern u8 g_scene_origin_mat[];
extern u8 g_prop_mat[];
extern u8 g_caster_rot[];
extern u8 g_caster_mat[];
extern u8 g_caster_bone_pos[];
extern u8 g_target_mat[];
extern u8 g_target_ego_chr[];
extern FadeObj68A0 g_bg_light;
extern BlurCtrl68A0 g_screen_blur;

extern void anima_summon_viewport_start(void *, void *);
extern void EgdBlur_init_zero_flag(void *);
extern void EgdBlur_detach(void *);
extern void EgdBlur2_init(void *);
extern void EgdBlur2_free(void *);
extern void EgdBlur2_detach(void *);
extern void ego_color_scalar_fade_start(void *);
extern void EgoCamMat_init(void *);
extern void EgoChr_cloth_reset_thunk(void *);
extern void EgoChr_set_hide_thunk(void *);
extern void EgoChr_set_org_mtx_thunk(void *);
extern void EgoChr_init(void *);
extern void EgoBgVal_init(void *);
extern void EgoBgVal_start_fade(void *);
extern void EgoBgVal_start_fade_with_threshold(void *);
extern void EgoVec_init(void *);
extern void EgoIVec_init(void *);
extern void EgoAddIVec_init(void *);
extern void EgoStdMat_init(void *);
extern void EgoListItm_unlink(void *);

extern void MsEffectSetSpeed(s32, s32);
extern void MsCameraSetScrDpt(s32, float);
extern void MsCameraSetRoll(s32, float);
extern u32 yiGetDrawMask(void);
extern void yiSetDrawMask(u32);
extern int MsSetChrVisibleAppear(s32, s32);
extern void MsSetChrVisible(s32, s32);
extern void MsSetChrShadow(s32, s32);
extern int MsEffectSetMotion(s32, s32);
extern float frnd(void);
extern void MsScreenOffset(float, float);
extern void MsScreenOffsetID(s32, float, float);
struct Oef2Hdr;
extern void *op_oef2_a_get(struct Oef2Hdr *, int, int);
extern void TkSetVibrateStream(int a, int b, void *c);
extern s32 MsGetBattleScene(void);

void OVL_68A0_FUNC(Arg68A0 *arg0) {
    union {
        void *p[10];
        MsgFade68A0 mf;
        MsgD818 md;
    } msg;
    void *msg30;
    void *msg34;
    void *msg38;
    void *msg3C;
    void *msg40;
    Obj68A0 *s7 = arg0->f04;
    u8 *p2840 = g_target_ego_chr;
    float t18;
    float t1C;
    u32 cnt;

    t18 = s7->f18 + (1.0f / 30.0f);
    t1C = s7->f1C + (1.0f / 30.0f);
    cnt = s7->f20 + 1;
    s7->f18 = t18;
    s7->f1C = t1C;
    s7->f20 = cnt;

    switch (g_camera_state) {
        case 0:
            MsEffectSetSpeed(g_caster_id, 0x100);
            msg.p[0] = s7->f2D0;
            msg.p[1] = g_precam_scene_root;
            EgoIVec_init(&msg);
            {
                void *ra = s7->f180;
                void *rc = g_scene_origin_mat;
                void *rd = g_root_pos;
                register void **m __asm__("$2"); /* DEBT(REG): pin to match ee-gcc allocation */
                u8 *rf;
                __asm__("" : "+r"(ra) : : "$2"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                msg.p[4] = ra;
                m = &msg.p[4];
                __asm__("" : "+r"(m) : "m"(msg.p[4])); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                __asm__("" : "+r"(rc), "+r"(rd) : "r"(m)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                s7->f2F0 = 0;
                s7->f2F4 = 0;
                __asm__("" : "+r"(m) : "m"(s7->f2F0), "m"(s7->f2F4)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                rf = g_ego_unit_scale;
                s7->f2F8 = 0;
                __asm__("" : "+r"(rc), "+r"(rd), "+r"(m), "+r"(rf) : "m"(s7->f2F8)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                m[2] = rc;
                m[3] = rd;
                msg.p[8] = s7->f2D0;
                m[1] = g_precam_scene_root;
                m[5] = rf;
                EgoStdMat_init(m);
            }
            s7->f2CC = 1;
            msg.p[0] = s7->f330;
            msg.p[1] = g_precam_scene_root;
            EgoVec_init(&msg);
            s7->f35C = 1.0f;

            msg.p[0] = s7->f360;
            msg.p[1] = g_precam_scene_root;
            EgoVec_init(&msg);
            s7->f38C = 1.0f;

            msg.p[0] = &g_camera_mat;
            msg.p[1] = g_precam_scene_root;
            msg.p[2] = g_root_mat;
            msg.p[3] = 0;
            msg.p[4] = 0;
            msg.p[5] = 0;
            msg.p[6] = s7->f360;
            msg.p[7] = g_prop_mat;
            msg.p[8] = s7->f330;
            msg.p[9] = g_root_mat;
            EgoCamMat_init(&msg);
            g_camera_mat.f170 = 1.0f;
            MsCameraSetScrDpt(g_camera_mat.f174, 900.0f);

            msg.p[0] = s7->f390;
            msg.p[1] = g_effect_root;
            EgdBlur_init_zero_flag(&msg);
            s7->f3AC = 0x30;
            s7->f3B0 = 1.0f;

            msg.p[0] = &g_screen_blur;
            msg.p[1] = g_effect_root;
            msg.p[2] = g_caster_bone_pos;
            msg.p[3] = g_root_mat;
            EgdBlur2_init(&msg);

            yiSetDrawMask(yiGetDrawMask() & ~4U);

            msg.p[0] = &g_bg_light;
            msg.p[1] = g_precam_effect_root;
            EgoBgVal_init(&msg);

            s7->f380 = 0.0f;
            s7->f384 = OVL_68A0_C12;
            s7->f388 = 0.0f;
            s7->f350 = 4000.0f;
            s7->f354 = OVL_68A0_C5;
            s7->f358 = -10000.0f;
            g_camera_mat.f160 = g_target_mat;
            g_camera_mat.f164 = g_target_mat;
            g_camera_mat.f170 = 1.0f;
            g_bg_light.f30 = g_bg_light.f34 = g_bg_light.f38 =
            g_bg_light.f60 = g_bg_light.f64 = g_bg_light.f68 = g_bg_light.f6C = 0.0f;
            msg.mf.f00 = &g_bg_light;
            msg.mf.f04 = 0;
            msg.mf.f08 = 0.02f;
            EgoBgVal_start_fade(&msg);

            MsSetChrVisibleAppear(g_caster_id, 1);
            MsSetChrVisible(g_caster_id, 0);
            MsSetChrShadow(g_caster_id, 0);

            msg.md.f00 = p2840;
            msg.md.f04 = g_scene_root;
            msg.md.f08 = g_target_ids;
            msg.md.f0C = 0;
            EgoChr_init(&msg);

            msg.p[0] = p2840;
            msg.p[1] = g_target_mat;
            EgoChr_set_org_mtx_thunk(&msg);

            msg30 = p2840;
            EgoChr_cloth_reset_thunk(&msg30);

#ifdef OVL_68A0_VARIANT_9577
            g_camera_state++;
#else
            MsEffectSetMotion(g_target_ids, 0xB9);
            {
                s32 t = g_camera_state + 1;
                g_camera_state = t;
            }
#endif
            s7->f20 = 0;
            break;

        case 1:
            s7->f384 += 50.0f;
            s7->f358 -= 600.0f;
            if (cnt >= 0x28) {
                s7->f384 = g_above_caster_pos_y * 1000.0f;
                g_camera_state = 2;
                g_camera_mat.f160 = g_target_mat;
                g_camera_mat.f170 = 0.003f;
            }
            break;

        case 2:
            break;

        case 90:
            s7->f3AC = 1;
            MsCameraSetScrDpt(g_camera_mat.f174, 650.0f);
            s7->f380 = 0.0f;
            s7->f384 = 90000.0f;
            s7->f388 = 0.0f;
            s7->f350 = 35.0f;
            s7->f354 = -520.0f;
            s7->f358 = 35.0f;
            g_camera_mat.f160 = g_prop_mat;
            g_camera_mat.f164 = g_scene_origin_pos_mat;
            g_camera_mat.f170 = 1.0f;
            g_camera_state++;
            break;

        case 91:
            g_bg_light.f6C = 0.5f;
            g_bg_light.f68 = 0.5f;
            g_bg_light.f64 = 0.5f;
            g_bg_light.f60 = 0.5f;
            g_bg_light.f38 = 0.5f;
            g_bg_light.f34 = 0.5f;
            g_bg_light.f30 = 0.5f;
            msg.mf.f00 = &g_bg_light;
            msg.mf.f04 = 1;
            msg.mf.f08 = 0.02f;
            EgoBgVal_start_fade(&msg);
            g_camera_mat.f170 = 0.2f;
            s7->f1C = 0.0f;
            MsCameraSetRoll(g_camera_mat.f174, 0.47123894f);
            s7->f3B0 = 0.95f;
            g_camera_state++;
            break;

        case 92:
            s7->f354 += 2.2f;
            if (t1C < 2.0f) {
                break;
            }
            s7->f3AC = (u8)(s32)((t1C - 2.0f) * 37.0f);
            if (t1C >= 3.0f) {
                g_camera_state++;
            }
            break;

        case 93:
            break;

        case 10:
            yiSetDrawMask(yiGetDrawMask() | 4U);
            MsCameraSetScrDpt(g_camera_mat.f174, 330.0f);
            s7->f3AC = 0;
            s7->f2F4 -= 0x4000;
            s7->f384 = -5.0f;
            s7->f380 = 0.0f;
            s7->f388 = 0.0f;
            s7->f350 = 0.0f;
            g_camera_mat.f160 = g_scene_origin_mat;
            g_camera_mat.f164 = g_scene_origin_mat;
            g_camera_mat.f170 = 1.0f;
            MsCameraSetRoll(g_camera_mat.f174, 0.0f);
            s7->f3AC = 0x55;
            s7->f24 = 30.0f;
            s7->f1C = 0.0f;
            s7->f28 = 1.0f;
            s7->f3B0 = 1.0f;
            g_camera_state++;
        case 11:
            msg.p[0] = s7->f300;
            msg.p[1] = s7->f2D0;
            EgoAddIVec_init(&msg);
            {
                float d = 1.0f - s7->f28;
                s7->f320 = 0;
                s7->f324 = 0;
                s7->f328 = 0;
                g_camera_mat.f164 = s7->f180;
                s7->f354 = -40.0f - d * 20.0f;
                s7->f358 = d * 40.0f + 30.0f;
                s7->f28 *= 0.85f;
                g_camera_state++;
            }
            break;

        case 12:
            break;

        case 100:
#ifdef OVL_68A0_VARIANT_9577
            if (MsGetBattleScene() == 0x024B0005) {
                s7->f2F4 = 0;
            }
            g_camera_state++;
#else
            g_camera_state = 101;
#endif
        case 101:
            {
                float d = 1.0f - s7->f28;
                s7->f324++;
                s7->f354 = -40.0f - d * 20.0f;
                s7->f358 = d * 40.0f + 30.0f;
                s7->f28 *= 0.9f;
                if (s7->f3AC >= 3) {
                    float r = (frnd() - 1.49f) * s7->f24;
                    MsScreenOffset(r, r);
                    s7->f24 *= 0.9f;
                    s7->f3AC = (u8)(s32)((float)s7->f3AC * 0.98f);
                    break;
                }
                MsScreenOffset(0.0f, 0.0f);
                s7->f3AC = 1;
                g_camera_state++;
            }
        case 102:
            s7->f324++;
            if (s7->f324 >= 0x80) {
                g_camera_state++;
            }
            break;

        case 103:
            break;

        case 20:
            MsCameraSetScrDpt(g_camera_mat.f174, 650.0f);
            s7->f384 = -50.0f;
            s7->f354 = -55.0f;
            s7->f358 = 70.0f;
            s7->f380 = 0.0f;
            s7->f388 = 0.0f;
            s7->f350 = 0.0f;
            g_camera_mat.f160 = g_scene_origin_pos_mat;
            g_camera_mat.f164 = g_scene_origin_pos_mat;
            g_camera_mat.f170 = 1.0f;
            s7->f3AC = 0x70;
            s7->f3B4 = 1;
            g_camera_state++;
            break;

        case 21:
            break;

        case 30:
            {
                float c10 = -10.0f;
                float c7500 = -7500.0f;
                float c45000 = -45000.0f;
                s7->f358 = c45000;
                s7->f384 = c10;
                s7->f354 = c7500;
                s7->f380 = 0.0f;
                s7->f388 = 0.0f;
                s7->f350 = 0.0f;
                g_camera_mat.f170 = 1.0f;
                g_camera_mat.f160 = g_scene_origin_pos_mat;
                g_camera_mat.f164 = g_caster_mat;
                s7->f3AC = 1;
                s7->f3B4 = 0;
                s7->f28 = 20.0f;
                MsScreenOffsetID(g_camera_mat.f174, 20.0f, 0.0f);
                MsCameraSetScrDpt(g_camera_mat.f174, 850.0f);
                g_camera_state++;
            }
            break;

        case 31:
            s7->f28 -= 0.5f;
            MsScreenOffsetID(g_camera_mat.f174, s7->f28, 0.0f);
            break;

        case 40:
            s7->f380 = -100.0f;
            s7->f384 = 0.0f;
            s7->f388 = 120.0f;
            s7->f350 = 30.0f;
            s7->f354 = -10.0f;
            s7->f358 = 160.0f;
            s7->f3B4 = 0;
            g_camera_mat.f160 = g_prop_pair_origin_mat_1;
            g_camera_mat.f164 = g_prop_pair_origin_mat_1;
            g_camera_mat.f170 = 1.0f;
            MsScreenOffset(0.0f, 0.0f);
            g_camera_state++;
            break;

        case 50:
            s7->f380 = 100.0f;
            s7->f384 = 0.0f;
            s7->f388 = 100.0f;
            s7->f350 = -30.0f;
            s7->f354 = -10.0f;
            s7->f358 = 160.0f;
            g_camera_mat.f160 = g_prop_pair_origin_mat_0;
            g_camera_mat.f164 = g_prop_pair_origin_mat_0;
            g_camera_mat.f170 = 1.0f;
            g_camera_state = 51;
            break;

        case 41:
        case 51:
            s7->f388 -= 4.0f;
            break;

        case 60:
            TkSetVibrateStream(7, 2, op_oef2_a_get(g_model_se_oef2, 5, 0));
            g_camera_state++;
        case 61:
            msg.p[0] = s7->f30;
            msg.p[1] = g_precam_scene_root;
            msg.p[2] = g_scene_origin_pos_mat;
            msg.p[3] = g_root_pos;
            msg.p[4] = g_caster_rot;
            msg.p[5] = g_ego_unit_scale;
            EgoStdMat_init(&msg);
            {
#ifdef OVL_68A0_VARIANT_9577
                CamObj68A0 *p0bd0 = &g_camera_mat;
                u8 *p1d60 = g_scene_origin_mat;
                s7->f380 = 0.0f;
                s7->f384 = 30.0f;
                s7->f388 = 0.0f;
                p0bd0->f160 = s7->f30;
                s7->f2C8 = g_caster_rot;
                p0bd0->f164 = p1d60;
#else
                u8 *p1d60 = g_scene_origin_mat;
                CamObj68A0 *p0bd0 = &g_camera_mat;
                s7->f380 = 0.0f;
                s7->f384 = 30.0f;
                s7->f388 = 0.0f;
                s7->f2C8 = g_caster_rot;
                p0bd0->f160 = s7->f30;
                p0bd0->f164 = p1d60;
#endif
            }
#ifdef OVL_68A0_VARIANT_9577
            s7->f350 = 30.0f;
            s7->f354 = -70.0f;
            s7->f358 = -150.0f;
#else
            switch (MsGetBattleScene()) {
                case 0x01BE0000:
                case 0x01BE0001:
                case 0x01BE0002:
                case 0x01BE0003:
                case 0x01BE0004:
                case 0x01BE0005:
                case 0x01BE0006:
                case 0x01BE0007:
                case 0x02050000:
                    s7->f350 = 30.0f;
                    s7->f354 = -90.0f;
                    s7->f358 = -70.0f;
                    break;
                default:
                    s7->f350 = 30.0f;
                    s7->f354 = -70.0f;
                    s7->f358 = -200.0f;
                    break;
            }
#endif
            g_camera_mat.f170 = 1.0f;
            g_camera_state++;
            break;

        case 62:
            g_camera_state = 63;
            s7->f384 -= 0.5f;
            break;

        case 63:
            {
                float c128 = 128.0f;
                g_screen_blur.f78 = 0;
                g_screen_blur.f28 = c128;
                g_screen_blur.f24 = c128;
                g_screen_blur.f20 = c128;
                g_screen_blur.f2C = 0.0f;
                g_screen_blur.f38 = c128;
                g_screen_blur.f34 = c128;
                g_screen_blur.f30 = c128;
                g_screen_blur.f3C = 78.0f;
                g_screen_blur.f60 = 1.0f;
                g_screen_blur.f64 = 0.975f;
            }
            msg.mf.f00 = &g_screen_blur;
            msg.mf.f04 = 1;
            msg.mf.f08 = 0.05f;
            msg.mf.f0C = 0.05f;
            ego_color_scalar_fade_start(&msg);
            s7->f384 -= 0.5f;
            g_camera_state++;
        case 64:
            s7->f384 -= 0.5f;
            break;

        case 70:
            g_camera_state = 71;
            s7->f15C = g_root_mat;
            s7->f170 = g_caster_bone_pos;
            s7->f350 = 30.0f;
            s7->f354 = -20.0f;
            s7->f358 = -80.0f;
            s7->f384 = 0.0f;
            s7->f1C = 0.0f;
            break;

        case 71:
            if (t1C >= 2.0f) {
#ifdef OVL_68A0_VARIANT_9577
                g_camera_state = 72;
#else
                msg.p[0] = p2840;
                msg.p[1] = 0;
                EgoChr_set_hide_thunk(&msg);
                MsEffectSetMotion(g_target_ids, 0xB8);
                anima_summon_viewport_start(s7->f3C0, g_target_mat);
                g_camera_state++;
#endif
            }
            break;

        case 72:
            break;

        case 80:
            g_screen_blur.f38 = 128.0f;
            g_screen_blur.f34 = 128.0f;
            g_screen_blur.f3C = 0.0f;
            g_screen_blur.f30 = 128.0f;
            msg.mf.f00 = &g_screen_blur;
            msg.mf.f04 = 1;
            msg.mf.f08 = 0.05f;
            msg.mf.f0C = 0.05f;
            ego_color_scalar_fade_start(&msg);
            g_camera_state++;
            break;

        case 81:
            g_camera_state = 82;
            break;

        case 82:
            break;

        case 110:
            MsCameraSetScrDpt(g_camera_mat.f174, 1024.0f);
            MsScreenOffset(0.0f, 0.0f);
            s7->f380 = 0.0f;
            s7->f384 = -70.0f;
            s7->f388 = 0.0f;
            s7->f350 = 50.0f;
            s7->f354 = -150.0f;
            s7->f358 = -100.0f;
            g_camera_mat.f160 = g_scene_origin_pos_mat;
            g_camera_mat.f164 = g_scene_origin_mat;
            g_camera_mat.f170 = 0.1f;
            g_bg_light.f6C = 1.0f;
            g_bg_light.f68 = 1.0f;
            g_bg_light.f64 = 1.0f;
            g_bg_light.f60 = 1.0f;
            g_bg_light.f38 = 1.0f;
            g_bg_light.f34 = 1.0f;
            g_bg_light.f30 = 1.0f;
            msg.mf.f00 = &g_bg_light;
            msg.mf.f04 = 0;
            msg.mf.f08 = 0.01f;
            msg.mf.f0C = 1.0f;
            EgoBgVal_start_fade_with_threshold(&msg);
            g_camera_state++;
            break;

        case 111:
            {
                float c128 = 128.0f;
                float c32 = 32.0f;
                float c60 = 60.0f;
                g_screen_blur.f2C = c32;
                g_screen_blur.f38 = c128;
                g_screen_blur.f34 = c128;
                g_screen_blur.f30 = c128;
                g_screen_blur.f3C = c60;
                g_screen_blur.f60 = 0.85f;
                g_screen_blur.f64 = 0.97f;
            }
            msg.mf.f00 = &g_screen_blur;
            msg.mf.f04 = 1;
            msg.mf.f08 = 0.1f;
            msg.mf.f0C = 0.1f;
            ego_color_scalar_fade_start(&msg);
            s7->f20 = 0;
            g_camera_state++;
        case 112:
            if (s7->f20 >= 0x4B) {
                g_screen_blur.f64 = 0.9f;
                g_screen_blur.f3C = 0.0f;
                msg.mf.f00 = &g_screen_blur;
                msg.mf.f04 = 1;
                msg.mf.f08 = (1.0f / 15.0f);
                msg.mf.f0C = (1.0f / 15.0f);
                ego_color_scalar_fade_start(&msg);
                s7->f20 = 0;
                g_camera_state++;
            }
            break;

        case 113:
            break;

        case 10000:
            msg34 = &g_screen_blur;
            EgdBlur2_detach(&msg34);
            msg38 = &g_screen_blur;
            EgdBlur2_free(&msg38);
            msg3C = s7->f390;
            EgdBlur_detach(&msg3C);
            msg40 = arg0->f00;
            EgoListItm_unlink(&msg40);
            break;
    }
}
