#!/usr/bin/env python3
"""Fail-closed MIPS ELF32 REL relocation for function-byte comparisons.
No reference instruction bytes are read or used as patch values. Bindings derive
only from reference symbol/section addresses. Unsupported relocation kinds fail.
"""
import struct

class RelocationError(ValueError):
    pass

NAMES={0:'R_MIPS_NONE',2:'R_MIPS_32',4:'R_MIPS_26',5:'R_MIPS_HI16',6:'R_MIPS_LO16',7:'R_MIPS_GPREL16'}

def number(value):
    if isinstance(value,str):value=int(value,0)
    if type(value) is not int:raise RelocationError('binding number must be an integer')
    return value

def u32(value,label):
    if not 0<=value<=0xffffffff:raise RelocationError(label+' overflows 32-bit address range')
    return value

def signed16(value):
    value &= 0xffff
    return value-0x10000 if value&0x8000 else value

def signed32(value):
    value &= 0xffffffff
    return value-0x100000000 if value&0x80000000 else value

def symbol_table(elf,index):
    if not 0<=index<len(elf.sections):raise RelocationError('invalid symbol-table index')
    section=elf.sections[index]
    if section[1] not in (2,11) or section[9]!=16 or section[5]%16:
        raise RelocationError('invalid relocation symbol table')
    if not 0<=section[6]<len(elf.sections) or elf.sections[section[6]][1]!=3:
        raise RelocationError('invalid symbol string table')
    strings=elf.section_bytes(section[6]); raw=elf.section_bytes(index); result=[]
    for no,value,size,info,other,shndx in struct.iter_unpack('<IIIBBH',raw):
        if no>=len(strings):raise RelocationError('symbol name beyond string table')
        end=strings.find(b'\0',no)
        if end<0:raise RelocationError('unterminated symbol name')
        name=strings[no:end].decode('utf-8',errors='strict')
        result.append(dict(name=name,value=value,size=size,type=info&15,bind=info>>4,section=shndx))
    return result

def section_name(elf,index):
    if not 0<=elf.shstr<len(elf.sections):raise RelocationError('invalid section-name table')
    strings=elf.section_bytes(elf.shstr)
    offset=elf.sections[index][0]
    if offset>=len(strings):raise RelocationError('section name beyond string table')
    end=strings.find(b'\0',offset)
    if end<0:raise RelocationError('unterminated section name')
    return strings[offset:end].decode('utf-8',errors='strict')

def all_symbols(elf):
    return [s for i,sec in enumerate(elf.sections) if sec[1] in (2,11) for s in symbol_table(elf,i)]

def reference_value(ref,symbols,name=None,address=None):
    if address is not None:address=u32(number(address),'binding address')
    matches=[s for s in symbols if s['section'] and s['section']!=0xfff2 and
             (name is None or s['name']==name) and (address is None or s['value']==address)]
    if not matches:raise RelocationError('unbound reference symbol/address: '+str(name or address))
    values={s['value'] for s in matches}
    if len(values)!=1:raise RelocationError('ambiguous reference symbol: '+str(name))
    return next(iter(values))

class Resolver:
    def __init__(self,ref,obj,target,candidate,object_name,bindings):
        self.ref=ref;self.obj=obj;self.target=target;self.candidate=candidate;self.object_name=object_name
        self.symbols=all_symbols(ref)
        self.bindings=bindings or {}
        if not isinstance(self.bindings,dict) or set(self.bindings)-{'symbols','sections'}:
            raise RelocationError('bindings require only symbols and sections objects')
        for key in ('symbols','sections'):
            if not isinstance(self.bindings.get(key,{}),dict):raise RelocationError(key+' bindings must be an object')

    def explicit(self,item):
        if isinstance(item,str):return reference_value(self.ref,self.symbols,name=item)
        if not isinstance(item,dict):raise RelocationError('binding must name an observed reference symbol')
        if set(item)-{'symbol','address','section','offset'}:raise RelocationError('unknown binding field')
        if 'section' in item:
            if 'symbol' in item or 'address' in item:raise RelocationError('section and symbol bindings cannot be mixed')
            matches=[s for i,s in enumerate(self.ref.sections) if section_name(self.ref,i)==item['section']]
            if len(matches)!=1:raise RelocationError('ambiguous or missing reference section')
            sec=matches[0];offset=number(item.get('offset',0))
            if not sec[2]&2 or not 0<=offset<sec[5]:raise RelocationError('section binding outside allocated reference section')
            return u32(sec[3]+offset,'section binding')
        if not ('symbol' in item or 'address' in item) or 'offset' in item:
            raise RelocationError('symbol binding needs symbol/address, without implicit offset')
        return reference_value(self.ref,self.symbols,item.get('symbol'),item.get('address'))

    def resolve(self,sym):
        name=sym['name'];mapped=self.bindings.get('symbols',{})
        if name and name in mapped:return self.explicit(mapped[name]),'explicit_symbol:'+name
        if name==self.object_name and sym['type']==2 and sym['section']==self.candidate['section'] and sym['value']==self.candidate['offset']:
            return self.target['value'],'selected_function'
        if sym['type']==3 or not name:
            if not 0<sym['section']<len(self.obj.sections):raise RelocationError('unnamed/special relocation symbol unsupported')
            section=section_name(self.obj,sym['section'])
            maps=self.bindings.get('sections',{})
            if section not in maps:raise RelocationError('local section requires explicit binding: '+section)
            return u32(self.explicit(maps[section])+sym['value'],'section symbol binding'),'explicit_section:'+section
        if sym['section']==0xfff2:raise RelocationError('COMMON symbol unsupported: '+name)
        if sym['section']==0xfff1:
            # Absolute constants must still be grounded against the original ELF.
            return reference_value(self.ref,self.symbols,name,sym['value']),'observed_absolute:'+name
        return reference_value(self.ref,self.symbols,name=name),'reference_symbol:'+name

    def gp(self):
        return reference_value(self.ref,self.symbols,name='_gp')

    def object_gp(self):
        records=[self.obj.section_bytes(i) for i,s in enumerate(self.obj.sections) if s[1]==0x70000006]
        if len(records)!=1 or len(records[0])!=24:raise RelocationError('local GPREL16 needs one valid object .reginfo')
        return struct.unpack_from('<I',records[0],20)[0]


