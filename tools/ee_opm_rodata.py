"""Read-only debug messages and menu resources in the OPM preview."""

from tools import ee_demo_rodata


def group(prefix, entries):
    for suffix, message in entries.items():
        yield "g_" + prefix + suffix, message


def checks():
    for prefix in ("Chr", "ChSeq", "ChCalc", "ChDraw", "ChFunc", "ChAnim", "Cloth", "ChTexture"):
        invalid = {"Chr": "HandleInvalid", "Cloth": "InvalidHandle"}.get(prefix, "Invalid")
        yield from group(prefix, {
            "HandleExpr": "ch",
            invalid: "キャラのハンドルが無効です",
            "ModelsExpr": "ch->body->nb_mdl",
        })
    for label, file in {
        "ChrTexEmptyName": "ch_tim", "ChSeqSource": "ch_seq",
        "ChrBlkSrcFileName": "ch_calc", "SgPLightSrcFileName": "ch_draw", "ChFuncSource": "ch_func",
        "CacheSrcPath": "cache", "ChAnimSource": "ch_anim", "ChrRomReadSrcFileName": "ch_data",
        "ClothSource": "ch_physics", "ChrTextureSrcFileName": "ch_texture",
    }.items():
        yield "g_" + label, f"src/chr/{file}.c"


