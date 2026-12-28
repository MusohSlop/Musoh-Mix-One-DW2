#!/bin/sh
# Build one game and one settings launcher for Windows x64.
# OUT contains the deliverables. WORK and EVIDENCE are separate build trees.
set -eu
if [ "$#" -ne 3 ]; then
    echo "usage: build_unified.sh OUT WORK EVIDENCE" >&2
    exit 2
fi
OUT=$(realpath -m "$1")
WORK=$(realpath -m "$2")
EVIDENCE=$(realpath "$3")
JOBS=${JOBS:-8}
cd "$(dirname "$0")/../.."
mkdir -p "$WORK" "$OUT"
for r in jp us eu fr de; do
    [ -s "$EVIDENCE/link-$r/objects.json" ] || {
        echo "missing verified link evidence for $r under $EVIDENCE" >&2
        exit 2
    }
done

# Cache only compiler output for byte-identical, fully preprocessed native
# inputs in this invocation. Each plan still applies its own symbol bindings.
DW2_BUILD_CACHE=$(mktemp -d "$WORK/compile.XXXXXXXX")
export DW2_BUILD_CACHE
trap 'rm -rf -- "$DW2_BUILD_CACHE"' EXIT
set --
for r in us jp eu fr de; do
    D="$WORK/$r"
    mkdir -p "$D"
    echo "Checking the $r bindings and building native objects"
    python3 tools/pc_port/pc_link.py --region "$r" --m64 --jobs "$JOBS" \
        --out "$D/link" --evidence "$EVIDENCE/link-$r" >"$D/link.log" 2>&1 || {
        tail -30 "$D/link.log" >&2
        exit 1
    }
    python3 tools/pc_port/pc_win.py "$D/link" --jobs "$JOBS" >"$D/compile.log" 2>&1 || {
        tail -30 "$D/compile.log" >&2
        exit 1
    }
    set -- "$@" --link "$D/link"
done
python3 tools/pc_port/pc_unified.py "$@" --out "$WORK/shared" --jobs "$JOBS"
sh port/host_windows/build.sh "$OUT" "$WORK/shared" unified "$WORK/host"
