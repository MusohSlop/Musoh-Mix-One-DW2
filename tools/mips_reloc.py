#!/usr/bin/env python3
"""Fail-closed MIPS ELF32 REL/RELA relocation for function-byte comparisons.
No reference instruction bytes are read or used as patch values. Bindings derive
only from reference symbol/section addresses. Unsupported relocation kinds fail.

RELA tables use the same formulas with the explicit addend; their in-place
fields must be zero and a section may not mix nonempty REL and RELA tables.
GP-relative relocations against local symbols add the object's input GP
(.reginfo ri_gp_value), as GNU ld does for previously-relocated locals.
A local data section without an explicit section binding takes its address from
the symbols it defines: each named symbol must bind (explicit symbol binding,
global name, or - for a file-local static - the unique same-named static of the
selected function's original file in the original ELF's .mdebug, cross-checked
against the ELF symbol table), and all must agree on one section base.
A COMMON symbol binds to the unique same-named original object of its size,
inside one zero-initialized (NOBITS) data section (Resolver.common).
A data word pointing into this object's code binds through the object function
containing it (Resolver.code_target): V = orig(F) + (S + A - F.st_value).
A section bound by "section_ranges" is split into whole-object ranges, each with
its own original address: a target D = S + A in range R gives
V = R.address + (D - R.offset); see section_ranges() for the validity rules.
With the unit's assembly (compile.py --keep-asm; check.py --asm), a range that
starts at a named symbol and whose every relocation target lies inside a named
symbol keeps the alignment the compiler gave those symbols (.align before their
labels) instead of the whole section's (asm_alignments, range_alignment).
"""
import hashlib
import re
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

# Candidate data section -> ECOFF storage class of its original statics.
STATIC_CLASSES={'.sdata':'sdata','.sbss':'sbss','.data':'data','.bss':'bss','.rodata':'rdata'}
_MDEBUG_CACHE={}

def original_files(ref):
    """Decoded .mdebug file descriptors of the original ELF (cached by content)."""
    cached=getattr(ref,'_mdebug_files',None)
    if cached is not None:return cached
    key=hashlib.sha256(ref.data).digest()
    if key not in _MDEBUG_CACHE:
        try:
            from mdebug import decode
            _MDEBUG_CACHE[key]=decode(ref.data)
        except (SystemExit,ImportError,ValueError,IndexError,struct.error) as exc:
            raise RelocationError('original .mdebug static data unavailable: '+str(exc))
    ref._mdebug_files=_MDEBUG_CACHE[key]
    return ref._mdebug_files

# Assembler section directives -> object section names (EE gas maps .rdata to .rodata).
ASM_SECTIONS={'.text':'.text','.data':'.data','.rdata':'.rodata','.sdata':'.sdata','.bss':'.bss','.sbss':'.sbss',
              '.lit4':'.lit4','.lit8':'.lit8'}
# Directives that emit bytes: they end the run of alignment directives in front of a label.
ASM_DATA={'.ascii','.asciiz','.string','.byte','.half','.hword','.short','.2byte','.word','.int','.long','.4byte',
          '.dword','.quad','.8byte','.float','.single','.double','.space','.skip','.zero','.gpword','.fill'}
ASM_LABEL=re.compile(r'^\s*([A-Za-z_.$][\w.$]*):')
ASM_DIRECTIVE=re.compile(r'^\s*(\.[A-Za-z_][\w.]*)(?![\w.])\s*(.*)$')

def asm_alignments(text):
    """{object section name: {label: alignment in bytes}} from compiler assembly.

    A label's alignment is the largest .align (2^n), .p2align (2^n) or .balign (n)
    since the previous data directive of its section (1 when there is none)."""
    out={};current=None;previous=None;pending={}
    for line in text.splitlines():
        line=line.split('#',1)[0]
        while True:
            m=ASM_LABEL.match(line)
            if not m:break
            if current is not None:
                out.setdefault(current,{})[m.group(1)]=max(1,pending.get(current,1))
            line=line[m.end():]
        m=ASM_DIRECTIVE.match(line)
        if not m:
            if line.strip() and current is not None:pending[current]=1   # an instruction emits bytes
            continue
        d,arg=m.group(1),m.group(2).strip()
        if d in ASM_SECTIONS or d=='.section':
            name=ASM_SECTIONS.get(d) or arg.split(',')[0].strip().strip('"')
            previous,current=current,ASM_SECTIONS.get(name,name)
        elif d=='.previous':
            previous,current=current,previous
        elif d in ('.align','.p2align','.balign') and current is not None:
            try:n=int(arg.split(',')[0],0)
            except ValueError:continue
            a=n if d=='.balign' else 1<<n
            pending[current]=max(pending.get(current,1),a)
        elif d in ASM_DATA and current is not None:
            pending[current]=1
    return out

