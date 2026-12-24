#include "ego.h"

typedef struct {
    EgoClass *klass;
    u8 pad04[0x28];
    float f2c;
    int w30, w34, w38, w3c;
    void *p40;
    void *p44;
} EgoBonePos;
typedef struct {
    EgoBonePos *obj;
    void *p04;
    void *p08;
    void *p0c;
} Ovl9386Msg83e8;
extern void EgoNode_attach(Ovl9386Msg83e8 *msg);
extern EgoClass g_ego_bone_pos_class; /* EgoBonePos */

void EgoBonePos_init(Ovl9386Msg83e8 *msg) {
    EgoNode_attach(msg);
    msg->obj->f2c = 1.0f;
    msg->obj->p40 = msg->p08;
    msg->obj->p44 = msg->p0c;
    msg->obj->w30 = 0;
    msg->obj->w34 = 0;
    msg->obj->w38 = 0;
    msg->obj->w3c = 0;
    msg->obj->klass = &g_ego_bone_pos_class;
}
