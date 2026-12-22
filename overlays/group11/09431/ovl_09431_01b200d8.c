#include "p6_node.h"
#include "ffx/types.h"
#include "sprite_animation.h"

#include "ovl_resident.h"
#include "externs.h"
typedef struct EgoLzr EgoLzr;

typedef struct {
    EgoLzr *node;
    u8 flags;
    u8 mark;
    u8 pad06[10];
} Visit_09431_01b200d8;

struct EgoLzr {
    EgoClass *klass;
    EgoLzr *next;
    EgoLzr *prev;
    EgoLzr *first;
    EgoLzr *last;
    EgoLzr *parent;
    u16 childCount;
    u8 mark;
    u8 flags;
    u8 pad1C[4];
    Vec4 pos[48];           /* 0x020 */
    SpriteFrameCursor anim[48];     /* 0x320 */
    void *source;           /* 0x3E0 */
    u8 pad3E4[8];           /* 0x3E4 */
    u8 count;               /* 0x3EC */
    u8 pad3ED[3];           /* 0x3ED */
    ShapeAnimation *sheet;     /* 0x3F0 */
    u8 pad3F4[8];           /* 0x3F4 */
    s32 prev_count;         /* 0x3FC */
};

typedef struct {
    void *node;
    u16 count;
    u8 pad06[2];
    Vec4 *samples;
    u32 pad0C;
} SampleRequest_09431_01b200d8;

extern float D_01B00A30[16];
extern float D_01B00A70[16];

extern void func_01B1F340(Visit_09431_01b200d8 *);
extern void func_01B1F7D8(EgoLzr *, int);
extern void func_01B1F758(SampleRequest_09431_01b200d8 *);

static __inline__ void update_particles(Visit_09431_01b200d8 *ctx)
{
    SampleRequest_09431_01b200d8 req;
    float mat[4][4];
    float dst_mat[4][4];
    float pad_mat[8];
    Vec4 vec176;
    Vec4 vec192;
    Vec4 pad_vec;
    Vec4 dir;
    SpriteDraw sprite;
    Visit_09431_01b200d8 visit;
    EgoLzr *n = ctx->node;

    if (n->mark == ctx->mark) {
        ctx->flags = 0;
    } else {
        EgoLzr *c = n->last;
        while (c != n) {
            ctx->node = c;
            c = c->prev;
            ctx->node->klass->methods[EGO_NODE_VISIT].visit((EgoIter *)ctx);
        }
        ctx->node = n;
        n->mark = ctx->mark;
        ctx->flags = 1;
    }

    if (ctx->flags & 1) {
        EgoLzr *node = ctx->node;
        int prev;
        int limit;
        int i;
        int step_flag;
        SpriteFrameCursor *anim;

        visit.node = (EgoLzr *)node->source;
        visit.mark = ctx->mark;
        func_01B1F340(&visit);
        func_01B1F7D8(node, 0);
        req.node = node->source;
        func_01B1F758(&req);

        prev = node->prev_count;
        if (prev < (int)node->count && node->count < 48) {
            if (node->count > 48) {
                node->count = 48;
            }
            step_flag = prev;
            limit = node->count - step_flag;
            anim = &node->anim[step_flag];
            for (i = 0; i < limit; i++) {
                EgoLzr *p;
                float r = func_001ACED8();
                p = (EgoLzr *)((u8 *)node + ((prev + i) << 4));
                p->pos[0].x = r * 6.0f + -9.0f;
                p->pos[0].y = func_001ACED8() * 6.0f + -12.0f;
                p->pos[0].z = func_001ACED8() * 6.0f + -9.0f;
                p->pos[0].w = func_001ACED8() * 0.15f + 0.08999999f;
                anim->frame = 0;
                anim->timer = (512 / limit) * i;
                anim++;
            }
            node->prev_count = node->count;
        }

        mat[0][1] = 0.0f;
        mat[0][2] = 0.0f;
        mat[0][3] = 0.0f;
        mat[1][0] = 0.0f;
        mat[1][2] = 0.0f;
        mat[1][3] = 0.0f;
        mat[2][0] = 0.0f;
        mat[2][1] = 0.0f;
        mat[2][3] = 0.0f;
        sprite.flags = 0x80;
        sprite.secondMatrix = dst_mat;
        sprite.matrix = dst_mat;
        sprite.color = 0x80808080;
        sprite.packedParams = 0;
        sprite.field18 = 0;
        sprite.packet = D_01B00048;

        step_flag = (D_01B00040 == 0);
        anim = node->anim;
        if (node->count < req.count) {
            limit = node->count;
        } else {
            limit = req.count;
        }

        for (i = 0; i < limit; i++) {
            ShapeAnimation *sheet = node->sheet;
            /* DEBT(ORDER): Reload the animation for each sample before testing its frame. */
            __asm__("");
            if (anim->frame < sheet->packetCount) {
                ShapeFrame *entry;
                Vec4 *sample;
                EgoLzr *p;
                float scale;
                if (i + 1 == req.count) {
                    func_002DD038(&dir, &req.samples[i] - 1, &req.samples[i]);
                } else {
                    func_002DD038(&dir, &req.samples[i], &req.samples[i] + 1);
                }
                p = (EgoLzr *)((u8 *)node + (i << 4));
                func_002DCEC8(&dir, &dir);
                func_002DD068(&dir, &dir, 4.0f);
                p->pos[0].x += dir.x;
                p->pos[0].y += dir.y;
                p->pos[0].z += dir.z;
                entry = &sheet->frames[anim->frame];
                sample = (Vec4 *)((int)(i << 4) + (int)req.samples);
                sample->w -= 0.2f;
                if (sample->w <= 0.0f) {
                    sample->w = 0.0f;
                }
                func_002DD0B0(&vec192, sample);
                scale = p->pos[0].w;
                mat[2][2] = scale;
                mat[1][1] = scale;
                mat[0][0] = scale;
                func_002DD020(&vec176, &vec192, &node->pos[i]);
                vec176.w = 1.0f;
                func_002DCE08(mat[3], D_01B00A30, &vec176);
                mat[3][2] -= 10.0f;
                func_002DCE38(dst_mat, D_01B00A70, mat);
                sprite.packet = func_002CD590((u8 *)sheet + entry->offset, &sprite);
                /* DEBT(ORDER): Keep the sheet live through submission of the transformed point. */
                __asm__("" : "+r"(sheet));
                anim->timer += step_flag << 9;
                if (anim->timer >= entry->duration) {
                    anim->timer -= entry->duration;
                    anim->frame++;
                }
            }
            anim++;
        }
        D_01B00048 = sprite.packet;
    }
}

void ovl_09431_01b200d8(Visit_09431_01b200d8 *ctx)
{
    update_particles(ctx);
}
