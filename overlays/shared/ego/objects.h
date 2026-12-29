#ifndef FFX_EGO_OBJECTS_H
#define FFX_EGO_OBJECTS_H

#include "task_and_control_init.h"
#include "shared/ego/character/target_group.h"
#include "shared/task/scene_translation.h"
#include "shared/light/model_light_fade.h"
#include "shared/particle/particle_tracker.h"
#include "shared/draw/blur/blur_node.h"
#include "shared/color/color_transition.h"
#include "shared/battle/effect_resource_nodes.h"

/* Calls for the less common objects of the Ego runtime, see task_and_control_init.h. */

typedef struct EgoBonePos {
    EgoVec position;
    u8 pad30[0x20];
} EgoBonePos;

typedef struct EgoShake {
    EgoNode node;
    float x, xRange;            /* 0x1C */
    float y, yRange;            /* 0x24 */
    float frames;               /* 0x2C */
    u8 flags;                   /* 0x30 */
} EgoShake;

extern void EgoBgVal_init(void *);
extern void EgoBgVal_start_fade(void *);
extern void EgoBgVal_start_fade_with_threshold(void *);
extern void EgoGrpPos_init(void *);
extern void EgoBonePos_init(void *);
extern void EgoRtPos2_init(void *);
extern void EgoThLine_init(void *);
extern void EgoThTgt_init(void *);
extern void EgoThCst_init(void *);
extern void EgoShake_start(void *);
extern void EgoFlash_init(void *);
extern void EgoFlash_start_fade_and_detach(void *);
extern void EgdBlur2_init(void *);
extern void ego_color_scalar_fade_start(void *);
extern void EgoRtPos2_visit(void *);
extern void EgoAddIVec_init(void *);
extern void EgoFlash_start_fade(void *);
extern void EgdBlur2_detach(void *);
extern void EgdBlur2_free(void *);
extern void EgoRtPos2_detach_thunk(void *);
extern void EgoRtPos2_free_thunk(void *);
extern void EgoBoneMat_detach_thunk(void *);
extern void EgoBoneMat_free_thunk(void *);
extern void EgoBonePos_detach_thunk(void *);
extern void EgoBonePos_free(void *);
extern void EgoThLine_detach(void *);
extern void EgoThLine_free(void *);
extern void EgoThTgt_detach(void *);
extern void EgoThTgt_free(void *);
extern void EgoThCst_detach(void *);
extern void EgoThCst_free(void *);

/* Light of the battle map. */
static __inline__ void ego_bg_val_init(ModelLight *light, EgoNode *parent)
{
    struct {
        ModelLight *light;
        EgoNode *parent;
    } m;
    m.light = light;
    m.parent = parent;
    EgoBgVal_init(&m);
}

static __inline__ void ego_bg_val_start_fade(ModelLight *light, int mode, float rate)
{
    struct {
        ModelLight *light;
        int mode;
        float rate;
    } m;
    m.light = light;
    m.mode = mode;
    m.rate = rate;
    EgoBgVal_start_fade(&m);
}

static __inline__ void ego_bg_val_start_fade_with_threshold(ModelLight *light, int mode, float rate,
                                                            float endThreshold)
{
    struct {
        ModelLight *light;
        int mode;
        float rate;
        float endThreshold;
    } m;
    m.light = light;
    m.mode = mode;
    m.rate = rate;
    m.endThreshold = endThreshold;
    EgoBgVal_start_fade_with_threshold(&m);
}

/* Position that follows the center of a group. */
static __inline__ void ego_grp_pos_init(EgoVec *position, EgoNode *parent, TargetGroup *group)
{
    struct {
        EgoVec *position;
        EgoNode *parent;
        TargetGroup *group;
    } m;
    m.position = position;
    m.parent = parent;
    m.group = group;
    EgoGrpPos_init(&m);
}

