/* tu_185 0x1b63b8-0x1b72f0: low; ~Ms (config/tu_map.tsv) */
/* Size, position and direction of a battle character by its id. It returns height and width, the points at the feet,
 * centre and top of the model (with a shift for flying or underwater characters), and sets position, gravity,
 * direction and the turn towards a target. It also answers whether a character is dead, poisoned, petrified or a
 * zombie, and projects the place of the enemy overdrive bar for to_btl_target.c. */
#include "common.h"
#include "vu0.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/battle_excel.h"
#include "ffx/field_particle.h"
#include "ffx/yi_snd_req.h"


float MsGetChrHeight(int id) {
    u8 i = id;
    float r = 0.0f;
    BtlChr *c = MsGetChr(i);
    if (c->chr != 0) {
        r = Ch_GetFixHeight(c->chr) * c->scaleY;
    }
    return r;
}

float MsGetChrWidth(int id) {
    u8 i = id;
    float r = 0.0f;
    BtlChr *c = MsGetChr(i);
    if (c->chr != 0) {
        r = c->thickness * c->scaleZ;
    }
    return r;
}

float MsGetChrCamWidth(int id) {
    u8 i = id;
    float r = 0.0f;
    BtlChr *c = MsGetChr(i);
    if (c->chr != 0) {
        r = Ch_GetThicknessBtlCam(c->chr) * c->scaleZ;
    }
    return r;
}

float MsGetChrCamHeight(int id) {
    u8 i = id;
    float r = 0.0f;
    BtlChr *c = MsGetChr(i);
    if (c->chr != 0) {
        r = Ch_GetCamHeight(c->chr) * c->scaleY;
    }
    return r;
}

int MsGetChrStatDeath(int id) {
    id &= 0xFF;
    if (MsBtlChrNumCheck(id) && MsGetChr(id)->condition.bytes.death != 0) {
        return 1;
    }
    return 0;
}

int MsGetChrStatPoison(int arg) {
    u8 id = arg;
    if (MsBtlChrNumCheck(id)) {
        return (MsGetChr(id)->params.statusFlags >> BTL_ST_POISON) & 1;
    }
    return 0;
}

s8 MsGetChrStatStone(int id) {
    id &= 0xFF;
    if (MsBtlChrNumCheck(id)) {
        return MsGetChr(id)->condition.bytes.stone;
    }
    return 0;
}

int MsGetChrStatZombie(int arg) {
    u8 id = arg;
    if (MsBtlChrNumCheck(id)) {
        return (MsGetChr(id)->params.statusFlags >> BTL_ST_ZOMBIE) & 1;
    }
    return 0;
}

int MsGetChrStatWeak(int arg) {
    u8 id = arg;
    if (MsBtlChrNumCheck(id)) {
        return MsGetChr(id)->params.weakState;
    }
    return 0;
}

void MsGetTransChrPos(BtlChr *c, float *out) {
    if (c->linkParent != 0xFF) {
        Chr *t = MsGetChrHandle(c->linkParent);
        if (t) {
            Ch_OptposGet(t, c->linkElement, out);
        }
    } else {
        MsGetChrBtlPos(c->id, out);
    }
}

void MsGetChrPosFromBtlChr(BtlChr *c, float *v) {
    Chr *chr = c->chr;
    Chr *t = 0;
    int id = c->linkParent;
    if (id != 0xFF) {
        t = MsGetChrHandle(id);
        if (t != 0) {
            Ch_OptposGet(t, c->linkElement, v);
        }
    }
    if (t == 0) {
        if (chr != 0) {
            Ch_GetPos(chr, &v[0], &v[1], &v[2]);
        } else {
            MsGetTransChrPos(c, v);
        }
    }
    v[3] = 1.0f;
}

int MsGetChrPos(int id, float *pos) {
    if (MsBtlChrNumCheck((u8)id)) {
        MsGetChrPosFromBtlChr(MsGetChr((u8)id), pos);
    }
    return 0;
}

int MsGetChrTopPos(int a, float *v) {
    int id = a & 0xFF;
    BtlChr *c;
    if (MsBtlChrNumCheck(id) != 0) {
        c = MsGetChr(id);
        MsGetChrPosFromBtlChr(c, v);
        if (c->flying != 0 || g_BtlUnderwater != 0) {
            v[1] = v[1] - MsGetChrHeight(id) * 0.5f;
        } else {
            v[1] = v[1] - MsGetChrHeight(id);
        }
        return -1;
    }
    return 0;
}

