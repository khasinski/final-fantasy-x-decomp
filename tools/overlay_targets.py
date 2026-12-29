"""Port and check fixed-base battle effect code with release-specific MIPS relocations."""
from bisect import bisect_left
from collections import Counter, defaultdict
from concurrent.futures import ThreadPoolExecutor
from dataclasses import dataclass
import hashlib
import json
from pathlib import Path
import struct
import subprocess
import tempfile

from overlays.verify_overlays import (BASE, OVERLAY_UNITS, SOURCE_INDEX, load_funcs_txt, resident_symbol,
                                     source_index as index_sources, unit_layouts, unit_stem)
from tools.overlay_disc import bundle_digest, read_bundle, reference_path
from tools.overlay_map import function_ranges
from tools.port_units import (Object, candidates, read_object, relocate,
                              resolve_relocations, word, write_json)
from tools.verify_target import CC, CROSS, sections

LAYOUTS = Path("config/overlay_targets")
FIRST_PAL = 9044
# Both character command libraries occur on the original Japanese disc.
JP_CLOTH_RESET2 = {70, 150, 152, 178, 420, 478, 533, 570, 597}
JP_LIBRARY_UNITS = {
    "09168_dispel__opus_runtime", "09169_dispel_underwater__opus_runtime",
    "shared__motion__effect_motion_sequence", "shared__ego__math__matrix_multiply_o0", "shared__target__battle_targets_init",
    "shared__target__field_targets_init", "shared__script__opus__runtime", "shared__ego__math__trajectory_math",
}
# JP uses the same unscheduled shard and triangle routines as PAL effect 0.
JP_SOURCES = {
    "shared__script__opus__hooked_shards_init": "shared__script__opus__shards_init",
    "shared__script__opus__hooked_shards_draw": "shared__script__opus__shards_draw",
    "shared__script__opus__hooked_dissolve_fog_draw": "shared__script__opus__dissolve_fog_draw",
}

# Korean effect 662 uses the earlier compiler for these shared units.
TITLE = {
    "09706_title_logo_international__effect_init", "09706_title_logo_international__logo_start", "09706_title_logo_international__logo_update", "09706_title_logo_international__timed_scene_update", "09706_title_logo_international__vector_math",
    "09706_title_logo_international__vram_swap", "shared__math__vector_normalize_length", "shared__task__timed__timed_effect_ring", "shared__task__timed__timed_ready",
}

# Wakka's earlier slot code sends only the reel symbols to the battle system.
EARLY_REELS = {
    "09609_wakka_reels__reel_spin", "09609_wakka_reels__result_strip", "09609_wakka_reels__slot_group_init", "09609_wakka_reels__slot_start",
}

FORMATION_SCENES = {
    "09559_delta_attack__scene", "09655_delta_attack_short__scene",
    "09711_delta_attack_variant__scene", "09712_delta_attack_variant_short__scene",
}

EARLY_FORMATION = FORMATION_SCENES | {
    "09559_delta_attack__delta_attack_actor_init", "09559_delta_attack__delta_attack_scene_init", "09559_delta_attack__formation_init",
}

JP_RUNTIMES = {
    "09192_valefor_summon__opus_runtime", "09198_oblivion__opus_runtime",
    "09214_mega_flare__opus_runtime", "09327_nova__opus_runtime", "09466_ronso_rage_nova__opus_runtime",
    "09613_enemy_valefor_summon__opus_runtime", "09651_mega_flare_short__opus_runtime",
    "09652_oblivion_short__opus_runtime", "09750_judgment_day__opus_runtime",
    "09754__opus_runtime",
}

EARLY_UNITS = {
    "09114_ixion_summon__camera_task", "09148_flare__scene_init", "09208_thors_hammer__scene_task",
    "09209_diamond_dust__ice_block_setup", "09223_seed_burst__effect_init", "09223_seed_burst__seed_task",
    "09441_tornado__burst_impact", "09476_wakizashi__waves", "09641_ixion_summon_short__camera_task",
    "09650_diamond_dust_short__focus_init", "09657_thors_hammer_underwater__scene_task",
}

JP_EFFECT_UNITS = {
    "09086__trail_fan_draw", "09196_anima_summon__camera_task", "09196_anima_summon__trail_fan_draw",
    "09209_diamond_dust__shards_update", "09228_worm_regurgitate__effect_init", "09243_gnaw__scene",
    "09392_metamorphosis__scene", "09394_metamorphosis__uv_shell", "09469_firaga_fury__scene_task",
    "09478_zanmato__blade_draw", "09483_thundaga_fury__scene_task", "09485_waterga_fury__scene_task",
    "09489_ultima_fury__scene_task", "09558_passado__volley", "09577_enemy_anima_summon__point_fan",
    "09645_anima_summon_short__camera_task", "09650_diamond_dust_short__shard_update",
}

JP_TARGET_UNITS = {
    "09230_blast_punch__fixed_matrix_rotations", "09230_blast_punch__override_matrix_rotations",
    "09251_electrocute__fixed_matrix_rotations", "09433_ring_appearance__attachment_visit",
    "09621_ultimate_jecht_shot__camera_update", "shared__ego__camera__camera_update",
}

