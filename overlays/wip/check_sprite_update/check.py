"""Compare the sprite updates against their retail EE implementations."""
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
    9114: (0x10198, 1532, 0xFFE0, 0x107D0, 0xE80, 0xEC0),
    9614: (0xF9C0, 1532, 0xF808, 0xFFF8, 0xE80, 0xEC0),
    9115: (0x72D0, 1600, 0x7118, 0x7948, 0x9B0, 0x9F0),
}

def run(cid, args):
    start, size, spawn, release, projection, world = LAYOUTS[cid]
    unit = f"ovl_{cid:05}_{start:x}.c"
    source = (ROOT / f"overlays/group11/{cid:05}" / unit).read_text()
    if '#include "../../update_spawn_particles.inc.c"' in source:
        shared = (ROOT / "overlays/update_spawn_particles.inc.c").read_text()
        for line in source.splitlines():
            if line.startswith("#define "):
                _, macro, symbol = line.split()
                shared = shared.replace(macro, symbol)
        source = shared
    emitter_header = ("group11/09115/sprite_emitter.h" if cid == 9115
                      else "directional_sprite_emitter.h")
    declarations = f'#include "../overlays/{emitter_header}"\n#include "vu0.h"\n'
    implementation = source[source.index("extern void *D_01B00048;"):]
    aliases = {"UPDATE": ("func", start), "SPAWN": ("func", spawn),
               "RELEASE": ("func", release), "PACKET": ("D", 0x48),
               "PROJECTION": ("D", projection), "WORLD": ("D", world)}
    header = declarations + f"\n#define CONTAINER {cid}\n#define eff_sin_t D_004F4610\n"
    for alias, (kind, offset) in aliases.items():
        name = f"{kind}_{0x1B00000 + offset:08X}"
        header += f"#define {alias} {name}\n"
        implementation = implementation.replace(name, alias)
    EE.compare(cid, args, start, size, header, implementation, "UPDATE", set(),
               HERE / "driver.c", SUPPORT / "seeded_entry.s", 128, 0x11)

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
