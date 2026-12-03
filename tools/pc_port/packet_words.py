#!/usr/bin/env python3
"""Native plan section 1 item 1, the game side: the VIF codes and GIF tags the PC build still writes (build guest).

    python3 tools/pc_port/packet_words.py scan --out DIR [--regions us,jp,eu,fr,de] [--jobs 6]
    python3 tools/pc_port/packet_words.py report --scan DIR [--doc docs/pc_port/native/memory/packetwords.md]
    python3 tools/pc_port/packet_words.py dump SUBSTRING [--region us]     (one unit's GIMPLE, for reading)

scan: every unit the PC link compiles in each release (pc_link.link_items: game units, the SDK libraries built for
the PC, the data units), preprocessed as the PC build compiles it (m64_audit.preprocess, -m32: only the PC branches
are left), is compiled by the guest's gcc to GIMPLE (-O0, -fdump-tree-gimple-lineno): there every macro is expanded,
every enumerator and constant expression folded, and each statement carries its source file and line. A site is
a statement of a function that writes a packet word:

  vif     a 32-bit word whose top byte is a VIF command with the operands it can take (STCYCL, OFFSET, BASE, ITOP,
          STMOD, MSKPATH3, MARK, FLUSHE, FLUSH, FLUSHA, MSCAL, MSCALF, MSCNT, STMASK, STROW, STCOL, MPG, DIRECT,
          DIRECTHL, UNPACK: the operand fields a command does not have are zero, UNPACK's bits 10-13 are zero),
          stored, or a constant part of a stored value (`n | 0x50000000`, `0x6c000000 + (num << 16)`), or passed
          to a call that stores it;
  giftag  a 64-bit word shaped as a GIF tag (bits 16-45 zero, PRE/PRIM/FLG/NREG not all zero, FLG not 3), the
          same as part of a value or a call argument, a 128-bit constant holding one, or a store into a field of a
          structure laid out as a GIF tag (bit-fields of 15 and 1 bits first: NLOOP, EOP, then PRE, PRIM, FLG,
          NREG, the register nibbles); a tag built 32 bits at a time: two stores into an object's words 2n and
          2n + 1 (`gifTag[0]`, `gifTag[1]`, or MEM[(int *)p + 8B] and + 12B) whose constants, or constant parts
          (`(w * 2) | 0x8000`), make one; a read-modify-write of a tag word reached by its address or an index (or
          a member named as a tag) that sets or clears EOP or replaces NLOOP (`((u32 *)last)[20] |= 0x8000`,
          `*p &= 0xffff8000`: a member named otherwise, `unit->action |= 0x8000`, is a flag word);
  regs    the constant stored right after a GIF tag into the same object (the tag's register list), or the 32-bit
          pair after a tag built 32 bits at a time;
  copy    a read of a table whose file-scope initialiser holds such words (a packet template: KGR_TAG,
          VGT_TAG, REGSET_TAG ...), in a function: the template's words copied into a packet;
  test    a comparison with such a word (code that reads packet words).

A GIF-tag field is a bit-field (an indexed member of the same name is another structure's array). Template tables
are those whose name says they hold packet words (TEMPLATE_NAME: ..._TAG, ...Packet, ...Head, ..._env, DIMX ...): a
table of game numbers whose words only happen to have a VIF code's shape is not one. A store of 0 (a NOP, an empty
tag) is not a site; nor is a VIF code with its interrupt bit (bit 31), which the game
never sets: a number with bit 31 set is a mask or a negative number far more often. Constants in the file-scope
initialisers of the preprocessed text (data units, static tables) are listed apart as `data` (words in the image,
not built at run time; some are templates a function copies). One row per site (file, line, function, the word,
the releases); DIR/sites.json. Each site is then matched with the documented exceptions below (EXCEPTIONS: words
that are numbers, not packet words, and words the PC reads, with the reader; each names its file, its functions and
its words, so that another word of the same file or function is a site outside them), and with candidate readers:
reads of the same field or global in the GIMPLE of every PC unit and in port/src.

report: docs/pc_port/native/memory/packetwords.md from DIR/sites.json. The VERDICT line (scan and report) counts
the run-time sites (vif, giftag, regs, copy, test) outside the documented exceptions, and the faults of the
exceptions' table (a row without its function or value filter, a row that matches no site): section 15's game-side
check of item 1 is "packet_words.py: 0 sites outside the documented exceptions".
"""
import argparse, collections, concurrent.futures as cf, hashlib, json, os, re, subprocess, sys, tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
sys.path.insert(0, str(ROOT / 'tools/pc_port'))

REGIONS = ('us', 'jp', 'eu', 'fr', 'de')
DOC = ROOT / 'docs/pc_port/native/memory/packetwords.md'
RUNTIME_KINDS = ('vif', 'giftag', 'regs', 'copy', 'test')

