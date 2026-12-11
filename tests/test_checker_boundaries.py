#!/usr/bin/env python3
"""Focused CLI negative controls using compiled fixtures, never game candidates."""
import json,struct,subprocess,sys
from pathlib import Path
ROOT=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(ROOT/'tools'))
from check import Elf
DEST=ROOT/'artifacts/checker_validation'
REF=ROOT/'inputs/extracted/SLPM_620.05'
SOURCE=DEST/'gp_fixture.o'

def main():
    DEST.mkdir(parents=True,exist_ok=True)
    fixture=DEST/'duplicate_fixture.c'
    fixture.write_text('/* Selector test fixture only. */\nvoid Trace__FPCce(const char *format, ...) { }\n')
    subprocess.run([sys.executable,str(ROOT/'tools/ee-gcc/compile.py'),str(fixture),'-o',str(DEST/'duplicate_fixture.o')],check=True)
    gp_source=DEST/'gp_fixture.c'
    gp_source.write_text('/* Relocation test fixture only. */\nextern int g_iBgmVolume;\nint iGetBgmVolume(void) { return g_iBgmVolume; }\n')
    subprocess.run([sys.executable,str(ROOT/'tools/ee-gcc/compile.py'),str(gp_source),'-o',str(SOURCE),'--small-data','8'],check=True)
    results=[]
    def run(name,obj,symbol,want,extra=()):
        cmd=[sys.executable,str(ROOT/'tools/check.py'),'--original',str(REF),'--object',str(obj),'--symbol',symbol,*extra]
        p=subprocess.run(cmd,capture_output=True,text=True)
        result=json.loads(p.stdout)
        assert p.returncode==want,(name,p.returncode,result)
        results.append(dict(name=name,exit=p.returncode,result=result))
    run('duplicate_name_rejected',DEST/'duplicate_fixture.o','Trace__FPCce',2)
    run('address_selector_disambiguates',DEST/'duplicate_fixture.o','Trace__FPCce',1,['--original-address','0x2e48d8'])
    run('unknown_address_rejected',DEST/'duplicate_fixture.o','Trace__FPCce',2,['--original-address','0x2e48dc'])
    amap=DEST/'address_map.json';amap.write_text(json.dumps({'Trace__FPCce':'0x2e48d8'}))
    run('address_map_disambiguates',DEST/'duplicate_fixture.o','Trace__FPCce',1,['--address-map',str(amap)])
    obj=Elf(SOURCE)
    relindex=next(i for i,s in enumerate(obj.sections) if s[1]==9 and s[7]==obj.symbol('iGetBgmVolume')['section'])
    for label,value in [('zero',0),('outside',len(obj.sections)+1)]:
        b=bytearray(obj.data);struct.pack_into('<I',b,obj.shoff+relindex*40+28,value)
        path=DEST/('bad_sh_info_'+label+'.o');path.write_bytes(b)
        run('sh_info_'+label+'_relocate',path,'iGetBgmVolume',2,['--relocate'])
        run('sh_info_'+label+'_default',path,'iGetBgmVolume',2)
    rel=obj.sections[relindex]
    b=bytearray(obj.data);struct.pack_into('<I',b,rel[4]+4,0xffffff07)
    path=DEST/'bad_symbol_index.o';path.write_bytes(b)
    run('bad_symbol_index',path,'iGetBgmVolume',2,['--relocate'])
    symtab=obj.sections[rel[6]]
    b=bytearray(obj.data);struct.pack_into('<I',b,symtab[4]+16,0xffffffff)
    path=DEST/'bad_symbol_string.o';path.write_bytes(b)
    run('bad_symbol_string',path,'iGetBgmVolume',2,['--relocate'])
    binding=DEST/'bad_binding.json';binding.write_text(json.dumps({'symbols':{'g_iBgmVolume':{'symbol':'g_iBgmVolume','unknown':0}}}))
    run('unknown_binding_field',SOURCE,'iGetBgmVolume',2,['--relocate','--bindings',str(binding)])
    # A mutation outside a relocation field must survive relocation and fail equality.
    target=obj.symbol('iGetBgmVolume');section=obj.sections[target['section']]
    b=bytearray(obj.data);b[section[4]+target['offset']]^=1
    path=DEST/'mutated_nonreloc_word.o';path.write_bytes(b)
    run('relocation_does_not_hide_code_mutation',path,'iGetBgmVolume',1,['--relocate'])
    report=DEST/'checker_boundary_checks.json';report.write_text(json.dumps(results,indent=2)+'\n')
    print(json.dumps(dict(passed=len(results),report=str(report.relative_to(ROOT)))))

if __name__=='__main__':main()