int MsGetChrCenterPos(int a, float *v) {
    int id = a & 0xFF;
    BtlChr *c;
    if (MsBtlChrNumCheck(id) != 0) {
        c = MsGetChr(id);
        MsGetChrPosFromBtlChr(c, v);
        if (c->flying == 0 && g_BtlUnderwater == 0) {
            v[1] = v[1] - MsGetChrHeight(id) * 0.5f;
        }
        return -1;
    }
    return 0;
}

int MsGetChrBottomPos(int id, float *pos) {
    BtlChr *c;

    id &= 0xFF;
    if (!MsBtlChrNumCheck(id)) {
        return 0;
    }
    c = MsGetChr(id);
    MsGetChrPosFromBtlChr(c, pos);
    if (c->flying != 0 || g_BtlUnderwater != 0) {
        pos[1] += MsGetChrHeight(id) * 0.5f;
    }
    return -1;
}

int MsGetChrOrgCenterPos(int id, float *pos) {
    id &= 0xFF;
    if (MsBtlChrNumCheck(id) != 0) {
        BtlChr *c = MsGetChr(id);
        float *p;
        if (c->chr != 0) {
            p = Ch_GetOrgMatrix(c->chr);
        } else {
            p = 0;
        }
        if (p != 0) {
            pos[0] = p[12];
            pos[1] = p[13];
            pos[2] = p[14];
        } else {
            MsGetChrPosFromBtlChr(c, pos);
            if (btl.useDeathPosition != 0 && c->condition.bytes.death == 2) {
                pos[1] = c->deathPositionY;
            }
            if (c->flying != 0 || btl.underwater != 0) {
                pos[1] += MsGetChrHeight(id) * 0.5f;
            }
        }
        pos[3] = 1.0f;
        return -1;
    }
    return 0;
}

float MsGetChrTargetDir(int id, float a) {
    float b = 0.0f;
    BtlChr *c;

    id &= 0xFF;
    if (MsBtlChrNumCheck(id)) {
        c = MsGetChr(id);
        if (c->targetDirectionForced != 0) {
            b = c->forcedTargetDirection;
        } else {
            b = c->targetDirection;
        }
    }
    return MsNearRag(a, b);
}

int MsGetChrScale(int arg, float *out) {
    u8 id = arg;
    if (MsBtlChrNumCheck(id) != 0 && out != 0) {
        BtlChr *c = MsGetChr(id);
        out[0] = c->scaleX;
        out[1] = c->scaleY;
        out[2] = c->scaleZ;
        return -1;
    }
    return 0;
}

int MsSetChrPos(int arg, float *v) {
    u8 id = arg;
    if (MsBtlChrNumCheck(id) != 0) {
        BtlChr *c = MsGetChr(id);
        if (c->chr != 0) {
            if (c->gravityMode == 0) {
                Ch_SetPos3(c->chr, v[0], v[1], v[2]);
            } else {
                Ch_SetPos(c->chr, v[0], v[2]);
            }
            return -1;
        }
    }
    return 0;
}

int MsSetChrPos2D(u8 id, float *v) {
    if (MsBtlChrNumCheck(id) != 0) {
        Chr *c = MsGetChr(id)->chr;
        if (c != 0) {
            Ch_SetPos(c, v[0], v[2]);
            return -1;
        }
    }
    return 0;
}

int MsSetChrPosReset(int id, float *v) {
    BtlChr *b;
    Chr *c;

    id &= 0xFF;
    if (MsBtlChrNumCheck(id)) {
        b = MsGetChr(id);
        c = b->chr;
        if (c != 0) {
            if (b->gravityMode == 0) {
                Ch_SetPos3(c, v[0], v[1], v[2]);
            } else {
                Ch_SetPos(c, v[0], v[2]);
            }
            Ch_ClothReset(c);
            return -1;
        }
    }
    return 0;
}

void MsSetBindToElem(int aArg, int b, int c) {
    u8 a = aArg;
    Chr *s1;
    Chr *s0;
    float v[4];
    if (MsBtlChrNumCheck(a) != 0) {
        s1 = MsGetChrHandle(a);
        if (s1 != 0) {
            if (b >= 0) {
                s0 = MsGetChrHandle((u8)b);
                if (s0 != 0) {
                    Ch_BindToElem(s1, s0, c);
                    Ch_OptposGet(s0, c, v);
                    MsSetChrPos(a, v);
                }
            } else {
                Ch_BindToElem(s1, 0, c);
            }
        }
    }
}

