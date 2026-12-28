"""Initial values and relocated pointer tables shared by the six sound drivers."""
import math
import struct


# func_009330 cycles through this permutation with an unsigned byte counter.
RANDOM_ORDER = (
    141,   0, 230,  99, 140, 162,  94,  31,  49, 108,  21, 253, 204,  62, 249, 133,
    213, 127,  98,   1, 101,  69, 223, 143, 112, 170,  88, 111,  56,  96,  79, 126,
    105, 239, 124, 171,  12, 206, 201,  66,   8, 214, 252,   5, 232, 247, 151, 222,
     42, 149, 166, 243,  87, 179,  53, 245,  64, 240, 236,   3, 187,  61,  57,  51,
     41, 134, 225, 234,  44,  68, 153,  47,  93, 244, 248,   6, 120, 102,   9, 138,
    189,  35, 155, 221, 208,  65, 246, 136, 205, 255,  83, 203, 229, 207, 231, 144,
     80, 186,  43, 188,   7,  85, 121, 251, 238, 172, 158, 118,  37,  86,  33,  25,
    218, 142, 195, 169,  67, 145, 228,  14,  34, 109, 152,  50,   2, 233, 163, 210,
     28, 237, 129,  13, 159,  45,  84,  36,  23, 110,  39, 104,  95, 123, 117, 182,
    114, 130,  74, 174, 125,  71, 161, 193,  77, 226, 196,  52,  27, 113, 154, 116,
     15, 164, 157,  97, 219,  46,  30,  48, 200, 148,  76, 183, 215,  29, 156,  81,
     54,  16,   4,  70, 185,  26,  22,  20, 115, 122,  11,  78, 147, 128,  90,  73,
    175,  18, 254,  60, 139, 198,  38, 150, 167, 212, 119, 106, 173, 211,  89, 103,
    146,  10,  91,  72, 227, 100, 176, 107, 241, 216, 235, 131, 132, 168,  17, 242,
    192, 190,  63,  82, 209,  40, 184, 250,  24, 199, 177,  32,  58, 178,  19, 197,
    180, 224, 135, 181, 160, 220, 202, 191,  92, 165, 194,  55,  59,  75, 217, 137,
)


def sequence_handlers(version):
    # The first sixteen entries are LFO shapes. Unused sequence opcodes
    # share the same fallback, including 0x49 in the three earliest builds.
    unused = "func_0031B0"
    voice_envelope = "func_00460C" if version >= 0x212 else unused
    return (
        "func_002FEC", "func_003018", "func_003080", "func_003090", "func_0030A8", "func_003090",
        "func_003090", "func_003090", "func_0030C4", "func_0030F4", "func_00317C", "func_003160",
        "func_003190", "func_003160", "func_003160", "func_003160", "func_0031D8", "func_003378",
        "func_0033BC", "func_0035B4", "func_0035C8", "func_003614", "func_0036A4", unused,
        "func_0036D8", "func_003700", "func_003778", "func_0037B8", "func_003830", "func_0038B8",
        unused, unused, "func_003944", "func_003968", "func_0039B0", "func_0039E8",
        unused, unused, unused, unused, "func_003A20", "func_003A44",
        "func_003A7C", "func_003AB4", unused, unused, unused, unused,
        "func_003AE4", "func_003B68", "func_003BF0", "func_003C40", "func_003CB0", "func_003D00",
        "func_003D70", "func_003DC4", "func_003E4C", "func_003E78", "func_003E88", "func_003EA8",
        "func_003EC0", unused, "func_003F7C", "func_003F90", "func_003FA8", "func_00404C",
        "func_004100", "func_0041B4", "func_004268", "func_004320", "func_0043D8", "func_004494",
        "func_004550", voice_envelope, unused, unused, "func_0046EC", "func_0047BC",
        "func_0047D8", "func_004818", "func_004858", "func_004998", "func_0049A0", "func_0049C4",
        "func_004A28", "func_004A88", "func_004B2C", "func_004B5C", "func_004B88", "func_004CC8",
        "func_004CD0", "func_004CF4", "func_004D58", "func_004DB8", "func_004E5C", "func_004E8C",
        "func_004EB8", "func_004F58", "func_004F60", "func_004F84", "func_004FE8", "func_005048",
        "func_0050EC", unused, "func_00511C", "func_005154", "func_005190", "func_0051B0",
        "func_0052B0", "func_005314", unused, unused, "func_005370", "func_00538C",
        "func_0053B0", unused, "func_005474", "func_005490", unused, unused,
        "func_0054B0", "func_0054CC", unused, unused, "func_0054EC", unused,
        unused, unused, "func_005560", "func_0055C8", unused, unused,
        unused, unused, unused, unused, "func_005630", "func_0056FC",
        unused, unused, unused, unused, unused, "func_0031D0",
    )


