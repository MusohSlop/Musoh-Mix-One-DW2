#!/bin/bash
# Set up (and optionally run) a decomp-permuter directory for one function.
#
#   tools/permute.sh FUNC SRC.c DIR [compile.py profile flags...]
#   DECOMP_PERMUTER=/path/to/decomp-permuter  (vendor checkout, not part of this repo)
#   PERMUTE_RUN="-j2 --stop-on-zero"         (optional: run permuter.py DIR with these flags)
#   PERMUTE_REGION=us                        (optional: target from that region's executable; FUNC is
#                                             its name or region address; pass --flag=-DDW2_REGION=1
#                                             in the profile flags unless SRC is already preprocessed)
#
# DIR gets base.c (copy of SRC.c), target.o (tools/export_target_o.py, verified against the
# original bytes), compile.sh (tools/ee-gcc/compile.py with the given profile flags) and
# settings.toml (gcc weights, pinned R5900 objdump). The permuter score is a heuristic only:
# a candidate counts only after tools/check.py reports MATCH for it with the same profile,
# and it must be plain C (no asm, register variables or nonsense constructs, else FAKEMATCH).
set -euo pipefail
[ $# -ge 3 ] || { sed -n '2,16p' "$0"; exit 2; }
func=$1; src=$2; dir=$3; shift 3
root=$(cd "$(dirname "$0")/.." && pwd)
mkdir -p "$dir"
cp "$src" "$dir/base.c"
python3 "$root/tools/export_target_o.py" "$func" -o "$dir/target.o" --asm-out "$dir/target.s"   ${PERMUTE_REGION:+--region "$PERMUTE_REGION"}
{
  echo '#!/bin/bash'
  echo '# invoked by the permuter as: compile.sh input.c -o output.o'
  printf 'exec python3 %q "$1" -o "$3"' "$root/tools/ee-gcc/compile.py"
  for f in "$@"; do printf ' %q' "$f"; done
  echo
} > "$dir/compile.sh"
chmod +x "$dir/compile.sh"
cat > "$dir/settings.toml" <<EOF
func_name = "$func"
compiler_type = "gcc"
objdump_command = "python3 $root/tools/mips-binutils/run.py objdump -drz -m mips:5900"
EOF
"$dir/compile.sh" "$dir/base.c" -o "$dir/base.o"
echo "permuter dir ready: $dir"
if [ -n "${PERMUTE_RUN:-}" ]; then
  : "${DECOMP_PERMUTER:?set DECOMP_PERMUTER to a decomp-permuter checkout}"
  exec python3 "$DECOMP_PERMUTER/permuter.py" "$dir" $PERMUTE_RUN
fi
