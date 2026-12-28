"""Diagnostic messages used by the September preview alongside its demo resources."""

from tools import ee_demo_rodata, ee_opm_rodata
from tools.ee_opm_rodata import group


def startup():
    for label, status in (("Status", "POPSTATUS"), ("MapStatus", "POPMAPSTATUS")):
        yield "g_TkPop" + label, "TK:" + "=" * 35 + status + "\n"

    warning = "!" * 28
    messages = {
        "ParseStartMap": "parse startmap info.:",
        "UserName": "Username:%s",
        "StartMapOpenError": "OPEN ERR",
        "RemoveScene": "Remove Scene",
        "OutputEncount": "Output Encount",
        "RemoveWindow": "Remove Message Window",
        "RemoveWindowDone": "Remove Message Window Done",
        "NoEvent": "No Event Initialize",
        "RemoveSceneDone": "Remove Scene Done",
        "InitScene": "Init Scene:%d",
        "SetupEvent": "EventSetUp",
        "ReadNB": "\tNonBlockRead:GRP=%d/IDX=%d/ADRS=%p",
        "MapLoaded": "Read Event Mapinfo",
        "FontLoaded": "Read Base FTC",
        "InitCallback": "InitSa Callback:%d",
        "InitCallbackDone": "InitSa Callback Done",
        "InitStartMap": "InitStartMap",
        "ShoutFile": "Shout File:%p:%d:",
        "BattleMusicSize": "Read Battle Music File:%d",
        "BattleMusicTooLarge": f"{warning} Battle Music Score too large.{warning} ",
        "WaveSector": "Sound Get Sector Pos:%d",
        "MusicSector": "Sound Music Get Sector Pos:%d",
        "InitSave": "SAVE WORK INIT",
        "LoadVibrate": "Load Vibrate",
        "Init": "TK INIT",
        "InitStart": "TK INIT START",
        "InitWorkDone": "InitWork Done",
        "Deci2Result": "TkDeci2:Init result%d",
        "ReadControllerDone": "Read Controler Done",
        "ToStart": "TO Init Start",
        "ToDone": "TO Init Done",
        "ReadFont": "TO Read Init File",
        "AtelStart": "ATEL Init Total",
        "AtelDone": "ATEL Init Done.",
    }
    for action in ("Disable", "Enable"):
        messages[action + "Font"] = f"{action} Debug Font(S-JIS)"
        messages[action + "FontDone"] = messages[action + "Font"] + " Done."
    for label, operation in (("ReadShout", "ReadSoundShoutFile"), ("ReadBattle", "ReadSoundBattleMusicFile"),
                             ("InitSoundSave", "SoundSave")):
        messages[label] = "TkInit" + operation
        messages[label + "Done"] = messages[label] + " Done"
    for resource in ("Wave", "Music"):
        messages[f"Init{resource}Hdd"] = f"TkInit{resource}InfoHdd"
        messages[resource + "Filename"] = f"HDD/{resource}Filename:%s"
        messages[f"Init{resource}HddDone"] = f"TkInitSoundSet{resource}Info Done."
    for label, message in group("TkMsg", messages):
        yield label, "TK:" + message + "\n"

    yield "g_TkConfigName", "FFXCONFIG"
    yield "g_TkMsgReadConfig", "ReadConfig Start\n"
    yield "g_TkMsgReadConfigDone", "ReadConfig Done\n"
    yield "g_TkMsgConfigRule", "=" * 54 + "\n"
    for label, setting in (("Print", "printf"), ("Cd", "cd read"), ("Movie", "movie read"),
                           ("Dvd", "DVD printf cut"), ("Menu", "Menu Debug"), ("Assert", "yi Assert"),
                           ("Mute", "MusicMute"), ("Boot", "BootType"), ("Thread", "ThreadMode")):
        yield "g_TkMsgConfig" + label, f"\tFFXCONF:{setting:<14}:%d\n"