# The documented exceptions: (file regex, function regex, value regex, class, why, reader). Every row names its
# functions and its words (the census's description of the word): a new word, or another word of the same file, is a
# site outside the exceptions. class 'number': the word is not a packet word (the census matches its shape only);
# 'read': the PC reads it (the reader's file:line), a site for main's port-side step; 'sdk': in an SDK-assisted unit
# outside the repository (changed only through pc_syntax.PC_SDK_PATCH, main's).
EXCEPTIONS = [
    # numbers of a packet word's shape
    (r'include/ee_float\.h$', r'^ee_(number|sqrtf|fdiv)$', r'^UNPACK V4-5 mask num 128 addr 0x0$', 'number',
     'the float exponent mask 0x7f800000 (Inf/NaN tests of the EE float model)', None),
    (r'src/game_c/045_msnd/|slot-B/.*slot_B_(ms|voiceoff)|slot-C/src/slot_C(308|309|60a|63|66|67|86)\.c$|slot-D/src/slot_D601\.c$',
     r'^(ModifyId|NoteWord|ProgramWord|MenuWord|msSeOnId|msVoiceOff|msSeModifyIdEvent|msSeSetVolume)$',
     r'^(DIRECT 0x0|UNPACK S-32 (mask )?num 0 addr 0x0|STMASK|FLUSH)$', 'number',
     'the sound driver\'s command words (a command number in bits 24-31, bit 29 a note flag), queued for the sound '
     'thread: not VIF codes', None),
    (r'src/game_c/046_situmes/scenario_', r'^scenario_\w+$', r'^GIF tag nloop 0 prim\? 0x[0-9a-f]+ flg REGLIST nreg 16$',
     'number', 'a unit group\'s 64-bit flag word compared', None),
    (r'src/game_c/021_frame/normal_action\.c$', r'^normal_action$', r'^OFFSET 0x0$', 'number',
     'a motion\'s bit field compared', None),
    (r'src/game_c/005_texture/Load(Clut0|Clut0ToAdr|Tim2Clt)\.c$', r'^(LoadClut0|LoadClut0ToAdr|LoadTim2Clt)$',
     r'^GIF tag nloop 0 flg PACKED nreg 8$', 'number',
     'a texture descriptor for r_texture_game (base blocks at bit 37, the load flag in bits 63/48-63): no GIF tag', None),
    (r'src/game_c/044_kanji/KPutsSeatColor\.c$', r'^KPutsSeatColor$', r'^STROW$', 'number',
     'an RGBAQ colour with alpha 0x30 (not STROW)', None),
    (r'src/game_c/079_crystal/CRYSTAL_MakeCubePacket\.c$', r'^CRYSTAL_MakeCubePacket$',
     r'^GIF tag nloop 0 prim\? 0x414 flg PACKED nreg 16$', 'number',
     'a BITBLTBUF value (the destination stride and format in bits 48-61)', None),
    (r'src/game_c/079_crystal/CRYSTAL_MakeCubePacket\.c$', r'^CRYSTAL_RecordCube$',
     r'^GIF tag nloop 1 eop prim 0x2(1c|4c) flg PACKED nreg (9|6)$', 'number',
     'the recorder takes the PRIM bits of the face\'s tag constants (CubeTextureTag, CubeSpecularTag) as numbers; '
     'nothing is written', None),
    (r'src/game_cpp/182_TextureManager/AddTextureFromDIB\.cpp$', r'^CTextureManager::AddTextureFromDIB$',
     r'^GIF tag nloop 0 flg PACKED nreg 4$', 'number',
     'TEX0 (TBW in bits 14-19, CLD 2 in bits 61-63) built for the texture\'s header: a register value, not a tag', None),
    (r'slot-A/src/slot_A122\.c$|slot-A/src/slot_A172\.c$', r'^(disp_shadows|InitDrawVU1)$',
     r'^a word of (gDispShadowHead|gInitVU1Packet) ', 'number',
     'the template\'s address handed to d2s_ref_env (include/dw2_setprim_rec.h:348), which reads only its A+D pairs '
     'from quadword 2: none of its packet words is copied or read', None),
    # read on the PC: the natives (port/src/native_stage.c, native_model.c) and the renderer's records (render.c) still
    # take these words as their input; main's port-side step (section 1 item 1) makes them read the values by name
    (r'src/game_c/020_stage/init_env_packet\.c$', r'^init_env_packet$', r'^(MSCAL 0x(700|500|770|448)|MSCNT)$', 'read',
     'the stage program\'s start (MSCAL) and continuation (MSCNT) in the environment\'s last quadword, read as data',
     'port/src/native_stage.c:508 env_mark (dw2_native_env:231)'),
    (r'src/game_c/020_stage/draw_briefing_object\.c$|slot-A/src/slot_A123\.c$', r'^draw_briefing_(object|stage)$',
     r'^MSCAL 0x380$', 'read', 'the briefing map\'s program start (MSCAL 0x380) put into the environment\'s last quadword',
     'port/src/native_stage.c:508 env_mark, 1778 brief_mark'),
    (r'src/game_c/020_stage/draw_one_cell\.c$', r'^draw_one_cell_image$',
     r'^GIF tag nloop (2 flg PACKED nreg 1|4 prim 0x23c flg PACKED nreg 3)$', 'read',
     'a stage cell\'s two GIF tags (its A+D pairs\', its vertices\') in the batch laid out as the program reads it',
     'port/src/native_stage.c:216 dw2_native_cell_image, 539 lay_out, 550 third, 812 base_code (the tags kicked)'),
    (r'src/game_c/020_stage/(draw_one_cell|close_stage_base_data)\.c$|slot-A/src/slot_A183\.c$',
     r'^(FlushCells|close_stage_base_data|flush_blocks)$', r'^GIF tag word: EOP set ', 'read',
     'the batch\'s last vertices\' tag ended (EOP) at the batch\'s close',
     'port/src/native_stage.c:539 lay_out, 812 base_code (the tags kicked)'),
    (r'slot-A/src/slot_A(182|185|88)\.c$', r'^(set_stage_draw_env|draw_stage_transparent|set_world_env)$',
     r'^GIF tag nloop 0 eop prim 0x27d flg PACKED nreg 3$', 'read',
     'the vertices\' GIF tag of the 10 quadwords uploaded to VU qw 98-107, the stage program\'s input',
     'port/src/native_stage.c:1828 drawenv_mark (1831: denv.gif)'),
    (r'src/game_c/041_arrow/InitArrow\.c$', r'^InitArrow$',
     r'^(GIF tag nloop (1 flg PACKED nreg 1|51 prim 0x23b flg PACKED nreg 3|12 eop prim 0x27b flg PACKED nreg 3)|'
     r'register list 0x(e|412))$', 'read',
     'the arrow model\'s GIF tag templates and their register lists, read by the arrows\' program as VU data',
     'port/src/native_stage.c:1945 draw_arrow (the model from qw 1), 1923 vm_kick (the tags\' NLOOP, FLG, NREG)'),
    (r'src/game_c/035_particle/set_vu1_part_obj\.c$', r'^set_vu1_part_obj$',
     r'^(GIF tag nloop 40 eop prim 0x254 flg PACKED nreg 9|register list 0x424242421) \(two 32-bit words\)$', 'read',
     'the particles\' draw packet\'s GIF tag and its register list (drawPacket.gifTag), read by the particles\' '
     'program as VU data', 'port/src/native_stage.c:2265 dw2_native_particle_env (the texture coordinates and the tag)'),
    (r'slot-B/artifacts/slot_B_resume053/particle_data_typedself\.cpp$', r'^MakeParticleDataPS2$',
     r'^(GIF tag nloop 1 eop prim 0x5c flg PACKED nreg 9|register list 0x424242421)$', 'read',
     'the particle\'s GIF tag (qw 16 of the 9 copied), read by ParticleVu1 as VU data',
     'port/src/native_stage.c:3638 dw2_scene_block, 2389 sh_end (the tag\'s NLOOP, FLG, NREG)'),
    (r'src/game_c/033_locus/InitLocusData\.c$', r'^InitLocusData$', r'^GIF tag nloop 34 eop prim 0x24c flg PACKED nreg 3$',
     'read', 'the trail\'s strip tag: the word keeps the PRIM the game changes (set_locus_tex_on)',
     'include/dw2_setprim_rec.h:293 d2s_ref_locus (the PRIM, bits 47-57 of the tag word)'),
    (r'slot-C/src/slot_C02\.c$', r'^set_locus_tex_on$', r'^GIF tag nloop 0 prim\? 0x10 flg PACKED nreg 16$', 'read',
     'the trail\'s PRIM: its texture bit (TME) set and cleared in the strip tag\'s word',
     'include/dw2_setprim_rec.h:293 d2s_ref_locus (the PRIM, bits 47-57 of the tag word)'),
    (r'include/141_ClothObj\.h$', r'^CClothObj::CClothPrim::CClothPrim$', r'^(UNPACK V3-32 num 0 addr 0x0 flg|MSCNT)$',
     'read', 'a cloth\'s frame vertex packets: the UNPACK to TOPS and the MSCNT, decoded by the scenes\' natives',
     'port/src/native_stage.c:3406 sc_decode (dw2_scene_batch:3670)'),
    (r'src/game_cpp/177_ModelObj/InitEnvelope__14CLightModelObj\.cpp$', r'^CreateEnvelope$',
     r'^(UNPACK V3-32 num 0 addr 0x0|MSCNT)$', 'read',
     'an envelope\'s frame vertex packets: the UNPACK to TOPS and the MSCNT, decoded by the scenes\' natives',
     'port/src/native_stage.c:3406 sc_decode (dw2_scene_batch:3670)'),
    (r'src/game_cpp/141_ClothObj/CreateFlagData__10CClothDataiiffib\.cpp$', r'^CClothData::CreateFlagData$',
     r'^(UNPACK V4-32 num 0 addr 0x0 flg|GIF tag nloop 0 eop prim 0x1c flg PACKED nreg 3 \(two 32-bit words\)|'
     r'register list 0x412( \(two 32-bit words\))?)$', 'read',
     'a flag\'s strip packet: the UNPACK to TOPS (decoded) and the strip\'s GIF tag with its register list (in the '
     'unpacked data, kicked by the scene program)',
     'port/src/native_stage.c:3406 sc_decode (dw2_scene_batch:3670), the program\'s kick (sh_end:2389)'),
    (r'src/game_cpp/159_PlaneObj2/AddChunkNormalPacket__10CPlaneObj2PUiP15CTextureManager\.cpp$',
     r'^CPlaneObj2::AddChunkNormalPacket$', r'^GIF tag nloop 0 prim 0x1c flg PACKED nreg 3$', 'read',
     'the plane\'s batch built by the frame (its GIF tag first), copied as the program reads it at TOP',
     'port/src/native_stage.c:3696 dw2_scene_image'),
    (r'src/game_cpp/182_TextureManager/AddTextureFromDIB\.cpp$', r'^(SetTag|CTextureManager::AddTextureFromDIB)$',
     r'^GIF tag nloop 0 flg IMAGE nreg 16$', 'read',
     'a texture image\'s GIF tag (IMAGE): its NLOOP counts the texels\' quadwords',
     'src/game_cpp/182_TextureManager/WriteFrameBuffer.cpp:86 dw2_list_xfer (gifTagLow & GifLoopCountMask)'),
    (r'slot-A/src/slot_A92\.c$', r'^set_dimx$', r'^a word of gSetDIMX ', 'read',
     'the dither record (gSetDIMX): its tag\'s NLOOP counts its A+D pairs',
     'port/src/render.c:1148 r_draw_env (the NLOOP), 503 dw2_render_play (PRE and PRIM)'),
    (r'slot-A/src/slot_A92\.c$', r'^SetGsRegster$', r'^GIF tag nloop 1 eop prim 0x0 flg PACKED nreg 1$', 'read',
     'the register write\'s record: its tag\'s NLOOP counts its A+D pair, PRE and PRIM say a primitive',
     'port/src/render.c:1148 r_draw_env (the NLOOP), 503 dw2_render_play (PRE and PRIM)'),
]

