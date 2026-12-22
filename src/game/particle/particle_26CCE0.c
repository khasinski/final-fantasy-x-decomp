/* tu_293 0x26cce0-0x26dad8: low; unk_26CCE0 (config/tu_map.tsv) */
#include "common.h"
#include "ffx/model_draw.h"
#include "vu0.h"
#include "ffx/particle_vector.h"
#include "ffx/particle_prog_ext.h"
#include "ffx/particle_abm_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/particle_light.h"
#include "ffx/particle_tables.h"

void func_0026CCE0(void) {
}

void pppMatrixScl(ScriptWork *base, int a, T6_PrEnt *ctx)
{
    R6Vec3 *trans = SLOT_WORK(R6Vec3, base, ctx, 0);
    R6Vec3 *scale = SLOT_WORK(R6Vec3, base, ctx, 1);

    sceVu0UnitMatrix(base->m10);
    base->m10[0].x = scale->x;
    base->m10[1].y = scale->y;
    base->m10[2].z = scale->z;
    base->position.vector.x = trans->x;
    base->position.vector.y = trans->y;
    base->position.vector.z = trans->z;
}

typedef struct ParentTransformKey {
    s32 frameTime;
    u32 classIndex;
} ParentTransformKey;

void pppMatrixParentLoc(ScriptWork *base, ParentTransformKey *key) {
    Vec4 *v;
    Vec4 *m;

    if (key->classIndex != SCRIPT_CLASS_NONE) {
        v = &base->position.vector;
        m = base->user->m10;
        __asm__ volatile("lqc2     $vf27, 0(%0)\n"
                         "lqc2     $vf28, 0(%1)\n"
                         "lqc2     $vf29, 0x10(%1)\n"
                         "lqc2     $vf30, 0x20(%1)\n"
                         "lqc2     $vf31, 0x30(%1)\n"
                         "vmulax.xyzw ACC, $vf28, $vf27x\n"
                         "vmadday.xyzw ACC, $vf29, $vf27y\n"
                         "vmaddaz.xyzw ACC, $vf30, $vf27z\n"
                         "vmaddw.xyzw $vf26, $vf31, $vf0w\n"
                         "sqc2     $vf26, 0(%0)"
                         :
                         : "r"(v), "r"(m)
                         : "memory");
    }
}

void pppMatrixLoc(ScriptWork *o, PropertyEvent *unused, T6_PrEnt *ctx) {
    R6Vec3 *w = SLOT_WORK(R6Vec3, o, ctx, 0);

    sceVu0UnitMatrix(o->m10);
    o->position.vector.x = w->x;
    o->position.vector.y = w->y;
    o->position.vector.z = w->z;
}

typedef struct ParticleScaleKey {
    s32 frameTime;
    float factor, limit;
} ParticleScaleKey;

void pppChrSclXYZMatrix(ScriptWork *o, ParticleScaleKey *k)
{
    float m[4][4];

    sceVu0UnitMatrix(m);
    m[0][0] = g_pppChrScale.x + g_pppChrScale.x * k->factor;
    if (k->limit < m[0][0]) {
        m[0][0] = k->limit;
    }
    m[2][2] = m[0][0];
    m[1][1] = g_pppChrScale.y + g_pppChrScale.y * k->factor;
    if (k->limit < m[1][1]) {
        m[1][1] = k->limit;
    }
    sceVu0MulMatrix(o->m10, m, o->m10);
}

void pppChrSclXZMatrix(ScriptWork *o, ParticleScaleKey *k)
{
    float m[4][4];

    sceVu0UnitMatrix(m);
    m[0][0] = g_pppChrScale.x + g_pppChrScale.x * k->factor;
    if (k->limit < m[0][0]) {
        m[0][0] = k->limit;
    }
    m[2][2] = m[0][0];
    sceVu0MulMatrix(o->m10, m, o->m10);
}

extern float g_pppChrScaleY;

void pppChrSclYMatrix(ScriptWork *o, ParticleScaleKey *k)
{
    float m[4][4];

    sceVu0UnitMatrix(m);
    m[1][1] = g_pppChrScaleY + g_pppChrScaleY * k->factor;
    if (k->limit < m[1][1]) {
        m[1][1] = k->limit;
    }
    sceVu0MulMatrix(o->m10, m, o->m10);
}

