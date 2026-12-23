#include "p6_short_visit.h"
#include "ovl_resident.h"

typedef struct EgoThCst EgoThCst;
struct EgoThCst {
    EgoClass *klass;    /* 0x00 */
    EgoThCst *prev;          /* 0x04 */
    EgoThCst *next;          /* 0x08 */
    EgoThCst *tail;          /* 0x0C */
    EgoThCst *head;          /* 0x10 */
    EgoThCst *parent;        /* 0x14 */
    u16 child_count;          /* 0x18 */
    u8 visit_id;              /* 0x1A */
    u8 pad1B[5];              /* 0x1B */
    float f20[4];             /* 0x20 */
    u8 data30[0x10];          /* 0x30 */
    void *p40;                /* 0x40 */
    u8 *p44;                  /* 0x44 */
    u8 *p48;                  /* 0x48 */
    u8 *p4C;                  /* 0x4C */
    void *p50;                /* 0x50 */
    u8 flag54;                /* 0x54 */
};

typedef struct Visit11AA0 {
    EgoThCst *node;          /* 0x00 */
    u8 visited;               /* 0x04 */
    u8 visit_id;              /* 0x05 */
} Visit11AA0;

typedef struct {
    u8 *a;
    u8 *b;
    void *c;
    void *d;
    u8 *e;
    float *f;
} Params11AA0;

typedef struct {
    void *a;
    u8 *b;
    float *c;
} Msg11AA0;

typedef struct {
    float v[4];
} Vec4F __attribute__((aligned(16)));

typedef struct {
    float v[2];
} Vec2F_09114_01b11aa0;

extern const Vec4F D_01B1FBE0;
extern const Vec2F_09114_01b11aa0 D_01B1FBF0;
extern u8 g_sym_0f00[];
extern u8 g_sym_0048[];

extern void EgoThCst_add_bp(void *);
extern void KeThCp_Update(void *);
extern void KeThCp_Draw(void *, void *, float *, void *, void *, unsigned long, unsigned long, float *);

static inline void iter_children(Visit11AA0 *it)
{
    EgoThCst *root = it->node;
    EgoThCst *n;

    if (root->visit_id == it->visit_id) {
        it->visited = 0;
        return;
    }
    n = root->head;
    while (n != root) {
        it->node = n;
        n = n->next;
        it->node->klass->methods[EGO_NODE_VISIT].visitShort((EgoShortVisit *)it);
    }
    it->node = root;
    root->visit_id = it->visit_id;
    it->visited = 1;
}

void EgoThCst_visit(Visit11AA0 *ctx)
{
    u8 unused[0x40];
    Vec4F vec = D_01B1FBE0;
    Params11AA0 params;
    Vec2F_09114_01b11aa0 scale = D_01B1FBF0;
    Msg11AA0 msg;
    (void)unused;

    iter_children(ctx);

    if (ctx->visited & 1) {
        EgoThCst *n = ctx->node;
        {
            Msg11AA0 *hp = &msg;
            if (n->flag54 & 1) {
                u8 *p44 = n->p44;
                msg.a = n;
                __asm__("" : "+r"(p44)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                msg.b = p44 + 0x20;
                hp->c = vec.v;
                EgoThCst_add_bp(hp);
                n->flag54 &= 0xFE;
            }
        }
        {
            register u8 *sp_p __asm__("$29"); /* DEBT(REG): pin to match ee-gcc allocation */
            sceVu0Normalize((float *)(sp_p + 0x40), n->p48 + 0xA0);
        }
        {
            u8 *p4C = n->p4C;
            void *p50 = n->p50;
            void *p40 = n->p40;
            u8 *p44 = n->p44;
            vec.v[3] = 1.0f;
            params.b = p4C + 0x20;
            params.d = p50;
            params.c = p40;
            params.e = p44 + 0x20;
            params.f = vec.v;
            params.a = n->data30;
        }
        KeThCp_Update(&params);
        KeThCp_Draw(n->data30, g_sym_0f00, scale.v, n->p40, g_sym_0048, 0x48, 0x51801UL, n->f20);
    }
}