def character():
    yield from group("Chr", {
        "ModelVersionExpr": "b->version >= 0x1521",
        "ModelVersionMsg": "このデータは古すぎます。処理を続けられません。",
        "EnvelopeDataExpr": "envhed[i].env_dat",
        "FmtPurgePacket": "\033[7mSG:%s:Ch_ModelPurgePacket level=%d %xbyte\033[m\n",
        "PacketTrace": "\033[7mSG:Ch_ModelCreatePacket %s\033[m\n",
        "PacketVertexCheck": "md->hed->nb_vtex",
        "VersionExpr": "ci->version >= 0x1621",
        "BlockExpr": "i!=NB_CHRBLK",
        "BlocksFull": "SG:CHRBLKが足りません",
        "AllocBlockFmt": "SG:Ch_BlkAllocate %x\n",
        "EffectSizeFmt": "SG:monster effect size %s=%d\n",
        "VersionError": "SG:CHRDATA VERSION ERROR",
        "VersionFmt": "%s:%s ver=%x\n",
        "MissingFmt": "chrdata %x is not exist\n",
        "DisposeDataFmt": "SG:Ch_DataDispose:%s -result= ",
        "DisposeFail": "-1\n",
        "InUseFmt": "\033[31mSG:ChN_DataDispose:%s は使用中なので破棄出来ません\033[m\n",
        "RemapHit": "motreltab hit\n",
        "PoolFull": "使える総キャラ数がオーバーしてます。",
        "AllocTagFmt": "SG:Ch_Allocate %s:%s(%s)\n",
        "AllocFmt": "SG:Ch_Allocate %s:%s\n",
        "DisposeFmt": "SG:Ch_Dispose:%s\n",
        "MoveFmt": "SG:%d:MoveChrMemory %s size=%x\n",
        "MoveEventFmt": "SG:%d:MoveChrMemory EventMotion\n",
        "MoveLightFmt": "SG:%d:MoveChrMemory PointLight Work\n",
        "SizeFmt": "sizeof(CHR)=%x\n",
        "HistoryTitle": "SG:Ch Function History ---(sg_count,name,func)\n",
        "HistoryFmt": "SG:%d:%s:%s\n",
        "JumpDispose": "SG:EventjumpDispose\n",
        "JumpDisposeDone": "SG:EventjumpDispose done.\n",
        "JumpInitFmt": "SG:EventjumpInit %d-----\n",
        "JumpInitDone": "SG:done.-----\n",
        "ReadTimError": "Read Tim Error",
        "DataMemLabelFmt": "[%s:%s]CHRDATA",
        "RomReadFmt": "SG:RomRead:%s %x\n",
        "MgrpMemLabelFmt": "[%s:resident%d.mgrp]",
        "EventMgrpMemLabelFmt": "[EventMotionGroup %d]",
        "ClutDisposeFmt": "%s:status_stone=%d(Dispose)\n",
        "ClutCreateFmt": "%s:status_stone=%d(Create)\n",
    })
    for monster in (136, 137, 140):
        yield f"g_ChrViewerM{monster}", f"m{monster}"
    yield from group("SgRes", {"ClearFmt": "SG:res_clr %x %x\n", "Invalid": "SG:res_dame\n", "Ok": "SG:res_ok\n"})
    yield from group("ChDump", {
        "Newline": "\n", "Rule": "SG:" + "-" * 41 + "\n", "Groups": "SG:DUMP MGRP files\n",
        "EventFmt": "%d:EventMGRP %d\n", "ResidentFmt": "%d:ResidentMGRP [%s] (SGFM_",
        "Field": "FIELD", "Battle": "BATTLE", "Swim": "SWIM", "SwimBattle": "SWIMBTL", "Unknown": "???",
        "TypeFmt": "%s)\n", "OtherFmt": "%d:type=%d index=%d para=%d\n",
        "Applied": "SG:DUMP Character Applied MGRP.\n", "EntryFmt": "%2d:[%04x](%x)[%8s] nc=%x p=%d n=%x ",
        "NameFmt": "%s,",
    })
    yield from group("ChSeq", {
        "DisposeFmt": "SG:%sが%s[%d][%x]のモーショングループの(%s)を使用しているのでモーション停止します\n",
        "UnknownFmt": "unknown motion sequence code %x\n",
        "MissingFmt": "SG: %sのモーション '%s' が存在しません(%x)\n",
        "BoneFmt": "SG:%sに'%s'のモーションは割り当てられません\n",
        "NoGroupFmt": "SG:%sのモーションがまったく存在しません<SYS>-[MotDump]参照\n",
        "BadDataFmt": "SG:%sのモーションデータのエラーです\n",
    })
    yield from group("ChSound", {
        "SwimFmt": "SG:%s:%d:SndKickFoot( ATEL_SND_FOOT_SWIM%c,%d,%d,%d )\n",
        "EventFmt": "SG:%s:%d:SndKickFoot( ATEL_SND_FOOT_TYPE_SOUNDEVENT,%d,0,%d)\n",
    })
    yield from group("ChCalc", {
        "Norm2Fmt": "\033[7m%d:CalcNorm2=%s a=%d\033[m\n",
        "RadianExpr": "radian < PI*20 && radian > -PI*20",
        "ModelExpr": "ch->mdl", "ElementExpr": "ch->elem",
        "ReplaceMatrixFmt": "replace matrix error %s idx=%x %x\n",
        "QuatMatrixFmt": "quaternion matrix error %s idx=%x %x\n",
        "MotionEventFmt": "SG:Motev:%d:%s:TYPE=%s(%d) i=%d frame=%d frame_lastev=%d id=%d start=%d end=%d\n",
        "MouthVersionExpr": "ch->cb->version >= 0x1611",
        "PoolFmt": "SG:\033[7msize=%d players=%d gap=%d\033[m\n",
        "PoolWarning": "SG:\033[7m必要なキャラワークエリアが足りません。\033[m\n",
        "PoolDetailFmt": "size=%d\nplayers=%d\ngap=%d\n\npush any button to continue.",
        "PoolTitle": "SG:Warning:Nb BattleChr Over",
    })
    yield from group("ChrEvent", {
        "HandleExpr": "ch", "Source": "src/chr/chevent.ac", "NotBound": "キャラがbindされていません",
        "GravModeWarning": "SG:warning!:chEnGravity() was already invalid.,please use chSetGravMode() function.\n",
        "BindExpr": "bch", "ReadMgrpStart": "SG:chReadMotionGroupStart(%d)\n",
        "ReadMgrpWait": "SG:chReadMotionGroupSync(%d) wait\n",
        "LoadSystemStartFmt": "chReadSystemMGRP %04x %x start\n",
        "LoadSystemEndFmt": "chReadSystemMGRP %04x %x fin\n",
    })