class Resolver:
    def __init__(self,ref,obj,target,candidate,object_name,bindings,asm=None):
        self.ref=ref;self.obj=obj;self.target=target;self.candidate=candidate;self.object_name=object_name
        # asm: None, the unit's assembly text, or asm_alignments() of it (parsed once by check.compare).
        self.asm=asm_alignments(asm) if isinstance(asm,str) else asm
        self.symbols=all_symbols(ref)
        self.bindings=bindings or {}
        if not isinstance(self.bindings,dict) or set(self.bindings)-{'symbols','sections','section_ranges'}:
            raise RelocationError('bindings require only symbols, sections and section_ranges objects')
        for key in ('symbols','sections','section_ranges'):
            if not isinstance(self.bindings.get(key,{}),dict):raise RelocationError(key+' bindings must be an object')
        self.ranges=section_ranges(self)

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

    def ranged(self,sym):
        """True when sym is defined in a section bound by section_ranges."""
        return sym['section'] in self.ranges

    def resolve_at(self,sym,addend):
        """Base S with V = S + addend: the range of the target for a ranged section, else resolve()."""
        if not self.ranged(sym):return self.resolve(sym)
        return range_base(self,sym,sym['value']+addend)

    def resolve(self,sym):
        if self.ranged(sym):
            raise RelocationError('symbol in a section_ranges section needs its target offset: '+(sym['name'] or section_name(self.obj,sym['section'])))
        name=sym['name'];mapped=self.bindings.get('symbols',{})
        if name and name in mapped:return self.explicit(mapped[name]),'explicit_symbol:'+name
        if name==self.object_name and sym['type']==2 and sym['section']==self.candidate['section'] and sym['value']==self.candidate['offset']:
            return self.target['value'],'selected_function'
        if sym['type']==3 or not name:
            if not 0<sym['section']<len(self.obj.sections):raise RelocationError('unnamed/special relocation symbol unsupported')
            section=section_name(self.obj,sym['section'])
            maps=self.bindings.get('sections',{})
            if section not in maps:
                base,source=self.derived_section(sym['section'])
                return u32(base+sym['value'],'section symbol binding'),source
            return u32(self.explicit(maps[section])+sym['value'],'section symbol binding'),'explicit_section:'+section
        if sym['section']==0xfff2:return self.common(sym)
        if sym['section']==0xfff1:
            # Absolute constants must still be grounded against the original ELF.
            return reference_value(self.ref,self.symbols,name,sym['value']),'observed_absolute:'+name
        try:
            return reference_value(self.ref,self.symbols,name=name),'reference_symbol:'+name
        except RelocationError:
            # A file-local static has no unique global name; ground its whole
            # object section instead. Anything else keeps the original error.
            if sym['bind']!=0 or not 0<sym['section']<len(self.obj.sections):raise
            try:base,source=self.derived_section(sym['section'])
            except RelocationError:pass
            else:return u32(base+sym['value'],'local symbol binding'),source
            raise

    def common(self,sym):
        """Original address of a COMMON (SHN_COMMON) symbol, by name.

        st_size of a COMMON symbol is its size; the linker allocates it in
        zero-initialized memory. The unique same-named original symbol must be
        an object of that size wholly inside one allocated, writable,
        non-executable NOBITS section (.bss/.sbss). st_value (the requested
        alignment) is not checked: the original linker placed 16-requesting
        type_info commons (__ti9bad_alloc at 0x474848) on 8-byte boundaries.
        Only the address is taken; a COMMON symbol has no bytes to compare.
        """
        name=sym['name']
        if not name:raise RelocationError('unnamed COMMON symbol unsupported')
        try:address=reference_value(self.ref,self.symbols,name=name)
        except RelocationError as exc:raise RelocationError('COMMON symbol unsupported: %s (%s)'%(name,exc))
        hosts=[r for r in self.symbols if r['name']==name and r['value']==address and r['type'] in (0,1)
               and 0<r['section']<len(self.ref.sections)]
        if not hosts:raise RelocationError('COMMON symbol %s: original is not a data object'%name)
        if not sym['size'] or not any(r['size']==sym['size'] for r in hosts):
            raise RelocationError('COMMON symbol %s: original size differs'%name)
        homes=[i for i,r in enumerate(self.ref.sections) if r[1]==8 and r[2]&3==3 and not r[2]&4
               and r[3]<=address and address+sym['size']<=r[3]+r[5]]
        if len(homes)!=1:raise RelocationError('COMMON symbol %s: original not in one zero-initialized data section'%name)
        return address,'common_symbol:%s@%s'%(name,section_name(self.ref,homes[0]))

    def code_target(self,sym,addend):
        """Original address of a data word that points into this object's code.

        D = st_value + A is an offset in object code section X. Inside the
        selected function: V = T + (D - start), T its original address. Else D
        must lie in exactly one sized FUNC extent F of X (aliases allowed);
        a named FUNC relocation symbol must itself contain D. F resolves like a
        code relocation symbol (explicit symbol binding, else unique original
        name), its original must be a FUNC of more than D - F.value bytes in
        executable memory, and V = orig(F) + (D - F.value).
        """
        index=sym['section'];destination=sym['value']+addend
        start=self.candidate['offset'];end=start+self.candidate['size']
        if index==self.candidate['section'] and start<=destination<end:
            return u32(self.target['value']+destination-start,'owned-data code target'),'selected_function'
        if sym['type']==2 and sym['name'] and not sym['value']<=destination<sym['value']+sym['size']:
            raise RelocationError('owned-data code target outside selected function and outside its symbol '+sym['name'])
        funcs=[s for s in self.object_symbols() if s['section']==index and s['type']==2 and s['name']
               and s['size'] and s['value']<=destination<s['value']+s['size']]
        if not funcs:
            raise RelocationError('owned-data code target outside selected function and every sized object function')
        if len({(s['value'],s['size']) for s in funcs})!=1:
            raise RelocationError('owned-data code target in overlapping object functions')
        delta=destination-funcs[0]['value'];addresses=set();sources=[]
        for s in funcs:
            try:address,source=self.resolve(s)
            except RelocationError as exc:
                raise RelocationError('owned-data code target %s+0x%x unbound: %s'%(s['name'],delta,exc))
            if not any(r['value']==address and r['type']==2 and r['size']>delta
                       and 0<r['section']<len(self.ref.sections) and self.ref.sections[r['section']][2]&6==6
                       for r in self.symbols):
                raise RelocationError('owned-data code target %s+0x%x: bound address is not an original function that long'%(s['name'],delta))
            addresses.add(address);sources.append(source)
        if len(addresses)!=1:raise RelocationError('owned-data code target aliases bind to different original functions')
        return u32(addresses.pop()+delta,'owned-data code target'),'object_function:%s+0x%x(%s)'%(funcs[0]['name'],delta,sources[0])

    def object_symbols(self):
        if not hasattr(self,'_object_symbols'):self._object_symbols=all_symbols(self.obj)
        return self._object_symbols

    def derived_section(self,index):
        """Original base of a local object data section from the symbols it defines."""
        cache=self.__dict__.setdefault('_derived',{})
        if index in cache:return cache[index]
        section=section_name(self.obj,index);sec=self.obj.sections[index]
        named=[s for s in self.object_symbols() if s['section']==index and s['name'] and s['type'] in (0,1)]
        if sec[2]&4 or not sec[2]&2 or sec[1] not in (1,8) or not named:
            raise RelocationError('local section requires explicit binding: '+section)
        bases=set()
        for s in named:
            try:address=self.bind_defined(s,section)
            except RelocationError as exc:
                raise RelocationError('local section requires explicit binding: %s (%s: %s)'%(section,s['name'],exc))
            bases.add(address-s['value'])
        if len(bases)!=1:raise RelocationError('inconsistent derived binding for local section '+section)
        base=u32(bases.pop(),'derived section base')
        hosts=[i for i,r in enumerate(self.ref.sections) if r[2]&2 and not r[2]&4 and r[1] in (1,8)
               and section_name(self.ref,i)==section and r[3]<=base and base+sec[5]<=r[3]+r[5]]
        if len(hosts)!=1:raise RelocationError('derived local section %s outside original %s'%(section,section))
        cache[index]=(base,'derived_section:'+section)
        return cache[index]

    def bind_defined(self,sym,section):
        """Original address of a named symbol defined in a candidate data section."""
        name=sym['name'];mapped=self.bindings.get('symbols',{})
        if name in mapped:address=self.explicit(mapped[name])
        elif sym['bind']!=0:address=reference_value(self.ref,self.symbols,name=name)
        else:address=self.original_static(sym,section)
        # The bound address must start an original object of the same section
        # and, when the candidate states a size, of the same size.
        hosts=[r for r in self.symbols if r['value']==address and r['type'] in (0,1) and r['name']
               and 0<r['section']<len(self.ref.sections) and section_name(self.ref,r['section'])==section]
        if not hosts:raise RelocationError('bound address is not an original %s symbol'%section)
        if sym['size'] and not any(r['size']==sym['size'] for r in hosts):
            raise RelocationError('bound original symbol size differs')
        return address

    def original_static(self,sym,section):
        """Unique static of the selected function's original file (.mdebug)."""
        cls=STATIC_CLASSES.get(section)
        if cls is None:raise RelocationError('local static in unsupported section '+section)
        files=[f for f in original_files(self.ref) if any(p['address']==self.target['value'] for p in f['procs'])]
        if len(files)!=1:raise RelocationError('selected function has no unique original file in .mdebug')
        name=sym['name'];m=re.fullmatch(r'(.+)\.([0-9]+)',name)
        pattern=re.escape(m.group(1))+r'\.[0-9]+' if m else re.escape(name)
        found={(d['name'],d['address'],d['class']) for d in files[0]['data'] if re.fullmatch(pattern,d['name'])}
        if len(found)!=1:raise RelocationError(('ambiguous' if found else 'no')+' original file static for '+name)
        original,address,storage=found.pop()
        if storage!=cls:raise RelocationError('original static %s is %s, candidate is %s'%(original,storage,section))
        if not any(r['name']==original and r['value']==address and r['bind']==0 for r in self.symbols):
            raise RelocationError('original static %s not in ELF symbol table'%original)
        return address

    def gp(self):
        return reference_value(self.ref,self.symbols,name='_gp')

    def object_gp(self):
        records=[self.obj.section_bytes(i) for i,s in enumerate(self.obj.sections) if s[1]==0x70000006]
        if len(records)!=1 or len(records[0])!=24:raise RelocationError('local GPREL16 needs one valid object .reginfo')
        return struct.unpack_from('<I',records[0],20)[0]



