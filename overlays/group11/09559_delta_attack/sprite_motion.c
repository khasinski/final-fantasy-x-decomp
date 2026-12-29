/* Overlay 09559: rank 39 pool80 animation & physics callbacks (0x01B05F18..0x01B06034). */
#include "scene_objects.h"

void scene_sprite_step_anim(SceneSlot80 *p, ShapeFrame *shapeFrame) {
    p->timer += 0x200;
    if (p->timer >= shapeFrame->duration) {
        p->timer -= shapeFrame->duration;
        p->frame++;
        if (p->frame >= p->animation->packetCount) {
            p->animation = 0;
        }
    }
}

void scene_sprite_step_motion(SceneSlot80 *p) {
    p->scale += p->scaleVel;
    if (p->scale < 0.002) {
        p->animation = 0;
    } else {
        p->scaleVel += p->scaleAcc;
        p->pos[0] += p->vel[0];
        p->pos[1] += p->vel[1];
        p->pos[2] += p->vel[2];
        p->vel[0] += p->acc[0];
        p->vel[1] += p->acc[1];
        p->vel[2] += p->acc[2];
    }
}
