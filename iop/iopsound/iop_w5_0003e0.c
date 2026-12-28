#include "iopsound.h"

typedef struct {
    s32 val;
    s32 step;
    s32 count;
} Fade;

typedef struct {
    u32 f00;
    u8 pad04[0x126 - 0x04];
    s16 f126;
#if IOP_SOUND_VERSION != 0x136
    u8 pad128[0x12A - 0x128];
#endif
    s16 f12A;
    u8 pad12C[0x130 - 0x12C];
    s8 f130;
    u8 pad131[0x13C - 0x131];
} Track;

typedef struct {
    u8 pad00[0x10];
    u32 f10;
} Inst;

typedef struct {
    Track *trk;
    Inst *inst;
    u8 pad08[0x16 - 0x08];
    u8 f16;
    u8 pad17[0x50 - 0x17];
    s32 f50;
    s32 f54;
    u8 pad58[0x68 - 0x58];
    u32 f68;
    u8 pad6C[0x74 - 0x6C];
} Voice;

typedef struct {
    Track *tracks;
    u8 pad04[0x1C - 0x04];
    s32 f1C;
    s32 f20;
    s32 f24;
    u8 pad28[0x370 - 0x28];
    u32 f370;
    s32 f374;
    u8 pad378[0x38A - 0x378];
    s16 f38A;
    u8 pad38C;
    u8 f38D;
    u8 pad38E[0x390 - 0x38E];
} Seq;

typedef struct {
    u8 pad00[0x1C];
    u32 f1C;
    u8 pad20[0x50 - 0x20];
    s32 f50;
    s32 f54;
    s32 f58;
    s32 f5C;
    s32 f60;
    s32 f64;
    u8 pad68[0x70 - 0x68];
} StreamCh;

extern Fade D_122460;
extern Fade D_122450;
extern Fade D_122440;
extern Seq *D_01936C;
extern Voice *D_0192F0;
extern StreamCh *D_018754;
extern s32 D_06D2A8;

extern s32 func_008AC4(s32);
extern s32 func_0013E4(s32, s32, u32, s32);
extern s32 func_00C7A4(s32);
extern void func_00E0A4(StreamCh *);
extern void func_00EE60(void);

void func_0003E0(void) {
    Seq *seq = D_01936C;
    Voice *v;
    StreamCh *s;
    s32 id;
    u32 flags;

    {
        Fade *f = &D_122460;
        if (f->count != 0) {
            if (--f->count == 0) {
                if (seq[1].f374 >= 0) {
                    func_008AC4(seq[1].f374);
                }
            } else {
                Voice *v_end;
                v = D_0192F0;
                v_end = &v[48];
                f->val += f->step;
                do {
                    if (seq[0].tracks != NULL && v->trk >= seq[0].tracks && v->trk < &seq[0].tracks[seq[0].f38D]) {
                        v->f68 |= 2;
                    }
                    if (seq[1].tracks != NULL && v->trk >= seq[1].tracks && v->trk < &seq[1].tracks[seq[1].f38D]) {
                        v->f68 |= 2;
                    }
                    v++;
                } while (v < v_end);
            }
        }
    }

    {
        Fade *f = &D_122450;
        if (f->count != 0) {
            f->count--;
            f->val += f->step;
        }
    }

    {
        Fade *f = &D_122440;
        if (f->count != 0) {
            v = D_0192F0;
            f->count--;
            f->val += f->step;
            do {
                if ((v->f16 & 3) == 0) {
                    flags = func_0013E4(v->f54 + D_122440.val, v->trk->f12A + v->trk->f126, v->inst->f10, v->trk->f130);
                    v->f50 = flags;
                    v->f68 |= 1;
                }
                v++;
            } while (v < &D_0192F0[48]);
        }
    }

    do {
        if (seq->f38A != 0 && seq->f24 != 0) {
            Track *tr;
            Voice *v_end;
            seq->f24--;
            seq->f1C += seq->f20;
            v_end = &D_0192F0[48];
            tr = seq->tracks;
            do {
                if (tr->f00 != 0) {
                    v = D_0192F0;
                    do {
                        if (v->trk == tr) {
                            v->f68 |= 2;
                        }
                        v++;
                    } while (v < v_end);
                }
                tr++;
            } while (tr < &seq->tracks[seq->f38D]);
            if (seq->f370 & 0x10000) {
                if (seq->f24 == 0) {
                    if (seq->f374 >= 0) {
                        id = seq->f374;
                        flags = seq->f370;
                        func_008AC4(id);
                        if (!(flags & 0x20000)) {
                            func_00C7A4(id);
                        }
                    }
                }
            }
        }
        seq++;
    } while (seq < &D_01936C[2]);

    s = D_018754;
    do {
        if (s->f1C != 0) {
            id = 0;
            if (s->f58 != 0) {
                id = 1;
                s->f58--;
                s->f50 += s->f54;
            }
            if (s->f64 != 0) {
                id++;
                s->f64--;
                s->f5C += s->f60;
            }
            if (id != 0) {
                func_00E0A4(s);
            }
        }
        s++;
    } while (s < &D_018754[2]);

    if (D_06D2A8 != 0) {
        func_00EE60();
    }
}