def drawing():
    yield from group("ChDraw", {
        "EntitiesExpr": "ch->mdl", "ModelDataExpr": "ch->mdl[index].hed",
        "SlotsExpr": "ch->elem", "HeaderExpr": "ch->body",
        "IndexFmt": "Ch_ModelSetHide:%s index=%d nb_mdl=%d\n",
        "IndexExpr": "index < ch->body->nb_mdl", "IndexError": "chModelSetHide index err\n",
        "ShadowLowExpr": "h<0", "ShadowError": "影の角度指定エラー", "ShadowHighExpr": "h>90",
        "ShadeRExpr": "r", "ShadeGExpr": "g", "ShadeBExpr": "b",
        "AlphaError": "Ch_DrawCalcAlpha index err\n",
        "Vif1HandlerFmt": "SG:AddDmacHandler(VIF1) result=%d\n",
        "TextureRangeFmt": "SG:TextureSetBase Error ( index=%d but nb=%d )\n",
        "PacketLimitExpr": "((int)qw) < ((int)(&pkt[0xa0]))",
    })
    yield from group("ChFunc", {
        "HideFmt": "Ch_ModelSetHide:%s index=%d a=%d nb_mdl=%d\n",
        "IndexExpr": "index < ch->body->nb_mdl", "HideError": "chModelSetHide index err\n",
        "HideTrace": "SG:\033[7mModelHide%s,%d=%d\033[m\n",
        "NormFmt": "ModelGetNormPtr err %s\nindex=%d nb_mdl=%d\n",
        "VtexFmt": "ModelGetVtexPtr err %s\nindex=%d nb_mdl=%d\n",
        "AlphaFmt": "Ch_ModelSetAlpha:%s index=%d a=%f nb_mdl=%d\n",
        "AlphaError": "chModelSetAlpha index err\n",
    })
    yield from group("ChTexture", {
        "IndexExpr": "index < thd->nb_image", "WidthExpr": "w!=0", "HeightExpr": "h!=0",
        "ClutIndexExpr": "index < thd->nb_clut", "SizeExpr": "size!=0",
    })
    yield from group("SgMfifo", {
        "LossFmt": "SG:dma8_loss=%d dma1_loss=%d\n",
        "Separator": "SG:" + "-" * 48 + "\n",
        "TimeoutFmt": "SG:Mainloop DmaSync(1ch) Timeout *D1_CHCR=%x\n",
    })
    vif = "STAT FBRST ERR MARK CYCLE MODE NUM MASK CODE ITOPS BASE OFST TOPS ITOP TOP".split()
    dma = ("D1_CHCR D1_MADR D1_QWC D1_TADR D1_ASR0 D1_ASR1 D_CTRL D_STAT "
           "D_PCR D_SQWC D_RBSR D_RBOR D_STADR D_ENABLER D_ENABLEW").split()
    for field, channel in zip(vif, dma):
        yield f"g_SgVif{field.title()}Fmt", f"VIF1_{field:<6}=%08x   {channel:<9}=%08x\n"
    yield "g_SgVifResetFmt", "\033[7mSG:%d:VIF_RESET\033[m\n"


def cache():
    for kind in ("CHR", "MOT", "MAP", "BGM"):
        yield "g_CacheEntry" + kind.title(), f"[{kind}]"
        yield "g_CacheOverflow" + kind.title(), f"[{kind}"
    yield from group("Cache", {
        "EntryFmt": "%07x size=%6x use=%d life=%d timer=%d yet=%d id=%s:%d ",
        "Newline": "\n", "DumpTitle": "%s ---------\n", "DumpEnd": "---------\n",
        "OverflowMsg": "SG:\033[31mMemory overflow!! ", "OverflowFmt": ":%s:%d] disposed from Cache.\033[m\n",
        "DisposeExpr": "0", "DisposeError": "Cache Dispose Error", "DisposeAllError": "SG:Cache Dispose Error",
        "SlideFmt": "SG:%d:Cache Move[A] %s- ", "AtBg": "at BG", "MoveFmt": "SG:%d:Cache Move[B] %s- ",
    })


