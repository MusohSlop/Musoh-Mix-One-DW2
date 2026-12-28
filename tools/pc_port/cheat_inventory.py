import sys, struct, csv, re, json, bisect, collections
import os
from pathlib import Path
ROOT = str(Path(__file__).resolve().parents[2])

PNACH = os.environ['DW2_PNACH']
ELF = os.path.join(ROOT, 'inputs', 'extracted', 'SLUS_200.79')

# ---- ELF ----
b = open(ELF, "rb").read()
e_shoff, = struct.unpack_from("<I", b, 0x20)
e_shentsize, e_shnum, e_shstrndx = struct.unpack_from("<HHH", b, 0x2E)
secs = []
for i in range(e_shnum):
    nm, typ, flg, addr, off, size = struct.unpack_from("<IIIIII", b, e_shoff + i * e_shentsize)
    secs.append([nm, typ, addr, off, size])
stro = secs[e_shstrndx][3]
def cstr(o):
    return b[o:b.index(b"\0", o)].decode()
SECS = []
for nm, typ, addr, off, size in secs:
    if addr:
        SECS.append((cstr(stro + nm), addr, size, off, typ))
def sec_of(a):
    for n, ad, sz, off, typ in SECS:
        if ad <= a < ad + sz:
            return n, ad, off, typ
    return None
def read(a, n):
    s = sec_of(a)
    if not s or s[3] == 8:  # NOBITS
        return None
    o = s[2] + a - s[1]
    return b[o:o + n]
END = max(ad + sz for n, ad, sz, off, typ in SECS)

# ---- functions ----
funcs = []
for r in csv.DictReader(open(os.path.join(ROOT, 'config', 'regions', 'us', 'functions.csv'))):
    funcs.append((int(r["address"], 16), int(r["size"]), r["name"], r["tu"]))
funcs.sort()
fstarts = [f[0] for f in funcs]
def func_of(a):
    i = bisect.bisect_right(fstarts, a) - 1
    if i >= 0 and a < funcs[i][0] + funcs[i][1]:
        return funcs[i]
    return None
fname_by_addr = {f[0]: f[2] for f in funcs}

# ---- data xrefs: lui/base+imm within each function ----
xref = collections.defaultdict(set)
GP = 0x3E8170
tsec = [s for s in SECS if s[0] == ".text"][0]
for fa, fs, fn, tu in funcs:
    if not (tsec[1] <= fa < tsec[1] + tsec[2]):
        continue
    hi = {}
    for a in range(fa, fa + fs, 4):
        w, = struct.unpack_from("<I", b, tsec[3] + a - tsec[1])
        op = w >> 26; rs = (w >> 21) & 31; rt = (w >> 16) & 31
        imm = w & 0xFFFF; simm = imm - 0x10000 if imm & 0x8000 else imm
        if op == 0x0F:
            hi[rt] = imm << 16
            continue
        if rs == 28 and op in (0x09, 0x20, 0x21, 0x23, 0x24, 0x25, 0x27, 0x28, 0x29, 0x2B, 0x31, 0x39, 0x37, 0x3F):
            xref[(GP + simm) & 0xFFFFFFFF].add(fn)
        if rs in hi and op in (0x09, 0x20, 0x21, 0x23, 0x24, 0x25, 0x27, 0x28, 0x29, 0x2B, 0x31, 0x39, 0x37, 0x3F, 0x1E, 0x1F, 0x0D):
            t = (hi[rs] + (imm if op == 0x0D else simm)) & 0xFFFFFFFF
            xref[t].add(fn)
            if op in (0x09, 0x0D) and rt == rs:
                pass
        if op in (0x09, 0x0D, 0x23, 0x0F) and rt in hi and rt != rs:
            hi.pop(rt, None)
def xrefs_near(a):
    # exact match, else a symbol base within 0x40 below (struct field)
    if a in xref:
        return sorted(xref[a]), 0
    for d in range(4, 0x44, 4):
        if (a & ~3) - d in xref:
            return sorted(xref[(a & ~3) - d]), d + (a & 3)
    return [], None