int MsSetChrGravity(int id, int v) {
    BtlChr *c;
    s8 old;

    id &= 0xFF;
    if (!MsBtlChrNumCheck(id)) {
        return 1;
    }
    c = MsGetChr(id);
    old = c->gravityMode;
    c->gravityMode = v;
    if (c->chr) {
        Ch_SetGravMode(c->chr, c->gravityMode);
    }
    return old;
}

int MsGetChrDir(int arg, float *out) {
    u8 id = arg;
    if (MsBtlChrNumCheck(id) != 0) {
        BtlChr *c = MsGetChr(id);
        if (c->chr != 0) {
            *out = Ch_GetRot(c->chr);
            return -1;
        }
    }
    return 0;
}

float MsGetChrBtlDir(int arg) {
    u8 id = arg;
    BtlChr *c;

    if (MsBtlChrNumCheck(id) != 0) {
        c = MsGetChr(id);
        return c->battleDirections[c->battleDirectionIndex];
    }
    return 0;
}

int MsSetChrRot(int arg, float v) {
    u8 id = arg;
    if (MsBtlChrNumCheck(id) != 0) {
        Chr *c = MsGetChr(id)->chr;
        if (c != 0) {
            Ch_SetRot(c, v);
            return -1;
        }
    }
    return 0;
}

int MsSetChrDirF(int arg, float v) {
    u8 id = arg;
    if (MsBtlChrNumCheck(id) != 0) {
        Chr *c = MsGetChr(id)->chr;
        if (c != 0) {
            Ch_SetDirF(c, v);
            return -1;
        }
    }
    return 0;
}

int MsGetChrMotionLevel(int arg) {
    u8 id = arg;
    return MsGetChr(id)->motionLevel;
}

int MsSetChrMotionLevel(int arg, int v) {
    u8 id = arg;
    if (MsBtlChrNumCheck(id)) {
        MsGetChr(id)->motionLevel = v;
        return -1;
    }
    return 0;
}

void *MsGetScreenMatrix(void);
void MsMulMatrix(void *dst, void *a, void *b);
float MsRotTransPers(void *dst, void *mat, void *src, int flag);
float MsGetChrGround(int id);

int MsGetChrLimitBarFlag(int id) {
    float m[16];
    float pos[4];
    int v50[4];
    int x;
    int y;
    int r = 0;
    BtlChr *c;

    id &= 0xFF;
    c = MsGetChr(id);
    if (c->params.limitBarFlag != 0 && c->params.limitBarFlagCam != 0 && c->shown != 0 && c->opacity != 0.0) {
        float w;
        r = 1;
        MsGetChrPos(id, pos);
        pos[1] = MsGetChrGround(id) - c->limitBarPos;
        MsMulMatrix(m, MsGetScreenMatrix(), MsGetCameraMatrix());
        w = MsRotTransPers(v50, m, pos, 1);
        MsGsPosToScreenPos(v50[0], v50[1], &x, &y);
        if (w <= 0.0f) {
            x = -0x200;
        }
        c->groundPosition.x = x;
        c->groundPosition.y = y;
        if (x < 0 || x > 0x200 || y < 0 || y > 0x1A0) {
            r = 0;
        }
    }
    return r;
}

int MsSetChrDirTarget(int id, int a, int b, int c, int d, int e) {
    float zero_pos[4];
    float dir;

    id &= 0xFF;
    if (MsBtlChrNumCheck(id) != 0) {
        BtlChr *chr = MsGetChr(id);
        if (chr->directionFixFlag == 0) {
            chr->directionMode = a;
            if (d + e + d <= 0) {
                e = 1;
            }
            chr->directionHoldFrames = e;
            chr->keepTurnSide = b;
            chr->directionCached = 0;
            chr->directionFramesLeft = d + e + d;
            chr->directionRampFrames = d;
            chr->directionTargetId = c;
            MsGetChrDir(id, &dir);
            dir = MsNearRag(0.0f, dir);
            chr->direction = dir;
            if (b == 0) {
                float target;
                MMI_SQ_ZERO(0, zero_pos);
                target = MsGetDirMode(id, chr, zero_pos, 0, 0, 0);
                chr->turnDelta = MsNearRag(dir, target) - dir;
            }
            return -1;
        }
    }
    return 0;
}

void MsSetChrDirLeave(u8 id) {
    if (MsBtlChrNumCheck(id) != 0) {
        BtlChr *c = MsGetChr(id);
        if (c->directionFramesLeft != 0) {
            c->directionMode = 12;
        }
    }
}
