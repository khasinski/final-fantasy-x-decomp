#include "p3_overlay.h"
#include "p3_mesh_geometry.h"
#include "vu0.h"
#include "vu0_overlay.h"

typedef unsigned long u_long64;

typedef struct S7110Mesh {
    u32 u00;
    u32 u04;
    u32 u08;
    u8 pad0C[6];
    u16 vtx_cnt;
} S7110Mesh;

typedef struct S7110Sub {
    S7110Mesh *mesh;
    void *p04;
} S7110Sub;

typedef struct S7110A0 {
    u32 u00;
    u16 count;
    u8 pad06[10];
    S7110Sub sub;
} S7110A0;

void op_mul_m(void *mat, void *a1, void *a2);
float op_random(float f);
void opus_dissolve_sparks_emit(void *a0, float *a1, float *a2);

void opus_tri_fade_pool_collect(S7110A0 *a0, P3FadePool *a1, void *a2, void *a3, float (*vbuf)[4], float f12)
{
    u_long128 mat[4];
    float vec1[4];
    float vec2[4];
    S7110Sub *sub = &a0->sub;
    s32 tri_idx = 0;
    s32 i = 0;
    float f;

    if ((s32)a0->count > 0) {
        do {
            S7110Mesh *mesh = sub->mesh;
            u8 *vsrc = (u8 *)mesh + mesh->u08;
            P3MeshGroup *group;

            op_mul_m(mat, a3, sub->p04);
            {
                /* DEBT(REG): original loads unused scratchpad base 0x70003F00 into a1 before VU0 transform. */
                register u32 spr __asm__("$5") = 0x70003F00;
                /* DEBT(REG): load vbuf into a2 alongside spr before VU0 transform. */
                register float (*vb)[4] __asm__("$6") = vbuf;
                /* DEBT(FAKE): preserve dead scratchpad base load 0x70003F00. */
                __asm__("" : : "r"(spr));
                OVL_TRANSFORM_MESH(mat, mesh, vsrc, vb);
            }
            {
                /* DEBT(REG): keep mesh->u04 offset in a2 for group address calculation. */
                register u32 off4 __asm__("$6") = mesh->u04;
                s32 c16_top = 16;
                group = (P3MeshGroup *)((u8 *)mesh + off4);
                if (group->type == c16_top) {
                do {
                    P3MeshFace *tri = (P3MeshFace *)(group + 1);
                    s32 j;

                    for (j = 0; j < group->count; tri++, tri_idx++, j++) {
                        s16 *tbl = a1->map;
                        if (tbl[tri_idx] == -1) {
                            float *v0 = vbuf[tri->vertex[0]];
                            float *v1 = vbuf[tri->vertex[1]];
                            float *v2 = vbuf[tri->vertex[2]];

                            f = v0[1];
                            f += v1[1];
                            f += v2[1];
                            f /= 3.0f;
                            if (f <= f12) {
                                P3FadeEnt *ent;

                                tbl[tri_idx] = a1->nextSlot;
                                ent = &a1->ent[a1->nextSlot];
                                if (ent->faceIndex >= 0) {
                                    s16 *ep = &tbl[ent->faceIndex];
                                    if (*ep >= 0) {
                                        *ep = -2;
                                    }
                                }
                                a1->nextSlot = (a1->nextSlot + 1) % a1->n;

                                OVL_CENTER_TRIANGLE(ent, v0, v1, v2);
                                {
                                    s32 c4096 = 4096;
                                    ent->h1C = 0;
                                    ent->faceIndex = tri_idx;
                                    ent->age = 0;
                                    ent->alpha = c4096;
                                }

                                if (a2 != 0) {
                                    s32 k;
                                    for (k = 0; k < 8; k++) {
                                        float r2;
                                        f = op_random(4.0f);
                                        vec1[0] = ent->center[0] + f;
                                        vec1[1] = ent->center[1] + f;
                                        vec1[2] = ent->center[2] + f;
                                        r2 = op_random(16.0f) + -20.0f;
                                        vec2[0] = 0.0f;
                                        vec2[2] = 0.0f;
                                        vec2[1] = r2;
                                        opus_dissolve_sparks_emit(a2, vec1, vec2);
                                    }
                                }
                            }
                        }
                    }
                    group = (P3MeshGroup *)tri;
                    {
                        /* DEBT(REG): Keep the group-type constant 16 in a2 to match bottom loop test scheduling. */
                        register s32 c16 __asm__("$6") = 16;
                        if (group->type != c16) {
                            break;
                        }
                    }
                } while (1);
                }
            }
            i++;
        } while (i < (s32)a0->count);
    }
}
