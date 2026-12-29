/* One function shared by containers 09436, 09493; the includer declares the types and externs. */
void energy_rain_flash_start(void)
{
    ColorTrack *v0 = &g_scene_work->ff0;

    v0->start[3] = 0x80;
    v0->start[2] = 0xFF;
    v0->start[1] = 0xFF;
    v0->start[0] = 0xFF;
    v0->end[0] = 0xFF;
    v0->end[1] = 0xFF;
    v0->end[2] = 0xFF;
    v0->end[3] = 0;
    v0->delay = 0x18;
    v0->blend = 0x48;
    v0->fix = 0;
    effect_color_flash_start(v0, 0x1E);
}