VIF_OPS = {0x01: 'STCYCL', 0x02: 'OFFSET', 0x03: 'BASE', 0x04: 'ITOP', 0x05: 'STMOD', 0x06: 'MSKPATH3', 0x07: 'MARK',
           0x10: 'FLUSHE', 0x11: 'FLUSH', 0x13: 'FLUSHA', 0x14: 'MSCAL', 0x15: 'MSCALF', 0x17: 'MSCNT',
           0x20: 'STMASK', 0x30: 'STROW', 0x31: 'STCOL', 0x4a: 'MPG', 0x50: 'DIRECT', 0x51: 'DIRECTHL'}
UNPACK_FMT = ['S-32', 'S-16', 'S-8', None, 'V2-32', 'V2-16', 'V2-8', None, 'V3-32', 'V3-16', 'V3-8', None,
              'V4-32', 'V4-16', 'V4-8', 'V4-5']


def vif_name(v):
    """The VIF command a 32-bit word is, or None."""
    v &= 0xffffffff
    cmd, num, imm = v >> 24, (v >> 16) & 0xff, v & 0xffff
    if cmd & 0x80:
        return None
    if 0x60 <= cmd <= 0x7f:
        fmt = UNPACK_FMT[cmd & 0xf]
        if fmt is None or v & 0x3c00:
            return None
        return 'UNPACK %s%s num %d addr 0x%x%s%s' % (fmt, ' mask' if cmd & 0x10 else '', num, imm & 0x3ff,
                                                     ' usn' if imm & 0x4000 else '', ' flg' if imm & 0x8000 else '')
    op = VIF_OPS.get(cmd)
    if op is None:
        return None
    if op == 'MPG':
        return 'MPG num %d addr 0x%x' % (num, imm)
    if num:
        return None
    if op in ('FLUSHE', 'FLUSH', 'FLUSHA', 'MSCNT', 'STMASK', 'STROW', 'STCOL'):
        return op if not imm else None
    if op == 'STCYCL':
        return 'STCYCL cl %d wl %d' % (imm & 0xff, imm >> 8) if imm & 0xff and imm >> 8 else None
    if op in ('OFFSET', 'BASE', 'ITOP'):
        return '%s 0x%x' % (op, imm) if imm < 0x400 else None
    if op == 'STMOD':
        return 'STMOD %d' % imm if imm <= 2 else None
    if op == 'MSKPATH3':
        return 'MSKPATH3 %d' % (imm >> 15) if imm in (0, 0x8000) else None
    return '%s 0x%x' % (op, imm)


