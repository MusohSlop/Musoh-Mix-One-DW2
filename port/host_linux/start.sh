#!/bin/sh
# Dynasty Warriors 2: start the game.
# Any of the dw2-* programs looks at the discs in "game files" and goes on as the release that is to run
# (game= in dw2.ini, else the first found), so the first one that is here is started.
cd "$(dirname "$(readlink -f "$0")")" || exit 1
for r in us eu fr de jp; do
    if [ -x "./dw2-$r" ]; then
        exec "./dw2-$r" "$@"
    fi
done
echo "Dynasty Warriors 2: no dw2-* program here that can be run. In this folder:  chmod +x dw2-*" >&2
exit 1