JP_GCC29_UNITS = {
    "09064_scan__before_draw", "09064_scan__blend_half_frame", "09064_scan__blend_offset",
    "09064_scan__blur_16_tap", "09064_scan__blur_8_tap", "09064_scan__half_frame_capture",
    "09064_scan__scratch_copy", "09064_scan__darken_fade", "09064_scan__effect_init",
    "09064_scan__tint_rectangle", "09064_scan__blur_layer_update", "09064_scan__reticle_update",
    "09064_scan__wait_ready", "09142_death_spell__darken_screen", "09142_death_spell__glow_draw",
    "09142_death_spell__impact_init", "09142_death_spell__reaper_init",
    "09142_death_spell__effect_init", "09142_death_spell__scythe_slash_init",
    "09142_death_spell__target_offsets", "09142_death_spell__fade_update", "09232_doom__portal_init",
    "09395_mega_death__fade", "09395_mega_death__flash_init", "09395_mega_death__glow_model_draw",
    "09395_mega_death__path_jitter", "09395_mega_death__portal_init", "09395_mega_death__effect_init",
    "09395_mega_death__screen_tint", "09395_mega_death__soul_update",
    "09395_mega_death__wisp_pool_init", "09395_mega_death__wisp_pool_update",
    "09473_instant_death__particle_start", "09473_instant_death__scene_update",
    "09473_instant_death__effect_init", "09487_death_fury__debug_line", "09487_death_fury__end_motion",
    "09487_death_fury__fade_update", "09487_death_fury__orbit_init", "09487_death_fury__portal_init",
    "09487_death_fury__effect_init", "09487_death_fury__targets_update", "09574_blaster__beam_start",
    "09574_blaster__effect_init", "09575_hyper_blaster__hit_start", "09575_hyper_blaster__effect_init", "09706_title_logo_international__effect_init",
    "09706_title_logo_international__logo_start", "09706_title_logo_international__timed_scene_update", "09730_farplane_wind__fade",
    "09730_farplane_wind__orbit_init", "09730_farplane_wind__portal_init",
    "09730_farplane_wind__effect_init", "09730_farplane_wind__targets_update", "09574_blaster__blaster_scene",
    "families__death_magic__darken", "families__death_magic__death_glow_model",
}


def scene_sources():
    """Only JP includes scene 60. Reuse PAL objects where the ABI matches."""
    folder = Path("overlays/group11/jp_060")
    for item in json.loads((folder / "sources.json").read_text()):
        stem = item["source"]
        # Local scene units use a basename. Reused PAL units name their
        # directory too, so a stale reference cannot become a local file.
        if "__" in stem and stem not in SOURCE_INDEX:
            raise ValueError(f"Unknown PAL source {stem!r} in {folder}/sources.json")
        i = SOURCE_INDEX[stem] if "__" in stem else None
        src = OVERLAY_UNITS[i]["src"] if i is not None else str(folder / (stem + ".c"))
        yield dict(src=src, originals=i, mode=item.get("mode", ""), starts=item["starts"])


RELEASE_UNITS = [*OVERLAY_UNITS, *scene_sources()]
index_sources(RELEASE_UNITS)


def variant(key, effect, unit):
    if unit.get("mode"):
        return unit["mode"]
    stem = unit_stem(unit)
    if key in ("jp", "usa", "oct26", "sep28", "opm", "eudemo", "eubeta"):
        if (key in ("usa", "oct26", "sep28", "jp") and effect in (515, 611, 667, 668)
                and stem in EARLY_FORMATION):
            if key == "jp" and stem in (
                    "09655_delta_attack_short__scene", "09712_delta_attack_variant_short__scene"):
                return "jpdelta"
            return "delta"
        if effect == 662 and key != "jp":
            if stem in ("09706_title_logo_international__vram_swap", "09706_title_logo_international__timed_scene_update"):
                return "earlytitle"
            if stem in ("09706_title_logo_international__logo_start", "09706_title_logo_international__logo_update", "09706_title_logo_international__effect_init", "shared__task__timed__timed_ready"):
                return "title"
        if key in ("jp", "sep28", "oct26", "usa") and stem in EARLY_UNITS:
            return "early"
        if key in ("jp", "sep28", "oct26") and stem == "09525_salvage_deck_debris__debug_transform":
            return "early"
        if key in ("jp", "sep28", "oct26", "usa") and stem == "09558_passado__needle_hit_start":
            return "jpeffect" if key == "jp" else "early"
        if key == "jp" and stem in JP_EFFECT_UNITS:
            return "jpeffect"
        if key == "jp" and stem in JP_TARGET_UNITS:
            return "jpintr"
        if key in ("usa", "oct26") and stem in (
                "09744_extract_power__scene", "09745_extract_mana__scene",
                "09746_extract_speed__scene", "09747_extract_ability__scene"):
            return "extract"
        if key == "jp" and effect == 777:
            return "debugcopy"
        if key == "jp" and stem in JP_GCC29_UNITS:
            return "jp29effect"
        if key == "jp" and (stem == "09232_doom__effect_init" or effect == 429 and stem in (
                "shared__battle__damage__stored_damage_apply", "shared__particle__object_particle_step")):
            return "jp29"
        if (key == "jp" and effect in (20, 98, 351, 443, 530, 531, 686)
                and stem != "families__death_magic__transform_editor"
                and unit.get("cc", "") == "tools/cc/ee-gcc2.96/bin/ee-gcc"):
            return "jp29"
        if key == "usa" and stem in (
                "09748_immolation__scene", "09749_obliteration__scene",
                "09751_separation__scene", "09752_penance_death__scene"):
            return "penance"
        if stem in EARLY_REELS:
            return "reels"
        if stem in ("shared__particle__projectile__projectile_move", "09436_energy_rain__backflip_plan",
                    "09434_spiral_cut__afterimage"):
            return "early"
    if key == "oct26" and stem in ("shared__draw__screen__split_scanlines_draw", "shared__script__opus__scanline_command"):
        return "sprites"
    if (key in ("jp", "sep28", "opm", "eudemo", "eubeta") and not 691 <= effect <= 698
            and stem == "shared__task__effect_list_pool"):
        return "pool"
    if key == "jp" and stem in JP_RUNTIMES:
        if effect in (154, 608):
            return "quiet"
        if effect in (148, 170, 283, 422, 569, 607):
            return "jpstdio"
    if key == "jp" and stem in JP_LIBRARY_UNITS:
        # These copies omit the arc solver's diagnostic print.
        if stem == "shared__ego__math__trajectory_math" and effect in (178, 179, 420, 478):
            return ""
        return "jpeffect"
    if key == "jp" and stem == "shared__ego__character__chr" and effect not in JP_CLOTH_RESET2:
        return "cloth"
    if (key == "jp" and effect not in (162, 304, 430, 596, 598)
            and stem == "shared__character__cloth_reset"):
        return "cloth"
    if key == "jp-intl" and stem in FORMATION_SCENES:
        return "formation"
    if key == "intl" and effect == 662 and stem in TITLE:
        return "title"
    return ""


