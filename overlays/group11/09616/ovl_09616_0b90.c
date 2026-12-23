/* 09616 sound/callback helper (56 B). */

typedef struct {
    unsigned char pad00[0x104];
    void *w104;
} Ovl09616Ctx;

extern unsigned char g_ovl_res[];
extern void effect_vibrate_stream_play(void *, int, int);

void mighty_guard_vibrate_cb(Ovl09616Ctx *ctx)
{
    effect_vibrate_stream_play(g_ovl_res, 0, 0);
    ctx->w104 = 0;
}