# ---------------------------------------------------------------- section_ranges
# A unit's object has one section per kind, so a single section binding places
# all of its literals contiguously. "section_ranges" maps disjoint sub-ranges of
# one object section to original addresses instead:
#   {"section_ranges": {".sdata": [{"offset": 0, "size": 8, "address": "0x3bc350"}, ...]}}
# A reference whose target D (offset in the object section) lies in range R
# resolves to R.address + (D - R.offset); data_verify compares every range's
# bytes with the original at R.address. Ranges must cover whole objects; see
# section_ranges() for the rules and status/checker_extension3.md for the proof.

# Load/store opcodes (R5900) that address memory through %lo/%gp_rel, with the
# number of bytes they access. lwl/lwr/ldl/ldr (partial words) are left out.
ACCESS_WIDTHS={0x20:1,0x24:1,0x28:1,0x21:2,0x25:2,0x29:2,0x23:4,0x27:4,0x2b:4,0x31:4,0x39:4,
               0x37:8,0x3f:8,0x35:8,0x3d:8,0x1e:16,0x1f:16,0x36:16,0x3e:16}
# addiu/daddiu %lo/%gp_rel form an address (the pointer escapes).
ADDRESS_OPCODES={9,25}

def section_references(resolver,index):
    """Every relocation target into object section `index`, from every allocated section.

    Returns dicts {target, kind, width, place}: target D = st_value + A is an
    offset in the section, with the full addend A of the formula the relocation
    uses (REL HI16: AHL from its paired LO16, in relocation table order as
    relocate_function pairs it; local GPREL16/LITERAL: + the object's input GP).
    kind is 'address' when the pointer escapes (R_MIPS_32 data word, addiu or
    daddiu), 'access' for a load/store of `width` bytes, 'hi' for a LUI.
    """
    obj=resolver.obj;refs=[]
    for t,sec in enumerate(obj.sections):
        if sec[1] not in (4,9):continue
        if not 0<sec[7]<len(obj.sections):raise RelocationError('invalid relocation target section (sh_info)')
        place_section=obj.sections[sec[7]]
        if not place_section[2]&2:continue
        stride=8 if sec[1]==9 else 12
        if sec[9]!=stride or sec[5]%stride:raise RelocationError('invalid relocation entry size')
        syms=symbol_table(obj,sec[6]);raw=obj.section_bytes(t);rela=sec[1]==4
        entries=(list(struct.iter_unpack('<IIi',raw)) if rela else
                 [(offset,info,None) for offset,info in struct.iter_unpack('<II',raw)])
        place=None
        for position,(offset,info,addend) in enumerate(entries):
            typ=info&255;idx=info>>8
            if not typ:continue
            if idx>=len(syms):raise RelocationError('relocation symbol index out of range')
            sym=syms[idx]
            if sym['section']!=index:continue
            where='%s+0x%x'%(section_name(obj,sec[7]),offset)
            if place is None:
                if place_section[1]==8:raise RelocationError('relocation in NOBITS section')
                place=obj.section_bytes(sec[7])
            if offset%4 or offset+4>len(place):
                raise RelocationError('unaligned/out-of-bounds relocation into section_ranges section at '+where)
            word=struct.unpack_from('<I',place,offset)[0]
            op=word>>26
            if typ==2:
                A=addend if rela else signed32(word);kind,width='address',None
            elif typ==5:
                if word>>26!=15:raise RelocationError('HI16 must patch a LUI instruction at '+where)
                if rela:A=addend
                else:
                    low=next((o for o,i,a in entries[position+1:] if i&255==6 and i>>8==idx),None)
                    if low is None:raise RelocationError('unpaired HI16 into section_ranges section at '+where)
                    if low%4 or low+4>len(place):raise RelocationError('unaligned/out-of-bounds LO16 pair at '+where)
                    # The LO16 alone must name the same target (in-place high half 0).
                    if word&0xffff:raise RelocationError('HI16 into section_ranges section with a nonzero high addend at '+where)
                    A=signed32(((word&0xffff)<<16)+signed16(struct.unpack_from('<I',place,low)[0]))
                kind,width='hi',None
            elif typ in (6,7,8):
                A=addend if rela else signed16(word)
                if typ==8 and (sym['bind']!=0 or not sym['section']):
                    raise RelocationError('LITERAL requires a defined local literal symbol')
                if typ in (7,8) and sym['bind']==0:A+=resolver.object_gp()
                if op in ADDRESS_OPCODES:kind,width='address',None
                elif op in ACCESS_WIDTHS:kind,width='access',ACCESS_WIDTHS[op]
                else:raise RelocationError('unsupported instruction for a section_ranges reference at '+where)
            else:
                raise RelocationError('unsupported relocation %s into section_ranges section at %s'%(NAMES.get(typ,typ),where))
            refs.append(dict(target=sym['value']+A,kind=kind,width=width,place=where,type=typ,rela=rela,symbol=sym))
    # A REL LO16 carries only the low 16 bits of its addend; its target is exact
    # only when every in-section offset is a nonnegative signed 16-bit value.
    if obj.sections[index][5]>0x8000 and any(r['type']==6 and not r['rela'] for r in refs):
        raise RelocationError('section_ranges section larger than 0x8000 bytes with REL LO16 references')
    return refs

