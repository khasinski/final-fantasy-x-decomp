#include "common.h"
#include "ffx/shape_animation.h"
#include "scene_objects.h"

#include "ovl_resident.h"

struct Chr;
struct Vec4;
unsigned short Ch_GetNbElem(void *);
void Ch_ElemGetPos(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out);
SceneSlot80 *scene_slot80_pool_alloc(void);
void scene_sprite_step_anim(SceneSlot80 *, ShapeFrame *);

/* Puts up to n sprites on random bones of the actor. */
void scene_sprite_pool_spawn_on_bones(SceneActor *actor, ShapeAnimation *animation, int count, float scale)
{
    int nbones;
    SceneSlot80 *p;
    float r;

    nbones = Ch_GetNbElem(actor->handle);
    while (--count != -1) {
        p = scene_slot80_pool_alloc();
        if (p == 0) {
            break;
        }
        p->inViewSpace = 0;
        p->cb = scene_sprite_step_anim;
        p->animation = animation;
        p->color = 0x40808080;
        r = frnd() - 1.0f;
        p->frame = 0;
        p->timer = 0;
        p->scale = scale * r;
        p->rotation = MsRnd();
        r = frnd() - 1.0f;
        Ch_ElemGetPos(actor->handle, (int)(r * (float)nbones), 0, (struct Vec4 *)p->pos);
        p->pos[3] = 1.0f;
    }
}
