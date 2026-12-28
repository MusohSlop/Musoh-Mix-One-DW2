"""Measure native battle timing from a Windows dw2.log, including slow groups.

Run with --ticks 5977 7870 on a traced dense replay. A 120-return group
is tagged by the last reported game tick. The first group in a selection
can include earlier frames, e.g. the transition from the 60 Hz menus.
Use it only to establish a boundary. No clock or display data is inferred.
"""

import argparse
import re
from pathlib import Path
from typing import NamedTuple, Optional


class Tick(NamedTuple):
    tick: int
    actors: int
    drawn: int
    missed: int
    fallback: int
    discarded: int


class Group(NamedTuple):
    show: int
    count: int
    elapsed: int
    slow: int
    peak: int
    cpu: Optional[int] = None


# The Windows log writes prefixes and message bodies separately. Under load
# a battle clock report can land between "native240:" and its body, even
# on the same line. Identify the native tick by its fields, not the prefix.
TICK = re.compile(r'tick (\d+) slots \d+ drawn \d+ actors (\d+) .*?total (\d+) missed (\d+) '
                  r'fallback (\d+) shows \d+ discarded (\d+)')
RETURNS = re.compile(r'present returns through show (\d+), (\d+) intervals in (\d+) us, '
                     r'(\d+) gaps over 5 ms, peak (\d+) us')
LOAD = re.compile(r'CPU through show (\d+), system (\d+)% busy')


def measure(lines, first=0, last=None):
    ticks, groups = [], []
    load = {}
    previous = None
    for line in lines:
        m = TICK.search(line)
        if m:
            sample = Tick(*map(int, m.groups()))
            if sample.tick < first:
                continue
            if last is not None and sample.tick > last:
                break
            if ticks and (not 0 < sample.tick - ticks[-1].tick <= 120 or sample.drawn < ticks[-1].drawn):
                raise ValueError('discontinuous battle reports, select a single battle with --ticks')
            ticks.append(sample)
        elif ticks:
            m = LOAD.search(line)
            if m:
                load[int(m[1])] = int(m[2])
                continue
            m = RETURNS.search(line)
            if not m:
                continue
            g = Group(*map(int, m.groups()))
            if g.count == 120 and previous == g.show - g.count:
                if not g.elapsed or g.slow > g.count:
                    raise ValueError(f'invalid interval totals at show {g.show}')
                groups.append(g)
            previous = g.show
    if len(ticks) < 2 or not groups:
        raise ValueError('need two native battle reports and a complete driver interval group')
    return ticks, [g._replace(cpu=load.get(g.show)) for g in groups]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('log', type=Path)
    parser.add_argument('--ticks', nargs=2, type=int, metavar=('FIRST', 'LAST'), default=(0, None))
    args = parser.parse_args()
    try:
        with args.log.open(encoding='utf-8', errors='replace') as stream:
            ticks, groups = measure(stream, *args.ticks)
    except (OSError, ValueError) as exc:
        parser.error(str(exc))
    start, end = ticks[0], ticks[-1]
    actors = [t.actors for t in ticks]
    count = sum(g.count for g in groups)
    rate = count * 1e6 / sum(g.elapsed for g in groups)
    slow = sum(g.slow for g in groups)
    print(f'Ticks {start.tick}..{end.tick}, {min(actors)}..{max(actors)} actors at reported ticks')
    print(f'Between reports, {end.drawn - start.drawn} views drawn, {end.missed - start.missed} missed, '
          f'{end.discarded - start.discarded} discarded, {end.fallback - start.fallback} fallback fields')
    print(f'{rate:.3f} driver returns/s, {slow}/{count} gaps over 5 ms, '
          f'{max(g.peak for g in groups) / 1000:.3f} ms peak')
    for g in sorted((g for g in groups if g.slow), key=lambda g: -g.peak)[:5]:
        cpu = '' if g.cpu is None else f', system CPU {g.cpu}% busy'
        print(f'  Through show {g.show}, {g.slow}/{g.count} gaps over 5 ms, {g.peak / 1000:.3f} ms peak{cpu}')


if __name__ == '__main__':
    main()
