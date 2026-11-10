#!/usr/bin/env python3
"""Fail-closed MIPS ELF32 REL relocation for function-byte comparisons.
No reference instruction bytes are read or used as patch values. Bindings derive
only from reference symbol/section addresses. Unsupported relocation kinds fail.
"""
import struct

class RelocationError(ValueError):
    pass

NAMES={0:'R_MIPS_NONE',2:'R_MIPS_32',4:'R_MIPS_26',5:'R_MIPS_HI16',6:'R_MIPS_LO16',7:'R_MIPS_GPREL16',8:'R_MIPS_LITERAL'}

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
        # Preserve fail-closed metadata checks for unrelated relocation tables.
        for pos in range(0,len(raw),stride):
            offset,info=struct.unpack_from('<II',raw,pos)
            if info>>8>=len(syms):raise RelocationError('relocation symbol index out of range')
            if offset>=obj.sections[sec[7]][5] and info&255:raise RelocationError('relocation offset beyond target section')
        if sec[7]!=candidate['section']:continue
        # Some EE assemblers emit an empty SHT_RELA alongside SHT_REL.
        # Its metadata was validated above; there are no addends to apply.
        if not raw:continue
        if sec[1]!=9:raise RelocationError('RELA relocations are not supported; requires MIPS REL')
        # MIPS REL pairs HI16 with the next same-symbol LO16 in relocation
        # table order, even when that LO16 lies in another function. GAS can
        # reorder relocation records across function extents. Keep only selected
        # HI rows pending; outside LO words provide addend context, never patches.
        table_pending={}
        section_data=obj.section_bytes(candidate['section'])
        for position,(offset,info) in enumerate(struct.iter_unpack('<II',raw)):
            typ=info&255;idx=info>>8
            if typ==0:continue
            intersects=offset+4>start and offset<end
            needs_lo=typ==6 and idx in table_pending
            if not intersects and not needs_lo:continue
            if offset%4 or offset+4>len(section_data):
                raise RelocationError('unaligned/out-of-bounds relocation addend context')
            if intersects and (offset<start or offset+4>end):
                raise RelocationError('unaligned/out-of-bounds function relocation')
            if idx>=len(syms):raise RelocationError('relocation symbol index out of range')
            if intersects:
                if typ not in NAMES:raise RelocationError('unsupported MIPS relocation type '+str(typ))
                symbol=syms[idx];value,source=resolver.resolve(symbol)
                row=dict(offset=offset-start,type=typ,symbol=symbol,value=value,binding=source,key=(sec[6],idx),table=i,position=position)
                rows.append(row)
                if typ==5:table_pending.setdefault(idx,[]).append(row)
            if needs_lo:
                low_word=struct.unpack_from('<I',section_data,offset)[0]
                for high in table_pending.pop(idx):
                    high['paired_low_word']=low_word
                    high['paired_low_section_offset']=offset
    if not rows:return bytes(data),[]
    # Patch selected bytes only. HI/LO pairing was grounded in full table order.
    occupied=set();details=[]
    for row in rows:
        off=row['offset'];typ=row['type'];S=row['value'];sym=row['symbol'];key=(row['table'],row['key'])
        if off in occupied:raise RelocationError('multiple relocations patch the same instruction')
        occupied.add(off)
        word=struct.unpack_from('<I',data,off)[0]
        P=u32(target['value']+off,'relocation place')
        if typ==5:
            if word>>26!=15:raise RelocationError('HI16 must patch a LUI instruction')
            if 'paired_low_word' not in row:
                raise RelocationError('unpaired HI16 relocation in relocation table')
            A=signed32(((word&0xffff)<<16)+signed16(row['paired_low_word']))
            V=u32(S+A,'R_MIPS_HI16 result')
            patched=(word&0xffff0000)|(((V+0x8000)>>16)&0xffff)
        elif typ==2:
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
        elif typ in (7,8):
            A=signed16(word)
            if typ==8:
                # Narrow literal support: ordinary GP-based floating loads from
                # local .lit4/.lit8 entries, with the binding verified against
                # the actual original literal data (never instruction bytes).
                if sym['bind']!=0 or not 0<sym['section']<len(obj.sections):
                    raise RelocationError('LITERAL requires a defined local literal symbol')
                # Legacy EE GAS biases local literal addends by its input GP
                # (observed 0x4000). GNU ld restores that input GP before
                # subtracting the output GP.
                A+=resolver.object_gp()
                literal_section=section_name(obj,sym['section'])
                width={'.lit4':4,'.lit8':8}.get(literal_section)
                if width is None:raise RelocationError('LITERAL symbol is not in .lit4/.lit8')
                opcode=word>>26
                if ((word>>21)&31)!=28 or opcode!=({4:0x31,8:0x35}[width]):
                    raise RelocationError('unsupported LITERAL load instruction')
                literal_offset=sym['value']+A
                literal_data=obj.section_bytes(sym['section'])
                if literal_offset<0 or literal_offset%width or literal_offset+width>len(literal_data):
                    raise RelocationError('LITERAL addend outside aligned object literal data')
                address=u32(S+A,'LITERAL address')
                targets=[(i,section) for i,section in enumerate(ref.sections)
                         if section_name(ref,i)==literal_section and section[2]&2
                         and section[3]<=address and address+width<=section[3]+section[5]]
                if len(targets)!=1:raise RelocationError('LITERAL binding outside original literal section')
                reference_index,reference_section=targets[0]
                reference_offset=address-reference_section[3]
                if literal_data[literal_offset:literal_offset+width]!=ref.section_bytes(reference_index)[reference_offset:reference_offset+width]:
                    raise RelocationError('LITERAL bytes differ from bound original data')
            if typ==7 and sym['section']!=0 and sym['bind']==0:
                input_gp=resolver.object_gp()
                if input_gp:raise RelocationError('nonzero input GP for local GPREL16 is not yet supported')
            V=S+A-resolver.gp()
            if not -0x8000<=V<=0x7fff:raise RelocationError(NAMES[typ]+' result outside signed 16-bit range')
            patched=(word&0xffff0000)|(V&0xffff)
        else:raise RelocationError('unsupported relocation')
        struct.pack_into('<I',data,off,patched)
        details.append(dict(offset=hex(off),type=NAMES[typ],symbol=sym['name'],binding=row['binding'],symbol_address=hex(S),addend=A,resolved=hex(V)))
    return bytes(data),sorted(details,key=lambda x:int(x['offset'],16))