def gif_name(v):
    """The GIF tag a 64-bit word is, or None."""
    v &= 0xffffffffffffffff
    if not v >> 32 or (v >> 16) & ((1 << 30) - 1):
        return None
    nloop, eop, pre, prim, flg, nreg = v & 0x7fff, (v >> 15) & 1, (v >> 46) & 1, (v >> 47) & 0x7ff, (v >> 58) & 3, v >> 60
    if flg == 3:
        return None
    return 'GIF tag nloop %d%s%s flg %s nreg %d' % (nloop, ' eop' if eop else '', (' prim 0x%x' % prim) if pre else
                                                  ('' if not prim else ' prim? 0x%x' % prim), ('PACKED', 'REGLIST', 'IMAGE')[flg],
                                                  nreg or 16)


def word_name(c):
    """('vif'|'giftag', description) for an integer constant of any width, or None."""
    if c < 0:
        c &= 0xffffffff if c >= -0x80000000 else 0xffffffffffffffff
    if c > 0xffffffff:
        g = gif_name(c)
        if g:
            return 'giftag', g
        halves = [vif_name(h) if h else '' for h in (c & 0xffffffff, c >> 32)]
        if all(n is not None for n in halves):          # two VIF codes (or one and a NOP) in one 64-bit store
            return 'vif', ' + '.join(n or 'NOP' for n in halves)
        return None
    if c == 0:
        return None
    n = vif_name(c)
    return ('vif', n) if n else None


# ---------------------------------------------------------------------------------------------------------- GIMPLE

def pc_text(unit, region):
    import m64_audit
    return m64_audit.preprocess(unit, region, m64=False)[:2]


def gimple_of(text, cxx):
    import pc_syntax
    d = Path(tempfile.mkdtemp(prefix='pw_'))
    try:
        src = d / ('u.ii' if cxx else 'u.i')
        src.write_text(text, encoding='latin1')
        dump = d / 'g.txt'
        flags = pc_syntax.CXX_FLAGS if cxx else pc_syntax.C_FLAGS
        cmd = ['g++' if cxx else 'gcc', '-m32', '-O0', '-w', '-fpermissive', '-S', '-o', '/dev/null', '-x',
               'c++-cpp-output' if cxx else 'cpp-output'] + flags + ['-msse2', '-fdump-tree-gimple-lineno=' + str(dump), str(src)]
        r = subprocess.run(cmd, capture_output=True, text=True, errors='replace')
        g = dump.read_text(encoding='latin1') if dump.exists() else ''
        err = None if r.returncode == 0 else (r.stderr[-400:] or 'gcc failed')
        return g, err
    finally:
        for f in d.iterdir():
            f.unlink()
        d.rmdir()


LOC = re.compile(r'\[([^\[\]:]+):(\d+):\d+\] ')
STRING = re.compile(r'"(?:[^"\\]|\\.)*"')
CONST = re.compile(r'(?<![\w.$\[])(-?\d+)(?![\w.\]])')
VEC = re.compile(r'\{ ?(-?\d+(?:, -?\d+)+) ?\}')
MEMBER = re.compile(r'(?:\.|->)(\w+)')
HEADER = re.compile(r'^(?![\[{}<;#\s]).*\(.*\)\s*$')


def func_name(header):
    h = header.split(' (')[0].strip()
    # "void CFoo::Bar", "static int f", "struct X * g": the name is the last word, with C++ qualification
    m = re.search(r'([\w:~<>,]+(?:operator\s*\S+)?)$', h)
    return m.group(1) if m else h


def rel(f):
    f = f.replace('\\', '/')
    for root in (str(ROOT) + '/', '/home/dw2/wt/'):
        if f.startswith(root):
            f = f[len(root):]
            if root == '/home/dw2/wt/':
                f = f.split('/', 1)[1] if '/' in f else f
            break
    m = re.match(r'/tmp/pc_sdk_[0-9a-f]+/(.*)$', f)
    return ('sdk:' + m.group(1)) if m else f


def gif_fields(text):
    """(tag-field names, every bit-field name elsewhere) of the structures laid out as a GIF tag in a unit's text."""
    tag, other = set(), set()
    for body in re.findall(r'\{([^{}]*)\}', text):
        decls = []
        for d in body.split(';'):
            for part in d.split(','):
                part = part.strip()
                if not part:
                    continue
                m = re.search(r'(\w+)\s*:\s*(\d+)$', part)
                if m:
                    decls.append((m.group(1), int(m.group(2))))
                    continue
                m = re.search(r'(\w+)\s*(?:\[[^\]]*\]\s*)*$', part)
                decls.append((m.group(1) if m else '', None))
        if len(decls) >= 2 and decls[0][1] == 15 and decls[1][1] == 1:
            tag |= {n for n, w in decls if w is not None}
        else:
            other |= {n for n, w in decls if n}
    return tag, other - tag


CHAIN = re.compile(r'(?<![\w.>])([A-Za-z_][\w]*)((?:\.\d\w*)?(?:\[[^\[\]]*\])*(?:(?:\.|->)[A-Za-z_]\w*(?:\[[^\[\]]*\])*)*)')
NOT_ROOT = re.compile(r'^(MEM|D|if|goto|return|case|switch|sizeof|struct|union|unsigned|signed|int|char|short|long|float|'
                      r'double|void|const|volatile|static|else|default)$')


def handles(expr, local, every=False):
    """What an expression names: '@global', '.member' and '.outer.member' of each access chain. A site's (every=False):
    its most specific member key and its global; a reader's (every=True): every key."""
    out = set()
    for m in CHAIN.finditer(expr or ''):
        root, rest = m.group(1), m.group(2)
        mem = re.findall(r'(?:\.|->)([A-Za-z_]\w*)', re.sub(r'^\.\d\w*', '', rest))
        if not NOT_ROOT.match(root) and root not in local and not re.match(r'^_\d', root):
            out.add('@' + root)
        if every:
            out |= {'.' + x for x in mem} | {'.%s.%s' % p for p in zip(mem, mem[1:])}
        elif mem:
            out.add('.%s.%s' % tuple(mem[-2:]) if len(mem) > 1 else '.' + mem[-1])
    return out


TAG_KEY = {'loops', 'nloop', 'NLOOP', 'eop', 'EOP', 'nreg', 'NREG', 'registers', 'flg', 'FLG', 'pre', 'PRE'}


