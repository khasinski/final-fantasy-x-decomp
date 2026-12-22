/* tu_305 0x27f2e8-0x2803c0: low; ~KeLnsLp (config/tu_map.tsv) */
/* Particle shape animation and lens flare rendering. */
#include "common.h"
#include "vu0.h"
#include "ffx/particle_vector.h"
#include "ffx/particle_prog_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/particle_tables.h"
#include "ffx/particle_work_ext.h"
#include "ffx/op_sif_ext.h"

void KeLnsShpPlay_Reset(ParticleFrameCursor *dst, DISC_WORD(ShapeAnimation) *p) {
    dst->elapsed = DISC_PTR(ShapeAnimation, *p)->frames[0].duration;
    dst->frame.index = 0;
}

void KeLnsShpPlay_Step(ParticleShapePlayer *p)
{
    ParticleFrameCursor *pos = p->pos;
    ShapeFrame *key;
    union { u8 b; } prev; /* DEBT(TYPE): preserve the previous byte without an extra zero extension. */

    pos->elapsed += 0x200;
    key = &DISC_PTR(ShapeAnimation, *p->anim)->frames[pos->frame.index];
    if ((s16)pos->elapsed >= key->duration) {
        pos->elapsed -= key->duration;
        prev.b = pos->frame.index++;
        if (pos->frame.index >= DISC_PTR(ShapeAnimation, *p->anim)->packetCount) {
            if (key->flags & 0x80) {
                pos->frame.index = 0;
                pos->elapsed = 0;
            } else {
                pos->frame.index = prev.b;
                pos->elapsed = 0;
            }
        }
    }
}

void KeLnsShpPlay_Draw(ParticleShapePlayer *p)
{
    DISC_WORD(ShapeAnimation) *anim = p->anim;
    ParticleFrameCursor *pos = p->pos;
    ShapeFrame *key = &DISC_PTR(ShapeAnimation, *anim)->frames[pos->frame.index];

    p->draw.field18 = 0;
    *(u32 *)&p->draw.params = 0; /* DEBT(CAST): clear the first two parameters with one word store. */
    p->draw.params.otIndex = 0x11;
    p->draw.packet = g_pppPacketPtr;
    p->draw.flags |= 0xB0;
    g_pppPacketPtr = op_shape_draw(shapePacketAt(DISC_PTR(ShapeAnimation, *anim), key->offset), &p->draw);
}

/* Direct symbol for the view translation Z at g_pppWorldViewMatrix + 0x38. */
extern float g_pppWorldViewTranslationZ;
extern void sceVu0ScaleVector(void *, void *, float);
extern float sceVu0InnerProduct(void *, void *);
extern void sceVu0ApplyMatrix(void *, void *, void *);

