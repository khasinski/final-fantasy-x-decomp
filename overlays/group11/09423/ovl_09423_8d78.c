#include "ego.h"

typedef struct {
    EgoClass *klass;
    u8 pad04[0x2c];
    float f30, f34, f38, f3c;
    void *p40;
} EgoMulVec;
typedef struct {
    EgoMulVec *obj;
    void *p04;
    void *p08;
} Ovl9423Msg_09423_8d78;
extern EgoClass g_ego_mul_vec_class; /* EgoMulVec */
extern void EgoNode_attach(Ovl9423Msg_09423_8d78 *msg);
void EgoMulVec_init(Ovl9423Msg_09423_8d78 *msg) {
    msg->obj->klass = &g_ego_mul_vec_class;
    EgoNode_attach(msg);
    msg->obj->p40 = msg->p08;
    msg->obj->f30 = 1.0f;
    msg->obj->f34 = 1.0f;
    msg->obj->f38 = 1.0f;
    msg->obj->f3c = 1.0f;
}
