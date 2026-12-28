#!/usr/bin/env python3
"""Decompilation progress and decompilation debt.

Resident progress: bytes of C bodies / catalogued main-ELF function bytes.
Known EE progress: resident bytes plus estimated effect-overlay instruction bytes.
This is not an exact whole-game percentage; IOP/VU coverage is not inventoried.
Debt:     every `DEBT(kind)` marker left in src/ and include/ (see docs/STYLE.md), plus
          shortcuts we can detect mechanically (raw casts to fixed offsets, `unkXX` fields).
usage: status.py [--debt] [--root DIR] [--json] [--write-report PATH]
"""
import collections, glob, hashlib, json, os, re, sys
from pathlib import Path

root = sys.argv[sys.argv.index("--root") + 1] if "--root" in sys.argv else "."
json_output = "--json" in sys.argv
DATA = {0x17A600, 0x186C00}          # font bitmaps stored inside .text (by address: names may be real names)
funcs, address = {}, {}
for l in open(f"{root}/config/funcs.txt"):
    n, a, s = l.split()
    if int(a, 16) not in DATA:
        funcs[n] = int(s, 16)
        address[n] = int(a, 16)
total = sum(funcs.values())
src_files = sorted(glob.glob(f"{root}/src/**/*.c", recursive=True))
# newlib's portable C versions of its R5900 assembly are not part of the program (configure.py)
r5900 = {os.path.basename(p)[:-2] for p in glob.glob(f"{root}/src/sdk/newlib/libc/machine/r5900/*.S")}
src_files = [p for p in src_files if not (p.endswith(".c") and "/newlib/libc/string/" in p and os.path.basename(p)[:-2] in r5900)]
aliases = {}         # symbol -> C name of a body defined under an __asm__ alias
defined = set()      # functions with a C body in src/ (a name may be merged into its neighbour's INCLUDE_ASM otherwise)
hasm_inc = set()
for p in src_files:
    # `name(...) {` or an old-style `name(a, b)  T a; T b; {`
    # (any identifier: func_XXXXXXXX or an applied real name such as _rcFree, config/names_applied.tsv)
    # a trailing comment between `)` and `{` (e.g. `void f(int a) /* DEBT(TYPE): ... */`) is allowed
    text = open(p).read()
    hasm_inc.update(re.findall(r'INCLUDE_HASM\(\s*"[^"]*"\s*,\s*(\w+)\s*\)', text))
    # Release-specific signatures can share the body after the closing directive.
    text = re.sub(r"^#ifdef FFX_\w+\n[^;{}\n]+\)\n#else\n([^;{}\n]+\))\n#endif\n(?=\s*\{)",
                  r"\1\n", text, flags=re.M)
    names = set(re.findall(r"^[A-Za-z_][\w \*]*?\b([A-Za-z_]\w*)\s*\([^;{]*\)(?:\s*/\*(?:[^*]|\*(?!/))*\*/)*(?:[^;{}()]*;)*\s*\{", text, re.M))
    # Single-argument macros that define a function named by their argument,
    # e.g. DEFINE_MODEL_LIGHT. Require the opening brace in the macro body.
    if "#define" in text:
        for macro, _ in re.findall(
            r"^#define[ \t]+(\w+)\((\w+)\)[ \t]*\\\n"
            r"[ \t]*[\w *]+[ \t*]\2\([^;{}]*?\)[ \t]*\\\n[ \t]*\{", text, re.M
        ):
            names.update(re.findall(rf"^{macro}\((\w+)\)[ \t]*$", text, re.M))
    # GNU nested functions can have their own entries in the resident symbol map.
    names.update(re.findall(
        r"^[ \t]+(?:void|int|unsigned|signed|float|double|long|short|char|[us](?:8|16|32|64))[ \t*]+"
        r"([A-Za-z_]\w*)\s*\([^;{}]*\)\s*\{", text, re.M))
    # functions returning a function pointer: `void (*name(args))(void) {`
    names.update(re.findall(r"^[A-Za-z_][\w \*]*?\(\s*\*\s*([A-Za-z_]\w*)\s*\((?:[^()]|\([^()]*\))*\)\s*\)\s*\([^;{]*\)\s*\{", text, re.M))
    # a body defined under a C alias of the symbol: `T name_(...) __asm__("func_XXXXXXXX");`
    for alias, symbol in re.findall(r"^[^\n;{]*?\b([A-Za-z_]\w*)\s*\([^;{\n]*\)\s*__asm__\s*\(\s*\"(\w+)\"\s*\)\s*;", text, re.M):
        if alias in names and symbol not in names:
            names.add(symbol)
            aliases[symbol] = alias
    defined.update(names)
