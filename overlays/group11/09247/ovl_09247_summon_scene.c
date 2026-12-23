/* Summon scene controller. It selects affected actors, spawns twelve child effects,
 * applies their motions, and releases the scene after the final particle finishes. */
#include "../../color_transition.h"
#include "../../vector_ops.h"
#include "../../effect_resource_nodes.h"

#include "ovl_resident.h"
typedef struct {
    u8 pad[0x54];
    int actor;
    u8 rest[0x18];
    int motionMode;
    u8 tail[0x2c];
} __attribute__((aligned(16))) Actor;
typedef struct {
    u8 node[0x20];
    Actor actors[8];
    int count;
} Group_09247_summon_scene;
typedef struct {
    u8 node[0x20];
    float value[4];
} VectorNode_09247_summon_scene;
typedef struct {
    u8 node[0x20];
    int angle[3];
    u8 rest[4];
} Rotation;
typedef struct {
    u8 pad[0x30];
    float color[4];
    u8 rest[0x20];
    float ambient[4];
} Light;
typedef struct {
    u8 data[1196];
    int state;
} Child_09247_summon_scene;
/* The scene uses the light-modulated particle constructed by 01B04128 and updated by 01B04280. */
typedef struct {
    u8 pad00[0xf8];
    u32 flags;
    u8 pad[0x14];
} LitParticle;
typedef struct {
    u8 pad00[0x18];
    u32 state;
    u8 pad1c[12];
    s32 remaining, frame;
    u8 pad30[4];
    s32 delay;
    u8 pad38[8];
    float center[4];
    Actor *selected[3];
    int count;
    LitParticle particle;
    Rotation rotation;
    ResourceNode sound;
    u8 actorMotionTask[40];
    u8 effect[0x1c0]; /* meteor_decal_init reads the matrix at +0x180. */
} Scene_09247_summon_scene;
typedef struct {
    void *node;
    Scene_09247_summon_scene *scene;
} Update_09247_summon_scene;

extern struct Oef2Hdr *D_01B00848;
extern void *D_01B0F77C;
extern int D_01B0085C, D_01B00860;
extern float D_01B00864, D_01B009A0[4];
extern u8 D_01B00868[], D_01B00980[], D_01B009B0[], D_01B009E0[], D_01B00A10[], D_01B00C38[], D_01B00C58[],
    D_01B012D0[], D_01B01300[], D_01B0F750[];
extern ComponentTransformNode D_01B014A0[3];
extern AnimationNode D_01B01890;
extern ResourceNode D_01B01990[3];
extern Group_09247_summon_scene D_01B00DA0;
extern Actor D_01B01370;
extern Rotation D_01B01340;
extern Child_09247_summon_scene D_01B0F790[16];
extern VectorNode_09247_summon_scene D_01B01410[3];
extern Light D_01B00CE0;
extern ColorTransition D_01B00C80;
extern void EgoChrs_init(void *), func_01B06670(void *), func_01B0A0C8(void *), func_01B0A598(void *),
    func_01B06600(void *), EgoShake_init(void *), func_01B0CB40(void *), func_01B0CB08(void *),
    func_01B09410(void *), EgoBgVal_start_fade(void *), func_01B0B250(void *), func_01B0D3B0(void *),
    func_01B05E90(void *), EgoChrDraw_init(void *), func_01B06280(void *), EgoShake_start(void *),
    EgoNdPartL_init(void *), EgoFlash_init(void *), EgoFlash_start_fade(void *), EgoFlash_start_fade_and_detach(void *),
    EgoBgVal_start_fade_with_threshold(void *), EgoChrDraw_enable(void *), EgoListItm_unlink(void *);
extern void meteor_caster_motion_start(void *, Actor *);
extern void meteor_rock_start(Child_09247_summon_scene *, float *, int, Actor **, int);
extern void meteor_decal_init(void *, VectorNode_09247_summon_scene *, Rotation *);
extern s8 MsEffectGetTargetFlag(u8 id);
extern int MsGetSaveChrSummon(int a);
struct Oef2Hdr;

#include "../../types/Word_09150.h"

#define DEF_CALL1(name) static __inline__ void call_##name(void *a) { void *m[1]; m[0] = a; name(m); }
#define DEF_CALL2(name) static __inline__ void call_##name(void *a, void *b) { void *m[2]; m[0] = a; m[1] = b; name(m); }
DEF_CALL1(EgoChrDraw_enable)
DEF_CALL1(EgoListItm_unlink)
DEF_CALL2(func_01B0A0C8)
DEF_CALL2(func_01B0A598)
DEF_CALL2(func_01B06600)
DEF_CALL2(EgoShake_init)
DEF_CALL2(func_01B09410)
DEF_CALL2(EgoFlash_init)

