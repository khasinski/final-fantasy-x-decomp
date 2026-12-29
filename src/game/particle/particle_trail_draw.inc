/* Shared body for the four particle trail draw callbacks. The key type
 * selects the color and scale interpolation. Extended events also carry
 * draw flags and apply pose scaling per copy. */

    Vec4 basis[4];
    Vec4 projected[4];
    Vec4 current;
    Vec4 previous;
    Vec4 delta;
    Vec4 next;
    Vec4 color;
    Vec4 colorStep;
    ShapeDrawWork shapeWork;
    T6_ColMgr *mng = ppvMng;
    s16 *c;
    ParticleTrail *w;
    OpShapePacket *shape;
    ShapeAnimation *anm;
    ShapeFrame *ent;
    Vec4 *pts;
    int n;
    int idx0;
    int idx;
    int last;
    DISC_WORD(ShapeAnimation) *ref;
    float t;
    float dt;
    float step;
    float dstep;
    float acc;
    float seg; /* the number of copies for the fades, then the length of the current segment */
    float rest;

    if (ev->id == 0xFFFF) {
        return;
    }
    c = SLOT_WORK(s16, base, ctx, 1);
#if TRAIL_GRADIENT
    step = c[3] * (1.0f / 16384.0f);
    color.x = (ev->startColor[0] * mng->scale[0]) >> 12;
    color.y = (ev->startColor[1] * mng->scale[1]) >> 12;
    color.z = (ev->startColor[2] * mng->scale[2]) >> 12;
    color.w = ((ev->startColor[3] * mng->scale[3]) >> 12) * step;
    current.x = (ev->endColor[0] * mng->scale[0]) >> 12;
    current.y = (ev->endColor[1] * mng->scale[1]) >> 12;
    current.z = (ev->endColor[2] * mng->scale[2]) >> 12;
    current.w = ((ev->endColor[3] * mng->scale[3]) >> 12) * step;
#else
    color.x = (c[0] * mng->scale[0]) >> 19;
    color.y = (c[1] * mng->scale[1]) >> 19;
    color.z = (c[2] * mng->scale[2]) >> 19;
    color.w = (c[3] * mng->scale[3]) >> 19;
    current.x = (ev->color[0] * mng->scale[0]) >> 19;
    current.y = (ev->color[1] * mng->scale[1]) >> 19;
    current.z = (ev->color[2] * mng->scale[2]) >> 19;
    current.w = (ev->color[3] * mng->scale[3]) >> 19;
#endif
    n = ev->copies - 1;
    seg = n;
    sceVu0SubVector(&previous, &color, &current);
    sceVu0DivVector(&colorStep, &previous, seg);
    w = SLOT_WORK(ParticleTrail, base, ctx, 0);
    shapeWork.draw.flags = 0x80;
    ref = &g_PppCurrentHeapMgr->tbl[ev->id];
    if (!extended) {
        shapeWork.draw.field18 = 0;
        anm = DISC_PTR(ShapeAnimation, *ref);
        ent = &anm->frames[w->frame];
        shapeWork.draw.matrix = projected;
    }
#if TRAIL_GRADIENT
    shapeWork.draw.params.depthBias = 0;
    shapeWork.draw.params.otIndex = 0;
    shapeWork.draw.params.p1 = 0;
    shapeWork.draw.params.p0 = 0;
#else
    __builtin_memset(&shapeWork.draw.params, 0, sizeof(u32));
#endif
    if (extended) {
        shapeWork.draw.field18 = 0;
        shapeWork.draw.matrix = projected;
        if (ev->flag800 != 0) {
            shapeWork.draw.flags = 0x880;
        }
        if (ev->flag400 != 0) {
            shapeWork.draw.flags |= 0x400;
        }
        if (ev->secondMatrix != 0) {
            shapeWork.draw.secondMatrix = SLOT_WORK(void, base, ctx, 3);
        } else {
            shapeWork.draw.secondMatrix = 0;
        }
        anm = DISC_PTR(ShapeAnimation, *ref);
        ent = &anm->frames[w->frame];
    } else {
        shapeWork.draw.secondMatrix = 0;
    }
#if !TRAIL_GRADIENT
    shapeWork.draw.params.otIndex = 0;
    shapeWork.draw.params.depthBias = 0;
#endif
    shape = shapePacketAt(anm, ent->offset);
    sceVu0CopyMatrix(basis, base->matrix);
    if (!extended) {
        VU0_KE_SCALE_XYZ(&basis[0], &basis[0], mng->pose.scale[0]);
        VU0_KE_SCALE_XYZ(&basis[1], &basis[1], mng->pose.scale[1]);
    }
#if !TRAIL_GRADIENT
    t = 1.0f;
#endif
    sceVu0UnitMatrix(projected);
#if TRAIL_GRADIENT
    t = ev->startScale;
#endif
    step = ev->spacing;
    dt = (t - ev->endScale) / seg;
#if TRAIL_GRADIENT
    dstep = step * (dt / t);
#else
    dstep = step * dt;
#endif
    if (step == 0.0f) {
        n = -1;
    }
    idx = w->cur;
    idx0 = idx;
    pts = w->points;
    last = w->count - 1;
    sceVu0CopyVector(&current, &pts[idx]);
    idx++;
    sceVu0CopyVector(&previous, &current);
    rest = step;
    if (idx0 == last) {
        idx = 0;
    }
    sceVu0CopyVector(&next, &pts[idx]);
    sceVu0SubVector(&delta, &next, &previous);
    acc = KeVu0VecLen(&delta);
    seg = acc;
#if TRAIL_GRADIENT
    if (ev->drawFirst == 0) {
        goto skip; /* DEBT(GOTO): enters the loop behind the first copy (without it 245 off) */
    }
#endif
    while (1) {
        keVecToBytes(SHAPE_RGBA(shapeWork.draw), &color);
        if (extended) {
            particleScaleRow(&projected[0], &basis[0], t * mng->pose.scale[0]);
            particleScaleRow(&projected[1], &basis[1], t * mng->pose.scale[1]);
        } else {
            VU0_KE_SCALE_XYZ(&projected[0], &basis[0], t);
            VU0_KE_SCALE_XYZ(&projected[1], &basis[1], t);
        }
        keVecApplyMatrix(&projected[3], g_pppWorldViewMatrix, &current);
        VU0_MUL_MATRIX(projected, g_pppScreenMatrix, projected);
        shapeWork.draw.packet = g_pppPacketPtr;
        g_pppPacketPtr = op_shape_draw(shape, &shapeWork.draw);
#if TRAIL_GRADIENT
    skip:
#endif
        if (n == 0) {
            break;
        }
        keVecSub(&color, &color, &colorStep);
        step -= dstep;
        t -= dt;
        if (step <= 0.0f) {
            break;
        }
        for (;;) {
            if (step <= acc) {
                keVecScale(&current, &delta, rest / seg);
                keVecAdd(&current, &previous, &current);
                rest += step;
                acc -= step;
                break;
            }
            if (idx++ == last) {
                idx = 0;
            }
            if (idx == idx0) {
                goto done; /* DEBT(GOTO): leaves both loops when the ring wraps (without it 132 and 144 off) */
            }
            keVecCopy(&previous, &next);
            keVecCopy(&next, &pts[idx]);
            keVecSub(&delta, &next, &previous);
            rest -= seg;
            seg = VU0_KE_LENGTH_XYZ(&delta);
            acc += seg;
        }
        n--;
    }
done:
    particleTrailAdvanceFrame(w, &ev->rate, ent, anm);