void KeLnsLp_Update(ParticleLensUpdate *arg)
{
    Vec4 mat0[4] __attribute__((aligned(16)));
    Vec4 mat1[4] __attribute__((aligned(16)));
    V2Vec4 v0;
    V2Vec4 v1;
    Vec4 delta __attribute__((aligned(16)));
    ParticleLensWork *w;
    float len;

    w = arg->work;
    sceVu0CopyMatrix(mat1, arg->view);
    if (w->directional != 0) {
        sceVu0CopyMatrix(mat0, mat1);
        mat0[3].x = 0.0f;
        mat0[3].y = 0.0f;
        mat0[3].z = 0.0f;
        sceVu0ApplyMatrix(&v0.vec, mat0, arg->position);
        sceVu0ScaleVector(&v1.vec, &mat1[3], -1.0f);
        sceVu0SubVector(&delta, &v1.vec, &v0.vec);
    } else {
        v0.q = 0;
        v1.q = 0;
        v0.vec.w = 1.0f;
        v1.vec.w = 1.0f;
        sceVu0UnitMatrix(mat0);
        mat0[3].x = g_pppWorldViewMatrix[3].x + w->position[0];
        mat0[3].y = g_pppWorldViewMatrix[3].y + w->position[1];
        mat0[3].z = g_pppWorldViewMatrix[3].z + w->position[2];
        sceVu0MulMatrix(mat0, g_pppScreenMatrix, mat0);
        sceVu0ApplyMatrix(&v0.vec, mat0, &v0.vec);
        sceVu0ScaleVector(&v0.vec, &v0.vec, 1.0f / v0.vec.w);
        sceVu0UnitMatrix(mat0);
        sceVu0CopyVector(&mat0[3], &g_pppWorldViewMatrix[3]);
        sceVu0MulMatrix(mat0, g_pppScreenMatrix, mat0);
        sceVu0ApplyMatrix(&v1.vec, mat0, &v1.vec);
        sceVu0ScaleVector(&v1.vec, &v1.vec, 1.0f / v1.vec.w);
        sceVu0SubVector(&delta, &v1.vec, &v0.vec);
        delta.y *= 0.9230768680572509765625f;
        delta.z = 512.0f;
    }

    sceVu0UnitMatrix(w->transform);
    sceVu0ApplyMatrix(&w->transform[3], mat1, arg->position);
    if (delta.x == 0.0f && delta.y == 0.0f) {
        sceVu0CopyVector(&w->basis.rows[3], &w->transform[3]);
    } else {
        Vec4 *basis = w->basis.rows;
        __asm__ volatile("lqc2     $vf18, 0(%0)\n"
                         "vmul.xy  $vf26, $vf18, $vf18\n"
                         "vaddy.x  $vf26, $vf26, $vf26y\n"
                         "vsqrt    Q, $vf26x\n"
                         "vsub.zw  $vf22, $vf0, $vf0\n"
                         "vsub.w   $vf21, $vf0, $vf0\n"
                         "vsub.xyw $vf20, $vf0, $vf0\n"
                         "vaddw.z  $vf20, $vf0, $vf0w\n"
                         "sqc2     $vf20, 0x20(%1)\n"
                         "vwaitq\n"
                         "vaddq.x  $vf26, $vf0, Q\n"
                         "vdiv     Q, $vf0w, $vf26x\n"
                         "lqc2     $vf17, 0(%2)\n"
                         "sqc2     $vf17, 0x30(%1)\n"
                         "vwaitq\n"
                         "vmulq.xy $vf22, $vf18, Q\n"
                         "sqc2     $vf22, 0(%1)\n"
                         "vopmula.xyz ACC, $vf22, $vf20\n"
                         "vopmsub.xyz $vf21, $vf20, $vf22\n"
                         "sqc2     $vf21, 0x10(%1)"
                         :
                         : "r"(&delta), "r"(basis), "r"(&w->transform[3])
                         : "memory");
    }

    if (w->directional != 0) {
        w->basis.offset.z = w->transform[3].z * 0.001953125f;
    } else {
        w->basis.offset.z = (g_pppWorldViewTranslationZ + w->position[2]) * 0.001953125f;
    }
    sceVu0Normalize(&delta, &delta);
    w->basis.offset.x = delta.x * w->basis.offset.z;
    w->basis.offset.y = delta.y * w->basis.offset.z;
    sceVu0SubVector(&v1.vec, &v1.vec, &v0.vec);
    len = KeVu0VecLen(&v1.vec);
    w->distanceXY = KeVu0VecLenXY(&v1.vec);
    sceVu0Normalize(&v0.vec, &v1.vec);

    if (w->directional != 0) {
        float val;
        v1.vec.x = 0.0f;
        v1.vec.y = 0.0f;
        v1.vec.z = 1.0f;
        v1.vec.x = (1.0f - (1.0f - sceVu0InnerProduct(&v1.vec, &v0.vec)) * 0.5f) / 0.3f;
        if (v1.vec.x > 1.0f) {
            val = 0.0f;
        } else {
            val = 1.0f - v1.vec.x;
        }
        w->basis.offset.intensity = val;
        if (w->direction.angularLimit >= 0.0f) {
            sceVu0CopyMatrix(mat0, mat1);
            mat0[3].x = 0.0f;
            mat0[3].y = 0.0f;
            mat0[3].z = 0.0f;
            sceVu0ApplyMatrix(&v1.vec, mat0, &v1.vec);
            v1.vec.x = (1.0f - sceVu0InnerProduct(&w->direction, &v0.vec)) * 0.5f;
            v1.vec.x /= w->direction.angularLimit;
            if (v1.vec.x > 1.0f) {
                val = 0.0f;
            } else {
                val = 1.0f - v1.vec.x;
            }
            v1.vec.x = val;
            w->basis.offset.intensity *= val;
        }
        v0.vec.x = w->range - (float)w->rangeBias;
        if (v0.vec.x > 0.0f) {
            v0.vec.x = len / v0.vec.x;
            if (v0.vec.x >= 1.0f) {
                len = 0.0f;
            } else {
                len = 1.0f - v0.vec.x;
            }
            w->basis.offset.intensity *= len;
        } else {
            w->basis.offset.intensity = 0.0f;
        }
    } else {
        if (w->range > 0.0f) {
            float r = w->distanceXY / w->range;
            float val;
            w->basis.offset.intensity = r;
            if (r > 1.0f) {
                val = 0.0f;
            } else {
                val = 1.0f - r;
            }
            w->basis.offset.intensity = val;
        } else {
            w->basis.offset.intensity = 0.0f;
        }
    }
}

