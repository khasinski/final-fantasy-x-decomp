#include "common.h"

#include "ovl_resident.h"
typedef struct {
    u8 pad0[0x18];
    float f18;          /* 0x18 */
    float f1C;          /* 0x1C */
    u32 f20;            /* 0x20 */
    u8 pad24[0x0C];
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
    u8 f300[0x30];      /* 0x300 */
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
    u8 pad3B4[0x0C];
    u8 f3C0[0x10];      /* 0x3C0 */
} Obj6780;

typedef struct {
    void *f00;          /* 0x00 */
    Obj6780 *f04;       /* 0x04 */
} Arg6780;

typedef struct {
    u8 pad0[0x160];
    void *f160;         /* 0x160 */
    u8 *f164;           /* 0x164 */
    u8 pad168[8];
    float f170;         /* 0x170 */
    s32 f174;           /* 0x174 */
} CamObj6780;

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
} FadeObj6780;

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
} BlurCtrl6780;

typedef struct {
    void *f00;
    s32 f04;
    float f08;
    float f0C;
} MsgFade6780;

extern void *g_sound_oef2;
extern s32 g_caster_id;
extern u8 g_target_ids;
extern u8 g_root_pos[];
extern u8 g_ego_unit_scale[];
extern u8 g_root_mat[];
extern s32 g_camera_state;
extern u8 g_precam_scene_root[];
extern u8 g_effect_root[];
extern u8 g_precam_effect_root[];
extern CamObj6780 g_camera_mat;
extern u8 g_scene_origin_pos_mat[];
extern u8 g_scene_origin_mat[];
extern u8 g_anima_mat[];
extern u8 g_caster_rot[];
extern u8 g_caster_bone_pos[];
extern u8 g_target_mat[];
extern u8 g_target_ego_chr[];
extern FadeObj6780 g_bg_light;
extern BlurCtrl6780 g_screen_blur;

extern void anima_summon_viewport_start(void *, void *);
extern void EgdBlur_init_zero_flag(void *);
extern void EgdBlur_detach(void *);
extern void EgdBlur2_init(void *);
extern void EgdBlur2_free(void *);
extern void EgdBlur2_detach(void *);
extern void ego_color_scalar_fade_start(void *);
extern void dark_anima_summon_battle_effect_init(void *);
extern void EgoChr_set_hide_thunk(void *);
extern void EgoChr_set_org_mtx_thunk(void *);
extern void EgoBgVal_init(void *);
extern void EgoBgVal_start_fade(void *);
extern void EgoBgVal_start_fade_with_threshold(void *);
extern void EgoVec_init(void *);
extern int EgoIVec_init(void *);
extern void EgoStdMat_init(void *);
extern void EgoListItm_unlink(void *);

extern void MsEffectSetSpeed(s32, s32);
extern int MsSetChrVisibleAppear(s32, s32);
extern int MsSetChrShadow(s32, s32);
extern void MsScreenOffset(float, float);

