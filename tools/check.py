#!/usr/bin/env python3
"""Compare a compiled R5900 ELF symbol byte-for-byte with the original ELF.
Exit 0: exact match. Exit 1: byte/size mismatch. Exit 2: invalid or unsupported.
Candidate relocations are rejected by default. --relocate applies only supported
MIPS REL/RELA formulas with grounded symbol bindings before comparing every byte.
With --relocate, every data section the function reaches is compared in full;
a data word pointing into this object's code binds to the original address of
the object function containing it (by name, as for code relocations), and a
COMMON symbol to its same-named, same-size original in .bss/.sbss.
Bindings "section_ranges" map whole-object sub-ranges of one object data section
to separate original addresses; each range's bytes are compared at its address
and a relocation into an unbound part of that section is INVALID.
--asm (the object's compile.py --keep-asm assembly) lets a range that starts at a named
symbol keep the alignment the compiler gave its symbols (mips_reloc.range_alignment).
"""
import argparse
import json
import struct
import sys
from pathlib import Path

class Invalid(ValueError):
    pass

class Elf:
    def __init__(self,path):
        self.path=path
        self.data=path.read_bytes()
        if len(self.data)<52 or self.data[:7]!=b'\x7fELF\x01\x01\x01':
            raise Invalid('requires ELF32 little-endian version 1')
        h=struct.unpack_from('<HHIIIIIHHHHHH',self.data,16)
        self.typ,self.machine,self.version,self.entry,self.phoff,self.shoff,self.flags,self.ehsize,self.phsize,self.phnum,self.shsize,self.shnum,self.shstr=h
        if self.machine!=8 or self.typ not in (1,2):
            raise Invalid('requires MIPS relocatable or executable ELF')
        if (self.flags & 0x00ff0000)!=0x00920000:
            raise Invalid('ELF does not declare R5900 machine flags')
        if self.shsize!=40 or not self.shnum or self.shoff+self.shnum*40>len(self.data):
            raise Invalid('invalid or unsupported section table')
        self.sections=[struct.unpack_from('<IIIIIIIIII',self.data,self.shoff+i*40) for i in range(self.shnum)]

    def section_bytes(self,index):
        if not 0<=index<len(self.sections):raise Invalid('invalid section index')
        s=self.sections[index]
        if s[1]==8:raise Invalid('NOBITS section has no comparison bytes')
        if s[4]+s[5]>len(self.data):raise Invalid('section beyond ELF bounds')
        return self.data[s[4]:s[4]+s[5]]

    def symbol(self,name,address=None):
        matches=[]
        for sec_index,s in enumerate(self.sections):
            if s[1] not in (2,11):continue
            if s[9]!=16 or s[5]%16:raise Invalid('invalid symbol entry size')
            syms=self.section_bytes(sec_index);strings=self.section_bytes(s[6])
            for pos in range(0,len(syms),16):
                no,value,size,info,other,idx=struct.unpack_from('<IIIBBH',syms,pos)
                if no>=len(strings):raise Invalid('invalid symbol string offset')
                end=strings.find(b'\0',no)
                if end<0:raise Invalid('unterminated symbol string')
                symname=strings[no:end].decode('utf-8',errors='replace')
                if symname!=name or (address is not None and value!=address):continue
                if idx==0:continue
                if info&15!=2:raise Invalid('selected symbol is not STT_FUNC')
                if not size:raise Invalid('selected function has no explicit size')
                if idx>=len(self.sections):raise Invalid('special function section unsupported')
                sec=self.sections[idx]
                if not sec[2]&4:raise Invalid('function section is not executable')
                offset=value-sec[3] if self.typ==2 else value
                if offset<0 or offset+size>sec[5]:raise Invalid('function exceeds section bounds')
                data=self.section_bytes(idx)[offset:offset+size]
                matches.append(dict(value=value,size=size,section=idx,offset=offset,data=data))
        if not matches:raise Invalid('function symbol not found: '+name)
        first=matches[0]
        if any(x!=first for x in matches[1:]):raise Invalid('ambiguous function symbol: '+name)
        return first

    def function_names(self):
        names=set()
        for i,s in enumerate(self.sections):
            if s[1] not in (2,11):continue
            if s[9]!=16 or s[5]%16:raise Invalid('invalid symbol entry size')
            syms=self.section_bytes(i);strings=self.section_bytes(s[6])
            for pos in range(0,len(syms),16):
                no,value,size,info,other,idx=struct.unpack_from('<IIIBBH',syms,pos)
                if not idx or info&15!=2:continue
                if no>=len(strings):raise Invalid('invalid symbol string offset')
                end=strings.find(b'\0',no)
                if end<0:raise Invalid('unterminated symbol string')
                names.add(strings[no:end].decode('utf-8',errors='replace'))
        return sorted(names)

    def reject_relocations(self,func):
        start=func['offset'] if self.typ==1 else func['value']
        stop=start+func['size']
        for i,s in enumerate(self.sections):
            if s[1] not in (4,9):continue
            if self.typ==1 and not 0<s[7]<len(self.sections):
                raise Invalid('invalid relocation target section (sh_info)')
            if not 0<=s[6]<len(self.sections) or self.sections[s[6]][1] not in (2,11):
                raise Invalid('invalid relocation symbol table')
            symbols=self.sections[s[6]]
            if symbols[9]!=16 or symbols[5]%16:raise Invalid('invalid relocation symbol table size')
            stride=12 if s[1]==4 else 8
            if s[9]!=stride or s[5]%stride:raise Invalid('invalid relocation table')
            raw=self.section_bytes(i)
            for p in range(0,len(raw),stride):
                off,info=struct.unpack_from('<II',raw,p)
                if info>>8>=symbols[5]//16:raise Invalid('relocation symbol index out of range')
                if self.typ==1 and info&255 and off>=self.sections[s[7]][5]:
                    raise Invalid('relocation offset beyond target section')
                if s[7] in (0,func['section']) and info&255 and off<stop and off+4>start:
                    raise Invalid('unresolved relocation touches compared function')