def relocate_function(ref,obj,target,candidate,object_name,bindings=None):
    if obj.typ!=1:raise RelocationError('--relocate requires a relocatable ET_REL object')
    resolver=Resolver(ref,obj,target,candidate,object_name,bindings)
    start=candidate['offset'];end=start+candidate['size'];data=bytearray(candidate['data'])
    rows=[];symbol_tables={}
    for i,sec in enumerate(obj.sections):
        if sec[1] not in (4,9):continue
        if not 0<sec[7]<len(obj.sections):raise RelocationError('invalid relocation target section (sh_info)')
        stride=8 if sec[1]==9 else 12
        if sec[9]!=stride or sec[5]%stride:raise RelocationError('invalid relocation entry size')
        syms=symbol_tables.setdefault(sec[6],symbol_table(obj,sec[6]))
        raw=obj.section_bytes(i)
        # Validate metadata even for unrelated function/data relocation tables.
        for pos in range(0,len(raw),stride):
            offset,info=struct.unpack_from('<II',raw,pos)
            if info>>8>=len(syms):raise RelocationError('relocation symbol index out of range')
            if offset>=obj.sections[sec[7]][5] and info&255:raise RelocationError('relocation offset beyond target section')
        if sec[7]!=candidate['section']:continue
        if sec[1]!=9:raise RelocationError('RELA relocations are not supported; requires MIPS REL')
        for position,(offset,info) in enumerate(struct.iter_unpack('<II',raw)):
            typ=info&255;idx=info>>8
            if typ==0:continue
            # Any relocation whose four-byte patch crosses the function boundary
            # is rejected, even when its start lies just before the function.
            if offset+4<=start or offset>=end:continue
            if offset<start or offset+4>end or offset%4:raise RelocationError('unaligned/out-of-bounds function relocation')
            if typ not in NAMES:raise RelocationError('unsupported MIPS relocation type '+str(typ))
            if idx>=len(syms):raise RelocationError('relocation symbol index out of range')
            symbol=syms[idx];value,source=resolver.resolve(symbol)
            rows.append(dict(offset=offset-start,type=typ,symbol=symbol,value=value,binding=source,key=(sec[6],idx),table=i,position=position))
    if not rows:return bytes(data),[]
    # Keep ELF relocation order. HI16 may appear in batches sharing a later LO16.
    occupied=set();pending={};details=[]
    for row in rows:
        off=row['offset'];typ=row['type'];S=row['value'];sym=row['symbol'];key=(row['table'],row['key'])
        if off in occupied:raise RelocationError('multiple relocations patch the same instruction')
        occupied.add(off)
        word=struct.unpack_from('<I',data,off)[0]
        P=u32(target['value']+off,'relocation place')
        if typ==5:
            if word>>26!=15:raise RelocationError('HI16 must patch a LUI instruction')
            pending.setdefault(key,[]).append((row,word))
            continue
        if typ==2:
            A=signed32(word);V=u32(S+A,'R_MIPS_32 result');patched=V
        elif typ==4:
            if word>>26 not in (2,3):raise RelocationError('R_MIPS_26 must patch J or JAL')
            A=(word&0x03ffffff)<<2;V=u32(S+A,'R_MIPS_26 result')
            if V&3:raise RelocationError('R_MIPS_26 target is not word aligned')
            if (V&0xf0000000)!=((P+4)&0xf0000000):raise RelocationError('R_MIPS_26 target outside jump region')
            patched=(word&0xfc000000)|((V>>2)&0x03ffffff)
        elif typ==6:
            # LO16 has no independent overflow: its signed encoded addend is
            # completed by HI16 when paired, and only the low bits are written.
            A=signed16(word);V=(S+A)&0xffffffff;patched=(word&0xffff0000)|(V&0xffff)
            for hi,hiword in pending.pop(key,[]):
                fullA=signed32(((hiword&0xffff)<<16)+A)
                fullV=u32(S+fullA,'R_MIPS_HI16 result')
                hi_patch=(hiword&0xffff0000)|(((fullV+0x8000)>>16)&0xffff)
                struct.pack_into('<I',data,hi['offset'],hi_patch)
                details.append(dict(offset=hex(hi['offset']),type=NAMES[5],symbol=sym['name'],binding=hi['binding'],symbol_address=hex(S),addend=fullA,resolved=hex(fullV)))
        elif typ==7:
            A=signed16(word)
            if sym['section']!=0 and sym['bind']==0:
                input_gp=resolver.object_gp()
                if input_gp:raise RelocationError('nonzero input GP for local GPREL16 is not yet supported')
            V=S+A-resolver.gp()
            if not -0x8000<=V<=0x7fff:raise RelocationError('GPREL16 result outside signed 16-bit range')
            patched=(word&0xffff0000)|(V&0xffff)
        else:raise RelocationError('unsupported relocation')
        struct.pack_into('<I',data,off,patched)
        details.append(dict(offset=hex(off),type=NAMES[typ],symbol=sym['name'],binding=row['binding'],symbol_address=hex(S),addend=A,resolved=hex(V)))
    if pending:raise RelocationError('unpaired HI16 relocation within compared function')
    return bytes(data),sorted(details,key=lambda x:int(x['offset'],16))
