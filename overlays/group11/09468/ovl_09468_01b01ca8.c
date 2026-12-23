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

extern TargetGroup_09468_01b01ca8 D_01B00C20;
extern int D_01B00734, D_01B00738, D_01B0073C;
extern u8 D_01B00748[], D_01B008C0[], D_01B008F0[], D_01B00B18[], D_01B00B38[];
extern u8 D_01B01220[], D_01B01470[], D_01B0C5E0[];
extern void *D_01B00730, *D_01B0C60C;
extern float D_01B00880[], D_01B01160[], D_01B01180[];
extern FadeTarget_09468_01b01ca8 D_01B00B60;
extern void op_wot_triger(int), Sg_EnFocus(int);
extern s8 MsEffectGetTargetFlag(unsigned char);
extern int MsGetChrBtlPos(int, float *);
extern u8 *MsGetBattleList(int, int *);
extern int MsSetChrTransparent(int id, float f, int b);
extern void EgoTgts_init(void *), func_01B07D70(void *), func_01B070B8(void *),
    func_01B0A7E8(void *), func_01B0A7B0(void *), func_01B08EF8(void *),
    EgoWotPart_init(void *), EgoBgVal_start_fade(void *), EgoBgVal_start_fade_with_threshold(void *), EgoListItm_unlink(void *);

#define DEF_CALL1(name) static __inline__ void call_##name(void *a) { void *m[1]; m[0] = a; name(m); }
#define DEF_CALL2(name) static __inline__ void call_##name(void *a, void *b) { void *m[2]; m[0] = a; m[1] = b; name(m); }
#define DEF_CALL2R(name) static __inline__ void call_##name##_r(void *a, void *b) { void *m[2]; m[1] = b; m[0] = a; name(m); }
#define DEF_CALL6(name) static __inline__ void call_##name(void *a, void *b, void *c, void *d, void *e, void *f) { void *m[6]; m[1] = b; m[2] = c; m[3] = d; m[4] = e; m[0] = a; m[5] = f; name(m); }

DEF_CALL1(EgoListItm_unlink)
DEF_CALL2(func_01B07D70)
DEF_CALL2R(func_01B07D70)
DEF_CALL2(func_01B070B8)
DEF_CALL2(func_01B0A7B0)
DEF_CALL6(func_01B0A7E8)
DEF_CALL6(func_01B08EF8)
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
    sceVu0CopyVector(origin, D_01B00880);
    sum[0] = 0.0f;
    sum[1] = 0.0f;
    sum[2] = 0.0f;
    sum[3] = 1.0f;
    for (i = 0; i < D_01B0073C; i++) {
        if (MsEffectGetTargetFlag(D_01B00748[i])) {
            MsGetChrBtlPos(D_01B00748[i], pos);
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
    TargetGroup_09468_01b01ca8 *group = &D_01B00C20;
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
        camera = D_01B01160;
        start_group(group, D_01B00B18, D_01B00734);
        call_func_01B07D70_r(camera, D_01B00B18);
        calc_center(D_01B01180);
        D_01B01160[9] -= 10;
        MsEffectSetCameraBufFloat(0, D_01B01160[8]);
        MsEffectSetCameraBufFloat(1, D_01B01160[9]);
        MsEffectSetCameraBufFloat(2, D_01B01160[10]);
        call_func_01B070B8(&D_01B00B60, D_01B00B38);
        D_01B00B60.f3C = 1;
        D_01B00B60.f38 = 1;
        D_01B00B60.f34 = 1;
        D_01B00B60.f30 = 1;
        D_01B00B60.f2C = 1;
        D_01B00B60.f28 = 1;
        D_01B00B60.f24 = 1;
        D_01B00B60.f20 = 1;
        call_func_01B0A7E8(scene->first, D_01B00B18, D_01B008F0, D_01B01160, D_01B00730, 0);
        call_func_01B0A7B0(scene->first, 0);
        scene->state = 70;
    }
    case 70: {
        /* The chain effect's address is taken before the trail setup, so it stays in a
           saved across func_01B08EF8. */
        u8 *chain = D_01B01470;

        call_func_01B07D70(D_01B01160 + 12, D_01B00B18);
        (D_01B01160 + 12)[8] = 1;
        (D_01B01160 + 12)[9] = 1;
        (D_01B01160 + 12)[10] = 1;
        (D_01B01160 + 12)[11] = 0.56f;
        call_func_01B08EF8(D_01B01220, D_01B00B18, D_01B008F0, D_01B01160, D_01B008C0, D_01B01160 + 12);
        call_EgoWotPart_init(chain, D_01B00B38, D_01B01220, D_01B0C60C, D_01B0C5E0, 0);
        fade_in(&D_01B00B60, 0.0133333337f, 0);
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
            call_func_01B0A7E8(scene->second, D_01B00B18, D_01B008F0, D_01B01160, D_01B00730, (void *)1);
            call_func_01B0A7B0(scene->second, 0);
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
            MsSetDamage(D_01B00738, -5, 0);
            scene->state++;
            scene->frame = 0;
        }
        break;
    case 62:
        if (scene->frame >= 15) {
            fade_out(&D_01B00B60, 0.05f, 1);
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
