/* 09318 context callback (96 B). */

typedef struct {
    char pad00[0xD0];
    float fD0;
    char padD4[0x30];
    void *w104;
} Ovl09318Ctx;

extern void effect_target_get_bone_pos(int, int, float *, float *);

void stone_gaze_attach_bone14_cb(Ovl09318Ctx *ctx)
{
    float v[4];

    v[0] = 300.0f;
    v[1] = 400.0f;
    v[2] = 0.0f;
    v[3] = 1.0f;
    effect_target_get_bone_pos(-1, 14, v, &ctx->fD0);
    ctx->w104 = 0;
}