R=["zero","at","v0","v1","a0","a1","a2","a3","t0","t1","t2","t3","t4","t5","t6","t7","s0","s1","s2","s3","s4","s5","s6","s7","t8","t9","k0","k1","gp","sp","fp","ra"]
IOP={0x08:"addi",0x09:"addiu",0x0A:"slti",0x0B:"sltiu",0x0C:"andi",0x0D:"ori",0x0E:"xori",0x19:"daddiu"}
MOP={0x20:"lb",0x21:"lh",0x23:"lw",0x24:"lbu",0x25:"lhu",0x28:"sb",0x29:"sh",0x2B:"sw",0x37:"ld",0x3F:"sd",0x1E:"lq",0x1F:"sq"}
FOP={0x31:"lwc1",0x39:"swc1"}
BOP={0x04:"beq",0x05:"bne",0x06:"blez",0x07:"bgtz",0x14:"beql",0x15:"bnel",0x16:"blezl",0x17:"bgtzl"}
SP={0x00:"sll",0x02:"srl",0x03:"sra",0x08:"jr",0x09:"jalr",0x21:"addu",0x23:"subu",0x24:"and",0x25:"or",0x2A:"slt",0x2B:"sltu",0x2D:"daddu",0x0A:"movz",0x0B:"movn"}
def dis(w, a):
    if w == 0: return "nop"
    op=w>>26; rs=(w>>21)&31; rt=(w>>16)&31; rd=(w>>11)&31; sa=(w>>6)&31; fn=w&63
    imm=w&0xFFFF; simm=imm-0x10000 if imm&0x8000 else imm
    if op in (2,3):
        t=((a+4)&0xF0000000)|((w&0x3FFFFFF)<<2)
        return f"{'jal' if op==3 else 'j'} 0x{t:x} ({fname_by_addr.get(t,'?')})"
    if op==0x0F: return f"lui {R[rt]}, 0x{imm:x}"
    if op in IOP:
        if op==0x09 and rs==0: return f"li {R[rt]}, {simm}"
        return f"{IOP[op]} {R[rt]}, {R[rs]}, {simm if op in (8,9,10,11,0x19) else hex(imm)}"
    if op in MOP: return f"{MOP[op]} {R[rt]}, {simm}({R[rs]})"
    if op in FOP: return f"{FOP[op]} $f{rt}, {simm}({R[rs]})"
    if op in BOP: return f"{BOP[op]} {R[rs]}, {R[rt]}, 0x{a+4+simm*4:x}"
    if op==1: return f"{ {0:'bltz',1:'bgez',2:'bltzl',3:'bgezl'}.get(rt,'regimm')} {R[rs]}, 0x{a+4+simm*4:x}"
    if op==0 and fn in SP:
        n=SP[fn]
        if fn in (0,2,3): return f"{n} {R[rd]}, {R[rt]}, {sa}"
        if fn==8: return f"jr {R[rs]}"
        return f"{n} {R[rd]}, {R[rs]}, {R[rt]}"
    if op==0x11:
        if rs==4: return f"mtc1 {R[rt]}, $f{rd}"
        if rs==0: return f"mfc1 {R[rt]}, $f{rd}"
        if rs==8: return f"bc1{'tf'[0 if rt&1 else 1]} 0x{a+4+simm*4:x}"
        if rs==16: return f"cop1.s fn=0x{fn:x} $f{sa},$f{rd},$f{rt}"
    return f".word 0x{w:08x}"

# ---- parse pnach ----
entries = []
cur = None
for line in open(PNACH, encoding="utf-8", errors="replace"):
    line = line.rstrip("\n")
    m = re.match(r"^\s*\[(.+)\]\s*$", line)
    if m:
        cur = {"path": m.group(1), "author": "", "description": "", "patches": [], "comments": [], "extra": []}
        entries.append(cur)
        continue
    if cur is None:
        continue
    s = line.strip()
    if s.startswith("author="):
        cur["author"] = s[7:]
    elif s.startswith("description="):
        cur["description"] = s[12:]
    elif s.startswith("patch="):
        body, _, cm = s[6:].partition("//")
        p = [x.strip() for x in body.split(",")]
        cur["patches"].append((p[3], int(p[2], 16), int(p[4], 16), cm.strip()))
    elif s.startswith("gsinterlacemode") or s.startswith("dpatch"):
        cur["extra"].append(s)
    elif s:
        cur["description"] += ("\n" if cur["description"] else "") + s

