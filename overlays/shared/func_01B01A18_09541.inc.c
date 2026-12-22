/* One function shared by containers 09541, 09734: the includer defines SHARED_FN and SHARED_S*, the overlay symbols it uses, and declares the types and externs. */
void SHARED_FN(u32 x0, u32 y0, u32 z0, u32 x1, u32 y1, u32 z1, u64 rgba)
{
    DbgPkt *pkt;

    SHARED_S1 ^= 1;
    pkt = SHARED_S2[SHARED_S1];
    pkt->dma = (u_long128)0x70000008ULL;
    pkt->q10 = 0x1000000000000002ULL;
    pkt->q18 = 0xEULL;
    pkt->q20 = rgba;
    pkt->q28 = 0x1ULL;
    pkt->q30 = 0x31000108ULL;
    pkt->q38 = 0x4EULL;
    pkt->q40 = 0x2000C00000000001ULL;
    pkt->q48 = 0x55ULL;
    pkt->w50 = x0;
    pkt->w54 = y0;
    pkt->w58 = z0;
    pkt->w5c = 0;
    pkt->w60 = x1;
    pkt->w64 = y1;
    pkt->w68 = z1;
    pkt->w6c = 0;
    pkt->q70 = 0x1000000000008001ULL;
    pkt->q78 = 0xEULL;
    pkt->q80 = g_GsEnvInitPacket[6];
    pkt->q88 = g_GsEnvInitPacket[7];
    SHARED_S3(pkt);
}
