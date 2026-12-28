#include "iopsound.h"

#include "types/Seq.h"

#include "types/Track.h"

#include "types/VoiceInst.h"

typedef struct Voice {
    Track *trk;         /* 0x00 */
    VoiceInst *inst;    /* 0x04 */
    u8 pad08[0x0E];
    u8 unk16;           /* 0x16 */
    u8 pad17[0x39];
    s32 unk50;          /* 0x50 */
    s32 unk54;          /* 0x54 */
    u8 pad58[0x10];
    u32 flags68;        /* 0x68 */
    u8 pad6C[0x08];
} Voice; /* size 0x74 = 116 */

extern Voice *D_0192F0;
extern s32 D_122440;

extern s32 func_0013E4(s32, s32, s32, s32);

void func_005190(Seq *seq, s32 a1, Track *trk) {
    trk->unk12A = *trk->ptr++ << 8;
}

void func_0051B0(Seq *seq, s32 a1, Track *trk) {
    s8 b = *trk->ptr++;
    trk->unk12A += b << 8;
}

#if IOP_SOUND_VERSION == 0x136
void func_0052B0(void *seq, void *q, Track *trk) {
    s32 pitch = trk->ptr[0] + (trk->ptr[1] << 7);
    Voice *v;
    pitch -= 8192;
    pitch *= trk->unk133;
    pitch >>= 5;
    trk->unk126 = pitch;
    trk->ptr += 2;
    v = D_0192F0;
#else
void func_0051DC(Track *trk, s32 pitch) {
    Voice *v = D_0192F0;
#endif

    do {
        if (v->trk == trk) {
            s32 base;
            if ((v->unk16 & 3) != 0) {
                base = v->unk54 + trk->pitch;
            } else {
                base = v->unk54 + D_122440;
            }
            v->unk50 = func_0013E4(base, trk->unk12A + pitch, v->inst->unk10, trk->unk130);
            v->flags68 |= 1;
        }
    } while (++v < D_0192F0 + 48);
}
