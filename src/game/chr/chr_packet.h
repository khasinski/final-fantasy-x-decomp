#ifndef FFX_CHR_PACKET_H
#define FFX_CHR_PACKET_H

#include "ffx/atel_chr_cmd.h"

/* A character packet advances one quadword per DMA tag or payload slot. */
typedef union {
    ChrDmaTag dma;
    u_long128 q;
    u64 d[2];
    u32 w[4];
    float f[4];
} QwPkt;

struct ChrTextureUpload;
QwPkt *Ch_CreateVu1Packet(ChrEnt *arg);
QwPkt *Ch_PacketAppendFlush(QwPkt *pkt);
QwPkt *Ch_TextureUploadPktWrite(QwPkt *pkt, struct ChrTextureUpload *t);
QwPkt *Ch_TextureSendSpecular(QwPkt *pkt);

#endif
