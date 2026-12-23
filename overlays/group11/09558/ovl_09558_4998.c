#include "model_node.h"
#include "ovl_resident.h"
#include "externs.h"



void passado_needle_mesh_start(MeshEffect *effect, EgoStdMat *parent, EgoVec *origin) {
    union {
        void *words[4];
        MeshInit mesh;
        struct { MeshEffect *effect; void (*callback)(MeshTask *); MeshEffect *work; } task;
    } arg;
    EgoStdMatInit link;
    EgoStdMat *transform = &effect->transform;
    EgoVec *position = &effect->position;
    EgoVec *scale = &effect->scale;

    arg.task.effect = effect;
    arg.task.callback = passado_needle_mesh_task;
    arg.task.work = effect;
    EgoTask_init(&arg);

    arg.words[0] = D_01B00B80;
    arg.words[1] = effect;
    EgoTaskTag_push_back(&arg);

    arg.words[0] = position;
    arg.words[1] = D_01B00B98;
    func_01B0B2C0(&arg);

    effect->position.v.x = origin->v.x;
    effect->position.v.y = -0.5f;
    effect->position.v.z = origin->v.z;
    effect->position.v.w = 1.0f;

    arg.words[0] = scale;
    arg.words[1] = D_01B00B98;
    func_01B0B2C0(&arg);

    effect->scale.v.x = 1.0f;
    effect->scale.v.y = 1.0f;
    effect->scale.v.z = 1.0f;
    effect->scale.v.w = 0.049999997f;

    {
        EgoStdMatInit *p = &link;
        p->ringParent = (EgoNode *)D_01B00B98;
        link.parent = parent;
        link.n0 = position;
        p->n1 = (EgoIVec *)D_01B00940;
        link.n2 = scale;
        link.obj = transform;
        func_01B0CAE0(p);
    }

    {
        MeshData *mesh = op_oef2_a_get(D_01B007A8, 4, 0);
        arg.mesh.draw = &effect->draw;
        arg.mesh.parent = (EgoNode *)D_01B00BB8;
        arg.mesh.transform = transform;
        arg.mesh.mesh = mesh;
        EgoOmd_init(&arg.mesh);
    }

    effect->state = 0;
    ((u8 *)&effect->draw.color)[3] = 0x40;
}
