#include "p6_short_visit.h"

#include "ovl_resident.h"
typedef struct Msg45B8 Msg45B8;
typedef struct EgoShake EgoShake;

struct EgoShake {
    EgoClass *klass;  /* 0x00 */
    u8 pad04[0x04]; /* 0x04 */
    EgoShake *next; /* 0x08 */
    u8 pad0C[0x04]; /* 0x0C */
    EgoShake *first;/* 0x10 */
    u8 pad14[0x06]; /* 0x14 */
    u8 tag;         /* 0x1A */
    u8 pad1B;       /* 0x1B */
    float f1C;      /* 0x1C */
    float f20;      /* 0x20 */
    float f24;      /* 0x24 */
    float f28;      /* 0x28 */
    float f2C;      /* 0x2C */
    u8 flags;       /* 0x30 */
};

struct Msg45B8 {
    EgoShake *node;
    u8 flags;
    u8 tag;
};

extern void MsScreenOffset(float, float);
extern void EgoNode_detach(void *);
extern void effect_clear_screen_offset(void *);

void EgoShake_visit(Msg45B8 *a0)
{
    void *m0;
    void *m1;
    EgoShake *node = a0->node;

    if (node->tag == a0->tag) {
        a0->flags = 0;
    } else {
        EgoShake *c = node->first;
        while (c != node) {
            a0->node = c;
            c = c->next;
            a0->node->klass->methods[EGO_NODE_VISIT].visitShort((EgoShortVisit *)a0);
        }
        a0->node = node;
        node->tag = a0->tag;
        a0->flags = 1;
    }

    if (a0->flags & 1) {
        node = a0->node;
        if (node->flags & 1) {
            if (node->f2C-- != 0.0f) {
                float r = frnd() - 0.99f;
                int s1 = 1 - (MsRnd() & 2);
                float x = (node->f1C + node->f20 * r) * (float)s1;
                int s2i = 1 - (MsRnd() & 2);
                float y = (node->f24 + node->f28 * r) * (float)s2i;
                MsScreenOffset(x, y);
            } else {
                node->flags &= ~1;
                if (node->flags & 2) {
                    m0 = node;
                    EgoNode_detach(&m0);
                    m1 = node;
                    effect_clear_screen_offset(&m1);
                }
            }
        }
    }
}
