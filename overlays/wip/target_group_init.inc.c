#include "p6_overlay.h"
#include "transform_node_init.h"
#include "vector_ops.h"

typedef union {
    P6Obj150 transform;
    ComponentTransformNode components;
} TargetDrawable;

typedef struct {
    P6Node node;
    u8 pad1C[0x34];
    TargetDrawable *boundDrawable;
    int characterId;
    void *character;
    u8 pad5C[0x38];
    u16 flags;
    u8 pad96[0x0a];
    TargetDrawable drawable;
    P6RotNode30 rotation;
    P6Node30 position;
    P6Node30 scale;
    float f280;
    s16 h284;
    u16 age;
    int w288;
    float height;
} Target;

typedef struct {
    P6Node node;
    u8 pad1C[0x14];
    P6Vec positions[8];
#ifdef TARGET_GROUP_SPECIAL_CENTER
    P6Vec special_position;
#endif
    Target targets[8];
    TargetDrawable drawable;
    P6Node30 center;
    P6Node30 scale;
    P6RotNode30 rotation;
    int count;
    float f1714;
    u8 *ids;
    int w171C;
    int sourceId;
    u8 flags;
} TargetGroup;

typedef struct {
    TargetGroup *group;
    P6Node *parent;
    int sourceId;
    int w0C;
    u8 flags;
#ifdef TARGET_GROUP_HEIGHT_OFFSET
    float heightOffset;
#endif
} InitArgs;

typedef struct {
    Target *target;
    P6Vec *out;
} TargetPositionCommand;

typedef struct {
    Target *target;
    P6Node *parent;
    int characterId;
    u8 flags;
} TargetInitCommand;

typedef struct {
    Target *target;
    P6IVec *out;
} TargetRotationCommand;

typedef struct {
    Target *target;
    TargetDrawable *drawable;
} TargetDrawableCommand;

typedef union {
    P6AttachArg node;
    TargetRotationCommand rotation;
    TargetDrawableCommand drawable;
    ComponentTransformInit link;
    TargetPositionCommand position;
    TargetInitCommand attach;
    P6Iter visit;
} Command;

extern P6NodeVt D_01B09EF0;
extern u8 D_01B00AB0[];
extern void func_01B11B20(TargetInitCommand *);
extern void func_01B11768(TargetPositionCommand *);
extern void func_01B11998(TargetPositionCommand *);
extern void func_01B11810(TargetPositionCommand *);
extern void func_01B15578(P6AttachArg *);
extern void func_01B160E0(P6AttachArg *);
extern void func_01B16D98(ComponentTransformInit *);
extern void func_01B16E20(P6Iter *);
extern void func_01B11AB0(TargetRotationCommand *);
extern void func_01B11420(TargetDrawableCommand *);
#ifdef TARGET_GROUP_SPECIAL_CENTER
extern void func_002DD0B0(void *, void *);
#endif
extern void func_002DCE08(void *, void *, void *);
extern void func_002DCF48(void *, void *);
extern int MsGetChrScale(int, float *);
extern float func_00110AF0(void *);

