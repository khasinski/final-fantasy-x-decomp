#include "shared/ego/character/target_group.h"
#include "shared/character/character_node_init.h"
#include "shared/math/vector_ops.h"
#include "shared/draw/vu0_overlay.h"

typedef struct {
    EgoChr *character;
    EgoFloat4 *out;
} TargetPositionCommand;

typedef struct {
    EgoChr *character;
    EgoInt4 *out;
} TargetRotationCommand;

typedef struct {
    EgoChr *character;
    TargetDrawable *drawable;
} TargetDrawableCommand;

extern EgoClass g_ego_tgts_class; /* EgoTgts */
extern u8 g_root_mat[];
extern void EgoChr_init(CharacterNodeInit *);
extern void EgoChr_get_pos_thunk(TargetPositionCommand *);
extern void EgoChr_get_ground_pos_thunk(TargetPositionCommand *);
extern void ego_chr_get_group_point(TargetPositionCommand *);
extern void EgoVec_init(EgoAttachArg *);
extern void EgoIVec_init(EgoAttachArg *);
extern void EgoStdMat_init(ComponentTransformInit *);
extern void EgoStdMat_visit_thunk(EgoIter *);
extern void EgoChr_get_yaw16_thunk(TargetRotationCommand *);
extern void EgoChr_set_org_mtx_thunk(TargetDrawableCommand *);
#ifdef TARGET_GROUP_SPECIAL_CENTER
extern void sceVu0CopyVector(void *, void *);
#endif
extern void sceVu0ApplyMatrix(void *, void *, void *);
extern void sceVu0InversMatrix(void *, void *);
extern int MsGetChrScale(int, float *);
extern float Ch_GetDataScale(struct Chr *);


static __inline__ void attach_character(void *object, void *parent, int id)
{
    CharacterNodeInit m;
    m.object = object;
    m.parent = parent;
    m.characterId = id;
    m.flags = 0;
    EgoChr_init(&m);
}

static __inline__ void attach_vector(EgoNode *node, EgoNode *parent)
{
    EgoAttachArg m;
    m.node = node;
    m.parent = parent;
    EgoVec_init(&m);
}

static __inline__ void attach_rotation(EgoNode *node, EgoNode *parent)
{
    EgoAttachArg m;
    m.node = node;
    m.parent = parent;
    EgoIVec_init(&m);
}

static __inline__ void get_position(EgoChr *character, EgoFloat4 *out)
{
    TargetPositionCommand m;
    m.character = character;
    m.out = out;
    EgoChr_get_pos_thunk(&m);
}

static __inline__ void get_position_r(EgoChr *character, EgoFloat4 *out)
{
    TargetPositionCommand m;
    m.out = out;
    m.character = character;
    EgoChr_get_pos_thunk(&m);
}

static __inline__ void get_ground2(EgoChr *character, EgoFloat4 *out)
{
    TargetPositionCommand m;
    m.out = out;
    m.character = character;
    EgoChr_get_ground_pos_thunk(&m);
}

static __inline__ void get_center(EgoChr *character, EgoFloat4 *out)
{
    TargetPositionCommand m;
    m.out = out;
    m.character = character;
    ego_chr_get_group_point(&m);
}

static __inline__ void get_rotation(EgoChr *character, EgoInt4 *out)
{
    TargetRotationCommand m;
    m.character = character;
    m.out = out;
    EgoChr_get_yaw16_thunk(&m);
}

static __inline__ void link_transform(void *object, EgoNode *parent, void *data, void *position, void *rotation, void *scale)
{
    ComponentTransformInit m;
    m.object = object;
    m.parent = parent;
    m.componentData = data;
    m.position = position;
    m.rotation = rotation;
    m.scale = scale;
    EgoStdMat_init(&m);
}

static __inline__ void link_group_transform(void *object, EgoNode *parent, void *position, void *rotation, void *scale)
{
    ComponentTransformInit m;
    m.object = object;
    m.parent = parent;
    m.componentData = g_root_mat;
    m.position = position;
    m.rotation = rotation;
    m.scale = scale;
    EgoStdMat_init(&m);
}

static __inline__ void visit_nodes(EgoNode *node, int mark)
{
    EgoIter m;
    m.cur = node;
    m.mark = mark;
    EgoStdMat_visit_thunk(&m);
}

static __inline__ void attach_drawable(EgoChr *character, TargetDrawable *drawable)
{
    TargetDrawableCommand m;
    m.character = character;
    m.drawable = drawable;
    EgoChr_set_org_mtx_thunk(&m);
}

