#include "p6_short_visit.h"

typedef struct EgoShake EgoShake;

struct EgoShake {
    EgoClass *klass; /* 0x00 */
    u32 pad04;             /* 0x04 */
    EgoShake *next;       /* 0x08 */
    u32 pad0c;             /* 0x0c */
    EgoShake *child;      /* 0x10 */
    u32 pad14;             /* 0x14 */
    u8 pad18[2];           /* 0x18 */
    u8 state;              /* 0x1a */
    u8 pad1b;              /* 0x1b */
    float f1c;             /* 0x1c */
    float f20;             /* 0x20 */
    float f24;             /* 0x24 */
    float f28;             /* 0x28 */
    float timer;           /* 0x2c */
    u8 flags;              /* 0x30 */
};

typedef struct Visit1ED48 {
    EgoShake *node;       /* 0x00 */
    u8 visited;            /* 0x04 */
    u8 target_state;       /* 0x05 */
} Visit1ED48;

extern float func_001aced8(void);
extern s32 func_001acea0(void);
extern void func_001aac18(float, float);
extern void EgoNode_detach(EgoShake **);
extern void effect_clear_screen_offset(EgoShake **);

void EgoShake_visit(Visit1ED48 *v) {
    EgoShake *self = v->node;
    EgoShake *cur;

    if (self->state == v->target_state) {
        v->visited = 0;
    } else {
        cur = self->child;
        while (cur != self) {
            v->node = cur;
            cur = cur->next;
            v->node->klass->methods[EGO_NODE_VISIT].visitShort((EgoShortVisit *)v);
        }
        v->node = self;
        self->state = v->target_state;
        v->visited = 1;
    }

    if (v->visited & 1) {
        self = v->node;
        if (self->flags & 1) {
            if (self->timer-- != 0.0f) {
                float r = func_001aced8() - 0.99f;
                float x = (self->f1c + self->f20 * r) * (float)(1 - (func_001acea0() & 2));
                float y = (self->f24 + self->f28 * r) * (float)(1 - (func_001acea0() & 2));
                func_001aac18(x, y);
            } else {
                self->flags &= ~1;
                if (self->flags & 2) {
                    EgoShake *arg0;
                    EgoShake *arg1;
                    arg0 = self;
                    EgoNode_detach(&arg0);
                    arg1 = self;
                    effect_clear_screen_offset(&arg1);
                }
            }
        } else {
            func_001aac18(0.0f, 0.0f);
        }
    }
}