def decode(ptype, addr, val):
    """returns (kind, ea, width, value, note)"""
    if ptype == "word":
        return "write", addr & 0x01FFFFFF, 4, val, ""
    if ptype in ("byte", "short"):
        return "write", addr & 0x01FFFFFF, 1 if ptype == "byte" else 2, val, ""
    t = addr >> 28
    ea = addr & 0x01FFFFFF
    if t == 0: return "write", ea, 1, val & 0xFF, ""
    if t == 1: return "write", ea, 2, val & 0xFFFF, ""
    if t == 2: return "write", ea, 4, val, ""
    if t == 0xE:
        n = (addr >> 16) & 0xFF
        cw = (addr >> 24) & 0xF  # 0 = 16-bit, 1 = 8-bit
        cmpv = addr & 0xFFFF if cw == 0 else addr & 0xFF
        ct = val >> 28; ca = val & 0x01FFFFFF
        op = {0: "==", 1: "!=", 2: "<", 3: ">"}.get(ct, "?")
        return "cond", ca, 2 if cw == 0 else 1, cmpv, f"if ({'u16' if cw == 0 else 'u8'})[0x{ca:x}] {op} 0x{cmpv:x}: apply next {n} line(s)"
    if t == 5:
        return "copy", ea, val, 0, f"copy 0x{val:x} bytes from 0x{ea:x} to the address on the next line"
    if t == 0xF:
        return "master", ea, 4, val, "Action Replay master/hook code (not a memory write)"
    return "unknown", ea, 0, val, f"type {t:x}"

def region(ea):
    s = sec_of(ea)
    if s:
        return s[0]
    if ea < 0x02000000:
        return "heap/stack (runtime)"
    return "?"

def classify(ea, width, val):
    reg = region(ea)
    info = {"ea": ea, "region": reg}
    f = func_of(ea)
    if reg == ".text" and f:
        info["func"] = f[2]; info["func_off"] = ea - f[0]; info["tu"] = f[3]
        wa = ea & ~3
        orig, = struct.unpack("<I", read(wa, 4))
        sh = (ea & 3) * 8
        mask = ((1 << (width * 8)) - 1) << sh
        new = (orig & ~mask) | ((val << sh) & mask)
        info["orig"] = dis(orig, wa); info["new"] = dis(new, wa)
        info["orig_word"] = orig; info["new_word"] = new
    else:
        raw = read(ea, width)
        if raw is not None:
            info["orig_value"] = int.from_bytes(raw, "little")
        xs, d = xrefs_near(ea)
        if xs:
            info["xrefs"] = xs[:5]; info["xref_delta"] = d
    return info

out = []
for e in entries:
    rows = []
    state = {}   # word address -> current word (cumulative, unconditional view)
    pend_copy = None
    has_cond = False
    for ptype, addr, val, cm in e["patches"]:
        if pend_copy is not None:
            src, n = pend_copy; pend_copy = None
            dst = addr & 0x01FFFFFF
            rows.append({"kind": "copy", "src": src, "ea": dst, "width": n, "value": 0,
                         "note": f"memcpy(0x{dst:x}, 0x{src:x}, {n})", "comment": cm, **{k: v for k, v in classify(dst, 1, 0).items() if k != "ea"}})
            continue
        kind, ea, w, v, note = decode(ptype, addr, val)
        if kind == "copy":
            pend_copy = (ea, w); continue
        r = {"kind": kind, "width": w, "value": v, "note": note, "comment": cm}
        if kind == "cond":
            has_cond = True
        if kind in ("write", "cond"):
            r.update(classify(ea, w, v))
            if kind == "write":
                wa = ea & ~3
                raw = read(wa, 4)
                if raw is not None:
                    cur = state.get(wa, struct.unpack("<I", raw)[0])
                    sh = (ea & 3) * 8; m = ((1 << (w * 8)) - 1) << sh
                    state[wa] = (cur & ~m) | ((v << sh) & m)
        else:
            r["ea"] = ea
        rows.append(r)
    final = []
    for wa, nw in sorted(state.items()):
        ow, = struct.unpack("<I", read(wa, 4))
        f = func_of(wa); reg = region(wa)
        d = {"addr": wa, "region": reg, "orig_word": ow, "new_word": nw}
        if reg == ".text" and f:
            d.update(func=f[2], func_off=wa - f[0], tu=f[3], orig=dis(ow, wa), new=dis(nw, wa))
        else:
            xs, dd = xrefs_near(wa)
            if xs: d.update(xrefs=xs[:6], xref_delta=dd)
        final.append(d)
    out.append({**{k: e[k] for k in ("path", "author", "description", "extra")}, "conditional": has_cond, "patches": rows, "final": final})

json.dump(out, open(sys.argv[1], "w"), indent=1)
print(len(out), "entries;", sum(len(o["patches"]) for o in out), "patch lines")
