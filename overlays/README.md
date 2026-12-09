# Battle-effect overlays

584 overlays from disc group `0x11`, loaded at `0x01B00000`.
The [generated progress report](../docs/overlay-progress.json) tracks matching C, handwritten policy assembly and open code per container. The [project overview](../README.md) gives the current totals.

## Files

- `group11/<reference>/`: matching C sources and a `units.json` manifest.
- `wip/<reference>/`: unfinished drafts, excluded from progress.
- `resident_symbols.json`: extra names for symbols in the main ELF.
- `*_overlay.h`: shared types and declarations.

The directory number identifies the reference container. Shared code lives in
one directory; its manifest lists every container and address where it matches.
For example, [09237](group11/09237/units.json) contains a callback shared by five overlays.

## Verify

Run from the repository root. On macOS, the verifier uses the `ffx-decomp` Docker image.
It requires the extracted containers from `tools/audit_overlays.py`.
Most units use `ee-gcc2.9-991111-01`; some need `ee-gcc2.96`, installed
under `tools/cc/`. Each manifest records any compiler override.

```sh
python3 overlays/verify_overlays.py --container 9227
python3 overlays/verify_overlays.py --unit ovl_09228_particle_slot
python3 overlays/verify_overlays.py                 # all registered units
```

Each check compiles and links the C code at the original address, then compares
its bytes with the original container. The rest of the container is preserved;
a successful check of one unit does not mean the whole overlay is decompiled.

## Add code

Find candidates in [overlay-tus.tsv](../docs/overlay-tus.tsv), or run:

```sh
python3 overlays/verify_overlays.py --list-open 20
python3 -P tools/overlay_map.py --layout 1
```

`--layout` prints a JSON skeleton. Add the entry to the reference directory's
`units.json` and put the C file beside it. `src` is a filename relative to that
directory. Addresses may be hexadecimal strings; `container_layouts` records
addresses that differ between containers. Set `text_end` to the actual end of
the compiled `.text` section, including any compiler padding.

Keep unfinished code in `wip/`. Register it only after `tools/ovdiff.py` confirms
that it matches, then run the verifier for every container it covers.
`tools/ovldis.py` disassembles original overlay code.

After verification, refresh the reports:

```sh
python3 -P tools/overlay_map.py
python3 -P tools/status.py --write-report docs/progress.json
python3 -P tools/codemap.py
```

Coverage counts function bytes, with shared code counted in each container.
Function boundaries are estimated. Full figures are in
[overlay-progress.json](../docs/overlay-progress.json); the main [README](../README.md)
combines overlays with the resident ELF.

The map also verifies the handwritten model-bounds function shared by the resident executable and
131 overlays. Build `build/SCES_504.90.elf` and extract the overlays before refreshing the map.
To repeat just the byte comparisons, run `python3 -P tools/overlay_map.py --verify-handwritten`.
The verifier reads the linked function symbol and its full extent from the rebuilt ELF, checks its
resident policy entry and source, then compares all bytes at each placement in
[handwritten_aliases.json](handwritten_aliases.json). The full map also checks each placement's
discovered boundaries and excludes overlaps with registered C. Confirmed bytes appear under
`proven_handwritten_bytes`. The open instruction-class candidates in `policy_assembly_bytes`
remain in the C denominator.
