/* ATAD.IRX - transfer direction and timing registers of the Speed chip */
typedef unsigned short u16;

#define SPD_REG16(off) (*(volatile u16 *)(0xb0000000 + (off)))
#define SPD_R_XFR_CTRL   0x32
#define SPD_R_DBUF_STAT  0x38
#define SPD_R_IF_CTRL    0x64
#define SPD_R_PIO_MODE   0x70
#define SPD_R_MWDMA_MODE 0x72
#define SPD_R_UDMA_MODE  0x74

void ata_set_dir(int dir)
{
    SPD_REG16(SPD_R_DBUF_STAT) = 3;
    SPD_REG16(SPD_R_IF_CTRL) = (SPD_REG16(SPD_R_IF_CTRL) & 1) | (dir == 0 ? 0x4e : 0x4c);
    SPD_REG16(SPD_R_XFR_CTRL) = dir | 0x86;
}

void ata_pio_mode(int mode)
{
    switch (mode) {
    case 4:
        SPD_REG16(SPD_R_PIO_MODE) = 0x23;
        break;
    case 3:
        SPD_REG16(SPD_R_PIO_MODE) = 0x24;
        break;
    case 2:
        SPD_REG16(SPD_R_PIO_MODE) = 0x32;
        break;
    case 1:
        SPD_REG16(SPD_R_PIO_MODE) = 0x72;
        break;
    default:
        SPD_REG16(SPD_R_PIO_MODE) = 0x92;
        break;
    }
}

void ata_multiword_dma_mode(int mode)
{
    switch (mode) {
    case 2:
        SPD_REG16(SPD_R_MWDMA_MODE) = 0x24;
        break;
    case 1:
        SPD_REG16(SPD_R_MWDMA_MODE) = 0x45;
        break;
    default:
        SPD_REG16(SPD_R_MWDMA_MODE) = 0xff;
        break;
    }
    SPD_REG16(SPD_R_IF_CTRL) = (SPD_REG16(SPD_R_IF_CTRL) & 0xfffe) | 0x48;
}

void ata_ultra_dma_mode(int mode)
{
    switch (mode) {
    case 4:
        SPD_REG16(SPD_R_UDMA_MODE) = 0x61;
        break;
    case 3:
        SPD_REG16(SPD_R_UDMA_MODE) = 0x62;
        break;
    case 2:
        SPD_REG16(SPD_R_UDMA_MODE) = 0x63;
        break;
    case 1:
        SPD_REG16(SPD_R_UDMA_MODE) = 0x85;
        break;
    default:
        SPD_REG16(SPD_R_UDMA_MODE) = 0xa7;
        break;
    }
    SPD_REG16(SPD_R_IF_CTRL) |= 0x49;
}
