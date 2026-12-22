#include "p6_overlay.h"
#include "vu0.h"
#include "externs.h"

extern EgoClass D_01B057B0; /* EgoCamMat */
extern void EgoNode_append_child(void *);
extern void MsBattleSpecialCameraPause(int);
extern int MsCameraGetID(int);

typedef struct {
    EgoNode node;        /* 0x000 */
    u8 pad01C[0x110];
    void *p12C;         /* 0x12C */
    u8 pad130[0x10];
    void *p140;         /* 0x140 */
    void *p144;         /* 0x144 */
    void *p148;         /* 0x148 */
    u8 b14C;            /* 0x14C */
    u8 pad14D[0x13];
    s32 w160;           /* 0x160 */
    s32 w164;           /* 0x164 */
    s32 w168;           /* 0x168 */
    s32 w16C;           /* 0x16C */
    u8 pad170[4];
    s32 w174;           /* 0x174 */
    u8 pad178[4];
    u8 b17C;            /* 0x17C */
    u8 pad17D[3];
    u8 x180[0x20];      /* 0x180 */
    u8 x1A0[0x10];      /* 0x1A0 */
    u8 x1B0[0x20];      /* 0x1B0 */
    u8 x1D0[0x10];      /* 0x1D0 */
    u8 x1E0[0x20];      /* 0x1E0 */
    u8 x200[0x10];      /* 0x200 */
} ObjA180;

typedef struct {
    ObjA180 *obj;       /* 0x00 */
    EgoNode *parent;     /* 0x04 */
    void *p08;          /* 0x08 */
    void *p0C;          /* 0x0C */
    void *p10;          /* 0x10 */
    void *p14;          /* 0x14 */
    s32 w18;            /* 0x18 */
    s32 w1C;            /* 0x1C */
    s32 w20;            /* 0x20 */
    s32 w24;            /* 0x24 */
} ArgA180;

void func_01B0A180(ArgA180 *a0)
{
    void *m[2];
    ObjA180 *s0 = a0->obj;
    void *s2 = s0->x1E0;
    void *s3 = s0->x1B0;
    void *s4 = s0->x180;
    EgoNode *p;

    m[0] = s2;
    m[1] = 0;
    func_01B11310(m);

    m[0] = s3;
    m[1] = 0;
    func_01B0F5A0(m);

    m[0] = s4;
    m[1] = 0;
    func_01B0F5A0(m);

    {
        ObjA180 *a2 = a0->obj;
        p = a0->parent;
        a0->p0C = a2->x180;
        a0->p10 = a2->x1E0;
        a0->p14 = a2->x1B0;
        a2->node.mark = 0xFF;
        a2->node.last = &a2->node;
        a2->node.first = &a2->node;
        a2->node.parent = p;
        a2->node.b1B = 0;
        if (p != 0) {
            a2->node.next = p;
            a2->node.prev = p->last;
            if (p->last == p) {
                p->first = &a2->node;
            } else {
                p->last->next = &a2->node;
            }
            p->last = &a2->node;
            p->count++;
        }

        {
            void *p0C = a0->p0C;
            void **mp = m;
            void *p10 = a0->p10;
            void *p08;
            void *p14;
            a2->p140 = p0C;
            p08 = a0->p08;
            p14 = a0->p14;
            a2->b14C = 0;
            __asm__ volatile("" : "+r"(mp)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            a2->p144 = p14;
            a2->p12C = p08;
            a2->p148 = p10;
            m[0] = s0;
            m[1] = s2;
            EgoNode_append_child(mp);
        }
    }

    m[0] = s0;
    m[1] = s3;
    EgoNode_append_child(m);

    m[0] = s0;
    m[1] = s4;
    EgoNode_append_child(m);

    __asm__ volatile(
        "vaddw.xyz $vf31xyz, $vf0xyz, $vf0w\n\t"
        "sqc2 $vf0, 0(%0)\n\t"
        "sqc2 $vf0, 0(%2)\n\t"
        "vmove.w $vf31w, $vf0w\n\t"
        "sqc2 $vf31, 0(%1)"
        :
        : "r"(s0->x200), "r"(s0->x1D0), "r"(s0->x1A0)
        : "memory");

    s0->b17C = 0;
    {
        s32 w1C = a0->w1C;
        s32 w18 = a0->w18;
        s0->w160 = w1C;
        s0->w168 = w18;
    }
    {
        s32 w24 = a0->w24;
        s32 w20 = a0->w20;
        s0->w164 = w24;
        s0->w16C = w20;
    }
    MsBattleSpecialCameraPause(1);
    s0->w174 = MsCameraGetID(0);

    a0->obj->node.klass = &D_01B057B0;
}
