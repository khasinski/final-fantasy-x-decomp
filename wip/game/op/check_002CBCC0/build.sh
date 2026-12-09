set -eu
cd /work
for f in trial driver;do
 compiler=tools/cc/ee-gcc2.9-991111-01/bin/ee-gcc
 if [ -f "/tmp/job/$f.compiler" ]; then read -r compiler < "/tmp/job/$f.compiler"; fi
 set --
 if [ -f "/tmp/job/$f.cflags" ]; then
  while IFS= read -r flag; do set -- "$@" "$flag"; done < "/tmp/job/$f.cflags"
 fi
 python3 tools/ccwrap.py "$compiler" /tmp/job/$f.c /tmp/job/$f.o -O2 -G0 -g0 -Iinclude -DINCLUDE_ASM_USE_MACRO_INC=0 "$@"
 mipsel-linux-gnu-objcopy /tmp/job/$f.o /tmp/job/$f.o
done
mipsel-linux-gnu-as -march=r5900 -mabi=eabi -EL -o /tmp/job/entry.o /tmp/job/entry.s
mipsel-linux-gnu-objcopy /tmp/job/entry.o /tmp/job/entry.o
mipsel-linux-gnu-ld -EL -T /tmp/job/layout.ld -o /tmp/job/test.elf /tmp/job/entry.o /tmp/job/driver.o /tmp/job/trial.o