def event_messages():
    for effect in ("Edge", "Ripple", "Bubble"):
        for state in ("On", "Off"):
            yield "g_AtelTrace" + effect + state, f"TK:op_et_bindeff2_{effect.lower()}_{state.lower()}_all()\n"
    yield from group("AtelTrace", {
        "ShapeEnable": "TK:SHAPE DRAW:%d\n",
        "WeaponInvisible": "TK:MsInvisible charno = %d / flag = %d\n",
        "HddMode": "TK:HDD mode %d\n",
        "HideEvent": "TK:Ch_SetHideEvent(elem:%d):%d/0x%x/flag = %d\n",
        "ForceHideOff": "!" * 18 + "TK:FORCE HIDE OFF:%d" + "!" * 16 + "\n",
        "InitAbilityMap": "TK:Init Abilimap Work/ mode = %d\n",
        "InitAbilityMapDone": "TK:Init Abilimap Work Done.\n",
        "VibrateMask": "TK:MASK:Vibrate:%d\n",
        "MenuEnter": "TK:Remove Event Effect\n",
        "ForcePlaceId": "TK:FORCESAVEPOS:%d\n",
        "ClearPlaceId": "TK:FORCESAVEPOS CLEAR\n",
        "InvalidSaveDic": "TK:SAVEDIC:Max Over\n",
    })


def card_messages():
    yield from group("Tk", {
        "McSetPosFmt": "TK:Set File Load Pos:port = %d / pos = %d\n",
        "McClearPosFmt": "TK:Clear Load Filepos/ lastport = %d\n",
        "McInitOk": "MC Init Done.\n",
        "McInitFail": "MC Init Fail.\n",
        "McServOld": "Too old mcserv.irx\n",
        "McManOld": "Too old mcman.irx\n",
        "McInitError": "MC Error.\n",
        "McResultFmt": "Result = %d\n",
        "McSyncMsg": "McSync\n",
        "OpenErrorMsg": "open error\n",
        "EntryNameFmt": "ENTRYNAME:%s\n",
        "IopModuleFmt": "SG:loding module.. %s...",
        "IopErrorFmt": "ERROR! result=%d\n",
        "IopDoneMsg": "done.\n",
        "IopHddFmt": "TK:hdd_module_load_set = %d\n",
    })