def object_name(i, version):
    return f"{version}{i}.o"


def source_index(key, i):
    if i >= len(OVERLAY_UNITS):
        old = RELEASE_UNITS[i]["originals"]
        return i if old is None else old
    if key == "jp":
        alt = JP_SOURCES.get(unit_stem(OVERLAY_UNITS[i]))
        if alt:
            return SOURCE_INDEX[alt]
    return i


def compile_options(i, version):
    unit = RELEASE_UNITS[i]
    flags = unit.get("cflags", ["-O2"])
    cc = unit.get("cc", CC)
    if version == "sprites":
        flags = [*flags, "-DFFX_EFFECT_EARLY_SPRITES"]
    elif version in ("delta", "jpdelta"):
        flags = [*flags, "-DFFX_EFFECT_EARLY_DELTA"]
        if version == "jpdelta":
            flags.append("-DFFX_EFFECT_JP_DELTA")
    elif version == "early":
        flags = [*flags, "-DFFX_EFFECT_EARLY"]
    elif version == "reels":
        flags = [*flags, "-DFFX_EFFECT_EARLY_REELS"]
    elif version == "pool":
        flags = [*flags, "-DFFX_EFFECT_EARLY_POOL"]
    elif version == "quiet":
        flags = [*flags, "-DFFX_EFFECT_QUIET_RUNTIME"]
    elif version == "jpstdio":
        flags = [*flags, "-DFFX_EFFECT_JP_STDIO"]
    elif version == "jpintr":
        flags = [*flags, "-DFFX_TARGET_JP"]
    elif version == "extract":
        flags = [*flags, "-DFFX_EFFECT_EARLY_EXTRACT"]
    elif version == "penance":
        flags = [*flags, "-DFFX_EFFECT_EARLY_PENANCE"]
    elif version == "jpeffect":
        flags = [*flags, "-DFFX_EFFECT_JP"]
    elif version == "cloth":
        flags = [*flags, "-DFFX_EFFECT_CLOTH_RESET"]
    elif version == "formation":
        flags = [*flags, "-DFFX_TARGET_JP_INTL"]
    elif version == "debugcopy":
        cc, flags = CC, ["-O2", "-DFFX_EFFECT_DEBUG_COPY"]
    elif version in ("scene", "sceneopt", "sceneclass"):
        cc = CC
        flags = ["-O2" if version == "sceneopt" else "-O0", "-DFFX_EFFECT_JP_060"]
        if version == "sceneclass":
            flags.append("-DFFX_EGO_SET_CLASS_LAST")
    elif version == "jp29effect":
        cc, flags = CC, ["-O2", "-DFFX_EFFECT_JP"]
    elif version == "jp29":
        cc, flags = CC, ["-O2"]
    elif version == "earlytitle":
        cc, flags = CC, ["-O2", "-DFFX_EFFECT_EARLY_TITLE"]
    elif version == "title":
        cc, flags = CC, ["-O2", "-DFFX_TARGET_INTL"]
    return cc, [*flags, "-G0", "-g0", "-Iinclude", "-Ioverlays"]


def compile_one(folder, i, version):
    unit = RELEASE_UNITS[i]
    obj = folder / object_name(i, version)
    cc, flags = compile_options(i, version)
    cmd = [cc, "-c", *flags, unit["src"], "-o", obj]
    result = subprocess.run(cmd, capture_output=True, text=True)
    if result.returncode:
        raise ValueError(f"{unit['src']}: {result.stderr}")
    subprocess.run([CROSS + "objcopy", obj, obj], check=True)


def release_layouts(key, unit):
    if "starts" in unit:
        if key == "jp":
            for offset in unit["starts"]:
                yield dict(cid=FIRST_PAL + 60, text_start=BASE + int(offset, 0), syms={})
        return
    for item in unit_layouts(unit):
        yield item
        # The extra debug copy in JP is a variant of effect zero.
        if (key == "jp" and item["cid"] == FIRST_PAL
                and unit_stem(unit) in ("09044__debug_boot", "09044__debug_map_texture_command")):
            yield dict(item, cid=FIRST_PAL + 777)


def compile_objects(folder, keys):
    """Compile each source and flag combination once across all selected releases."""
    jobs = {(source_index(k, i), variant(k, item["cid"] - FIRST_PAL, u))
            for i, u in enumerate(RELEASE_UNITS) for k in keys for item in release_layouts(k, u)}
    print(f"Compiling {len(jobs)} overlay objects", flush=True)
    with ThreadPoolExecutor(10) as pool:
        list(pool.map(lambda job: compile_one(folder, *job), sorted(jobs)))


@dataclass
class Placement:
    src: str
    obj: Object
    offset: int
    symbols: dict
    object_file: str = ""


def read_source(path, funcs):
    blob = path.read_bytes()
    obj = read_object(blob, partial=True)
    parts = sections(blob)
    if ".ffx_omitted" in parts or any(parts.get(k, (0, b""))[1] for k in (".data", ".sdata", ".lit8")):
        raise ValueError(f"{path}: unexpected data or incomplete assembly")
    names = {name for _, _, name in obj.relocations}
    for _, relocs in obj.extras.values():
        names.update(name for _, _, name in relocs)
    if any(n.startswith(".") and n not in (".text", ".rodata") for n in names):
        raise ValueError(f"{path}: unsupported input section")
    return obj, {s: resident_symbol(s, funcs) for s in names if not s.startswith(".")}