void unused_anima_summon_camera_task(Arg6780 *arg0) {
    union {
        void *p[10];
        MsgFade6780 mf;
    } msg;
    s32 count;
    void *msg34;
    void *msg38;
    void *msg3C;
    void *msg40;
    Obj6780 *fp = arg0->f04;
    u8 *p2830 = g_target_ego_chr;

    fp->f18 += (1.0f / 30.0f);
    fp->f1C += (1.0f / 30.0f);
    fp->f20++;

    switch (g_camera_state) {
        case 60:
            MsEffectSetSpeed(g_caster_id, 0x100);
            TkSetVibrateStream(7, 2, op_oef2_a_get(g_sound_oef2, 5, 0));
            MsSetChrVisibleAppear(g_caster_id, 1);
            MsSetChrVisible(g_caster_id, 0);
            MsSetChrShadow(g_caster_id, 0);

            msg.p[0] = p2830;
            msg.p[1] = g_target_mat;
            EgoChr_set_org_mtx_thunk(&msg);

            msg.p[0] = fp->f2D0;
            msg.p[1] = g_precam_scene_root;
            EgoIVec_init(&msg);

            {
                u8 *p1d50 = g_scene_origin_mat;
                u8 *p0860 = g_root_pos;
                register u8 *p0890 __asm__("$19") = g_ego_unit_scale; /* DEBT(REG): pin to match ee-gcc register allocation */
                void **m = &msg.p[4];
                msg.p[4] = fp->f180;
                fp->f2F0 = 0;
                fp->f2F4 = 0;
                fp->f2F8 = 0;
                msg.p[8] = fp->f2D0;
                m[1] = g_precam_scene_root;
                m[2] = p1d50;
                m[3] = p0860;
                m[5] = p0890;
                EgoStdMat_init(m);
            }

            fp->f2CC = 1;
            msg.p[0] = fp->f330;
            msg.p[1] = g_precam_scene_root;
            EgoVec_init(&msg);
            fp->f35C = 1.0f;

            msg.p[0] = fp->f360;
            msg.p[1] = g_precam_scene_root;
            EgoVec_init(&msg);
            fp->f38C = 1.0f;

            msg.p[0] = &g_camera_mat;
            msg.p[1] = g_precam_scene_root;
            msg.p[2] = g_root_mat;
            msg.p[3] = 0;
            msg.p[4] = 0;
            msg.p[5] = 0;
            msg.p[6] = fp->f360;
            msg.p[7] = g_anima_mat;
            msg.p[8] = fp->f330;
            msg.p[9] = g_root_mat;
            dark_anima_summon_battle_effect_init(&msg);
            g_camera_mat.f170 = 1.0f;
            MsCameraSetScrDpt(g_camera_mat.f174, 900.0f);

            msg.p[0] = &g_bg_light;
            msg.p[1] = g_precam_effect_root;
            EgoBgVal_init(&msg);
            g_bg_light.f6C = 0.5f;
            g_bg_light.f68 = 0.5f;
            g_bg_light.f64 = 0.5f;
            g_bg_light.f60 = 0.5f;
            g_bg_light.f38 = 0.5f;
            g_bg_light.f34 = 0.5f;
            g_bg_light.f30 = 0.5f;
            msg.mf.f00 = &g_bg_light;
            msg.mf.f04 = 0;
            msg.mf.f08 = 1.0f;
            EgoBgVal_start_fade(&msg);

            msg.p[0] = fp->f30;
            msg.p[1] = g_precam_scene_root;
            msg.p[2] = g_scene_origin_pos_mat;
            msg.p[3] = g_root_pos;
            msg.p[4] = g_caster_rot;
            msg.p[5] = g_ego_unit_scale;
            EgoStdMat_init(&msg);

            {
                fp->f2C8 = g_caster_rot;
                fp->f380 = 0.0f;
                fp->f384 = 30.0f;
                fp->f388 = 0.0f;
                g_camera_mat.f160 = fp->f30;
                g_camera_mat.f164 = g_scene_origin_mat;
            }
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
                    fp->f350 = 30.0f;
                    fp->f354 = -90.0f;
                    fp->f358 = -70.0f;
                    break;
                default:
                    fp->f350 = 30.0f;
                    fp->f354 = -70.0f;
                    fp->f358 = -200.0f;
                    break;
            }
            {
                u8 *list = MsGetBattleList(0xB, &count);
                s32 i;
                for (i = 0; i < count; i++) {
                    MsSetChrVisible(*list++, 0);
                }
            }
            g_camera_mat.f170 = 1.0f;
            g_camera_state++;
            break;

        case 61:
            msg.p[0] = fp->f390;
            msg.p[1] = g_effect_root;
            EgdBlur_init_zero_flag(&msg);
            fp->f3AC = 0x30;
            fp->f3B0 = 1.0f;
            msg.p[0] = &g_screen_blur;
            msg.p[1] = g_effect_root;
            msg.p[2] = g_caster_bone_pos;
            msg.p[3] = g_root_mat;
            EgdBlur2_init(&msg);
            g_camera_state++;
            break;

        case 62:
            fp->f384 -= 0.5f;
            g_camera_state++;
            break;

        case 63:
            g_screen_blur.f78 = 0;
            g_screen_blur.f28 = 128.0f;
            g_screen_blur.f24 = 128.0f;
            g_screen_blur.f20 = 128.0f;
            g_screen_blur.f2C = 0.0f;
            g_screen_blur.f38 = 128.0f;
            g_screen_blur.f34 = 128.0f;
            g_screen_blur.f30 = 128.0f;
            g_screen_blur.f3C = 78.0f;
            g_screen_blur.f60 = 1.0f;
            g_screen_blur.f64 = 0.975f;
            msg.mf.f00 = &g_screen_blur;
            msg.mf.f04 = 1;
            msg.mf.f08 = 0.05f;
            msg.mf.f0C = 0.05f;
            ego_color_scalar_fade_start(&msg);
            fp->f384 -= 0.5f;
            g_camera_state++;

        case 64:
            fp->f384 -= 0.5f;
            break;

        case 70:
            fp->f15C = g_root_mat;
            fp->f170 = g_caster_bone_pos;
            fp->f350 = 30.0f;
            fp->f354 = -20.0f;
            fp->f358 = -80.0f;
            fp->f384 = 0.0f;
            fp->f1C = 0.0f;
            g_camera_state = 71;
            break;

        case 71:
            if (fp->f1C >= 2.0f) {
                msg.p[0] = p2830;
                msg.p[1] = 0;
                EgoChr_set_hide_thunk(&msg);
                MsEffectSetMotion(g_target_ids, 0xB8);
                anima_summon_viewport_start(fp->f3C0, g_target_mat);
                g_camera_state++;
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
            fp->f380 = 0.0f;
            fp->f384 = -70.0f;
            fp->f388 = 0.0f;
            fp->f350 = 50.0f;
            fp->f354 = -150.0f;
            fp->f358 = -100.0f;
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
            fp->f20 = 0;
            g_camera_state++;

        case 112:
            if (fp->f20 >= 0x4B) {
                g_screen_blur.f64 = 0.9f;
                g_screen_blur.f3C = 0.0f;
                msg.mf.f00 = &g_screen_blur;
                msg.mf.f04 = 1;
                msg.mf.f08 = (1.0f / 15.0f);
                msg.mf.f0C = (1.0f / 15.0f);
                ego_color_scalar_fade_start(&msg);
                fp->f20 = 0;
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
            msg3C = fp->f390;
            EgdBlur_detach(&msg3C);
            msg40 = arg0->f00;
            EgoListItm_unlink(&msg40);
            break;
    }
}
