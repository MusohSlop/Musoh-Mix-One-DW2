#!/usr/bin/env python3
"""port_words.py: does the port build or read a VIF code or a GIF tag? (docs/pc_port/NATIVE_PLAN.md section 1 item 1,
the port side; lane native-byname)

    python3 tools/pc_port/port_words.py [--json OUT.json]

The game side's census is tools/pc_port/packet_words.py (what the game's PC build writes). This one reads the port's own
sources, as written (port/src, port/include, the hosts, and the port's headers in include/: include/dw2_*.h), for the
shapes a program uses when it makes or takes apart a VIF code or a GIF tag:

  nloop   a tag's loop count taken out (`& 0x7fff`, `& GifLoopCountMask`)
  eop     a tag's end bit (`>> 15 & 1`, `| 0x8000` on a tag word)
  prim    a tag's PRE or PRIM field (`>> 46`, `>> 47`, `<< 46`, `<< 47`)
  flg     a tag's FLG or NREG field (`>> 58`, `>> 60`, `<< 58`, `<< 60`, `>> 26) & 3`, `>> 28` of a tag word)
  vifcmd  a VIF command taken out (`>> 24) & 0x7f`, `>> 24 & 0x7f`) or a VIF code's constant (MSCAL 0x14..., MSCNT
          0x17000000, UNPACK 0x6c/0x68/0x64 with its flags, DIRECT 0x50..., FLUSH 0x11000000, STCYCL 0x01000404)
  tag     a tag's words built (a small loop count with EOP, 0x800n; NREG 1, 0x1000000000000000)
  regs    a tag's register list (0x412, 0x512, 0x424242421)

Each match is a site (file, line, the function it is in, the shape). A site is matched with the documented exceptions
below (EXCEPTIONS: the file, the function, the shape, and why it is no VIF code or GIF tag: a vertex's ADC bit, a
fixed-point mask, a texture word's field, a format a file carries). The VERDICT line counts the sites outside them:
section 15's port-side check of item 1 is "port_words.py: 0 sites outside the documented exceptions". A row of the
table that matches no site is a fault of the table (a stale row would hide a future site) and fails the VERDICT too.
Run from the repository (Windows or the build guest: it reads text only).
"""
import argparse, json, re, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]

FILES = ['port/src/**/*.c', 'port/src/**/*.h', 'port/include/*.h', 'port/host_linux/*.c', 'port/host_linux/*.h',
         'port/host_windows/*.c', 'port/host_windows/*.h', 'include/dw2_*.h']

SHAPES = [
    ('nloop', re.compile(r'&\s*\(?\s*0x7fff[uU]?\b(?!f)|&\s*GifLoopCountMask\b')),
    ('eop', re.compile(r'>>\s*15\s*\)?\s*&\s*1[uU]?\b')),
    ('prim', re.compile(r'(>>|<<)\s*4[67]\b')),
    ('flg', re.compile(r'(>>|<<)\s*(58|60)\b|>>\s*26\s*\)?\s*&\s*3[uU]?\b|\btag\w*\s*\[\s*1\s*\]\s*>>\s*28\b')),
    ('vifcmd', re.compile(r'>>\s*24\s*\)?\s*&\s*0x7f[uU]?\b|\b0x(1[45]00[0-9a-fA-F]{4}|17000000|6[0-9a-fA-F][0-9a-fA-F]{2}[89a-fA-F]'
                          r'[0-9a-fA-F]{3}|5[01]00[0-9a-fA-F]{4}|1[13]000000|01000404)[uU]?\b')),
    ('tag', re.compile(r'\b0x(800[1-9a-fA-F]|1000000000000000|1000400000008001)([uU]|[uU]?[lL]{2})?\b')),
    ('regs', re.compile(r'\b0x(412|512|424242421)[uU]?\b')),
]

# The documented exceptions: (file regex, function regex, shape regex, why). Every row names its functions and its
# shapes; another shape, or the same shape in another function, is a site outside them.
EXCEPTIONS = [
    # numbers of a shape above: no VIF code, no GIF tag
    (r'port/src/audio\.c$', r'^mix_(bgm|movie)$', r'^nloop$', 'a volume\'s 15 bits (the sound driver\'s request word)'),
    (r'port/src/draw2d\.c$', r'^d2_xyz_packed$', r'^eop$',
     'a packed vertex\'s ADC bit (bit 15 of its fourth word: no triangle ends there), a vertex\'s, not a tag\'s'),
    (r'port/src/render\.c$', r'^(r_material_word|r_state_word)$', r'^eop$',
     'a drawing-state word\'s field (TEST\'s DATM, TEXA\'s AEM: bit 15 of the register\'s value)'),
    (r'port/src/render_gpu\.c$', r'^c16to32$', r'^nloop$', 'a 16-bit texel\'s colour bits (RGB 5:5:5)'),
    (r'port/src/heap\.c$', r'^dw2_canon_word$', r'^vifcmd$', 'an address of the program\'s code made canonical'),
    (r'port/host_windows/host_main\.c$', r'^linux_map$', r'^vifcmd$', 'an address of the program\'s image'),
    (r'port/src/native_model\.c$', r'^emit$', r'^eop$',
     'a vertex\'s ADC bit (bit 15 of its XYZF2 word\'s fourth word: no triangle ends there), a vertex\'s, not a tag\'s'),
    (r'port/src/native_stage\.c$', r'^run_vertex$', r'^eop$',
     'a vertex\'s ADC bit (bit 15 of its position\'s fourth word: no triangle ends there), a vertex\'s, not a tag\'s'),
    # a format a file carries (NATIVE_PLAN section 1: "if it describes how a file is laid out ... it stays")
    (r'port/src/native_stage\.c$', r'^(lay_segment|file_run)$', r'^(vifcmd|nloop|eop|prim|flg|regs)$',
     'the stage file\'s blocks (the briefing map\'s and the stage objects\' data as the file holds them: STCYCL, '
     'UNPACKs and MSCNTs, the groups\' and sets\' GIF tags in their data) and the model files\' prim packets (the '
     'batch\'s GIF tag at TOP), read at the MARK into the program\'s input image (lay_segment) and the runs that take '
     'the tags\' places (file_run); nothing is kicked or sent'),
    (r'port/src/native_stage\.c$', r'^sc_decode$', r'^vifcmd$',
     'the model files\' prim packets (CModelData: UNPACKs to TOPS and an MSCNT, as the file holds them), decoded once '
     'at load into the streams\' places, and the cloth file\'s texture packets (CClothData::Create\'s, the same '
     'form) the first time they are met; a flag\'s strip, which the game builds, names its stream instead (dw2_stream, '
     'taken by its fields), as the frames\' vertices do (dw2_scene_stream)'),
    (r'port/src/native_model\.c$', r'^(model_shape|dw2_native_weapon|batch_count|batch_head)$', r'^(vifcmd|nloop)$',
     'the model file\'s blocks (docs/pc_port/native/model_format.md): batches of [UNPACK V4-32][data][MSCAL], the '
     'vertices\' count and primitive in the batch\'s quadword 3 as the file holds them; checked when a model is queued, '
     'read by batch_count/batch_head into the output\'s named header'),
]

