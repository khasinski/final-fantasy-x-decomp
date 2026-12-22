/* tu_022 0x115e70-0x116cb8: low; ~Sg (config/tu_map.tsv) */
#include "common.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"
#include "ffx/globals.h"

void Sg_SetPlayer(Chr *v)
{
    D_0057F650 = v;
    D_0057F654 = 0;
    D_0057F658 = 0;
    D_0057F65C = 0;
    D_0057F660 = 0;
}

Chr *Sg_GetPlayer(void)
{
    return D_0057F650;
}

int Sg_GetPlayerPos(float *out)
{
    float x, y, z;

    if (D_0057F650 == 0) {
        return 1;
    }
    Ch_GetPos(D_0057F650, &x, &y, &z);
    out[0] = x;
    out[1] = y;
    out[2] = z;
    return 0;
}

void func_00115F10(void)
{
    D_003038E0 = (D_003038E0 + 1) & 1;
}

s32 func_00115F28(void)
{
    return D_003038E0;
}

void func_00115F38(int v)
{
    D_003038E4 = (D_003038E4 & ~1) | (v != 0);
}

s32 func_00115F60(void)
{
    return D_003038E4 & 0x1;
}

void func_00115F70(int v)
{
    D_003038E4 = (D_003038E4 & ~2) | (v ? 2 : 0);
}

s32 func_00115F98(void)
{
    return ((u8)D_003038E4 >> 1) & 1;
}

void func_00115FB0(void)
{
    D_003038E8 = (D_003038E8 + 1) & 1;
    if (ffx_debugmode) {
        if (D_003038E8) {
            func_2031678(0);
        } else {
            func_2031678(1);
        }
    }
}

s8 Sg_GetLRButtonMode(void)
{
    return D_0057F680;
}

void Sg_SetLRButtonMode(s32 v)
{
    D_0057F680 = v & 0x1;
}

void Sg_SetExecSpecialSpeed(s8 v)
{
    D_0057F682 = v;
}

s8 Sg_GetExecFrames(void)
{
    return D_003038EC;
}

void Sg_SetExecFrames(s32 v)
{
    if (v >= 100) {
        v = 99;
    }
    if (v < 0) {
        v = 0;
    }
    D_003038EC = v;
}

s8 Sg_GetExecStep(void)
{
    return D_0057F683;
}

s32 Sg_GetCurExecFrames(void)
{
    int a = Sg_GetExecStep();

    return (D_0057F681 ? D_0057F682 : D_003038EC) | a;
}

s32 Sg_GetIgnoreID(void)
{
    return D_00303904;
}

extern u8 D_003038FE;
extern u8 D_003038FF;
extern s32 D_00303900;