void pppChrYSclXYZMatrix(ScriptWork *o, ParticleScaleKey *k)
{
    float m[4][4];

    sceVu0UnitMatrix(m);
    m[1][1] = g_pppChrScaleY + g_pppChrScaleY * k->factor;
    if (k->limit < m[1][1]) {
        m[1][1] = k->limit;
    }
    m[0][0] = m[1][1] = m[2][2];
    sceVu0MulMatrix(o->m10, m, o->m10);
}

void pppChrXSclXYZMatrix(ScriptWork *o, ParticleScaleKey *k)
{
    float m[4][4];

    sceVu0UnitMatrix(m);
    m[0][0] = g_pppChrScale.x + g_pppChrScale.x * k->factor;
    if (k->limit < m[0][0]) {
        m[0][0] = k->limit;
    }
    m[1][1] = m[2][2] = m[0][0];
    sceVu0MulMatrix(o->m10, m, o->m10);
}

void pppDrawMatrix(ScriptWork *p) {
    sceVu0MulMatrix(p->m50, &g_pppWorldScreenMatrix, p->m10);
}

void pppDrawMatrixFront(ScriptWork *o)
{
    T6_ColMgr *mgr = ppvMng;

    sceVu0ScaleVector(o->m50[0], &o->m10[0], mgr->pose.scale[0]);
    sceVu0ScaleVector(o->m50[1], &o->m10[1], mgr->pose.scale[1]);
    sceVu0ScaleVector(o->m50[2], &o->m10[2], mgr->pose.scale[2]);
    sceVu0ApplyMatrix(o->m50[3], g_pppWorldViewMatrix, &o->position.vector);
    sceVu0MulMatrix(o->m50, g_pppScreenMatrix, o->m50);
}

extern void sceVu0MulVector(void *dst, void *a, void *b);

void pppDrawMatrixNoRot(ScriptWork *o)
{
    T6_ColMgr *mgr = ppvMng;

    sceVu0ScaleVector(o->m50[0], &o->m10[0], mgr->pose.scale[0]);
    sceVu0ScaleVector(o->m50[1], &o->m10[1], mgr->pose.scale[1]);
    sceVu0ScaleVector(o->m50[2], &o->m10[2], mgr->pose.scale[2]);
    sceVu0MulVector(o->m50[3], &o->position.vector, mgr->pose.scale);
    o->m50[3][0] += g_pppWorldViewMatrix[3].x;
    o->m50[3][1] += g_pppWorldViewMatrix[3].y;
    o->m50[3][2] += g_pppWorldViewMatrix[3].z;
    sceVu0MulMatrix(o->m50, g_pppScreenMatrix, o->m50);
}

extern char g_pppWoodViewMatrixRow1[];
extern void sceVu0OuterProduct(void *d, void *a, void *b);

void pppDrawMatrixWoodSta(void) {
    float b[4];
    float a[4];
    float c[4];
    Vec4 *base = g_pppWorldViewMatrix;
    u_long128 *o;
    u_long128 *q;

    a[3] = 0;
    a[0] = base[1].x;
    a[1] = base[1].y;
    a[2] = base[1].z;
    sceVu0Normalize(a, a);
    o = (u_long128 *)g_pppWoodViewMatrixRow1;
    *o = *(u_long128 *)a;
    b[0] = a[1];
    b[1] = -a[0];
    b[2] = 0;
    b[3] = 0;
    sceVu0Normalize(b, b);
    q = o - 1;
    q[0] = *(u_long128 *)b;
    sceVu0OuterProduct(c, b, a);
    sceVu0Normalize(c, c);
    q[3] = *(u_long128 *)&g_pppWorldViewMatrix[3];
    q[2] = *(u_long128 *)c;
    sceVu0MulMatrix(g_pppWoodScreenMatrix, g_pppScreenMatrix, q);
}

typedef union {
    ScriptWork script;
    u_long128 rows[sizeof(ScriptWork) / sizeof(u_long128)];
} ScriptWorkRows;

void pppDrawMatrixWood(ScriptWorkRows *storage)
{
    ScriptWork *work = &storage->script;
    T6_ColMgr *manager = ppvMng;
    float (*output)[4] = work->m50;

    sceVu0ScaleVector(output, &work->m10[0], manager->pose.scale[0]);
    sceVu0ScaleVector(work->m50[1], &work->m10[1], manager->pose.scale[1]);
    sceVu0ScaleVector(work->m50[2], &work->m10[2], manager->pose.scale[2]);
    storage->rows[offsetof(ScriptWork, m50[3]) / sizeof(u_long128)] =
        storage->rows[offsetof(ScriptWork, position) / sizeof(u_long128)];
    sceVu0MulMatrix(output, g_pppWoodScreenMatrix, output);
    sceVu0ApplyMatrix(work->m50[3], g_pppWorldScreenMatrix, &work->position.vector);
}

