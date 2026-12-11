#!/usr/bin/env python3
"""Save checked matching progress, slot sources/history and working artifacts."""
import argparse,csv,datetime,hashlib,json,subprocess,zipfile
from pathlib import Path

def git(root,*args):return subprocess.check_output(['git','-C',str(root),*args],text=True).strip()
def walk(value):
    if isinstance(value,dict):
        if value.get('accepted') is False or value.get('rejected') is True:return
        if value.get('status')=='MATCH' and all(k in value for k in ('original_address','symbol','compiled_size')):yield value
        for child in value.values():yield from walk(child)
    elif isinstance(value,list):
        for child in value:yield from walk(child)

def main():
    ap=argparse.ArgumentParser(description=__doc__);ap.add_argument('number');ap.add_argument('--repo',type=Path,default=Path.cwd());ap.add_argument('--worktrees',type=Path);a=ap.parse_args()
    if not a.number.isdigit():ap.error('checkpoint number must be digits')
    root=a.repo.resolve();trees=(a.worktrees or root.parent/'dw2-worktrees').resolve();out=root/'artifacts'/('checkpoint-'+a.number)
    out.mkdir(parents=True,exist_ok=False)
    with (root/'functions.csv').open(newline='') as f:reader=csv.DictReader(f);fields=reader.fieldnames;rows=list(reader)
    inventory={int(r['address'],0):r for r in rows};records={};slots={};warnings=[]
    exclusion_path=root/'config'/'excluded_matches.json'
    exclusions=json.loads(exclusion_path.read_text()) if exclusion_path.exists() else {}
    excluded={int(address,0) for address in exclusions}
    for slot in [s for s in 'ABCDEFGH' if (trees/('slot-'+s)).exists()]:
        w=trees/('slot-'+slot);found={}
        for folder in ('artifacts','build'):
            for path in sorted((w/folder).rglob('*.json*')):
                try:
                    text=path.read_text();values=[json.loads(line) for line in text.splitlines() if line.strip()] if path.suffix=='.jsonl' else [json.loads(text)]
                except (ValueError,UnicodeError,OSError) as e:
                    warnings.append('Skipped unreadable/in-progress '+str(path.relative_to(trees))+': '+type(e).__name__);continue
                for value in values:
                    for result in walk(value):
                        address=int(result['original_address'],0);original=inventory.get(address)
                        if not original or original['name']!=result['symbol'] or int(original['size'])!=result['original_size'] or result.get('compiled_size')!=result['original_size']:
                            raise ValueError('MATCH record disagrees with original inventory: '+str(path))
                        if address not in excluded:found[address]=result;records[address]=result
        slots[slot]={'commit':git(w,'rev-parse','HEAD'),'verified_functions':len(found),'verified_bytes':sum(r['original_size'] for r in found.values()),'working_tree_dirty':bool(git(w,'status','--porcelain'))}
    spans=[]
    for address,result in sorted(records.items()):
        end=address+result['original_size']
        if spans and address<=spans[-1][1]:spans[-1][1]=max(spans[-1][1],end)
        else:spans.append([address,end])
    covered=sum(end-start for start,end in spans)
    for r in rows:
        if int(r['address'],0) in excluded:r['status']='unmatched'
        elif int(r['address'],0) in records:r['status']='O'
    with (root/'functions.csv').open('w',newline='') as f:writer=csv.DictWriter(f,fields);writer.writeheader();writer.writerows(rows)
    subprocess.run(['git','-C',str(root),'add','functions.csv'],check=True)
    if subprocess.run(['git','-C',str(root),'diff','--cached','--quiet','--','functions.csv']).returncode:
        subprocess.run(['git','-C',str(root),'commit','-m','Record exact matches at checkpoint '+a.number,'--','functions.csv'],check=True)
    progress={'checkpoint':a.number,'created_utc':datetime.datetime.now(datetime.timezone.utc).isoformat(),'total_defined_functions':len(rows),'exact_functions':len(records),'exact_symbol_bytes':sum(r['original_size'] for r in records.values()),'unique_text_bytes_matched':covered,'text_bytes':0x1294e8,'text_coverage_percent':100*covered/0x1294e8,'agents_used':len(slots),'excluded_matches':exclusions,'main_commit':git(root,'rev-parse','HEAD'),'slots':slots,'verification':'tools/check.py whole-function exact bytes, with grounded supported relocations and generated owned-data verification when requested; distinct original addresses counted','warnings':warnings}
    (out/'progress.json').write_text(json.dumps(progress,indent=2)+'\n')
    subprocess.run(['git','-C',str(root),'bundle','create',str(out/'all-branches.bundle'),'--all'],check=True)
    archive=out/('dw2-japan-checkpoint-'+a.number+'.zip')
    with zipfile.ZipFile(archive,'w',zipfile.ZIP_DEFLATED) as z:
        for name in git(root,'ls-files').splitlines():z.writestr(name,subprocess.check_output(['git','-C',str(root),'show',progress['main_commit']+':'+name]))
        for slot,state in slots.items():
            w=trees/('slot-'+slot)
            for name in git(w,'ls-tree','-r','--name-only',state['commit']).splitlines():
                if name.startswith(('docs/','bindings/')) or name.startswith('src/slot_'+slot):z.writestr('slots/'+slot+'/'+name,subprocess.check_output(['git','-C',str(w),'show',state['commit']+':'+name]))
            for folder in ('artifacts','build','src','config','bindings','tools'):
                for path in sorted((w/folder).rglob('*')):
                    if path.is_file() and not path.is_symlink() and '__pycache__' not in path.parts:
                        name='slots/'+slot+'/'+str(path.relative_to(w))
                        if name not in z.namelist():z.write(path,name)
        for folder in ('checker_validation','toolchain_validation','root_assist'):
            for path in sorted((root/'artifacts'/folder).rglob('*')):
                if path.is_file() and not path.is_symlink():z.write(path,str(path.relative_to(root)))
        z.write(out/'progress.json','progress.json');z.write(out/'all-branches.bundle','all-branches.bundle')
    with zipfile.ZipFile(archive) as z:
        if z.testzip() is not None:raise ValueError('archive CRC check failed')
    with archive.open('rb') as f:digest=hashlib.file_digest(f,'sha256').hexdigest()
    (out/(archive.name+'.sha256')).write_text(digest+'  '+archive.name+'\n')
    print(json.dumps(progress,indent=2));print(archive.name,archive.stat().st_size,digest)
if __name__=='__main__':main()
