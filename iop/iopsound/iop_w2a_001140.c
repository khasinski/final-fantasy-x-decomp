#include "iopsound.h"

#include "types/Track.h"

typedef struct Seq {
    u8 pad000[0x384];
    u32 unk384;         /* 0x384 */
    u8 pad388[0x04];
    s8 unk38c;          /* 0x38c */
    u8 pad38d[3];
} Seq;

typedef struct Voice {
    Track *trk;         /* 0x00 */
    u8 pad04[0x6c];
    s16 env;            /* 0x70 */
    u8 pad72[2];
} Voice; /* size 0x74 = 116 */

extern Voice *D_0192F0;
extern Seq *D_019374;

Voice *func_001140(Track *trk) {
    Voice *best = NULL;
    Voice *v;

    if (trk->flags26 & 0x11) {
        if ((trk->flags26 & 1) || D_0192F0[trk->voice_idx].trk == NULL || D_0192F0[trk->voice_idx].trk == trk) {
            v = &D_0192F0[trk->voice_idx];
        } else {
            v = NULL;
        }
    } else {
        u32 min_env;

        if (trk->flags26 & 0x20) {
            v = D_0192F0;
        } else {
            v = &D_0192F0[D_019374->unk38c];
        }
        min_env = 0x7fff;
        do {
            if (v->env <= 0) {
                break;
            }
            if ((u32)v->env < min_env) {
                best = v;
                min_env = v->env;
            }
            v++;
        } while (v < D_0192F0 + 48);
        if (v == D_0192F0 + 48) {
#if IOP_SOUND_VERSION != 0x136
            D_019374->unk384 |= 2;
#endif
            if (min_env != 0x7fff) {
                v = best;
            } else {
                v = NULL;
            }
        }
    }
    if (v != NULL) {
        v->env = 0x7fff;
    }
    return v;
}
