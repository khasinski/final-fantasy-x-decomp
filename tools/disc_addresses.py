"""Read-only screen of PAL disc groups outside the resident ELF and effects."""
import argparse
from collections import Counter
import json
from pathlib import Path
import struct

from tools.audit_overlays import decode
from tools.overlay_disc import tables
from tools.pointer_audit import TEXT_END, catalogue
from tools.shift_audit import END, INSERT


def members(stream):
    fat, groups, origin = tables(stream, {})
    starts = sorted((start, g) for g, start in enumerate(groups) if start >= 0)
    # The last group is the end-of-disc marker on PAL.
    if origin or starts[-1] != (16227, 0x32) or fat[16227] & 0x3fffff != 0x224243:
        raise ValueError('Expected PAL disc table')
    for (first, group), (end, _) in zip(starts, starts[1:]):
        if group in (1, 0x11):
            continue
        for index in range(first, end):
            entry = fat[index]
            if entry & 0x800000:
                continue
            start = entry & 0x3fffff
            size = ((fat[index+1] & 0x3fffff) - start)*2048 - (entry >> 24)*8
            if size == 0:
                continue
            if size < 0:
                raise ValueError(f'Bad length for {index}')
            stream.seek(start * 2048)
            data = stream.read(size)
            if len(data) != size:
                raise ValueError(f'Truncated file {index}')
            if entry & 0x400000:
                expected, = struct.unpack_from('<I', data, 1)
                data = decode(data, expected + 1)
                if len(data) != expected:
                    raise ValueError(f'Bad decoded length for {index}')
            yield group, index, data


def event(data):
    """Check the EV header and ScrBlobQ bounds used by the event loader."""
    if data[:2] != b'EV':
        return None
    script, *resources = struct.unpack_from('<5I', data, 4)
    code_size, _, _, init, size = struct.unpack_from('<5I', data, script)
    code, = struct.unpack_from('<I', data, script + 48)
    return (0 < script <= len(data) - size and init < size and code + code_size <= size
            and all(offset <= len(data) for offset in resources))


def actor_tables(blob):
    """Offsets in ScrBlobQ and ActorHdr from include/ffx/types_atel.h."""
    code_bytes, = struct.unpack_from('<I', blob)
    actors, = struct.unpack_from('<H', blob, 54)
    if 56 + actors*4 > len(blob):
        raise ValueError('Truncated ATEL actor table')
    sites = set()
    for header, in struct.iter_unpack('<I', blob[56:56+4*actors]):
        entries, jumps = struct.unpack_from('<HH', blob, header + 8)
        first, second = struct.unpack_from('<II', blob, header + 32)
        for start, count in ((first, entries), (second, jumps)):
            for site in range(start, start + count*4, 4):
                offset, = struct.unpack_from('<I', blob, site)
                if offset >= code_bytes:
                    raise ValueError(f'ATEL destination {offset:#x} beyond bytecode')
                sites.add(site)
    return actors, sites


def screen(data, starts):
    """Aligned words only. Keep collisions separate from stronger clusters."""
    counts = Counter(files=1, bytes=len(data))
    last = last_call = previous = -100
    lo, hi = 0x0c000000 | (INSERT >> 2), 0x0c000000 | (TEXT_END >> 2)
    for i, (word,) in enumerate(struct.iter_unpack('<I', memoryview(data)[:len(data)//4*4])):
        if INSERT <= word <= END:
            counts['in_range'] += 1
            if word in starts:
                counts['entries'] += 1
                if i == last + 1:
                    counts['adjacent_entries'] += 1
                    if previous == i - 2:
                        counts['triples'] += 1
                        if len(set(struct.unpack_from('<3I', data, i*4-8))) == 3:
                            counts['distinct_triples'] += 1
                previous, last = last, i
        elif lo <= word < hi and (word & 0x03ffffff)*4 in starts:
            counts['jal'] += 1
            start = max(0, i-64)*4
            before = data[start:i*4]
            if any(x >> 16 == 0x27bd and x & 0x8000 and not x & 15
                   for x, in struct.iter_unpack('<I', before)):
                counts['framed_jal'] += 1
            if i - last_call <= 32:
                counts['nearby_jal'] += 1
            last_call = i
    return counts


def survey(path):
    starts = {a for a, (name, _) in catalogue(Path('config/funcs.txt')).items()
              if not name.startswith('g_YiAsciiFont')}
    groups = {}
    with path.open('rb') as stream:
        for group, index, data in members(stream):
            row = screen(data, starts)
            if group == 0xc:
                status = event(data)
                if status is False:
                    raise ValueError(f'Bad EV offsets in file {index}')
                row['event_offsets' if status else 'other'] += 1
                if status:
                    offset, = struct.unpack_from('<I', data, 4)
                    size, = struct.unpack_from('<I', data, offset + 16)
                    blob = data[offset:offset+size]
                    script = screen(blob, starts)
                    actors, sites = actor_tables(blob)
                    hits = {site for site in sites if not site % 4 and
                            struct.unpack_from('<I', blob, site)[0] in starts}
                    script.update(actors=actors, destinations=len(sites), collisions=len(hits),
                                  adjacent_offsets=sum(site+4 in hits for site in hits))
                    row.update({'script_' + k: v for k, v in script.items()})
            groups.setdefault(hex(group), Counter()).update(row)
    return groups


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('iso', type=Path)
    print(json.dumps(survey(parser.parse_args().iso), indent=2))
