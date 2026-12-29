#include "shared/motion/motion_sequence.h"
#include "shared/particle/effect_particle_api.h"

int effect_target_get_chr_id(int id);
void *effect_target_get_handle(int id);
void effect_target_make_scale_mtx(int id, P8Mtx *m);
struct Chr *effect_chr_get_handle(int slot);

P8Mtx *Sg_GetLightDirMatrix(void);
struct Chr;
void *Ch_GetRootLightMatrix(struct Chr *chr, void *src);
void Sg_LightGetColor(int i, P8Vec *v);
int Ch_TextureSetImageBase(void *chr, int a, int b);
int Ch_TextureSetClutBase(void *chr, int a, int b);
void sceVu0LightColorMatrix(P8Mtx *out, P8Vec *a, P8Vec *b, P8Vec *c, P8Vec *d);

void effect_target_make_scale_rot_mtx(int id, P8Mtx *m, float *rot)
{
    effect_target_make_scale_mtx(id, m);
    sceVu0RotMatrixZ(m, m, rot[2]);
    sceVu0RotMatrixX(m, m, rot[0]);
    sceVu0RotMatrixY(m, m, rot[1]);
}

void effect_target_get_root_light_mtx(int id, void *v)
{
    Ch_GetRootLightMatrix(effect_target_get_handle(id), v);
}

void effect_get_light_dir_mtx(P8Mtx *dst)
{
    sceVu0CopyMatrix(dst, Sg_GetLightDirMatrix());
}

void effect_get_light_color_mtx(P8Mtx *out)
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

void effect_target_set_texture_base(int id, int image, int clut)
{
    void *chr = effect_target_get_handle(id);

    Ch_TextureSetImageBase(chr, -1, image);
    Ch_TextureSetClutBase(chr, -1, clut);
}

void effect_motion_seq_init(int id, P8Motion *motion, const P8MotCmd *cmds)
{
    motion->cmds = cmds;
    motion->id = id;
    motion->slot = effect_target_get_chr_id(id);
    motion->handle = (sptr)effect_chr_get_handle(motion->slot);
    motion->pc = -1;
    motion->done = 0;
    motion->wait = 1;
    motion->timer = 0;
    if (g_targets.mode == 0) {
        motion->kind = 0;
    } else {
        motion->kind = 1;
    }
}

void effect_motion_seq_init_sys(int id, P8Motion *motion, const P8MotCmd *cmds)
{
    effect_motion_seq_init(-1, motion, cmds);
    motion->kind = 2;
    motion->handle = (sptr)effect_target_get_handle(id);
}
