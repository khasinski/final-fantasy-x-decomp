"""Reapply reviewed filenames to the PAL link order without inferring new cuts."""
import argparse
from pathlib import Path
import sys

if not __package__:
    sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from tools.source_names import ROOT, names

CONFIG = ROOT / "config"
UNITS = CONFIG / "units.txt"


def overrides():
    """Only explicit starts can move a reviewed unit outside its old directory."""
    result = {}
    for line in (CONFIG / "modules.tsv").read_text().splitlines():
        if not line or line.startswith("#"):
            continue
        lo, hi, _, rules, _ = line.split("\t")
        for rule in rules.split(","):
            if not rule.startswith("0x"):
                continue
            address, directory = rule.split("=")
            start = int(address, 0)
            if start in result or not int(lo, 0) <= start < int(hi, 0):
                raise ValueError(f"Invalid or repeated module override at {address}")
            result[start] = Path(directory)
    return result


def render_units(text):
    # The final hex component is the PAL start even for an assembler split.
    mapped = {int(old.stem.rsplit("_", 1)[1], 16): (old, new) for old, new, _ in names()}
    dirs = overrides()
    lines = []
    for line in text.splitlines():
        if line and not line.startswith("#"):
            unit, fields = line.split("\t", 1)
            start = int(fields.split()[0], 0)
            if start in mapped:
                old, new = mapped.pop(start)
                directory = dirs.get(start, old.relative_to("src").parent)
                if Path("src") / directory / new.name != new:
                    raise ValueError(f"Module rules and name map disagree at {start:#x}")
                unit = str(new.relative_to("src").with_suffix(""))
                line = unit + "\t" + fields
            if start in dirs and Path(unit).parent != dirs[start]:
                raise ValueError(f"Unexpected directory for {unit} at {start:#x}")
        lines.append(line)
    if mapped:
        raise ValueError(f"Missing PAL unit at {min(mapped):#x}")
    return "\n".join(lines) + "\n"


def update(path, text, check):
    if path.read_text() != text:
        if check:
            raise SystemExit(f"Stale paths in {path.name}")
        path.write_text(text)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--check", action="store_true")
    update(UNITS, render_units(UNITS.read_text()), parser.parse_args().check)