def placements(folder, key="pal"):
    """Index the PAL manifests by effect number, independent of absolute file indices."""
    funcs = load_funcs_txt()
    groups = defaultdict(list)
    for i, unit in enumerate(RELEASE_UNITS):
        cache = {}
        source = source_index(key, i)
        for item in release_layouts(key, unit):
            start = item["text_start"]
            effect = item["cid"] - FIRST_PAL
            version = variant(key, effect, unit)
            if version not in cache:
                cache[version] = read_source(folder / object_name(source, version), funcs)
            obj, resident = cache[version]
            if "starts" not in unit and source == i and not version and len(obj.text) != item["text_end"] - start:
                raise ValueError(f"{unit['src']}: unexpected text size")
            syms = {s: item["syms"].get(s, v) for s, v in resident.items()}
            if "starts" in unit:
                # The same method occurs in several classes with different
                # vtables and forwarding destinations. Give each a local name.
                # This old EE export has no named counterpart in retail PAL.
                if "g_packet_buf_default" in syms:
                    syms["g_packet_buf_default"] = 0x218888
                for name, addr in syms.items():
                    if addr is None:
                        syms[name] = f"{name}@{start - BASE}"
            if ".rodata" in obj.extras:
                syms[".rodata"] = item.get("rodata_start", unit.get("rodata_start"))
                if version and syms[".rodata"] is None:
                    # A variant can introduce a literal with no PAL address.
                    syms[".rodata"] = f".rodata@{start - BASE}"
            if version == "extract" and "g_extract_sound_cue_alt" in syms:
                syms["g_extract_sound_cue_alt"] = item["syms"]["g_extract_sound_cue"] + 4
            if key == "jp" and effect == 199 and "effect_target_get_btl_pos" in syms:
                syms["effect_target_get_btl_pos"] = BASE + 0x11f8
            # The earlier tables and messages have no PAL counterpart.
            for symbol in ("g_passado_hit_motion_kinds", "g_regurgitate_init_msg", "g_sound_cue_1",
                           "death_debug_vector", "effect_debug_screen_print", "effect_debug_print_vec",
                           "g_msg_jimen", "g_msg_hit", "g_msg_change", "g_msg_s0time", "g_effect_frame",
                           "g_msg_s1_title_init", "g_msg_tt_terminate_time", "g_msg_op_effect_init",
                           "g_msg_vec4", "g_msg_b", "g_msg_ok", "g_msg_out0", "g_msg_out1",
                           "g_msg_in", "g_msg_a", "g_msg_clip_params", "effect_debug_log"):
                if version and symbol in syms and syms[symbol] is None:
                    syms[symbol] = symbol
            if None in syms.values():
                raise ValueError(f"{unit['src']}: unknown symbol or input section")
            groups[effect].append(Placement(RELEASE_UNITS[source]["src"], obj, start - BASE, syms,
                                            object_name(source, version)))
    for group in groups.values():
        # Layout selections index this list. Equal addresses keep manifest
        # order, independently of the source file names.
        group.sort(key=lambda p: p.offset)
    return groups


def linked_parts(obj, symbols):
    yield symbols[".text"] - BASE, relocate(obj.text, obj.relocations, symbols)
    for name, (raw, relocs) in obj.extras.items():
        yield symbols[name] - BASE, relocate(raw, relocs, symbols)


def matches(obj, symbols, data):
    return all(pos >= 0 and not pos % 4 and data[pos:pos + len(part)] == part
               for pos, part in linked_parts(obj, symbols))


def candidate(entry, offset, data):
    """Infer a proposal only. The final check uses the stored symbol map and a fresh link."""
    obj = entry.obj
    block = data[offset:offset + len(obj.text)]
    if len(block) != len(obj.text):
        return None
    symbols = resolve_relocations(obj, BASE + offset, block, 0)
    if any(n not in symbols for n in entry.symbols):
        return None
    if not matches(obj, symbols, data):
        return None
    moves = {BASE + entry.offset: BASE + offset}
    for name, old in entry.symbols.items():
        new = symbols[name]
        if is_local(old) != is_local(new) or new >= 0x02100000 or moves.setdefault(old, new) != new:
            return None
    return moves


def locate(entry, data):
    try:
        moves = candidate(entry, entry.offset, data)
        if moves:
            return moves
    except ValueError:
        pass
    if len(entry.obj.text) < 32:
        return None
    found = None
    try:
        for addr, _ in candidates(entry.obj, (BASE, data)):
            try:
                moves = candidate(entry, addr - BASE, data)
            except ValueError:
                continue
            if moves:
                if found is not None:
                    return None
                found = moves
    except ValueError:
        return None
    return found


def code_end(data):
    boundary = word(data, 28) - BASE
    return boundary if 0x100 < boundary <= len(data) else len(data) & ~3


def is_local(addr):
    return isinstance(addr, str) or BASE <= addr < 0x2000000


def local_key(addr):
    return addr if isinstance(addr, str) else str(addr - BASE)


def anchored_offset(start, anchors, locations):
    """Use a direct pointer or two surrounding addresses that moved by the same amount."""
    i = bisect_left(anchors, start)
    if i < len(anchors) and anchors[i] == start:
        return locations[start] - BASE
    if 0 < i < len(anchors):
        left, right = anchors[i-1:i+1]
        shift = locations[left] - left
        if locations[right] - right == shift:
            return start + shift - BASE
    return None


