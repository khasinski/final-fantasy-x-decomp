/* Draws the ball of Wakka away from his hand. The including file defines
 *   BLITZ_WEAPON_DRAW         the function
 *   BLITZ_WEAPON_DRAW_FLAGS   flags of the model request (0x200 is set under water) */
void BLITZ_WEAPON_DRAW(float *angles, float *position, s32 alpha) {
    OverlayDraw draw;
    float world[4][4];
    float screenWorld[4][4];
    float screen[4][4];
    float camera[4][4];
    float lightColors[4][4];
    float lightDirections[4][4];
    struct Chr *chr;
    float scale;

    draw.flags = BLITZ_WEAPON_DRAW_FLAGS;
    draw.packetStart = Sg_PacketGetPtr();
    draw.alphaMode = 0x44;
    draw.alpha = alpha;
    draw.alphaFix = 0x80;
    draw.red = 0x80;
    draw.green = 0x80;
    draw.blue = 0x80;
    draw.baseLevel = 0x80;
    draw.unused0A = 0;
    draw.textureOffset = 0;
    draw.paletteOffset = 0;
    draw.u = 0;
    draw.v = 0;
    draw.specularRed = 0;
    draw.specularGreen = 0;
    draw.specularBlue = 0;
    draw.specularAlpha = 0;
    draw.clearPacket = 0.0f;
    draw.clearPoints = 0.0f;
    draw.clear3C = 0.0f;
    draw.otIndex = 0;
    draw.depthBias = 0;
    draw.clear44 = 0.0f;
    draw.clear48 = 0.0f;
    draw.lightLevel = 0;

    chr = effect_caster_weapon_get_handle();
    sceVu0UnitMatrix(world);
    scale = Ch_GetDataScale(chr) * 0.001f;
    world[0][0] = world[1][1] = world[2][2] = scale;
    world[0][0] *= Ch_GetScaleX(chr);
    world[1][1] *= Ch_GetScaleY(chr);
    world[2][2] *= Ch_GetScaleZ(chr);

    mtx_rot_zxy(world, angles);
    MMI_COPY_VEC_A3(world[3], position);

    effect_copy_screen_camera_mtx(screen, camera);
    sceVu0MulMatrix(screenWorld, camera, world);
    sceVu0MulMatrix(screenWorld, screen, screenWorld);
    effect_get_light_color_mtx(lightColors);
    effect_get_light_dir_mtx(lightDirections);

    draw.matrix = screenWorld;
    draw.lightColors = lightColors;
    draw.lightPositions = lightDirections;
    draw.localMatrix = world;

    Ch_TextureSetImageBase(chr, -1, 0x3C00);
    Ch_TextureSetClutBase(chr, -1, 0x2EE0);
    Ch_TextureLoadImage(chr, -1);
    Ch_TextureLoadClut(chr, -1);
    op1_mdc_draw(g_weapon_mdc, mdcRequest(&draw), world, camera, screen);
    Ch_TextureSetImageBase(chr, -1, -1);
    Ch_TextureSetClutBase(chr, -1, -1);
}
