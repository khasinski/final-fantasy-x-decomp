"""Look up old and current overlay names. Audit usage without disc images."""
import argparse
from collections import defaultdict
import csv
import json
from pathlib import Path
import re

ROOT = Path(__file__).resolve().parents[1]


def rows(name):
    with (ROOT / "config" / name).open(encoding="utf-8") as file:
        yield from csv.DictReader(file, delimiter="\t", quoting=csv.QUOTE_NONE)


def current(row):
    return row["new_path"]


def selected_sources(key, layout):
    """Match placements and selected_entries, including JP replacements and partial imports."""
    from tools import overlay_targets as ov

    groups = defaultdict(list)
    for i, unit in enumerate(ov.RELEASE_UNITS):
        path = ov.RELEASE_UNITS[ov.source_index(key, i)]["src"]
        for pos in ov.release_layouts(key, unit):
            groups[pos["cid"] - ov.FIRST_PAL].append((pos["text_start"], path))
    for group in groups.values():
        group.sort(key=lambda pos: pos[0])  # Keep manifest order at identical offsets.
    if key == "pal":
        for number, group in groups.items():
            for _, path in group:
                yield number, path
        return
    for number, item in layout["effects"].items():
        for donor, selection in [(number, item), *item.get("imports", {}).items()]:
            group = groups[int(donor)]
            whole = ov.indices(selection["units"], len(group))
            for index in [*whole, *map(int, selection.get("functions", {}))]:
                yield int(number), group[index][1]


def usage(paths):
    """Count distinct (release, effect) pairs through all quoted include paths."""
    from tools import overlay_targets as ov
    from tools.targets import REGISTRY

    uses = defaultdict(set)
    children = defaultdict(set)
    for key, spec in REGISTRY.items():
        if "elf_sha256" in spec:
            layout = json.loads(ov.layout_path(key, spec).read_text())
            for number, path in selected_sources(key, layout):
                uses[path].add((key, number))
    for path in paths:
        source = ROOT / path
        for inc in re.findall(r'^\s*#\s*include\s+"([^"]+)"', source.read_text(), re.M):
            for base in (source.parent, ROOT / "include", ROOT / "overlays"):
                target = (base / inc).resolve()
                if target.is_file():
                    children[path].add(str(target.relative_to(ROOT)))
                    break
            else:
                raise ValueError(f"{path} includes missing {inc}")
    pending = set(uses)
    while pending:
        path = pending.pop()
        for header in children[path]:
            if not uses[path] <= uses[header]:
                uses[header].update(uses[path])
                pending.add(header)
    return uses


def check(sources):
    aliases = {}
    for row in sources:
        for path in source_names(row):
            previous = aliases.setdefault(path.casefold(), current(row))
            if previous != current(row):
                raise ValueError(f"Ambiguous source path {path} for {previous} and {current(row)}")
    # Rows of deleted files stay so that their names still resolve.
    if any(int(row["instances"]) for row in sources if row["status"] == "removed"):
        raise ValueError("A removed source still has users in the map")
    sources = [row for row in sources if row["status"] != "removed"]
    paths = {current(row) for row in sources}
    actual = {str(p.relative_to(ROOT)) for p in (ROOT / "overlays").rglob("*")
              if p.suffix in (".c", ".h", ".inc") and "wip" not in p.parts and not p.name.startswith(".")}
    if paths != actual or len(paths) != len(sources):
        raise ValueError(f"Check source inventory {sorted(paths ^ actual)}")
    uses = usage(paths)
    affected = set()
    for row in sources:
        path = current(row)
        pairs = uses[path]
        count = len({n for _, n in pairs})
        if (count, len(pairs)) != (int(row["effects"]), int(row["instances"])):
            raise ValueError(f"{path} now has {count} effects and {len(pairs)} instances")
        if row["status"] != "keep":
            affected.update(pairs)
    print(f"{len(paths)} files checked. Renamed files reach {len({n for _, n in affected})} effects "
          f"across {len(affected)} release instances.")


def source_names(row):
    """Keep both the original spelling and any intermediate review path."""
    return tuple(filter(None, (row["old_path"], row.get("previous_path"), row["new_path"])))


def lookup(term, sources):
    for row in rows("effect_names.tsv"):
        if term and term in (row["old_folder"], row.get("previous_folder"), row["new_folder"]):
            print(row["old_folder"], "->", row["new_folder"], f'({row["layout"]})')
            print(row["evidence"])
            return True
    found = False
    for row in sources:
        if any(path == term or path.endswith("/" + term) for path in source_names(row)):
            print(row["old_path"], "->", row["new_path"], f'({row["status"]})')
            print(row["evidence"])
            found = True
    return found


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("name", nargs="?", help="folder number, basename or path in either map")
    parser.add_argument("--check", action="store_true", help="recount all release instances")
    args = parser.parse_args()
    sources = list(rows("overlay_sources.tsv"))
    if args.check:
        check(sources)
    if args.name:
        if not lookup(args.name, sources):
            parser.error(f"No mapped overlay name {args.name}")
    elif not args.check:
        parser.error("Supply a name or --check")


if __name__ == "__main__":
    main()
