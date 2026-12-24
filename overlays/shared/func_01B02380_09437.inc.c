/* One function shared by containers 09437, 09494: the includer defines SHARED_FN and SHARED_S*, the overlay symbols it uses, and declares the types and externs. */
void SHARED_FN(void)
{
    float pos[4];
    u8 *base = g_scene_work;
    Ctx21B0 *ctx;
    int i;

    SHARED_S1(0, pos, 4);
    ctx = (Ctx21B0 *)(base + 0x11D0);
    for (i = 0; i < 8; i++, ctx++) {
        SHARED_S2(g_particle_mgr, ctx, (op_random(0.2f) + 1.0f) * 0.02f, 6, g_combo_slash_frames[i] - 0xC3, 0, effect_apply_damage_all);
        copy_vec(ctx->pos, pos);
        ctx->rot[0] = op_random(3.1415927410125732f);
        ctx->rot[1] = op_random(3.1415927410125732f);
        ctx->rot[2] = op_random(3.1415927410125732f);
        ctx->pos[0] += op_random(2.0f);
        ctx->pos[1] += op_random(2.0f);
        ctx->pos[2] += op_random(2.0f);
    }
}
