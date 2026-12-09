"""Compare the four target group initializers with their retail implementations on the EE."""
import argparse
import importlib.util
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
SUPPORT = ROOT / "wip/game/op/check_002CBCC0"
SPEC = importlib.util.spec_from_file_location("ee_fixtures", SUPPORT / "overlay_fixture.py")
EE = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(EE)
LAYOUTS = {
    9199: (0xE198, 1124),
    9208: (0x10380, 1192),
    9653: (0xD728, 1180),
    9657: (0xD438, 1192),
}


def run(cid, args):
    folder = ROOT / f"overlays/wip/{cid:05}"
    special_center = cid in (9208, 9657)
    suffix = "init_target_group" if special_center else "target_init"
    wrapper = folder / f"ovl_{cid:05}_{suffix}.c"
    header = wrapper.read_text().split('#include "../target_group_init.inc.c"')[0]
    source = (ROOT / "overlays/wip/target_group_init.inc.c").read_text()
    header = header.replace("func_01B0E198 ", "TARGET_GROUP_INIT ")
    source = source.replace("func_01B0E198(", "TARGET_GROUP_INIT(")
    if special_center:
        # The fixture discovers callback addresses before C preprocessing.
        source = source.replace("func_01B11998", "height_query")
    if cid == 9199:
        header += "#define TARGET_GROUP_INIT func_01B0E198\n#define NODE_VTABLE D_01B09EF0\n"
    header += "#define MsGetTargetList func_001E53D0\n#define MsGetChrScale func_001B6B40\n"
    if cid in (9199, 9208):
        header += "#define DRAW_TABLE D_01B00AB0\n"
    EE.compare(cid, args, *LAYOUTS[cid], header, source, "TARGET_GROUP_INIT", set(),
               HERE / "driver.c", SUPPORT / "seeded_entry.s", 128, 0x11,
               includes=(ROOT / "overlays/effect_character.h", ROOT / "overlays/target_group.h", ROOT / "overlays/p6_overlay.h", ROOT / "overlays/vector_ops.h",
                         ROOT / "overlays/transform_node_init.h", ROOT / "overlays/character_node_init.h"))


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("bios", type=Path)
    parser.add_argument("--pcsx2", type=Path, default=Path("/Applications/PCSX2.app/Contents/MacOS/PCSX2"))
    parser.add_argument("--control", action="store_true")
    parser.add_argument("--container", choices=LAYOUTS, type=int)
    args = parser.parse_args()
    for cid in ([args.container] if args.container else LAYOUTS):
        print(f"Overlay {cid}", flush=True)
        run(cid, args)