void func_01B0E198(InitArgs *args)
{
#ifdef TARGET_GROUP_SPECIAL_CENTER
    P6Vec matrix[4], position;
    union { P6Vec vector; u32 component[4]; } sumStorage;
#define sum sumStorage.vector
#else
    P6Vec matrix[4], position, sum;
#endif
    union {
        Command cmd;
        struct {
            u8 pad[16];
            Command draw;
        } layer;
    } work;
    TargetGroup *group;
    Target *target;
    P6Node *node = &args->group->node;
    P6Node *parent = args->parent;
    int i;

    node->vt = &D_01B09EF0;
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
    group->flags = args->flags | 2;
    {
        /* DEBT(REG): Keep flag in $3 for the value group->flags & 1. */
        register int flag __asm__("$3") = group->flags & 1;
        /* DEBT(ORDER): Require flag at this point to constrain instruction scheduling. */
        __asm__("" : : "r"(flag));
    }
    group->ids = MsGetTargetList(group->sourceId, &group->count);
    /* DEBT(ORDER): Require group->ids at this point to constrain instruction scheduling. */
    __asm__("" : : "m"(group->ids));
    for (i = 0, target = group->targets; i < group->count; i++, target++) {
#ifndef TARGET_GROUP_SPECIAL_CENTER
        TargetPositionCommand *msg = &work.cmd.position;
#endif
        int id = group->ids[i];
        P6Node *parent = args->parent;
        work.cmd.attach.characterId = id;
        work.cmd.attach.target = target;
        work.cmd.attach.parent = parent;
        work.cmd.attach.flags = 0;
        func_01B11B20(&work.cmd.attach);
#ifdef TARGET_GROUP_SPECIAL_CENTER
        target->age = 0;
#else
        msg->out = &position;
        work.cmd.position.target = target;
        func_01B11768(msg);
        msg->out = &sum;
        work.cmd.position.target = target;
        func_01B11998(msg);
        target->age = 0;
        target->height = position.y - sum.y;
#endif
    }
    work.cmd.node.node = &group->center.node;
    work.cmd.node.parent = args->parent;
    func_01B15578(&work.cmd.node);
#ifdef TARGET_GROUP_SPECIAL_CENTER
    sumStorage.component[2] = sumStorage.component[1] = sumStorage.component[0] = 0;
    for (target = group->targets, i = 0; i < group->count; i++) {
        Target *element = target++;
        if (func_001B4E18(element->characterId) == 0x1084) {
            work.cmd.position.target = element;
            work.cmd.position.out = &group->center.v;
            func_01B11810(&work.cmd.position);
            group->center.v.w = 1.0f;
            func_002DD0B0(&group->special_position, &group->center.v);
            group->flags |= 8;
            goto center_ready;
        }
        work.cmd.position.target = element;
        work.cmd.position.out = &position;
#else
    sum.z = 0.0f;
    sum.y = 0.0f;
    sum.x = 0.0f;
    for (i = 0; i < group->count; i++) {
        TargetPositionCommand *query = &work.cmd.position;
        u8 *record = (u8 *)group + i * sizeof(Target);
        query->out = &position;
        query->target = (Target *)(record + offsetof(TargetGroup, targets));
#endif
        func_01B11810(&work.cmd.position);
        OVL_VEC3_OP("vadd", &sum, &sum, &position);
    }
    {
        float invCount = 1.0f / group->count;
        VU0_LQC2(31, 0, &sum);
        VU0_LQC2(29, 0, &group->center.v);
        VU0_QMTC2_NI(30, invCount);
        VU0_OP("vmulx.xyz $vf29,$vf31,$vf30x");
        VU0_SQC2(29, 0, &group->center.v);
    }
    group->center.v.w = 1.0f;
#ifdef TARGET_GROUP_SPECIAL_CENTER
center_ready:
#endif
    work.cmd.node.node = &group->scale.node;
    work.cmd.node.parent = args->parent;
    func_01B15578(&work.cmd.node);
    group->scale.v.x = 1.0f;
    group->scale.v.y = 1.0f;
    group->scale.v.z = 1.0f;
    group->scale.v.w = 1.0f;
    work.cmd.node.node = &group->rotation.node;
    work.cmd.node.parent = args->parent;
    func_01B160E0(&work.cmd.node);
    group->rotation.v.x = 0;
    group->rotation.v.y = 0;
    group->rotation.v.z = 0;
    work.layer.draw.link.object = &group->drawable.components;
    work.layer.draw.link.parent = args->parent;
    work.layer.draw.link.componentData = D_01B00AB0;
    work.layer.draw.link.position = &group->center;
    work.layer.draw.link.rotation = &group->rotation;
    work.layer.draw.link.scale = &group->scale;
    func_01B16D98(&work.layer.draw.link);
    work.cmd.visit.cur = &group->drawable.transform.node;
    work.cmd.visit.mark = 0;
    func_01B16E20(&work.cmd.visit);
    func_002DCF48(matrix, group->drawable.transform.mA0);
#ifdef TARGET_GROUP_HEIGHT_OFFSET
    group->center.v.y += args->heightOffset;
    work.layer.draw.visit.cur = &group->drawable.transform.node;
    work.layer.draw.visit.mark = 1;
    func_01B16E20(&work.layer.draw.visit);
#endif

    i = 0;
    target = group->targets;
    if (group->count > 0) {
        do {
            work.cmd.node.node = &target->position.node;
            work.cmd.node.parent = args->parent;
            func_01B15578(&work.cmd.node);
            work.cmd.position.target = target;
            work.cmd.position.out = &target->position.v;
            func_01B11768(&work.cmd.position);
            target->position.v.w = 1.0f;
            func_002DCE08(&group->positions[i], matrix, &target->position.v);
            work.cmd.node.node = &target->scale.node;
            work.cmd.node.parent = args->parent;
            func_01B15578(&work.cmd.node);
            MsGetChrScale(target->characterId, &target->scale.v.x);
            {
                float characterScale = func_00110AF0(target->character);
                work.cmd.node.node = &target->rotation.node;
                work.cmd.node.parent = args->parent;
                target->scale.v.w = characterScale * 0.001f;
            }
            func_01B160E0(&work.cmd.node);
            work.cmd.rotation.target = target;
            work.cmd.rotation.out = &target->rotation.v;
            func_01B11AB0(&work.cmd.rotation);
            work.cmd.link.object = &target->drawable.components;
            work.cmd.link.parent = args->parent;
            work.cmd.link.componentData = &group->drawable;
            work.cmd.link.position = &target->position;
            work.cmd.link.rotation = &target->rotation;
            work.cmd.link.scale = &target->scale;
            func_01B16D98(&work.cmd.link);
#ifdef TARGET_GROUP_HEIGHT_OFFSET
            work.layer.draw.visit.cur = &target->drawable.transform.node;
            work.layer.draw.visit.mark = 0;
            func_01B16E20(&work.layer.draw.visit);
#endif
            work.cmd.drawable.target = target;
            work.cmd.drawable.drawable = &target->drawable;
            func_01B11420(&work.cmd.drawable);
            i++;
            target++;
        } while (i < group->count);
    }
}
#ifdef TARGET_GROUP_SPECIAL_CENTER
#undef sum
#endif
