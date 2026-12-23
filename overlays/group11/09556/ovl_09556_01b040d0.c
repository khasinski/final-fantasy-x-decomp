#include "razzia.h"
#include "externs.h"

extern void EgoStdMat_detach(void *m);
extern void EgoStdMat_free(void *m);
extern void EgoVec_detach(void *m);
extern void EgoVec_free(void *m);
extern void EgoIVec_detach(void *m);
extern void EgoIVec_free(void *m);

static __inline__ void ego_std_mat_detach(EgoStdMat *obj)
{
    EgoStdMat *m = obj;
    EgoStdMat_detach(&m);
}

static __inline__ void ego_std_mat_free(EgoStdMat *obj)
{
    EgoStdMat *m = obj;
    EgoStdMat_free(&m);
}

static __inline__ void ego_vec_detach(EgoVec *obj)
{
    EgoVec *m = obj;
    EgoVec_detach(&m);
}

static __inline__ void ego_vec_free(EgoVec *obj)
{
    EgoVec *m = obj;
    EgoVec_free(&m);
}

static __inline__ void ego_ivec_detach(EgoIVec *obj)
{
    EgoIVec *m = obj;
    EgoIVec_detach(&m);
}

static __inline__ void ego_ivec_free(EgoIVec *obj)
{
    EgoIVec *m = obj;
    EgoIVec_free(&m);
}

void razzia_lance_aura_task(EgoTaskCall *call)
{
    RazziaLanceAura *o = call->context;
    EgoFloat4 color;

retry:
    switch (o->state) {
    case 0:
        o->timer = 12;
        o->state = 1;
        /* fallthrough */
    case 1:
        if (o->timer <= 0) {
            ego_part_init(&o->particle, &D_01B00908, &o->transform, D_01B11CDC, &D_01B11CB0, 0);
            o->state++;
            o->timer = o->delay + 30;
        }
        break;
    case 2:
        if (o->timer <= 0) {
            color.x = 1.0f;
            color.y = 1.0f;
            color.z = 1.0f;
            color.w = 0.0f;
            ego_part_start_color_fade(&o->particle, &color, 20);
            o->state++;
        }
        break;
    case 3:
        if (!(o->particle.flags & 1)) {
            o->state = 10000;
            goto retry; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        break;
    case 10000:
        ego_part_free(&o->particle);
        ego_part_stop(&o->particle);
        ego_std_mat_detach(&o->transform);
        ego_std_mat_free(&o->transform);
        ego_vec_detach(&o->scale);
        ego_vec_free(&o->scale);
        ego_vec_detach(&o->position);
        ego_vec_free(&o->position);
        ego_ivec_detach(&o->rotation);
        ego_ivec_free(&o->rotation);
        ego_task_unlink(call->task);
        o->state = 20000;
        break;
    }

    o->timer--;
}