void pppDrawMdlDraw(ScriptWork *base, ParticleModelKey *param, T6_PrEnt *ctx)
{
    OpMdDrawReq draw;
    OmdH *mdl;

    if (param->resIdx == 0xFFFF) {
        return;
    }
    MMI_MUL_COLOR(draw.color.channel, SLOT_WORK(ParticleColor16, base, ctx, 0), ppvMng->scale);
    if (draw.color.channel[3] == 0) {
        return;
    }
    mdl = DISC_PTR(OmdH, PARTICLE_RESOURCE(param->resIdx)->shape);
    if (mdl->flag & 1) {
        draw.flags = 0x80;
    } else {
        draw.flags = 0xC;
    }
    if (!(mdl->flag & 2)) {
        draw.flags |= 0x10;
    }
    draw.drawId = omdDrawId(mdl);
    draw.x0A = 0;
    draw.specular = ppvMng->specular;
    draw.geometry.tables.points = base->pts;
    draw.geometry.tables.normals = base->normals;
    draw.workBuffer = g_SgPacketPtr;
    draw.matrix = base->m50;
    draw.lightColors = g_pppLightColors.vectors;
    draw.lightPositions = g_pppLightPositions.vectors;
    draw.localMatrix = base->m10;
    draw.packet = g_pppPacketPtr;
    draw.textureOffsets.packed = 0;
    draw.uv.packed = 0;
    draw.x40 = 0;
    draw.secondMatrix = 0;
    g_pppPacketPtr = op1_md_draw(mdl, &draw);
}

void pppDrawMdlSemiDraw(ScriptWork *base, ParticleDrawIdKey *param, T6_PrEnt *ctx)
{
    OpMdDrawReq draw;
    OmdH *mdl;

    if (param->resIdx == 0xFFFF) {
        return;
    }
    MMI_MUL_COLOR(draw.color.channel, SLOT_WORK(ParticleColor16, base, ctx, 0), ppvMng->scale);
    if (draw.color.channel[3] == 0) {
        return;
    }
    mdl = DISC_PTR(OmdH, PARTICLE_RESOURCE(param->resIdx)->shape);
    draw.flags = 0x80;
    if (!(mdl->flag & 2)) {
        draw.flags |= 0x10;
    }
    draw.x0A = 0;
    draw.drawId = param->drawId;
    draw.specular = ppvMng->specular;
    draw.geometry.tables.points = base->pts;
    draw.geometry.tables.normals = base->normals;
    draw.workBuffer = g_SgPacketPtr;
    draw.textureOffsets.packed = 0;
    draw.uv.packed = 0;
    draw.x40 = 0;
    draw.secondMatrix = draw.matrix = base->m50;
    draw.lightColors = g_pppLightColors.vectors;
    draw.lightPositions = g_pppLightPositions.vectors;
    draw.localMatrix = base->m10;
    draw.packet = g_pppPacketPtr;
    g_pppPacketPtr = op1_md_draw(mdl, &draw);
}

void pppDrawMdlTsCon(ScriptWork *base, T6_PrEnt *ctx)
{
    ParticleUvMotion *w = SLOT_WORK(ParticleUvMotion, base, ctx, 2);

    PARTICLE_RESET_UV(w);
}

void pppDrawMdlTsDraw(ScriptWork *base, const ParticleModelUv *param, T6_PrEnt *ctx)
{
    OpMdDrawReq draw;
    ParticleUvMotion *w = SLOT_WORK(ParticleUvMotion, base, ctx, 2);
    OmdH *mdl;

    if (g_pppUpdatePaused == 0) {
        PARTICLE_STEP_MODEL_UV(w, param, base);
    }
    if (param->resIdx == 0xFFFF) {
        return;
    }
    MMI_MUL_COLOR(draw.color.channel, SLOT_WORK(ParticleColor16, base, ctx, 0), ppvMng->scale);
    if (draw.color.channel[3] == 0) {
        return;
    }
    mdl = DISC_PTR(OmdH, PARTICLE_RESOURCE(param->resIdx)->shape);
    if (mdl->flag & 1) {
        draw.flags = 0x80;
    } else {
        draw.flags = 0xC;
    }
    if (!(mdl->flag & 2)) {
        draw.flags |= 0x10;
    }
    draw.drawId = omdDrawId(mdl);
    draw.x0A = 0;
    draw.specular = ppvMng->specular;
    draw.geometry.tables.points = base->pts;
    draw.geometry.tables.normals = base->normals;
    draw.workBuffer = g_SgPacketPtr;
    draw.matrix = base->m50;
    draw.lightColors = g_pppLightColors.vectors;
    draw.lightPositions = g_pppLightPositions.vectors;
    draw.localMatrix = base->m10;
    draw.packet = g_pppPacketPtr;
    draw.textureOffsets.packed = 0;
    draw.uv.offset.u = (s32)(w->u * 65536.0f);
    draw.uv.offset.v = (s32)(w->v * 65536.0f);
    draw.x40 = 0;
    draw.secondMatrix = 0;
    g_pppPacketPtr = op1_md_draw(mdl, &draw);
}

