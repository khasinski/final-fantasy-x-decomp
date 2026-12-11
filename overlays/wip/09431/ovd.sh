#!/bin/sh
# usage: overlays/wip/09431/ovd.sh <src.c> <start> <end> [extra args]
# Runs tools/ovdiff.py, resolving overlay-local D_/func_ symbols automatically.
cd "$(dirname "$0")/../../.." || exit 1
src=$1; s=$2; e=$3; shift 3
syms=$(grep -oE '\b(D|func)_01B[0-9A-Fa-f]{5}\b' "$src" | sort -u | sed -E 's/^(D|func)_(.*)$/&=0x\2/')
exec python3 tools/ovdiff.py "$src" 9431 "$s" "$e" $syms "$@"