def battle_messages():
    for label, message in ee_opm_rodata.battle():
        if label.startswith("g_Ms"):
            yield label, message
    for side, actor, arrow, handle in (("Into", "chr", ">", ""), ("From", "act", "<", " h%2d")):
        yield f"g_Ms{side}WeaponFmt", f" {actor} %2d:wp%3d bind%2d id %4x handle %x work %2x\n"
        yield f"g_Ms{side}ActorFmt", f" {actor} %2d:pc%3d type %d id %4x handle %6x work %2x{handle}"
        yield f"g_Ms{side}IndexFmt", f" {arrow} %2d\n"
    yield from group("Ms", {
        "BattleMemInitFmt": "* BTL MEM INIT\n",
        "CdFileModeFmt": "<------- cd file mode %s ------->\n",
        "LocalFileModeFmt": "<------- local file mode %s ------->\n",
        "EffectInitFmt": "* EFFECT INIT\n",
        "EncGroupsFmt": "ALL GROUP %d\n",
        "EncMemberFmt": "FLD %03d BTL %02d ENC %d/%d GRP %d\n",
        "EncTotalFmt": "ALL SCENE %d SUM %d\n",
        "BattleSceneMissingFmt": "\nerror [%d:%s]\n",
        "BattleSceneLoadedFmt": "\nread [%d:%s] %d:%d:%d map <%d>:%x\n",
        "BattleEncountExeFmt": "# encount battle %d %d %f\n",
        "BattleLabelExeFmt": "# event battle %d %d %d\n",
        "BattleExeClearFmt": "++ BTL EXE CLEAR %d ++\n",
        "BindWeapon": "--",
        "BindBlank": "  ",
        "BindParty": ">>",
        "BindModel": "> ",
        "BindNewline": "\n",
        "SceneMessageFmt": "** MESSAGE %x %x : %x : flag %d **\n",
        "SceneLandFmt": "############# riku #############\n",
        "SceneWaterFmt": "############# umi #############\n",
        "MonsterFileMissingFmt": "\nerror [%d:%s]\n",
        "MonsterFileSharedFmt": "monster same data %x %d=%d\n",
        "MonsterFileReadFmt": "> read [%d:%s] a%d %d : %x %x\n",
        "MonsterAttachFmt": "> monster set %2d %x\n",
        "WeaponReadFileFmt": "# weapon %s:%d : chr %d :%d:%d\n",
        "FootReadFileFmt": "# foot data %d %s\n",
        "PlayerReadModelFmt": "* read model chr %d model %x\n",
        "PlayerReadFmt": "* read chr %d model %x mode %d : G%d :a %d\n",
        "MonsterRegistEndFmt": "* mon regist end %d:%x model %x motion %x\n",
        "WeaponMotionFmt": "# weapon %d:%d:%4x motion\n",
        "WeaponModelFmt": "# weapon %d:%d:%4x\n",
        "CameraFreeFmt": "* CAMERA FREE\n",
        "NotBattleMessage": "NOT BATTLE\n",
        "ChrPurgeFmt": "++ free chr %2d packet\n",
        "ChrDisposeFmt": "++ free chr %2d handle %x\n",
        "ChrDisposeResourcesFmt": "** free chr %2d:%x model%1d %4x motion%1d %4x:%1d\n",
        "FreeChrFmt": "** free chr %2d %4x:%4x handle %x\n",
        "CreatePacketFmt": "# create packet %d : %x %d\n",
        "CreatedPacketFmt": "# created\n",
        "ChrInfoFreeFmt": "# chr info free %d\n",
        "ChrRegistFmt": ("* chr %02d model %x:%x handle %x new %d vs %d:%x:%x hit %d\n"
                         "* pos %d:%d %f,%f,%f : G%d H%f : MAP %d\n"),
        "ChrHandleWarningFmt": "WARNING : %x %x\n",
        "DetachWeaponFmt": "# detach weapon %x %d\n",
        "ReflectStatusFmt": "REFLECT %d C%d A%d : ",
        "ReflectCasterFmt": "%2d>%2d>%2d\n",
        "ReflectTargetFmt": "%2d>%2d>%2d %08x\n",
    })