def section_ranges(resolver):
    """Validate the bindings' section_ranges; returns {object section index: [range]}.

    Per object section X (allocated, non-executable, unique name, not also in
    "sections"), each range {offset, size, address} must satisfy:
      * 0 <= offset, 0 < size, offset + size <= sh_size; ranges are disjoint;
      * address = offset (mod A), so every object keeps its alignment: A is
        sh_addralign, or with the assembly (Resolver.asm) the largest alignment
        the compiler gave the named symbols in a range that starts at a named
        symbol and whose relocation targets all lie inside named symbols
        (range_alignment);
      * [address, address + size) lies in one allocated, non-executable original
        section of the same name, and no two ranges share original bytes;
      * offset and offset + size are boundaries: 0, sh_size, a named symbol's
        start or end, or a relocation target into X (whole object, any section);
      * no sized named symbol of X straddles a range edge;
      * every relocation target into X lies in a range, and a load/store's
        accessed bytes lie in the same range as its target;
      * at each edge where the mapping is discontinuous (adjacent ranges that are
        not also adjacent in the original, or a range next to unbound bytes), an
        object can not continue: the edge is 0/sh_size or a named symbol boundary;
        or the target of an escaping reference (addiu/daddiu/R_MIPS_32), word
        aligned (min(4, sh_addralign)); or only load/store targets lie between
        it and the nearest preceding such point, which is itself not escaping.
    """
    spec=resolver.bindings.get('section_ranges',{})
    obj=resolver.obj;ref=resolver.ref;result={}
    for name,items in sorted(spec.items()):
        label='section_ranges '+name+': '
        if name in resolver.bindings.get('sections',{}):raise RelocationError(label+'also bound by sections')
        indices=[i for i in range(len(obj.sections)) if section_name(obj,i)==name]
        if len(indices)!=1:raise RelocationError(label+'no unique object section of that name')
        index=indices[0];sec=obj.sections[index]
        if sec[1] not in (1,8) or not sec[2]&2 or sec[2]&4:
            raise RelocationError(label+'requires an allocated non-executable data section')
        size=sec[5];align=max(1,sec[8])
        if not isinstance(items,list) or not items:raise RelocationError(label+'must be a nonempty list')
        ranges=[]
        named=[s for s in resolver.object_symbols() if s['section']==index and s['name'] and s['type'] in (0,1)]
        refs=section_references(resolver,index)
        for item in items:
            if not isinstance(item,dict) or set(item)!={'offset','size','address'}:
                raise RelocationError(label+'each range needs exactly offset, size and address')
            offset=number(item['offset']);length=number(item['size']);address=u32(number(item['address']),'range address')
            if offset<0 or length<=0 or offset+length>size:raise RelocationError(label+'range 0x%x+0x%x outside the 0x%x-byte section'%(offset,length,size))
            u32(address+length-1,'range end')
            A,source=range_alignment(resolver,name,align,named,refs,offset,offset+length)
            if (address-offset)%A:
                raise RelocationError(label+'range 0x%x at 0x%x breaks the %s alignment %d'%(offset,address,source,A))
            hosts=[i for i,r in enumerate(ref.sections) if r[1] in (1,8) and r[2]&2 and not r[2]&4
                   and section_name(ref,i)==name and r[3]<=address and address+length<=r[3]+r[5]]
            if len(hosts)!=1:raise RelocationError(label+'range 0x%x at 0x%x outside original %s'%(offset,address,name))
            ranges.append(dict(offset=offset,size=length,end=offset+length,address=address))
        ranges.sort(key=lambda r:r['offset'])
        for a,b in zip(ranges,ranges[1:]):
            if b['offset']<a['end']:raise RelocationError(label+'overlapping ranges at 0x%x'%b['offset'])
        spans=sorted((r['address'],r['address']+r['size']) for r in ranges)
        for a,b in zip(spans,spans[1:]):
            if b[0]<a[1]:raise RelocationError(label+'two ranges bound to overlapping original bytes at 0x%x'%b[0])
        strong={0,size}
        for s in named:
            strong.add(s['value'])
            if s['size']:strong.add(s['value']+s['size'])
        escaping={r['target'] for r in refs if r['kind']=='address'}
        boundaries=strong|{r['target'] for r in refs}
        for r in ranges:
            for edge in (r['offset'],r['end']):
                if edge not in boundaries:
                    raise RelocationError(label+'range edge 0x%x is not an object boundary (symbol or relocation target)'%edge)
        for s in named:
            for r in ranges:
                for edge in (r['offset'],r['end']):
                    if s['value']<edge<s['value']+s['size']:
                        raise RelocationError(label+'range edge 0x%x splits symbol %s'%(edge,s['name']))
        for x in refs:
            D=x['target']
            if not 0<=D<size:raise RelocationError(label+'reference at %s targets 0x%x outside the section'%(x['place'],D))
            home=[r for r in ranges if r['offset']<=D<r['end']]
            if not home:raise RelocationError(label+'reference at %s targets unbound offset 0x%x'%(x['place'],D))
            if x['width'] and D+x['width']>home[0]['end']:
                raise RelocationError(label+'%d-byte access at %s crosses the end of range 0x%x'%(x['width'],x['place'],home[0]['offset']))
        # Discontinuity edges: merge ranges contiguous in both address spaces.
        edges=set();run=None
        for r in ranges:
            if run and run['end']==r['offset'] and run['address']+(run['end']-run['offset'])==r['address']:
                run['end']=r['end'];continue
            if run:edges|={run['offset'],run['end']}
            run=dict(r)
        edges|={run['offset'],run['end']}
        points=sorted(strong|escaping)
        for edge in sorted(edges):
            if edge in strong:continue
            if edge in escaping:
                if edge%min(4,align):raise RelocationError(label+'range edge 0x%x at an unaligned address target'%edge)
                continue
            previous=max(p for p in points if p<edge)
            if previous in escaping:
                raise RelocationError(label+'range edge 0x%x may split the object addressed at 0x%x'%(edge,previous))
        result[index]=ranges
    return result

