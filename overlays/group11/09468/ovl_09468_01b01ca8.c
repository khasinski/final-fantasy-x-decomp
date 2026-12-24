/* Scene_09468_01b01ca8 controller at 0x01B01CA8. It starts the target group and camera, centres the
 * camera target on the selected targets, fades in, hides every battle character that
 * is not a target, runs the second effect wave and fades back out.
 */
#include "vector_ops.h"
#include "ovl_resident.h"

typedef struct {
    u8 pad00[0x18];
    u32 state;
    int frame;
    u8 pad20[8];
    u16 hidden[32], hiddenCount;
    u8 pad6a[2], first[0x38], second[0x38];
} Scene_09468_01b01ca8;

typedef struct {
    void *handle;
    Scene_09468_01b01ca8 *scene;
} Task_09468_01b01ca8;

typedef struct {
    u8 pad00[0x74];
    int actor;
    u8 pad78[0x28];
} Target;

typedef struct {
    Target targets[8];
    u8 pad500[0x20];
    int count;
} TargetGroup_09468_01b01ca8;

typedef struct {
    void *group;
    void *parent;
    int targetCount;
    int unk0C;
    u8 flags;
} GroupInitMsg_09468_01b01ca8;

typedef struct {
    void *fade;
    void *parent;
    float rate;
    float end;
} FadeMsg_09468_01b01ca8;

/* Fade target driven by EgoBgVal_start_fade (fade in) and EgoBgVal_start_fade_with_threshold (fade out). */
typedef struct {
    u8 pad00[0x20];
    float f20, f24, f28, f2C, f30, f34, f38, f3C;
    u8 pad40[0x20];
    float f60, f64, f68, f6C;
} FadeTarget_09468_01b01ca8;

extern TargetGroup_09468_01b01ca8 g_target_group;
extern int g_effect_id, g_caster_id, g_target_count;
extern u8 g_target_ids[], g_root_rot[], g_root_mat[], g_scene_root[], g_effect_root[];
extern u8 g_wot_part_mat[], g_wot_part[], g_particle_heap_mgr[];
extern void *g_effect_oef2, *g_particle_cfg;
extern float g_root_pos_vec[], g_center_pos_scale_vecs[], g_center_pos_vec[];
extern FadeTarget_09468_01b01ca8 g_bg_light;
extern void op_wot_triger(int), Sg_EnFocus(int);
extern s8 MsEffectGetTargetFlag(unsigned char);
extern int MsGetChrBtlPos(int, float *);
extern u8 *MsGetBattleList(int, int *);
extern int MsSetChrTransparent(int id, float f, int b);
extern void EgoTgts_init(void *), EgoVec_init(void *), EgoBgVal_init(void *),
    EgoSe_init(void *), EgoSe_start_thunk(void *), EgoStdMat_init(void *),
    EgoWotPart_init(void *), EgoBgVal_start_fade(void *), EgoBgVal_start_fade_with_threshold(void *), EgoListItm_unlink(void *);

#define DEF_CALL1(name) static __inline__ void call_##name(void *a) { void *m[1]; m[0] = a; name(m); }
#define DEF_CALL2(name) static __inline__ void call_##name(void *a, void *b) { void *m[2]; m[0] = a; m[1] = b; name(m); }
#define DEF_CALL2R(name) static __inline__ void call_##name##_r(void *a, void *b) { void *m[2]; m[1] = b; m[0] = a; name(m); }
#define DEF_CALL6(name) static __inline__ void call_##name(void *a, void *b, void *c, void *d, void *e, void *f) { void *m[6]; m[1] = b; m[2] = c; m[3] = d; m[4] = e; m[0] = a; m[5] = f; name(m); }

DEF_CALL1(EgoListItm_unlink)
DEF_CALL2(EgoVec_init)
DEF_CALL2R(EgoVec_init)
DEF_CALL2(EgoBgVal_init)
DEF_CALL2(EgoSe_start_thunk)
DEF_CALL6(EgoSe_init)
DEF_CALL6(EgoStdMat_init)
#define DEF_CALL6A(name) static __inline__ void call_##name(void *a, void *b, void *c, void *d, void *e, void *f) { void *m[6]; m[0] = a; m[1] = b; m[2] = c; m[3] = d; m[4] = e; m[5] = f; name(m); }
DEF_CALL6A(EgoWotPart_init)

static __inline__ void start_group(void *group, void *parent, int count)
{
    GroupInitMsg_09468_01b01ca8 m;
    m.group = group;
    m.parent = parent;
    m.targetCount = count;
    m.unk0C = 0;
    m.flags = 1;
    EgoTgts_init(&m);
}

static __inline__ void fade_in(FadeTarget_09468_01b01ca8 *fade, float rate, float value)
{
    FadeMsg_09468_01b01ca8 m;
    fade->f6C = value;
    fade->f68 = value;
    fade->f64 = value;
    fade->f60 = value;
    fade->f38 = value;
    fade->f34 = value;
    fade->f30 = value;
    m.fade = fade;
    m.rate = rate;
    m.parent = 0;
    EgoBgVal_start_fade(&m);
}

static __inline__ void fade_out(FadeTarget_09468_01b01ca8 *fade, float rate, float value)
{
    FadeMsg_09468_01b01ca8 m;
    fade->f6C = value;
    fade->f68 = value;
    fade->f64 = value;
    fade->f60 = value;
    fade->f38 = value;
    fade->f34 = value;
    fade->f30 = value;
    m.fade = fade;
    m.rate = rate;
    m.end = value;
    m.parent = 0;
    EgoBgVal_start_fade_with_threshold(&m);
}