def discover(groups, effects, known=None):
    """Require one address per resident symbol and per effect-local symbol."""
    if known is None:
        known = {}
    claims = defaultdict(set)
    possible = {}
    for effect, data in effects:
        prefix = data[:code_end(data)]
        entries = groups.get(effect, ())
        for idx, entry in enumerate(entries):
            moves = locate(entry, prefix)
            if moves and not any(a in known and known[a] != v for a, v in moves.items()):
                possible[effect, idx] = moves
        # Forwarders have identical bodies and differ only in the address of
        # another local routine. Prefer the displacement of the surrounding
        # library over a coincidental match at an unchanged PAL address.
        anchors = {}
        for i, unit in enumerate(entries):
            moves = possible.get((effect, i))
            if moves and len(unit.obj.text) >= 128:
                start = BASE + unit.offset
                anchors[start] = moves[start] - start
        locations = sorted(anchors)
        if any(anchors.values()):
            for idx, unit in enumerate(entries):
                start = BASE + unit.offset
                pos = bisect_left(locations, start)
                nearby = locations[max(0, pos - 4):pos + 4]
                shifts = Counter(anchors[a] for a in nearby)
                shift, votes = shifts.most_common(1)[0]
                if not shift or votes < 2 or unit.offset + shift < 0:
                    continue
                if possible.get((effect, idx), {}).get(start) == start + shift:
                    continue
                try:
                    moves = candidate(unit, unit.offset + shift, prefix)
                except ValueError:
                    continue
                if moves and not any(a in known and known[a] != v for a, v in moves.items()):
                    possible[effect, idx] = moves
        for idx in range(len(entries)):
            for addr, target in possible.get((effect, idx), {}).items():
                claims[effect if is_local(addr) else None, addr].add(target)
        # A run of short callbacks can move with the next unit. Require a
        # placed predecessor too, and check its aligned end against the run.
        anchors = [i for i in range(len(entries)) if (effect, i) in possible]
        for left, right in zip(anchors, anchors[1:]):
            if right == left + 1:
                continue
            prev, nxt = entries[left], entries[right]
            cursor = possible[effect, left][BASE + prev.offset] - BASE + len(prev.obj.text)
            cursor = (cursor + 7) & ~7
            stop = possible[effect, right][BASE + nxt.offset] - BASE
            run = {}
            for idx in range(left + 1, right):
                p = entries[idx]
                addr = stop + p.offset - nxt.offset
                if (p.obj.relocations or p.obj.extras or len(p.obj.text) >= 32 or addr < 0
                        or addr != run.get(p.offset, cursor)
                        or prefix[addr:addr + len(p.obj.text)] != p.obj.text):
                    break
                run[p.offset] = addr
                cursor = addr + len(p.obj.text)
            else:
                if cursor == stop:
                    for idx in range(left + 1, right):
                        pos = entries[idx].offset
                        possible[effect, idx] = {BASE + pos: BASE + run[pos]}
                        claims[effect, BASE + pos].add(BASE + run[pos])

        # Multiple identical copies of the child-list helpers are common.
        # Anchor their position using the relocated references from other units.
        locations = {}
        for idx in range(len(entries)):
            for a in possible.get((effect, idx), {}):
                if isinstance(a, int) and is_local(a) and len(claims[effect, a]) == 1:
                    locations[a] = next(iter(claims[effect, a]))
        anchors = sorted(locations)
        for idx, entry in enumerate(entries):
            if (effect, idx) in possible:
                continue
            offset = anchored_offset(BASE + entry.offset, anchors, locations)
            if offset is None or offset < 0:
                continue
            try:
                moves = candidate(entry, offset, prefix)
            except ValueError:
                continue
            if not moves or any(a in known and known[a] != v for a, v in moves.items()):
                continue
            targets = {(effect if is_local(a) else None, a): v for a, v in moves.items()}
            if any(claims[k] and claims[k] != {v} for k, v in targets.items()):
                continue
            possible[effect, idx] = moves
            for k, v in targets.items():
                claims[k].add(v)

    resident = {}
    layouts = {}
    for effect, entries in groups.items():
        selected = []
        local = {}
        for idx, entry in enumerate(entries):
            moves = possible.get((effect, idx))
            if not moves or any(len(claims[effect if is_local(a) else None, a]) != 1 for a in moves):
                continue
            selected.append(idx)
            for addr, target in moves.items():
                if not is_local(addr):
                    resident[hex(addr)] = hex(target)
                elif addr != target:
                    local[local_key(addr)] = target - BASE
        if selected:
            layouts[str(effect)] = dict(units=compact(selected), moves=local)
    return dict(resident=resident, effects=layouts)


def compact(indices):
    """Inclusive runs of indices in each effect's ordered source list."""
    runs = []
    for i in indices:
        if runs and runs[-1][1] == i - 1:
            runs[-1][1] = i
        else:
            runs.append([i, i])
    return runs


def indices(runs, size):
    prev = -1
    for start, stop in runs:
        if not prev < start <= stop < size:
            raise ValueError("Invalid overlay placement run")
        yield from range(start, stop + 1)
        prev = stop


def union(spans):
    result = []
    for a, b in sorted(spans):
        if result and result[-1][1] >= a:
            result[-1] = (result[-1][0], max(result[-1][1], b))
        else:
            result.append((a, b))
    return result


def known_addresses(key, spec):
    """Use independently linked EE definitions and pinned EE externals as anchors."""
    path = Path("build/targets") / key / "progress.json"
    progress = json.loads(path.read_bytes())
    if progress["sha256"] != spec["elf_sha256"]:
        raise ValueError(f"{key}: stale EE report")
    layout = json.loads(Path("config/targets", spec.get("layout", key) + ".json").read_bytes())
    funcs = load_funcs_txt()
    known = {}
    for name, addr in {**layout["symbols"], **progress.get("text_objects", {}), **progress["functions"]}.items():
        old = resident_symbol(name, funcs)
        if old is not None and not is_local(old):
            known[old] = int(addr, 0)
    return known


# Earlier archives reuse complete families under other effect numbers.
# Each donor keeps its own PAL address space for effect-local symbols.
RELATED_EFFECTS = {
    434: (610,),
    706: (516,),
}
JP_RELATED_EFFECTS = {
    20: (690,), 60: (4, 3), 98: (666, 690), 188: (690,), 351: (641, 505),
    429: (711,), 443: (690,), 530: (641, 690), 531: (641, 690), 662: (711, 658),
    686: (690,), 777: (0,),
}


