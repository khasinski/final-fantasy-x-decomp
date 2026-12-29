#include "common.h"
#include "ffx/types.h"
#include "triangle_fade_pool.h"
#include "ffx/mdc_model.h"
#include "shared/draw/mesh/triangle_mesh_geometry.h"
#include "vu0.h"
#include "shared/draw/vu0_overlay.h"
#include "shared/draw/model_draw_vu0.h"

void op_mul_m(void *dst, void *a, void *b);
float op_random(float range);
void opus_dissolve_sparks_emit(void *ring, float *position, float *velocity);

void opus_tri_fade_pool_collect(MdcHdr *model, P3FadePool *pool, void *sparks, void *matrix, float (*vbuf)[4], float maxY)
{
    u_long128 mat[4];
    float position[4];
    float velocity[4];
    MdcModelEntry *sub = model->entries;
    s32 tri_idx = 0;
    s32 i = 0;
    float meanY;

    if ((s32)model->count > 0) {
        do {
            P1MdOmd *mesh = (P1MdOmd *)sub->pkt;
            u8 *vsrc = (u8 *)mesh + mesh->vtx_off;
            P3MeshGroup *group;

            op_mul_m(mat, matrix, sub->mat);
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
                /* DEBT(REG): keep mesh->prim_off offset in a2 for group address calculation. */
                register u32 off4 __asm__("$6") = mesh->prim_off;
                s32 c16_top = 16;
                group = (P3MeshGroup *)((u8 *)mesh + off4);
                if (group->type == c16_top) {
                do {
                    P3MeshFace *tri = (P3MeshFace *)(group + 1);
                    s32 j;

                    for (j = 0; j < group->count; tri++, tri_idx++, j++) {
                        s16 *tbl = pool->map;
                        if (tbl[tri_idx] == -1) {
                            float *v0 = vbuf[tri->vertex[0]];
                            float *v1 = vbuf[tri->vertex[1]];
                            float *v2 = vbuf[tri->vertex[2]];

                            meanY = v0[1];
                            meanY += v1[1];
                            meanY += v2[1];
                            meanY /= 3.0f;
                            if (meanY <= maxY) {
                                P3FadeEnt *ent;

                                tbl[tri_idx] = pool->nextSlot;
                                ent = &pool->ent[pool->nextSlot];
                                if (ent->faceIndex >= 0) {
                                    s16 *ep = &tbl[ent->faceIndex];
                                    if (*ep >= 0) {
                                        *ep = -2;
                                    }
                                }
                                pool->nextSlot = (pool->nextSlot + 1) % pool->n;

                                OVL_CENTER_TRIANGLE(ent, v0, v1, v2);
                                {
                                    s32 c4096 = 4096;
                                    ent->h1C = 0;
                                    ent->faceIndex = tri_idx;
                                    ent->age = 0;
                                    ent->alpha = c4096;
                                }

                                if (sparks != 0) {
                                    s32 k;
                                    for (k = 0; k < 8; k++) {
                                        float r2;
                                        meanY = op_random(4.0f);
                                        position[0] = ent->center[0] + meanY;
                                        position[1] = ent->center[1] + meanY;
                                        position[2] = ent->center[2] + meanY;
                                        r2 = op_random(16.0f) + -20.0f;
                                        velocity[0] = 0.0f;
                                        velocity[2] = 0.0f;
                                        velocity[1] = r2;
                                        opus_dissolve_sparks_emit(sparks, position, velocity);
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
        } while (i < (s32)model->count);
    }
}
