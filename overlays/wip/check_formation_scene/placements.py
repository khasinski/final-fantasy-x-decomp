"""Retail function and data addresses used by the independent call tracer."""

from pathlib import Path
import struct


def signed(x, n=32):
    return (x & (1 << n) - 1) - ((1 << n) if (x >> (n - 1)) & 1 else 0)


keys = "resourceReady readySent motionReady character particlesReady state skipUpdate secondaryEnabled actorCount soundHandle timeLine stateFrame particleData particleFile particleEnv particleWorkspace backColor party targets".split()
callback = "func_0029B830 MsEffectReady MsEffectMotionLevel Sg_GetCurExecFrames func_002D0570 _pppInitData pppInitEnv func_002B2F18 yiRenderEnable func_00173650 applyActors resetActor resetView MsEffectTerminate updateScene updateParticles drawActors drawSecondary".split()
arity = [1, 2, 1, 0, 1, 2, 4, 1, 1, 1, 2, 2, 1, 1, 0, 0, 2, 0]
formationCalls = "setCenter playFormation setMotion resetSprites circleParty initParticleObj startScript startSprite startEffect".split()
callback.extend(formationCalls)
arity.extend([2, 4, 2, 0, 5, 1, 1, 8, 2])
descentCalls = "resetPath selectView placeActor moveAlongPath beginSound".split()
callback.extend(descentCalls)
arity.extend([0, 1, 1, 3, 3])
openingCalls = "resetScript enablePart disableRender getBackColor hideTargets showActor showActors".split()
callback.extend(openingCalls)
arity.extend([0, 3, 1, 1, 2, 2, 3])
fullCalls = "requestMotion prepareActors updateOpening readJoint characterHeight getLayer setLayerScale clearLayer".split()
callback.extend(fullCalls)
arity.extend([3, 2, 0, 4, 1, 1, 3, 1])
callback.extend(["copyCenter", "turnMatrix", "transformOffset"])
arity.extend([2, 2, 3])
callback.extend(["targetCircle", "FFXGetLang", "randomValue", "sendBattleCue"])
arity.extend([5, 0, 0, 3])
callback.extend(["splineTable", "sampleSpline", "dpadd", "dpmul", "dptofp", "fptodp"])
arity.extend([3, 4, 0, 0, 0, 0])
callback.extend(["frameRatio", "effectOffset"])
arity.extend([2, 2])
callback.extend(
    [
        "resetSparks",
        "refreshActors",
        "actorScale",
        "modelHeight",
        "setModelMode",
        "allocateSpark",
        "dpsub",
    ]
)
arity.extend([0, 2, 2, 1, 2, 0, 0])
callback.extend(
    [
        "normalize",
        "scaled",
        "addVec",
        "subtractVec",
        "directionAngle",
        "directionMatrix",
        "beam",
        "clearBeams",
        "allocateSprite",
        "dptoli",
    ]
)
arity.extend([2, 2, 3, 3, 0, 2, 6, 0, 0, 0])
BASE = 0x1B00000