# newlib is complete, in its own source style (_DEFUN, old-style definitions under #ifdef): take its functions by address
for l in open(f"{root}/config/units.txt") if os.path.exists(f"{root}/config/units.txt") else []:
    f = l.split("\t")
    if l.startswith("sdk/newlib/") and os.path.exists(f"{root}/src/{f[0]}.c"):
        defined.update(n for n, a in address.items() if int(f[1], 16) <= a < int(f[2], 16))
# functions ee-gcc cannot produce from C (docs/ASM_POLICY.md): kept as asm, reported on their own
hand = {}
if os.path.exists(f"{root}/config/handwritten.txt"):
    for l in open(f"{root}/config/handwritten.txt"):
        f = l.split()
        if f and not l.startswith("#") and f[0] in funcs:
            hand[f[0]] = f[1]
# a handwritten function that has a body in src/ is either
#   - a whole-function inline-asm wrapper (tools/vu0lift.py): the body is a single `__asm__` statement. It is byte-exact
#     but still hand-written asm, so it is never counted as C; or
#   - C using single-instruction hardware macros (include/vu0.h, docs/ASM_POLICY.md tier 1): counted as C and no
#     longer reported as policy assembly.
def _bodies():
    out = {}
    for p in src_files:
        t = open(p).read()
        for m in re.finditer(r"^[A-Za-z_][\w \*]*?\b([A-Za-z_]\w*)\s*\([^;{]*\)(?:\s*/\*(?:[^*]|\*(?!/))*\*/)*(?:[^;{}()]*;)*\s*\{", t, re.M):
            depth, i = 1, m.end()
            while i < len(t) and depth:
                depth += {"{": 1, "}": -1}.get(t[i], 0)
                i += 1
            out[m.group(1)] = t[m.end():i - 1]
    return out
_b = _bodies() if hand else {}
def _is_wrapper(name):
    body = _b.get(name)
    if body is None:
        body = _b.get(aliases.get(name))
    if body is None:
        return False
    rest = re.sub(r'__asm__\s+volatile\s*\((?:[^;]|"(?:\\.|[^"\\])*")*\)\s*;', "", body, flags=re.S)
    return rest.strip() == ""
wrapped = {n: s for n, s in funcs.items() if n in hand and n in defined and _is_wrapper(n)}
# A portable implementation behind an INCLUDE_HASM branch is not the PAL object.
tier1 = {n for n in hand if n in defined and n not in wrapped and n not in hasm_inc}
for n in tier1:
    hand.pop(n)
done = {n: s for n, s in funcs.items() if n in defined and (n not in hand or n in tier1)}
dbytes = sum(done.values())
if not json_output:
    _nh = sum(1 for n in hand if n in funcs and n not in tier1); _hb = sum(funcs[n] for n in hand if n in funcs and n not in tier1)
    print(f"resident ELF C coverage: {len(done)}/{len(funcs) - _nh} functions, {dbytes:#x}/{total - _hb:#x} bytes = {100*dbytes/max(total - _hb, 1):.2f}% "
          f"(main ELF; {_nh} proven handwritten functions, {_hb:#x} bytes, kept outside)")
hbytes = sum(funcs[n] for n in hand)
cats = collections.Counter()
for n, c in hand.items():
    cats[c] += funcs[n]
if hand and not json_output:
    print(f"  handwritten (asm by policy): {len(hand)} functions, {hbytes:#x} bytes = {100*hbytes/total:.2f}% of all code")
    print(f"    of which as inline-asm wrappers (byte-exact, not counted as C): {len(wrapped)} functions, {sum(wrapped.values()):#x} bytes")
    print(f"  resident decompilable C coverage: {100*dbytes/max(total-hbytes,1):.2f}% of {total-hbytes:#x} bytes")
# handwritten asm is included with INCLUDE_HASM (splat `hasm` style); any INCLUDE_ASM left in src/ is unfinished
asm_inc = set()
for p in src_files:
    t = open(p).read()
    asm_inc.update(n for n in re.findall(r"INCLUDE_ASM\(\s*\"build/ee_asm/[^\"]*\"\s*,\s*(\w+)\s*\)", t) if n in funcs)
if not json_output:
    print(f"  INCLUDE_HASM (handwritten, final): {len(hasm_inc & set(funcs))} functions; INCLUDE_ASM (unfinished): {len(asm_inc)} functions")
    for n in sorted(hasm_inc - set(hand)):
        if n in funcs and n not in tier1:
            print(f"    warning: {n} uses INCLUDE_HASM but is not in config/handwritten.txt")
    for n in sorted(asm_inc & set(hand)):
        print(f"    warning: {n} is handwritten but still uses INCLUDE_ASM (use INCLUDE_HASM)")

