/* tu_022 0x115e70-0x116cb8: low; ~Sg (config/tu_map.tsv) */
#include "common.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"
#include "ffx/globals.h"

void Sg_SetPlayer(Chr *v)
{
    g_SgPlayerChr = v;
    g_SgPlayerInputUp = 0;
    g_SgPlayerInputDown = 0;
    g_SgPlayerInputRight = 0;
    g_SgPlayerInputLeft = 0;
}

Chr *Sg_GetPlayer(void)
{
    return g_SgPlayerChr;
}

int Sg_GetPlayerPos(float *out)
{
    float x, y, z;

    if (g_SgPlayerChr == 0) {
        return 1;
    }
    Ch_GetPos(g_SgPlayerChr, &x, &y, &z);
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

void Sg_SetPlayerCameraFollowBit0(int v)
{
    g_SgPlayerCameraFollowFlags = (g_SgPlayerCameraFollowFlags & ~1) | (v != 0);
}

s32 Sg_GetPlayerCameraFollowBit0(void)
{
    return g_SgPlayerCameraFollowFlags & 0x1;
}

void Sg_SetPlayerCameraFollowBit1(int v)
{
    g_SgPlayerCameraFollowFlags = (g_SgPlayerCameraFollowFlags & ~2) | (v ? 2 : 0);
}

s32 Sg_GetPlayerCameraFollowBit1(void)
{
    return ((u8)g_SgPlayerCameraFollowFlags >> 1) & 1;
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
    return g_SgLRButtonMode;
}

void Sg_SetLRButtonMode(s32 v)
{
    g_SgLRButtonMode = v & 0x1;
}

void Sg_SetExecSpecialSpeed(s8 v)
{
    g_SgExecSpecialSpeed = v;
}

s8 Sg_GetExecFrames(void)
{
    return g_SgExecFrames;
}

void Sg_SetExecFrames(s32 v)
{
    if (v >= 100) {
        v = 99;
    }
    if (v < 0) {
        v = 0;
    }
    g_SgExecFrames = v;
}

s8 Sg_GetExecStep(void)
{
    return g_SgExecStep;
}

s32 Sg_GetCurExecFrames(void)
{
    int a = Sg_GetExecStep();

    return (g_SgExecSpecialEnable ? g_SgExecSpecialSpeed : g_SgExecFrames) | a;
}

s32 Sg_GetIgnoreID(void)
{
    return g_SgIgnoreID;
}

extern u8 g_SgPadLeftStickX;
extern u8 g_SgPadLeftStickY;
extern s32 g_SgPadHeldPrev;

void Sg_ControlMain(void)
{
    s32 cur;
    s32 prev;

    g_SgPadHeld = TkGetControlerHist(0, 0, 0);
    g_SgPadRightStickX = TkGetControlerAnalogHist(0, 0, 0, 0);
    g_SgPadRightStickY = TkGetControlerAnalogHist(0, 0, 1, 0);
    g_SgPadLeftStickX = TkGetControlerAnalogHist(0, 0, 2, 0);
    g_SgPadLeftStickY = TkGetControlerAnalogHist(0, 0, 3, 0);
    cur = g_SgPadHeld;
    prev = g_SgPadHeldPrev;
    g_SgPadHeldPrev = cur;
    g_SgPadPressed = (cur ^ prev) & cur;
    EE_PROTO(int (*)(void), Sg_ControlCamera)();
    g_SgExecStep = 0;
    g_SgIgnoreID = 0;
    if (ffx_debugmode == 0) {
        return;
    }
    if (Sg_GetLRButtonMode() != 0) {
        return;
    }
    if (g_SgPadHeld & 1) {
        g_SgExecSpecialEnable = 1;
    } else {
        g_SgExecSpecialEnable = 0;
    }
    if ((g_SgPadHeld & 8) != 0) {
        if ((g_SgPadHeld & 4) == 0) {
            goto check_neg; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        if ((g_SgPadPressed & 4) != 0) {
            g_SgExecFrames++;
        }
    }
    if ((g_SgPadHeld & 4) != 0) {
        if ((g_SgPadHeld & 8) != 0) {
            if ((g_SgPadPressed & 8) != 0) {
                g_SgExecFrames--;
            }
        } else {
            g_SgIgnoreID = 1;
        }
    }
check_neg:
    if (g_SgExecFrames < 0) {
        g_SgExecFrames = 0;
        g_SgExecStep = 1;
    }
}

void Sg_PlayerSetSpeed(s32 a, float v)
{
    switch (a) {
    case 1:
        g_SgPlayerSpeed1 = v;
        break;
    case 2:
        g_SgPlayerSpeed2 = v;
        break;
    case 0x12:
        g_SgPlayerSpeed12 = v;
        break;
    case 0x13:
        g_SgPlayerSpeed13 = v;
        break;
    }
}

extern s8 g_SgPlayerDirFixEnable;
extern float g_SgPlayerDirFixAngle;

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
    g_SgPlayerDirFixEnable = enabled;
    g_SgPlayerDirFixAngle = player_direction_radians(degrees);
}

void Sg_CameraYawStore(void)
{
    g_SgPlayerCameraYaw = Sg_CameraGetYaw();
    g_SgPlayerDirOffset = 0;
}

void Sg_PlayerSetDiving(s8 v)
{
    g_SgPlayerDiving = v;
}

void Sg_PlayerSetControlAngle(float degrees)
{
    float *out;
    float radians;

    g_SgPlayerCameraYaw = Sg_CameraGetYaw();
    out = &g_SgPlayerDirOffset;
    radians = player_direction_radians(degrees);
    *out = g_SgPlayerStickDir + radians;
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

extern s32 g_SgPlayerPadDir;
extern s32 g_SgPlayerPadDirPrev;
extern float g_SgPlayerStickDirPrev;
extern s32 g_SgPlayerStickRawX;
extern s32 g_SgPlayerStickRawY;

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

    fy = g_SgPadLeftStickX;
    ay = g_SgPadLeftStickY;
    if (fy < 168.0f && fy > 88.0f) {
        fy = 128.0f;
    }
    if (ay < 168 && ay > 88) {
        ay = 128;
    }
    g_SgPlayerStickRawX = (s32)fy;
    g_SgPlayerStickRawY = ay;
    pad = g_SgPadHeld;
    player = g_SgPlayerChr;
    if (player == 0) {
        return;
    }
    Ch_EnRotHokan(player, 1);
    if (pad & 0xF000) {
        if (pad & 0x1000) {
            g_SgPlayerInputUp += 0x20;
            if (g_SgPlayerInputUp > 0x100) {
                g_SgPlayerInputUp = 0x100;
            }
        } else {
            g_SgPlayerInputUp -= 0x20;
            if (g_SgPlayerInputUp < 0) {
                g_SgPlayerInputUp = 0;
            }
        }
        if (pad & 0x4000) {
            g_SgPlayerInputDown += 0x20;
            if (g_SgPlayerInputDown > 0x100) {
                g_SgPlayerInputDown = 0x100;
            }
        } else {
            g_SgPlayerInputDown -= 0x20;
            if (g_SgPlayerInputDown < 0) {
                g_SgPlayerInputDown = 0;
            }
        }
        if (pad & 0x2000) {
            g_SgPlayerInputRight += 0x20;
            if (g_SgPlayerInputRight > 0x100) {
                g_SgPlayerInputRight = 0x100;
            }
        } else {
            g_SgPlayerInputRight -= 0x20;
            if (g_SgPlayerInputRight < 0) {
                g_SgPlayerInputRight = 0;
            }
        }
        if (pad & 0x8000) {
            g_SgPlayerInputLeft += 0x20;
            if (g_SgPlayerInputLeft > 0x100) {
                g_SgPlayerInputLeft = 0x100;
            }
        } else {
            g_SgPlayerInputLeft -= 0x20;
            if (g_SgPlayerInputLeft < 0) {
                g_SgPlayerInputLeft = 0;
            }
        }
    } else {
        fx = (g_SgPlayerStickRawY - 0x80) * 2;
        fy = (0x80 - g_SgPlayerStickRawX) * 2;
        if (fx < 96.0f && fx > -96.0f) {
            fx = 0.0f;
        }
        if (fy < 96.0f && fy > -96.0f) {
            fy = 0.0f;
        }
        if (fx < 0.0f) {
            g_SgPlayerInputUp += 0x20;
            if (g_SgPlayerInputUp > FABS_M(fx)) {
                g_SgPlayerInputUp = FABS_M(fx);
            }
        } else {
            g_SgPlayerInputUp -= 0x20;
            if (g_SgPlayerInputUp < 0) {
                g_SgPlayerInputUp = 0;
            }
        }
        if (fx > 0.0f) {
            g_SgPlayerInputDown += 0x20;
            if (g_SgPlayerInputDown > fx) {
                g_SgPlayerInputDown = fx;
            }
        } else {
            g_SgPlayerInputDown -= 0x20;
            if (g_SgPlayerInputDown < 0) {
                g_SgPlayerInputDown = 0;
            }
        }
        if (fy < 0.0f) {
            g_SgPlayerInputRight += 0x20;
            if (g_SgPlayerInputRight > FABS_M(fy)) {
                g_SgPlayerInputRight = FABS_M(fy);
            }
        } else {
            g_SgPlayerInputRight -= 0x20;
            if (g_SgPlayerInputRight < 0) {
                g_SgPlayerInputRight = 0;
            }
        }
        if (fy > 0.0f) {
            g_SgPlayerInputLeft += 0x20;
            if (g_SgPlayerInputLeft > fy) {
                g_SgPlayerInputLeft = fy;
            }
        } else {
            g_SgPlayerInputLeft -= 0x20;
            if (g_SgPlayerInputLeft < 0) {
                g_SgPlayerInputLeft = 0;
            }
        }
    }
    fy = g_SgPlayerInputRight - g_SgPlayerInputLeft;
    fx = g_SgPlayerInputUp - g_SgPlayerInputDown;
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
    if (Ch_GetMotionType(player) == 2 && (pad & 0x40) && g_SgPlayerDiving != 0) {
        if (Ch_GetGrav(player) < 2.0) {
            Ch_AddGrav(player, 0.2f);
        }
    }
    {
        register float fzero __asm__("$f23");
        g_SgPlayerStickDir = func_002E8C28(fy, ({
            double _b;
            _b = (double)fx;
            __asm__("" :  : "m"(g_SgPlayerCameraYaw));
            fzero = 0.0f;
            __asm__ volatile("" : "+f"(fzero));
            _b;
        }));
        {
            register s32 c3 __asm__("$4") = 3;
            if (g_SgPlayerCameraFollowFlags == c3) {
            g_SgPlayerStickDir = func_002E8C28(fy, fx);
            g_SgPlayerPadDir = pad & 0xF000;
            if (g_SgPlayerPadDir != 0) {
                if (g_SgPlayerPadDir != g_SgPlayerPadDirPrev) {
                    g_SgPlayerCameraYaw = Sg_CameraGetYaw();
                    g_SgPlayerPadDirPrev = g_SgPlayerPadDir;
                }
            } else {
                if (moving) {
                    if (len != fzero) {
                        float thresh = 20.0f * 3.141592f / 180.0f;
                        float d;
                        __asm__("" : : "m"(g_SgPlayerDirOffset) : "memory");
                        d = g_SgPlayerStickDir - g_SgPlayerStickDirPrev;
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
                    __asm__("" : : "m"(g_SgPlayerStickDirPrev));
                update_cam:
                    g_SgPlayerCameraYaw = Sg_CameraGetYaw();
                    g_SgPlayerStickDirPrev = g_SgPlayerStickDir;
                    if (moving) {
                        g_SgPlayerDirOffset = 0;
                    }
                }
            }
        } else {
            g_SgPlayerCameraYaw = Sg_CameraGetYaw();
            if (moving) {
                g_SgPlayerDirOffset = fzero;
            }
        }
        }
    }
after_cam:
    if (moving) {
        if (Ch_GetMotionType(player) == 2) {
            Ch_SetSp(player, (g_SgPlayerSpeed12 * len) / 256.0);
        } else {
            u8 *base = (u8 *)&g_SgPlayerSpeed1;
            s32 off = 4;
            if (pad & 0x40) {
                off = 0;
            }
            Ch_SetSp(player, (*(float *)(off + base) * len) / 256.0);
        }
        {
            float ang = g_SgPlayerStickDir - g_SgPlayerDirOffset;
            ang -= (g_SgPlayerDirFixEnable ? g_SgPlayerDirFixAngle : g_SgPlayerCameraYaw);
            Ch_SetDir(player, -ang);
        }
    } else {
        g_SgPlayerDirOffset = 0.0f;
        Ch_SetSp(player, g_SgPlayerDirOffset);
    }
}
