#!/usr/bin/env python3
"""Empty RELA metadata is valid; explicit-addend relocations remain unsupported."""
from pathlib import Path
import json,struct,subprocess,sys,tempfile
ROOT=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(ROOT/'tools'))
from check import Elf,compare
ASM='''.set noreorder
.text
.globl read_global
.ent read_global
read_global:
 lui $2,%hi(global)
 lw $2,%lo(global)($2)
 jr $31
 nop
.end read_global
'''
with tempfile.TemporaryDirectory(prefix='dw2-empty-rela-') as folder:
 p=Path(folder);(p/'t.s').write_text(ASM)
 (p/'t.ld').write_text('SECTIONS { . = 0x200000; .text : { *(.text) } global = 0x3bc100; }\n')
 tool=[sys.executable,str(ROOT/'tools/mips-binutils/run.py')]
 subprocess.run(tool+['as','-march=r5900','-mabi=eabi','-G0',str(p/'t.s'),'-o',str(p/'t.o')],check=True)
 subprocess.run(tool+['ld','-T',str(p/'t.ld'),str(p/'t.o'),'-o',str(p/'t.elf')],check=True)
 obj=Elf(p/'t.o');candidate=obj.symbol('read_global')
 rel=next(s for s in obj.sections if s[1]==9 and s[7]==candidate['section'])
 def fixture(label,changes=None,nonempty=False):
  raw=bytearray(obj.data)
  extra=list(rel);extra[0]=0;extra[1]=4;extra[4]=len(raw);extra[5]=12 if nonempty else 0;extra[9]=12
  if nonempty:raw.extend(struct.pack('<III',0,0,0))
  if changes:
   for index,value in changes.items():extra[index]=value
  newoff=len(raw)
  for section in [*obj.sections,tuple(extra)]:raw.extend(struct.pack('<10I',*section))
  struct.pack_into('<I',raw,32,newoff);struct.pack_into('<H',raw,48,obj.shnum+1)
  dest=p/(label+'.o');dest.write_bytes(raw);return dest
 def check(path):return compare(p/'t.elf',path,'read_global',None,relocate=True)
 assert check(p/'t.o')[0]==0
 assert check(fixture('valid_empty'))[0]==0
 passed=['REL fixture equals linked bytes','valid empty RELA retains exact bytes and REL records']
 for label,changes,nonempty in [
  ('nonempty_RELA',None,True),('zero_target',{7:0},False),
  ('outside_target',{7:obj.shnum+2},False),('invalid_stride',{9:8},False),
  ('invalid_symbols',{6:obj.shnum+2},False),('outside_file',{4:0xffffffff},False)]:
  try:check(fixture(label,changes,nonempty))
  except ValueError:passed.append(label+' rejected')
  else:raise AssertionError(label+' unexpectedly accepted')
 print(json.dumps({'passed':len(passed),'tests':passed}))
