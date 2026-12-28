"""Lexical counts for the tracked C tree. No transformations of the sources."""
from collections import Counter, defaultdict
from pathlib import Path
import re
import subprocess

STRING = r""""(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*'"""
LEXEME = re.compile(STRING + r"|/\*.*?\*/|//[^\n]*", re.S)
QUOTED = re.compile(STRING, re.S)
ASM = re.compile(r"\b(?:asm|__asm__?)\s*(?:(?:volatile|__volatile__?)\s*)?\(")
TYPE = r"\(\s*[A-Za-z_]\w*(?:\s+\w+)*\s*(?:\*\s*)+\s*\)"
NUMBER = r"(?:0[xX][\da-fA-F]+|[0-9]+)"
POINTER = re.compile(TYPE + r"\s*(" + NUMBER + r")[uUlL]*\b(?!\.)")
OFFSET = re.compile(r"\*\s*" + TYPE + r"\s*\([^;{}()]+\+\s*" + NUMBER + r"[uUlL]*\s*\)")
SIMPLE = {
    "func_names": r"\bfunc_[A-Fa-f0-9]{8}\b",
    "data_names": r"\bD_[A-Fa-f0-9]{8}\b",
    "temp": r"\btemp_\w*",
    "var": r"\bvar_\w*",
    "phi": r"\bphi_\w*",
    "goto": r"\bgoto\b",
}
ASM_KINDS = ("vu0_mmi", "register_pin", "empty_barrier", "symbol_alias", "system", "plain_mips")
VECTOR = re.compile(
    r"\$(?:vf|vi)\d|\b(?:[ls]qc2|q?m[ft]c2|c[ft]c2|bc2[tf]|v[a-z]+(?:\.[a-z]+)?|"
    r"p(?:add|sub|mul|div|max|min|and|or|xor|nor|ext|pac|cpy|rev|ex|sll|sra|srl|rot|abs|cgt|ceq|inte|madd|msub|mf|mt)\w*|"
    r"qfsrv|mtsab|mtsah|plzcw|mfhi1|mflo1|mthi1|mtlo1|multu?1|divu?1|madd\w*)\b", re.I)
SYSTEM = re.compile(r"\b(?:syscall|break|sync|cache|pref|ei|di|eret|m[ft]c0|c[ft]c0|tlb\w*)\b", re.I)


def clean(text):
    text = re.sub(r"\\\r?\n", "", text)
    return LEXEME.sub(lambda m: " " if m[0].startswith("/") else m[0], text)


MACRO = re.compile(r"^[ \t]*#[ \t]*define[ \t]+([A-Z_]\w*)(?:\([^()\n]*\))?[ \t]+(.+)$", re.M)
TOKEN = re.compile(STRING + r"|#?\b[A-Z_]\w*\b")
DELIMITER = re.compile(r"[():]")


def fragments(text):
    # Keep instruction fragments, excluding definitions of asm statements.
    return {name: body for name, body in MACRO.findall(text) if not ASM.search(body)}


def literal_parts(body, macros, active=()):
    for match in TOKEN.finditer(body):
        token = match[0]
        if token.startswith('"'):
            yield token[1:-1]
        elif token in macros and token not in active:
            yield from literal_parts(macros[token], macros, (*active, token))


def asm_templates(text, macros=None):
    if macros is None:
        macros = fragments(text)
    masked = QUOTED.sub(lambda m: " " * len(m[0]), text)
    for found in ASM.finditer(masked):
        # The first operand can itself contain macro calls with parentheses.
        depth = 0
        for match in DELIMITER.finditer(masked, found.end()):
            if match[0] == "(":
                depth += 1
            elif depth == 0:
                body = text[found.end():match.start()]
                template = "".join(literal_parts(body, macros))
                # This wrapper accepts the complete VU0 instruction as its argument.
                if body.strip() == "s" and re.search(r"#define\s+VU0_OP\(s\)\s*$", text[:found.start()]):
                    yield "VU0_OP", False
                    break
                if not template and code_only(body).strip():
                    raise ValueError(f"Unknown assembly template {body[:100]!r}")
                yield template.replace(r"\n", " ").replace(r"\t", " ").strip(), match[0] == ")"
                break
            elif match[0] == ")":
                depth -= 1


def asm_kind(template, simple):
    if simple and re.fullmatch(r"\$[\w]+", template):
        return "register_pin"
    if not template:
        return "empty_barrier"
    if simple and re.fullmatch(r"[\w.$]+", template) and template.lower() not in {
            "nop", "syscall", "break", "sync", "sync.l", "sync.p", "ei", "di", "eret", "vnop", "vwaitq"}:
        return "symbol_alias"
    if template == "VU0_OP" or VECTOR.search(template):
        return "vu0_mmi"
    if SYSTEM.search(template):
        return "system"
    return "plain_mips"


def pointer_kind(value):
    # Include cached and uncached aliases of the EE and IOP register windows.
    physical = value & 0x1fffffff if 0x80000000 <= value < 0xc0000000 else value
    if (0x10000000 <= physical < 0x10010000 or 0x12000000 <= physical < 0x12002000
            or 0x1f801000 <= physical < 0x1f810000 or 0x1f900000 <= physical < 0x1f910000):
        return "pointer_mmio"
    return "pointer_literal" if value else "pointer_null"


def code_only(text):
    return QUOTED.sub(" ", text).replace("\n", " ")


def counts(text, macros=None):
    result = Counter("asm_" + asm_kind(t, simple) for t, simple in asm_templates(text, macros))
    plain = code_only(text)
    result.update({k: len(re.findall(p, plain)) for k, p in SIMPLE.items()})
    result["offset_deref"] = len(OFFSET.findall(plain))
    for value in POINTER.findall(plain):
        result[pointer_kind(int(value, 16 if value.lower().startswith("0x") else 10))] += 1
    return +result


def files():
    tracked = subprocess.check_output(["git", "ls-files", "-z", "--", "src", "include", "overlays", "iop/iopsound"])
    for name in tracked.decode().split("\0"):
        path = Path(name)
        if path.suffix in (".c", ".h", ".inc"):
            yield path, path.read_text(errors="replace")


def quality():
    by_dir = defaultdict(Counter)
    debt = Counter()
    sources = {}
    macros = {}
    for path, text in files():
        debt.update(re.findall(r"\bDEBT\((\w+)\)", text))
        sources[path] = clean(text)
        macros.update(fragments(sources[path]))
    for path, text in sources.items():
        by_dir[str(path.parent)].update(counts(text, macros))
    totals = Counter()
    for row in by_dir.values():
        totals.update(row)
    for k in (*SIMPLE, "offset_deref", "pointer_mmio", "pointer_literal", "pointer_null"):
        totals.setdefault(k, 0)
    for k in ASM_KINDS:
        totals.setdefault("asm_" + k, 0)
    return dict(total=totals, directories=dict(by_dir), debt_markers=debt)
