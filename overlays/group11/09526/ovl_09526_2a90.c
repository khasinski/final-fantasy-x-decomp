#include "ego.h"
#include "ovl_resident.h"

typedef struct EgoMovMat {
    EgoClass *klass;
    struct EgoMovMat *next;
    struct EgoMovMat *prev;
    struct EgoMovMat *head;
    struct EgoMovMat *tail;
    struct EgoMovMat *parent;
    u16 count;
    u8 b1A;
    u8 b1B;
    u8 pad1C[0x04];
    float m20[16];
    float m60[16];
    u8 padA0[0x10];
    float fB0;
    float fB4;
    float fB8;
    float fBC;
    u8 padC0[0x20];
    float mE0[16];
    float f120;
    float f124;
    float f128;
    void *p12C;
    float v130[4];
    void *p140;
    void *p144;
    void *p148;
    u8 b14C;
    u8 pad14D[0x03];
    float f150;
    void *p154;
} EgoMovMat;

typedef struct {
    EgoMovMat *node;
    EgoMovMat *parent;
    void *p08;
    void *p0C;
    void *p10;
} OvlInitArgs;

extern u8 g_ego_unit_scale_vec[];
extern u8 g_root_rot[];
extern u8 g_root_mat[];
extern EgoClass g_ego_mov_mat_class; /* EgoMovMat */

void EgoMovMat_init(OvlInitArgs *args)
{
    EgoMovMat *n;
    EgoMovMat *p;

    n = args->node;
    p = args->parent;
    n->b1A = 0xFF;
    n->tail = n;
    n->head = n;
    n->parent = p;
    n->b1B = 0;
    if (p != 0) {
        n->next = p;
        n->prev = p->tail;
        if (p->tail == p) {
            p->head = n;
        } else {
            p->tail->next = n;
        }
        p->tail = n;
        p->count++;
    }
    {
        void *p10 = args->p10;
        void *p08 = args->p08;
        void *p0C;
        n->p154 = p10;
        p0C = args->p0C;
        n->b14C = 0;
        n->fB0 = 0.0f;
        n->fB8 = 0.0f;
        n->fBC = 0.0f;
        n->f128 = 0.0f;
        n->f124 = 0.0f;
        n->f120 = 0.0f;
        n->p140 = p08;
        n->p148 = g_root_rot;
        n->p144 = p0C;
        n->p12C = g_root_mat;
        n->f150 = 1.0f;
        n->fB4 = 1.0f;
    }
    sceVu0UnitMatrix(n->m60);
    sceVu0CopyMatrix(n->mE0, n->m60);
    sceVu0CopyMatrix(n->m20, n->m60);
    sceVu0CopyVector(n->v130, g_ego_unit_scale_vec);
    args->node->klass = &g_ego_mov_mat_class;
}