FUNC = re.compile(r'^(?:static\s+|extern\s+|__inline__\s+|inline\s+|const\s+|unsigned\s+|signed\s+|struct\s+\w+\s*\*?\s*)*'
                  r'[A-Za-z_][\w\s\*]*?\b([A-Za-z_]\w*)\s*\([^;]*$')


def strip_comments(lines):
    """the lines with comments and string literals blanked (a site is code, not prose)"""
    out, incom = [], False
    for ln in lines:
        s, i, res = ln, 0, []
        while i < len(s):
            if incom:
                j = s.find('*/', i)
                if j < 0:
                    i = len(s)
                    continue
                incom, i = False, j + 2
                continue
            if s.startswith('/*', i):
                incom, i = True, i + 2
                continue
            if s.startswith('//', i):
                break
            if s[i] == '"':
                j = i + 1
                while j < len(s) and s[j] != '"':
                    j += 2 if s[j] == '\\' else 1
                res.append('""')
                i = j + 1
                continue
            res.append(s[i])
            i += 1
        out.append(''.join(res))
    return out


def functions(code):
    """the function each line is in (a definition starts at column 0 and its body at the first `{` after it)"""
    names, cur, depth, pending = [], '', 0, None
    for ln in code:
        if depth == 0:
            m = FUNC.match(ln)
            if m and not ln.startswith((' ', '\t', '#')) and m.group(1) not in ('if', 'while', 'for', 'switch', 'return'):
                pending = m.group(1)
        if depth == 0 and '{' in ln and pending:
            cur, pending = pending, None
        names.append(cur if depth > 0 or '{' in ln else '')
        depth += ln.count('{') - ln.count('}')
        if depth <= 0:
            depth = 0
            if '}' in ln:
                cur = ''
    return names


def scan():
    rows = []
    for pat in FILES:
        for p in sorted(ROOT.glob(pat)):
            rel = str(p.relative_to(ROOT)).replace('\\', '/')
            raw = p.read_text(errors='replace').splitlines()
            code = strip_comments(raw)
            fn = functions(code)
            for i, ln in enumerate(code):
                for kind, rx in SHAPES:
                    for m in rx.finditer(ln):
                        rows.append(dict(file=rel, line=i + 1, function=fn[i], shape=kind, text=raw[i].strip()[:140],
                                         match=m.group(0)))
    return rows


def classify(rows):
    used = [0] * len(EXCEPTIONS)
    for r in rows:
        r['why'] = None
        for n, (fre, fnre, sre, why) in enumerate(EXCEPTIONS):
            if re.search(fre, r['file']) and re.search(fnre, r['function']) and re.search(sre, r['shape']):
                r['why'] = why
                used[n] += 1
                break
    faults = ['row %d (%s %s %s) matches no site' % (n, e[0], e[1], e[2]) for n, e in enumerate(EXCEPTIONS) if not used[n]]
    return faults


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--json')
    ap.add_argument('--all', action='store_true', help='list the documented sites too')
    a = ap.parse_args()
    rows = scan()
    faults = classify(rows)
    outside = [r for r in rows if not r['why']]
    if a.json:
        Path(a.json).write_text(json.dumps(dict(sites=rows, faults=faults), indent=1) + '\n')
    for r in rows:
        if a.all or not r['why']:
            print('  %-6s %s:%d %s  %s%s' % (r['shape'], r['file'], r['line'], r['function'] or '(file scope)', r['text'][:100],
                                            ('   [' + r['why'][:60] + ']') if r['why'] else ''))
    for f in faults:
        print('EXCEPTIONS: ' + f)
    fns = sorted({(r['file'], r['function']) for r in outside})
    print('VERDICT port: %s (%d sites outside the documented exceptions in %d functions; %d documented; %d faults in '
          'the exceptions)' % ('PASS' if not outside and not faults else 'FAIL', len(outside), len(fns),
                               len(rows) - len(outside), len(faults)))
    return 0 if not outside and not faults else 1


if __name__ == '__main__':
    sys.exit(main())
