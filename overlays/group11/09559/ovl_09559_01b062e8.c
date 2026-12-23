#include "common.h"

#include "ovl_resident.h"
typedef struct ChrMin_09559_01b062e8 {
    int id;
    void *hnd;
} ChrMin_09559_01b062e8;

typedef struct PartEnt_09559_01b062e8 {
    float pos[4];      /* 0x00 */
    u8 pad10[0x18];
    int a28;           /* 0x28 */
    int a2c;           /* 0x2C */
    void *cb;          /* 0x30 */
    float f34;         /* 0x34 */
    u8 pad38[8];
    s16 s40;           /* 0x40 */
    u8 pad42[2];
    int col;           /* 0x44 */
    s16 s48;           /* 0x48 */
    s16 s4a;           /* 0x4A */
} PartEnt_09559_01b062e8;

unsigned short Ch_GetNbElem(void *);
struct Chr;
struct Vec4;
void Ch_ElemGetPos(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out);
PartEnt_09559_01b062e8 *scene_slot80_pool_alloc(void);
void scene_sprite_step_anim(void);

void scene_sprite_pool_spawn_on_bones(ChrMin_09559_01b062e8 *c, int a1, int n, float scale)
{
    int nbones;
    PartEnt_09559_01b062e8 *p;
    float r;

    nbones = Ch_GetNbElem(c->hnd);
    while (--n != -1) {
        p = scene_slot80_pool_alloc();
        if (p == 0) {
            break;
        }
        p->a2c = 0;
        p->cb = scene_sprite_step_anim;
        p->a28 = a1;
        p->col = 0x40808080;
        r = frnd() - 1.0f;
        p->s4a = 0;
        p->s48 = 0;
        p->f34 = scale * r;
        p->s40 = MsRnd();
        r = frnd() - 1.0f;
        Ch_ElemGetPos(c->hnd, (int)(r * (float)nbones), 0, (struct Vec4 *)p);
        p->pos[3] = 1.0f;
    }
}