static __inline__ void calc_center(float *dst)
{
    float pos[4];
    float sum[4];
    float origin[4];
    s32 i;
    s32 n;

    n = 0;
    sceVu0CopyVector(origin, g_root_pos_vec);
    sum[0] = 0.0f;
    sum[1] = 0.0f;
    sum[2] = 0.0f;
    sum[3] = 1.0f;
    for (i = 0; i < g_target_count; i++) {
        if (MsEffectGetTargetFlag(g_target_ids[i])) {
            MsGetChrBtlPos(g_target_ids[i], pos);
            OVL_VEC3_SUB(pos, pos, origin);
            OVL_VEC3_ADD(sum, sum, pos);
            n++;
        }
    }
    {
        float inv = 1.0f / n;
        VU0_KE_SCALE_XYZ(pos, sum, inv);
    }
    OVL_VEC3_ADD(dst, origin, pos);
    dst[3] = 1.0f;
}

/* Hides a battle character that is not a target, and remembers it for the end of the scene. */
static __inline__ void hide_other(Scene_09468_01b01ca8 *scene, TargetGroup_09468_01b01ca8 *group, Target *targets, u8 *id)
{
    int j;

    for (j = 0; j < group->count; j++) {
        if (targets[j].actor == *id) {
            return;
        }
    }
    MsSetChrTransparent(*id, 0.0f, 25);
    scene->hidden[scene->hiddenCount] = *id;
    scene->hiddenCount++;
}

void sunburst_scene_task(Task_09468_01b01ca8 *task)
{
    TargetGroup_09468_01b01ca8 *group = &g_target_group;
    Scene_09468_01b01ca8 *scene = task->scene;
    int i;
dispatch:
    switch (scene->state) {
    case 0: {
        /* The camera's address is taken before the group setup, so it stays in a saved
           across EgoTgts_init. */
        float *camera;

        op_wot_triger(1);
        Sg_EnFocus(0);
        camera = g_center_pos_scale_vecs;
        start_group(group, g_scene_root, g_effect_id);
        call_EgoVec_init_r(camera, g_scene_root);
        calc_center(g_center_pos_vec);
        g_center_pos_scale_vecs[9] -= 10;
        MsEffectSetCameraBufFloat(0, g_center_pos_scale_vecs[8]);
        MsEffectSetCameraBufFloat(1, g_center_pos_scale_vecs[9]);
        MsEffectSetCameraBufFloat(2, g_center_pos_scale_vecs[10]);
        call_EgoBgVal_init(&g_bg_light, g_effect_root);
        g_bg_light.f3C = 1;
        g_bg_light.f38 = 1;
        g_bg_light.f34 = 1;
        g_bg_light.f30 = 1;
        g_bg_light.f2C = 1;
        g_bg_light.f28 = 1;
        g_bg_light.f24 = 1;
        g_bg_light.f20 = 1;
        call_EgoSe_init(scene->first, g_scene_root, g_root_mat, g_center_pos_scale_vecs, g_effect_oef2, 0);
        call_EgoSe_start_thunk(scene->first, 0);
        scene->state = 70;
    }
    case 70: {
        /* The chain effect's address is taken before the trail setup, so it stays in a
           saved across EgoStdMat_init. */
        u8 *chain = g_wot_part;

        call_EgoVec_init(g_center_pos_scale_vecs + 12, g_scene_root);
        (g_center_pos_scale_vecs + 12)[8] = 1;
        (g_center_pos_scale_vecs + 12)[9] = 1;
        (g_center_pos_scale_vecs + 12)[10] = 1;
        (g_center_pos_scale_vecs + 12)[11] = 0.56f;
        call_EgoStdMat_init(g_wot_part_mat, g_scene_root, g_root_mat, g_center_pos_scale_vecs, g_root_rot, g_center_pos_scale_vecs + 12);
        call_EgoWotPart_init(chain, g_effect_root, g_wot_part_mat, g_particle_cfg, g_particle_heap_mgr, 0);
        fade_in(&g_bg_light, 0.0133333337f, 0);
        scene->state++;
        scene->frame = 0;
        break;
    }
    case 71:
        if (scene->frame >= 50) {
            int listCount;
            u8 *list;
            Target *targets;
            int k;
            scene->hiddenCount = 0;
            list = MsGetBattleList(16, &listCount);
            targets = group->targets;
            for (k = 0; k < listCount; k++, list++) {
                hide_other(scene, group, targets, list);
            }
            scene->state++;
            scene->frame = 0;
        }
        break;
    case 72:
        if (scene->frame >= 4) {
            scene->state = 80;
            goto dispatch; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 80:
        scene->state = 81;
        scene->frame = 0;
        break;
    case 81:
        if (scene->frame >= 82) {
            call_EgoSe_init(scene->second, g_scene_root, g_root_mat, g_center_pos_scale_vecs, g_effect_oef2, (void *)1);
            call_EgoSe_start_thunk(scene->second, 0);
            scene->state = 60;
            goto dispatch; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 60:
        scene->state = 61;
        scene->frame = 0;
        break;
    case 61:
        if (scene->frame >= 80) {
            for (i = 0; i < scene->hiddenCount; i++)
                MsSetChrTransparent(scene->hidden[i], 1.0f, 15);
            MsSetDamage(g_caster_id, -5, 0);
            scene->state++;
            scene->frame = 0;
        }
        break;
    case 62:
        if (scene->frame >= 15) {
            fade_out(&g_bg_light, 0.05f, 1);
            scene->state = 10000;
            goto dispatch; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 10000:
        op_wot_triger(0);
        call_EgoListItm_unlink(task->handle);
        break;
    }
    scene->frame++;
}
