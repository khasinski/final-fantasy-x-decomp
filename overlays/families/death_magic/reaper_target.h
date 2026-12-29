#ifndef FFX_REAPER_TARGET_H
#define FFX_REAPER_TARGET_H

/* One target of the reaper: the particle effect on it and the time until the result of the command is applied. */
typedef struct {
    int id;
    int damageFlag;             /* 0x04 bit 0 of MsGetDamageStatus */
    int framesLeft;             /* 0x08 REAPER_FRAMES when the target starts, 0 = done */
    int pad0C;
    float position[4];          /* 0x10 */
    u8 part[0x40];              /* 0x20 particle of the effect; its matrix is the next field */
    float partMatrix[16];       /* 0x60 */
} ReaperTarget;

enum {
    REAPER_FRAMES = 35,
    REAPER_HIT_FRAME = 20       /* the damage is applied and the next target starts */
};

#endif
