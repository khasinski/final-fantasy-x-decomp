#include "p6_short_visit.h"

typedef struct {
    EgoClass *klass;
    u8 pad04[0x1c];
    u8 b20[0x10];
    u8 b30[0x10];
    void *p40;
} EgoMulVec;
typedef struct {
    EgoMulVec *obj;
    u8 b04;
    u8 b05;
} Ovl9423Msg_09423;
typedef struct {
    EgoMulVec *obj;
    u8 b04;
    u8 b05;
    u8 pad06[2];
} Ovl9423Call;
extern void EgoVec_visit(Ovl9423Msg_09423 *msg);
extern void fn_sys_2dd050(void *, void *, void *);
void EgoMulVec_visit(Ovl9423Msg_09423 *msg) {
    EgoMulVec *obj;
    Ovl9423Call call;
    EgoVec_visit(msg);
    if ((u8)(msg->b04 & 1) == 0) {
        return;
    }
    obj = msg->obj;
    call.b05 = msg->b05;
    call.obj = (EgoMulVec *)obj->p40;
    call.obj->klass->methods[EGO_NODE_VISIT].visitShort((EgoShortVisit *)&call);
    fn_sys_2dd050(obj->b20, ((EgoMulVec *)obj->p40)->b20, obj->b30);
}