def range_alignment(resolver,name,align,named,refs,start,end):
    """(A, source) for the range [start, end) of object section `name` (sh_addralign `align`).

    With the unit's assembly, A is the largest alignment the compiler gave the named
    symbols in the range, when the range starts at a named symbol, every relocation
    target into the range lies inside a named symbol's [value, value + size) and each
    of those symbols has a label in the assembly's section. Otherwise A = sh_addralign."""
    labels=(resolver.asm or {}).get(name)
    if not labels:return align,'section'
    inside=[s for s in named if start<=s['value']<end]
    if not any(s['value']==start for s in inside):return align,'section'
    for r in refs:
        if start<=r['target']<end and not any(s['size'] and s['value']<=r['target']<s['value']+s['size'] for s in inside):
            return align,'section'
    if any(s['name'] not in labels for s in inside):return align,'section'
    return min(align,max(labels[s['name']] for s in inside)),'symbol'

def range_base(resolver,sym,target):
    """(S, source) with S + (target - st_value) = R.address + (target - R.offset)."""
    ranges=resolver.ranges[sym['section']];name=section_name(resolver.obj,sym['section'])
    home=[r for r in ranges if r['offset']<=target<r['end']]
    if not home:raise RelocationError('section_ranges %s: target 0x%x unbound'%(name,target))
    r=home[0];base=r['address']-r['offset']
    if sym['name']:
        # A named symbol must sit in the range of its target, and a global one
        # (or an explicitly bound one) must be its own original address there.
        if not r['offset']<=sym['value']<r['end']:
            raise RelocationError('section_ranges %s: %s+0x%x leaves the range of %s'%(name,sym['name'],target-sym['value'],sym['name']))
        mapped=resolver.bindings.get('symbols',{})
        if sym['name'] in mapped or sym['bind']!=0:
            expected=(resolver.explicit(mapped[sym['name']]) if sym['name'] in mapped else
                      reference_value(resolver.ref,resolver.symbols,name=sym['name']))
            if expected!=base+sym['value']:
                raise RelocationError('section_ranges %s: %s is 0x%x in the original, range gives 0x%x'%(name,sym['name'],expected,base+sym['value']))
    return u32(base+sym['value'],'section range binding'),'section_range:%s+0x%x@0x%x'%(name,r['offset'],r['address'])