def lhs_base(lhs):
    """The object a store writes into: the left side without its last member or index."""
    lhs = lhs.strip()
    m = re.match(r'^(.*?)(?:\[[^\[\]]*\]|(?:\.|->)\w+)$', lhs)
    return m.group(1) if m else lhs


# GIMPLE's temporaries (_5, D.2891, p.4_19, CubeTextureTag.10_2)
TEMP = re.compile(r'(?:_\d+|D\.\d+|[A-Za-z_]\w*\.\d+(?:_\d+)?)$')
# read-modify-writes of a GIF tag's low word: (operator, the constant's low 32 bits) -> what it does
TAG_RMW = {('|', 0x8000): 'EOP set (|= 0x8000)', ('&', 0xffff7fff): 'EOP cleared (&= ~0x8000)',
           ('&', 0xffff8000): 'NLOOP replaced (&= ~0x7fff)'}


def word_ref(lhs):
    """(base, 32-bit word index) of a store into one 32-bit word of an object: `A[3]` (an element of an array whose
    elements may be 32-bit words) or `MEM[(unsigned int *)p + 8B]`; None otherwise."""
    m = re.match(r'^MEM\[\(([\w ]+) \*\)(\S+?)(?: \+ (\d+)B)?\]$', lhs)
    if m:
        t, off = m.group(1), int(m.group(3) or 0)
        if 'int' not in t or 'long' in t or 'short' in t or off % 4:
            return None
        return m.group(2), off // 4
    m = re.match(r'^(.+)\[(\d+)\]$', lhs)
    return (m.group(1), int(m.group(2))) if m else None


def word_stores(lhs, rhs, consts, loads, rmw, w32, paired, local):
    """The GIF tag words a store builds 32 bits at a time (a function's state in consts, loads, rmw, w32, paired):
    two 32-bit stores into one object's words 2n and 2n + 1 whose constants (or constant parts: `n | 0x8000`) make a
    GIF tag, and the pair after such a tag (its register list); a read-modify-write of a tag word's EOP bit or NLOOP
    (`((u32 *)Pinf.last)[20] |= 0x8000`). [(kind, description)]."""
    out = []
    if TEMP.match(lhs) or lhs in local:
        # a temporary or a local: its constant part, whether it is a load, a read-modify-write of tag bits
        for k in [k for k in w32 if re.match(r'^\*?%s(?:$|->|\.|\[| )' % re.escape(lhs), k)]:
            del w32[k]                      # (a pointer moved: its words are another object's)
        m = re.match(r'^(-?\d+)$', rhs) or re.match(r'^(?:(\S+) ([|+]) (-?\d+)|(-?\d+) ([|+]) (\S+))$', rhs)
        consts.pop(lhs, None)
        rmw.pop(lhs, None)
        loads.discard(lhs)
        cast = re.match(r'^\([\w ]+\) (\S+)$', rhs)
        if cast:                            # (a conversion: what the value was)
            x = cast.group(1)
            if x in consts:
                consts[lhs] = consts[x]
            if x in rmw:
                rmw[lhs] = rmw[x]
            if x in loads:
                loads.add(lhs)
        elif m and m.lastindex == 1:
            consts[lhs] = int(m.group(1))
        elif m:
            x, op, c = (m.group(1), m.group(2), int(m.group(3))) if m.group(1) else (m.group(6), m.group(5), int(m.group(4)))
            consts[lhs] = c
            if op == '|' and x in rmw:
                rmw[lhs] = rmw[x]
            elif x in loads and (op, c & 0xffffffff) in TAG_RMW:
                rmw[lhs] = TAG_RMW[(op, c & 0xffffffff)]
        else:
            m = re.match(r'^(\S+) & (-?\d+)$', rhs)
            if m and m.group(1) in loads and ('&', int(m.group(2)) & 0xffffffff) in TAG_RMW:
                rmw[lhs] = TAG_RMW[('&', int(m.group(2)) & 0xffffffff)]
            elif ' ' not in rhs and re.search(r'^\*|^MEM\[|->|\.|\[', rhs) and not TEMP.match(rhs):
                loads.add(lhs)
        return out
    mem = MEMBER.findall(lhs)
    if rhs in rmw and (re.search(r'\]$', lhs) or lhs.startswith('*') or
                       (mem and re.search(r'tag|Tag|TAG|gif|Gif|GIF', mem[-1]))):
        # (a word reached by its address or an index, or a member named as a tag: a member named otherwise with bit
        # 15 set or cleared is a flag word, `unit->action |= 0x8000`)
        out.append(('giftag', 'GIF tag word: %s' % rmw[rhs]))
    ref = word_ref(lhs)
    v = int(rhs) if re.match(r'^-?\d+$', rhs) else consts.get(rhs)
    if ref is None or v is None or not -0x80000000 <= v <= 0xffffffff:
        return out
    base, i = ref
    words = w32.setdefault(base, {})
    words[i] = v & 0xffffffff
    p = i & ~1
    if (base, p) in paired or p not in words or p + 1 not in words:
        return out
    tag = gif_name(words[p] | words[p + 1] << 32)
    if tag:
        paired.add((base, p))
        out.append(('giftag', tag + ' (two 32-bit words)'))
        p += 2                              # its register list, when already written
    elif (base, p - 2) not in paired:
        return out
    if (base, p) not in paired and p in words and p + 1 in words and (words[p] or words[p + 1]):
        paired.add((base, p))
        out.append(('regs', 'register list 0x%x (two 32-bit words)' % (words[p] | words[p + 1] << 32)))
    return out


