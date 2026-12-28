#!/bin/sh
# Desktop Mode can start the game without Steam's handheld flag. Set
# the default only for this game and keep an explicit choice intact.
cd "$(dirname "$(readlink -f "$0")")" || exit 1
export SteamDeck="${SteamDeck:-1}"

# The Deck package always includes dw2-us. It reads the saved text
# language and starts the appropriate regional program in this folder.
exec ./dw2-us "$@"
