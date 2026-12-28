# Symbol Names (`config/names_map.tsv`)

The PS2 PAL executable (`SCES_504.90`) strips symbol names from its loadable image. Original function and global variable names in `config/names_map.tsv` and `config/names_data.tsv` were recovered by matching the PS2 call graph, string literals, dispatch tables, and translation-unit ordering against symbols preserved in later ports of the game (Nintendo Switch and PC/Steam).

High-confidence game symbols are applied across the source tree (`config/names_applied.tsv`); medium- and low-confidence matches remain in `config/names_map.tsv` as reference hints.

## Files

| File | Description |
|---|---|
| `config/names_map.tsv` | Function name mapping (`ps2_symbol`, `real_name`, `source`, `method`, `confidence`, `notes`) |
| `config/names_data.tsv` | Global data symbol mapping (`D_XXXXXXXX` -> original name) |
| `config/names_applied.tsv` | Currently applied renames (`addr`, `old`, `new`, `kind`, `unit`) |
| `config/names_skipped.tsv` | High-confidence candidates skipped due to collisions or reserved names |
| `config/name_prefix_ranges.tsv` | Address ranges of dominant symbol prefixes across `.text` |
| `tools/apply_names.py` | Applies, reverts, or verifies symbol renames (`--plan`, `--apply`, `--revert`, `--check`) |
| `tools/ffxsyms.py` | Symbol/address resolution helper used by build and analysis scripts |

## Matching Methodology

1. **String anchors**: Functions referencing identical rare string literals are paired using IDF-weighted mutual-best matching.
2. **Call-graph propagation**: Matched function pairs vote for unmatched callers, callees, and function-pointer callbacks, weighted by ordered call-sequence alignment, shared global data references, and instruction-count ratios.
3. **Dispatch tables**: Contiguous function-pointer arrays in `.data`/`.rodata` with at least two anchored entries at a consistent offset are paired by index.
4. **Intra-TU order fill**: Unmatched gaps between consecutive anchors within the same translation unit that contain an equal number of functions on both targets are paired in address order.

### Confidence Levels

- **`high`**: Supported by at least two independent signals (e.g., unique string literal plus call-graph agreement, or 3+ structural neighbour votes with matching size).
- **`medium`**: Supported by two weaker structural signals.
- **`low`**: Single signal (such as order-fill without independent call/data confirmation); kept as a hint only.

The port matching catalogued **3,304** PS2 functions (**2,147 high**, **743 medium**, **414 low**) and **79** globals (**27 high**, **32 medium**, **20 low**).

## Applied Names (`tools/apply_names.py`)

`tools/apply_names.py` applies high-confidence game symbol names (`0x00100000..0x002DDA00`) across `src/`, `include/`, `asm/`, and `config/`. `config/names_applied.tsv` lists every applied symbol.

Selection rules enforced by `tools/apply_names.py`:
- Only `confidence=high` entries are applied. In `sdk/` units, and for `sce*` names, only the sources `newlib`, `ico` and `scedb` count.
- Compiler builtins, standard C library names (`main`, `memcpy`, `memcmp`, `setjmp`, etc.), C keywords, duplicate mappings (`DUPNAME`), conflicts (`CONFLICT`), and case-insensitive filename collisions are skipped and logged in `config/names_skipped.tsv`. Library functions in `sdk/` units are the exception: they keep their standard names.
- All tools (`tools/m.sh`, `tools/fdiff.py`, `tools/draft.sh`) accept both the applied name and the original `func_XXXXXXXX` / `D_XXXXXXXX` identifier via `tools/ffxsyms.py`.

```sh
python3 -P tools/apply_names.py --plan      # preview candidates and skip reasons
python3 -P tools/apply_names.py --check     # verify consistency of applied names
python3 -P tools/apply_names.py --refresh --dir sdk/newlib sdk/libgcc   # after a merge: applied names in code that still has the old ones
```

## Other sources

- Debug and assert strings: a function that prints its own name (`TkReadMapFile: %s`, `(op)\tmd_draw_zbuf`) shows Square's name.
  Such rows are `ps2` / `agent-review` with that reason in `notes`, and win over descriptive names.

- `ico` / `ico-mainmap-sizeseq`: Sony library names from ICO's retail MAIN.MAP, aligned by function-size
  sequence. Only the high rows are usable: the medium ones were often one entry off.
- `newlib` / `source`: the function or variable was compiled from newlib's own source to the same bytes (`src/sdk/newlib`), so
  the name is certain. Static functions are included. libgcc has `_fpadd_parts` twice, as a static function of the double and
  the single precision object; the suffixes `_d` and `_f` are ours.
