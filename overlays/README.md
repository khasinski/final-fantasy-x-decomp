# Battle-effect overlays

The PAL disc has 584 overlays from group `0x11`, loaded at `0x01B00000`.
The [generated progress report](../docs/overlay-progress.json) tracks matching C, handwritten policy assembly and open code per container. The [project overview](../README.md) gives the current totals.

See [release checks](../docs/TARGETS.md#battle-effect-overlays) for extraction and verification across editions.

See [overlay architecture](../docs/OVERLAY_ARCHITECTURE.md) for the frame callbacks, Ego class descriptors, Opus programs and a per-container index.

## Files

- `group11/<reference>_<effect>/` holds the effect and code shared by its variants. A bare number indicates an unresolved subject. Registrations stay in the original `units.json` even when the file lives elsewhere.
- `families/` holds related effects without a single primary owner, such as Wakka's shots and elemental spells.
- `shared/` groups cross-effect code by class or subsystem. Follow the [directory guide](../docs/OVERLAY_NAMES.md#where-code-lives).
- `wip/<reference>/`: local unfinished drafts, git-ignored and excluded from progress.
- `resident_symbols.json`: extra names for symbols in the main ELF.
- `types/` holds individual type declarations.

The directory number identifies the container. For example,
[09237](group11/09237_malboro_bad_breath/units.json) registers
[a callback unit](shared/task/callback/finish_callbacks.c) shared by five effects.
The [name map](../docs/OVERLAY_NAMES.md) links the former paths to their current names.
Use `python3 -m tools.effect_names ovl_09224_0c48.c` to follow an old name.

## Verify

Run from the repository root. On macOS, the verifier uses the `ffx-decomp` Docker image.
It requires the extracted containers from `tools/audit_overlays.py`.
Most units use `ee-gcc2.9-991111-01`; some need `ee-gcc2.96`, installed
under `tools/cc/`. Each manifest records any compiler override.

```sh
python3 overlays/verify_overlays.py --container 9227
python3 overlays/verify_overlays.py --unit 09228_worm_regurgitate__debris_alloc
python3 overlays/verify_overlays.py --unit 09120_fire__effect_init
python3 overlays/verify_overlays.py --unit shared__ego__task__task
python3 overlays/verify_overlays.py                 # all registered units
```

Each check compiles and links the C code at the original address, then compares
its bytes with the original container. The rest of the container is preserved;
a successful check of one unit does not mean the whole overlay is decompiled.

## Add code

Find candidates in [overlay-tus.tsv](../docs/overlay-tus.tsv), or run:

```sh
python3 overlays/verify_overlays.py --list-open 20
python3 -P tools/overlay_map.py --layout 1 --source scene.c
```

`--layout` prints a JSON skeleton. Add the entry to the reference directory's
`units.json`. Its `src` is a path relative to the manifest, for example
`scene.c` or `../../shared/ego/task/task.c`. Addresses may be hexadecimal
strings. `container_layouts` records
addresses that differ between containers. Set `text_end` to the actual end of
the compiled `.text` section, including any compiler padding.

Keep unfinished code in `wip/`. Register it only after `tools/ovdiff.py` confirms
that it matches, then run the verifier for every container it covers.
`tools/ovldis.py` disassembles original overlay code.

After verification, refresh the reports:

```sh
python3 -P tools/overlay_map.py
make progress
python3 -P tools/codemap.py
```

Coverage counts function bytes, with shared code counted in each container.
Function boundaries are estimated. Full figures are in
[overlay-progress.json](../docs/overlay-progress.json). The [release report](../docs/progress.json)
also gives deduplicated bytes per disc, separately from the resident ELF.
See the [reporting guide](../docs/REPORTING.md) for the inputs to `make progress`.

The model-bounds function shared by the resident executable and 131 overlays is C in both places
(`func_002B7EA0` in `src/game/op/op_md.c` and the unit `shared/character/model_bounds.c`).
`tools/overlay_map.py --verify-handwritten` still checks overlay copies of resident `INCLUDE_HASM` functions
listed in an optional `overlays/handwritten_aliases.json`; none are listed now. Bytes it confirms appear
under `proven_handwritten_bytes`. The open instruction-class candidates in `policy_assembly_bytes`
remain in the C denominator.
