#include "oef_overlay.h"
#include "vu0.h"

extern int D_01B00580;
extern u8 D_01B00040[];
extern float D_01B00590[];
extern float D_01B005D0[];
extern int D_01B00610;
extern float D_01B00620[];
extern float D_01B05720[];
extern float D_01B05760[];
extern float D_01B057A0[];
extern int D_01B057E0;
extern OefPartObj D_01B057F0;
extern OefPartObj D_01B05870;
extern OefPartObj D_01B058F0[8];
extern OefPartObj D_01B05CF0;
extern OefPartObj D_01B05D70;
extern OefPartObj D_01B05DF0;
extern OefPartObj D_01B05E70;
extern OefPartObj D_01B05EF0;
extern OefPartObj D_01B05F70;
extern OefPartObj D_01B05FF0;
extern OefPartObj D_01B06070;
extern OefPartObj D_01B060F0;
extern OefPartObj D_01B06170;
extern OefPartObj D_01B061F0;
extern OefHeapMgr D_01B06270;
extern int D_01B0629C;
extern void *D_01B062A0;
extern int D_01B062A4;
extern int D_01B062A8;
extern int D_01B062AC;
extern int D_01B062B0;
extern int D_01B062B4;
extern int D_01B062B8;
extern int D_01B062BC;
extern int D_01B062C0;
extern int D_01B062C4;
extern int D_01B062CC;
extern int D_01B062D0;
extern int D_01B062D4;
extern int D_01B062D8;
extern int D_01B062DC;
extern int D_01B062E0;
extern int D_01B062E4;
extern int D_01B062E8;
extern int D_01B062EC;
extern int D_01B062F0;
extern int D_01B062F8;
extern int D_01B062FC;
extern OefHeapCfg D_01B06360;
extern u8 D_01B650F0[];
extern u8 D_01BE54F0[];

void _pppAllFreePObject(void *part);
void yiRenderEnable(int flags);
void yiRenderDisable(int flags);
void op_spline_xyz_table(float *curve, float *points, int count);
/* DEBT(ORDER): t travels in $f12 wherever it sits in the list; declaring it second gives
   the original argument evaluation order (mov.s before the pointer setup). */
void op_spline_xyz(float *out, float t, float *points, float *curve, int count);
void func_01B02DB8(void *model, int count, float bias, float scale);
void func_01B02FD0(void);
void func_01B033A8(OefPartObj *o, int id, float x, float y, float z, float rx, float ry, float rz,
                   float sx, float sy, float sz);
void func_01B034B8(OefPartObj *o);
void func_01B03550(OefPartObj *o);
void func_01B035D0(float (*dst)[4], float *dir);

/* Tier 1.5: row.xyz *= s, one straight-line VU0 block (scales one matrix row in place). */
static inline void scale_row(float *row, float s)
{
    __asm__ volatile("qmtc2 %1, $vf9\n\t"
                     "lqc2 $vf10, 0(%0)\n\t"
                     "vmulx.xyz $vf10, $vf10, $vf9x\n\t"
                     "sqc2 $vf10, 0(%0)"
                     : : "r"(row), "r"(s) : "memory");
}