def scan_gimple(g, tagf, otherf):
    """Sites and reads of one unit's GIMPLE. sites: (file, line, func, kind, word, text); reads: {member: [(file, line)]},
    globals read: {name: [(file, line)]}."""
    sites, reads = [], collections.defaultdict(set)
    func, last, local = None, None, set()
    pending_tag = None          # (base, func) of the last GIF tag store, for its register list
    consts, loads, rmw, w32, paired = {}, set(), {}, {}, set()
    for raw in g.split('\n'):
        if HEADER.match(raw):
            func, last, pending_tag = func_name(raw), None, None
            consts, loads, rmw, w32, paired = {}, set(), {}, {}, set()
            local = set(re.findall(r'[(,]\s*[^,()]*?(\w+)\s*(?=[,)])', raw.split(' (', 1)[1] if ' (' in raw else ''))
            continue
        if func is None:
            continue
        m = LOC.search(raw)
        if m:
            last = (rel(m.group(1)), int(m.group(2)))
        stmt = STRING.sub('""', LOC.sub('', raw)).strip()
        d = re.match(r'^(?:static |const |volatile |struct |union |unsigned |signed |register )*[\w:<>]+[\s*&]+'
                     r'(?:const\s+)?([A-Za-z_][\w.]*)(?:\[[^\]]*\])*(?: = .*)?;$', stmt)
        if d and not m:
            local.add(d.group(1))          # a declaration (no location): a local
        if not stmt or last is None or stmt in ('{', '}') or stmt.endswith(':'):
            continue
        f, ln = last
        kind = None
        if stmt.startswith('if (') or stmt.startswith('case ') or stmt.startswith('switch'):
            kind = 'test'
            lhs, rhs = None, stmt
        elif re.match(r'^[^=]*[^=!<>]=[^=]', stmt) and not stmt.startswith('return'):
            lhs, rhs = stmt.split('=', 1)
            lhs = re.sub(r'^[\w\s*]+\s(?=[\w.]+$)', '', lhs.strip())      # a declaration's type
            kind = 'store'
        elif re.match(r'^[\w:~.<>]+ \(', stmt):
            lhs, rhs = None, stmt[stmt.index('('):]
            kind = 'call'
        else:
            lhs, rhs = None, stmt
        # what this statement reads (the right side's members and globals): the candidate readers of a site
        for key in handles(rhs if kind == 'store' else stmt, local, every=True):
            reads[key].add((f, ln, func))
        words = []
        vec = VEC.search(rhs)
        if vec:
            vals = [int(x) for x in vec.group(1).split(', ')]
            for i, x in enumerate(vals):
                w = word_name(x)
                if w:
                    words.append(w)
            for i in range(0, len(vals) - 1, 2):
                g64 = gif_name((vals[i] & 0xffffffff) | (vals[i + 1] & 0xffffffff) << 32) if len(vals) == 4 else None
                if g64:
                    words.append(('giftag', g64))
        elif kind in ('store', 'call', 'test'):
            ops = rhs
            if kind == 'store' and re.search(r'(?<![&|])&(?![&])\s*-?\d|\^\s*-?\d|-\s*\d|>>|\s%\s|\s/\s', rhs):
                ops = ''            # masks, differences, shifts down: reading bits, not building a word
            for c in CONST.findall(ops):
                w = word_name(int(c))
                if w:
                    words.append(w)
        if kind == 'store' and lhs is not None:
            mem = MEMBER.findall(lhs)
            if mem and re.search(r'(?:\.|->)%s\s*\[' % re.escape(mem[-1]), lhs):
                mem = []            # an array member (a bit-field is never indexed): another struct's field
            if mem and not words and (mem[-1] in TAG_KEY & tagf or
                                      (mem[-1] in tagf and pending_tag and lhs_base(lhs) == pending_tag[0])):
                words.append(('giftag', 'GIF tag field %s' % mem[-1]))
            elif (not words and pending_tag and pending_tag[1] is not None and lhs_base(lhs) == pending_tag[0]
                  and re.match(r'^\s*-?\d+\s*;?\s*$', rhs) and int(re.sub(r'[^\d-]', '', rhs)) != 0):
                words.append(('regs', 'register list 0x%x' % (int(re.sub(r'[^\d-]', '', rhs)) & 0xffffffffffffffff)))
                pending_tag = (pending_tag[0], None)
            words += word_stores(lhs.strip(), rhs.strip().rstrip(';').strip(), consts, loads, rmw, w32, paired, local)
        if not words:
            continue
        hs = sorted(handles(lhs, local)) if lhs else []
        for k, desc in words:
            sk = 'test' if kind == 'test' else k
            sites.append((f, ln, func, sk, desc, stmt[:160], hs))
            if kind == 'store' and lhs is not None and k == 'giftag':
                pending_tag = (lhs_base(lhs), True)
    return sites, reads


# ------------------------------------------------------------------------------------------------- data literals

# tables whose name says they hold packet words (a coincidence of shape in a table of game numbers is not a site)
TEMPLATE_NAME = re.compile(r'TAG|Tag|_tag|^tag|Packet|packet|Pkt|VIF|Vif|vif|GIF|Gif|gif|DIMX|Head|_env|Env|ENV|REG|Reg')
LIT = re.compile(r'(?<![\w.])(0[xX][0-9a-fA-F]+|\d+)[uUlL]*(?![\w.])')
LINEMARK = re.compile(r'^#\s*(\d+)\s+"([^"]*)"')


def scan_literals(text):
    """Words of the VIF/GIF shapes in file-scope initialisers (lines that read as rows of a table)."""
    out, f, ln, name, vals = [], '?', 0, None, []

    def table_end():
        # each word of a VIF shape, and each aligned pair of 32-bit words that make a GIF tag (low word, high word)
        if name and TEMPLATE_NAME.search(name):
            for i, (v, where, raw) in enumerate(vals):
                w = word_name(v)
                if w and w[0] == 'vif':
                    out.append(where + (None, 'data', w[1], raw, ['@' + name]))
                elif w:
                    out.append(where + (None, 'data', w[1], raw, ['@' + name]))
                elif i % 2 == 0 and i + 1 < len(vals) and v < 1 << 32 and vals[i + 1][0] < 1 << 32:
                    g = gif_name(v | vals[i + 1][0] << 32)
                    if g:
                        out.append(where + (None, 'data', g + ' (two 32-bit words)', raw, ['@' + name]))
        vals.clear()

    for raw in text.split('\n'):
        m = LINEMARK.match(raw)
        if m:
            ln, f = int(m.group(1)), rel(m.group(2))
            continue
        s = STRING.sub('""', raw)
        d = re.search(r'([A-Za-z_]\w*)\s*(?:\[[^\]]*\]\s*)*(?:__asm__\s*\([^)]*\)\s*)?(?:__attribute__\s*\(\(.*?\)\)\s*)?=\s*\{', s)
        if d:
            table_end()
            name = d.group(1)                   # the table this initialiser belongs to
        if name and (re.match(r'^[\s{]*(?:0[xX][0-9a-fA-F]+|\d+)[uUlL]*\s*[,}]', s) or d):
            for c in LIT.findall(s[d.end():] if d else s):
                v = int(c, 0) if not re.match(r'^0\d', c) else int(c, 8)
                vals.append((v & 0xffffffffffffffff, (f, ln), raw.strip()[:160]))
        if re.search(r'\}\s*;', s):
            table_end()
            name = None
        ln += 1
    table_end()
    return out