static __inline__ void start_group(Group_09247_summon_scene *group, void *parent, int actor, int mode)
{
    Word_09150 m[4];
    m[0].p = group;
    m[1].p = parent;
    m[2].i = actor;
    m[3].i = mode;
    EgoChrs_init(m);
}

static __inline__ void start_actor(Actor *actor, void *parent, int id, u8 flags)
{
    struct {
        Actor *actor;
        void *parent;
        int id;
        u8 flags;
    } m;
    m.actor = actor;
    m.parent = parent;
    m.id = id;
    m.flags = flags;
    func_01B06670(&m);
}

static __inline__ void show_actor(Actor *actor, u8 alpha)
{
    struct {
        Actor *actor;
        u8 alpha;
    } m;
    m.actor = actor;
    m.alpha = alpha;
    func_01B05E90(&m);
}

static __inline__ void start_sound(ResourceNode *sound, void *parent, void *source, void *target, void *resource, int index)
{
    Word_09150 m[6];
    m[0].p = sound;
    m[1].p = parent;
    m[2].p = source;
    m[3].p = target;
    m[4].p = resource;
    m[5].i = index;
    func_01B0CB40(m);
}

static __inline__ void play_sound(ResourceNode *sound, int delay)
{
    Word_09150 m[2];
    m[0].p = sound;
    m[1].i = delay;
    func_01B0CB08(m);
}

#define SHARED_FN start_transform
#define SHARED_S1 func_01B0B250
#include "shared/start_transform_09150.inc.c"
#undef SHARED_FN
#undef SHARED_S1

#define SHARED_FN start_particles
#define SHARED_S1 func_01B0D3B0
#include "shared/start_particles_09150.inc.c"
#undef SHARED_FN
#undef SHARED_S1

static __inline__ void start_lit_particles(void *node, void *parent, void *transform, void *resource, void *data,
                                           int index, Light *light)
{
    Word_09150 m[7];
    m[0].p = node;
    m[1].p = parent;
    m[2].p = transform;
    m[3].p = resource;
    m[4].p = data;
    m[5].i = index;
    m[6].p = light;
    EgoNdPartL_init(m);
}

static __inline__ void fade_light(Light *light, int mode, float rate)
{
    Word_09150 m[4];
    m[0].p = light;
    m[1].i = mode;
    m[2].f = rate;
    EgoBgVal_start_fade(m);
}

static __inline__ void restore_light(Light *light, int mode, float rate, float threshold)
{
    Word_09150 m[4];
    m[0].p = light;
    m[1].i = mode;
    m[2].f = rate;
    m[3].f = threshold;
    EgoBgVal_start_fade_with_threshold(m);
}

static __inline__ void start_actor_group(void *node, void *parent, Actor *actor, Group_09247_summon_scene *group, int alpha)
{
    Word_09150 m[5];
    m[0].p = node;
    m[1].p = parent;
    m[2].p = actor;
    m[3].p = group;
    m[4].i = alpha;
    EgoChrDraw_init(m);
}

static __inline__ void set_motion(Actor *actor, int first, int second)
{
    Word_09150 m[3];
    m[0].p = actor;
    m[1].i = first;
    m[2].i = second;
    func_01B06280(m);
}

static __inline__ void shake(void *node, float a, float b, float c, float d, float e, int mode)
{
    Word_09150 m[7];
    m[0].p = node;
    m[1].f = a;
    m[2].f = b;
    m[3].f = c;
    m[4].f = d;
    m[5].f = e;
    m[6].i = mode;
    EgoShake_start(m);
}

static __inline__ void blend_color(ColorTransition *transition, float step, int repetitions)
{
    Word_09150 m[3];
    m[0].p = transition;
    m[1].f = step;
    m[2].i = repetitions;
    EgoFlash_start_fade(m);
}

static __inline__ void fade_color(ColorTransition *transition, float step, int repetitions)
{
    Word_09150 m[3];
    m[0].p = transition;
    m[1].f = step;
    m[2].i = repetitions;
    EgoFlash_start_fade_and_detach(m);
}

