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

extern float g_camera_dist_scale_ramp[];
extern s32 D_01B00680;
extern u8 g_target_ids;
extern u8 g_precam_scene_root[];
extern u8 g_caster_pos[];
extern float g_caster_local_mtx[16];
extern u8 g_caster_world_mtx[];
extern u8 g_target_center_vec[];
extern PosObj58F0 g_camera_look_at;
extern CamObj58F0 g_camera;
extern u8 g_caster_to_target[];
extern u8 g_beam_sweep_start[];
extern u8 g_beam_sweep_vec[];
extern void *g_caster_chr;
extern float g_caster_data_scale;
extern ModelLight g_bg_light;
extern FadeObj58F0 g_screen_blur;
extern s32 g_step;
extern s32 g_camera_step_frames;
extern s32 g_bg_light_restore_pending;
extern float g_time;
extern float g_camera_roll_remaining;
extern float g_camera_look_at_rise_speed;
extern float g_screen_shake_amplitude;
extern float g_blur_impact_strength;
extern float g_blur_hold_strength;
extern float g_camera_look_at_velocity[4];

struct Chr;
extern void Ch_SetOrgMatrix(struct Chr *, float *);
extern void MsCameraSetRoll(s32, float);
extern void MsScreenOffset(float, float);
extern float MsGetChrGround(s32);
extern int MsGetChrMotionLevel(int);

extern void EgoNode_detach(void *);
extern void EgoCamera_init(void *);
extern void EgoCamera_free(void *);
extern void EgoChr_cloth_reset_thunk(void *);
extern void EgoChr_set_pos_thunk(void *);
extern void EgoChr_get_btl_pos_thunk(void *);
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

    g_time += 1.0f / 30.0f;

