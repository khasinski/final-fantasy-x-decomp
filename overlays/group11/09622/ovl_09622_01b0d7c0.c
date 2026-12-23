#include "p6_short_visit.h"

#include "ovl_resident.h"
typedef struct EgoThCst EgoThCst;

struct EgoThCst {
    EgoClass *klass;
    EgoThCst *prev;
    EgoThCst *next;
    EgoThCst *tail;
    EgoThCst *head;
    EgoThCst *parent;
    u16 nchild;
    u8 b1A;
    u8 b1B;
    u8 pad1C[4];
    u8 f20[0x10];
    u8 f30[0x10];
    void *p40;
    u8 *p44;
    u8 *p48;
    u8 *p4C;
    void *p50;
    u8 b54;
};

typedef struct {
    EgoThCst *node;
    u8 flag4;
    u8 stamp5;
} CtxD7C0;

extern s32 D_01B00040;
extern u8 D_01B00048[];
extern u8 D_01B00920[];

extern void EgoThCst_add_bp(void *);
extern void KeThCp_Update(void *);
extern void KeThCp_Draw(void *, void *, void *, void *, void *, unsigned long, unsigned long, void *);

typedef union {
    float f[4];
    unsigned long d[2];
} Vec4D7C0;

/* Vector helpers; each returns the vector that was written. */
static __inline__ float *vec_scale(float *out, void *in, float factor)
{
    sceVu0ScaleVector(out, in, factor);
    return out;
}

static __inline__ float *vec_normalize(float *v)
{
    sceVu0Normalize(v, v);
    return v;
}

/* One step of a particle from `position` towards `target`. */
typedef struct {
    void *velocity;
    void *target;
    void *points;
    void *config;
    void *position;
    float *direction;
} ThCpStep;

static __inline__ void ego_th_cst_add_bp(EgoThCst *particle, void *position, float *direction)
{
    struct { EgoThCst *particle; void *position; float *direction; } m;
    m.particle = particle;
    m.position = position;
    m.direction = direction;
    EgoThCst_add_bp(&m);
}

void EgoThCst_visit(CtxD7C0 *s1) {
    u8 pad00[0x40];
    Vec4D7C0 vec40 = {{ 0.0f, 0.0f, -1.0f, 1.0f }};
    ThCpStep step;
    float sp70[2] = { 1.0f, 13.0f / 12.0f };
    EgoThCst *s2 = s1->node;
    (void)pad00;

    if (s2->b1A == s1->stamp5) {
        s1->flag4 = 0;
    } else {
        EgoThCst *s0 = s2->head;
        while (s0 != s2) {
            s1->node = s0;
            s0 = s0->next;
            s1->node->klass->methods[EGO_NODE_VISIT].visitShort((EgoShortVisit *)s1);
        }
        s1->node = s2;
        s2->b1A = s1->stamp5;
        s1->flag4 = 1;
    }

    if (s1->flag4 & 1) {
        EgoThCst *s0 = s1->node;
        void *target, *position, *points, *config;

        vec_scale(vec40.f, s0->p48 + 0xC0, -1.0f);
        vec_normalize(vec40.f);
        vec40.f[3] = 1.0f;

        if (s0->b54 & 1) {
            ego_th_cst_add_bp(s0, s0->p44 + 0x20, vec40.f);
            s0->b54 &= ~1;
        }

        target = s0->p4C + 0x20;
        position = s0->p44 + 0x20;
        config = s0->p50;
        points = s0->p40;
        step.velocity = s0->f30;
        step.target = target;
        step.config = config;
        step.points = points;
        step.position = position;
        step.direction = vec40.f;
        if (D_01B00040 == 0) {
            KeThCp_Update(&step);
        }
        KeThCp_Draw(s0->f30, D_01B00920, sp70, s0->p40, D_01B00048, 0x48, 0x51801UL, s0->f20);
    }
}
