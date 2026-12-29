/* Draws a line between two points of the GS plane, in sixteenths. One function of 09541 and 09734; the includer defines DEBUG_LINE_FN and includes debug_line_packet.h. */
void DEBUG_LINE_FN(u32 x0, u32 y0, u32 z0, u32 x1, u32 y1, u32 z1, u64 rgba)
{
    DebugLinePacket *packet;
    const GsEnvPacket *env = &g_GsEnvInitPacket;

    g_debug_line_pkt_index ^= 1;
    packet = g_debug_line_pkts[g_debug_line_pkt_index];
    packet->dmaTag = (u_long128)0x70000008ULL;
    packet->setup.tag = SCE_GIF_SET_TAG(2, 0, 0, 0, 0, 1);
    packet->setup.registers = 0xE; /* address and data */
    packet->color.value = rgba;
    packet->color.address = GS_REG_RGBAQ;
    packet->zbuf.value = SCE_GS_SET_ZBUF(0x108, SCE_GS_PSMZ24, 0);
    packet->zbuf.address = GS_REG_ZBUF_1;
    packet->line.tag = SCE_GIF_SET_TAG(1, 0, 1, 1, 0, 2); /* a line, point and point */
    packet->line.registers = 0x55;
    packet->from.x = x0;
    packet->from.y = y0;
    packet->from.z = z0;
    packet->from.w = 0;
    packet->to.x = x1;
    packet->to.y = y1;
    packet->to.z = z1;
    packet->to.w = 0;
    packet->restore.tag = SCE_GIF_SET_TAG(1, 1, 0, 0, 0, 1);
    packet->restore.registers = 0xE;
    packet->sceneZbuf.value = gsEnvData(&env->zbuf);
    packet->sceneZbuf.address = gsEnvRegister(&env->zbuf);
    effect_gif_dma_send_scratchpad(packet);
}