def related_effects(key, number):
    sources = RELATED_EFFECTS.get(number, ())
    if key == "jp":
        sources += JP_RELATED_EFFECTS.get(number, ())
    return sources


def function_entry(entry, name):
    """Split at a compiler symbol and retain its relocations and literal pool."""
    from tools.port_functions import fragment

    obj = fragment(entry.obj, name)
    names = {symbol for _, _, symbol in obj.relocations if symbol != ".text"}
    symbols = {}
    for symbol in names:
        if symbol in entry.obj.definitions:
            symbols[symbol] = BASE + entry.offset + entry.obj.definitions[symbol]
        elif symbol in entry.symbols:
            symbols[symbol] = entry.symbols[symbol]
        else:
            raise ValueError(f"{entry.src}: unknown local symbol {symbol}")
    return Placement(entry.src, obj, entry.offset + entry.obj.definitions[name], symbols,
                     entry.object_file)


def selected_entries(entries, item):
    whole = list(indices(item["units"], len(entries)))
    for i in whole:
        yield entries[i]
    for index, names in item.get("functions", {}).items():
        i = int(index)
        if not 0 <= i < len(entries) or i in whole or not names or len(names) != len(set(names)):
            raise ValueError("Invalid overlay function selection")
        for name in names:
            yield function_entry(entries[i], name)


def adjust_helpers(entries, item, data, resident):
    """Identical copies can match at their PAL address despite moving as a group."""
    used = set(indices(item["units"], len(entries)))
    counts = Counter(unit.src for unit in entries)
    starts = {BASE + entries[i].offset: BASE + item["moves"].get(str(entries[i].offset), entries[i].offset)
              for i in used if counts[entries[i].src] == 1}
    anchors = sorted(starts)
    referenced = {a for i in used for a in entries[i].symbols.values() if is_local(a)}
    for i, unit in enumerate(entries):
        addr = BASE + unit.offset
        if addr in starts or addr in referenced:
            continue
        off = anchored_offset(addr, anchors, starts)
        if off is None:
            left = max((j for j in used if j < i), default=None)
            right = min((j for j in used if j > i), default=None)
            if left is None:
                continue
            previous = entries[left]
            end = item["moves"].get(str(previous.offset), previous.offset) + len(previous.obj.text)
            off = (end + 7) & ~7
            if previous.offset == unit.offset:
                continue
            if (i + 1 in used and entries[i+1].offset == unit.offset + len(unit.obj.text)
                    and entries[i+1].obj.text == unit.obj.text
                    and item["moves"].get(str(entries[i+1].offset), entries[i+1].offset) == off):
                continue
            if left + 1 != i:
                # A whole function was removed. Accept a lone callback
                # only when it exactly fills the gap between known units.
                if right is None:
                    continue
                nxt = entries[right].offset
                if (off + len(unit.obj.text) + 7) & ~7 != item["moves"].get(str(nxt), nxt):
                    continue
        if off < 0:
            continue
        try:
            moves = candidate(unit, off, data)
        except ValueError:
            continue
        if not moves:
            continue
        for a, v in moves.items():
            if a == addr:
                continue
            if is_local(a):
                target = item["moves"].get(local_key(a))
                expected = BASE + target if target is not None else a
            else:
                expected = resident.get(a)
            if expected != v:
                break
        else:
            if off != unit.offset:
                item["moves"][str(unit.offset)] = off
            used.add(i)
    item["units"] = compact(sorted(used))


def callback_pairs(entries, item, data, remaining):
    """Cover paired return stubs when discovery found only the second copy."""
    used = set(indices(item["units"], len(entries)))
    for i, unit in enumerate(entries):
        if i in used or unit.obj.relocations or unit.obj.extras:
            continue
        if len(unit.obj.text) != 16 or unit.obj.text[:8] != unit.obj.text[8:]:
            continue
        for j in sorted(used):
            stub = entries[j]
            if stub.obj.text != unit.obj.text[:8] or stub.obj.relocations or stub.obj.extras:
                continue
            off = item["moves"].get(str(stub.offset), stub.offset)
            start = off - 8 if remaining.get(off - 8) == off else off
            if (start == off and remaining.get(off + 8) != off + 16) or start < 0:
                continue
            if data[start:start + 16] != unit.obj.text:
                continue
            item["moves"][str(unit.offset)] = start
            used.add(i)
            remaining.pop(start, None)
            remaining.pop(start + 8, None)
            break
    item["units"] = compact(sorted(used))