def rpc_handlers(version):
    default = "func_00FBC8" if version == 0x136 else "func_00FF00"
    entries = (
        default, "func_010100", "func_00FF08", "func_00FF94", "func_010FAC", "func_010FC8",
        "func_010FE4", "func_011018", "func_011CA4", "func_011CCC", "func_011D1C", "func_011E48",
        "func_011F98", "func_011FF4", "func_012478", "func_0124E4", "func_012B14", "func_0129B4",
        "func_01270C", "func_012A08", "func_012A10", "func_012B70", "func_012FB8", "func_012FF0",
        "func_013060", "func_012B4C", "func_0130E0", "func_013254", "func_013388", "func_0133B0",
        "func_012B34", "func_01347C", "func_013504", "func_013544", "func_0135A4", "func_01375C",
        "func_013900", "func_013B80", "func_0135CC", default, "func_00FFCC", default,
        "func_00F34C", "func_010754", "func_010770", "func_0107CC", "func_0105CC", "func_0108F0",
        "func_010934", "func_01097C", "func_010A58", "func_010AF4", "func_010E94", "func_010F00",
        "func_010F90", "func_01104C", "func_011070", "func_0110AC", "func_0110F4", "func_011128",
        "func_0113AC", "func_01115C", "func_011180", "func_0111B4", "func_0112EC", "func_0113D0",
        "func_011494", "func_011594", "func_011C4C", "func_011BF8", "func_011A60", "func_011A8C",
        "func_011B20", "func_011B44", "func_011B8C", "func_011BB0", "func_0117D4", "func_011A40",
        "func_011AE0", "func_012174", "func_011E14", "func_011F44", "func_011E6C", "func_012078",
        "func_0120F0", "func_0121BC", "func_01220C", "func_0122E8", "func_012338", "func_0123B0",
        "func_012400", "func_012284", "func_0124C0", "func_0126B4", "func_012504", "func_012580",
        "func_012A7C", "func_012AC8", "func_0127B0", "func_012904", "func_0125C0", "func_0125E4",
        "func_01262C", "func_012650", "func_01272C", "func_01275C", "func_012698", default,
    )
    if version == 0x136:
        return tuple(name for name in entries if name not in ("func_0105CC", "func_01097C", "func_012698"))
    return entries


def threads(version):
    # S_ThreadDesc entry, semaphore storage, initial priority. The two
    # threads started directly by the module have no semaphore.
    yield "func_014088", None, 9
    yield "func_014164", None, 9
    yield "func_014240", "D_05A128", 9
    yield "func_0143D8", "D_019318", 9
    yield "func_014490", "D_019320", 9
    yield "func_014788", "D_01937C", 9
    yield "func_01488C", "D_019378", 9
    yield "func_01499C", "D_05A120", 9
    yield "func_0149F4", "D_05A124", 9
    yield "func_014BA4", "D_019348", 9
    yield "func_01544C", "D_01939C", 9
    yield "func_01554C", "D_019368", 9
    if version >= 0x212:
        yield "func_0157C8", "D_06D238", 9
        yield "func_015874", "D_06D240", 9
        yield "func_015928", "D_06D24C", 9
        yield "func_0159E4", "D_06D25C", 9
    yield "func_000BCC", "D_019330", 120
    yield "func_0146C8", "D_019398", 9
    if version <= 0x212:
        yield "soundLogThread", "soundLogSema", 9


