"""Optional independent check of PAL data fields against the other EE layouts."""
from collections import Counter
from contextlib import ExitStack
import csv
import gzip
from itertools import groupby
from pathlib import Path
from zipfile import ZipFile

from tools import overlay_targets as ov
from tools.relink_effects import FOLDER
from tools.shift_pal import OUT
from tools.status_sections import symbols
from tools.targets import REGISTRY


def check_fields():
    # Match the same effect number and offset. A match only counts if the
    # other resident link places the same symbol at a different address.
    globals_ = {v: n for n, v, _, info, idx in symbols((OUT / "control.elf").read_bytes())
                if idx and info >> 4 == 1 and not n.endswith(".NON_MATCHING")}
    counts = Counter()
    with ExitStack() as stack:
        others = []
        for key, spec in REGISTRY.items():
            if key == "pal" or "layout" in spec or "elf_sha256" not in spec:
                continue
            raw = Path("build/targets", key, "units.elf").read_bytes()
            names = {n: v for n, v, _, _, idx in symbols(raw) if idx}
            archive = stack.enter_context(ZipFile(ov.reference_path(key, spec)))
            others.append((archive, names))
        src = stack.enter_context(gzip.open(FOLDER / "fields.tsv.gz", "rt"))
        for cid, rows in groupby(csv.DictReader(src, delimiter="\t"), key=lambda r: r["file"]):
            filename = f"{int(cid) - ov.FIRST_PAL}.bin"
            images = [(z.read(filename), names) for z, names in others if filename in z.NameToInfo]
            for row in rows:
                value, pos = int(row["value"], 0), int(row["offset"], 0)
                name = row["function"] if row["function"] != "-" else globals_.get(value)
                if not name:
                    continue
                moved = any(pos + 4 <= len(data) and names.get(name) != value
                            and names.get(name) == ov.word(data, pos) for data, names in images)
                if moved != (row["decision"] == "callback"):
                    raise ValueError(f"{cid} {pos:#x}: check {name} against other layouts")
                counts[row["decision"]] += 1
    if not counts["callback"]:
        raise ValueError("Missing callback inventory")
    print(f"{len(others)} other EE layouts, {counts['callback']} callbacks corroborated, "
          f"{counts['preserve']} named candidates without corroboration")


if __name__ == "__main__":
    check_fields()