- `scedb`: Sony SDK, newlib and libgcc names from the symbol database of `LostTemplarRH/sce-symbol-scanner`
  (built from games that shipped with symbols). Method `bytes`: the function has the same bytes once the
  relocated fields are masked; `bytes+calls`: matching callers also refer to it by that name; `calls`: only
  the callers do. Very short functions match by chance outside `sdk/`, so do not use it there.
- `ico` / `syscall-number`: the kernel stubs `0x002F7FF0..0x002F8850`, named by the syscall number in the stub.
  The size sequence cannot order them, because all the stubs have the same size.
- `ffxparser` / `native-table`: internal names of 414 script functions from
  [Karifean/FFXDataParser](https://github.com/Karifean/FFXDataParser) (MIT licence, (c) 2026 Karifean), which took them from
  FFX.exe. A name is tied to the function's id, and the id is a row of the ROM script tables, so no matching is involved.
  Each name was compared with the C body (arguments, callees, effect) before it was applied. The same project lists the
  internal names of the battle character properties (`stat_poison_per`, `ability_counter`, ...). The switches in
  `src/game/battle/ms_chr_stat.c` show which field each property reads or writes; the comments in `BtlChr` and
  `BattleChrParams` (`include/ffx/types_battle.h`) give the property name. Field names without a property were taken from
  the code that uses them.
- `ffxsym` / `agent-pc`: names from ffx-rust's `symbols/ffx.sym` (FFX.exe), matched function by function; the
  `notes` column has the FFX.exe address and the reason. Script-native handlers `Native_<id>_<Name>` were
  checked against the native tables in the ROM. Names that carry FFX.exe struct offsets
  (`ActorGetField412`) are left out unless the PS2 function uses the same offset. Many of these names were
  given by ffx-rust or Fahrenheit, not by Square.

- `ps2`, method `agent-review`: the name describes what the C code does and was checked against it. It is
  a description, not a name recovered from Square. Functions whose purpose is unclear keep `func_XXXXXXXX`.

`tools/apply_names.py` does not touch `overlays/`. Applied names are used there too, except 26 whose local declarations
differ from the shared header (`_pppRunPart`, `pppSetMatrix`, `MsGetTargetList`, `MsGetChrBtlPos`, `op_oef2_a_get`, ...):
those overlay files keep `func_XXXXXXXX` until the types agree. Rename the `.inc` files together with the `.c` and `.h` files.

[BATTLE_EFFECTS.md](BATTLE_EFFECTS.md) lists which commands use each battle effect overlay (`tools/battle_effects.py`).

Global variables (`config/names_data.tsv`): rows marked `ps2` or `ffxsym` were compared with every kind of use in the C
code and with the ROM contents. 4276 of the 5534 data labels are named; most of the rest are not
used by C code, are compiler literals, or are written and never read. Frequent mistakes to look for in new proposals:
- the address is a field of a larger struct (`GameState`, `GsEnvPacket`), so its direct uses show only part of its role;
- a count or an index named like the array it belongs to;
- swapped pairs (sine/cosine, position/target) and colour words read in the wrong byte order;
- a name copied from a caller, an argument position or a FFX.exe offset.

Script-native tables (`Native_<id>`, id = group digit and index): 16-byte rows with the slots start, poll,
float result, int result. Bases: 0 `0x308BC0`, 1 `0x3089C8`, 4 `0x30BDE8`, 5 `0x30C258`, 6 `0x30CB48`,
7 `0x3200A8`, 8 `0x312F00`, 9 `0x321318`, b `0x30D4B8`, c `0x30B2D8`. The suffixes `_Poll` and `_Result`
are used only when the row fills more than one slot.

A name that is a `_`-bounded part of an applied name (`op_rt_m` and `op_rt_m_yxz`) is skipped as
`collision-comment-or-part`: `--revert --only` the longer names first, then `--apply` all of them together.

The declared type of a C library function matters. If it is exactly the type that the compiler knows for `memcpy`, a small call
is expanded in place; with `int` as the size it stays a call.
`sqrt` declared as `double sqrt(double)` evaluates its argument twice when that needs a call: a plain `sqrt(x)` with a float `x`
gives two `fptodp`. Do not write the extra conversion by hand.

A name can change the code: ee-gcc 2.9 sometimes picks another register for a `%hi` when a global is renamed. Only
`func_002C19A0` has reacted so far (`g_GsEnvPacketBase` for `D_006F2CE0`; `g_GsEnvInitPacket` matches). To find the culprit,
compile the unit once per name with `-D<new>=<old>`.

After applying names, delete `build/ee_hasm` and run `tools/eeasm.py asm/nonmatchings build/ee_asm --prune`.
Then run the full build and every overlay unit: overlays that call a resident function without a prototype
of their own take it from `include/`, so a rename there can turn the call implicit and change the code.
The same goes for resident globals declared in `include/`: an overlay that uses the old name no longer compiles.