# switch functions: a jump table still owned by an INCLUDE_RODATA line means the function is asm
jt_total = sum(1 for l in open(f"{root}/config/rodata_layout.txt") if l.startswith("jtbl")) if os.path.exists(f"{root}/config/rodata_layout.txt") else 0
jt_asm = sum(open(p).read().count("INCLUDE_RODATA(") for p in src_files)
if jt_total and not json_output:
    print(f"  jump-table functions: {jt_total - jt_asm}/{jt_total} are C, {jt_asm} with separately included rodata")

debt = collections.Counter(); where = collections.defaultdict(list)
for p in src_files + sorted(glob.glob(f"{root}/include/**/*.h", recursive=True)):
    for i, line in enumerate(open(p), 1):
        for kind in re.findall(r"DEBT\((\w+)\)", line):
            debt[kind] += 1; where[kind].append(f"{os.path.relpath(p, root)}:{i}")
        if re.search(r"\bunk[0-9A-Fa-f]+\b", line) and p.endswith(".h"):
            debt["UNKNOWN_FIELD"] += 1
n_funcs_with_debt = sum(1 for k in debt)
report = {
    "metric": "C-body byte coverage; full-game completion is not yet measurable",
    "resident_elf": {
        "catalogued_functions": len(funcs), "c_functions": len(done),
        "catalogued_function_bytes": total, "c_function_bytes": dbytes,
        "coverage_percent": 100*dbytes/total,
        "policy_assembly_bytes": hbytes,
        "inline_asm_wrapper_functions": len(wrapped),
        "inline_asm_wrapper_bytes": sum(wrapped.values()),
        "decompilable_coverage_percent": 100*dbytes/max(total-hbytes,1),
    },
    "ee_overlays": None, "known_ee_estimate": None,
    "whole_game_coverage_percent": None,
    "other_scopes": {
        "IOP": {"coverage_percent": None, "status": "not inventoried"},
        "VU": {"coverage_percent": None, "status": "not inventoried"},
    },
    "debt_markers": dict(sorted(debt.items())),
}
iop_vu_path = Path(root)/"docs/iop-vu-inventory.json"
if iop_vu_path.exists():
    iv = json.loads(iop_vu_path.read_text())
    isum = iv["iop"]["summary"]
    vu = iv["vu"]
    iop_prog_path = Path(root)/"docs/iopsound-progress.json"
    iop_prog = json.loads(iop_prog_path.read_text()) if iop_prog_path.exists() else None
    vu_from_src = (Path(root)/"vu/vu1_prog1.vsm").exists() and (Path(root)/"vu/vu1_prog2.vsm").exists()
    iop_matched_bytes = iop_prog["matched_bytes"] if iop_prog else 0
    iop_code_bytes = iop_prog["code_bytes"] if iop_prog else isum["standalone_game_text_bytes"]
    iop_game_pct = round(100.0 * iop_matched_bytes / max(isum["standalone_game_text_bytes"], 1), 2)
    iop_decomp_pct = round(100.0 * iop_matched_bytes / max(iop_code_bytes, 1), 2)
    iop_rebuilt_bytes = iop_prog.get("rebuilt_text_bytes") if iop_prog else None
    if iop_rebuilt_bytes == isum["standalone_game_text_bytes"]:
        iop_status = "game module .text verified byte-for-byte (iop/verify_iopsound.py)"
    elif iop_prog:
        iop_status = "in progress (iop/verify_iopsound.py)"
    else:
        iop_status = "inventoried (tools/inventory_iop_vu.py)"
    report["other_scopes"] = {
        "IOP": {
            "status": iop_status,
            "rebuilt_text_bytes": iop_rebuilt_bytes,
            "coverage_percent": iop_game_pct,
            "decompilable_game_coverage_percent": iop_decomp_pct,
            "matched_bytes": iop_matched_bytes,
            "matched_functions": iop_prog["matched_functions"] if iop_prog else 0,
            "total_game_functions": iop_prog["total_functions"] if iop_prog else 0,
            "matched_units": len(iop_prog.get("units", [])) if iop_prog else 0,
            "total_modules": isum["all_iop_module_count"],
            "game_modules": isum["standalone_game_count"],
            "sdk_modules": isum["all_sdk_iop_count"],
            "total_text_bytes": isum["all_iop_modules_text_bytes"],
            "game_text_bytes": isum["standalone_game_text_bytes"],
            "game_code_bytes": iop_code_bytes,
            "sdk_text_bytes": isum["all_sdk_iop_text_bytes"],
            "total_file_bytes": isum["all_iop_modules_file_bytes"],
            "game_file_bytes": isum["standalone_game_file_bytes"],
        },
        "VU": {
            "status": "100% built from source (vu/*.vsm -> build/vu/vutext.bin)" if vu_from_src else "inventoried (tools/inventory_iop_vu.py)",
            "coverage_percent": 100.0 if vu_from_src else 0.0,
            "program_count": vu["program_count"],
            "vif_mpg_chunks": vu["total_vif_mpg_chunks"],
            "instructions": vu["total_instructions"],
            "matched_instructions": vu["total_instructions"] if vu_from_src else 0,
            "code_bytes": vu["total_code_bytes"],
            "matched_code_bytes": vu["total_code_bytes"] if vu_from_src else 0,
            "vutext_section_bytes": vu["elf_vutext_section"]["section_bytes"],
        },
    }
