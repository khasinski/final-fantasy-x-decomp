#include "p8_motion.h"
#include "p8_overlay.h"

int func_01B01598(int id);
void *func_01B01630(int id);
void func_01B02F08(int id, P8Mtx *m);
void *func_01B03AD0(int slot);

P8Mtx *Sg_GetLightDirMatrix(void);
struct Chr;
void *Ch_GetRootLightMatrix(struct Chr *chr, void *src);
void Sg_LightGetColor(int i, P8Vec *v);
int Ch_TextureSetImageBase(void *chr, int a, int b);
int Ch_TextureSetClutBase(void *chr, int a, int b);
void sceVu0LightColorMatrix(P8Mtx *out, P8Vec *a, P8Vec *b, P8Vec *c, P8Vec *d);

void func_01B02FD8(int id, P8Mtx *m, float *rot)
{
    func_01B02F08(id, m);
    sceVu0RotMatrixZ(m, m, rot[2]);
    sceVu0RotMatrixX(m, m, rot[0]);
    sceVu0RotMatrixY(m, m, rot[1]);
}

void func_01B03038(int id, void *v)
{
    Ch_GetRootLightMatrix(func_01B01630(id), v);
}

void func_01B03068(P8Mtx *dst)
{
    sceVu0CopyMatrix(dst, Sg_GetLightDirMatrix());
}

void func_01B03098(P8Mtx *out)
{
    P8Mtx m;

    Sg_LightGetColor(0, &m.r[0]);
    Sg_LightGetColor(1, &m.r[1]);
    Sg_LightGetColor(2, &m.r[2]);
    Sg_LightGetColor(3, &m.r[3]);
    sceVu0ScaleVectorXYZ(&m.r[0], &m.r[0], 2.0f);
    sceVu0ScaleVectorXYZ(&m.r[1], &m.r[1], 2.0f);
    sceVu0ScaleVectorXYZ(&m.r[2], &m.r[2], 2.0f);
    sceVu0ScaleVectorXYZ(&m.r[3], &m.r[3], 2.0f);
    sceVu0LightColorMatrix(out, &m.r[0], &m.r[1], &m.r[2], &m.r[3]);
}

void func_01B03178(int id, int image, int clut)
{
    void *chr = func_01B01630(id);

    Ch_TextureSetImageBase(chr, -1, image);
    Ch_TextureSetClutBase(chr, -1, clut);
}

void func_01B031D0(int id, P8Motion *r, const P8MotCmd *cmds)
{
    r->cmds = cmds;
    r->id = id;
    r->slot = func_01B01598(id);
    r->handle.chr = func_01B03AD0(r->slot);
    r->pc = -1;
    r->done = 0;
    r->wait = 1;
    r->timer = 0;
    if (D_01B005A0.mode == 0) {
        r->kind = 0;
    } else {
        r->kind = 1;
    }
}

void func_01B03240(int id, P8Motion *r, const P8MotCmd *cmds)
{
    func_01B031D0(-1, r, cmds);
    r->kind = 2;
    r->handle.chr = func_01B01630(id);
}