def system():
    def banner(text, color="ffff00"):
        return f"SG:<FONT COLOR={color}>{text}</FONT>\n"

    yield from group("SgViewer", {
        "Init": "<HR>" + banner("<B>Initialize</B>"),
        "Main": "main.elf", "MainMsg": banner("Main Program Mode"),
        "VMain": "vmain.elf", "Par": "ffx_par.elf", "EffectMsg": banner("Effect Mode"),
        "ParTest": "ffx_partest.elf", "ParTestMsg": banner("Effect Programer Mode"),
        "Pre": "ffx_pre.elf", "PreMsg": banner("2DMAP Mode"),
        "UserFmt": banner("you are %s.", "00ffff"),
    })
    yield "g_SgMainRoutineMsg", "<HR>" + banner("<B>MainRoutine</B>")

    rule = "-" * 34
    error = "--Memory Manager Error ------ %s:%d\n"
    checksum = "----------Memory Brocken !!(CheckSum Error)\n"
    yield from group("SgMem", {
        "HeapRangeFmt": "heap=%x-%x\n",
        "BlockLowFmt": "code=-1 mcb=%x < top=%x\n",
        "BlockHighFmt": "code=-2 mcb=%x > end=%x m->heap=%d\n",
        "NextLowFmt": "code=-3 m->next=%x < top=%x\n",
        "NextHighFmt": "code=-4 m->next=%x > end=%x\n",
        "PrevLowFmt": "code=-5 own=%d heap=%d m=%x prev=%x hp->top=%x\n",
        "PrevHighFmt": "code=-6 m->prev=%x > end=%x\n",
        "PtrLowFmt": "code=-10 ptr=%x < top=%x\n",
        "PtrHighFmt": "code=-20 ptr=%x > end=%x\n",
        "Separator": "SG:" + rule + "\n",
        "ErrorFmt": "\033[31m%s:%d\033[m\n",
        "ManagerErrorFmt": "\033[31mSG:" + error,
        "ChecksumMsg": "SG:" + checksum,
        "ErrorEnd": "SG:" + rule + "\033[m\n",
        "ManagerError2Fmt": "\n\033[31mSG:2" + error,
        "ChecksumMsg2": "SG:2" + checksum,
        "ErrorEnd2": "SG:2" + rule + "\n\033[m",
        "ManagerNextFmt": "\n\033[31mSG:" + error,
        "NextBrokenFmt": "SG:---------- next to this MCB Brocken. code=%d\n",
        "BlockFmt": "%10s mcb=%x prev=%8x next=%8x size=%8x own=%d\n",
        "NullBlockFmt": "%10s mcb=NULL\n", "AlignErrorFmt": "set align error %x\n",
        "OverflowTitle": "MEMORY OVER", "FreeExpr": "m->own==0",
        "NotPrevExpr": "m!=prev", "NotNextExpr": "m!=next", "DistinctExpr": "prev!=next",
        "AbovePrevExpr": "(int)m > (int)prev", "BelowNextExpr": "(int)m < (int)next",
        "InOrderExpr": "(int)prev < (int)next", "InUseExpr": "m->own !=0",
        "ValidExpr": "!Sg_MemCheckMCB( m )",
        "DumpNewline": "\n", "DumpFooter": "-" * 20 + "\n",
        "DumpPtrFmt": "%4d %07x ", "DumpBlank": " " * 12, "DumpSizeFmt": "%7x%c",
        "DumpFree": " \033[7m[FREE AREA]\033[m", "DumpEnd": " [END OF HEAP]",
        "DumpFuncFmt": " %s + %xh", "DumpNameFmt": " : %s",
        "DumpHeader": "no-- ptr---- size--- own- func-----------------------\n",
        "MovedExpr": "*pt == ( ((void *)(m)) + sizeof(MCB) )",
    })
    yield from group("Sg", {
        "DbSrcFileName": "src/main/sggs.c", "DbErrCodeFmt": "err code=%x\n",
        "TestSrcFileName": "src/main/sugi.c", "TestSyncFmt": "%d:SG:sync end\n",
        "DumpNewline": "\n", "PcReadD": "D", "PcReadH": "H", "CaptureCmdFmt": "%s\n",
        "DumpMatrixFmt": " Matrix\n" + "".join(f"m[{i}][]%f %f %f %f\n" for i in range(4)),
        "DumpWordsFmt": "dump32------%s", "DumpAddressFmt": "\n%08x:", "DumpWordFmt": "%08x ",
        "DumpBytesFmt": "dump8------%s", "DumpByteFmt": "%02x ", "DumpFourFmt": "dump32_4------%s",
        "PcReadLFmt": "Sg_PcReadL:%s seek=%xh size=%xh ", "PcReadOpenFailed": "Can't open file ",
        "PcReadIgnore": ".. error ignore.\n", "PcReadDone": "done.\n", "PcReadFmt": "SG:PcRead%s: %s ",
        "EmptyStr": "src/main/util.c", "PcReadSizeFmt": "%d byte -> %x...",
        "CaptureContinuousFmt": "SG:captured file %s\n", "CaptureFileFmt": "captured file %s\n",
        "IdInitName": "Sg_IdInit", "IdVersionError": "SG:MapID Version Error!",
        "MapShadePathFmt": "shd=%s\ndir=%s\n",
    })
    yield from group("MapId", {
        "EventExpr": "MAPID_EVENT1<=index && index <=MAPID_EVENT16", "Source": "src/id/map_id.c",
        "EventSetError": "Sg_IdSetEventID:EventIDのindex指定が無効です。",
        "EventGetError": "Sg_IdGetEventID:EventIDのindex指定が無効です。",
        "DumpEnd": "-" * 14 + "\n", "DumpHeader": "EventId Dump:\n", "DumpFmt": "EventId[%d]=%x\n",
        "EffectTableExpr": "index==0 || index==1", "EffectExpr": "index <= 3",
    })


