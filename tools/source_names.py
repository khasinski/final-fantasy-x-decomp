"""Look up a resident source by its old name, proposed name or PAL start."""
import argparse
import csv
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def names():
    with (ROOT / "config/source_names.tsv").open(encoding="utf-8", newline="") as stream:
        for row in csv.DictReader(stream, delimiter="\t"):
            yield Path(row["old_path"]), Path(row["new_path"]), row


def active_names():
    """Only applied renames belong in generated output. Keep proposals out."""
    return {old: new for old, new, _ in names() if old != new and (ROOT / new).is_file()}


def renamed_units():
    """Return the build addresses independently of inferred TU boundaries."""
    applied = {str(p.relative_to("src").with_suffix("")) for p in active_names().values()}
    for line in (ROOT / "config/units.txt").read_text().splitlines():
        if line.strip() and not line.startswith("#"):
            unit, start, end, *_ = line.split()
            if unit in applied:
                yield int(start, 0), int(end, 0), unit


def build_evidence(units, start, end):
    """A fresh estimate can join or split existing build units."""
    return ", ".join("source:" + name for lo, hi, name in units if start < hi and lo < end)


def lookup(query):
    key = Path(query).stem.casefold()
    for old, new, row in names():
        addr = old.stem.rsplit("_", 1)[1].casefold()
        if key in (old.stem.casefold(), new.stem.casefold()) or key.removeprefix("0x").lstrip("0") == addr:
            return old, new, row
    raise KeyError(query)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("query")
    args = parser.parse_args()
    try:
        old, new, row = lookup(args.query)
    except KeyError:
        parser.error(f"no mapped unit for {args.query}")
    current = new if (ROOT / new).is_file() else old
    print(current)
    if current != new:
        print(f"Proposed  {new}")
    elif old != new:
        print(f"Formerly  {old}")
    print(f"{row['basis']}, {row['confidence']} confidence. {row['evidence']}")


if __name__ == "__main__":
    main()