estimate_path = Path(root)/"docs/ee-overlay-code-size.json"
audit_path = Path(root)/"docs/ee-overlay-audit.json"
if estimate_path.exists() and audit_path.exists():
    estimate = json.loads(estimate_path.read_text())["measurements"]
    audit = json.loads(audit_path.read_text())
    inventory = audit["conclusions"]
    progress = audit.get("build_status", {})
    fmap_path = Path(root)/"docs/overlay-progress.json"   # written by tools/overlay_map.py
    fmap = json.loads(fmap_path.read_text()) if fmap_path.exists() else None
    if fmap:
        overlay_bytes = fmap["code_bytes"]
        overlay_done = fmap["matched_bytes"]
    else:
        overlay_bytes = estimate["detected_instruction_bytes"]
        overlay_done = progress.get("matched_code_bytes", 0)
    assert 0 <= overlay_done <= overlay_bytes
    numerator = dbytes + overlay_done
    overlay_policy = fmap.get("policy_assembly_bytes", 0) if fmap else 0
    overlay_proven = fmap.get("proven_handwritten_bytes", 0) if fmap else 0
    overlay_decomp_pct = 100*overlay_done/(overlay_bytes - overlay_proven)
    report["ee_overlays"] = {
        "containers": inventory["battle_containers"],
        "distinct_payloads": inventory["unique_battle_payload_sha256"],
        "matched_units": fmap.get("matched_units") if fmap else progress.get("matched_unique_units"),
        "containers_with_any_match": fmap["containers"] - fmap["containers_unmatched"] if fmap else progress.get("matched_containers", 0),
        "containers_fully_matched": fmap["containers_fully_matched"] if fmap else None,
        "containers_partially_matched": fmap["containers_partially_matched"] if fmap else None,
        "matched_code_bytes": overlay_done,
        "code_bytes": overlay_bytes,
        "coverage_percent": 100*overlay_done/overlay_bytes,
        "policy_assembly_bytes": overlay_policy if fmap else None,
        "proven_handwritten_bytes": overlay_proven if fmap else None,
        "proven_handwritten_functions": fmap.get("proven_handwritten_functions", 0) if fmap else None,
        "decompilable_coverage_percent": overlay_decomp_pct,
        "distinct_function_bytes": fmap["distinct_function_bytes"] if fmap else None,
        "distinct_matched_bytes": fmap["distinct_matched_bytes"] if fmap else None,
        "distinct_coverage_percent": fmap["distinct_matched_percent"] if fmap else None,
        "distinct_policy_assembly_bytes": fmap.get("distinct_policy_assembly_bytes") if fmap else None,
        "distinct_proven_handwritten_bytes": fmap.get("distinct_proven_handwritten_bytes", 0) if fmap else None,
        "distinct_decompilable_coverage_percent": (100 * fmap["distinct_matched_bytes"] /
            (fmap["distinct_function_bytes"] - fmap.get("distinct_proven_handwritten_bytes", 0))) if fmap else None,
        "policy_assembly_is_unverified_heuristic": True,
        "basis": ("function bytes from tools/overlay_map.py (linear sweep of each container's code hull; repeated code "
                  "counted once per container; distinct_* counts each relocation-normalized body once)") if fmap
                 else "detected instruction estimate from tools/audit_overlays.py",
        "heuristic_detected_instruction_bytes": estimate["detected_instruction_bytes"],
        "inventory_is_heuristic": True,
    }
    known_decomp_total = max((total - hbytes) + overlay_bytes - overlay_proven, 1)
    report["known_ee_estimate"] = {
        "c_or_matched_bytes": numerator,
        "estimated_total_bytes": total+overlay_bytes,
        "coverage_percent": 100*numerator/(total+overlay_bytes),
        "decompilable_coverage_percent": 100*numerator/known_decomp_total if fmap else None,
        "span_scenario_percent": 100*numerator/(total+max(overlay_bytes, estimate["code_region_span_bytes"])),
        "span_scenario_is_confidence_interval": False,
        "basis": "Resident catalogued function bytes plus overlay function bytes, with repeated code counted in both scopes. Span scenario also counts gaps/data within identified code spans; neither is an exact whole-game percentage.",
        "excluded_scopes": ["IOP", "VU", "undiscovered EE code"],
    }

