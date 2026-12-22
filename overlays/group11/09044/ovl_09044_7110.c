#include "p3_overlay.h"
#include "p3_mesh_geometry.h"
#include "vu0.h"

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

/* INLINE_ASM: Load the 4x4 projection matrix into VU0 ($vf24-$vf27) and transform all mesh
 * vertices from vsrc into vbuf.
 * Evidence (docs/ASM_POLICY.md §6 rule 2): COP2 macro-mode instructions; unused 32-bit mask
 * load ($9=0xffffffff) from the shared transform-macro template; .set noreorder delay-slot
 * advance (`bgtz $10, 1b; addiu $7, $7, 0x10`); and fixed scratch registers ($7-$10) carried
 * through the vertex transform loop.
 * Consumes: mat (u_long128[4]), mesh (S7110Mesh *), vsrc (u8 *), vbuf (float (*)[4]).
 * Produces: transformed vertices written to vbuf[0..mesh->vtx_cnt-1]. */
#define TRANSFORM_MESH_VERTS_7110(mat, mesh, vsrc, vbuf) \
    __asm__ volatile( \
        ".set noreorder\n\t" \
        "vmove.xyzw $vf28, $vf0\n\t" \
        "lui      $9, 0xffff\n\t" \
        "dsrl32   $9, $9, 0\n\t" \
        "lqc2     $vf24, 0x0(%0)\n\t" \
        "lqc2     $vf25, 0x10(%0)\n\t" \
        "lqc2     $vf26, 0x20(%0)\n\t" \
        "lqc2     $vf27, 0x30(%0)\n\t" \
        "lhu      $10, 0x12(%1)\n\t" \
        "daddu    $8, %2, $0\n\t" \
        "daddu    $7, %3, $0\n" \
        "1:\n\t" \
        "lqc2     $vf28, 0x0($8)\n\t" \
        "vmulax.xyzw ACC, $vf24, $vf28x\n\t" \
        "vmadday.xyzw ACC, $vf25, $vf28y\n\t" \
        "vmaddaz.xyzw ACC, $vf26, $vf28z\n\t" \
        "vmaddw.xyzw $vf31, $vf27, $vf0w\n\t" \
        "addiu    $10, $10, -1\n\t" \
        "addiu    $8, $8, 0x10\n\t" \
        "sqc2     $vf31, 0x0($7)\n\t" \
        "bgtz     $10, 1b\n\t" \
        "addiu    $7, $7, 0x10\n\t" \
        ".set reorder" \
        : \
        : "r"(mat), "r"(mesh), "r"(vsrc), "r"(vbuf) \
        : "$7", "$8", "$9", "$10", "memory")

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
                TRANSFORM_MESH_VERTS_7110(mat, mesh, vsrc, vb);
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

                                __asm__ volatile("lui      $2, 0x3eaa\n\t"
                                                 "ori      $2, $2, 0xaaab\n\t"
                                                 "lqc2     $vf1, 0(%0)\n\t"
                                                 "lqc2     $vf2, 0(%1)\n\t"
                                                 "lqc2     $vf3, 0(%2)\n\t"
                                                 "vadd.xyzw $vf31, $vf1, $vf2\n\t"
                                                 "qmtc2    $2, $vf4\n\t"
                                                 "vadd.xyzw $vf31, $vf31, $vf3\n\t"
                                                 "vmulx.xyz $vf31, $vf31, $vf4x\n\t"
                                                 "vsub.xyz $vf1, $vf1, $vf31\n\t"
                                                 "vsub.xyz $vf2, $vf2, $vf31\n\t"
                                                 "vsub.xyz $vf3, $vf3, $vf31\n\t"
                                                 "sqc2     $vf31, 0(%3)\n\t"
                                                 "sqc2     $vf1, 0x20(%3)\n\t"
                                                 "sqc2     $vf2, 0x30(%3)\n\t"
                                                 "sqc2     $vf3, 0x40(%3)\n\t"
                                                 "sq       $0, 0x50(%3)"
                                                 :
                                                 : "r"(v0), "r"(v1), "r"(v2), "r"(ent)
                                                 : "$2", "memory");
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
