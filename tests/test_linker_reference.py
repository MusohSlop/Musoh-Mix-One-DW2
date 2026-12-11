#!/usr/bin/env python3
"""Independent checker cross-check against GNU ld outputs, plus malformed synthetic controls.
Fixtures are compiler/assembler-generated test programs; no game binary is edited.
Run from the project root after producing artifacts/toolchain_validation fixtures.
"""
import json
from pathlib import Path
import struct
import sys
import tempfile
ROOT=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(ROOT/'tools'))
from check import Elf
from mips_reloc import relocate_function,RelocationError,symbol_table
FIX=ROOT/'artifacts/toolchain_validation'
results=[]

def check_pair(refpath,objpath,names,bindings=None):
 ref,obj=Elf(refpath),Elf(objpath)
 for name in names:
  target,candidate=ref.symbol(name),obj.symbol(name)
  actual,details=relocate_function(ref,obj,target,candidate,name,bindings)
  assert actual==target['data'], name+' differs from real GNU ld output'
  results.append(dict(test='linker:'+name,passed=True,relocations=len(details)))

check_pair(FIX/'linked_G0.elf',FIX/'modern_G0.o',['address','load','call'])
check_pair(FIX/'linked_G8.elf',FIX/'modern_G8.o',['address','load','call'])
check_pair(FIX/'local_linked.elf',FIX/'local_modern.o',['local_a_address','local_b_address'],{'sections':{'.sdata':{'section':'.sdata','offset':0}}})
check_pair(FIX/'reloc_words.elf',FIX/'reloc_words.o',['reloc_words'])

def relpos(elf):
 return next(s[4] for s in elf.sections if s[1]==9 and s[7]==elf.symbol('reloc_words')['section'])

def alter_symbol(elf,data,name,new_value=None,new_name=None):
 for secindex,sec in enumerate(elf.sections):
  if sec[1]!=2:continue
  symbols=symbol_table(elf,secindex)
  for i,symbol in enumerate(symbols):
   if symbol['name']!=name:continue
   pos=sec[4]+i*16
   if new_value is not None:struct.pack_into('<I',data,pos+4,new_value)
   if new_name:
    replacement=next(j for j,s in enumerate(symbols) if s['name']==new_name)
    name_offset=struct.unpack_from('<I',data,sec[4]+replacement*16)[0]
    struct.pack_into('<I',data,pos,name_offset)
   return
 raise AssertionError('synthetic symbol not found: '+name)

def negative(label,expected,objname='reloc_words.o',refname='reloc_words.elf',name='reloc_words',mutate_obj=None,mutate_ref=None,bindings=None):
 obj,ref=Elf(FIX/objname),Elf(FIX/refname)
 ob,rb=bytearray(obj.data),bytearray(ref.data)
 if mutate_obj:mutate_obj(obj,ob)
 if mutate_ref:mutate_ref(ref,rb)
 with tempfile.TemporaryDirectory(prefix='dw2-reloc-negative-') as d:
  d=Path(d);(d/'obj').write_bytes(ob);(d/'ref').write_bytes(rb)
  obj,ref=Elf(d/'obj'),Elf(d/'ref')
  try:relocate_function(ref,obj,ref.symbol(name),obj.symbol(name),name,bindings)
  except RelocationError as e:
   assert expected in str(e),(label,str(e))
   results.append(dict(test=label,passed=True,error=str(e)))
  else:raise AssertionError(label+' unexpectedly accepted')

negative('unknown_type_9','unsupported MIPS relocation type',mutate_obj=lambda e,b:struct.pack_into('<I',b,relpos(e)+4,(struct.unpack_from('<I',b,relpos(e)+4)[0]&~255)|9))
negative('unpaired_hi','unpaired HI16',mutate_obj=lambda e,b:struct.pack_into('<I',b,relpos(e)+2*8+4,0))
negative('bad_symbol_index','symbol index out of range',mutate_obj=lambda e,b:struct.pack_into('<I',b,relpos(e)+4,0xffffff05))
negative('overlapping_patches','multiple relocations patch',mutate_obj=lambda e,b:struct.pack_into('<I',b,relpos(e)+8,struct.unpack_from('<I',b,relpos(e))[0]))
negative('jump_alignment','not word aligned',mutate_ref=lambda e,b:alter_symbol(e,b,'called',new_value=0x201001))
negative('jump_region','outside jump region',mutate_ref=lambda e,b:alter_symbol(e,b,'called',new_value=0x10201000))
negative('gp_overflow','outside signed 16-bit range',objname='modern_G8.o',refname='linked_G8.elf',name='load',mutate_ref=lambda e,b:alter_symbol(e,b,'global',new_value=0x3c1c70+32768))
negative('unbound_symbol','unbound reference symbol',bindings={'symbols':{'global':'missing_symbol'}})
negative('ambiguous_symbol','ambiguous reference symbol',mutate_ref=lambda e,b:alter_symbol(e,b,'called',new_name='global'))
negative('unbound_section','local section requires explicit binding',objname='local_modern.o',refname='local_linked.elf',name='local_b_address')
negative('nonzero_object_gp','nonzero input GP',objname='local_modern.o',refname='local_linked.elf',name='local_b_address',bindings={'sections':{'.sdata':{'section':'.sdata','offset':0}}},mutate_obj=lambda e,b:struct.pack_into('<I',b,next(s[4] for s in e.sections if s[1]==0x70000006)+20,0x1000))
negative('wrong_hi_opcode','HI16 must patch a LUI',mutate_obj=lambda e,b:struct.pack_into('<I',b,e.sections[e.symbol('reloc_words')['section']][4],0x24420000))
summary={'passed':len(results),'linker_function_matches':9,'negative_rejections':12,'tests':results}
(FIX/'independent_linker_checks.json').write_text(json.dumps(summary,indent=2)+'\n')
print(json.dumps({'passed':len(results),'linker_function_matches':9,'negative_rejections':12}))