def relocate_function(ref,obj,target,candidate,object_name,bindings=None,asm=None):
    if obj.typ!=1:raise RelocationError('--relocate requires a relocatable ET_REL object')
    resolver=Resolver(ref,obj,target,candidate,object_name,bindings,asm)
    start=candidate['offset'];end=start+candidate['size'];data=bytearray(candidate['data'])
    rows=[];symbol_tables={};tables=[]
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
        tables.append((i,sec,syms,raw))
    # REL HI16/LO16 pairing is defined within one table; a section whose
    # relocations are split between nonempty REL and RELA tables is ambiguous.
    if len({sec[1] for i,sec,syms,raw in tables})>1:
        raise RelocationError('mixed nonempty REL and RELA tables for one section are not supported')
    section_data=obj.section_bytes(candidate['section'])
    for i,sec,syms,raw in tables:
        rela=sec[1]==4
        # MIPS REL pairs HI16 with the next same-symbol LO16 in relocation
        # table order, even when that LO16 lies in another function. GAS can
        # reorder relocation records across function extents. Keep only selected
        # HI rows pending; outside LO words provide addend context, never patches.
        # RELA carries the whole addend in each record, so it needs no pairing.
        table_pending={}
        entries=(struct.iter_unpack('<IIi',raw) if rela else
                 ((offset,info,None) for offset,info in struct.iter_unpack('<II',raw)))
        for position,(offset,info,addend) in enumerate(entries):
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
                symbol=syms[idx]
                # A section_ranges target is known only once the addend is (below).
                value,source=(None,None) if resolver.ranged(symbol) else resolver.resolve(symbol)
                row=dict(offset=offset-start,type=typ,symbol=symbol,value=value,binding=source,key=(sec[6],idx),table=i,position=position)
                if rela:row['addend']=addend
                rows.append(row)
                if typ==5 and not rela:table_pending.setdefault(idx,[]).append(row)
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
        def ranged_base(A,row=row,sym=sym):
            # section_ranges: S is the base of the range holding D = st_value + A.
            S,row['binding']=resolver.resolve_at(sym,A)
            return S
        if off in occupied:raise RelocationError('multiple relocations patch the same instruction')
        occupied.add(off)
        word=struct.unpack_from('<I',data,off)[0]
        P=u32(target['value']+off,'relocation place')
        rela='addend' in row
        if rela:
            # Explicit-addend records replace the field; a nonzero in-place
            # field would make the intended addend ambiguous.
            field={2:0xffffffff,4:0x03ffffff}.get(typ,0xffff)
            if word&field:raise RelocationError('RELA relocation field has nonzero in-place bits')
        if typ==5:
            if word>>26!=15:raise RelocationError('HI16 must patch a LUI instruction')
            if rela:A=row['addend']
            else:
                if 'paired_low_word' not in row:
                    raise RelocationError('unpaired HI16 relocation in relocation table')
                A=signed32(((word&0xffff)<<16)+signed16(row['paired_low_word']))
            if S is None:S=ranged_base(A)
            V=u32(S+A,'R_MIPS_HI16 result')
            patched=(word&0xffff0000)|(((V+0x8000)>>16)&0xffff)
        elif typ==2:
            A=row['addend'] if rela else signed32(word)
            if S is None:S=ranged_base(A)
            V=u32(S+A,'R_MIPS_32 result');patched=V
        elif typ==4:
            if word>>26 not in (2,3):raise RelocationError('R_MIPS_26 must patch J or JAL')
            if S is None:raise RelocationError('R_MIPS_26 into a section_ranges data section')
            A=row['addend'] if rela else (word&0x03ffffff)<<2;V=u32(S+A,'R_MIPS_26 result')
            if V&3:raise RelocationError('R_MIPS_26 target is not word aligned')
            if (V&0xf0000000)!=((P+4)&0xf0000000):raise RelocationError('R_MIPS_26 target outside jump region')
            patched=(word&0xfc000000)|((V>>2)&0x03ffffff)
        elif typ==6:
            # LO16 has no independent overflow: its signed encoded addend is
            # completed by HI16 when paired, and only the low bits are written.
            A=row['addend'] if rela else signed16(word)
            if S is None:S=ranged_base(A)
            V=(S+A)&0xffffffff;patched=(word&0xffff0000)|(V&0xffff)
        elif typ in (7,8):
            A=row['addend'] if rela else signed16(word)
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
                if S is None:S=ranged_base(A)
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
                # GNU ld: a local symbol's GP-relative addend was biased by the
                # object's input GP, so value = S + A + GP0 - GP. The biased
                # offset must land inside the symbol's own object section.
                input_gp=resolver.object_gp()
                if input_gp or rela:
                    if not 0<sym['section']<len(obj.sections):
                        raise RelocationError('local GPREL16 needs a symbol in an object section')
                    A+=input_gp
                    if not 0<=sym['value']+A<obj.sections[sym['section']][5]:
                        raise RelocationError('local GPREL16 addend outside its object section with %s input GP 0x%x'
                                              %('nonzero' if input_gp else 'zero',input_gp))
            if S is None:S=ranged_base(A)
            V=S+A-resolver.gp()
            if not -0x8000<=V<=0x7fff:raise RelocationError(NAMES[typ]+' result outside signed 16-bit range')
            patched=(word&0xffff0000)|(V&0xffff)
        else:raise RelocationError('unsupported relocation')
        struct.pack_into('<I',data,off,patched)
        detail=dict(offset=hex(off),type=NAMES[typ],symbol=sym['name'],binding=row['binding'],symbol_address=hex(S),addend=A,resolved=hex(V))
        if rela:detail['form']='RELA'
        details.append(detail)
    return bytes(data),sorted(details,key=lambda x:int(x['offset'],16))
