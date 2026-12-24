#ifndef FFX_GS_PSM_H
#define FFX_GS_PSM_H

/* GS pixel storage modes (libgraph names, see the SCE_GS_PSM* strings at 0x56CA78) */
#define SCE_GS_PSMCT32  0x00
#define SCE_GS_PSMCT24  0x01
#define SCE_GS_PSMCT16  0x02
#define SCE_GS_PSMCT16S 0x0A
#define SCE_GS_PSMT8    0x13
#define SCE_GS_PSMT4    0x14
#define SCE_GS_PSMT8H   0x1B
#define SCE_GS_PSMT4HL  0x24
#define SCE_GS_PSMT4HH  0x2C
#define SCE_GS_PSMZ24   0x31

#endif /* FFX_GS_PSM_H */
