"""Ordered string pools of the sound driver translation units."""

MODULE = "IopSoundDriver"

BUILD_TIMES = {
    0x136: "2001/06/02 (Sat)  18:19:04",
    0x20B: "2001/09/19 (Wed)  19:23:31",
    0x20D: "2001/09/26 (Wed)  15:24:39",
    0x212: "2001/10/19 (Fri)  20:15:11",
    0x213: "2001/10/24 (Wed)  12:07:27",
    0x214: "2001/10/29 (Mon)  21:04:57",
}

BLUE = "\033[7;34m"
RESET = "\033[0m"
SOUND = BLUE + "Sound" + RESET + ":"
ERROR = "\033[4;31m"
GREEN = "\033[0;32m"


def messages(version):
    """Emit 4-byte aligned string literals, aligning each original unit to 16."""
    pool = bytearray()

    def align():
        pool.extend(bytes(-len(pool) % 16))

    def emit(*strings):
        for text in strings:
            pool.extend(text.encode("ascii") + b"\0")
            pool.extend(bytes(-len(pool) % 4))

    emit("%s%sWave is not Entry. (wave%4.4u)%s\n", SOUND, ERROR, RESET,
         "%s%sSe Data is not Entry. (%4.4u)%s\n",
         "%s%sSe Data is not Entry. (se%6.6u.sep)%s\n",
         "%s%s**** SPU-DMA use now. **** Music%s\n", GREEN)
    align()
    emit("%s%sSPU Sort Start.%s\n", SOUND, GREEN, RESET,
         "\033[0;35m", "\033[0;36m", "\033[0;34m", "%s%sSPU Sort End.%s\n",
         "%s%sWave Delete. (wave%4.4u)%s\n", "\033[4;34m",
         "%s%sWave Entry Over !!%s\n", ERROR, "%s%sWave Entry. (wave%4.4u)%s\n",
         "%s%sNOT HAVE SPU FREE AREA (WAVE%4.4u:0x%6.6X need).%s\n", "\033[7;31m",
         "%swave/wave%4.4u.wd", "%s%sWave-Header was broken.(%4.4d:%8.8X)%s\n",
         "%s%s  Sector = 0x%8.8X(%d) : %8.8X(%d)%s\n")
    if version >= 0x212:
        emit("SpuVoiceTransSize = %d %d\n")
    wave_missing = "%s%sThis Wave did not Find.(%d)%s\n"
    emit(wave_missing)
    dma_debug = version in (0x20D, 0x212)
    if dma_debug:
        emit("BattleWaveCallback %d %8.8X.\n")
    emit("%s%sWave-Header was broken.(%4.4d:%8.8X)R%s\n")
    if dma_debug:
        emit("BattleWave-0.\n")
        if version == 0x212:
            emit("DMA-0 %d %d\n", "DMA-1 %d %d\n")
        emit("BattleWave-1.\n", "BattleWave-9.\n")
    emit("%s%sSep Entry Over !!%s\n", "%ssave/block/se%3.3u.seb",
         "%s%sMusic-Header was broken.%s\n", "%smusic/data/music%3.3u.bgm",
         "%s%sMusic Score is Size-Over !! (0x%x)%s\n")
    align()

    emit("%svoice/data/%s", "%sstream/vag/data/%s",
         "%s%s**** SPU-DMA use now. **** VagStream%s\n", SOUND, GREEN, RESET)
    for stream in ("Vag", "Battle", "Shout"):
        emit(f"""%s%s{stream}StreamingStart: This data format isn't "VAG-STREAM".%s\n""")
        if stream == "Vag":
            emit(ERROR)
    if version == 0x136:
        emit("%sDigital Play Core : %d\n")
    emit("%s%s**** SPU-DMA use now. **** StraightStream%s\n")
    align()

    name_offset = len(pool)
    emit(MODULE)
    if dma_debug:
        emit("DMA-0: %d, %8.8X, %8.8X\nDMA-1: %d, %8.8X, %8.8X\n")
    emit("host0:%s", "/", "%s", BUILD_TIMES[version],
         "%s%sMUSIC PLAY : Music-Data was not entry. (MUSIC%3.3u.BGM)%s\n", SOUND, ERROR, RESET,
         "%s%sMUSIC PLAY : Wave-Data was not entry. (MUSIC%3.3u.BGM)%s\n",
         "%sSifDMA Send. %d %d 0x%8.8X 0x%8.8X\n",
         "\n%s********  SE PLAY INFORMATION  ********\n",
         "%s TRACK : SE           : Vol  : Pan : Pri : Attr : STATUS\n",
         "%s    %2d : se%6.6d.sep : %4d : %3d : %3d : 0x%2.2X : play : 0x%8.8X\n",
         "%s    %2d : %12d : %4d : %3d : %3d : 0x%2.2X : play : 0x%8.8X\n",
         "%s    %2d : ------------ :      :     :     :      : stop\n", "\n",
         "\n%s********  SE SEPARATE INFORMATION  ********\n",
         "%s SE           : IOP      : SIZE     : WAVE : STATUS\n",
         "%s se%6.6u.sep : 0x%6.6X : 0x%6.6X : %4.4u : play\n",
         "%s se%6.6u.sep : 0x%6.6X : 0x%6.6X : %4.4u : stop\n",
         "%s\n%s Total = %d\n\n",
         "\n%s********  WAVE INFORMATION  ********\n",
         "%s WAVE     : SPU      : SIZE     : FREE     : HISTORY\n",
         "%s wave%4.4u : 0x%6.6X : 0x%6.6X : 0x%6.6X : %d\n",
         "%s -------- : 0x%6.6X : 0x%6.6X : 0x%6.6X :\n",
         "%s\n%s Total = %d, Max Free Memory = 0x%6.6X\n\n")
    if version == 0x214:
        emit("IopStackPointer : Start    Now      Max      Continuous\n",
             "                : %8.8X %8.8X %8.8X %8.8X\n\n")
    emit("\n%s********  MUSIC INFORMATION  ********\n",
         "%s MUSIC        : WAVE            : IOP      : SIZE     :    : VOL. : STATUS\n")
    for status in ("%4d : play", "     : stop"):
        for location in ("---------", "ON MEMORY"):
            emit(f"%s music%3.3u.bgm : %4.4u({location}) : 0x%6.6X : 0x%6.6X : %2d : {status}\n")
    if version <= 0x212:
        emit("%sWave Read Start.\n")
    emit(wave_missing)
    if version <= 0x212:
        emit("%sWave Read End.\n", "%sWave-P Read Start.\n", "%sWave-P Read End.\n",
             "%sWave Receive Start.\n", "%sWave Receive End.\n", "%sSep Setting Start. (%d)\n")
    emit("%s%sSE-Sep Size Error.(se%6.6d:0x%8.8X)%s\n",
         "%s%sSE-Sep-Header was broken.(Remain:%d)%s\n")
    if version <= 0x212:
        emit("%sSep Setting End.\n", "%sDigital Arrange   : %d %d\n")
    if version == 0x214:
        emit(" ID       : ADDRESS : StackAddr : StackSize\n",
             " %8d :  %6.6X :    %6.6X :    %6.6X\n")
    emit("%s%sSound Module Called Terminate.%s\n", BLUE)
    align()
    return bytes(pool), name_offset
