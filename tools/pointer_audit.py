"""Look for overlooked PAL code entries and frozen addresses in a growth link."""
from bisect import bisect_right
from collections import Counter
import csv
import hashlib
import json
from pathlib import Path
import re
import struct

from tools.ee_elf import LAYOUTS
from tools.shift_pal import INSERT, OUT, PAL
from tools.status_sections import symbols
from tools.target_image import regions
from tools.targets import REGISTRY, inputs
from tools.verify_target import sections

TEXT_END = 0x100000 + PAL.text
REVIEWED = '691a197f1a866e6e74a72579d3cb2b430c3761dd1549846b26e5e67268584e61'


def catalogue(path):
    return {int(start, 0): (name, int(size, 0))
            for name, start, size in map(str.split, path.read_text().splitlines())}


def slots(path):
    with path.open() as stream:
        return {int(r['site'], 0): (r['section'], int(r['old'], 0), r['result'])
                for r in csv.DictReader(stream, delimiter='\t')
                if r['evidence'] != 'alias_candidate'}


def stride_evidence(words, site, code):
    """Same column on both sides, or two consecutive records on one side."""
    def moved(other):
        sec, target, result = words.get(other, (None, 0, None))
        return (sec == words[site][0] and result == 'moved'
                and (INSERT <= target < TEXT_END) == code)

    for step in range(4, 65, 4):
        if any(moved(site + a*step) and moved(site + b*step)
               for a, b in ((-1, 1), (-2, -1), (1, 2))):
            return step
    return 0


def boundary(ins, addr):
    """Skip alignment after the delay slot, then look for a terminating transfer."""
    for back in (8, 12, 16, 20):
        if back > 8 and ins.get(addr - back + 8):
            break
        op = ins.get(addr - back, 0)
        if op == 0x03e00008:
            return 'return'
        if op >> 16 == 0x1000 and op & 0x8000:
            return 'backedge'
        if op >> 26 == 2:
            return 'jump'
    return ''


def frame(op):
    return op >> 16 in (0x27bd, 0x67bd) and op & 0x8000 and not op & 7


def instructions(part):
    base, text = part
    return dict(zip(range(base, base+len(text), 4), struct.unpack(f'<{len(text)//4}I', text)))


def mixed(words, funcs, ins):
    ranges = list(review())
    for site, (sec, target, result) in words.items():
        if result != 'stale':
            continue
        code = INSERT <= target < TEXT_END
        step = stride_evidence(words, site, code)
        if step and (target in funcs or (frame(ins.get(target, 0)) and boundary(ins, target))
                     or not reason_for(ranges, sec, site, target)):
            yield site, target, step


def check_tables(words, funcs, ins):
    for site, target, step in mixed(words, funcs, ins):
        raise ValueError(f'Mixed pointer table at {site:#x} -> {target:#x}, stride {step}, '
                         f'{boundary(ins, target) or "unreviewed field"}')
    # Freeze reviewed collisions, including interior addresses and data tables.
    # A new raw word must be reviewed even if it is in a known resource range.
    frozen = hashlib.sha256()
    for site, (_, target, result) in sorted(words.items()):
        if result == 'stale':
            frozen.update(struct.pack('<II', site, target))
    if frozen.hexdigest() != REVIEWED:
        raise ValueError('Unchanged PAL words differ from the reviewed set. Inspect build/shift/words.tsv')


def boundaries(funcs, ins, elf):
    """Include leaf functions and jumps between owners. Exclude embedded font bytes."""
    starts = sorted(funcs)

    def owner(pc):
        base = starts[bisect_right(starts, pc) - 1]
        return base if pc < base + funcs[base][1] else None

    for name, addr, size, info, _ in symbols(elf):
        if size and info & 15 == 2 and addr in ins and addr not in funcs:
            yield 'symbol', name, addr
    for pc, op in ins.items():
        base = owner(pc)
        if base is None or funcs[base][0].startswith('g_YiAsciiFont'):
            continue
        if pc != base and frame(op) and boundary(ins, pc):
            yield 'frame', funcs[base][0], pc
        if op >> 26 in (2, 3):
            target = (op & 0x3ffffff)*4
            if target in ins and target not in funcs:
                kind = 'jal' if op >> 26 == 3 else 'internal' if base == owner(target) else 'cross'
                yield kind, hex(pc), target


def review():
    for line in Path('config/pal_scalar_ranges.txt').read_text().splitlines():
        if line and not line.startswith('#'):
            first, last, reason = line.split(maxsplit=2)
            yield int(first, 16), int(last, 16), reason


def reason_for(ranges, section, site, value):
    for first, last, reason in ranges:
        if first <= site <= last:
            return reason
    raw = struct.pack('<I', value)
    if section == '.rodata' and raw[3] == 0 and all(32 <= x <= 126 for x in raw[:3]):
        return 'printable string suffix and NUL'
    return ''