rom = Path(root)/"build/SCES_504.90.rom"
rom_hash = hashlib.sha1(rom.read_bytes()).hexdigest() if rom.exists() else None
report["rom_verified"] = rom_hash == "a553c3d3380a8baea9be4db6f972185d39f448e5"
if "--write-report" in sys.argv:
    destination = Path(sys.argv[sys.argv.index("--write-report")+1])
    destination.parent.mkdir(parents=True, exist_ok=True)
    destination.write_text(json.dumps(report, indent=2)+"\n")
if json_output:
    print(json.dumps(report, indent=2))
else:
    if report["known_ee_estimate"]:
        overall = report["known_ee_estimate"]
        overlays = report["ee_overlays"]
        if overlays["containers_fully_matched"] is not None:
            print(f"  EE effect overlays: {overlay_done}/{overlay_bytes} function bytes = {overlays['coverage_percent']:.2f}%; "
                  f"containers fully matched {overlays['containers_fully_matched']}, partially {overlays['containers_partially_matched']}, "
                  f"none {overlays['containers'] - overlays['containers_with_any_match']} of {overlays['containers']}")
            print(f"    distinct bodies: {overlays['distinct_matched_bytes']}/{overlays['distinct_function_bytes']} bytes = "
                  f"{overlays['distinct_coverage_percent']:.2f}% (tools/overlay_map.py)")
            if overlays.get("decompilable_coverage_percent") is not None:
                print(f"    proven handwritten overlay code: {overlay_proven} bytes; adjusted C coverage {overlay_decomp_pct:.2f}%")
                print(f"    unverified VU0/MMI policy-asm candidates: {overlays['policy_assembly_bytes']} bytes "
                      f"(heuristic; still counted in the denominator until proven handwritten)")
        else:
            print(f"  EE effect overlays: {overlays['containers_with_any_match']}/{overlays['containers']} containers with a matched unit; ~{overlay_bytes/1048576:.2f} MiB detected instructions (heuristic)")
        print(f"known EE C coverage estimate: ~{overall['coverage_percent']:.2f}% (ELF + overlays; repeated code counted)")
        if overall.get("decompilable_coverage_percent") is not None:
            print(f"  known EE C coverage excluding proven handwritten asm: ~{overall['decompilable_coverage_percent']:.2f}%")
        print(f"  code-span scenario: ~{overall['span_scenario_percent']:.2f}% (includes gaps/data; not a confidence interval)")
    else:
        print("known EE estimate: unavailable (overlay audit missing)")
    if iop_vu_path.exists():
        iop_s = report["other_scopes"]["IOP"]
        vu_s = report["other_scopes"]["VU"]
        print(f"  IOP (IRX + IOPRP234): {iop_s['total_modules']} modules ({iop_s['game_modules']} game = {iop_s['matched_bytes']}/{iop_s['game_code_bytes']} B = "
              f"{iop_s['decompilable_game_coverage_percent']:.2f}% decompilable [{iop_s['matched_functions']}/{iop_s['total_game_functions']} funcs], "
              f"{iop_s['sdk_modules']} SDK = {iop_s['sdk_text_bytes']} B .text)")
        vu_state = "built from source" if vu_s["coverage_percent"] >= 100.0 else "decompiled"
        print(f"  VU1 (.vutext): {vu_s['program_count']} microprograms, {vu_s['matched_instructions']}/{vu_s['instructions']} insns "
              f"({vu_s['code_bytes']} B microcode; {vu_s['coverage_percent']:.2f}% {vu_state})")
    else:
        print("whole-game coverage: unknown (IOP/VU and undiscovered EE code not inventoried)")
    print("debt markers: " + (", ".join(f"{k}={v}" for k, v in sorted(debt.items())) or "none") +
          f"   (per C-body KB: {sum(debt.values())/max(dbytes/1024,1):.2f})")
if "--debt" in sys.argv and not json_output:
    for k, v in where.items():
        print(f"\n{k}:"); [print("  ", w) for w in v]
