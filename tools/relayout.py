"""Refresh PAL unit paths, splat segments and source annotations in the TU study."""
import argparse
from pathlib import Path
import sys

if not __package__:
    sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from tools.mk_units import CONFIG, UNITS, render_units, update
from tools.source_names import build_evidence, renamed_units

YAML = CONFIG / "SCES_504.90.yaml"
STUDY = CONFIG / "tu_map.tsv"


def segments(yaml, units):
    head = yaml[:yaml.index("subsegments:") + len("subsegments:")]
    tail = yaml[yaml.index("      - [0x201500, data, data]"):]
    rows = ["      - [0x1000, asm, text]"]
    for line in units.splitlines():
        if not line or line.startswith("#"):
            continue
        unit, start, end, *_ = line.split()
        # crt0 is the startup assembly above. Data-only objects have no text.
        if unit != "sdk/crt0" and int(start, 0) < int(end, 0):
            rows.append(f"      - [{int(start, 0) - 0xff000:#x}, c, {unit}]")
    return "\n".join([head, *rows, tail])


def annotate(study, units):
    rows = []
    for line in study.splitlines():
        if line.startswith("tu_"):
            fields = line.split("\t")
            evidence = fields[6].partition("; source:")[0]
            paths = build_evidence(units, int(fields[3], 0), int(fields[4], 0))
            fields[6] = "; ".join(filter(None, (evidence, paths)))
            line = "\t".join(fields)
        rows.append(line)
    return "\n".join(rows) + "\n"


def refresh(check):
    units = render_units(UNITS.read_text())
    update(UNITS, units, check)
    update(YAML, segments(YAML.read_text(), units), check)
    update(STUDY, annotate(STUDY.read_text(), list(renamed_units())), check)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--check", action="store_true")
    refresh(parser.parse_args().check)
