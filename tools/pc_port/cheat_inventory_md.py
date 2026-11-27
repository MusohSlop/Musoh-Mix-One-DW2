import json, sys, collections
d = json.load(open(sys.argv[1]))
BS = "\\"

def cat_of(e):
    p = e["path"]
    return p.split(BS)[0] if BS in p else "Legacy (no category)"

def name_of(e):
    return e["path"].split(BS, 1)[1] if BS in e["path"] else e["path"]

def where(e):
    fs = []
    for f in e["final"]:
        if "func" in f:
            fs.append(f["func"])
        else:
            x = f.get("xrefs")
            fs.append(f"data 0x{f['addr']:x}" + (f" (read by {', '.join(x[:3])})" if x else ""))
    for p in e["patches"]:
        if p["kind"] == "write" and p.get("region", "").startswith("heap"):
            fs.append("runtime heap"); break
    out = []
    for s in fs:
        if s not in out: out.append(s)
    return "; ".join(out[:4]) + (" ..." if len(out) > 4 else "")

def kind(e):
    k = set()
    for f in e["final"]:
        k.add("code" if f["region"] == ".text" else "data")
    for p in e["patches"]:
        if p["kind"] == "write" and p.get("region", "").startswith("heap"): k.add("heap")
        if p["kind"] in ("cond",): k.add("cond")
        if p["kind"] in ("master", "unknown", "copy"): k.add(p["kind"])
    return "+".join(sorted(k)) or "none"

def change(e, maxn=3):
    parts = []
    if e.get("conditional"):
        for p in e["patches"]:
            if p["kind"] == "cond": parts.append(p["note"])
            elif "func" in p: parts.append(f"`{p['func']}+0x{p['func_off']:x}`: `{p['orig']}` -> `{p['new']}`")
            elif p["kind"] == "write": parts.append(f"`0x{p['ea']:x}` = `0x{p['value']:x}`")
        return "<br>".join(parts)
    for f in e["final"][:maxn]:
        if "func" in f:
            parts.append(f"`{f['func']}+0x{f['func_off']:x}`: `{f['orig']}` -> `{f['new']}`")
        else:
            parts.append(f"`0x{f['addr']:x}`: `{f['orig_word']:08x}` -> `{f['new_word']:08x}`")
    if len(e["final"]) > maxn:
        parts.append(f"... {len(e['final'])} words total")
    for p in e["patches"]:
        if p["kind"] in ("cond", "copy", "master", "unknown"):
            parts.append(p["note"])
    hw = [p for p in e["patches"] if p["kind"] == "write" and p.get("region", "").startswith("heap")]
    if hw:
        parts.append(f"{len(hw)} heap writes of 0x{hw[0]['value']:x} (e.g. 0x{hw[0]['ea']:x})")
    return "<br>".join(parts)

def desc(e):
    s = e["description"].replace("\n", " ").replace("|", "/").strip()
    return (s[:230] + "...") if len(s) > 230 else s

# duplicate detection by final change set
sigmap = collections.defaultdict(list)
for i, e in enumerate(d):
    sig = json.dumps([(f["addr"], f["new_word"]) for f in e["final"]] + [(p["ea"], p["value"]) for p in e["patches"] if p["kind"] == "write" and p.get("region", "").startswith("heap")])
    if sig != "[]":
        sigmap[sig].append(i)
dup_of = {}
for ids in sigmap.values():
    for i in ids[1:]:
        dup_of[i] = ids[0]

GROUPED = ("Play as Non-Playable Characters", "Bodyguard Customizer", "Weather Changer")
cats = collections.OrderedDict()
for i, e in enumerate(d):
    c = cat_of(e)
    if c == "Credits and Info": continue
    cats.setdefault(c, []).append(i)

out = []
W = out.append
for c, ids in cats.items():
    if c in GROUPED: continue
    W(f"\n### {c} ({len(ids)})\n")
    W("| # | Name | What it does | Kind | Where | Change |")
    W("|---|---|---|---|---|---|")
    for i in ids:
        e = d[i]
        dd = desc(e)
        if i in dup_of:
            dd = (dd + " " if dd else "") + f"**Same patch as #{dup_of[i]} ({name_of(d[dup_of[i]])}).**"
        W(f"| {i} | {name_of(e)} | {dd} | {kind(e)} | {where(e)} | {change(e)} |")

# grouped
npc = [e for e in d if e["path"].startswith("Play as Non-Playable Characters" + BS) and not e["path"].endswith("Enable")]
bm = [e for e in d if e["path"].startswith("Bodyguard Customizer" + BS + "Set Bodyguard Model" + BS) and e["final"] and e["final"][0]["addr"] == 0x368d48]
bw = [e for e in d if e["path"].startswith("Bodyguard Customizer" + BS + "Set Bodyguard Motion")and e["final"]]
wx = [e for e in d if e["path"].startswith("Weather Changer")]
def val_of(e, ea):
    for p in e["patches"]:
        if p["kind"] == "write" and p["ea"] == ea: return p["value"]
def table(rows, cols=4):
    s = ["| " + " | ".join(["ID", "Name"] * cols) + " |", "|" + "---|" * (2 * cols)]
    for k in range(0, len(rows), cols):
        chunk = rows[k:k + cols] + [("", "")] * (cols - len(rows[k:k + cols]))
        s.append("| " + " | ".join(f"{a} | {b}" for a, b in chunk) + " |")
    return "\n".join(s)
G = {}
G["npc"] = table([(f"0x{val_of(e, 0x21d41c):02x}", name_of(e).split(BS)[-1] + (f" ({desc(e)})" if desc(e) else "")) for e in npc])
G["bm"] = table([(f"0x{val_of(e, 0x368d4a):02x}", name_of(e).split(BS)[-1] + (f" ({desc(e)})" if desc(e) else "")) for e in bm], 3)
G["bw"] = table([(f"0x{val_of(e, 0x368d4b):02x}", name_of(e).split(BS)[-1] + (f" ({desc(e)})" if desc(e) else "")) for e in bw], 3)
G["wx"] = table([(str(e["final"][0]["new_word"] & 0xFFFF), name_of(e)) for e in wx], 4)
G["counts"] = {"npc": len(npc), "bm": len(bm), "bw": len(bw), "wx": len(wx)}
G["tables"] = "\n".join(out)
json.dump(G, open(sys.argv[2], "w"))
print(G["counts"], len(out))
