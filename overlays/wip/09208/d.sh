#!/bin/sh
# usage: overlays/wip/09208/d.sh [src.c] [--ctx N]  -- ovdiff for 9208 DFA0 with local symbols resolved
cd "$(dirname "$0")/../../.."
SRC=${1:-overlays/wip/09208/ovl_09208_dfa0.c}
[ $# -gt 0 ] && shift
SYMS=$(grep -oE '\b(D|func)_01B[0-9A-F]{5}\b' "$SRC" | sort -u | sed -E 's/^((D|func)_(01B[0-9A-F]{5}))$/\1=0x\3/')
python3 ${DIFF:-tools/ovdiff.py} "$SRC" 9208 0x01B0DFA0 0x01B0F858 $SYMS "$@"