void KeLnsLens_InitBasis(ParticleLensWork *w)
{
    sceVu0UnitMatrix(w->basis.rows);
    w->attenuation = 1.0f;
}


void KeLnsLine_Draw(ParticleLineDraw *arg, int flags)
{
    float m0[4][4];
    float m1[4][4];
    ParticleShapePlayer pl;
    u8 pad[0x10];
    KeLnsSlot *s = arg->slot;
    ParticleLensWork *lens = s->lens;
    float py;
    float px;
    float sx;
    float sy;
    float t;
    s32 cnt;
    KeLnsItem *it;

    if (lens == (void *)&g_KeLensDummy) {
        return;
    }
    if (s->anim == 0) {
        return;
    }
    if (lens->basis.offset.intensity == 0.0f) {
        return;
    }
    if (lens->directional != 0) {
        sceVu0CopyMatrix(m0, lens->transform);
    } else {
        sceVu0UnitMatrix(m0);
        m0[3][2] = g_pppWorldViewTranslationZ + lens->position[2];
    }
    {
        DISC_WORD(ShapeAnimation) *anim = s->anim;
        __asm__("" : "+r"(anim)); /* DEBT(ORDER): Form matrix address before saving animation pointer. */
        pl.anim = anim;
    }
    pl.draw.color.word = arg->color.word;
    pl.draw.flags = flags;
    pl.draw.matrix = m1;
    pl.draw.secondMatrix = 0;
    __builtin_memset(&pl.draw.params, 0, sizeof(u32));
    pl.draw.params.otIndex = 0;
    pl.draw.params.depthBias = 0;
    if (lens->directional != 0) {
        py = 0.0f;
        px = 0.0f;
    } else {
        Vec4 *b = g_pppWorldViewMatrix;
        px = b[3].x;
        py = b[3].y;
    }
    {
        float start = (float)s->start;
        float spacing = (float)s->spacing;

        t = lens->basis.offset.x;
        px += t * start;
        sx = t * spacing;
        t = lens->basis.offset.y;
        py += t * start;
        sy = t * spacing;
    }
    t = lens->distanceXY;
    t -= (float)lens->rangeBias;
    if (t <= 0.0f) {
        t = 0.0f;
    } else {
        t = t / (arg->length * lens->basis.offset.z);
        if (t > 1.0f) {
            t = 1.0f;
        }
    }
    if (s->invertAlpha != 0) {
        t = 1.0f - t;
    }
    t = t * ((float)pl.draw.color.channel[3] * lens->basis.offset.intensity);
    it = s->items;
    cnt = s->count;
    while (cnt > 0) {
        float f = it->fraction;

        pl.pos = &it->cursor;
        KeLnsShpPlay_Step(&pl);
        cnt--;
        it++;
        px += sx * f;
        py += sy * f;
        m0[3][0] = px;
        m0[3][1] = py;
        pl.draw.color.channel[3] = (u8)(u32)((double)t * ((double)f * 0.75 + 0.25));
        f *= arg->scale;
        m0[0][0] = lens->transform[0].x * f * arg->axisScale[0];
        m0[1][1] = lens->transform[1].y * f * arg->axisScale[1];
        sceVu0MulMatrix(m1, arg->matrix, m0);
        KeLnsShpPlay_Draw(&pl);
    }
}

