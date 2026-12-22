#include "target_group.h"
#include "character_node_init.h"
#include "vector_ops.h"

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

extern EgoClass D_01B09EF0; /* EgoTgts */
extern u8 D_01B00AB0[];
extern void func_01B11B20(CharacterNodeInit *);
extern void func_01B11768(TargetPositionCommand *);
extern void func_01B11998(TargetPositionCommand *);
extern void func_01B11810(TargetPositionCommand *);
extern void func_01B15578(EgoAttachArg *);
extern void func_01B160E0(EgoAttachArg *);
extern void func_01B16D98(ComponentTransformInit *);
extern void func_01B16E20(EgoIter *);
extern void func_01B11AB0(TargetRotationCommand *);
extern void func_01B11420(TargetDrawableCommand *);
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
    func_01B11B20(&m);
}

static __inline__ void attach_vector(EgoNode *node, EgoNode *parent)
{
    EgoAttachArg m;
    m.node = node;
    m.parent = parent;
    func_01B15578(&m);
}

static __inline__ void attach_rotation(EgoNode *node, EgoNode *parent)
{
    EgoAttachArg m;
    m.node = node;
    m.parent = parent;
    func_01B160E0(&m);
}

static __inline__ void get_position(EgoChr *character, EgoFloat4 *out)
{
    TargetPositionCommand m;
    m.character = character;
    m.out = out;
    func_01B11768(&m);
}

static __inline__ void get_position_r(EgoChr *character, EgoFloat4 *out)
{
    TargetPositionCommand m;
    m.out = out;
    m.character = character;
    func_01B11768(&m);
}

static __inline__ void get_ground2(EgoChr *character, EgoFloat4 *out)
{
    TargetPositionCommand m;
    m.out = out;
    m.character = character;
    func_01B11998(&m);
}

static __inline__ void get_center(EgoChr *character, EgoFloat4 *out)
{
    TargetPositionCommand m;
    m.out = out;
    m.character = character;
    func_01B11810(&m);
}

static __inline__ void get_rotation(EgoChr *character, EgoInt4 *out)
{
    TargetRotationCommand m;
    m.character = character;
    m.out = out;
    func_01B11AB0(&m);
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
    func_01B16D98(&m);
}

static __inline__ void link_group_transform(void *object, EgoNode *parent, void *position, void *rotation, void *scale)
{
    ComponentTransformInit m;
    m.object = object;
    m.parent = parent;
    m.componentData = D_01B00AB0;
    m.position = position;
    m.rotation = rotation;
    m.scale = scale;
    func_01B16D98(&m);
}

static __inline__ void visit_nodes(EgoNode *node, int mark)
{
    EgoIter m;
    m.cur = node;
    m.mark = mark;
    func_01B16E20(&m);
}

static __inline__ void attach_drawable(EgoChr *character, TargetDrawable *drawable)
{
    TargetDrawableCommand m;
    m.character = character;
    m.drawable = drawable;
    func_01B11420(&m);
}

void func_01B0E198(TargetGroupInit *args)
{
    EgoFloat4 matrix[4], position, sum;
    EgoNode *node = &args->group->node;
    TargetGroup *group;
    Target *target;
    EgoNode *parent = args->parent;
    int i;

    node->klass = &D_01B09EF0;
    node->mark = 0xff;
    node->last = node;
    node->first = node;
    node->parent = parent;
    node->b1B = 0;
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
    group->w171C = args->w0C;
    group->sourceId = args->sourceId;
    {
        u8 flags = args->flags | 2;
        /* DEBT(ORDER): Retail evaluates bit 0 before storing the flags and querying the target list. */
        __asm__("" : : "r"(flags & 1));
        group->flags = flags;
    }
    /* DEBT(FAKE): Empty instructions. Retail has more insns at GCSE time, which sizes the expression hash
       table so PRE numbers the hoisted group field addresses, and so their spill slots, in retail order. */
    __asm__("");
#ifdef TARGET_GROUP_SPECIAL_CENTER
    __asm__("");
#endif
    group->ids = MsGetTargetList(group->sourceId, &group->count);
    /* DEBT(ORDER): Require group->ids at this point to constrain instruction scheduling. */
    __asm__("");
    for (i = 0, target = group->targets; i < group->count; i++, target++) {
        attach_character(&target->character, args->parent, group->ids[i]);
#ifdef TARGET_GROUP_SPECIAL_CENTER
        target->age = 0;
#else
        get_position_r(&target->character, &position);
        get_ground2(&target->character, &sum);
        target->age = 0;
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
            group->flags |= 8;
            goto center_ready; /* goto: search hit: skip remaining targets and average calculation */
        }
        get_center(&group->targets[i].character, &position);
#else
    for (i = 0; i < group->count; i++) {
        get_center(&group->targets[i].character, &position);
#endif
        __asm__ volatile("lqc2 $vf1, 0(%0)" : : "r"(&sum) : "memory");
        __asm__ volatile("lqc2 $vf2, 0(%0)" : : "r"(&position) : "memory");
        __asm__ volatile("lqc2 $vf3, 0(%0)" : : "r"(&sum) : "memory");
        __asm__ volatile("vadd.xyz $vf3,$vf1,$vf2");
        __asm__ volatile("sqc2 $vf3, 0(%0)" : : "r"(&sum) : "memory");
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
    sceVu0InversMatrix(matrix, group->drawable.transform.mA0);
#ifdef TARGET_GROUP_HEIGHT_OFFSET
    group->center.v.y += args->heightOffset;
    visit_nodes(&group->drawable.transform.node, 1);
#endif

    i = 0;
    target = group->targets;
    if (group->count > 0) {
        do {
            attach_vector(&target->position.node, args->parent);
            get_position(&target->character, &target->position.v);
            target->position.v.w = 1.0f;
            sceVu0ApplyMatrix(&group->positions[i], matrix, &target->position.v);
            attach_vector(&target->scale.node, args->parent);
            MsGetChrScale(target->character.id, &target->scale.v.x);
            target->scale.v.w = Ch_GetDataScale(target->character.chr) * 0.001f;
            attach_rotation(&target->rotation.node, args->parent);
            get_rotation(&target->character, &target->rotation.v);
            link_transform(&target->drawable.components, args->parent, &group->drawable, &target->position, &target->rotation, &target->scale);
#ifdef TARGET_GROUP_HEIGHT_OFFSET
            visit_nodes(&target->drawable.transform.node, 0);
#endif
            attach_drawable(&target->character, &target->drawable);
            i++;
            target++;
        } while (i < group->count);
    }
}
