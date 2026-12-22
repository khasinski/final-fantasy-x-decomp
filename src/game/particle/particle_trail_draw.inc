/* Shared body for the four particle trail draw callbacks. The key type
 * selects the color and scale interpolation. Extended events also carry
 * draw flags and apply pose scaling per copy. Keep the work object in the
 * callback frame, since extracting an inline helper changes the EE code. */

    ParticleTrailDrawWork wk;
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
    float seg; /* DEBT(FAKE): also holds the float copy count before the loop (one register, $f23) */
    float rest;

    if (ev->id == 0xFFFF) {
        return;
    }
    c = SLOT_WORK(s16, base, ctx, 1);
#if TRAIL_GRADIENT
    /* DEBT(FAKE): step first holds the alpha fade of slot 1 in $f22. */
    step = c[3] * (1.0f / 16384.0f);
    wk.color.x = (ev->startColor[0] * mng->scale[0]) >> 12;
    wk.color.y = (ev->startColor[1] * mng->scale[1]) >> 12;
    wk.color.z = (ev->startColor[2] * mng->scale[2]) >> 12;
    wk.color.w = ((ev->startColor[3] * mng->scale[3]) >> 12) * step;
    wk.current.x = (ev->endColor[0] * mng->scale[0]) >> 12;
    wk.current.y = (ev->endColor[1] * mng->scale[1]) >> 12;
    wk.current.z = (ev->endColor[2] * mng->scale[2]) >> 12;
    wk.current.w = ((ev->endColor[3] * mng->scale[3]) >> 12) * step;
#else
    wk.color.x = (c[0] * mng->scale[0]) >> 19;
    wk.color.y = (c[1] * mng->scale[1]) >> 19;
    wk.color.z = (c[2] * mng->scale[2]) >> 19;
    wk.color.w = (c[3] * mng->scale[3]) >> 19;
    wk.current.x = (ev->color[0] * mng->scale[0]) >> 19;
    wk.current.y = (ev->color[1] * mng->scale[1]) >> 19;
    wk.current.z = (ev->color[2] * mng->scale[2]) >> 19;
    wk.current.w = (ev->color[3] * mng->scale[3]) >> 19;
#endif
    n = ev->copies - 1;
    seg = n;
    sceVu0SubVector(&wk.previous, &wk.color, &wk.current);
    sceVu0DivVector(&wk.colorStep, &wk.previous, seg);
    w = SLOT_WORK(ParticleTrail, base, ctx, 0);
    wk.shape.draw.flags = 0x80;
    ref = &g_PppCurrentHeapMgr->tbl[ev->id];
    if (!extended) {
        wk.shape.draw.field18 = 0; /* DEBT(ORDER): between the table lookup and its load */
        anm = DISC_PTR(ShapeAnimation, *ref);
        ent = &anm->frames[w->frame];
        wk.shape.draw.matrix = wk.projected;
    }
#if TRAIL_GRADIENT
    wk.shape.draw.params.depthBias = 0;
    wk.shape.draw.params.otIndex = 0;
    wk.shape.draw.params.p1 = 0;
    wk.shape.draw.params.p0 = 0;
#else
    __builtin_memset(&wk.shape.draw.params, 0, sizeof(u32));
#endif
    if (extended) {
        wk.shape.draw.field18 = 0;
        wk.shape.draw.matrix = wk.projected;
        if (ev->flag800 != 0) {
            wk.shape.draw.flags = 0x880;
        }
        if (ev->flag400 != 0) {
            wk.shape.draw.flags |= 0x400;
        }
        if (ev->secondMatrix != 0) {
            wk.shape.draw.secondMatrix = SLOT_WORK(void, base, ctx, 3);
        } else {
            wk.shape.draw.secondMatrix = 0;
        }
        anm = DISC_PTR(ShapeAnimation, *ref);
        ent = &anm->frames[w->frame];
    } else {
        wk.shape.draw.secondMatrix = 0;
    }
#if !TRAIL_GRADIENT
    wk.shape.draw.params.otIndex = 0;
    wk.shape.draw.params.depthBias = 0;
#endif
    shape = shapePacketAt(anm, ent->offset);
    sceVu0CopyMatrix(wk.basis, base->m10);
    if (!extended) {
        VU0_KE_SCALE_XYZ(&wk.basis[0], &wk.basis[0], mng->pose.scale[0]);
        VU0_KE_SCALE_XYZ(&wk.basis[1], &wk.basis[1], mng->pose.scale[1]);
    }
#if !TRAIL_GRADIENT
    t = 1.0f;
#endif
    sceVu0UnitMatrix(wk.projected);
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
    sceVu0CopyVector(&wk.current, &pts[idx]);
    idx++;
    sceVu0CopyVector(&wk.previous, &wk.current);
    rest = step;
    if (idx0 == last) {
        idx = 0;
    }
    sceVu0CopyVector(&wk.next, &pts[idx]);
    sceVu0SubVector(&wk.delta, &wk.next, &wk.previous);
    acc = KeVu0VecLen(&wk.delta);
    seg = acc;
#if TRAIL_GRADIENT
    if (ev->drawFirst == 0) {
        goto skip;
    }
#endif
    for (;;) {
        VU0_KE_FTOI0_SB4(&wk.shape.draw.color.channel[0], &wk.color);
        if (extended) {
            particleScaleRow(&wk.projected[0], &wk.basis[0], t * mng->pose.scale[0]);
            particleScaleRow(&wk.projected[1], &wk.basis[1], t * mng->pose.scale[1]);
        } else {
            VU0_KE_SCALE_XYZ(&wk.projected[0], &wk.basis[0], t);
            VU0_KE_SCALE_XYZ(&wk.projected[1], &wk.basis[1], t);
        }
        VU0_KE_APPLY_MATRIX(&wk.projected[3], g_pppWorldViewMatrix, &wk.current);
        VU0_MUL_MATRIX(wk.projected, g_pppScreenMatrix, wk.projected);
        wk.shape.draw.packet = g_pppPacketPtr;
        g_pppPacketPtr = op_shape_draw(shape, &wk.shape.draw);
#if TRAIL_GRADIENT
    skip:
#endif
        if (n == 0) {
            goto done; /* DEBT(FAKE): a break here makes the compiler rotate the loop */
        }
        VU0_KE_SUB_XYZW(&wk.color, &wk.color, &wk.colorStep);
        step -= dstep;
        t -= dt;
        if (step <= 0.0f) {
            goto done;
        }
        for (;;) {
            if (step <= acc) {
                VU0_KE_SCALE_XYZW(&wk.current, &wk.delta, rest / seg);
                VU0_KE_ADD_XYZW(&wk.current, &wk.previous, &wk.current);
                rest += step;
                acc -= step;
                break;
            }
            if (idx++ == last) {
                idx = 0;
            }
            if (idx == idx0) {
                goto done;
            }
            VU0_KE_COPY_XYZW(&wk.previous, &wk.next);
            VU0_KE_COPY_XYZW(&wk.next, particleTrailPoint(pts, idx));
            VU0_KE_SUB_XYZW(&wk.delta, &wk.next, &wk.previous);
            rest -= seg;
            seg = VU0_KE_LENGTH_XYZ(&wk.delta);
            acc += seg;
        }
        n--;
    }
done:
    particleTrailAdvanceFrame(w, &ev->rate, ent, anm);
