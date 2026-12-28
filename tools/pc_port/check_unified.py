#!/usr/bin/env python3
"""Build a tiny five-release Windows x64 link test without any game files.

Pass an output directory on the MinGW build guest. Run the resulting
test-regions.exe once for each DW2_TEST_REGION value from 0 to 4.
"""
import argparse
from pathlib import Path
import subprocess

from pc_unified import Game, HOST, REGIONS, ROOT, forwarding_entries, pc_win


def compile_unit(folder, name, code, *args):
    path = folder / (name + '.o')
    subprocess.run([pc_win.CC, '-O2', '-fno-common', '-fdata-sections', *args,
                    '-c', '-x', 'c', '-', '-o', path], input=code, text=True, check=True)
    return path


def build(out):
    pc_win.target(True)
    out.mkdir(parents=True, exist_ok=True)
    startup = compile_unit(out, 'startup', '''
        extern int runs;
        __attribute__((constructor(60000))) static void start(void) { runs = 10; }
    ''')
    common = compile_unit(out, 'common', '''
        extern int *selected;
        int read_value(void) { return *selected; }
    ''')
    # Two files can call different globals "positions". The binding pass
    # renames the external symbol, while MinGW keeps the original spelling
    # in .refptr.positions. Both readers must still work in the same run.
    readers = {}
    for side in ('left', 'right'):
        obj = compile_unit(out, side, f'''
            extern int positions;
            int read_{side}(void) {{ return positions; }}
        ''')
        pc_win.objcopy(obj, [f'--redefine-sym=positions={side}_pos'])
        readers[side] = obj
    game = Game()
    for r in range(len(REGIONS)):
        game.add(startup, 'game_ctors', 'abi', r)
        game.add(common, 'common', 'main', r)
        for side, obj in readers.items():
            game.add(obj, side, 'main', r)
        data = compile_unit(out, f'data{r}', '''
            extern int read_value(void);
            int values[COUNT + 8] = {7, COUNT};
            int *selected = values + 1;
            int (*read_slot)(void) = read_value;
            int empty[COUNT + 10];
            const char *label = "x" LABEL + 1;
        ''', f'-DCOUNT={r + 1}', f'-DLABEL="{REGIONS[r]}"')
        game.add(data, 'values', 'data', r)
        # Two distinct native bodies. Only the relocation to the external
        # function differs in choose(), even though the opcodes are equal.
        code = compile_unit(out, f'code{r}', '''
            extern int runs, CHOICE(void);
            struct Pair { double a, b; };
            __attribute__((constructor)) static void unit_init(void) { runs += STEP; }
            int choose(void) __asm__("choose.link");
            int choose(void) { return CHOICE(); }
            struct Pair pair(double a, double b) {
                struct Pair p = {a * STEP, b - STEP};
                return p;
            }
        ''', '-DCHOICE=west' if r else '-DCHOICE=east', f'-DSTEP={2 if r else 1}')
        game.add(code, 'code', 'main', r)
    targets = game.dispatch()
    if len(game.units) != 6 or set(targets) != {'choose.link', 'pair'}:
        raise RuntimeError('the common and variant bodies were not separated')
    with (out / 'region_tables.inc').open('w') as tables:
        game.tables(tables, targets)
    with (out / 'forward.s').open('w') as asm:
        forwarding_entries(asm, targets)
    inputs = [u.materialize(out / f'unit{i}.o') for i, u in enumerate(game.units.values())]
    main = compile_unit(out, 'driver', '''
        #include <windows.h>
        #include <stdio.h>
        #include <string.h>
        int dw2_image_region = -1, runs, id;
        int left_pos = 11, right_pos = 29;
        extern int read_left(void), read_right(void);
        extern const char *label;
        extern int dw2_select_region(int);
        extern int (*read_slot)(void), *selected, values[], empty[];
        extern int choose(void) __asm__("choose.link");
        struct Pair { double a, b; };
        extern struct Pair pair(double, double);
        int west(void) { return 2; }
        int east(void) { return 1; }
        __attribute__((constructor(100))) static void select_once(void) {
            char setting[4];
            if (GetEnvironmentVariableA("DW2_TEST_REGION", setting, sizeof setting) != 1)
                ExitProcess(11);
            id = setting[0] - '0';
            if (dw2_select_region(-1) || dw2_select_region(5) || !dw2_select_region(id))
                ExitProcess(12);
        }
        int main(void) {
            static const char *const keys[] = {"jp", "us", "eu", "fr", "de"};
            int step = id ? 2 : 1;
            struct Pair p = pair(1.5, 4.5);
            if (dw2_select_region(id) || dw2_image_region != id) return 13;
            if (selected != values + 1 || read_slot() != id + 1 || empty[id + 10]) return 14;
            if (runs != 10 + step || choose() != step) return 15;
            if (p.a != step * 1.5 || p.b != 4.5 - step) return 16;
            if (read_left() != 11 || read_right() != 29) return 17;
            if (!label || strcmp(label, keys[id])) return 18;
            printf("release %d passed\\n", id);
            return 0;
        }
    ''', '-Wno-prio-ctor-dtor')
    subprocess.run([pc_win.CC, '-O2', '-fno-common', '-I', out, '-I', ROOT / 'port/include',
                    main, *inputs, HOST / 'region_start.c', out / 'forward.s',
                    '-static', '-o', out / 'test-regions.exe'], check=True)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('out', type=Path)
    build(parser.parse_args().out.resolve())