retry:
    switch (g_step) {
    case 0:
        u00.m[0] = &g_camera;
        u00.m[1] = g_precam_scene_root;
        EgoCamera_init(u00.m);
        MsCameraSetScrDpt(g_camera.id260, 600.0f);
        Ch_SetOrgMatrix(g_caster_chr, g_caster_local_mtx);
        MsEffectSetMotion(D_01B00680, 0xB9);
        g_step++;
        /* fallthrough */
    case 1: {
        float invScale = 1.0f / g_caster_data_scale;
        g_camera.p240 = g_caster_pos;
        g_camera.b264 |= 1;
        u00.v[0] = invScale * 40000.0f;
        u00.v[1] = 0.0f;
        u00.v[2] = invScale * -50000.0f;
        u00.v[3] = 1.0f;
        sceVu0ApplyMatrix(g_camera.pos, g_caster_world_mtx, u00.v);
        g_camera.pos[1] = MsGetChrGround(D_01B00680) - 8.0f;
        if (MsGetBattleScene() == 0x00D40000) {
            g_camera.pos[1] -= 20.0f;
        }
        {
            u8 *p12e0 = D_01B012E0;
            u10.v[0] = invScale * 20000.0f;
            u10.v[1] = 0.0f;
            u10.v[2] = invScale * -25000.0f;
            u10.v[3] = 1.0f;
            sceVu0ApplyMatrix(u10.v, g_caster_world_mtx, u10.v);
            if (MsGetSummonerNum(D_01B00680) == 0xFF) {
                u10.v[1] = MsGetChrGround(1);
            } else {
                u10.v[1] = MsGetChrGround(MsGetSummonerNum(D_01B00680));
            }
            {
                Msg2V_58F0 *p = (Msg2V_58F0 *)&m20;
                m20.p0 = (Obj12E0 *)p12e0;
                p->p4 = u10.v;
                EgoChr_set_pos_thunk(p);
            }
            m30[0] = p12e0;
            EgoChr_cloth_reset_thunk(m30);
        }
        g_step++;
        break;
    }
    case 2:
        g_camera.pos[0] += 0.1f;
        if (g_time >= 1.3f) {
            g_step = 3;
        }
        break;
    case 3: {
        float invScale;
        {
            LightFadeSetup *p = &u10.light.fade;
            float half = 0.5f;
            register ModelLight *fog __asm__("$2") = &g_bg_light; /* DEBT(REG): Keep the light base and the divisor live during the fade setup. */
            register float denom __asm__("$f1") = g_caster_data_scale; /* DEBT(REG): Load the divisor into f1 before the fade rate. */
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
            CamObj58F0 *cam = &g_camera;
            Msg2_58F0 *p = (Msg2_58F0 *)&m20;
            int w200 = 0x1c78;
            cam->b264 &= 0xfc;
            cam->f1DC = g_camera_dist_scale_ramp[0];
            cam->p15C = g_caster_pos + 0x60;
            cam->f1A4 = -12.0f;
            cam->w204 = 0x400;
            cam->f238 = invScale * -90000.0f;
            cam->w200 = w200;
            g_camera_step_frames = 0;
            g_step++;
            m20.p0 = (Obj12E0 *)D_01B012E0;
            p->p4 = &u10.m;
            EgoChr_get_btl_pos_thunk(p);
            m20.p0 = (Obj12E0 *)D_01B012E0;
            p->p4 = &u10.m;
            EgoChr_set_pos_thunk(p);
        }
        /* fallthrough */
    }
    case 4:
        g_camera.f1DC -= 0.0015f;
        g_camera.f1A0 -= 0.09f;
        g_camera.w200 -= 0x82;
        g_camera.w204 -= 0x64;
        if (g_time >= 4.5f) {
            g_step++;
            g_screen_blur.b1C = 0x40;
            g_screen_blur.f20 = 0.9f;
        }
        break;
    case 5: {
        s32 cnt = g_camera_step_frames;
        g_camera_step_frames = cnt + 1;
        g_camera.f1DC = g_camera_dist_scale_ramp[0] + g_camera_dist_scale_ramp[1] * (float)cnt;
        g_camera.w200 -= 0x64;
        g_camera.w204 -= 0x64;
        if (cnt < 12) {
            break;
        }
        if (g_target_model_kind == 1) {
            g_step = 100;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        sceVu0Normalize(u10.v, g_caster_to_target);
        {
            Msg2V_58F0 *p = (Msg2V_58F0 *)&m20;
            m20.p0 = (Obj12E0 *)&g_camera_look_at;
            p->p4 = g_precam_scene_root;
            func_01B10348(p);
        }
        sceVu0CopyVector(g_camera_look_at.pos, g_beam_sweep_start);
        g_camera_look_at.pos[1] = g_caster_ground_y;
        MsCameraSetScrDpt(g_camera.id260, 600.0f);
        g_camera.b264 |= 1;
        g_camera.p15C = D_01B00830;
        g_camera.f1DC = 1.0f;
        g_camera.p240 = &g_camera_look_at;
        sceVu0CopyVector(g_camera.pos, g_beam_sweep_start);
        g_camera.pos[0] -= u10.v[0] * 90.0f;
        g_camera.pos[2] -= u10.v[2] * 90.0f;
        g_camera.pos[1] = g_caster_ground_y - 15.0f;
        {
            s32 area = MsGetBattleScene();
            if (area != 0x02470000) {
                if (area == 0x024A0000) {
                    g_camera.pos[0] -= u10.v[0] * 30.0f;
                    g_camera.pos[2] -= u10.v[2] * 30.0f;
                    g_camera.pos[1] -= 100.0f;
                }
            } else {
                g_camera.pos[0] -= u10.v[0] * 60.0f;
                g_camera.pos[2] -= u10.v[2] * 60.0f;
                g_camera.pos[1] -= 200.0f;
            }
        }
        if (g_target_model_kind == 2) {
            g_camera.pos[1] -= 20.0f;
        }
        sceVu0Normalize(g_camera_look_at_velocity, g_beam_sweep_vec);
        sceVu0ScaleVector(g_camera_look_at_velocity, g_camera_look_at_velocity, 20.0f);
        g_camera_roll_remaining = 0.31415927f;
        g_camera_look_at_rise_speed = 1.0f;
        g_screen_shake_amplitude = 30.0f;
        g_blur_impact_strength = 0.5f;
        g_blur_hold_strength = 0.5f;
        g_step++;
        break;
    }
    case 6:
        g_camera_look_at.pos[0] += g_camera_look_at_velocity[0];
        g_camera_look_at.pos[2] += g_camera_look_at_velocity[2];
        g_screen_blur.b1C = 0;
        g_screen_blur.f20 = 1.0f;
        sceVu0ScaleVector(g_camera_look_at_velocity, g_camera_look_at_velocity, 0.75f);
        MsCameraSetRoll(g_camera.id260, 0.31415927f - g_camera_roll_remaining);
        g_camera_roll_remaining *= 0.9f;
        if (g_time >= 6.3f) {
            if (g_bg_light_restore_pending != 0) {
                LightFadeWithThreshold *p = &u10.light;
                u10.light.fade.object = &g_bg_light;
                p->fade.rate = 0.02f;
                p->endThreshold = 1.0f;
                g_bg_light.factors[2] = 1.0f;
                g_bg_light.factors[1] = 1.0f;
                g_bg_light.factors[0] = 1.0f;
                g_bg_light.color[2] = 1.0f;
                g_bg_light.color[1] = 1.0f;
                g_bg_light.color[0] = 1.0f;
                g_bg_light.factors[3] = 1.0f;
                u10.light.fade.mode = 0;
                EgoBgVal_start_fade_with_threshold(p);
                g_bg_light_restore_pending = 0;
            }
            g_screen_blur.b1C = (u8)(s32)((g_blur_hold_strength + g_blur_impact_strength) * 120.0f);
            MsScreenOffset(0.0f, (frnd() - 1.49f) * g_screen_shake_amplitude);
            g_screen_shake_amplitude *= 0.9f;
            g_blur_impact_strength *= 0.9f;
        }
        if (g_time >= 6.7f) {
            g_camera_look_at.pos[1] -= g_camera_look_at_rise_speed;
            g_camera_look_at_rise_speed *= 0.9f;
        }
        if (g_time >= 7.5f) {
            g_blur_hold_strength *= 0.78f;
        }
        if (g_time >= 8.0f) {
            m34[0] = &g_camera;
            EgoCamera_free(m34);
            m38[0] = &g_screen_blur;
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
        sceVu0Normalize(u10.v, g_caster_to_target);
        {
            Msg2V_58F0 *p = (Msg2V_58F0 *)&m20;
            p->p4 = g_precam_scene_root;
            m20.p0 = (Obj12E0 *)&g_camera_look_at;
            func_01B10348(p);
        }
        sceVu0CopyVector(g_camera_look_at.pos, g_target_center_vec);
        MsCameraSetScrDpt(g_camera.id260, 800.0f);
        g_camera.b264 |= 1;
        g_camera.p15C = D_01B00830;
        g_camera.f1DC = 1.0f;
        g_camera.p240 = &g_camera_look_at;
        switch (g_target_model_id) {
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
            switch (MsGetChrMotionLevel(g_target_ids)) {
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

        sceVu0CopyVector(g_camera.pos, g_target_center_vec);
        g_camera.pos[0] += u10.v[0] * dist;
        g_camera.pos[2] += u10.v[2] * dist;
        g_camera.pos[1] -= height;
        sceVu0Normalize(u10.v, g_caster_to_target);
        {
            float vx = u10.v[0];
            float vz = u10.v[2];
            u10.v[0] = vz;
            u10.v[1] = 0.0f;
            u10.v[2] = -vx;
            u10.v[3] = 0.0f;
        }
        sceVu0ScaleVector(u10.v, u10.v, sideDist);
        sceVu0AddVector(g_camera.pos, g_camera.pos, u10.v);
        sceVu0Normalize(g_camera_look_at_velocity, g_beam_sweep_vec);
        g_camera_look_at.pos[0] += g_camera_look_at_velocity[0] * pushDist;
        g_camera_look_at.pos[2] += g_camera_look_at_velocity[2] * pushDist;
        sceVu0ScaleVector(g_camera_look_at_velocity, g_camera_look_at_velocity, speed);
        MsCameraSetRoll(g_camera.id260, 0.23561947f);
        g_camera_look_at_rise_speed = 1.0f;
        g_screen_shake_amplitude = 60.0f;
        g_blur_impact_strength = 0.5f;
        g_blur_hold_strength = 0.5f;
        g_step++;
        /* fallthrough */
    }
    case 101:
        g_camera_look_at.pos[0] -= g_camera_look_at_velocity[0];
        g_camera_look_at.pos[2] -= g_camera_look_at_velocity[2];
        g_screen_blur.b1C = 0;
        g_screen_blur.f20 = 1.0f;
        sceVu0ScaleVector(g_camera_look_at_velocity, g_camera_look_at_velocity, 0.95f);
        if (g_time >= 6.3f) {
            if (g_bg_light_restore_pending != 0) {
                LightFadeWithThreshold *p = (LightFadeWithThreshold *)&m20;
                g_bg_light.factors[3] = 1.0f;
                g_bg_light.factors[2] = 1.0f;
                g_bg_light.factors[1] = 1.0f;
                g_bg_light.factors[0] = 1.0f;
                g_bg_light.color[2] = 1.0f;
                g_bg_light.color[1] = 1.0f;
                g_bg_light.color[0] = 1.0f;
                p->fade.object = &g_bg_light;
                p->fade.rate = 0.02f;
                p->endThreshold = 1.0f;
                m20.p4 = 0;
                EgoBgVal_start_fade_with_threshold(p);
                g_bg_light_restore_pending = 0;
            }
            g_screen_blur.b1C = (u8)(s32)((g_blur_hold_strength + g_blur_impact_strength) * 120.0f);
            MsScreenOffset(0.0f, (frnd() - 1.49f) * g_screen_shake_amplitude);
            g_screen_shake_amplitude *= 0.9f;
            g_blur_impact_strength *= 0.9f;
        }
        if (g_time >= 6.7f) {
            g_camera_look_at.pos[1] -= g_camera_look_at_rise_speed;
            g_camera_look_at_rise_speed *= 0.9f;
        }
        if (g_time >= 7.0f) {
            g_blur_hold_strength *= 0.78f;
        }
        if (g_time >= 7.5f) {
            m40[0] = &g_camera;
            EgoCamera_free(m40);
            m44[0] = &g_screen_blur;
            EgoNode_detach(m44);
            m48[0] = call->task;
            EgoListItm_unlink(m48);
        }
        break;
    }
}