def peer(key, source, funcs):
    """Use only the region correspondence from the recipe. Read the other disc's ELF."""
    spec = REGISTRY[key]
    raw = inputs(key, spec)[0].read_bytes()
    if hashlib.sha256(raw).hexdigest() != spec['elf_sha256']:
        raise ValueError(f'Unexpected {key} ELF')
    actual = sections(raw)
    recipe = json.loads(Path(f'config/ee_data/{key}.json').read_text())
    syms = json.loads(Path(f'config/targets/{key}.json').read_text())['symbols']
    spans = list(regions(LAYOUTS[key].sections(), source, recipe, syms))
    vu, data = actual['.vutext']
    spans.append(('.vutext', vu, vu + len(data), source['.vutext'][0]))
    mapping = [(old, old + end - start, start - old, actual[sec])
               for sec, start, end, old in spans if old is not None]
    starts = sorted(funcs)
    functions = {}
    for label in ('progress', 'hasm'):
        report = json.loads(Path('build/targets', key, label + '.json').read_text())
        if report['target'] != key or report['sha256'] != spec['elf_sha256']:
            raise ValueError(f'Unexpected {key} {label} report')
        functions.update(report['functions'])

    def projected(value):
        # A constant addend inside a function is a hypothesis, especially
        # across compiler variants. Do not treat this as field ownership.
        if value < TEXT_END:
            start = starts[bisect_right(starts, value) - 1]
            name, size = funcs[start]
            if name in functions and value-start < size:
                return int(functions[name], 0) + value-start
        else:
            hits = {value + delta for old, end, delta, _ in mapping if old <= value < end}
            if len(hits) == 1:
                return hits.pop()
        return None

    def read(site, value):
        hits = [(site + delta, section) for old, end, delta, section in mapping
                if old <= site <= end - 4]
        if len(hits) != 1:
            raise ValueError(f'{key} has no unique storage correspondence at {site:#x}')
        other, (base, blob) = hits[0]
        return other, struct.unpack_from('<I', blob, other - base)[0], projected(value)

    return read


def audit():
    funcs = catalogue(Path('config/funcs.txt'))
    words = slots(OUT / 'words.tsv')
    elf = (OUT / 'control.elf').read_bytes()
    source = sections(Path('baserom/SCES_504.90').read_bytes())
    ins = instructions(source['.text'])
    check_tables(words, funcs, ins)
    candidates = list(boundaries(funcs, ins, elf))
    print('Interior targets', Counter(kind for kind, _, _ in candidates))
    for kind, origin, addr in candidates:
        if kind != 'internal':
            print(kind, origin, hex(addr))
    objects = {int(a, 16) for a in re.findall(r'^\w+ = (0x\w+);',
               Path('config/symbol_addrs.txt').read_text(), re.M)} - funcs.keys()
    ranges = list(review())
    peers = [peer(key, source, funcs) for key in ('intl', 'jp-intl')]
    # Validate that the same mapping can also recover a moving callback.
    for read in peers:
        _, value, projected = read(0x373700, words[0x373700][1])
        if projected != value or value == words[0x373700][1]:
            raise ValueError('Missing cross-release control for opp_md_point4')
    strings = set()
    for section in ('.rodata', '.data'):
        base, data = source[section]
        for match in re.finditer(rb'[ -~]{3,}\0', data):
            strings.update(range(base + match.start(), base + match.end() - 1))
    rows = []
    counts = Counter()
    for site, (sec, value, result) in words.items():
        if result != 'stale':
            continue
        base, data = source[sec]
        if struct.unpack_from('<I', data, site - base)[0] != value:
            raise ValueError(f'{site:#x} differs from retail PAL')
        code = value < TEXT_END
        step = stride_evidence(words, site, code)
        target = ('function' if value in funcs else 'object' if value in objects else
                  'text' if code else 'string' if value in strings else 'interior/other')
        evidence = reason_for(ranges, sec, site, value)
        comparisons = [read(site, value) for read in peers]
        follows = any(v == projected != value for _, v, projected in comparisons)
        if not all(v == value for _, v, _ in comparisons):
            evidence = ''
        elif any(p not in (None, value) for _, _, p in comparisons):
            counts['fixed_across_move'] += 1
        group = 'scalar' if evidence else 'undecided'
        rank = follows*4 + bool(step)*2 + (target in ('function', 'object', 'string'))
        rows.append((rank, sec, hex(site), hex(value), target, step,
                     *(hex(n) if n is not None else '-' for triple in comparisons for n in triple),
                     group, evidence or 'need field and reader'))
        counts[group, sec] += 1
        counts[target] += 1
        if step:
            counts['stride'] += 1
    with (OUT / 'pointer_review.tsv').open('w') as stream:
        writer = csv.writer(stream, delimiter='\t', lineterminator='\n')
        writer.writerow(('rank section site value target stride intl_site intl_word intl_projection '
                         'jp_intl_site jp_intl_word jp_intl_projection group reason').split())
        writer.writerows(sorted(rows, key=lambda row: (-row[0], row[2])))
    print(counts)
    if any(row[-2] == 'undecided' for row in rows):
        raise ValueError('See pointer_review.tsv for undecided rows')


if __name__ == '__main__':
    audit()
