# Building

Requires Python 3.11 or later (the tools are started with `python -P`), Docker and a PAL game ISO (`SCES_504.90`).
Download `ee-gcc2.9-991111-01` from
[decompme/compilers](https://github.com/decompme/compilers/releases) and unpack it into
`tools/cc/ee-gcc2.9-991111-01/`.

Run from the repository root:

```sh
python3 -m venv .venv
.venv/bin/pip install -r requirements.txt
mkdir -p baserom
.venv/bin/python -P tools/extract_iso.py "/path/to/Final Fantasy X.iso"
make image
make build
```

The build compares the main executable with the original (including VU1 microcode
assembled from `vu/*.vsm` via `tools/vu1asm.py`).
The stripped ELF and its verification report are in `build/targets/pal/`.
With the PAL inputs in place, [extract the other releases](TARGETS.md#running-a-check)
and run `make build TARGET=usa`, `make build TARGET=oct26`,
`make build TARGET=jp-intl` or `make build TARGET=intl` to rebuild another
complete resident executable. These builds use the local PAL split for
assembly and the original PAL ELF for shared data.
Other targets check only the linked ranges registered for that release.
For overlays, see the [overlay guide](../overlays/README.md).

## IOP (`IOPSOUND.IRX`)

To verify the IOP sound driver (`IopSoundDriver v2.20`, R3000A MIPS-I), download
`iop-gcc2.8.1` from [decompme/compilers](https://github.com/decompme/compilers/releases)
and unpack it into `tools/cc/iop-gcc2.8.1/`. Assembly uses the period GNU `binutils 2.9.1`
MIPS R3000A assembler in [`tools/cc/iop-as-2.9/`](../tools/cc/iop-as-2.9/README.md)
(reproducible from official `binutils-2.9.1.tar.gz` via `tools/cc/iop-as-2.9/build.py`).
See [iop/README.md](../iop/README.md) and run `python3 iop/verify_iopsound.py`.

## Checking a change

Replace a function's `INCLUDE_ASM` in `src/` with C.
Check it with `tools/m.sh <function>`, then run `tools/m.sh` for the full executable.

- [Coding style](STYLE.md) and [assembly policy](ASM_POLICY.md)
- [Function names](NAMES.md) and [translation units](TU.md)
