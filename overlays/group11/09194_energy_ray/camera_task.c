#include "shared/particle/beam/energy_ray_scene.h"
#include "shared/light/model_light_fade.h"

#include "shared/battle/resident_api.h"
#include "shared/battle/aeon_attack_scene_globals.h"

typedef struct Summoner Summoner;

/* Position of a character, for EgoChr_get_btl_pos_thunk and EgoChr_set_pos_thunk */
typedef struct {
    Summoner *chr;
    float *position;
} ChrPosition;

typedef struct {
    void *object;
    void *arg;
} ObjectMessage;

typedef struct {
    EgoNode node;
    u8 alpha;
    u8 pad1D[3];
    float zoom;
} ScreenBlur;

extern float g_camera_dist_scale_ramp[];
extern s32 g_caster_id;
extern u8 g_target_ids;
extern EgoNode g_precam_scene_root;
extern u8 g_caster_pos[];
extern float g_caster_local_mtx[16];
extern u8 g_caster_world_mtx[];
extern u8 g_target_center_vec[];
extern EgoVec g_camera_look_at;
extern EgoCamera g_camera;
extern u8 g_caster_to_target[];
extern u8 g_beam_sweep_start[];
extern u8 g_beam_sweep_vec[];
extern void *g_caster_chr;
extern float g_caster_data_scale;
extern ModelLight g_bg_light;
extern ScreenBlur g_screen_blur;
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
extern void EgoCamera_init(EgoCameraInit *);
extern void EgoCamera_free(EgoCamera **);
extern void EgoChr_cloth_reset_thunk(void *);
extern void EgoChr_set_pos_thunk(void *);
extern void EgoChr_get_btl_pos_thunk(void *);
extern void EgoBgVal_start_fade(LightFadeSetup *);
extern void EgoBgVal_start_fade_with_threshold(LightFadeWithThreshold *);