def command_messages():
    yield from group("DmgCalc", {
        "StatusFmt": "G%1d:%1d W%1d:%1d S%1d:%1d L%1d:%1d * st%1d gd%1d ms%1d lm%1d * GD%1d MS%1d\n",
        "CommandFmt": "COM %d>%d calc %d pow %d rs %d:%d tgt %x:%x\n",
        "ValuesFmt": "DMG HP%d MP%d CTB%d\n",
    })
    for name in ("Command", "Input"):
        cue = name.lower() + " cue"
        extra = " : ctb %d" if name == "Input" else ""
        yield f"g_Ms{name}CueRegistFmt", f"* {cue} regist chr %d mode %d lv %d>%d\n"
        yield f"g_Ms{name}CueInsertFmt", f"* {cue} insert chr %d mode %d lv %d>%d pos %d\n"
        yield f"g_Ms{name}CueDeleteFmt", f"* {cue} delete chr %d pos %d lv %d>%d res %d{extra}\n"
    yield from group("Ms", {
        "BribeFormat": "wairo %d<%d : %d\n",
        "ThreatMotionClearFmt": "* threat motion clear %d\n",
        "BattleAbortFmt": "force battle interrupt ! %x\n",
        "BattleResultFmt": "end battle %d : %d : %d\n",
        "BattleRequestFmt": "## BATTLE EXE %d %d %d\n",
        "EffectFreeFmt": "# effect free\n",
        "EffectReflectFmt": "# reflect %d %d\n",
        "StatusEffectStartFmt": "# stat chr %d : %x : %d pos %d %x\n",
        "StatusEffectEndFmt": "# stat clear chr %d : %x pos %d data %d %x\n",
        "ParseCommandFmt": "COM %x : %x\n",
        "ParseCameraFmt": "+ camera %d com %x : tag %d %d\n",
        "PartyChangeFmt": "* party change %d > %d : %d\n",
        "DirectionStartFmt": "WARN : chr  %d dir %d start %f < %f\n",
        "DirectionAngleFmt": "WARN : near %d mode %d theta %f\n",
        "DirectionFramesFmt": "WARN : %d %d %d : %d\n",
        "BadCommandCueFmt": "* command cue search chr %d lv %d pos %d\n",
        "BadInputCueFmt": "* del input cue search chr %d lv %d pos %d\n",
        "RewardApFmt": "PLY %d GET %d\n",
        "RewardGilFmt": "GILL %d\n",
        "RewardOwnerFmt": " USER %d A %d %d/%d ",
        "RewardGearFmt": " CHR %d:%d CALC%d POW%d CRIT%d : CAP%d %dr%d : ABL%d %dr%d\n",
        "RewardFixedAbilityFmt": "< WP %d %04x : cate %d\n",
        "RewardAbilityFmt": "< WP %d %04x : %d : cate %d\n",
        "RewardOverkillFmt": "< OVER KILL ",
        "RewardValueFmt": "< GILL %d AP %d\n",
        "RewardItemRateFmt": "< ITEM%d  : %d<%d ",
        "RewardItemFmt": "T%d:%d %x:%d\n",
        "RewardNoItemFmt": "\n",
        "RewardEquipRateFmt": "< WEAPON : %d<%d",
        "SepTransferFmt": "> TRANS SEP %d A %x S %d : %c \n",
        "WaveTransferFmt": "> TRANS WD %d A %x S %d : %c \n",
        "WaveStandbyFmt": "> TRANS WD2 %d\n",
        "SoundTransferDoneFmt": "> TERMINATE %d type %d st %d am %d\n",
        "WeaponDisposeFmt": "* wep dispose handle %x model %x motion %x type %d org %d : %x\n",
        "WeaponExchangeFmt": "* exchange weapon %2x:%4x > %2x:%4x : chr %2d : handle %4x model %4x\n",
        "MemCheckSumFmt": "# MEM REGIST %x MAX %x REST %x\n",
        "EffectSignalFmt": "+ SIGNAL %2d : %2d %2d : %d +\n",
        "RegMotionSetupFmt": "* reg motion setup\n",
        "RegMotionReadFmt": "* reg motion start %d %d\n",
        "RegMotionDisposeFmt": "* reg motion dispose %x %d\n",
        "MotBinHeaderFmt": "[ CHR %2d : %d : %d ]\n",
        "MotBinEntryFmt": " motion %d/%d : %02x : %04x\n",
        "MotBinFrameFmt": "  frame %d/%d : %d : data %d remove %d : %04x\n",
        "MotBinIndent": "    ",
        "MotBinValueFmt": "%02x ",
        "MotBinRemoveSep": ": ",
        "MotBinNewline": "\n",
        "LimitToApFmt": "# lm2ap %d : %d * %d / %d\n",
        "RikkuPrepareReadEnd": "* prepare read end\n",
        "RikkuPrepareReadFmt": "* prepare read %x\n",
        "LoveDebugFmt": "love %d : f%d j%d d%d s%d : %d\n",
        "TargetCasterFmt": ": CAST %08x : %02d H %8x\n",
        "TargetEntryFmt": ": %d/%d : %02d H %8x\n",
    })


def rodata(resolve):
    """Emit the shared preview resources and the remaining traces outside linked string pools."""
    yield from ee_demo_rodata.rodata(resolve)
    for messages in (startup, event_messages, battle_messages, command_messages, card_messages):
        for label, message in messages():
            yield ".rodata", resolve(label), message.encode("ascii") + b"\0", "diagnostics"

    # These three unreferenced literals follow their companion strings, aligned on eight bytes.
    for label, offset, message in (
        ("g_MsBattleInitFmt", 24, "add %d bytes "),
        ("g_MsNotBattleMessage", 16, "notbtl"),
        ("g_TkPadIllegalControllerFmt", 40, "FFX pad:Illigal Controler Code(2):%d\n"),
    ):
        yield ".rodata", resolve(label) + offset, message.encode("ascii") + b"\0", "diagnostics"
