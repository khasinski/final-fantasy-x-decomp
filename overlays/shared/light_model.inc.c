/* Mesh lighting pass shared by overlays 09478 (0x01B033D0) and 09654 (0x01B02F90).
 * For every model part: transform its vertices by world * part matrix (tracking the bounding box), rebase the
 * triangle position indices by the running vertex total, and light each triangle corner normal through
 * light_basis * light_world * part matrix and the colour matrix into one RGBA colour. Returns the vertex total.
 */
#include "vu0.h"
#include "shared/draw/vu0_overlay.h"
#include "shared/draw/mesh/textured_mesh_geometry.h"

typedef float Vec[4] __attribute__((aligned(16)));
typedef Vec Matrix[4];
typedef struct { u8 r, g, b, a; } Color;
typedef struct { u8 low_byte, upper_bytes[3]; } VuChannel;

extern void COLOR_MATRIX(Matrix *);
extern void LIGHT_MATRIX(Matrix *);

int LIGHT_MODEL(MdcHdr *model, Matrix *world, Vec *out, float *minimum,
                float *maximum, Matrix *light_world, Color *colors)
{
    Matrix transform;
    Matrix color_matrix;
    Matrix light_matrix;
    Vec scale;
    VuChannel rgba[4] __attribute__((aligned(16)));
    int total;
    int part_index;
    MdcModelEntry *part;

    COLOR_MATRIX(&color_matrix);
    LIGHT_MATRIX(&light_matrix);
    total = 0;
    part = model->entries;
    minimum[0] = 20000.0f;
    minimum[1] = 20000.0f;
    minimum[2] = 20000.0f;
    maximum[0] = -20000.0f;
    maximum[1] = -20000.0f;
    maximum[2] = -20000.0f;
    VU0_SET_I_255();
    OVL_LOAD_ROWS4(13, 14, 15, 16, &color_matrix);
    scale[0] = 128.0f;
    scale[1] = 128.0f;
    scale[2] = 128.0f;
    scale[3] = 128.0f;
    VU0_LQC2(19, 0, scale);

    for (part_index = 0; part_index < model->count; part_index++, part++) {
        Submesh *mesh = meshPart(part);
        Group *packet = meshGroups(mesh);
        Vec *positions = meshVertices(mesh);
        Vec *normals = meshNormals(mesh);
        int remaining, i;

        OVL_MUL_MATRIX_VF31(&transform, world, part->mat);
        VU0_LOAD_MATRIX_ROWS(&transform);
        for (i = 0; i < mesh->points; i++, out++, positions++) {
            OVL_XFORM_POINT_VF1(out, positions);
            if (minimum[0] > (*out)[0]) minimum[0] = (*out)[0];
            if (minimum[1] > (*out)[1]) minimum[1] = (*out)[1];
            if (minimum[2] > (*out)[2]) minimum[2] = (*out)[2];
            if (maximum[0] < (*out)[0]) maximum[0] = (*out)[0];
            if (maximum[1] < (*out)[1]) maximum[1] = (*out)[1];
            if (maximum[2] < (*out)[2]) maximum[2] = (*out)[2];
        }
        OVL_MUL_MATRIX_VF31(&transform, light_world, part->mat);
        OVL_MUL_MATRIX_VF31(&transform, &light_matrix, &transform);
        OVL_LOAD_ROWS3(9, 10, 11, &transform);
        remaining = mesh->faces;
        while (remaining > 0) {
            Triangle *tri = (Triangle *)(packet + 1);
            if (packet->kind == 16) {
                for (i = 0; i < packet->count; i++, tri++) {
                    tri->vertex[0] += total;
                    tri->vertex[1] += total;
                    tri->vertex[2] += total;
                    OVL_PUT_LIT_COLOR_VF31(rgba, &normals[tri->normal[0]]);
                    colors[0].r = rgba[0].low_byte;
                    colors[0].g = rgba[1].low_byte;
                    colors[0].b = rgba[2].low_byte;
                    colors[0].a = 128;
                    OVL_PUT_LIT_COLOR_VF31(rgba, &normals[tri->normal[1]]);
                    colors[1].r = rgba[0].low_byte;
                    colors[1].g = rgba[1].low_byte;
                    colors[1].b = rgba[2].low_byte;
                    colors[1].a = 128;
                    OVL_PUT_LIT_COLOR_VF31(rgba, &normals[tri->normal[2]]);
                    colors[2].r = rgba[0].low_byte;
                    colors[2].g = rgba[1].low_byte;
                    colors[2].b = rgba[2].low_byte;
                    colors[2].a = 128;
                    colors += 3;
                }
            }
            remaining -= packet->count;
            packet = (Group *)tri;
        }
        total += mesh->points;
    }
    return total;
}
