#include "model_node.h"
#include "ovl_resident.h"
#include "externs.h"


extern void func_01B0B790(void *);

static inline void call_FBF0(void *a, void (*b)(CharacterTask *), CharacterEffect *c)
{
    struct { void *a; void (*b)(CharacterTask *); CharacterEffect *c; } arg;
    arg.a = a; arg.b = b; arg.c = c;
    EgoTask_init(&arg);
}

static inline void call_FFF8(void *a, void *b)
{
    struct { void *a, *b; } arg;
    arg.a = a; arg.b = b;
    EgoTaskTag_push_back(&arg);
}

static inline void call_B790(void *a, void *b, void *c)
{
    struct { void *a, *b, *c; } arg;
    arg.a = a; arg.b = b; arg.c = c;
    func_01B0B790(&arg);
}

static inline void initDraw(CharacterDraw *draw, EgoNode *parent, CharacterNode *source,
                            EgoStdMat *transform, EgoVec *light, void *resource)
{
    CharacterInit arg;
    arg.transform = transform;
    arg.parent = parent;
    arg.light = light;
    arg.draw = draw;
    arg.source = source;
    arg.resource = resource;
    EgoChrOvr_init(&arg);
}

static inline void buildModel(CharacterDraw *draw, MdcHdr *buffer, s32 size)
{
    ModelBuild arg;
    arg.draw = draw;
    arg.buffer = buffer;
    arg.size = size;
    arg.w0C = 0xF0000;
    arg.w10 = 0xBB800;
    arg.mode = 2;
    arg.work = g_SgPacketPtr;
    arg.flags = 1;
    EgoChrOvr_build_mdc(&arg);
}

void passado_chr_glow_start(CharacterEffect *s, CharacterNode *source, EgoStdMat *transform, MdcHdr *buffer, s32 size)
{
    EgoVec *light = &s->light;
    CharacterDraw *draw = &s->draw;
    void *res;

    call_FBF0(s, passado_chr_glow_task, s);
    call_FFF8(D_01B00B80, s);
    call_B790(light, D_01B00B98, transform);
    {
        EgoVec *scale = transform->n2;
        s->f110 = (1.0f / scale->v.w) * 0.0f;
        s->f114 = (1.0f / scale->v.w) * -4.5f;
        s->f118 = (1.0f / scale->v.w) * -3.2f;
    }
    res = op_oef2_a_get(D_01B007A8, 2, 0xD);
    initDraw(draw, (EgoNode *)D_01B00B98, source, transform, light, res);
    buildModel(draw, buffer, size);
    s->source = source;
    s->state = 0;
}
