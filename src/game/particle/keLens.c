/* tu_305 0x27f2e8-0x2803c0: low; ~KeLnsLp (config/tu_map.tsv) */
/* Lens flare drawing for the particle programs in ppp_28B480.c. The update finds the light source, the axis of the
 * flare and its brightness, which falls with distance and, for a directional light, with the angle. Four kinds of
 * parts use that result: a row of shapes along the axis, one shape at the light, one turned along the axis that grows
 * with the distance, and one that fades with the distance while its width and height can shrink or grow. */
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
    u8 prev;

    pos->elapsed += 0x200;
    key = &DISC_PTR(ShapeAnimation, *p->anim)->frames[pos->frame.word & 0xFF];
    if ((s16)pos->elapsed >= key->duration) {
        pos->elapsed -= key->duration;
        prev = pos->frame.index;
        pos->frame.index = prev + 1;
        if (pos->frame.index >= DISC_PTR(ShapeAnimation, *p->anim)->packetCount) {
            if (key->flags & 0x80) {
                pos->frame.index = 0;
                pos->elapsed = 0;
            } else {
                pos->frame.index = prev;
                pos->elapsed = 0;
            }
        }
    }
}

void KeLnsShpPlay_Draw(ParticleShapePlayer *p)
{
    ShapeFrame *key = &DISC_PTR(ShapeAnimation, *p->anim)->frames[p->pos->frame.index];

    p->shape.draw.field18 = 0;
    *(u32 *)&p->shape.draw.params = 0; /* DEBT(CAST): clear the first two parameters with one word store. */
    p->shape.draw.packet = g_pppPacketPtr;
    p->shape.draw.params.otIndex = 17;
    p->shape.draw.flags |= 0xB0;
    g_pppPacketPtr = op_shape_draw(shapePacketAt(DISC_PTR(ShapeAnimation, *p->anim), key->offset), &p->shape.draw);
}

/* Direct symbol for the view translation Z at g_pppWorldViewMatrix + 0x38. */
extern float g_pppWorldViewTranslationZ;
extern void sceVu0ScaleVector(void *, void *, float);
extern float sceVu0InnerProduct(void *, void *);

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
        sceVu0CopyVector(&w->x, &w->transform[3]);
    } else {
        vu0_ribbon_basis(&delta, w->axes, &w->transform[3]);
    }

    if (w->directional != 0) {
        w->z = w->transform[3].z * 0.001953125f;
    } else {
        w->z = (g_pppWorldViewTranslationZ + w->position[2]) * 0.001953125f;
    }
    sceVu0Normalize(&delta, &delta);
    w->x = delta.x * w->z;
    w->y = delta.y * w->z;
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
        w->intensity = val;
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
            w->intensity *= val;
        }
        v0.vec.x = w->range - (float)w->rangeBias;
        if (v0.vec.x > 0.0f) {
            v0.vec.x = len / v0.vec.x;
            if (v0.vec.x >= 1.0f) {
                len = 0.0f;
            } else {
                len = 1.0f - v0.vec.x;
            }
            w->intensity *= len;
        } else {
            w->intensity = 0.0f;
        }
    } else {
        if (w->range > 0.0f) {
            float r = w->distanceXY / w->range;
            float val;
            w->intensity = r;
            if (r > 1.0f) {
                val = 0.0f;
            } else {
                val = 1.0f - r;
            }
            w->intensity = val;
        } else {
            w->intensity = 0.0f;
        }
    }
}

void KeLnsLens_InitBasis(ParticleLensWork *w)
{
    sceVu0UnitMatrix(w->axes);
    w->attenuation = 1.0f;
}


