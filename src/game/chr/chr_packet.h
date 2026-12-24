#ifndef FFX_CHR_PACKET_H
#define FFX_CHR_PACKET_H

#include "ffx/atel_chr_cmd.h"
#include "ffx/chr_gs_packet.h"

/* One matrix row or vector: computed as floats, copied into a packet as a quadword. */
typedef union QwVec4 {
    float f[4];
    u64 d[2];
    u_long128 q;
} QwVec4;

/* The first word of a GIF tag alone: Ch_CreateVu1Packet edits it as one 64-bit value. */
typedef struct {
    u64 NLOOP : 15;
    u64 EOP : 1;
    u64 pad16 : 16;
    u64 id : 14;
    u64 PRE : 1;
    u64 PRIM : 11;
    u64 FLG : 2;
    u64 NREG : 4;
} GifTagLow;

/* A character packet advances one quadword per DMA tag or payload slot. */
typedef union {
    ChrDmaTag dma;
    V0GifTag gif;
    GifTagLow gifLow;
    u_long128 q;
    u64 d[2];
    u32 w[4];
    float f[4];
} QwPkt;

/* The matrices of the part that is drawn: Ch_DrawSetPacketParams calculates, Ch_CreateVu1Packet copies them. */
extern QwVec4 g_ChrPacketLocalLightMatrix[4];
extern QwVec4 g_ChrPacketLocalScreenMatrix[4];
extern QwVec4 g_ChrPacketLocalClipMatrix[4];
extern QwVec4 g_ChrPacketShadowClipMatrix[4];
extern QwVec4 g_ChrPacketShadowScreenMatrix[4];

QwPkt *Ch_CreateVu1Packet(ChrEnt *arg);
QwPkt *Ch_PacketAppendFlush(QwPkt *pkt);
QwPkt *Ch_TextureUploadPktWrite(QwPkt *pkt, ChrTextureUpload *t);
QwPkt *Ch_TextureSendSpecular(QwPkt *pkt);

#endif