void EgoTgts_init(TargetGroupInit *args)
{
    EgoFloat4 matrix[4], position, sum;
    EgoNode *node = &args->group->node;
    TargetGroup *group;
    Target *target;
    EgoNode *parent = args->parent;
    int i;

    node->klass = &g_ego_tgts_class;
    node->mark = 0xff;
    node->last = node;
    node->first = node;
    node->parent = parent;
    node->pausable = 0;
    if (parent) {
        node->next = parent;
        node->prev = parent->last;
        if (parent->last == parent)
            parent->first = node;
        else
            parent->last->next = node;
        parent->last = node;
        parent->count++;
    }
    group = args->group;
    group->context = args->context;
    group->sourceId = args->sourceId;
    group->flags = args->flags;
    group->flags |= TARGETS_FOLLOW_GROUP;
    /* Both cases ask for the same list; the compiler merged the calls but the test of bit 0 is left. */
    if (group->flags & 1) {
        group->ids = MsGetTargetList(group->sourceId, &group->count);
    } else {
        group->ids = MsGetTargetList(group->sourceId, &group->count);
    }
    for (i = 0, target = group->targets; i < group->count; i++, target++) {
        attach_character(&target->character, args->parent, group->ids[i]);
#ifdef TARGET_GROUP_SPECIAL_CENTER
        target->flags = 0;
#else
        get_position_r(&target->character, &position);
        get_ground2(&target->character, &sum);
        target->flags = 0;
        target->heightAboveGround = position.y - sum.y;
#endif
    }
    attach_vector(&group->center.node, args->parent);
    sum.z = 0.0f;
    sum.y = 0.0f;
    sum.x = 0.0f;
#ifdef TARGET_GROUP_SPECIAL_CENTER
    for (i = 0; i < group->count; i++) {
        if (MsGetChrModelID(group->targets[i].character.id) == 0x1084) {
            get_center(&group->targets[i].character, &group->center.v);
            group->center.v.w = 1.0f;
            sceVu0CopyVector(&group->special_position, &group->center.v);
            group->flags |= TARGETS_SPECIAL_CENTER;
            goto center_ready; /* goto: search hit: skip remaining targets and average calculation */
        }
        get_center(&group->targets[i].character, &position);
#else
    for (i = 0; i < group->count; i++) {
        get_center(&group->targets[i].character, &position);
#endif
        OVL_VEC3_ADD(&sum, &sum, &position);
    }
    {
        float invCount = 1.0f / group->count;
        VU0_KE_SCALE_XYZ(&group->center.v, &sum, invCount);
    }
    group->center.v.w = 1.0f;
#ifdef TARGET_GROUP_SPECIAL_CENTER
center_ready:
#endif
    attach_vector(&group->scale.node, args->parent);
    group->scale.v.x = 1.0f;
    group->scale.v.y = 1.0f;
    group->scale.v.z = 1.0f;
    group->scale.v.w = 1.0f;
    attach_rotation(&group->rotation.node, args->parent);
    group->rotation.v.x = 0;
    group->rotation.v.y = 0;
    group->rotation.v.z = 0;
    link_group_transform(&group->drawable.components, args->parent, &group->center, &group->rotation, &group->scale);
    visit_nodes(&group->drawable.transform.node, 0);
    sceVu0InversMatrix(matrix, group->drawable.transform.worldMatrix);
#ifdef TARGET_GROUP_HEIGHT_OFFSET
    group->center.v.y += args->heightOffset;
    visit_nodes(&group->drawable.transform.node, 1);
#endif

    for (i = 0, target = group->targets; i < group->count; i++, target++) {
        attach_vector(&target->position.node, args->parent);
        get_position(&target->character, &target->position.v);
        target->position.v.w = 1.0f;
        sceVu0ApplyMatrix(&group->positions[i], matrix, &target->position.v);
        attach_vector(&target->scale.node, args->parent);
        MsGetChrScale(target->character.id, &target->scale.v.x);
        target->scale.v.w = Ch_GetDataScale((struct Chr *)target->character.chr) * 0.001f;
        attach_rotation(&target->rotation.node, args->parent);
        get_rotation(&target->character, &target->rotation.v);
        link_transform(&target->drawable.components, args->parent, &group->drawable, &target->position, &target->rotation, &target->scale);
#ifdef TARGET_GROUP_HEIGHT_OFFSET
        visit_nodes(&target->drawable.transform.node, 0);
#endif
        attach_drawable(&target->character, &target->drawable);
    }
}