void KeLnsLine_SetShp(KeLnsSlot *s, DISC_WORD(ShapeAnimation) *anim, int seed)
{
    int i;

    s->anim = anim;
    for (i = 0; i < s->count; i++) {
        KeLnsShpPlay_Reset(&s->items[i].cursor, anim);
    }
    if ((s->flags & 1) == 0) {
        int r = seed;
        for (i = 0; i < s->count; i++) {
            r = (r * 0x80D + 7) & 0xFFFF;
            s->items[i].fraction = (float)r / 65535.0f;
        }
        s->flags |= 1;
    }
}

void KeLnsLine_Init(KeLnsSlot *o) {
    o->anim = 0;
    o->flags = 0;
    o->lens = (void *)&g_KeLensDummy;
}





void KeLnsAttach_Draw(ParticleAttachDraw *arg, int flags)
{
    float m[4][4];
    ParticleShapePlayer pl;
    u8 pad[0x10];
    AttachWork *w = arg->work;
    ParticleLensWork *lens = w->lens;
    float s;

    if (lens != (void *)&g_KeLensDummy && w->anim != 0 && lens->basis.offset.intensity != 0.0f) {
        if (lens->directional != 0) {
            sceVu0CopyMatrix(m, lens->transform);
        } else {
            sceVu0UnitMatrix(m);
            m[3][0] = g_pppWorldViewMatrix[3].x + lens->position[0];
            m[3][1] = g_pppWorldViewMatrix[3].y + lens->position[1];
            m[3][2] = g_pppWorldViewMatrix[3].z + lens->position[2];
        }
        s = arg->scale;
        m[0][0] *= s;
        m[1][1] *= s;
        sceVu0ScaleVector(m[0], m[0], arg->axisScale[0]);
        sceVu0ScaleVector(m[1], m[1], arg->axisScale[1]);
        sceVu0ScaleVector(m[2], m[2], arg->axisScale[2]);
        sceVu0MulMatrix(m, arg->matrix, m);
        {
            u32 col = arg->color.word;
            ParticleFrameCursor *pos = &w->cursor;
            float alpha = lens->basis.offset.intensity;
            __asm__(""); /* DEBT(ORDER): Keep lens work live through the intensity load. */
            pl.draw.color.word = col;
            pl.pos = pos;
            pl.draw.color.channel[3] = (u8)((float)pl.draw.color.channel[3] * alpha);
        }
        pl.anim = w->anim;
        KeLnsShpPlay_Step(&pl);
        pl.draw.flags = flags;
        pl.draw.matrix = m;
        pl.draw.secondMatrix = 0;
        __builtin_memset(&pl.draw.params, 0, sizeof(u32));
        __builtin_memset((u8 *)&pl.draw.params + offsetof(ShapeParams, otIndex), 0, sizeof(u32));
        KeLnsShpPlay_Draw(&pl);
    }
}

void KeLnsAttach_Init(AttachWork *o) {
    o->anim = 0;
    o->lens = (void *)&g_KeLensDummy;
}

void KeLnsStretch_Draw(ParticleTimedDraw *arg, int flags)
{
    float m[4][4];
    ParticleShapePlayer pl;
    u8 pad[0x10];
    AttachWork *w = arg->work;
    ParticleLensWork *lens = w->lens;
    float s;
    float a;

    if (lens == (void *)&g_KeLensDummy) {
        return;
    }
    if (w->anim == 0) {
        return;
    }
    if (lens->basis.offset.intensity == 0.0f) {
        return;
    }
    sceVu0CopyVector(m[0], &lens->basis.rows[0]);
    sceVu0CopyVector(m[1], &lens->basis.rows[1]);
    sceVu0CopyVector(m[2], &lens->basis.rows[2]);
    sceVu0CopyVector(m[3], &lens->transform[3]);
    s = (arg->scale * lens->distanceXY) / (float)arg->duration;
    sceVu0ScaleVector(m[0], m[0], -s);
    sceVu0ScaleVector(m[1], m[1], s);
    if (lens->directional == 0) {
        m[3][0] = g_pppWorldViewMatrix[3].x + lens->position[0];
        m[3][1] = g_pppWorldViewMatrix[3].y + lens->position[1];
        m[3][2] = g_pppWorldViewMatrix[3].z + lens->position[2];
    }
    sceVu0ScaleVector(m[0], m[0], arg->axisScale[0]);
    sceVu0ScaleVector(m[1], m[1], arg->axisScale[1]);
    sceVu0ScaleVector(m[2], m[2], arg->axisScale[2]);
    sceVu0MulMatrix(m, arg->matrix, m);
    s = lens->distanceXY / (float)arg->mode;
    pl.draw.color.word = arg->color.word;
    a = (s > 1.0f) ? 1.0f : s;
    {
        u8 b = pl.draw.color.channel[3];
        ParticleFrameCursor *pos = &w->cursor;
        float alpha = lens->basis.offset.intensity;
        __asm__("" : : "r"(lens)); /* DEBT(ORDER): Keep lens work live through the intensity load. */
        pl.pos = pos;
        pl.draw.color.channel[3] = (u8)((float)b * alpha * a);
    }
    pl.anim = w->anim;
    KeLnsShpPlay_Step(&pl);
    pl.draw.flags = flags;
    pl.draw.matrix = m;
    pl.draw.secondMatrix = 0;
    __builtin_memset(&pl.draw.params, 0, sizeof(u32));
    pl.draw.params.otIndex = 0;
    pl.draw.params.depthBias = 0;
    KeLnsShpPlay_Draw(&pl);
}