static __inline__ void calc_center(float *dst)
{
    float pos[4];
    float sum[4];
    float origin[4];
    s32 i;
    s32 n;
    /* DEBT(REG): retail keeps the hit position address in s0 for the whole scan; without the pin the
       inlined array address and this pointer get separate registers joined by a copy. */
    register float *p __asm__("$16");

    n = 0;
    sceVu0CopyVector(origin, D_01B009A0);
    p = pos;
    sum[0] = 0.0f;
    sum[1] = 0.0f;
    sum[2] = 0.0f;
    sum[3] = 1.0f;
    for (i = 0; i < D_01B00860; i++) {
        if (MsEffectGetTargetFlag(D_01B00868[i])) {
            MsGetChrBtlPos(D_01B00868[i], pos);
            OVL_VEC3_SUB(p, p, origin);
            OVL_VEC3_ADD(sum, sum, p);
            n++;
        }
    }
    {
        float inv = 1.0f / n;
        VU0_KE_SCALE_XYZ(p, sum, inv);
    }
    OVL_VEC3_ADD(dst, origin, p);
    dst[3] = 1.0f;
}

void meteor_scene_task(Update_09247_summon_scene *update)
{
    Scene_09247_summon_scene *s = update->scene;
    Group_09247_summon_scene *group = &D_01B00DA0;
    ColorTransition *flash = &D_01B00C80;
    int i, j;
    int *angle;
    ComponentTransformNode *transform;

    switch (s->state) {
    case 0: {
        Rotation *rotation;
        float *center;
        /* DEBT(FAKE): dead store, deleted by flow after gcse. Seen first, the impact transform's high part
           is hoisted ahead of the others in case 22, so its copy lives longest and leaves the register
           to the first impact sound node, as in retail. */
        transform = &D_01B014A0[1];
        start_group(group, D_01B00C38, D_01B0085C, 16);
        start_actor(&D_01B01370, D_01B00C38, D_01B0085C, 0);
        meteor_caster_motion_start(s->actorMotionTask, &D_01B01370);
        s->count = 0;
        for (i = 0; i < group->count; i++) {
            if (group->actors[i].actor == D_01B0085C)
                continue;
            for (j = 0; j < D_01B00860; j++)
                if (group->actors[i].actor == D_01B00868[j])
                    goto found; /* DEBT(GOTO): preserve ee-gcc CFG */
            continue;
        found:
            s->selected[s->count] = &group->actors[i];
            s->count++;
        }
        rotation = &s->rotation;
        angle = s->rotation.angle;
        calc_center(s->center);
        center = s->center;
        s->center[3] = 1;
        s->center[1] = D_01B00864;
        call_func_01B0A0C8(&D_01B01410[1], D_01B00C38);
        sceVu0CopyVector(D_01B01410[1].value, center);
        D_01B01410[1].value[1] -= 0.2f;
        call_func_01B0A598(rotation, D_01B00C38);
        call_func_01B06600(&D_01B01370, angle);
        call_EgoShake_init(D_01B01300, D_01B00C58);
        start_sound(&D_01B01990[2], D_01B00C38, D_01B00A10, D_01B00980, D_01B00848, 2);
        play_sound(&D_01B01990[2], 0);
        call_func_01B09410(&D_01B00CE0, D_01B00C58);
        D_01B00CE0.ambient[0] = 1;
        D_01B00CE0.ambient[1] = 1;
        D_01B00CE0.ambient[2] = 1;
        D_01B00CE0.ambient[3] = 1;
        D_01B00CE0.color[0] = 0.5f;
        D_01B00CE0.color[2] = 0.35f;
        D_01B00CE0.color[1] = 0.35f;
        D_01B00CE0.color[3] = 1;
        fade_light(&D_01B00CE0, 0, 0.03f);
        goto advance; /* DEBT(GOTO): preserve ee-gcc CFG */
    }
    case 1:
        if (s->frame >= 20) {
            start_sound(&D_01B01990[0], D_01B00C38, D_01B00A10, &D_01B01410[1], D_01B00848, 0);
            play_sound(&D_01B01990[0], 0);
            s->state = 10;
        }
        break;
    case 10:
        {
            int st = 20000;
            for (i = 15; i >= 0; i--)
                D_01B0F790[i].state = st;
        }
        s->remaining = 12;
        s->delay = 0;
        s->state++;
        break;
    case 11:
        if (s->delay-- > 0)
            break;
        for (i = 0; i < 16; i++)
            if (D_01B0F790[i].state == 20000)
                break;
        if (i == 16)
            break;
        meteor_rock_start(&D_01B0F790[i], s->center, s->rotation.angle[1], s->selected, s->count);
        if (--s->remaining == 0)
            s->state = 20;
        else
            s->delay = MsRnd() % 5 + 5;
        break;
    case 20:
        call_func_01B0A598(&D_01B01340, D_01B00C38);
        D_01B01340.angle[0] = 0;
        D_01B01340.angle[1] = s->rotation.angle[1] - 0x4000;
        D_01B01340.angle[2] = 1820;
        start_transform(&D_01B014A0[2], D_01B00C38, D_01B00A10, &D_01B01410[1], &D_01B01340, D_01B009B0);
        call_func_01B0A0C8(&D_01B01410[0], D_01B00C38);
        D_01B01410[0].value[0] = 1;
        D_01B01410[0].value[1] = 1;
        D_01B01410[0].value[2] = 1;
        D_01B01410[0].value[3] = 1.25f;
        start_transform(&D_01B014A0[0], D_01B00C38, &D_01B014A0[2], D_01B00980, D_01B009E0, &D_01B01410[0]);
        start_particles(&D_01B01890, D_01B00C58, &D_01B014A0[0], D_01B0F77C, D_01B0F750, 0);
        goto advance; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 21:
        s->state = 22;
        /* fall through */
    case 22: {
        ResourceNode *v_;
        Rotation *rotation;
        LitParticle *particle;
        void *effect;
        ResourceNode *sound;
        if (s->frame < 40)
            break;
        for (i = 0; i < group->count; i++)
            show_actor(&group->actors[i], 255);
        rotation = &s->rotation;
        particle = &s->particle;
        effect = s->effect;
        sound = &s->sound;
        show_actor(&D_01B01370, 255);
        start_actor_group(D_01B012D0, D_01B00C58, &D_01B01370, group, 255);
        for (i = 0; i < s->count; i++) {
            MsSetDamage(D_01B0085C, s->selected[i]->actor, 2);
            if (MsGetSaveChrSummon(s->selected[i]->actor)) {
                set_motion(s->selected[i], 24, 25);
                s->selected[i]->motionMode = 4;
            } else {
                set_motion(s->selected[i], 72, 73);
                s->selected[i]->motionMode = 5;
            }
        }
        shake(D_01B01300, 2, 10, 5, 20, 28, 1);
        call_func_01B0A0C8(&D_01B01410[2], D_01B00C38);
        v_ = &D_01B01990[1];
        D_01B01410[2].value[0] = 1;
        D_01B01410[2].value[1] = 1;
        D_01B01410[2].value[2] = 1;
        D_01B01410[2].value[3] = 1;
        transform = &D_01B014A0[1];
        start_transform(transform, D_01B00C38, D_01B00A10, &D_01B01410[1], rotation, &D_01B01410[2]);
        start_lit_particles(particle, D_01B00C58, transform, D_01B0F77C, D_01B0F750, 1, &D_01B00CE0);
        meteor_decal_init(effect, &D_01B01410[1], rotation);
        start_sound(v_, D_01B00C38, transform, D_01B00980, D_01B00848, 1);
        play_sound(v_, 0);
        start_sound(sound, D_01B00C38, transform, D_01B00980, D_01B00848, 3);
        play_sound(sound, 0);
        op_oef2_tex_clut_cue_multi(D_01B00848, 17, 18, 2);
        call_EgoFlash_init(flash, D_01B00C58);
        flash->current.r = flash->current.g = flash->current.b = 0;
        flash->current.a = 128;
        flash->target.r = 140;
        flash->target.g = 120;
        flash->target.b = 165;
        flash->target.a = 128;
        blend_color(flash, 0.125f, 1);
        goto advance; /* DEBT(GOTO): preserve ee-gcc CFG */
    }
    case 23:
        if (s->frame >= 7) {
            flash->target.r = 130;
            flash->target.g = 125;
            flash->target.b = 110;
            flash->target.a = 212;
            blend_color(flash, 1.f / 30, 1);
            s->state++;
        }
        /* fall through */
    case 24:
        if (s->frame >= 36) {
            flash->target.r = 180;
            flash->target.g = 120;
            flash->target.b = 64;
            flash->target.a = 0;
            fade_color(flash, 1.f / 62, 1);
            s->state++;
        }
        break;
    case 25:
        if (s->frame >= 40) {
            D_01B00CE0.color[0] = D_01B00CE0.color[1] = D_01B00CE0.color[2] = 1;
            restore_light(&D_01B00CE0, 0, 0.02f, 1);
            s->state = 10000;
        }
        break;
    case 10000:
        if (!(s->particle.flags & 4))
            break;
        call_EgoChrDraw_enable(D_01B012D0);
    advance:
        s->frame = 0;
        s->state++;
        break;
    case 10001:
        if (s->frame >= 3)
            call_EgoListItm_unlink(update->node);
        break;
    }
    s->frame++;
}
