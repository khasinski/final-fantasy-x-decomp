#include "frame_particle.h"
#include "shared/draw/sprite_animation.h"

extern FrameParticle PARTICLE_SLOTS[PARTICLE_COUNT];
extern ShapeAnimation PARTICLE_ANIMATION;
extern float g_pppWorldViewMatrix[];
extern float g_pppScreenMatrix[];
extern void *g_pppPacketPtr;

extern void sceVu0UnitMatrix(float (*)[4]);
extern void sceVu0ApplyMatrix(float *, float *, void *);
extern void sceVu0MulMatrix(float (*)[4], float *, float (*)[4]);

void PARTICLE_FRAME_RENDER(void) {
    SpriteDraw param;
    float mat[4][4];
    int i;
    float *origin;
    float *view;
    ShapeAnimation *hdr;

    for (i = 0; i < PARTICLE_COUNT; i++) {
        FrameParticle *p = &PARTICLE_SLOTS[i];
        ShapeFrame *f;
        void *result;

        origin = g_pppWorldViewMatrix;
        view = g_pppScreenMatrix;
        if (p->frame != -1) {
            hdr = &PARTICLE_ANIMATION;
            sceVu0UnitMatrix(mat);
            mat[0][0] = mat[1][1] = mat[2][2] = p->scale;
            sceVu0ApplyMatrix(mat[3], origin, p->position);
            sceVu0MulMatrix(mat, view, mat);
            f = &hdr->frames[p->frame];
            param.flags = 0x80;
            param.color = PARTICLE_COLOR;
            param.packedParams = 0;
            param.packet = g_pppPacketPtr;
            param.field18 = 0;
            param.secondMatrix = mat;
            param.matrix = mat;
            result = op_shape_draw((u8 *)hdr + f->offset, &param);
            {
                int age;
                int duration;
                int limit;
                int remaining;

                age = p->timer + 512;
                p->timer = age;
                g_pppPacketPtr = result;
                duration = f->duration;
                limit = (u16)f->duration;
                if ((s16)age >= duration) {
                    remaining = age - limit;
                    p->timer = remaining;
                    p->frame++;
                    if (p->frame >= hdr->packetCount) {
                        p->frame = -1;
                    }
                }
            }
        }
    }
}