def battle():
    yield from group("Ms", {
        "BattleInitFmt": "* BTL INIT %x %x %x %x\n",
        "CtbDamageFmt": "CTB DAMAGE %d %d : %d\n",
        "BattlePadFmt": "## BATTLE %x %x\n",
        "BattlePositionCheckFmt": "< check:%d:adj %d dir %d move %d chg %d eff %d\n",
        "BattleErrorFmt": "battle internal error : %s\n",
        "InvalidTargetsFmt": ">>>>> TARGET ERROR CHR %2d : %08x : %3d <<<<<\n",
        "ReelResultFmt": "# REEL%d : %02x %02x %02x : result %2d %2d : com %4x\n",
    })
    yield from group("Sg", {
        "MenuInitFmt": "%d:sgMenu Init\n", "MenuExecFmt": "%d:sgMenu Exec\n",
        "MenuResultFmt": "%d:sgMenu Result = %d\n",
        "PLightDefineFmt": "lgt:%d %f %f %f %f  %x %x %x %d\n",
    })


def string_pool(strings):
    """Align the strings in each diagnostic pool on eight-byte boundaries."""
    for text in strings:
        raw = text.encode("cp932") + b"\0"
        yield raw.ljust((len(raw) + 7) & ~7, b"\0")


def rodata(resolve):
    """Emit the OPM initializers outside the PAL regions and linked contributions."""
    yield from ee_demo_rodata.preview_resources(resolve)
    yield ".rodata", resolve("g_ChrModelVersionExpr") - 8, b"prot\0", "viewer_root"
    for messages in (checks, character, drawing, cache, system, battle):
        for label, message in messages():
            yield ".rodata", resolve(label), message.encode("cp932") + b"\0", "diagnostics"

    # Unreferenced assertion strings beside the corresponding source paths.
    calc = resolve("g_ChrBlkSrcFileName")
    yield ".rodata", calc - 8, b"1\0", "diagnostics"
    warning = "WaterLimitはSuimenの後に指定して下さい"
    yield ".rodata", calc + 24, warning.encode("cp932") + b"\0", "diagnostics"
    yield ".rodata", resolve("g_SgMemUsageSrcPath") - 24, b"sizeof(MCB)==0x10\0", "diagnostics"

    # common.h contributes the same angle check to 26 translation units.
    # Only seven use the check in executable code and reference its strings.
    angles = b"".join(string_pool(["radian value error", "src/common.h", "radian value error=%f"]))
    for label in ("g_ChrAngleExpr", "g_ChCalcAngleExpr", "g_ChFuncAngleExpr", "g_ChAnimAngleExpr",
                  "g_SgPlayerAngleExpr", "g_SgRadianError", "g_ChrEventAngleExpr"):
        yield ".rodata", resolve(label), angles, "angle_checks"
    for following in ("g_ChrJumpDispose", "g_ChrReadTimError", "g_ChDrawHandleExpr", "g_SgMfifoLossFmt",
                      "g_CacheEntryFmt", "g_ChrRomReadSrcFileName", "g_ChTextureHandleExpr",
                      "g_SgDbSrcFileName", "g_SgTestSrcFileName", "g_SgDumpMatrixFmt",
                      "g_MapIdEventExpr", "g_SgIdInitName", "g_SgMenuInitFmt"):
        yield ".rodata", resolve(following) - len(angles), angles, "angle_checks"
    # The remaining unreferenced pools directly precede tables or alignment gaps.
    for address in (0x553978, 0x5539c0, 0x553dd0, 0x553e40, 0x554100):
        yield ".rodata", address, angles, "angle_checks"

    sequence = ["SEQUENCE %d\n", "id=%x\n", "name=%s\n", "nb_label=%d\n", "reserve=%d\n",
                "label=%x\n", "data=%x\n", "label=", "%x,", "\ncode(%x)=", "\n\n"]
    motion = ["MOTION %d\n", "anchor=", "%d,"]
    newline = resolve("g_ChDumpNewline")
    labels = b"".join(string_pool(sequence))
    yield ".rodata", newline - len(labels) - len(angles), angles + labels, "sequence_dump"
    yield ".rodata", newline + 8, b"".join(string_pool(motion)), "motion_dump"