void pppDrawShapeCon(ScriptWork *base, T6_PrEnt *ctx) {
    Wkh0h2 *w = SLOT_WORK(Wkh0h2, base, ctx, 0);

    w->h0 = w->h2 = 0;
}

typedef struct {
    /* 0x00 */ u16 h0;
    /* 0x02 */ u16 h2;
} Work26D8B0;

void pppDrawShape0(u8 *base, u8 *k, T6_PrEnt *ctx)
{
    ShapeDrawWork shapeWork;
    u8 *col_src;
    Work26D8B0 *w;
    DISC_WORD(ShapeAnimation) *entry;
    ShapeAnimation *data;
    ShapeFrame *frame;
    s32 ofs;

    w = SLOT_WORK(Work26D8B0, base, ctx, 0);
    col_src = SLOT_WORK(u8, base, ctx, 1);
    if (*(u32 *)(k + 4) == 0xFFFF) {
        return;
    }
    entry = g_PppCurrentHeapMgr->tbl + *(u32 *)(k + 4);
    shapeWork.draw.secondMatrix = base + 0x50;
    shapeWork.draw.matrix = base + 0x50;
    shapeWork.draw.flags = 0x80;
    __builtin_memset(&shapeWork.draw.params, 0, sizeof(ShapeParams));
    shapeWork.draw.field18 = 0;
    MMI_MUL_COLOR(shapeWork.draw.color.channel, col_src, (u8 *)ppvMng + 0x70);
    data = DISC_PTR(ShapeAnimation, *entry);
    frame = &data->frames[w->h2];
    ofs = frame->offset;
    shapeWork.draw.packet = g_pppPacketPtr;
    g_pppPacketPtr = op_shape_draw(shapePacketAt(data, ofs), &shapeWork.draw);
    if (g_pppUpdatePaused == 0) {
        w->h0 += *(u16 *)(k + 8);
        if (w->h0 >= frame->duration) {
            u16 old = w->h2;
            w->h0 -= (u16)frame->duration;
            w->h2 = old + 1;
            if (w->h2 >= data->packetCount) {
                if (frame->flags & 0x80) {
                    w->h2 = 0;
                    w->h0 = 0;
                } else {
                    w->h2 = old;
                    w->h0 = 0;
                }
            }
        }
    }
}


typedef struct P26Node {
    struct P26Node *next;
    u8 pad4[8];
    int wC;
} P26Node;

typedef struct P26List {
    u8 pad0[4];
    P26Node *head;
    u8 pad8[4];
    u16 count;
} P26List;

typedef struct P26Arg1 {
    u8 pad0[0xC];
    int b0 : 1;
    u8 pad10[0x10];
    int ofs20;
} P26Arg1;

typedef struct P26Arg2 {
    u8 pad0[4];
    u16 step4;
} P26Arg2;


void pppDrawShape(P26List *a0, P26Arg1 *a1, P26Arg2 *a2, int a3)
{
    P26Node *s0;
    int s1;
    int **slot;
    int *p;
    int *next;

    s0 = a0->head;
    switch (a1->b0) {
    case 0:
        s1 = a0->count;
        do {
            slot = (int **)((char *)s0 + a1->ofs20 + a3 * 4);
            p = *slot;
            next = (int *)((char *)p + a2->step4);
            if (*next == s0->wC) {
                p = next;
                *slot = p;
            }
            pppDrawShape0((u8 *)s0, (u8 *)p, (T6_PrEnt *)a2);
            s1--;
            s0 = s0->next;
        } while (s1 != 0);
        break;
    }
}