void Sg_ControlMain(void)
{
    s32 cur;
    s32 prev;

    D_003038F4 = TkGetControlerHist(0, 0, 0);
    D_003038FC = TkGetControlerAnalogHist(0, 0, 0, 0);
    D_003038FD = TkGetControlerAnalogHist(0, 0, 1, 0);
    D_003038FE = TkGetControlerAnalogHist(0, 0, 2, 0);
    D_003038FF = TkGetControlerAnalogHist(0, 0, 3, 0);
    cur = D_003038F4;
    prev = D_00303900;
    D_00303900 = cur;
    D_003038F8 = (cur ^ prev) & cur;
    Sg_ControlCamera();
    D_0057F683 = 0;
    D_00303904 = 0;
    if (ffx_debugmode == 0) {
        return;
    }
    if (Sg_GetLRButtonMode() != 0) {
        return;
    }
    if (D_003038F4 & 1) {
        D_0057F681 = 1;
    } else {
        D_0057F681 = 0;
    }
    if ((D_003038F4 & 8) != 0) {
        if ((D_003038F4 & 4) == 0) {
            goto check_neg; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        if ((D_003038F8 & 4) != 0) {
            D_003038EC++;
        }
    }
    if ((D_003038F4 & 4) != 0) {
        if ((D_003038F4 & 8) != 0) {
            if ((D_003038F8 & 8) != 0) {
                D_003038EC--;
            }
        } else {
            D_00303904 = 1;
        }
    }
check_neg:
    if (D_003038EC < 0) {
        D_003038EC = 0;
        D_0057F683 = 1;
    }
}

void Sg_PlayerSetSpeed(s32 a, float v)
{
    switch (a) {
    case 1:
        D_0057F688 = v;
        break;
    case 2:
        D_0057F68C = v;
        break;
    case 0x12:
        D_0057F690 = v;
        break;
    case 0x13:
        D_0057F694 = v;
        break;
    }
}

extern s8 D_0057F698;
extern float D_0057F69C;

static inline float player_direction_radians(float degrees)
{
    float radians = degrees * 3.141592f / 180.0f;

    while (radians > 3.141592f) {
        radians -= 3.141592f * 2.0f;
    }
    while (radians < -3.141592f) {
        radians += 3.141592f * 2.0f;
    }
    return radians;
}

void Sg_PlayerSetDirFix(int enabled, float degrees)
{
    D_0057F698 = enabled;
    D_0057F69C = player_direction_radians(degrees);
}

void Sg_CameraYawStore(void)
{
    D_0057F664 = Sg_CameraGetYaw();
    D_003038F0 = 0;
}

void Sg_PlayerSetDiving(s8 v)
{
    D_0057F6A0 = v;
}

void Sg_PlayerSetControlAngle(float degrees)
{
    float *out;
    float radians;

    D_0057F664 = Sg_CameraGetYaw();
    out = &D_003038F0;
    radians = player_direction_radians(degrees);
    *out = D_0057F670 + radians;
}

void Sg_PlayerInitAll(void)
{
    Sg_SetPlayer(0);
    Sg_PlayerSetDiving(1);
}

void Sg_PlayerInitDefault(void)
{
    Sg_PlayerInitAll();
    Sg_PlayerSetSpeed(1, 16.0f);
    Sg_PlayerSetSpeed(2, 34.0f);
    Sg_PlayerSetSpeed(0x12, 20.0f);
}

extern s32 D_0057F668;
extern s32 D_0057F66C;
extern float D_0057F674;
extern s32 D_0057F678;
extern s32 D_0057F67C;

float sqrtf(float);
double func_002E8C28(double y, double x);

#define FABS_M(x) ((x) < 0.0f ? -(x) : (x))

void Sg_ControlPlayer(void)
{
    float unused[16];
    float fx;
    float fy;
    float len;
    s32 ay;
    s32 pad;
    Chr *player;
    s32 moving;

    fy = D_003038FE;
    ay = D_003038FF;
    if (fy < 168.0f && fy > 88.0f) {
        fy = 128.0f;
    }
    if (ay < 168 && ay > 88) {
        ay = 128;
    }
    D_0057F678 = (s32)fy;
    D_0057F67C = ay;
    pad = D_003038F4;
    player = D_0057F650;
    if (player == 0) {
        return;
    }
    Ch_EnRotHokan(player, 1);
    if (pad & 0xF000) {
        if (pad & 0x1000) {
            D_0057F654 += 0x20;
            if (D_0057F654 > 0x100) {
                D_0057F654 = 0x100;
            }
        } else {
            D_0057F654 -= 0x20;
            if (D_0057F654 < 0) {
                D_0057F654 = 0;
            }
        }
        if (pad & 0x4000) {
            D_0057F658 += 0x20;
            if (D_0057F658 > 0x100) {
                D_0057F658 = 0x100;
            }
        } else {
            D_0057F658 -= 0x20;
            if (D_0057F658 < 0) {
                D_0057F658 = 0;
            }
        }
        if (pad & 0x2000) {
            D_0057F65C += 0x20;
            if (D_0057F65C > 0x100) {
                D_0057F65C = 0x100;
            }
        } else {
            D_0057F65C -= 0x20;
            if (D_0057F65C < 0) {
                D_0057F65C = 0;
            }
        }
        if (pad & 0x8000) {
            D_0057F660 += 0x20;
            if (D_0057F660 > 0x100) {
                D_0057F660 = 0x100;
            }
        } else {
            D_0057F660 -= 0x20;
            if (D_0057F660 < 0) {
                D_0057F660 = 0;
            }
        }
    } else {
        fx = (D_0057F67C - 0x80) * 2;
        fy = (0x80 - D_0057F678) * 2;
        if (fx < 96.0f && fx > -96.0f) {
            fx = 0.0f;
        }
        if (fy < 96.0f && fy > -96.0f) {
            fy = 0.0f;
        }
        if (fx < 0.0f) {
            D_0057F654 += 0x20;
            if (D_0057F654 > FABS_M(fx)) {
                D_0057F654 = FABS_M(fx);
            }
        } else {
            D_0057F654 -= 0x20;
            if (D_0057F654 < 0) {
                D_0057F654 = 0;
            }
        }
        if (fx > 0.0f) {
            D_0057F658 += 0x20;
            if (D_0057F658 > fx) {
                D_0057F658 = fx;
            }
        } else {
            D_0057F658 -= 0x20;
            if (D_0057F658 < 0) {
                D_0057F658 = 0;
            }
        }
        if (fy < 0.0f) {
            D_0057F65C += 0x20;
            if (D_0057F65C > FABS_M(fy)) {
                D_0057F65C = FABS_M(fy);
            }
        } else {
            D_0057F65C -= 0x20;
            if (D_0057F65C < 0) {
                D_0057F65C = 0;
            }
        }
        if (fy > 0.0f) {
            D_0057F660 += 0x20;
            if (D_0057F660 > fy) {
                D_0057F660 = fy;
            }
        } else {
            D_0057F660 -= 0x20;
            if (D_0057F660 < 0) {
                D_0057F660 = 0;
            }
        }
    }
    fy = D_0057F65C - D_0057F660;
    fx = D_0057F654 - D_0057F658;
    len = 0.0f;
    moving = 0;
    if (fy != len || fx != len) {
        moving = 1;
    }
    if (moving) {
        len = sqrtf(fx * fx + fy * fy);
        if (len > 256.0f) {
            len = 256.0f;
        }
        if (len < 48.0f) {
            len = 0.0f;
        }
    }
    if (Ch_GetMotionType(player) == 2 && (pad & 0x40) && D_0057F6A0 != 0) {
        if (Ch_GetGrav(player) < 2.0) {
            Ch_AddGrav(player, 0.2f);
        }
    }
    {
        register float fzero __asm__("$f23");
        D_0057F670 = func_002E8C28(fy, ({
            double _b;
            _b = (double)fx;
            __asm__("" :  : "m"(D_0057F664));
            fzero = 0.0f;
            __asm__ volatile("" : "+f"(fzero));
            _b;
        }));
        {
            register s32 c3 __asm__("$4") = 3;
            if (D_003038E4 == c3) {
            D_0057F670 = func_002E8C28(fy, fx);
            D_0057F668 = pad & 0xF000;
            if (D_0057F668 != 0) {
                if (D_0057F668 != D_0057F66C) {
                    D_0057F664 = Sg_CameraGetYaw();
                    D_0057F66C = D_0057F668;
                }
            } else {
                if (moving) {
                    if (len != fzero) {
                        float thresh = 20.0f * 3.141592f / 180.0f;
                        float d;
                        __asm__("" : : "m"(D_003038F0) : "memory");
                        d = D_0057F670 - D_0057F674;
                        if (d < 0.0f) {
                            d = -d;
                            if (d > thresh) {
                                goto update_cam; /* DEBT(GOTO): preserve ee-gcc CFG */
                            }
                        } else {
                            if (!(d > thresh)) {
                                goto after_cam; /* DEBT(GOTO): preserve ee-gcc CFG */
                            }
                            goto update_cam; /* DEBT(GOTO): preserve ee-gcc CFG */
                        }
                    }
                } else {
                    __asm__("" : : "m"(D_0057F674));
                update_cam:
                    D_0057F664 = Sg_CameraGetYaw();
                    D_0057F674 = D_0057F670;
                    if (moving) {
                        D_003038F0 = 0;
                    }
                }
            }
        } else {
            D_0057F664 = Sg_CameraGetYaw();
            if (moving) {
                D_003038F0 = fzero;
            }
        }
        }
    }
after_cam:
    if (moving) {
        if (Ch_GetMotionType(player) == 2) {
            Ch_SetSp(player, (D_0057F690 * len) / 256.0);
        } else {
            u8 *base = (u8 *)&D_0057F688;
            s32 off = 4;
            if (pad & 0x40) {
                off = 0;
            }
            Ch_SetSp(player, (*(float *)(off + base) * len) / 256.0);
        }
        {
            float ang = D_0057F670 - D_003038F0;
            ang -= (D_0057F698 ? D_0057F69C : D_0057F664);
            Ch_SetDir(player, -ang);
        }
    } else {
        D_003038F0 = 0.0f;
        Ch_SetSp(player, D_003038F0);
    }
}
