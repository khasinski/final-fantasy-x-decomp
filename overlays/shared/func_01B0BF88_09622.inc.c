/* One function shared by containers 09622, 09693: the includer declares the overlay's data. */
void power_wave_chr_glow_start(EgoFadeModel *w, EgoPairActor *actor, EgoStdMat *transform, void *buffer, s32 size) {
    ego_task_init((EgoTask *)w, power_wave_chr_glow_task, w);
    ego_task_push_back(&g_task_tag, (EgoTask *)w);

    ego_chr_ovr_init(&w->draw, &g_effect_root, actor, transform, op_oef2_a_get(g_effect_oef2, 2, 2));
    ego_chr_ovr_build_mdc(&w->draw, buffer, size, 0xF0000, 0xBB800, 2, g_SgPacketPtr, 1);

    w->target = actor;
    w->draw.red = 0x80;
    w->draw.green = 0x20;
    w->draw.blue = 0x80;
    w->draw.alpha = 0;
    w->speed0 = 0;
    w->state = 0;
}
