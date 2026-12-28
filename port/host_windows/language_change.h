/* A short-lived handoff between two Windows processes during a change of
   text language. No pointers to game data cross the process boundary. */
#ifndef DW2_LANGUAGE_CHANGE_H
#define DW2_LANGUAGE_CHANGE_H

#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "dw2_regions.h"
#include "dw2_game_status.h"

#define CARRY_SLOTS 4
typedef struct {
    int offset[CARRY_SLOTS];
    int size[CARRY_SLOTS];
    int used;
    unsigned char bytes[200000];
} GameCarry;

_Static_assert(DW2_PROFILE_BYTES + DW2_BATTLE_BYTES <= sizeof ((GameCarry *)0)->bytes,
               "language change has no room for both game records");

typedef struct {
    DWORD length;
    int from, to;
    int reset_mod;
    HWND previous;
    GameCarry game;
} LanguageChange;

static int carry_copy(GameCarry *game, int read, int slot, void *data, int size)
{
    if (slot < 0 || slot >= CARRY_SLOTS || !data || size <= 0)
        return 0;
    if (!read && !slot) {
        game->used = 0;
        memset(game->size, 0, sizeof game->size);
    }
    if ((unsigned)game->used > sizeof game->bytes)
        return 0;
    if (read) {
        if (game->size[slot] != size || game->offset[slot] < 0 ||
            game->offset[slot] > game->used - size)
            return 0;
        memcpy(data, game->bytes + game->offset[slot], (size_t)size);
    } else {
        if (size > (int)sizeof game->bytes - game->used)
            return 0;
        game->offset[slot] = game->used;
        game->size[slot] = size;
        memcpy(game->bytes + game->used, data, (size_t)size);
        game->used += size;
    }
    return size;
}

/* The event tells the previous window when it can close. The mapping
   belongs to this event alone and disappears when both handles close. */
static HANDLE share_language_change(const char *event, const LanguageChange *change)
{
    char name[96];
    HANDLE mapping;
    void *view;
    snprintf(name, sizeof name, "%s-state", event);
    mapping = CreateFileMappingA(INVALID_HANDLE_VALUE, 0, PAGE_READWRITE, 0, sizeof *change, name);
    if (!mapping)
        return 0;
    if (GetLastError() == ERROR_ALREADY_EXISTS) {
        CloseHandle(mapping);
        return 0;
    }
    view = MapViewOfFile(mapping, FILE_MAP_WRITE, 0, 0, sizeof *change);
    if (!view) {
        CloseHandle(mapping);
        return 0;
    }
    memcpy(view, change, sizeof *change);
    UnmapViewOfFile(view);
    return mapping;
}

static int read_language_change(const char *event, LanguageChange *change)
{
    char name[96];
    HANDLE mapping;
    const LanguageChange *view;
    int valid;
    snprintf(name, sizeof name, "%s-state", event);
    mapping = OpenFileMappingA(FILE_MAP_READ, FALSE, name);
    if (!mapping)
        return 0;
    view = MapViewOfFile(mapping, FILE_MAP_READ, 0, 0, sizeof *change);
    CloseHandle(mapping);
    if (!view)
        return 0;
    valid = view->length == sizeof *change && (unsigned)view->from < DW2_REGIONS &&
            (unsigned)view->to < DW2_REGIONS && (unsigned)view->game.used <= sizeof view->game.bytes;
    if (valid) {
        memcpy(change, view, sizeof *change);
        /* Japan has a different profile and no battle-save record. Load
           that disc's own card whenever the record layouts change. */
        if ((change->from == 0) != (change->to == 0))
            memset(&change->game, 0, sizeof change->game);
    }
    UnmapViewOfFile(view);
    return valid;
}

#endif
