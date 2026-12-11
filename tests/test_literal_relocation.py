#!/usr/bin/env python3
"""Compare narrow literal relocation with real GNU ld, including legacy EE GP bias."""
from pathlib import Path
import json, struct, subprocess, sys, tempfile
ROOT=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(ROOT/'tools'))
from check import Elf
from mips_reloc import relocate_function,RelocationError
ASM='''.set noreorder
.text
.globl load_literals
.ent load_literals
load_literals:
 li.s $f0,910.0
 li.s $f2,810.0
 jr $31
 nop
.end load_literals
'''
LINK='SECTIONS { . = 0x200000; .text : { *(.text) } . = 0x3bc000; .lit4 : { *(.lit4) } _gp = 0x3c1c70; }'
BIND={'sections':{'.lit4':{'section':'.lit4','offset':0}}}
passed=[]
with tempfile.TemporaryDirectory(prefix='dw2-literal-') as folder:
 p=Path(folder); (p/'test.s').write_text(ASM);(p/'test.ld').write_text(LINK)
 tool=[sys.executable,str(ROOT/'tools/mips-binutils/run.py')]
 legacy=ROOT/'tools/ee-gcc'
 run=[str(legacy/'qemu-i386'),str(legacy/'runtime/usr/lib32/ld-linux.so.2'),'--library-path',str(legacy/'runtime/usr/lib32'),str(legacy/'ee/bin/as')]
 subprocess.run(run+['-G8',str(p/'test.s'),'-o',str(p/'test.o')],check=True)
 subprocess.run(tool+['ld','-T',str(p/'test.ld'),str(p/'test.o'),'-o',str(p/'test.elf')],check=True)
 obj,ref=Elf(p/'test.o'),Elf(p/'test.elf');candidate=obj.symbol('load_literals');target=ref.symbol('load_literals')
 actual,details=relocate_function(ref,obj,target,candidate,'load_literals',BIND)
 assert actual==target['data'] and [r['addend'] for r in details]==[0,4]
 passed.append('legacy input GP 0x4000 and literal offsets 0/4 equal real ld')
 reg=next(s for s in obj.sections if s[1]==0x70000006)
 assert struct.unpack_from('<I',obj.data,reg[4]+20)[0]==0x4000
 textpos=obj.sections[candidate['section']][4]
 def reject(label,mutate=None,bindings=BIND,mutate_ref=None):
  ob,rb=bytearray(obj.data),bytearray(ref.data)
  if mutate:mutate(ob)
  if mutate_ref:mutate_ref(rb)
  (p/'bad.o').write_bytes(ob);(p/'bad.elf').write_bytes(rb)
  o,r=Elf(p/'bad.o'),Elf(p/'bad.elf')
  try:relocate_function(r,o,r.symbol('load_literals'),o.symbol('load_literals'),'load_literals',bindings)
  except RelocationError:passed.append(label+' rejected')
  else:raise AssertionError(label+' accepted')
 reject('unbound literal section',bindings={})
 lit=next(s for i,s in enumerate(obj.sections) if __import__('mips_reloc').section_name(obj,i)=='.lit4')
 reject('literal data differs',lambda b:b.__setitem__(lit[4],b[lit[4]]^1))
 def imm(b,value):
  old=struct.unpack_from('<I',b,textpos)[0];struct.pack_into('<I',b,textpos,(old&0xffff0000)|value)
 reject('unaligned literal addend',lambda b:imm(b,0xc001))
 reject('literal offset outside data',lambda b:imm(b,0xc100))
 reject('wrong literal opcode',lambda b:struct.pack_into('<I',b,textpos,0x8f820000|0xc000))
 reject('non GP base',lambda b:struct.pack_into('<I',b,textpos,struct.unpack_from('<I',b,textpos)[0]&~(31<<21)))
 reject('wrong input GP',lambda b:struct.pack_into('<I',b,reg[4]+20,0x5000))
 def badgp(b):
  from mips_reloc import symbol_table
  for i,s in enumerate(ref.sections):
   if s[1]!=2:continue
   for j,sym in enumerate(symbol_table(ref,i)):
    if sym['name']=='_gp':struct.pack_into('<I',b,s[4]+16*j+4,0x1000);return
 reject('output GP overflow',mutate_ref=badgp)
 # Modern assembler's explicit literal relocation has input GP zero.
 modern=ASM.replace(' li.s $f0,910.0\n li.s $f2,810.0',' lwc1 $f0,0($gp)\n .reloc load_literals,R_MIPS_LITERAL,literal_value').replace('.end load_literals','.end load_literals\n.section .lit4,"a"\n.align 2\nliteral_value: .float 910.0')
 (p/'modern.s').write_text(modern)
 subprocess.run(tool+['as','-march=r5900','-mabi=eabi','-G8',str(p/'modern.s'),'-o',str(p/'modern.o')],check=True)
 subprocess.run(tool+['ld','-T',str(p/'test.ld'),str(p/'modern.o'),'-o',str(p/'modern.elf')],check=True)
 o,r=Elf(p/'modern.o'),Elf(p/'modern.elf')
 actual,_=relocate_function(r,o,r.symbol('load_literals'),o.symbol('load_literals'),'load_literals',BIND)
 assert actual==r.symbol('load_literals')['data'];passed.append('modern input GP zero equals real ld')
print(json.dumps({'passed':len(passed),'tests':passed}))