void KeLnsAttach_SetShp(AttachWork *w, DISC_WORD(ShapeAnimation) *p) {
    w->anim = p;
    KeLnsShpPlay_Reset(&w->cursor, p);
}

void KeLnsStretch_Init(AttachWork *o) {
    o->anim = 0;
    o->lens = (void *)&g_KeLensDummy;
}

void KeLnsScale_Draw(ParticleTimedDraw *arg, int flags)
{
    float m[4][4];
    ParticleShapePlayer pl;
    u8 pad[0x10];
    AttachWork *w = arg->work;
    ParticleLensWork *lens = w->lens;
    float r;
    float inv;
    float s;

    if (lens == (void *)&g_KeLensDummy) {
        return;
    }
    if (w->anim == 0) {
        return;
    }
    if (lens->basis.offset.intensity == 0.0f) {
        return;
    }
    inv = 0.0f;
    r = lens->distanceXY / (float)arg->duration;
    if (r > 1.0f) {
    } else {
        inv = 1.0f - r;
    }
    if (lens->directional != 0) {
        sceVu0CopyMatrix(m, lens->transform);
    } else {
        sceVu0UnitMatrix(m);
        m[3][0] = g_pppWorldViewMatrix[3].x + lens->position[0];
        m[3][1] = g_pppWorldViewMatrix[3].y + lens->position[1];
        m[3][2] = g_pppWorldViewMatrix[3].z + lens->position[2];
    }
    m[0][0] = arg->scale;
    switch (((u8 *)&arg->mode)[0]) {
    case 1:
        m[0][0] = arg->scale * inv;
        break;
    case 2:
        m[0][0] = r * arg->scale + arg->scale;
        break;
    }
    m[1][1] = arg->scale;
    switch (((u8 *)&arg->mode)[1]) {
    case 1:
        m[1][1] = arg->scale * inv;
        break;
    case 2:
        m[1][1] = r * arg->scale + arg->scale;
        break;
    }
    sceVu0ScaleVector(m[0], m[0], arg->axisScale[0]);
    sceVu0ScaleVector(m[1], m[1], arg->axisScale[1]);
    sceVu0MulMatrix(m, arg->matrix, m);
    {
        u32 col = arg->color.word;
        ParticleFrameCursor *pos = &w->cursor;
        float alpha = lens->basis.offset.intensity;
        __asm__(""); /* DEBT(ORDER): Keep lens work live through the intensity load. */
        pl.draw.color.word = col;
        pl.pos = pos;
        pl.draw.color.channel[3] = (u8)((float)pl.draw.color.channel[3] * alpha * inv);
    }
    pl.anim = w->anim;
    KeLnsShpPlay_Step(&pl);
    pl.draw.flags = flags;
    pl.draw.matrix = m;
    pl.draw.secondMatrix = 0;
    __builtin_memset(&pl.draw.params, 0, sizeof(u32));
    pl.draw.params.otIndex = 0;
    pl.draw.params.depthBias = 0;
    KeLnsShpPlay_Draw(&pl);
}

void KeLnsScale_Init(AttachWork *o) {
    o->anim = 0;
    o->lens = (void *)&g_KeLensDummy;
}
