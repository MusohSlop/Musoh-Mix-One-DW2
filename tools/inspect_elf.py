#!/usr/bin/env python3
"""Read-only ELF32 little-endian inventory; Python stdlib, no target execution."""
import argparse, collections, csv, hashlib, io, json, re, struct
from pathlib import Path


def inspect(path):
    data = Path(path).read_bytes()
    def unpack(fmt, offset):
        size = struct.calcsize(fmt)
        if offset < 0 or offset + size > len(data):
            raise ValueError(f'Out-of-file structure at {offset:#x}')
        return struct.unpack_from(fmt, data, offset)
    def bounded(offset, size):
        if offset < 0 or size < 0 or offset + size > len(data):
            raise ValueError(f'Out-of-file range {offset:#x}+{size:#x}')
        return data[offset:offset+size]
    if data[:7] != b'\x7fELF\x01\x01\x01':
        raise ValueError('Requires ELF32 little-endian version 1')
    names = ['type','machine','version','entry','phoff','shoff','flags','ehsize','phentsize','phnum','shentsize','shnum','shstrndx']
    header = dict(zip(names, unpack('<HHIIIIIHHHHHH',16)))
    if header['ehsize'] != 52 or header['phentsize'] not in (0,32) or header['shentsize'] not in (0,40):
        raise ValueError('Unexpected ELF32 structure sizes')
    if header['machine'] != 8:
        raise ValueError('Expected EM_MIPS (8)')
    sections = []
    for i in range(header['shnum']):
        x = dict(zip(['name_offset','type','flags','address','offset','size','link','info','alignment','entry_size'],unpack('<IIIIIIIIII', header['shoff']+i*40)))
        x['index'] = i
        if x['type'] != 8: bounded(x['offset'],x['size'])
        sections.append(x)
    def string(table, offset):
        if not 0 <= offset < len(table):
            return '' if offset == 0 else f'<invalid string offset {offset}>'
        return table[offset:].split(b'\0',1)[0].decode('utf-8','backslashreplace')
    sn = sections[header['shstrndx']]
    table = bounded(sn['offset'],sn['size'])
    for x in sections:
        x['name'] = string(table,x['name_offset'])
        x['allocated'] = bool(x['flags'] & 2)
        x['executable'] = bool(x['flags'] & 4)
        x['file_backed'] = x['type'] != 8
    segments = []
    for i in range(header['phnum']):
        x = dict(zip(['type','offset','virtual_address','physical_address','file_size','memory_size','flags','alignment'], unpack('<IIIIIIII',header['phoff']+i*32)))
        x['index'] = i
        bounded(x['offset'],x['file_size'])
        if x['memory_size'] < x['file_size']: raise ValueError('Segment filesz exceeds memsz')
        segments.append(x)
    def location(off):
        for s in sections:
            if s['file_backed'] and s['offset'] <= off < s['offset']+s['size']:
                return s['name'], (s['address']+off-s['offset']) if s['allocated'] else None
        return None,None
    symbols = []
    for s in sections:
        if s['type'] not in (2,11): continue
        if s['entry_size'] != 16 or s['size'] % 16: raise ValueError('Bad ELF32 symbol entry size')
        st = sections[s['link']]; st = bounded(st['offset'],st['size'])
        for i in range(s['size']//16):
            name,value,size,info,other,shndx = unpack('<IIIBBH',s['offset']+i*16)
            symbols.append(dict(index=i,table=s['name'],name=string(st,name),value=value,size=size,
                                binding=info>>4,type=info&15,visibility=other&3,section_index=shndx,
                                section=sections[shndx]['name'] if shndx < len(sections) else {0xfff1:'ABS',0xfff2:'COMMON'}.get(shndx,'SPECIAL')))
    strings = []
    for m in re.finditer(rb'[\x20-\x7e]{6,}',data):
        section,va = location(m.start())
        # Report runtime/program strings separately from symbol and debug string tables.
        if section not in ('.rodata','.data','.sdata','.text'): continue
        strings.append(dict(offset=m.start(),virtual_address=va,section=section,text=m.group().decode('ascii')))
    notable = [x for x in strings if re.search(r'(?i)(sony|sce[A-Z]|gcc|compiler|playstation|koei|[.]irx|[.]c\b|[.]cpp\b|version|SDK|libsd|mcs[e]?rv)',x['text'])][:100]
    functions = [s for s in symbols if s['type']==2 and s['section_index'] not in (0,0xfff1)]
    func_by_va = collections.defaultdict(list)
    for s in functions: func_by_va[s['value']].append(s['name'])
    calls = []
    # Only CPU .text. .vutext and DVP overlay sections are not decoded as MIPS CPU words.
    for s in sections:
        if s['name'] != '.text': continue
        for off in range(s['offset'],s['offset']+s['size']-3,4):
            word, = unpack('<I',off)
            if word >> 26 != 3: continue
            va=s['address']+off-s['offset']; target=((va+4)&0xf0000000)|((word&0x03ffffff)<<2)
            calls.append(dict(file_offset=off,callsite=va,target=target,target_symbols=func_by_va.get(target,[])))
    return dict(input=Path(path).name,size=len(data),sha256=hashlib.sha256(data).hexdigest(),header=header,
                segments=segments,sections=sections,symbols=symbols,notable_strings=notable,
                runtime_strings=strings,jal_candidates=calls,
                counts=dict(symbols=len(symbols),function_symbols=len(functions),file_symbols=sum(s['type']==4 for s in symbols),
                            runtime_ascii_strings=len(strings),jal_candidates=len(calls)))


def main():
    p=argparse.ArgumentParser(description=__doc__); p.add_argument('elf',type=Path); p.add_argument('--out',type=Path,default=Path('reports')); a=p.parse_args()
    result=inspect(a.elf); a.out.mkdir(parents=True,exist_ok=True)
    def dump(name,value): (a.out/name).write_text(json.dumps(value,indent=2)+'\n')
    dump('elf_inventory.json',{k:v for k,v in result.items() if k not in ('runtime_strings','jal_candidates','notable_strings')})
    dump('strings_notable.json',result['notable_strings']); dump('strings_runtime.json',result['runtime_strings']); dump('call_candidates.json',result['jal_candidates'])
    with (a.out/'elf_symbols.csv').open('w',newline='') as f:
        w=csv.DictWriter(f,fieldnames=list(result['symbols'][0]));w.writeheader();w.writerows(result['symbols'])
    h=result['header']; lines=['# ELF inventory','',f"Input: `{a.elf.name}`",f"SHA-256: `{result['sha256']}`",f"Size: {result['size']:,} bytes",'',f"ELF32 little-endian, EM_MIPS={h['machine']}, e_flags=0x{h['flags']:08x}; entry=0x{h['entry']:08x}.",'','## Load segments','']
    for s in result['segments']:
        lines += [f"- Type {s['type']}; file offset 0x{s['offset']:x}; VA 0x{s['virtual_address']:08x}; file size 0x{s['file_size']:x}; memory size 0x{s['memory_size']:x}; flags {s['flags']}; alignment 0x{s['alignment']:x}."]
    lines += ['','## Retained metadata','',f"- {result['counts']['symbols']} total symbol entries; {result['counts']['function_symbols']} defined STT_FUNC entries; {result['counts']['file_symbols']} STT_FILE entries.",'- These are original binary symbol names, not inferred names. Symbol sizes and function entry boundaries are metadata and have not all been independently validated.','- `.mdebug`, `.stab`, `.stabstr` and `.DVP.*` sections are preserved in the input; this inventory does not decode their debug record formats.','','## Sections','','| Section | Address | File offset | Size | Flags |','|---|---:|---:|---:|---:|']
    for s in result['sections']:lines += [f"| `{s['name']}` | 0x{s['address']:08x} | 0x{s['offset']:x} | 0x{s['size']:x} | 0x{s['flags']:x} |"]
    lines += ['','## Limitations','', '- JAL candidates are instruction-word pattern matches restricted to `.text`, not a proven call graph. Inline data can produce false positives; JALR and other indirect calls are absent. Delay-slot effects and control-flow reachability are not analyzed.','- VU sections and overlays are explicitly excluded from CPU JAL scanning.','- Strings are ASCII runs, not Shift-JIS decoding; runtime strings are bounded to named runtime sections. Notable strings are the first 100 regex matches, not complete SDK attribution.','- No target code is executed. No source reconstruction or binary matching claim follows from this inventory.']
    (a.out/'elf_summary.md').write_text('\n'.join(lines)+'\n')
    print(json.dumps({k:result[k] for k in ('size','sha256','counts')}))
if __name__=='__main__':main()
