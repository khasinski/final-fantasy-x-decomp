#!/usr/bin/env python3
"""Write config/symbol_addrs.txt and the splat segment list from config/funcs.txt and config/units.txt."""
import os
from pathlib import Path
import sys

if not __package__:
    sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from tools.relayout import segments

funcs = [(n, int(a, 16), int(s, 16)) for n, a, s in (l.split() for l in open("config/funcs.txt"))]
units = Path("config/units.txt").read_text()

with open("config/symbol_addrs.txt", "w") as f:
    for n, a, s in funcs:
        f.write(f"{n} = {a:#010x}; // type:func size:{s:#x}\n")
    f.write(open("config/symbols_extra.txt").read())
    if os.path.exists("config/names_applied.tsv"):
        for l in open("config/names_applied.tsv"):
            r = l.rstrip("\n").split("\t")
            if not l.startswith("#") and len(r) > 3 and r[3] == "data":
                f.write(f"{r[2]} = {int(r[0], 16):#010x};\n")

yaml = Path("config/SCES_504.90.yaml")
yaml.write_text(segments(yaml.read_text(), units))
print(sum(1 for line in units.splitlines() if line and not line.startswith("#")), "units")