void KeLnsLine_Draw(ParticleLineDraw *arg, int flags)
{
    Vec4 m[4];
    Vec4 screen[4];
    ParticleShapePlayer pl;
    KeLnsSlot *w = arg->slot;
    ParticleLensWork *lens = w->lens;
    float x, y, dx, dy, t;
    KeLnsItem *item;
    int i;

    if (lens == (void *)&g_KeLensDummy || w->anim == 0) {
        return;
    }
    if (lens->intensity == 0.0f) {
        return;
    }
    if (lens->directional != 0) {
        sceVu0CopyMatrix(m, lens->transform);
    } else {
        sceVu0UnitMatrix(m);
        m[3].z = g_pppWorldViewTranslationZ + lens->position[2];
    }
    pl.shape.draw.color = arg->color.word;
    pl.anim = w->anim;
    pl.shape.draw.flags = flags;
    pl.shape.draw.matrix = screen;
    pl.shape.draw.secondMatrix = 0;
    *(u32 *)&pl.shape.draw.params = 0; /* DEBT(CAST): clear p0 and p1 with one word store, as in KeLnsShpPlay_Draw (p0 = p1 = 0: 2 off). */
    pl.shape.draw.params.otIndex = 0;
    pl.shape.draw.params.depthBias = 0;
    if (lens->directional != 0) {
        x = y = 0.0f;
    } else {
        x = g_pppWorldViewMatrix[3].x;
        y = g_pppWorldViewMatrix[3].y;
    }
    t = lens->x;
    x += t * w->start;
    dx = t * w->spacing;
    t = lens->y;
    y += t * w->start;
    dy = t * w->spacing;
    t = lens->distanceXY;
    t -= lens->rangeBias;
    if (t <= 0.0f) {
        t = 0.0f;
    } else {
        t /= arg->length * lens->z;
        if (t > 1.0f) {
            t = 1.0f;
        }
    }
    if (w->invertAlpha != 0) {
        t = 1.0f - t;
    }
    t *= SHAPE_RGBA(pl.shape.draw)[3] * lens->intensity;
    item = w->items;
    for (i = w->count; i > 0; i--) {
        float f = item->fraction;

        pl.pos = &item->cursor;
        KeLnsShpPlay_Step(&pl);
        x += dx * f;
        y += dy * f;
        m[3].x = x;
        m[3].y = y;
        SHAPE_RGBA(pl.shape.draw)[3] = t * (f * 0.75 + 0.25);
        f *= arg->scale;
        m[0].x = lens->transform[0].x * f * arg->axisScale[0];
        m[1].y = lens->transform[1].y * f * arg->axisScale[1];
        sceVu0MulMatrix(screen, arg->matrix, m);
        KeLnsShpPlay_Draw(&pl);
        item++;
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
    Vec4 m[4];
    ParticleShapePlayer pl;
    AttachWork *w = arg->work;
    ParticleLensWork *lens = w->lens;

    if (lens == (void *)&g_KeLensDummy || w->anim == 0) {
        return;
    }
    if (lens->intensity == 0.0f) {
        return;
    }
    if (lens->directional != 0) {
        sceVu0CopyMatrix(m, lens->transform);
    } else {
        sceVu0UnitMatrix(m);
        m[3].x = g_pppWorldViewMatrix[3].x + lens->position[0];
        m[3].y = g_pppWorldViewMatrix[3].y + lens->position[1];
        m[3].z = g_pppWorldViewMatrix[3].z + lens->position[2];
    }
    m[0].x *= arg->scale;
    m[1].y *= arg->scale;
    sceVu0ScaleVector(&m[0], &m[0], arg->axisScale[0]);
    sceVu0ScaleVector(&m[1], &m[1], arg->axisScale[1]);
    sceVu0ScaleVector(&m[2], &m[2], arg->axisScale[2]);
    sceVu0MulMatrix(m, arg->matrix, m);
    pl.shape.draw.color = arg->color.word;
    SHAPE_RGBA(pl.shape.draw)[3] = SHAPE_RGBA(pl.shape.draw)[3] * lens->intensity;
    pl.anim = w->anim;
    pl.pos = &w->cursor;
    KeLnsShpPlay_Step(&pl);
    pl.shape.draw.flags = flags;
    pl.shape.draw.matrix = m;
    pl.shape.draw.secondMatrix = 0;
    __builtin_memset(&pl.shape.draw.params, 0, sizeof(u32));
    __builtin_memset(&pl.shape.draw.params.otIndex, 0, sizeof(u32));
    KeLnsShpPlay_Draw(&pl);
}

void KeLnsAttach_Init(AttachWork *o) {
    o->anim = 0;
    o->lens = (void *)&g_KeLensDummy;
}

void KeLnsStretch_Draw(ParticleTimedDraw *arg, int flags)
{
    Vec4 m[4];
    ParticleShapePlayer pl;
    AttachWork *w = arg->work;
    ParticleLensWork *lens = w->lens;
    float t;
    float fade;

    if (lens == (void *)&g_KeLensDummy || w->anim == 0) {
        return;
    }
    if (lens->intensity == 0.0f) {
        return;
    }
    sceVu0CopyVector(&m[0], &lens->axes[0]);
    sceVu0CopyVector(&m[1], &lens->axes[1]);
    sceVu0CopyVector(&m[2], &lens->axes[2]);
    sceVu0CopyVector(&m[3], &lens->transform[3]);
    t = arg->scale * lens->distanceXY / (float)arg->duration;
    sceVu0ScaleVector(&m[0], &m[0], -t);
    sceVu0ScaleVector(&m[1], &m[1], t);
    if (lens->directional == 0) {
        m[3].x = g_pppWorldViewMatrix[3].x + lens->position[0];
        m[3].y = g_pppWorldViewMatrix[3].y + lens->position[1];
        m[3].z = g_pppWorldViewMatrix[3].z + lens->position[2];
    }
    sceVu0ScaleVector(&m[0], &m[0], arg->axisScale[0]);
    sceVu0ScaleVector(&m[1], &m[1], arg->axisScale[1]);
    sceVu0ScaleVector(&m[2], &m[2], arg->axisScale[2]);
    sceVu0MulMatrix(m, arg->matrix, m);
    pl.shape.draw.color = arg->color.word;
    t = lens->distanceXY / (float)arg->mode;
    if (t > 1.0f) {
        fade = 1.0f;
    } else {
        fade = t;
    }
    SHAPE_RGBA(pl.shape.draw)[3] = SHAPE_RGBA(pl.shape.draw)[3] * lens->intensity * fade;
    pl.anim = w->anim;
    pl.pos = &w->cursor;
    KeLnsShpPlay_Step(&pl);
    pl.shape.draw.flags = flags;
    pl.shape.draw.matrix = m;
    pl.shape.draw.secondMatrix = 0;
    __builtin_memset(&pl.shape.draw.params, 0, sizeof(u32));
    pl.shape.draw.params.otIndex = 0;
    pl.shape.draw.params.depthBias = 0;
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
    Vec4 m[4];
    ParticleShapePlayer pl;
    AttachWork *w = arg->work;
    ParticleLensWork *lens = w->lens;
    float ratio;
    float fade;

    if (lens == (void *)&g_KeLensDummy || w->anim == 0) {
        return;
    }
    if (lens->intensity == 0.0f) {
        return;
    }
    ratio = lens->distanceXY / (float)arg->duration;
    if (ratio > 1.0f) {
        fade = 0.0f;
    } else {
        fade = 1.0f - ratio;
    }
    if (lens->directional != 0) {
        sceVu0CopyMatrix(m, lens->transform);
    } else {
        sceVu0UnitMatrix(m);
        m[3].x = g_pppWorldViewMatrix[3].x + lens->position[0];
        m[3].y = g_pppWorldViewMatrix[3].y + lens->position[1];
        m[3].z = g_pppWorldViewMatrix[3].z + lens->position[2];
    }
    /* The two bytes of the mode select how x and y change with the distance: 1 shrinks, 2 grows. */
    m[0].x = arg->scale;
    switch (((u8 *)&arg->mode)[0]) {
    case 1:
        m[0].x = m[0].x * fade;
        break;
    case 2:
        m[0].x = ratio * m[0].x + m[0].x;
        break;
    }
    m[1].y = arg->scale;
    switch (((u8 *)&arg->mode)[1]) {
    case 1:
        m[1].y = m[1].y * fade;
        break;
    case 2:
        m[1].y = ratio * m[1].y + m[1].y;
        break;
    }
    sceVu0ScaleVector(&m[0], &m[0], arg->axisScale[0]);
    sceVu0ScaleVector(&m[1], &m[1], arg->axisScale[1]);
    sceVu0MulMatrix(m, arg->matrix, m);
    pl.shape.draw.color = arg->color.word;
    SHAPE_RGBA(pl.shape.draw)[3] = SHAPE_RGBA(pl.shape.draw)[3] * lens->intensity * fade;
    pl.anim = w->anim;
    pl.pos = &w->cursor;
    KeLnsShpPlay_Step(&pl);
    pl.shape.draw.flags = flags;
    pl.shape.draw.matrix = m;
    pl.shape.draw.secondMatrix = 0;
    __builtin_memset(&pl.shape.draw.params, 0, sizeof(u32));
    pl.shape.draw.params.otIndex = 0;
    pl.shape.draw.params.depthBias = 0;
    KeLnsShpPlay_Draw(&pl);
}

void KeLnsScale_Init(AttachWork *o) {
    o->anim = 0;
    o->lens = (void *)&g_KeLensDummy;
}
