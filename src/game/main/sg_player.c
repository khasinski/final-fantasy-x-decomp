/* tu_022 0x115e70-0x116cb8: low; ~Sg (config/tu_map.tsv) */
/* Field control of the player character. Sg_ControlMain reads the pad once per main loop, and in debug mode lets it
 * change how many game steps run per picture. Sg_ControlPlayer, called for each step, turns the left stick or the
 * direction buttons into a speed and a direction relative to the camera for the character set with Sg_SetPlayer. The
 * small setters give scripts control over speed, fixed direction and diving. */
#include "common.h"
#include "vu0.h"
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

int Sg_SetLRButtonMode(s32 v)
{
    g_SgLRButtonMode = v & 0x1;
    NO_RESULT;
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
        if ((g_SgPadHeld & 4) != 0) {
            if ((g_SgPadPressed & 4) != 0) {
                g_SgExecFrames++;
            }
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

#ifdef FFX_TARGET_OPM
extern char g_SgPlayerAngleExpr[], g_SgPlayerCommonHeader[], g_SgPlayerAngleFmt[];
void Sg_AssertMsg(int flag, const char *expr, const char *file, int line, char *fmt, int pc, ...);
#endif

static inline float player_direction_radians(float degrees)
{
    float radians = degrees * 3.141592f / 180.0f;

#ifdef FFX_TARGET_OPM
    if (!(radians < 62.83184f && radians > -62.83184f)) {
        int ra;

        MIPS_STORE_RA_T7(&ra);
        Sg_AssertMsg(2, g_SgPlayerAngleExpr, g_SgPlayerCommonHeader, 119, g_SgPlayerAngleFmt, ra, radians);
        return radians;
    }
#endif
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

void Sg_PlayerSetDiving(int v)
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
double atan2(double y, double x);

#define FABS_M(x) ((x) < 0.0f ? -(x) : (x))

void Sg_ControlPlayer(void)
{
    float unused[16]; /* DEBT(PADDING): retail reserves 64 bytes on the stack that nothing uses */
    float fx;
    float fy;
    float len;
    float yaw;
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
    g_SgPlayerStickDir = atan2(fy, fx);
    /* DEBT(FAKE): yaw is not used. Retail holds 0.0f and the address of g_SgPlayerCameraYaw in saved registers from here on;
     * without this line both are made again at every use. */
    yaw = FABS_M(g_SgPlayerCameraYaw);
    if (g_SgPlayerCameraFollowFlags == 3) {
        g_SgPlayerStickDir = atan2(fy, fx);
        g_SgPlayerPadDir = pad & 0xF000;
        if (g_SgPlayerPadDir != 0) {
            if (g_SgPlayerPadDir != g_SgPlayerPadDirPrev) {
                g_SgPlayerCameraYaw = Sg_CameraGetYaw();
                g_SgPlayerPadDirPrev = g_SgPlayerPadDir;
            }
        } else if (!moving
                   || (len != 0.0f
                       && FABS_M(g_SgPlayerStickDir - g_SgPlayerStickDirPrev) > player_direction_radians(20.0f))) {
            g_SgPlayerCameraYaw = Sg_CameraGetYaw();
            g_SgPlayerStickDirPrev = g_SgPlayerStickDir;
            if (moving) {
                g_SgPlayerDirOffset = 0.0f;
            }
        }
    } else {
        g_SgPlayerCameraYaw = Sg_CameraGetYaw();
        if (moving) {
            g_SgPlayerDirOffset = 0.0f;
        }
    }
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

#ifndef FFX_PARTIAL_EE
/* Initial input state. func_00115F10 toggles the first word independently. */
s32 D_003038E0 PAL_DATA("sg_toggle") = 1;
s8 g_SgPlayerCameraFollowFlags PAL_DATA("sg_camera_follow") = 3;
s8 g_SgExecFrames PAL_DATA("sg_exec_frames") = 1;
#endif
