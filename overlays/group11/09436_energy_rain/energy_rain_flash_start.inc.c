/* One function shared by containers 09436, 09493; the includer declares the types and externs. */
void energy_rain_flash_start(void)
{
    ColorTrack *flash = &g_scene_work->flash;

    flash->start[3] = 0x80;
    flash->start[2] = 0xFF;
    flash->start[1] = 0xFF;
    flash->start[0] = 0xFF;
    flash->end[0] = 0xFF;
    flash->end[1] = 0xFF;
    flash->end[2] = 0xFF;
    flash->end[3] = 0;
    flash->delay = 0x18;
    flash->blend = 0x48;
    flash->fix = 0;
    effect_color_flash_start(flash, 0x1E);
}
