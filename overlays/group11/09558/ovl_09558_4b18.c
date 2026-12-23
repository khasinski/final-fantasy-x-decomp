#include "scene.h"

extern void func_01B0CBD8(void *);
extern void func_01B0CB30(void *);
extern void func_01B0B408(void *);
extern void func_01B0B310(void *);
extern void EgoListItm_unlink(void *);

void passado_volley_task(BatchTask *s4) {
    /* DEBT(PADDING): Reserve the first stack quadword before the teardown messages. */
    u8 pad00[0x10];
    void *m10[1];
    void *m14[1];
    void *m18[1];
    void *m1C[1];
    void *m20[1];
    void *m24[1];
    void *m28[1];
    EffectBatch *s3 = s4->work;
    s32 i;
    s32 v;
    (void)pad00;

loop:
    switch (s3->state) {
    case 0:
        s3->timer = 40;
        s3->state += 1;
        /* fallthrough */
    case 1:
        if (s3->timer > 0) {
            break;
        }
        s3->count = 16;
        s3->timer = 0;
        s3->state += 1;
        goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 2:
        if (s3->timer > 0) {
            break;
        }
        v = s3->count % 5;
        if (s3->meshes[v].state == 20000 && s3->secondary[v].state == s3->meshes[v].state) {
            passado_needle_mesh_start(&s3->meshes[v], s3->source, &s3->origin);
            if (--s3->count != 0) {
                passado_needle_hit_start(&s3->secondary[v], s3->target, s3->context, s3->rotation, 0);
                s3->timer = 6;
            } else {
                passado_needle_hit_start(&s3->secondary[v], s3->target, s3->context, s3->rotation, 1);
                s3->state = 10000;
                goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
        }
        break;
    case 10000:
        v = s3->flags & 4;
        if (v != 0) {
            v = 20000;
            {
                u8 *p = (u8 *)&s3->meshes[0].state;
                for (i = 0; i < 5; i++) {
                    u32 m = v & 20000;
                    s32 st = *(s32 *)p;
                    p += sizeof(MeshEffect);
                    v = m & st;
                }
            }
            if (v != 0) {
                EgoStdMat *s0 = &s3->transform;
                EgoVec *s1 = &s3->origin;
                EgoVec *s2 = &s3->scale;
                m10[0] = s0;
                func_01B0CBD8(m10);
                m14[0] = s0;
                func_01B0CB30(m14);
                m18[0] = s1;
                func_01B0B408(m18);
                m1C[0] = s1;
                func_01B0B310(m1C);
                m20[0] = s2;
                func_01B0B408(m20);
                m24[0] = s2;
                func_01B0B310(m24);
                m28[0] = s4->task;
                EgoListItm_unlink(m28);
                s3->state = 20000;
            }
        }
        break;
    }
    s3->timer -= 1;
}
