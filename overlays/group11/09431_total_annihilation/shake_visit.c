#include "shared/ego/node/short_visit.h"

typedef struct EgoShake EgoShake;

struct EgoShake {
    EgoClass *klass; /* 0x00 */
    u32 pad04;             /* 0x04 */
    EgoShake *next;       /* 0x08 */
    u32 pad0c;             /* 0x0c */
    EgoShake *last;       /* 0x10 */
    u32 pad14;             /* 0x14 */
    u8 pad18[2];           /* 0x18 */
    u8 mark;              /* 0x1a */
    u8 pad1b;              /* 0x1b */
    float xBase;             /* 0x1c */
    float xRange;             /* 0x20 */
    float yBase;             /* 0x24 */
    float yRange;             /* 0x28 */
    float framesLeft;           /* 0x2c */
    u8 flags;              /* 0x30 */
};

typedef struct EgoShakeVisit {
    EgoShake *node;       /* 0x00 */
    u8 done;            /* 0x04 */
    u8 mark;       /* 0x05 */
} EgoShakeVisit;

extern float frnd(void);
extern s32 MsRnd(void);
extern void MsScreenOffset(float, float);
extern void EgoNode_detach(EgoShake **);
extern void effect_clear_screen_offset(EgoShake **);

void EgoShake_visit(EgoShakeVisit *visit) {
    EgoShake *self = visit->node;
    EgoShake *child;

    if (self->mark == visit->mark) {
        visit->done = 0;
    } else {
        child = self->last;
        while (child != self) {
            visit->node = child;
            child = child->next;
            visit->node->klass->methods[EGO_NODE_VISIT].visitShort((EgoShortVisit *)visit);
        }
        visit->node = self;
        self->mark = visit->mark;
        visit->done = 1;
    }

    if (visit->done & 1) {
        self = visit->node;
        if (self->flags & 1) {
            if (self->framesLeft-- != 0.0f) {
                float r = frnd() - 0.99f;
                float x = (self->xBase + self->xRange * r) * (float)(1 - (MsRnd() & 2));
                float y = (self->yBase + self->yRange * r) * (float)(1 - (MsRnd() & 2));
                MsScreenOffset(x, y);
            } else {
                self->flags &= ~1;
                if (self->flags & 2) {
                    EgoShake *detached;
                    EgoShake *cleared;
                    detached = self;
                    EgoNode_detach(&detached);
                    cleared = self;
                    effect_clear_screen_offset(&cleared);
                }
            }
        } else {
            MsScreenOffset(0.0f, 0.0f);
        }
    }
}