def compare(original,compiled,symbol,object_symbol,original_address=None,relocate=False,bindings=None,asm=None):
    """asm: the object's assembly (path, or mips_reloc.asm_alignments of it) for section_ranges alignment."""
    ref=Elf(original);obj=Elf(compiled)
    if ref.typ!=2:raise Invalid('original must be an executable ELF')
    target=ref.symbol(symbol,original_address);candidate=obj.symbol(object_symbol or symbol)
    ref.reject_relocations(target)
    relocation_details=[];data_checks=[]
    if relocate:
        from mips_reloc import asm_alignments,relocate_function
        if asm is not None and not isinstance(asm,dict):asm=asm_alignments(Path(asm).read_text(errors='replace'))
        b,relocation_details=relocate_function(ref,obj,target,candidate,object_symbol or symbol,bindings,asm)
        from data_verify import verify_owned_data
        data_checks=verify_owned_data(ref,obj,target,candidate,object_symbol or symbol,bindings,asm)
    else:
        obj.reject_relocations(candidate)
        b=candidate['data']
    a=target['data']
    exact=a==b and all(row['status']=='MATCH' for row in data_checks)
    result=dict(status='MATCH' if exact else 'MISMATCH',symbol=symbol,object_symbol=object_symbol or symbol,original_address=hex(target['value']),original_size=len(a),compiled_size=len(b))
    if relocate:
        result['relocations']=relocation_details
        result['relocation_count']=len(relocation_details)
        if data_checks:result['owned_data']=data_checks
    if a!=b:
        first=next((i for i,(x,y) in enumerate(zip(a,b)) if x!=y),min(len(a),len(b)))
        result['first_difference_offset']=hex(first)
    return (0 if exact else 1),result


def main():
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--original',type=Path,required=True)
    ap.add_argument('--object',type=Path,required=True)
    group=ap.add_mutually_exclusive_group(required=True)
    group.add_argument('--symbol',action='append',help='function name; repeat for multiple functions')
    group.add_argument('--all',action='store_true',help='check every defined function in the compiled ELF')
    ap.add_argument('--object-symbol',help='candidate name override; single --symbol only')
    ap.add_argument('--original-address',type=lambda x:int(x,0),help='original function address; single --symbol only')
    ap.add_argument('--address-map',type=Path,help='JSON object mapping function names to original addresses')
    ap.add_argument('--relocate',action='store_true',help='apply supported grounded MIPS REL/RELA relocations (code, owned data, COMMON) before comparison')
    ap.add_argument('--bindings',type=Path,help='JSON explicit symbols/sections/section_ranges relocation bindings; requires --relocate')
    ap.add_argument('--asm',type=Path,help="the object's assembly (compile.py --keep-asm): section_ranges ranges of named symbols keep the compiler's .align; requires --relocate")
    a=ap.parse_args()
    try:
        names=Elf(a.object).function_names() if a.all else a.symbol
        if not names:raise Invalid('no function symbols selected')
        if a.object_symbol and len(names)!=1:raise Invalid('--object-symbol requires exactly one function')
        if a.original_address is not None and (a.all or len(names)!=1):raise Invalid('--original-address requires single --symbol')
        addresses=json.loads(a.address_map.read_text()) if a.address_map else {}
        if not isinstance(addresses,dict):raise Invalid('address map must be a JSON object')
        addresses={k:(int(v,0) if isinstance(v,str) else v) for k,v in addresses.items()}
        if any(not isinstance(k,str) or type(v) is not int or not 0<=v<=0xffffffff for k,v in addresses.items()):raise Invalid('invalid address map entry')
        if a.bindings and not a.relocate:raise Invalid('--bindings requires --relocate')
        if a.asm and not a.relocate:raise Invalid('--asm requires --relocate')
        asm=None
        if a.asm:
            from mips_reloc import asm_alignments
            asm=asm_alignments(a.asm.read_text(errors='replace'))
        bindings=json.loads(a.bindings.read_text()) if a.bindings else None
        results=[];codes=[]
        for name in names:
            try:code,result=compare(a.original,a.object,name,a.object_symbol,a.original_address if a.original_address is not None else addresses.get(name),a.relocate,bindings,asm)
            except (ValueError,OSError,struct.error) as exc:code,result=2,dict(status='INVALID',symbol=name,error=str(exc))
            codes.append(code);results.append(result)
        code=max(codes)
        result=results[0] if len(results)==1 else dict(status=['MATCH','MISMATCH','INVALID'][code],matched=sum(c==0 for c in codes),total=len(codes),functions=results)
    except (ValueError,OSError,struct.error) as exc:code,result=2,dict(status='INVALID',error=str(exc))
    print(json.dumps(result,sort_keys=True))
    return code

if __name__=='__main__':sys.exit(main())