def extend_selection(entries, item, data, remaining, resident):
    """Use complete units first, then independently link functions in changed units."""
    local = {}
    ends = {}
    for entry in selected_entries(entries, item):
        for addr in [BASE + entry.offset, *entry.symbols.values()]:
            if is_local(addr):
                target = item["moves"].get(local_key(addr))
                local[addr] = BASE + target if target is not None else addr

        end = BASE + entry.offset + len(entry.obj.text)
        ends[end] = local[BASE + entry.offset] + len(entry.obj.text)

    def choose(entry):
        start = BASE + entry.offset
        anchors = sorted(a for a in local if isinstance(a, int))
        predicted = anchored_offset(start, anchors, local)
        if predicted is None and start in ends:
            predicted = ends[start] - BASE
        stop = start + len(entry.obj.text)
        if predicted is None and stop in local:
            predicted = local[stop] - BASE - len(entry.obj.text)
        options = []
        size = len(entry.obj.text)
        for pos, end in remaining.items():
            if size < end - pos or (size < 32 and pos != predicted):
                continue
            if word(entry.obj.text, 0) >> 26 != word(data, pos) >> 26:
                continue
            try:
                moves = candidate(entry, pos, data)
            except ValueError:
                continue
            if not moves or any((local if is_local(addr) else resident).get(addr, value) != value
                                for addr, value in moves.items()):
                continue
            options.append((pos, moves))
            if pos == predicted:
                return pos, moves
        if len(options) == 1 and size >= 32:
            return options[0]
        return None

    used = set(indices(item["units"], len(entries)))
    pool = [(i, None, unit) for i, unit in enumerate(entries) if i not in used]
    for split in (False, True):
        if not remaining:
            break
        if split:
            pool = []
            for i, entry in enumerate(entries):
                if i in used or len(entry.obj.sizes) < 2:
                    continue
                for name in entry.obj.sizes:
                    try:
                        unit = function_entry(entry, name)
                    except ValueError:
                        continue
                    pool.append((i, name, unit))
        pool.sort(key=lambda t: -len(t[2].obj.text))
        while pool and remaining:
            later = []
            for i, name, unit in pool:
                match = choose(unit)
                if match is None:
                    later.append((i, name, unit))
                    continue
                start, moves = match
                end = start + len(unit.obj.text)
                ends[BASE + unit.offset + len(unit.obj.text)] = BASE + end
                for pos in list(remaining):
                    if start <= pos and remaining[pos] <= end:
                        del remaining[pos]
                if name is None:
                    used.add(i)
                else:
                    item.setdefault("functions", {}).setdefault(str(i), []).append(name)
                for addr, value in moves.items():
                    if is_local(addr):
                        local[addr] = value
                        if addr != value:
                            item["moves"][local_key(addr)] = value - BASE
                    else:
                        resident[addr] = value
            if len(later) == len(pool):
                break
            pool = later
    item["units"] = compact(sorted(used))


def extend_layout(key, groups, layout, effects, known):
    resident = {int(a, 0): int(v, 0) for a, v in layout["resident"].items()}
    anchors = known | resident
    for number, data in effects:
        item = layout["effects"].get(str(number), dict(units=[], moves={}))
        entries = groups.get(number, ())
        standalone = key == "jp" and number in (60, 777)
        if standalone:
            separate = discover({number: entries}, [(number, data)])
            item = separate["effects"].get(str(number), dict(units=[], moves={}))
            item["resident"] = separate["resident"]
            layout["effects"][str(number)] = item
        symbols = ({int(a, 0): int(v, 0) for a, v in item["resident"].items()}
                   if standalone else anchors)
        if (sum(1 for _ in indices(item["units"], len(entries))) == len(entries)
                and number not in RELATED_EFFECTS and number not in JP_RELATED_EFFECTS):
            continue
        adjust_helpers(entries, item, data, symbols)
        spans, _ = build_effect(entries, item, symbols, data)
        end = code_end(data)
        words = struct.unpack_from(f"<{end//4}I", data)
        remaining = {a: b for a, b in function_ranges(words, end)[2]
                     if a < b and not any(l <= a and b <= h for l, h in spans)}
        if not remaining:
            continue
        # Two extra effects on the JP disc call earlier EE builds. In 60,
        # _pppRunPart and its heap global differ. In 777 even printf and
        # memset use the older addresses. Keep each symbol map independent.
        callback_pairs(entries, item, data, remaining)
        extend_selection(entries, item, data[:end], remaining, symbols)
        for source in related_effects(key, number):
            donor = dict(units=[], moves={})
            extend_selection(groups[source], donor, data[:end], remaining, symbols)
            if donor["units"] or donor.get("functions"):
                item.setdefault("imports", {})[str(source)] = donor
        if not any(item.get(section) for section in ("units", "functions", "imports")):
            continue
        layout["effects"][str(number)] = item
        residents = item.setdefault("resident", {}) if standalone else layout["resident"]
        for group, part in [(number, item), *((int(n), v) for n, v in item.get("imports", {}).items())]:
            for entry in selected_entries(groups.get(group, ()), part):
                for addr in entry.symbols.values():
                    if not is_local(addr):
                        residents[hex(addr)] = hex(symbols[addr])


def build_effect(entries, item, resident, data, pal=False):
    """Validate all sections including literals before crediting any function."""
    spans = []
    moves = item["moves"]
    units = 0
    for unit in selected_entries(entries, item):
        symbols = {".text": BASE + unit.offset, **unit.symbols}
        if not pal:
            for name, value in symbols.items():
                if is_local(value):
                    if local_key(value) in moves:
                        symbols[name] = BASE + moves[local_key(value)]
                    elif isinstance(value, str):
                        raise ValueError(f"Unplaced section {value} in {unit.src}")
                else:
                    symbols[name] = resident[value]
        if not matches(unit.obj, symbols, data):
            raise ValueError(f"Mismatch in {unit.src} at {symbols['.text']:#x}")
        start = symbols[".text"] - BASE
        spans.append((start, start + len(unit.obj.text)))
        units += 1
    return union(spans), units


def function_stats(data, ranges):
    end = code_end(data)
    words = struct.unpack_from(f"<{end//4}I", data)
    _, _, spans = function_ranges(words, end)
    count = matched = total = covered = 0
    for start, stop in spans:
        if stop <= start:
            continue
        count += 1
        total += stop - start
        if any(lo <= start and stop <= hi for lo, hi in ranges):
            matched += 1
            covered += stop - start
    if not count:
        raise ValueError("No functions found in overlay")
    return dict(functions=count, matched=matched, code_bytes=total, matched_bytes=covered)