void energy_ray_camera_task(EgoTaskCall *call)
{
    union {
        float v[4];
        EgoCameraInit init;
    } offset;
    union {
        float v[4];
        LightFadeWithThreshold light;
    } vec;
    struct {
        Summoner *object;
        void *arg;
        float f8;
        float fC;
    } message;
    void *clothReset[1];
    EgoCamera *freedCamera[1];
    void *detachedBlur[1];
    void *endedTask[1];
    EgoCamera *freedTargetCamera[1];
    void *detachedTargetBlur[1];
    void *endedTargetTask[1];
    ModelLight *light;

    g_time += 1.0f / 30.0f;

retry:
    switch (g_step) {
    case 0:
        offset.init.obj = &g_camera;
        offset.init.parent = &g_precam_scene_root;
        EgoCamera_init(&offset.init);
        MsCameraSetScrDpt(g_camera.id, 600.0f);
        Ch_SetOrgMatrix(g_caster_chr, g_caster_local_mtx);
        MsEffectSetMotion(g_caster_id, 0xB9);
        g_step++;
        /* fallthrough */
    case 1: {
        float invScale = 1.0f / g_caster_data_scale;
        g_camera.target = (EgoVec *)g_caster_pos;
        g_camera.flags |= EGO_CAMERA_TARGET;
        offset.v[0] = invScale * 40000.0f;
        offset.v[1] = 0.0f;
        offset.v[2] = invScale * -50000.0f;
        offset.v[3] = 1.0f;
        sceVu0ApplyMatrix(&g_camera.eye.v, g_caster_world_mtx, offset.v);
        g_camera.eye.v.y = MsGetChrGround(g_caster_id) - 8.0f;
        if (MsGetBattleScene() == 0x00D40000) {
            g_camera.eye.v.y -= 20.0f;
        }
        {
            u8 *summoner = D_01B012E0;
            vec.v[0] = invScale * 20000.0f;
            vec.v[1] = 0.0f;
            vec.v[2] = invScale * -25000.0f;
            vec.v[3] = 1.0f;
            sceVu0ApplyMatrix(vec.v, g_caster_world_mtx, vec.v);
            if (MsGetSummonerNum(g_caster_id) == 0xFF) {
                vec.v[1] = MsGetChrGround(1);
            } else {
                vec.v[1] = MsGetChrGround(MsGetSummonerNum(g_caster_id));
            }
            {
                ObjectMessage *p = (ObjectMessage *)&message;
                message.object = (Summoner *)summoner;
                p->arg = vec.v;
                EgoChr_set_pos_thunk(p);
            }
            clothReset[0] = summoner;
            EgoChr_cloth_reset_thunk(clothReset);
        }
        g_step++;
        break;
    }
    case 2:
        g_camera.eye.v.x += 0.1f;
        if (g_time >= 1.3f) {
            g_step = 3;
        }
        break;
    case 3: {
        float invScale;
        {
            LightFadeSetup *p = &vec.light.fade;
            light = &g_bg_light;
            {
                register float denom __asm__("$f1") = g_caster_data_scale; /* DEBT(REG): Load the divisor into f1 before the fade rate (life 10 vs 7 in local-alloc). */
                light->color[0] = 0.5f;
                invScale = 1.0f / denom;
                vec.light.fade.object = light;
                p->rate = 0.02f;
                light->factors[2] = 0.5f;
                light->factors[1] = 0.5f;
                light->factors[0] = 0.5f;
                light->color[2] = 0.5f;
                light->color[1] = 0.5f;
                light->factors[3] = 0.5f;
                vec.light.fade.mode = 0;
                EgoBgVal_start_fade(p);
            }
        }
        {
            EgoCamera *cam = &g_camera;
            ChrPosition *p = (ChrPosition *)&message;
            int pitch = 0x1c78;
            cam->flags &= (u8)~(EGO_CAMERA_TARGET | EGO_CAMERA_FIXED_TARGET);
            cam->scale.v.w = g_camera_dist_scale_ramp[0];
            cam->transform.parent = (EgoStdMat *)(g_caster_pos + 0x60);
            cam->position.v.y = -12.0f;
            cam->rotation.v.y = 0x400;
            cam->offset.v.z = invScale * -90000.0f;
            cam->rotation.v.x = pitch;
            g_camera_step_frames = 0;
            g_step++;
            message.object = (Summoner *)D_01B012E0;
            p->position = vec.v;
            EgoChr_get_btl_pos_thunk(p);
            message.object = (Summoner *)D_01B012E0;
            p->position = vec.v;
            EgoChr_set_pos_thunk(p);
        }
        /* fallthrough */
    }
    case 4:
        g_camera.scale.v.w -= 0.0015f;
        g_camera.position.v.x -= 0.09f;
        g_camera.rotation.v.x -= 0x82;
        g_camera.rotation.v.y -= 0x64;
        if (g_time >= 4.5f) {
            g_step++;
            g_screen_blur.alpha = 0x40;
            g_screen_blur.zoom = 0.9f;
        }
        break;
    case 5: {
        s32 cnt = g_camera_step_frames;
        g_camera_step_frames = cnt + 1;
        g_camera.scale.v.w = g_camera_dist_scale_ramp[0] + g_camera_dist_scale_ramp[1] * (float)cnt;
        g_camera.rotation.v.x -= 0x64;
        g_camera.rotation.v.y -= 0x64;
        if (cnt < 12) {
            break;
        }
        if (g_target_model_kind == 1) {
            g_step = 100;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        sceVu0Normalize(vec.v, g_caster_to_target);
        {
            ObjectMessage *p = (ObjectMessage *)&message;
            message.object = (Summoner *)&g_camera_look_at;
            p->arg = &g_precam_scene_root;
            EgoVec_init(p);
        }
        sceVu0CopyVector(&g_camera_look_at.v, g_beam_sweep_start);
        g_camera_look_at.v.y = g_caster_ground_y;
        MsCameraSetScrDpt(g_camera.id, 600.0f);
        g_camera.flags |= EGO_CAMERA_TARGET;
        g_camera.transform.parent = (EgoStdMat *)D_01B00830;
        g_camera.scale.v.w = 1.0f;
        g_camera.target = &g_camera_look_at;
        sceVu0CopyVector(&g_camera.eye.v, g_beam_sweep_start);
        g_camera.eye.v.x -= vec.v[0] * 90.0f;
        g_camera.eye.v.z -= vec.v[2] * 90.0f;
        g_camera.eye.v.y = g_caster_ground_y - 15.0f;
        {
            s32 area = MsGetBattleScene();
            if (area != 0x02470000) {
                if (area == 0x024A0000) {
                    g_camera.eye.v.x -= vec.v[0] * 30.0f;
                    g_camera.eye.v.z -= vec.v[2] * 30.0f;
                    g_camera.eye.v.y -= 100.0f;
                }
            } else {
                g_camera.eye.v.x -= vec.v[0] * 60.0f;
                g_camera.eye.v.z -= vec.v[2] * 60.0f;
                g_camera.eye.v.y -= 200.0f;
            }
        }
        if (g_target_model_kind == 2) {
            g_camera.eye.v.y -= 20.0f;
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
        g_camera_look_at.v.x += g_camera_look_at_velocity[0];
        g_camera_look_at.v.z += g_camera_look_at_velocity[2];
        g_screen_blur.alpha = 0;
        g_screen_blur.zoom = 1.0f;
        sceVu0ScaleVector(g_camera_look_at_velocity, g_camera_look_at_velocity, 0.75f);
        MsCameraSetRoll(g_camera.id, 0.31415927f - g_camera_roll_remaining);
        g_camera_roll_remaining *= 0.9f;
        if (g_time >= 6.3f) {
            if (g_bg_light_restore_pending != 0) {
                LightFadeWithThreshold *p = &vec.light;
                light = &g_bg_light;
                vec.light.fade.object = light;
                p->fade.rate = 0.02f;
                p->endThreshold = 1.0f;
                light->factors[2] = 1.0f;
                light->factors[1] = 1.0f;
                light->factors[0] = 1.0f;
                light->color[2] = 1.0f;
                light->color[1] = 1.0f;
                light->color[0] = 1.0f;
                light->factors[3] = 1.0f;
                vec.light.fade.mode = 0;
                EgoBgVal_start_fade_with_threshold(p);
                g_bg_light_restore_pending = 0;
            }
            g_screen_blur.alpha = (u8)(s32)((g_blur_hold_strength + g_blur_impact_strength) * 120.0f);
            MsScreenOffset(0.0f, (frnd() - 1.49f) * g_screen_shake_amplitude);
            g_screen_shake_amplitude *= 0.9f;
            g_blur_impact_strength *= 0.9f;
        }
        if (g_time >= 6.7f) {
            g_camera_look_at.v.y -= g_camera_look_at_rise_speed;
            g_camera_look_at_rise_speed *= 0.9f;
        }
        if (g_time >= 7.5f) {
            g_blur_hold_strength *= 0.78f;
        }
        if (g_time >= 8.0f) {
            freedCamera[0] = &g_camera;
            EgoCamera_free(freedCamera);
            detachedBlur[0] = &g_screen_blur;
            EgoNode_detach(detachedBlur);
            endedTask[0] = call->task;
            EgoListItm_unlink(endedTask);
        }
        break;
    case 100: {
        float dist;
        float pushDist;
        float sideDist;
        float height;
        float speed;
        sceVu0Normalize(vec.v, g_caster_to_target);
        {
            ObjectMessage *p = (ObjectMessage *)&message;
            p->arg = &g_precam_scene_root;
            message.object = (Summoner *)&g_camera_look_at;
            EgoVec_init(p);
        }
        sceVu0CopyVector(&g_camera_look_at.v, g_target_center_vec);
        MsCameraSetScrDpt(g_camera.id, 800.0f);
        g_camera.flags |= EGO_CAMERA_TARGET;
        g_camera.transform.parent = (EgoStdMat *)D_01B00830;
        g_camera.scale.v.w = 1.0f;
        g_camera.target = &g_camera_look_at;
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

        sceVu0CopyVector(&g_camera.eye.v, g_target_center_vec);
        g_camera.eye.v.x += vec.v[0] * dist;
        g_camera.eye.v.z += vec.v[2] * dist;
        g_camera.eye.v.y -= height;
        sceVu0Normalize(vec.v, g_caster_to_target);
        {
            float vx = vec.v[0];
            float vz = vec.v[2];
            vec.v[0] = vz;
            vec.v[1] = 0.0f;
            vec.v[2] = -vx;
            vec.v[3] = 0.0f;
        }
        sceVu0ScaleVector(vec.v, vec.v, sideDist);
        sceVu0AddVector(&g_camera.eye.v, &g_camera.eye.v, vec.v);
        sceVu0Normalize(g_camera_look_at_velocity, g_beam_sweep_vec);
        g_camera_look_at.v.x += g_camera_look_at_velocity[0] * pushDist;
        g_camera_look_at.v.z += g_camera_look_at_velocity[2] * pushDist;
        sceVu0ScaleVector(g_camera_look_at_velocity, g_camera_look_at_velocity, speed);
        MsCameraSetRoll(g_camera.id, 0.23561947f);
        g_camera_look_at_rise_speed = 1.0f;
        g_screen_shake_amplitude = 60.0f;
        g_blur_impact_strength = 0.5f;
        g_blur_hold_strength = 0.5f;
        g_step++;
        /* fallthrough */
    }
    case 101:
        g_camera_look_at.v.x -= g_camera_look_at_velocity[0];
        g_camera_look_at.v.z -= g_camera_look_at_velocity[2];
        g_screen_blur.alpha = 0;
        g_screen_blur.zoom = 1.0f;
        sceVu0ScaleVector(g_camera_look_at_velocity, g_camera_look_at_velocity, 0.95f);
        if (g_time >= 6.3f) {
            if (g_bg_light_restore_pending != 0) {
                LightFadeWithThreshold *p = (LightFadeWithThreshold *)&message;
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
                message.arg = 0;
                EgoBgVal_start_fade_with_threshold(p);
                g_bg_light_restore_pending = 0;
            }
            g_screen_blur.alpha = (u8)(s32)((g_blur_hold_strength + g_blur_impact_strength) * 120.0f);
            MsScreenOffset(0.0f, (frnd() - 1.49f) * g_screen_shake_amplitude);
            g_screen_shake_amplitude *= 0.9f;
            g_blur_impact_strength *= 0.9f;
        }
        if (g_time >= 6.7f) {
            g_camera_look_at.v.y -= g_camera_look_at_rise_speed;
            g_camera_look_at_rise_speed *= 0.9f;
        }
        if (g_time >= 7.0f) {
            g_blur_hold_strength *= 0.78f;
        }
        if (g_time >= 7.5f) {
            freedTargetCamera[0] = &g_camera;
            EgoCamera_free(freedTargetCamera);
            detachedTargetBlur[0] = &g_screen_blur;
            EgoNode_detach(detachedTargetBlur);
            endedTargetTask[0] = call->task;
            EgoListItm_unlink(endedTargetTask);
        }
        break;
    }
}
