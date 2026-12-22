/* One function shared by containers 09559, 09563: the includer defines SHARED_FN and SHARED_S*, the overlay symbols it uses, and declares the types and externs. */
void SHARED_FN(void)
{
    float mtx[16];
    float vec[4];
    float ang[4];
    float v60[4];
    float v70[4];
    int p0, t0, p1, t1;
    int t1_2;
    SceneCamera *cam;
    float da, dv;
    int i;

    p0 = SHARED_S1(0);
    t0 = SHARED_S2(0);
    p1 = SHARED_S1(1);
    t1 = SHARED_S2(1);

    op_num(SHARED_S3);
    op_num(SHARED_S4, SHARED_S5());

    if (t1 & 0x10) {
        if (SHARED_S5() == 0) {
            SHARED_S6(1);
        } else {
            SHARED_S6(0);
        }
    }

    t1_2 = t1 & 2;
    if (t1_2) {
        if (SHARED_S7 == 1) {
            SHARED_S7 = 0;
        } else {
            SHARED_S7 = 1;
        }
    }

    cam = SHARED_S8(-1);
    if (t0 & 0x10) {
        cam->targetSelect = (cam->targetSelect + 1) & 1;
    }
    if (cam->targetSelect == 0) {
        op_num(SHARED_S9);
    } else {
        op_num(SHARED_S10);
    }

    if (p0 & 0x40) {
        da = 0.034906585f;
        dv = 4.0f;
    } else {
        da = 0.00087266468f;
        dv = 0.1f;
    }

    if (p1 & 0x2000) {
        wrap_add(&cam->roll, da);
    } else if (p1 & 0x8000) {
        wrap_add(&cam->roll, -da);
    }
    if (t1 & 0x40) {
        cam->roll = 0.0f;
    }

    vec[0] = 0.0f;
    vec[1] = 0.0f;
    vec[2] = 0.0f;
    vec[3] = 1.0f;

    if (!(p0 & 4)) {
        if (!(p0 & 1)) {
            float *dst = (cam->targetSelect == 0) ? cam->eye : cam->ref;
            if (p0 & 0x2000) {
                vec[0] = -dv;
            } else if (p0 & 0x8000) {
                vec[0] = dv;
            }
            if (cam->targetSelect == 1) {
                vec[0] = -vec[0];
            }
            if (p0 & 8) {
                vec[2] = dv;
            } else if (p0 & 2) {
                vec[2] = -dv;
            }
            if (p0 & 0x1000) {
                dst[1] -= dv;
            } else if (p0 & 0x4000) {
                dst[1] += dv;
            }
            if (cam->targetSelect == 0) {
                sceVu0UnitMatrix(mtx);
                sceVu0RotMatrixY(mtx, mtx, cam->yaw);
                sceVu0ApplyMatrix(vec, mtx, vec);
            }
            dst[0] += vec[0];
            dst[1] += vec[1];
            dst[2] += vec[2];
            SHARED_S11(ang, cam->eye, cam->ref);
            cam->pitch = ang[0];
            cam->yaw = ang[1];
        } else {
            if (p0 & 0x2000) {
                wrap_add(&cam->yaw, da);
            } else if (p0 & 0x8000) {
                wrap_add(&cam->yaw, -da);
            }
            if (p0 & 0x1000) {
                wrap_add(&cam->pitch, -da);
            } else if (p0 & 0x4000) {
                wrap_add(&cam->pitch, da);
            }
            vec[2] = -cam->dist;
            if (p0 & 8) {
                vec[2] += dv;
            } else if (p0 & 2) {
                vec[2] -= dv;
            }
            sceVu0UnitMatrix(mtx);
            sceVu0RotMatrixX(mtx, mtx, cam->pitch);
            sceVu0RotMatrixY(mtx, mtx, cam->yaw);
            mtx[12] = cam->eye[0];
            mtx[13] = cam->eye[1];
            mtx[14] = cam->eye[2];
            sceVu0ApplyMatrix(cam->ref, mtx, vec);
        }
    }

    if (p1 & 0x1000) {
        cam->screenDepth += 10.0f;
    } else if (p1 & 0x4000) {
        cam->screenDepth -= 10.0f;
    }

    if (t1 & 0x80) {
        func_002EF240(SHARED_S12, cam->frame);
        func_002EF240(SHARED_S13, (double)cam->pitch, (double)cam->yaw, (double)cam->roll);
        func_002EF240(SHARED_S14, (double)cam->eye[0], (double)cam->eye[1], (double)cam->eye[2]);
        func_002EF240(SHARED_S15, (double)cam->ref[0], (double)cam->ref[1], (double)cam->ref[2]);
        func_002EF240(SHARED_S16, (double)cam->dist, (double)cam->screenDepth);
    } else if (t1 & 8) {
        if (SHARED_S17 >= 0) {
            SHARED_S17--;
        }
    } else if (!t1_2 && (t1 & 1)) {
        if (SHARED_S17 >= 0) {
            SHARED_S18(cam, 0, SHARED_S19, SHARED_S17 + 1, 32);
            SHARED_S18(cam, 1, SHARED_S20, SHARED_S17 + 1, 32);
            SHARED_S21(cam, SHARED_S22, SHARED_S17 + 1, 32);
            SHARED_S23(cam, SHARED_S24, SHARED_S17 + 1, 32);
        }
    }

    sceVu0SubVector(vec, cam->ref, cam->eye);
    fptodp(vec[0] * vec[0] + vec[1] * vec[1] + vec[2] * vec[2]);
    cam->dist = (float)func_002E9290((double)(vec[0] * vec[0] + vec[1] * vec[1] + vec[2] * vec[2]));

    op_num(SHARED_S25, (double)cam->pitch, (double)cam->yaw, (double)cam->roll);
    op_num(SHARED_S26, (double)cam->eye[0], (double)cam->eye[1], (double)cam->eye[2]);
    op_num(SHARED_S27, (double)cam->ref[0], (double)cam->ref[1], (double)cam->ref[2]);
    op_num(SHARED_S28, (double)cam->dist, (double)cam->screenDepth);

    v70[0] = 0.0f;
    v70[1] = 0.0f;
    v70[2] = 0.0f;
    v70[3] = 1.0f;
    SHARED_S29(v70);
    Cam_GetPos(SHARED_S30, 1, &v60[0], &v60[1], &v60[2]);
    v60[3] = 1.0f;
    v60[1] = 0.0f;
    op_num(SHARED_S31, (double)SHARED_S32(v70, v60));

    for (i = 0; i <= SHARED_S17; i++) {
        Vec3 *p = &SHARED_S19[i];
        op_num(SHARED_S33, (double)p->x, (double)p->y, (double)p->z, (double)SHARED_S22[i]);
        p = &SHARED_S20[i];
        op_num(SHARED_S34, (double)p->x, (double)p->y, (double)p->z, (double)SHARED_S24[i]);
    }
    op_num(SHARED_S35);
}