int func_01B036B8(void)
{
    float a0[4];
    float a1[4];
    float a2[4];
    float b0[4];
    float b1[4];
    float b2[4];
    int i;

    if (D_01B00580 == 0) {
        return 0;
    }
    if (D_01B0629C == 0) {
        _pppInitData(&D_01B06360, D_01B00040);
        pppInitEnv(&D_01B06270, &D_01B06360, D_01B650F0, 0x80000);
    }
    if (Sg_GetCurExecFrames() == 0) {
        D_006A3BC4 = 1;
    } else {
        D_006A3BC4 = 0;
    }
    func_001AACA0(D_006A3A70);
    func_001A9EE0(D_006A3970);
    D_006A3BCC = D_01BE54F0;

    if (func_0014AA50(10) != 0) {
        if (D_01B062F8 == 0) {
            yiRenderDisable(0x400);
            D_006A3924 = &D_01B06270;
            _pppAllFreePObject(&D_01B061F0);
            func_01B033A8(&D_01B06170, 5, -163.646606f, 248.576172f, -70.3990021f, 0.0f, -16384.0f, 0.0f,
                          0.5f, 0.5f, 0.5f);
            D_01B062F8 = 1;
        }
        if (D_01B062CC >= 90) {
            func_01B034B8(&D_01B06170);
        }
        if (D_006A3BC4 == 0) {
            D_01B062CC++;
        }
    } else if (func_0014AA50(11) != 0) {
        if (D_01B062FC == 0) {
            D_006A3924 = &D_01B06270;
            _pppAllFreePObject(&D_01B06070);
            D_006A3924 = &D_01B06270;
            _pppAllFreePObject(&D_01B060F0);
            func_01B033A8(&D_01B061F0, 12, -52.1817017f, 1.5f, -10.3865128f, 0.0f, -15872.0f, 0.0f,
                          0.0240000002f, 0.0240000002f, 0.0240000002f);
            D_01B062FC = 1;
        }
        func_01B034B8(&D_01B061F0);
        if (D_006A3BC4 == 0) {
            D_01B062D0++;
        }
    } else if (func_0014AA50(8) != 0) {
    } else if (func_0014AA50(7) != 0) {
        if (D_01B062F0 == 0) {
            D_006A3924 = &D_01B06270;
            _pppAllFreePObject(&D_01B05E70);
            D_006A3924 = &D_01B06270;
            _pppAllFreePObject(&D_01B05EF0);
            D_006A3924 = &D_01B06270;
            _pppAllFreePObject(&D_01B05F70);
            D_006A3924 = &D_01B06270;
            _pppAllFreePObject(&D_01B05FF0);
            func_01B033A8(&D_01B06070, 10, -13.9147501f, -4.41632414f, -72.7475128f, 0.0f, -19456.0f, 0.0f,
                          0.159998f, 0.159998f, 0.159998f);
            func_01B033A8(&D_01B060F0, 11, -50.0f, -1.5f, -42.0f, 0.0f, -16384.0f, 0.0f,
                          0.0299999993f, 0.0299999993f, 0.0299999993f);
            D_01B062F0 = 1;
        }
        func_01B034B8(&D_01B06070);
        func_01B034B8(&D_01B060F0);
        if (D_006A3BC4 == 0) {
            func_01B02DB8(D_01B062A0, 3, -0.5f, 2.0f);
        }
        func_01B02FD0();
        if (D_006A3BC4 == 0) {
            D_01B062C4++;
        }
    } else if (func_0014AA50(6) != 0) {
        if (D_01B062EC == 0) {
            D_006A3924 = &D_01B06270;
            _pppAllFreePObject(&D_01B05DF0);
            func_01B033A8(&D_01B05E70, 7, -37.0f, -0.5f, -70.0f, 0.0f, -16384.0f, 0.0f,
                          0.0399999991f, 0.0399999991f, 0.0399999991f);
            func_01B033A8(&D_01B05F70, 8, 2.0f, 8.0f, 15.0f, 0.0f, -36352.0f, 0.0f, 0.1f, 0.1f, 0.1f);
            func_01B033A8(&D_01B05FF0, 9, 2.40012407f, -2.5038631f, 24.7822456f, 0.0f, -1536.0f, 0.0f,
                          0.1f, 0.1f, 0.1f);
            D_01B062EC = 1;
        }
        if (D_01B062C0 < 34) {
            OefPartObj *flash = &D_01B05E70;
            OefPartObj *glow = &D_01B05EF0;
            float f = D_01B062C0 / 34.0f;
            int fade;

            f = 1.0f - f * f;
            fade = f * 4096.0f;
            /* DEBT(TYPE): the s16 alpha at 0x76 sits inside OefPartObj.pad70. */
            *(s16 *)&glow->pad70[6] = fade;
            *(s16 *)&flash->pad70[6] = fade;
            Ch_OptposGet(D_01B062A0, 6, glow->position);
            glow->position[1] -= 0.5f;
            func_01B034B8(flash);
        }
        func_01B03550(&D_01B05F70);
        func_01B03550(&D_01B05FF0);
        if (D_006A3BC4 == 0) {
            func_01B02DB8(D_01B062A0, 8, -1.5f, 10.0f);
        }
        func_01B02FD0();
        if (D_006A3BC4 == 0) {
            D_01B062C0++;
        }
    } else if (func_0014AA50(5) != 0) {
        if (D_01B062E8 == 0) {
            D_006A3924 = &D_01B06270;
            _pppAllFreePObject(&D_01B05D70);
            func_01B033A8(&D_01B05DF0, 2, 0.0f, 0.0f, 0.0f, 0.0f, -16384.0f, 0.0f, 0.5f, 0.5f, 0.5f);
            D_01B062E8 = 1;
        }
        func_01B034B8(&D_01B05DF0);
        if (D_006A3BC4 == 0) {
            D_01B062BC++;
        }
    } else if (func_0014AA50(9) != 0) {
    } else if (func_0014AA50(4) != 0 && D_01B062B4 >= 48) {
        if (D_01B062E4 == 0) {
            {
                int k;

                for (k = 0; k < 8; k++) {
                    D_006A3924 = &D_01B06270;
                    _pppAllFreePObject(&D_01B058F0[k]);
                }
            }
            func_01B033A8(&D_01B05D70, 6, -30.4050217f, 18.0727482f, -247.125885f, 0.0f, 0.0f, 0.0f,
                          1.5f, 1.5f, 1.5f);
            D_01B062E4 = 1;
        }
        if (D_01B062B8 >= 25) {
            func_01B034B8(&D_01B05D70);
        }
        if (D_006A3BC4 == 0) {
            D_01B062B8++;
        }
    } else if (func_0014AA50(3) != 0) {
        OefPartObj *part;

        if (D_01B062E0 == 0) {
            {
                int k;

                for (k = 0; k < 8; k++) {
                    D_006A3924 = &D_01B06270;
                    _pppAllFreePObject(&D_01B058F0[k]);
                }
            }
            op_spline_xyz_table(D_01B05720, D_01B00590, 4);
            D_006A3924 = &D_01B06270;
            _pppStartPart(&D_01B05CF0, 0x1000, D_01B06360.pdt[14], 1);
            D_01B05CF0.enabled = 1;
            D_01B062E0 = 1;
            D_01B05CF0.scale[2] = 0.360000014f;
            D_01B05CF0.scale[1] = 0.360000014f;
            D_01B05CF0.scale[0] = 0.360000014f;
        }
        part = &D_01B05CF0;
        if (part->enabled != 0) {
            float t = D_01B062B4 / 48.0f;

            op_spline_xyz(a0, t, D_01B00590, D_01B05720, 4);
            op_spline_xyz(a1, t - 0.0199999996f, D_01B00590, D_01B05720, 4);
            func_002DD038(a2, a1, a0);
            func_01B035D0((float (*)[4])D_006A3930, a2);
            scale_row(((float (*)[4])D_006A3930)[0], part->scale[0]);
            scale_row(((float (*)[4])D_006A3930)[1], part->scale[1]);
            scale_row(((float (*)[4])D_006A3930)[2], part->scale[2]);
            ((float (*)[4])D_006A3930)[3][0] = a0[0];
            ((float (*)[4])D_006A3930)[3][1] = a0[1];
            ((float (*)[4])D_006A3930)[3][2] = a0[2];
            func_002DCE38(D_006A39B0, D_006A3970, D_006A3930);
            func_002DCE38(D_006A3AB0, D_006A3A70, D_006A39B0);
            D_006A3924 = &D_01B06270;
            if (_pppRunPart(part, 0x30) != 0) {
                part->enabled = 0;
            }
        }
        if (D_006A3BC4 == 0) {
            D_01B062B4++;
        }
    } else if (func_0014AA50(2) != 0 && D_01B062AC != 0) {
        int n;

        if (D_01B062DC == 0) {
            D_01B062DC = 1;
            op_spline_xyz_table(D_01B05760, D_01B005D0, 4);
            D_006A3924 = &D_01B06270;
            _pppAllFreePObject(&D_01B05870);
            {
                int k;

                for (k = 0; k < 8; k++) {
                    D_01B058F0[k].enabled = 0;
                }
            }
        }
        n = D_01B062B0 - 220;
        if (n >= 0) {
            if (n % 5 == 0) {
                float t = n / 50.0f;
                OefPartObj *p = &D_01B058F0[D_01B00610];

                if (p->enabled != 0) {
                    D_006A3924 = &D_01B06270;
                    _pppAllFreePObject(p);
                }
                op_spline_xyz(b0, t, D_01B005D0, D_01B05760, 4);
                func_01B033A8(p, 0, b0[0], b0[1], b0[2], 0.0f, 0.0f, 0.0f, 0.4f, 0.4f, 0.4f);
                if (++D_01B00610 >= 8) {
                    D_01B00610 = 0;
                }
            }
            for (i = 0; i < 8; i++) {
                if (D_01B058F0[i].enabled != 0) {
                    func_01B034B8(&D_01B058F0[i]);
                }
            }
        }
        if (D_006A3BC4 == 0) {
            D_01B062B0++;
        }
    } else if (func_0014AA50(1) != 0) {
        OefPartObj *part;

        if (D_01B062D8 == 0) {
            yiRenderEnable(0x400);
            D_006A3924 = &D_01B06270;
            _pppAllFreePObject(&D_01B057F0);
            D_01B062D8 = 1;
            op_spline_xyz_table(D_01B057A0, D_01B00620, 4);
            D_006A3924 = &D_01B06270;
            _pppStartPart(&D_01B05870, 0x1000, D_01B06360.pdt[14], 1);
            D_01B05870.enabled = 1;
            D_01B05870.scale[2] = 0.540000021f;
            D_01B05870.scale[1] = 0.540000021f;
            D_01B05870.scale[0] = 0.540000021f;
        }
        part = &D_01B05870;
        if (part->enabled != 0) {
            float t = D_01B062A8 * 0.0078125f;

            op_spline_xyz(b0, t, D_01B00620, D_01B057A0, 4);
            op_spline_xyz(b1, t - 0.0076923077f, D_01B00620, D_01B057A0, 4);
            func_002DD038(b2, b1, b0);
            func_01B035D0((float (*)[4])D_006A3930, b2);
            scale_row(((float (*)[4])D_006A3930)[0], part->scale[0]);
            scale_row(((float (*)[4])D_006A3930)[1], part->scale[1]);
            scale_row(((float (*)[4])D_006A3930)[2], part->scale[2]);
            ((float (*)[4])D_006A3930)[3][0] = b0[0];
            ((float (*)[4])D_006A3930)[3][1] = b0[1];
            ((float (*)[4])D_006A3930)[3][2] = b0[2];
            func_002DCE38(D_006A39B0, D_006A3970, D_006A3930);
            func_002DCE38(D_006A3AB0, D_006A3A70, D_006A39B0);
            D_006A3924 = &D_01B06270;
            if (_pppRunPart(part, 0x30) != 0) {
                part->enabled = 0;
            }
        }
        if (D_006A3BC4 == 0) {
            D_01B062A8++;
            if (func_0014AA50(2) != 0) {
                D_01B062AC = 1;
            }
        }
    } else if (func_0014AA50(0) != 0) {
        if (D_01B062D4 == 0) {
            func_01B033A8(&D_01B057F0, 1, -1811.23193f, 44.9242096f, -207.543579f, 0.0f, 0.0f, 0.0f,
                          0.899999976f, 0.899999976f, 0.899999976f);
            D_01B062D4 = 1;
        }
        if (D_01B062A4 >= 170) {
            func_01B034B8(&D_01B057F0);
        }
        if (D_006A3BC4 == 0) {
            D_01B062A4++;
        }
    }
    if (func_0014AA50(15) != 0) {
        MsEffectTerminate(D_01B057E0);
    }
    D_01B0629C++;
    return 0;
}