/* Position of a bone of a model. */
static __inline__ void ego_bone_pos_init(EgoBonePos *position, EgoNode *parent, Chr *chr, int bone)
{
    struct {
        EgoBonePos *position;
        EgoNode *parent;
        sptr chr;               /* handle, a Chr * */
        int bone;
    } m;
    m.position = position;
    m.parent = parent;
    m.chr = (sptr)chr;
    m.bone = bone;
    EgoBonePos_init(&m);
}

/* Position of the point's own offset under a matrix. */
static __inline__ void ego_rt_pos2_init(SceneTranslation *position, EgoNode *parent, EgoStdMat *source)
{
    struct {
        SceneTranslation *position;
        EgoNode *parent;
        EgoStdMat *source;
    } m;
    m.position = position;
    m.parent = parent;
    m.source = source;
    EgoRtPos2_init(&m);
}

/* Computes the position now; objects that carry `mark` were visited already. */
static __inline__ void ego_rt_pos2_visit(SceneTranslation *position, u8 mark)
{
    struct { SceneTranslation *position; u8 done, mark; } m;
    m.position = position;
    m.mark = mark;
    EgoRtPos2_visit(&m);
}

/* `spin` is added to `rotation` every frame. */
static __inline__ void ego_add_ivec_init(EgoIVec *spin, EgoIVec *rotation)
{
    struct { EgoIVec *spin; EgoIVec *rotation; } m;
    m.spin = spin;
    m.rotation = rotation;
    EgoAddIVec_init(&m);
}

/* Position that runs along the path of a particle. */
static __inline__ void ego_th_line_init(ParticleTracker *tracker, EgoNode *parent, ParticleNode *particle)
{
    struct {
        ParticleTracker *tracker;
        EgoNode *parent;
        ParticleNode *particle;
    } m;
    m.tracker = tracker;
    m.parent = parent;
    m.particle = particle;
    EgoThLine_init(&m);
}

static __inline__ void ego_th_tgt_init(LinkedEffectNode *target, EgoNode *parent, EgoVec *position,
                                       LinkedEffectNode *link)
{
    struct {
        LinkedEffectNode *target;
        EgoNode *parent;
        EgoVec *position;
        LinkedEffectNode *link;
    } m;
    m.target = target;
    m.parent = parent;
    m.position = position;
    m.link = link;
    EgoThTgt_init(&m);
}

/* Path of particles from `origin` to `target`. */
static __inline__ void ego_th_cst_init(ParticleNode *particle, EgoNode *parent, LinkedEffectNode *target,
                                       EgoVec *origin, struct Pool *pool, ParticlePathTiming *timing,
                                       EgoBoneMat *transform)
{
    struct {
        ParticleNode *particle;
        EgoNode *parent;
        LinkedEffectNode *target;
        EgoVec *origin;
        struct Pool *pool;
        ParticlePathTiming *timing;
        EgoBoneMat *transform;
    } m;
    m.particle = particle;
    m.parent = parent;
    m.target = target;
    m.origin = origin;
    m.pool = pool;
    m.timing = timing;
    m.transform = transform;
    EgoThCst_init(&m);
}

/* Shakes the screen by up to `x` + `xRange`, `y` + `yRange`. */
static __inline__ void ego_shake_start(EgoShake *shake, float x, float xRange, float y, float yRange, float frames,
                                       int detach)
{
    struct {
        EgoShake *shake;
        float x;
        float xRange;
        float y;
        float yRange;
        float frames;
        int detach;
    } m;
    m.shake = shake;
    m.x = x;
    m.xRange = xRange;
    m.y = y;
    m.yRange = yRange;
    m.frames = frames;
    m.detach = detach;
    EgoShake_start(&m);
}

/* Colored flash of the whole screen. */
static __inline__ void ego_flash_init(ColorTransition *flash, EgoNode *parent)
{
    struct {
        ColorTransition *flash;
        EgoNode *parent;
    } m;
    m.flash = flash;
    m.parent = parent;
    EgoFlash_init(&m);
}