def pan_gain(i):
    # 8.8 gain. The opposite channel uses the same table in reverse.
    if i < 64:
        return 256 - ((64 - i) ** 2 + 15) // 16
    if i < 128:
        return (256 * 64 - (i - 64) * 75) // 64
    if i == 128:
        return 182
    return max(0, (191 - i) * 182 // 64)


MODULE_INFO = 0x22F0


def initializers(version, base, module_name, sbss_size, functions, symbols):
    """Build .data and emit an R_MIPS_32 for each initialized pointer."""
    def address(name):
        # PAL globals use their addresses as names in the shared C source.
        if version == 0x214:
            return int(name.removeprefix("D_"), 16)
        return symbols[name]

    rpc = rpc_handlers(version)
    workers = list(threads(version))
    rpc_start = 0x2364
    thread_start = rpc_start + 4 * len(rpc)
    size = (thread_start + 16 * len(workers) + 15) & -16
    bss = (base + size + sbss_size + 15) & -16
    data = bytearray(size)
    relocs = []

    def words(offset, *values):
        struct.pack_into(f"<{len(values)}I", data, offset, *values)

    def pointers(offset, *values):
        words(offset, *values)
        relocs.extend((base + offset + i * 4, 2) for i in range(len(values)))

    words(0x10, *(round(65536 * math.sin(i * math.pi / 512)) for i in range(512)))
    pointers(0x810, *(functions[n] for n in sequence_handlers(version)))
    words(0x1A54, 128)
    effects = bss + 0x300
    stream = effects + 24 + 0x40000 + 2056
    pointers(0x1A78, effects, effects + 24, effects + 24 + 0x40000)
    pointers(0x1AA0, stream, stream + 16, stream + 0xF0)
    # SPU effect work areas, semitone ratios and 1/256 semitone steps.
    words(0x1AB8, 0x80, 0x26C0, 0x1F40, 0x4840, 0x6FE0, 0xADE0, 0xF6C0, 0x18040, 0x18040, 0x3C00)
    words(0x1AE0, *(int(131072 * 2 ** (i / 12)) for i in range(12)))
    words(0x1B10, *(int(65536 * 2 ** (i / 3072)) for i in range(256)))

    # Circle of fifths and the corresponding signed chromatic alterations.
    words(0x1F10, 11, 4, 9, 2, 7, 0, 5, 10, 11, 0, 5, 10, 3, 8, 1, 6,
          25, 30, 23, 28, 33, 26, 31, 24, 34, 26, 31, 24, 29, 34, 27, 32)
    flats = [0, 0, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0]
    sharps = [0, 1, 0, 0, 0, 0, 1, 0, 1, 0, 0, 0]
    struct.pack_into("<48b", data, 0x1F90, *(flats * 2 + sharps * 2))
    struct.pack_into("<256B", data, 0x1FC0, *RANDOM_ORDER)
    struct.pack_into("<256H", data, 0x20C0, *(pan_gain(i) for i in range(256)))

    pointers(MODULE_INFO, module_name)
    words(MODULE_INFO + 4, version)
    read_buffer = address("D_05CB70")
    file_paths = address("D_06CB70")
    pointers(0x22F8, *([read_buffer - 0x2100] * 3), read_buffer, file_paths, file_paths + 256, file_paths + 512)
    words(0x2334, 0x30C)
    words(0x2344, 256)
    # SPU ADPCM loop block with all sample nibbles at positive full scale.
    struct.pack_into("<BB14B", data, 0x2354, 0, 7, *([0x77] * 14))
    pointers(rpc_start, *(functions[n] for n in rpc))
    for i, (entry, sema, priority) in enumerate(workers):
        desc = thread_start + 16 * i
        pointers(desc, functions[entry])
        if sema:
            pointers(desc + 4, address(sema))
        words(desc + 12, priority)
    return bytes(data), relocs