def placement(cid):
    delta = {9559: 0, 9655: -0x120, 9711: -0x6E0, 9712: -0x810}[cid]
    # 09712 relocates its post-code data blocks by a further 16 bytes.
    if cid == 9712:
        delta = -0x810
    data = {9559: 0xBAE0, 9655: 0xB9C0, 9711: 0xB400, 9712: 0xB2D0}[cid] - 0xBAE0
    late = cid >= 9700
    vals = [
        0xA1C,
        0xA20,
        0xA24,
        0xBAE0,
        0xD268,
        0xD1B4,
        None,
        0x1DBA0,
        0xD260,
        0xD26C,
        0xC880,
        0xD1EA,
        0x1DBC0,
        0x128,
        0xD100,
        0x2189F0,
        0xD270,
        0xD2A0,
        0xD510,
    ]
    vals = [
        0x6A3BC4
        if v is None
        else BASE
        + v
        + (
            0
            if i in (0, 1, 2, 13)
            else data + (-0x20 if i in (7, 12, 15, 17, 18) and late else 0)
        )
        for i, v in enumerate(vals)
    ]
    syms = dict(
        zip(keys, vals),
        formationStarted=BASE + 0xD1C8 + data,
        formationFrame=BASE + 0xD1F4 + data,
    )
    funcs = [
        0x29B830,
        0x1CDC58,
        0x1CDAF8,
        0x116068,
        0x2D0570,
        0x2678E0,
        0x267A68,
        0x2B2F18,
        0x173A70,
        0x173650,
        BASE + (0x4EB0 if late else 0x5108),
        BASE + (0x4F50 if late else 0x51A8),
        BASE + (0x4F58 if late else 0x51B0),
        0x1CDDD8,
        BASE + (0x52A8 if late else 0x5670),
        BASE + (0x65A0 if late else 0x6968),
        BASE + (0x4DC0 if late else 0x5018),
        BASE + (0x2320 if late else 0x2578),
    ]
    syms.update(zip(callback, funcs))
    raw = Path("build/overlay-audit/overlay-group11-file%05d.bin" % cid).read_bytes()
    off = {9559: 0x8BBC, 9655: 0x89C4, 9711: 0x865C, 9712: 0x845C}[cid]

    def instruction(at):
        return struct.unpack_from("<I", raw, off + at - 0x8BBC)[0]

    for name, at in zip(
        formationCalls,
        [0x8BE4, 0x8C0C, 0x8C1C, 0x8C50, 0x8C70, 0x8C90, 0x8CA0, 0x8D28, 0x8D84],
    ):
        x = instruction(at)
        assert x >> 26 == 3
        syms[name] = (x & 0x3FFFFFF) * 4
    for name, base, at, delta in [
        ("formationCenter", BASE + 0x10000, 0x8BD8, 0),
        ("formationSound", BASE + 0x10000, 0x8BF8, 0),
        ("formationParticles", BASE + 0x10000, 0x8C80, 0),
        ("formationScript", BASE, 0x8CA4, 0),
        ("sprites", BASE + 0x10000, 0x8C24, 0),
        ("trails", BASE + 0x10000, 0x8CBC, 0),
        ("markers", BASE, 0x8CB0, -0x30),
        ("formationTexture", BASE + 0xF0000, 0x8D10, 0),
        ("formationEffect", BASE + 0x10000, 0x8D60, 0),
    ]:
        syms[name] = base + signed(instruction(at), 16) + delta
    syms.update(
        activeParticleEnv=0x6A3924, spriteColor=BASE + 0xA10, spriteStyle=BASE + 0xA00
    )
    off = {9559: 0x7E84, 9655: 0x7C8C, 9711: 0x7924, 9712: 0x7724}[cid]

    def di(at):
        return struct.unpack_from("<I", raw, off + at - 0x7E84)[0]

    for name, at in zip(descentCalls, [0x7EEC, 0x7EF4, 0x7F0C, 0x8090, 0x7F90]):
        x = di(at)
        assert x >> 26 == 3
        syms[name] = (x & 0x3FFFFFF) * 4
    for name, at, hi in [
        ("descentStarted", 0x7E88, 1),
        ("descentFrame", 0x7F78, 1),
        ("descentScript", 0x7EE8, 0),
        ("descentSound", 0x7F8C, 1),
        ("descentPath0", 0x808C, di(0x8044) & 15),
        ("descentPath1", 0x80B8, di(0x8048) & 15),
        ("descentPath2", 0x80C8, di(0x804C) & 15),
    ]:
        syms[name] = BASE + (hi << 16) + signed(di(at), 16)
    syms.update(
        zip(
            openingCalls,
            [
                BASE + (0x6590 if late else 0x6958),
                0x110BC8,
                0x173A90,
                0x173520,
                BASE + (0x48C0 if late else 0x4B18),
                BASE + (0x4C98 if late else 0x4EF0),
                BASE + (0x4CB8 if late else 0x4F10),
            ],
        )
    )
    syms.update(
        openingStarted=BASE + 0xD1BC + data,
        openingFrame=BASE + 0xD1E8 + data,
        enablePartA=BASE + 0xD280 + data,
        enablePartB=BASE + 0xD284 + data,
        black=BASE + 0x9F0,
        auxCount=syms["actorCount"] + 4,
        auxActors=syms["targets"] + 8 * 0xD0,
        extraActor=syms["sprites"] - 0xD0,
    )
    syms.update(
        zip(
            fullCalls,
            [
                0x14D3F0,
                BASE + (0x4E18 if late else 0x5070),
                BASE + (0x4A20 if late else 0x4C78),
                0x107428,
                0x1B5400,
                BASE + (0x25B8 if late else 0x2810),
                BASE + (0x2AD0 if late else 0x2D28),
                BASE + (0x2AF0 if late else 0x2D48),
            ],
        )
    )
    syms.update(
        motionResource=syms["formationSound"] - 4,
        openingSound=syms["formationSound"] - 0x30,
        openingParticle=syms["formationSound"] + 12,
        openingFlash=syms["formationSound"] + 0x8C,
        openingScript=BASE + 0xB08,
        openingRemaining=BASE + 0xD1D2 + data,
        openingMode=syms["secondaryEnabled"] + 8,
        openingBusy=syms["secondaryEnabled"] + 4,
    )
    off = {9559: 0xA7E4, 9655: 0xA66C, 9711: 0xA11C, 9712: 0x9FA4}[cid]

    def fi(at):
        return struct.unpack_from("<I", raw, off + at - 0xA7E4)[0]

    for name, at, hi in [
        ("finaleScript", 0xA8F4, 0),
        ("originalCenter", 0xA818, 1),
        ("finaleEffectA", 0xA9FC, 1),
        ("finaleEffectB", 0xAACC, 1),
        ("finaleStarted", 0xA7E8, 1),
        ("finaleFrame", 0xA90C, 1),
        ("fadeFrame", 0xAB60, 1),
        ("finaleSound", 0xA920, 1),
    ]:
        syms[name] = BASE + (hi << 16) + signed(fi(at), 16)
    syms.update(copyCenter=0x2DD0B0, turnMatrix=0x26BE48, transformOffset=0x2DCE08)
    syms.update(
        targetCircle=BASE + (0x5260 if late else 0x5550),
        FFXGetLang=0x2D97D0,
        randomValue=0x1ACED8,
        sendBattleCue=0x1C5E90,
        burstStarted=syms["formationStarted"] + 4,
        burstFrame=syms["formationFrame"] + 4,
        burstShots=syms["formationFrame"] + 12,
        burstDelay=syms["formationFrame"] + 14,
        burstSound=syms["formationSound"] - (12 if cid in (9655, 9712) else 20),
        burstScript=BASE + (0x1340 if late else 0x1430),
        burstA=syms["formationParticles"] + 0x80,
        burstB=syms["formationParticles"] + 0x280,
        burstC=syms["formationParticles"] + 0x400,
        burstBase=syms["formationParticles"] - 0x380,
        burstTexture=syms["formationTexture"] + 0x70,
        burstPositions=syms["character"] - 0x20,
    )
    syms.update(
        ascentFrame=syms["formationFrame"] - 4,
        ascentStarted=syms["formationStarted"] - 4,
        ascentSound=syms["formationSound"] - 0x24,
        ascentScript=BASE + (0xD80 if late else 0xE68),
        ascentFlash=syms["formationParticles"] - 0x80,
        ascentObjects=syms["formationParticles"] - 0x300,
        angleTable=0x4F4610,
    )
    syms.update(
        flightFrame=syms["formationFrame"] - 2,
        flightStarted=syms["formationStarted"] - 2,
        flightSound=syms["formationSound"] - 0x20,
        impactSound=syms["formationSound"] - 0x1C,
        flightScript=BASE + (0xEA0 if late else 0xF88),
        flightObjects=syms["formationParticles"] + 0x100,
        flightPaths=BASE + (0xF40 if late else 0x1030),
        flightSpline=syms["particleEnv"] + 0x30,
        flightPoints=syms["character"] - 0x130,
        flightArmed=syms["character"] - 0x140,
        flightStep=syms["character"] - 0x13C,
        flightElapsed=syms["character"] - 0x138,
        splineTable=0x2B5C18,
        sampleSpline=0x2B5FE8,
        dpadd=0x2EBBB0,
        dpmul=0x2EBC70,
        dptofp=0x2EC440,
        fptodp=0x2ED038,
    )
    syms.update(
        gatherFrame=syms["formationFrame"] - 8,
        gatherStarted=syms["formationStarted"] - 8,
        gatherSound=syms["formationSound"] - 0x2C,
        gatherScript=BASE + (0xC20 if late else 0xCE0),
        gatherEffects=BASE + (0xC70 if late else 0xD58),
        gatherScaleEffect=syms["formationEffect"] - 0x80,
        frameRatio=BASE + (0x47B8 if late else 0x4A10),
        effectOffset=BASE + (0x4858 if late else 0x4AB0),
    )
    syms.update(
        sparksFrame=syms["formationFrame"] + 6,
        sparksStarted=syms["formationStarted"] + 6,
        enableAuxA=syms["enablePartA"] + 12,
        enableAuxB=syms["enablePartA"] + 16,
        alternateScript=syms["enablePartA"] + 20,
        endingScripts=BASE + (0x1388 if late else 0x1478),
        sparkTexture=syms["formationTexture"] + 0x3F0,
        tickSpark=BASE + (0x5BB0 if late else 0x5F78),
        resetSparks=BASE + (0x4AC0 if late else 0x4D18),
        refreshActors=BASE + (0x4928 if late else 0x4B80),
        actorScale=0x1B6B40,
        modelHeight=0x110AF0,
        setModelMode=0x110830,
        allocateSpark=BASE + (0x5EE8 if late else 0x62B0),
        dpsub=0x2EBC08,
    )
    syms.update(
        stormFrame=syms["formationFrame"] + 2,
        stormStarted=syms["formationStarted"] + 2,
        stormScript=BASE + (0x1208 if late else 0x12F8),
        stormSound=syms["formationSound"] - 0x18,
        stormDirs=syms["formationCenter"] + 0x20,
        stormPaths=BASE + (0x1260 if late else 0x1350),
        finishPath=syms["character"] - 0x40,
        stormMatrices=syms["flightPoints"] + 0x30,
        cameraKeys=BASE + (0x12F0 if late else 0x13E0),
        beams=syms["sprites"] + 0x1600,
        beamCount=syms["sprites"] + 0x9604,
        normalize=0x2DCEC8,
        scaled=0x2DD068,
        addVec=0x2DD020,
        subtractVec=0x2DD038,
        directionAngle=BASE + (0x4B60 if late else 0x4DB8),
        directionMatrix=BASE + (0x4BB0 if late else 0x4E08),
        beam=BASE + (0x5830 if late else 0x5BF8),
        clearBeams=BASE + (0x57F0 if late else 0x5BB8),
        allocateSprite=BASE + (0x52E0 if late else 0x56A8),
        dptoli=0x2EC2A0,
    )
    return syms