# ---------------------------------------------------------------------------------------------------------- scan

def prep_one(job):
    unit, region, group = job
    try:
        text, cxx = pc_text(unit, region)
    except Exception as e:                               # noqa: BLE001
        return dict(source=str(unit['source']), region=region, group=group, error='cpp: ' + str(e)[-300:])
    return dict(source=str(unit['source']), region=region, group=group, text=text, cxx=cxx,
                key=hashlib.sha1((('++' if cxx else 'c') + text).encode('latin1', 'replace')).hexdigest())


def gimple_one(job):
    text, cxx = job
    g, err = gimple_of(text, cxx)
    tagf, otherf = gif_fields(text)
    sites, reads = scan_gimple(g, tagf, otherf)
    sites += [s for s in scan_literals(text) if not any((s[0], s[1]) == (x[0], x[1]) for x in sites)]
    return dict(sites=sites, reads={k: sorted(v) for k, v in reads.items()}, error=err)


def port_reads():
    """{member or @global: [(file, line)]} of port/src and port/include (text search of reads: not an assignment's
    left side)."""
    out = collections.defaultdict(set)
    for p in sorted(list((ROOT / 'port/src').rglob('*.[ch]')) + list((ROOT / 'port/include').rglob('*.h'))):
        r = str(p.relative_to(ROOT))
        for i, line in enumerate(p.read_text(encoding='latin1').split('\n'), 1):
            s = re.sub(r'//.*|/\*.*?\*/', '', STRING.sub('""', line))
            parts = re.split(r'(?<![=!<>+\-*/%&|^])=(?!=)', s)
            for key in handles(parts[-1] if len(parts) > 1 else s, set(), every=True):
                out[key].add((r, i, None))
    return out


def exception_of(s):
    for n, (fre, fnre, vre, cls, why, reader) in enumerate(EXCEPTIONS):
        if fnre is None or vre is None:
            continue                        # (not an exception: every row names its functions and words)
        if re.search(fre, s['file']) and re.search(fnre, s['function'] or '') and re.search(vre, s['word']):
            return dict(cls=cls, why=why, reader=reader, row=n)
    return None


def exception_problems(rows):
    """The table's faults: a row without its function or value filter (it would pass any word of its files), a row
    that matches no site (stale: its words are gone, or its filters are wrong)."""
    used = {r['exception']['row'] for r in rows if r.get('exception')}
    out = []
    for n, (fre, fnre, vre, cls, why, reader) in enumerate(EXCEPTIONS):
        if fnre is None or vre is None:
            out.append('exception %d (%s) has no %s filter' % (n, fre, 'function' if fnre is None else 'value'))
        elif n not in used:
            out.append('exception %d (%s, %s, %s) matches no site' % (n, fre, fnre, vre))
    return out


def verdict(rows):
    open_ = [r for r in rows if r['kind'] in RUNTIME_KINDS and not r.get('exception')]
    return open_


def scan(a):
    import pc_link
    jobs = [(it['unit'], r, it['group']) for r in a.regions for it in pc_link.link_items(r)]
    with cf.ThreadPoolExecutor(a.jobs) as ex:
        pre = list(ex.map(prep_one, jobs))
    errors = [dict(source=p['source'], region=p['region'], error=p['error']) for p in pre if 'error' in p]
    texts = {}
    for p in pre:
        if 'key' in p:
            texts.setdefault(p['key'], (p['text'], p['cxx']))
    keys = sorted(texts)
    print('units: %d (%d preprocessed texts to compile; %d preprocessing errors)' % (len(pre), len(keys), len(errors)),
          flush=True)
    with cf.ThreadPoolExecutor(a.jobs) as ex:
        res = dict(zip(keys, ex.map(gimple_one, [texts[k] for k in keys])))
    for p in pre:
        p.pop('text', None)
    sites, reads = {}, collections.defaultdict(set)
    for p in pre:
        if 'key' not in p:
            continue
        r = res[p['key']]
        if r['error']:
            errors.append(dict(source=p['source'], region=p['region'], error=r['error']))
        for f, ln, fn, kind, word, text, hs in r['sites']:
            k = (f, ln, kind, word)
            s = sites.setdefault(k, dict(file=f, line=ln, function=fn, kind=kind, word=word, text=text, units=set(),
                                         regions=set(), handles=set()))
            s['units'].add(os.path.relpath(p['source'], ROOT))
            s['regions'].add(p['region'])
            s['handles'] |= set(hs)
    for r in res.values():
        for k, v in r['reads'].items():
            reads[k] |= {tuple(x) for x in v}
    # copies of a packet template: a function's read of a table whose initialiser holds such words
    templates = {h for s in sites.values() if s['kind'] == 'data' for h in s['handles']}
    key_src = collections.defaultdict(lambda: (set(), set()))
    for p in pre:
        if 'key' in p:
            key_src[p['key']][0].add(p['region'])
            key_src[p['key']][1].add(os.path.relpath(p['source'], ROOT))
    for key, r in res.items():
        for t in templates:
            for f, ln, fn in r['reads'].get(t, ()):
                if fn is None:
                    continue
                s = sites.setdefault((f, ln, 'copy', t), dict(
                    file=f, line=ln, function=fn, kind='copy', word='a word of %s (a template with packet words)' % t[1:],
                    text='', units=set(), regions=set(), handles={t}))
                s['regions'] |= key_src[key][0]
                s['units'] |= key_src[key][1]
    pr = port_reads()
    rows = sorted(sites.values(), key=lambda s: (s['file'], s['line'], s['kind'], s['word']))
    for s in rows:
        s['units'], s['regions'], s['handles'] = sorted(s['units']), sorted(s['regions']), sorted(s['handles'])
        cand = set()
        for key in s['handles']:
            # reads of the same field or global in another function of the game's PC text, or in port/
            cand |= {x[:2] for x in reads.get(key, ()) if x[2] != s['function']}
            cand |= {x[:2] for x in pr.get(key, ())}
        s['readers'] = len(cand)
        s['reader_sample'] = ['%s:%d' % x for x in sorted(cand, key=lambda x: (not x[0].startswith('port/'), x))[:6]]
        s['exception'] = exception_of(s)
    out = Path(a.out)
    out.mkdir(parents=True, exist_ok=True)
    (out / 'sites.json').write_text(json.dumps(dict(units=len(pre), texts=len(keys), errors=errors, sites=rows),
                                               indent=1) + '\n')
    return summary(rows, errors)


