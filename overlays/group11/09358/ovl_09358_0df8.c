/* 09358 trigger callback helper (36 B). */

typedef struct {
    unsigned char pad00[0xD0];
    float fD0;
    unsigned char padD4[0x4C];
    int w120;
} Ovl09358Ctx;

typedef struct {
    unsigned char b[0x10];
} OvlTblEntry;

extern OvlTblEntry g_ovl_tbl[];
extern void effect_target_get_bone_pos(int, int, void *, void *);

void convergence_attach_bone11_cb(Ovl09358Ctx *ctx)
{
    effect_target_get_bone_pos(-1, 11, &g_ovl_tbl[ctx->w120], &ctx->fD0);
}