def verify(key, groups, layout, effects):
    """Rebuild only from the fixed layout. The disc supplies comparison bytes."""

    pal = key == "pal"
    numbers = set(layout.get("effects", {}))
    resident = {int(a, 0): int(v, 0) for a, v in layout.get("resident", {}).items()}
    stats = Counter()
    details = {}

    def check():
        for number, data in effects:
            yield number, data
            entries = groups.get(number, [])
            if pal:
                item = dict(units=[[0, len(entries) - 1]], moves={})
            else:
                item = layout["effects"].get(str(number), dict(units=[], moves={}))
            try:
                symbols = resident
                if "resident" in item:
                    if key != "jp" or number not in (60, 777):
                        raise ValueError("Unexpected independent EE address space")
                    symbols = {int(a, 0): int(v, 0) for a, v in item["resident"].items()}
                ranges, units = build_effect(entries, item, symbols, data, pal)
                for source, donor in item.get("imports", {}).items():
                    if int(source) not in related_effects(key, number):
                        raise ValueError(f"Unknown source effect {source}")
                    more, n = build_effect(groups[int(source)], donor, symbols, data)
                    ranges = union(ranges + more)
                    units += n
                counts = function_stats(data, ranges)
            except ValueError as exc:
                raise ValueError(f"{key} effect {number}: {exc}") from exc
            numbers.discard(str(number))
            stats.update(counts)
            stats.update(units=units, containers=1, complete=int(counts["matched"] == counts["functions"]))
            details[str(number)] = dict(file=layout["first"] + number, units=units, **counts, ranges=ranges)

    actual = bundle_digest(check())
    if numbers or actual != layout["sha256"]:
        raise ValueError(f"{key}: missing or changed overlay references")
    if pal and stats["functions"] != stats["matched"]:
        raise ValueError("Incomplete PAL effect coverage")
    return dict(target=key, sha256=actual, **stats, effects=details)


def layout_path(key, spec):
    return LAYOUTS / (spec.get("layout", key) + ".json")


def registered(report):
    """Pin the exact credited intervals as well as aggregate counts."""
    fields = ("units", "containers", "complete", "functions", "matched", "code_bytes", "matched_bytes")
    ranges = {n: item["ranges"] for n, item in report["effects"].items()}
    digest = hashlib.sha256(json.dumps(ranges, sort_keys=True).encode()).hexdigest()
    return dict(ranges_sha256=digest, **{k: report[k] for k in fields})


def check_release(key, objects, *, port=False, apply=False):
    from tools.targets import REGISTRY, load_reference

    spec = REGISTRY[key]
    folder = Path("build/targets") / key
    folder.mkdir(parents=True, exist_ok=True)
    output = folder / "overlays.json"
    if not port:
        output.unlink(missing_ok=True)
    load_reference(key, spec)
    path = layout_path(key, spec)
    original = path.read_bytes()
    layout = json.loads(original)
    expected = layout["expected"]
    bundle = reference_path(key, spec)
    groups = placements(objects, key)
    if port:
        if key == "pal" or key != spec.get("layout", key):
            raise ValueError("Port a non-PAL layout using its primary release key")
        known = known_addresses(key, spec)
        layout.update(discover(groups, read_bundle(bundle), known))
        extend_layout(key, groups, layout, read_bundle(bundle), known)
    report = verify(key, groups, layout, read_bundle(bundle))
    actual = registered(report)
    if port:
        layout["expected"] = actual
        if apply:
            previous = json.loads(original)
            for effect, old in previous["effects"].items():
                n = len(groups[int(effect)])
                new = layout["effects"].get(effect, {"units": []})
                if set(indices(old["units"], n)) - set(indices(new["units"], n)):
                    raise ValueError(f"{key} effect {effect}: lost previously registered units")
            if actual["matched_bytes"] < expected["matched_bytes"] or path.read_bytes() != original:
                raise ValueError("Overlay coverage decreased or layout changed during discovery")
            write_json(path, layout)
        else:
            write_json(folder / "overlays-proposed.json", layout)
            output = folder / "overlays-preview.json"
    elif actual != expected:
        raise ValueError(f"{key}: verified overlay ranges changed")
    write_json(output, report)
    print(f"{key}: {actual['matched']:,}/{actual['functions']:,} discovered functions, "
          f"{actual['matched_bytes']:,}/{actual['code_bytes']:,} code bytes, "
          f"{actual['complete']}/{actual['containers']} effects with all discovered code matched",
          flush=True)


def main():
    import argparse
    from tools.overlay_disc import extract
    from tools.targets import REGISTRY, resolve

    parser = argparse.ArgumentParser(description=__doc__)
    sub = parser.add_subparsers(dest="action", required=True)
    sub.add_parser("verify-all")
    for action in ("extract", "verify", "port"):
        cmd = sub.add_parser(action)
        cmd.add_argument("target", choices=REGISTRY)
        if action == "extract":
            cmd.add_argument("image", type=Path)
        if action == "port":
            cmd.add_argument("--apply", action="store_true")
    args = parser.parse_args()
    if args.action == "verify-all":
        keys = []
        for k, spec in REGISTRY.items():
            if "alias" in spec:
                continue
            if "elf_sha256" not in spec:
                print(f"{k}: unverified disc")
            elif not reference_path(k, spec).is_file():
                print(f"{k}: missing group 0x11 inputs")
            else:
                keys.append(k)
        if not keys:
            raise ValueError("No group 0x11 inputs found. Run make extract-target-overlays first")
    else:
        key, spec = resolve(args.target)
        if "elf_sha256" not in spec:
            raise ValueError(f"{key}: unverified disc")
        if args.action == "extract":
            extract(key, spec, args.image, json.loads(layout_path(key, spec).read_bytes()))
            return
        if not reference_path(key, spec).is_file():
            raise ValueError(f"Run make extract-target-overlays TARGET={key} ISO=/path/to/disc.iso first")
        keys = [key]
    with tempfile.TemporaryDirectory() as tmp:
        folder = Path(tmp)
        compile_objects(folder, keys)
        for k in keys:
            check_release(k, folder, port=args.action == "port", apply=getattr(args, "apply", False))


if __name__ == "__main__":
    try:
        main()
    except (ValueError, OSError) as exc:
        raise SystemExit(str(exc))