static __inline__ void ego_flash_start_fade(ColorTransition *flash, float rate, int repetitions)
{
    struct {
        ColorTransition *flash;
        float rate;
        int repetitions;
    } m;

    m.flash = flash;
    m.rate = rate;
    m.repetitions = repetitions;
    EgoFlash_start_fade(&m);
}

static __inline__ void ego_flash_start_fade_and_detach(ColorTransition *flash, float rate, int detach)
{
    struct {
        ColorTransition *flash;
        float rate;
        int detach;
    } m;
    m.flash = flash;
    m.rate = rate;
    m.detach = detach;
    EgoFlash_start_fade_and_detach(&m);
}

static __inline__ void ego_blur_init(BlurNode *blur, EgoNode *parent, EgoVec *position, EgoStdMat *transform)
{
    struct {
        BlurNode *blur;
        EgoNode *parent;
        EgoVec *position;
        EgoStdMat *transform;
    } m;
    m.blur = blur;
    m.parent = parent;
    m.position = position;
    m.transform = transform;
    EgdBlur2_init(&m);
}

static __inline__ void ego_blur_start_fade(BlurNode *blur, int mode, float colorRate, float scalarRate)
{
    struct {
        BlurNode *blur;
        int mode;
        float colorRate;
        float scalarRate;
    } m;
    m.blur = blur;
    m.mode = mode;
    m.colorRate = colorRate;
    m.scalarRate = scalarRate;
    ego_color_scalar_fade_start(&m);
}

static __inline__ void ego_blur_detach(BlurNode *blur)
{
    struct { BlurNode *blur; } m;
    m.blur = blur;
    EgdBlur2_detach(&m);
}

static __inline__ void ego_blur_free(BlurNode *blur)
{
    BlurNode *m = blur;

    EgdBlur2_free(&m);
}

static __inline__ void ego_rt_pos2_detach(SceneTranslation *position)
{
    SceneTranslation *m = position;
    EgoRtPos2_detach_thunk(&m);
}

static __inline__ void ego_rt_pos2_free(SceneTranslation *position)
{
    SceneTranslation *m = position;
    EgoRtPos2_free_thunk(&m);
}

static __inline__ void ego_bone_mat_detach(EgoBoneMat *mat)
{
    EgoBoneMat *m = mat;
    EgoBoneMat_detach_thunk(&m);
}

static __inline__ void ego_bone_mat_free(EgoBoneMat *mat)
{
    EgoBoneMat *m = mat;
    EgoBoneMat_free_thunk(&m);
}

static __inline__ void ego_bone_pos_detach(EgoBonePos *position)
{
    EgoBonePos *m = position;
    EgoBonePos_detach_thunk(&m);
}

static __inline__ void ego_bone_pos_free(EgoBonePos *position)
{
    EgoBonePos *m = position;
    EgoBonePos_free(&m);
}

static __inline__ void ego_th_line_detach(ParticleTracker *tracker)
{
    ParticleTracker *m = tracker;
    EgoThLine_detach(&m);
}

static __inline__ void ego_th_line_free(ParticleTracker *tracker)
{
    ParticleTracker *m = tracker;
    EgoThLine_free(&m);
}

static __inline__ void ego_th_tgt_detach(LinkedEffectNode *target)
{
    LinkedEffectNode *m = target;
    EgoThTgt_detach(&m);
}

static __inline__ void ego_th_tgt_free(LinkedEffectNode *target)
{
    LinkedEffectNode *m = target;
    EgoThTgt_free(&m);
}

static __inline__ void ego_th_cst_detach(ParticleNode *particle)
{
    ParticleNode *m = particle;
    EgoThCst_detach(&m);
}

static __inline__ void ego_th_cst_free(ParticleNode *particle)
{
    ParticleNode *m = particle;
    EgoThCst_free(&m);
}

#endif