def summary(rows, errors):
    """Print the counts and the VERDICT line; 0 for PASS (no site outside the exceptions, no error, no fault in the
    exceptions' table), 1 for FAIL."""
    c = collections.Counter(r['kind'] for r in rows)
    op = verdict(rows)
    bad = exception_problems(rows)
    fns = collections.Counter((r['file'], r['function']) for r in op)
    print('sites: %s; outside the exceptions: %d sites in %d functions; errors %d' % (dict(c), len(op), len(fns), len(errors)))
    for p in bad:
        print('EXCEPTIONS: ' + p)
    ok = not op and not errors and not bad
    print('VERDICT packet_words: %s (%d run-time sites outside the documented exceptions; %d faults in the exceptions)'
          % ('PASS' if ok else 'FAIL', len(op), len(bad)))
    return 0 if ok else 1


# -------------------------------------------------------------------------------------------------------- report

def md(s):
    return str(s if s is not None else '').replace('|', '\\|').replace('\n', ' ').strip()


def report(a):
    d = json.loads((Path(a.scan) / 'sites.json').read_text())
    rows = d['sites']
    for r in rows:
        r['exception'] = exception_of(r)        # the table here is the current one
    op = verdict(rows)
    run = [r for r in rows if r['kind'] in RUNTIME_KINDS]
    read = [r for r in run if r['exception'] and r['exception']['cls'] == 'read']
    nums = [r for r in run if r['exception'] and r['exception']['cls'] != 'read']
    data = [r for r in rows if r['kind'] == 'data']
    bad = exception_problems(rows)
    L = ['# Packet words the PC build writes (section 1 item 1, the game side)', '',
         'Generated by `tools/pc_port/packet_words.py` (lane native-initwords): `scan --out DIR` on the build guest, then',
         '`report --scan DIR`. Do not edit by hand. One row per site: a statement of the PC build\'s preprocessed game',
         'source (five releases) that writes a VIF code or a GIF tag, compiled to GIMPLE so that every macro, enumerator',
         'and constant expression is folded (the tool\'s docstring has the rules). Every documented exception names its',
         'file, its functions and its words: another word, even in the same function, is a site outside them.', '',
         '**VERDICT: %s** (%d run-time sites outside the documented exceptions; %d faults in the exceptions; %d '
         'preprocessed units, %d texts, %d errors).'
         % ('PASS' if not op and not d['errors'] and not bad else 'FAIL', len(op), len(bad), d['units'], d['texts'],
            len(d['errors'])), '',
         '| | sites | functions |', '|---|---:|---:|']
    for name, rs in (('outside the exceptions (to guard out)', op), ('read on the PC (main\'s port side)', read),
                     ('documented: not packet words, or SDK units', nums), ('data: words in initialisers (not built at run time)', data)):
        L.append('| %s | %d | %d |' % (name, len(rs), len({(r['file'], r['function']) for r in rs})))
    L += ['', '## Outside the exceptions', '']
    if op:
        L += ['| site | function | kind | word | regions | text | candidate readers |', '|---|---|---|---|---|---|---|']
        for r in op:
            L.append('| %s:%d | %s | %s | %s | %s | %s | %s |' % (
                r['file'], r['line'], md(r['function']), r['kind'], md(r['word']), ','.join(r['regions']),
                md('`%s`' % r['text'][:90]), md('%d: %s' % (r['readers'], ', '.join(r['reader_sample'][:3])) if r['readers'] else '-')))
    else:
        L.append('None.')
    L += ['', '## Read on the PC (sites for main\'s port-side step)', '',
          'A word the PC reads is not guarded out: the reader (a native reading its inputs, a recorder reading a',
          'field) is named; main\'s port-side step makes the reader take the value by name.', '']
    if read:
        L += ['| site | function | word | reader | why |', '|---|---|---|---|---|']
        for r in read:
            L.append('| %s:%d | %s | %s | %s | %s |' % (r['file'], r['line'], md(r['function']), md(r['word']),
                                                       md(r['exception']['reader']), md(r['exception']['why'])))
    else:
        L.append('None.')
    L += ['', '## Documented: not packet words', '']
    if nums:
        L += ['| site | function | word | why |', '|---|---|---|---|']
        for r in nums:
            L.append('| %s:%d | %s | %s | %s |' % (r['file'], r['line'], md(r['function']), md(r['word']),
                                                  md(r['exception']['why'])))
    else:
        L.append('None.')
    L += ['', '## Data: packet words in initialisers', '',
          'Words of the shapes in file-scope tables (data units, static arrays): in the image, not built at run time.',
          'Listed for reading; a table a function copies into a packet is a template (the copy is the function\'s).', '',
          '| site | word | regions | text |', '|---|---|---|---|']
    for r in data:
        L.append('| %s:%d | %s | %s | %s |' % (r['file'], r['line'], md(r['word']), ','.join(r['regions']),
                                             md('`%s`' % r['text'][:100])))
    if bad:
        L += ['', '## Faults in the exceptions', '']
        L += ['- ' + md(p) for p in bad]
    if d['errors']:
        L += ['', '## Errors', '']
        L += ['- %s (%s): %s' % (e['source'], e['region'], md(e['error'])[:200]) for e in d['errors']]
    Path(a.doc).write_bytes(('\n'.join(L) + '\n').encode('utf-8'))
    return summary(rows, d['errors'])


def dump(a):
    import pc_link
    for it in pc_link.link_items(a.region):
        if a.match in str(it['unit']['source']):
            text, cxx = pc_text(it['unit'], a.region)
            g, err = gimple_of(text, cxx)
            print('==', it['unit']['source'], err or '')
            print(g)
            tagf, otherf = gif_fields(text)
            for s in scan_gimple(g, tagf, otherf)[0] + scan_literals(text):
                print('SITE', s)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest='cmd', required=True)
    s = sub.add_parser('scan')
    s.add_argument('--out', required=True)
    s.add_argument('--jobs', type=int, default=6)
    s.add_argument('--regions', default=','.join(REGIONS))
    r = sub.add_parser('report')
    r.add_argument('--scan', required=True)
    r.add_argument('--doc', default=str(DOC))
    d = sub.add_parser('dump')
    d.add_argument('match')
    d.add_argument('--region', default='us')
    a = ap.parse_args()
    if hasattr(a, 'regions'):
        a.regions = [x for x in a.regions.split(',') if x]
    sys.exit(dict(scan=scan, report=report, dump=dump)[a.cmd](a))


if __name__ == '__main__':
    main()
